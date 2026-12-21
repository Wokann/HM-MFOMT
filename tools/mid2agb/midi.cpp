// Copyright(c) 2016 YamaArashi
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.

#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>
#include <map>
#include <set>
#include "midi.h"
#include "main.h"
#include "error.h"
#include "agb.h"
#include "tables.h"

enum class MidiEventCategory
{
    Control,
    SysEx,
    Meta,
    Invalid,
};

MidiFormat g_midiFormat;
std::int_fast32_t g_midiTrackCount;
std::int16_t g_midiTimeDiv;

int g_midiChan;
std::int32_t g_initialWait;

static long s_trackDataStart;
static std::vector<Event> s_seqEvents;
static std::vector<Event> s_trackEvents;
static std::int32_t s_absoluteTime;
static int s_blockCount = 0;
static int s_minNote;
static int s_maxNote;
static int s_runningStatus;
static const char s_waitMarker[] = "M4A:wait";
constexpr int M4A_CLOCKS_PER_QUARTER_NOTE = 24;
constexpr int M4A_CLOCKS_PER_WHOLE_NOTE = 4 * M4A_CLOCKS_PER_QUARTER_NOTE;
constexpr int M4A_MAX_EVENT_CLOCKS = 96;

static const char s_initialVolumeMarker[] = "M4A:initial-vol";

void Seek(long offset)
{
    if (std::fseek(g_inputFile, offset, SEEK_SET) != 0)
        RaiseError("failed to seek to %ld", offset);
}

void Skip(long offset)
{
    if (std::fseek(g_inputFile, offset, SEEK_CUR) != 0)
        RaiseError("failed to skip %ld bytes", offset);
}

std::string ReadSignature()
{
    char signature[4];

    if (std::fread(signature, 4, 1, g_inputFile) != 1)
        RaiseError("failed to read signature");

    return std::string(signature, 4);
}

std::uint32_t ReadInt8()
{
    int c = std::fgetc(g_inputFile);

    if (c < 0)
        RaiseError("unexpected EOF");

    return c;
}

std::uint32_t ReadInt16()
{
    std::uint32_t val = 0;
    val |= ReadInt8() << 8;
    val |= ReadInt8();
    return val;
}

std::uint32_t ReadInt24()
{
    std::uint32_t val = 0;
    val |= ReadInt8() << 16;
    val |= ReadInt8() << 8;
    val |= ReadInt8();
    return val;
}

std::uint32_t ReadInt32()
{
    std::uint32_t val = 0;
    val |= ReadInt8() << 24;
    val |= ReadInt8() << 16;
    val |= ReadInt8() << 8;
    val |= ReadInt8();
    return val;
}

std::uint32_t ReadVLQ()
{
    std::uint32_t val = 0;
    std::uint32_t c;

    do
    {
        c = ReadInt8();
        val <<= 7;
        val |= (c & 0x7F);
    } while (c & 0x80);

    return val;
}

void ReadMidiFileHeader()
{
    Seek(0);

    if (ReadSignature() != "MThd")
        RaiseError("MIDI file header signature didn't match \"MThd\"");

    std::uint32_t headerLength = ReadInt32();

    if (headerLength != 6)
        RaiseError("MIDI file header length isn't 6");

    std::uint16_t midiFormat = ReadInt16();

    if (midiFormat >= 2)
        RaiseError("unsupported MIDI format (%u)", midiFormat);

    g_midiFormat = (MidiFormat)midiFormat;
    g_midiTrackCount = ReadInt16();
    g_midiTimeDiv = ReadInt16();

    if (g_midiTimeDiv <= 0)
        RaiseError("unsupported MIDI time division (%d)", g_midiTimeDiv);
}

long ReadMidiTrackHeader(long offset)
{
    Seek(offset);

    if (ReadSignature() != "MTrk")
        RaiseError("MIDI track header signature didn't match \"MTrk\"");

    long size = ReadInt32();

    s_trackDataStart = std::ftell(g_inputFile);

    return size + 8;
}

void StartTrack()
{
    Seek(s_trackDataStart);
    s_absoluteTime = 0;
    s_runningStatus = 0;
}

void SkipEventData()
{
    Skip(ReadVLQ());
}

void DetermineEventCategory(MidiEventCategory& category, int& typeChan, int& size)
{
    typeChan = ReadInt8();

    if (typeChan < 0x80)
    {
        // If data byte was found, use the running status.
        ungetc(typeChan, g_inputFile);
        typeChan = s_runningStatus;
    }

    if (typeChan == 0xFF)
    {
        category = MidiEventCategory::Meta;
        size = 0;
        s_runningStatus = 0;
    }
    else if (typeChan >= 0xF0)
    {
        category = MidiEventCategory::SysEx;
        size = 0;
        s_runningStatus = 0;
    }
    else if (typeChan >= 0x80)
    {
        category = MidiEventCategory::Control;

        switch (typeChan >> 4)
        {
        case 0xC:
        case 0xD:
            size = 1;
            break;
        default:
            size = 2;
            break;
        }
        s_runningStatus = typeChan;
    }
    else
    {
        category = MidiEventCategory::Invalid;
    }
}

void MakeBlockEvent(Event& event, EventType type)
{
    event.type = type;
    event.param1 = s_blockCount++;
    event.param2 = 0;
}

std::string ReadEventText()
{
    char buffer[31];
    std::uint32_t length = ReadVLQ();
    if (length == 0)
        return {};

    if (length <= sizeof(buffer))
    {
        if (fread(buffer, 1, length, g_inputFile) != length)
            RaiseError("failed to read event text");
    }
    else
    {
        Skip(length);
        length = 0;
    }

    return std::string(buffer, length);
}

bool ReadM4aMarker(const std::string& text, Event& event)
{
    if (text == s_waitMarker)
        event.type = EventType::TimeSplit;
    else if (text == s_initialVolumeMarker)
        event.type = EventType::InitialVolume;
    else if (text == "M4A:explicit-timing")
        event.type = EventType::M4aTimeline;
    else if (text == "M4A:resume")
        event.type = EventType::M4aResume;
    else if (text == "M4A:return")
        event.type = EventType::M4aReturn;
    else if (text == "M4A:end")
        event.type = EventType::M4aTrackEnd;
    else
    {
        static const struct
        {
            const char* prefix;
            EventType type;
            bool pitch;
            bool explicitKey;
        } markers[] = {
            {"M4A:label ",   EventType::M4aLabel,    false, false},
            {"M4A:call ",    EventType::M4aCall,     false, false},
            {"M4A:jump ",    EventType::M4aJump,     false, false},
            {"M4A:tie ",     EventType::M4aTie,      true,  false},
            {"M4A:eot ",     EventType::M4aEndOfTie, true,  false},
            {"M4A:eot-key ", EventType::M4aEndOfTie, true,  true},
        };
        for (const auto& marker : markers)
        {
            const auto length = std::char_traits<char>::length(marker.prefix);
            if (text.compare(0, length, marker.prefix) != 0)
                continue;
            const char* start = text.c_str() + length;
            char* end = nullptr;
            long value = std::strtol(start, &end, 10);
            if (*start < '0' || *start > '9' || *end || value > (marker.pitch ? 127 : 65535))
                RaiseError("Invalid M4A marker: %s", text.c_str());
            event.type = marker.type;
            if (marker.pitch)
            {
                event.note = value;
                event.param1 = marker.explicitKey;
            }
            else
                event.param2 = value;
            return true;
        }
        return false;
    }
    return true;
}

bool ReadSeqEvent(Event& event)
{
    s_absoluteTime += ReadVLQ();
    event.time = s_absoluteTime;

    MidiEventCategory category;
    int typeChan;
    int size;

    DetermineEventCategory(category, typeChan, size);

    if (category == MidiEventCategory::Control)
    {
        Skip(size);
        return false;
    }

    if (category == MidiEventCategory::SysEx)
    {
        SkipEventData();
        return false;
    }

    if (category == MidiEventCategory::Invalid)
        RaiseError("invalid event");

    // meta event
    int metaEventType = ReadInt8();

    if (metaEventType >= 1 && metaEventType <= 7)
    {
        // text event
        std::string text = ReadEventText();

        if (text == "[")
            MakeBlockEvent(event, EventType::LoopBegin);
        else if (text == "][")
            MakeBlockEvent(event, EventType::LoopEndBegin);
        else if (text == "]")
            MakeBlockEvent(event, EventType::LoopEnd);
        else if (text == ":")
            MakeBlockEvent(event, EventType::Label);
        else
            return metaEventType == 6 && ReadM4aMarker(text, event);
    }
    else
    {
        switch (metaEventType)
        {
        case 0x2F: // end of track
            SkipEventData();
            event.type = EventType::EndOfTrack;
            event.param1 = 0;
            event.param2 = 0;
            break;
        case 0x51: // tempo
            if (ReadVLQ() != 3)
                RaiseError("invalid tempo size");

            event.type = EventType::Tempo;
            event.param1 = 0;
            event.param2 = ReadInt24();
            break;
        case 0x58: // time signature
        {
            if (ReadVLQ() != 4)
                RaiseError("invalid time signature size");

            int numerator = ReadInt8();
            int denominatorExponent = ReadInt8();

            if (denominatorExponent >= 16)
                RaiseError("invalid time signature denominator");

            Skip(2); // ignore other values

            int clockTicks = M4A_CLOCKS_PER_WHOLE_NOTE * numerator * g_clocksPerBeat;
            int denominator = 1 << denominatorExponent;
            int timeSig = clockTicks / denominator;

            if (timeSig <= 0 || timeSig >= 0x10000)
                RaiseError("invalid time signature");

            event.type = EventType::TimeSignature;
            event.param1 = 0;
            event.param2 = timeSig;
            break;
        }
        default:
            SkipEventData();
            return false;
        }
    }

    return true;
}

void ReadSeqEvents()
{
    StartTrack();

    for (;;)
    {
        Event event = {};

        if (ReadSeqEvent(event))
        {
            s_seqEvents.push_back(event);

            if (event.type == EventType::EndOfTrack)
                return;
        }
    }
}

bool CheckNoteEnd(Event& event)
{
    event.param2 += ReadVLQ();

    MidiEventCategory category;
    int typeChan;
    int size;

    DetermineEventCategory(category, typeChan, size);

    if (category == MidiEventCategory::Control)
    {
        int chan = typeChan & 0xF;

        if (chan != g_midiChan)
        {
            Skip(size);
            return false;
        }

        switch (typeChan & 0xF0)
        {
        case 0x80: // note off
        {
            int note = ReadInt8();
            ReadInt8(); // ignore velocity
            if (note == event.note)
                return true;
            break;
        }
        case 0x90: // note on
        {
            int note = ReadInt8();
            int velocity = ReadInt8();
            if (velocity == 0 && note == event.note)
                return true;
            break;
        }
        default:
            Skip(size);
            break;
        }

        return false;
    }

    if (category == MidiEventCategory::SysEx)
    {
        SkipEventData();
        return false;
    }

    if (category == MidiEventCategory::Meta)
    {
        int metaEventType = ReadInt8();
        SkipEventData();

        if (metaEventType == 0x2F)
            RaiseError("note doesn't end");

        return false;
    }

    RaiseError("invalid event");
}

void FindNoteEnd(Event& event)
{
    // Save the current file position and running status
    // which get modified by CheckNoteEnd.
    long startPos = ftell(g_inputFile);
    int savedRunningStatus = s_runningStatus;

    event.param2 = 0;

    while (!CheckNoteEnd(event))
        ;

    Seek(startPos);
    s_runningStatus = savedRunningStatus;
}

bool ReadTrackEvent(Event& event, bool readM4aMarkers)
{
    s_absoluteTime += ReadVLQ();
    event.time = s_absoluteTime;

    MidiEventCategory category;
    int typeChan;
    int size;

    DetermineEventCategory(category, typeChan, size);

    if (category == MidiEventCategory::Control)
    {
        int chan = typeChan & 0xF;

        if (chan != g_midiChan)
        {
            Skip(size);
            return false;
        }

        switch (typeChan & 0xF0)
        {
        case 0x90: // note on
        {
            int note = ReadInt8();
            int velocity = ReadInt8();

            if (velocity != 0)
            {
                event.type = EventType::Note;
                event.note = note;
                event.param1 = velocity;
                FindNoteEnd(event);
                if (event.param2 > 0)
                {
                    if (note < s_minNote)
                        s_minNote = note;
                    if (note > s_maxNote)
                        s_maxNote = note;
                }
            }
            break;
        }
        case 0xB0: // controller event
            event.type = EventType::Controller;
            event.param1 = ReadInt8(); // controller index
            event.param2 = ReadInt8(); // value
            break;
        case 0xC0: // instrument change
            event.type = EventType::InstrumentChange;
            event.param1 = ReadInt8(); // instrument
            event.param2 = 0;
            break;
        case 0xE0: // pitch bend
            event.type = EventType::PitchBend;
            event.param1 = ReadInt8();
            event.param2 = ReadInt8();
            break;
        default:
            Skip(size);
            return false;
        }

        return true;
    }

    if (category == MidiEventCategory::SysEx)
    {
        SkipEventData();
        return false;
    }

    if (category == MidiEventCategory::Meta)
    {
        int metaEventType = ReadInt8();
        if (metaEventType == 6 && readM4aMarkers)
            return ReadM4aMarker(ReadEventText(), event);
        SkipEventData();

        if (metaEventType == 0x2F)
        {
            event.type = EventType::EndOfTrack;
            event.param1 = 0;
            event.param2 = 0;
            return true;
        }

        return false;
    }

    RaiseError("invalid event");
}

void ReadTrackEvents(bool readM4aMarkers)
{
    StartTrack();

    s_trackEvents.clear();

    s_minNote = 0xFF;
    s_maxNote = 0;

    for (;;)
    {
        Event event = {};

        if (ReadTrackEvent(event, readM4aMarkers))
        {
            s_trackEvents.push_back(event);

            if (event.type == EventType::EndOfTrack)
                return;
        }
    }
}

bool EventCompare(const Event& event1, const Event& event2)
{
    if (event1.time < event2.time)
        return true;

    if (event1.time > event2.time)
        return false;

    unsigned event1Type = IsM4aControl(event1.type) ? (unsigned)EventType::M4aLabel : (unsigned)event1.type;
    unsigned event2Type = IsM4aControl(event2.type) ? (unsigned)EventType::M4aLabel : (unsigned)event2.type;

    if (event1.type == EventType::Note)
        event1Type += event1.note;

    if (event2.type == EventType::Note)
        event2Type += event2.note;

    if (event1Type < event2Type)
        return true;

    if (event1Type > event2Type)
        return false;

    if (event1.type == EventType::EndOfTie)
    {
        if (event1.note < event2.note)
            return true;

        if (event1.note > event2.note)
            return false;
    }

    return false;
}

std::unique_ptr<std::vector<Event>> MergeEvents()
{
    std::unique_ptr<std::vector<Event>> events(new std::vector<Event>());

    unsigned trackEventPos = 0;
    unsigned seqEventPos = 0;
    unsigned seqEventEnd = s_seqEvents.size() - 1;
    Event endOfTrack = s_trackEvents.back();
    if (g_midiFormat == MidiFormat::MultiTrack)
    {
        // The first part also carries tempo changes for the entire song.
        if (g_agbTrack == 1)
        {
            for (const Event& event : s_seqEvents)
            {
                if (event.type == EventType::Tempo)
                    endOfTrack.time = std::max(endOfTrack.time, event.time);
            }
        }
        while (seqEventEnd > 0 && s_seqEvents[seqEventEnd - 1].time > endOfTrack.time)
            --seqEventEnd;
    }
    else
    {
        endOfTrack.time = std::max(endOfTrack.time, s_seqEvents.back().time);
    }

    while (s_trackEvents[trackEventPos].type != EventType::EndOfTrack
        && seqEventPos < seqEventEnd)
    {
        if (EventCompare(s_trackEvents[trackEventPos], s_seqEvents[seqEventPos]))
            events->push_back(s_trackEvents[trackEventPos++]);
        else
            events->push_back(s_seqEvents[seqEventPos++]);
    }

    while (s_trackEvents[trackEventPos].type != EventType::EndOfTrack)
        events->push_back(s_trackEvents[trackEventPos++]);

    while (seqEventPos < seqEventEnd)
        events->push_back(s_seqEvents[seqEventPos++]);

    events->push_back(endOfTrack);

    return events;
}

void ConvertTimes(std::vector<Event>& events, bool m4aTimeline)
{
    for (Event& event : events)
    {
        event.time = (M4A_CLOCKS_PER_QUARTER_NOTE * g_clocksPerBeat * event.time) / g_midiTimeDiv;

        if (event.type == EventType::Note)
        {
            event.param1 = g_noteVelocityLUT[event.param1];

            if (event.param2 < 0)
                continue;
            std::uint32_t duration = (M4A_CLOCKS_PER_QUARTER_NOTE * g_clocksPerBeat * event.param2) / g_midiTimeDiv;

            if (duration == 0)
                duration = 1;
            if (m4aTimeline && duration > M4A_MAX_EVENT_CLOCKS)
                RaiseError("M4A track %d: notes longer than %d ticks require an explicit tie", g_agbTrack, M4A_MAX_EVENT_CLOCKS);

            if (!g_exactGateTime && duration < M4A_MAX_EVENT_CLOCKS)
                duration = g_noteDurationLUT[duration];

            event.param2 = duration;
        }
    }
}

void SelectM4aTies(std::vector<Event>& events)
{
    for (auto it = events.begin(); it != events.end(); ++it)
    {
        if (it->type != EventType::M4aTie)
            continue;
        auto note = it + 1;
        while (note != events.end() && note->time == it->time)
        {
            if (note->type == EventType::Note && note->note == it->note && note->param2 >= 0)
                break;
            ++note;
        }
        if (note == events.end() || note->time != it->time)
            RaiseError("M4A:tie at tick %d has no matching note in track %d", it->time, g_agbTrack);
        note->param2 = TIED_NOTE_DURATION;
    }
}

bool IsM4aPlaybackEvent(EventType type)
{
    return type == EventType::Note || type == EventType::Controller
        || type == EventType::InstrumentChange || type == EventType::PitchBend
        || type == EventType::Tempo;
}

std::vector<Event> M4aPlaybackEvents(const std::vector<Event>& events, std::size_t begin, std::size_t end)
{
    std::vector<Event> result;
    for (std::size_t i = begin + 1; i < end; ++i)
    {
        if (!IsM4aPlaybackEvent(events[i].type))
            continue;
        Event event = events[i];
        event.time -= events[begin].time;
        result.push_back(event);
    }
    return result;
}

void FoldM4aPatterns(std::vector<Event>& events)
{
    SelectM4aTies(events);
    std::map<int, std::pair<std::size_t, std::size_t>> patterns;
    std::set<int> labels;
    std::size_t label = events.size();
    for (std::size_t i = 0; i < events.size(); ++i)
    {
        if (events[i].type == EventType::M4aLabel)
        {
            label = i;
            if (!labels.insert(events[i].param2).second)
                RaiseError("Duplicate M4A label %d in track %d", events[i].param2, g_agbTrack);
        }
        else if (events[i].type == EventType::M4aReturn)
        {
            if (label == events.size())
                RaiseError("M4A:return without a label in track %d", g_agbTrack);
            patterns.emplace(events[label].param2, std::make_pair(label, i));
            label = events.size();
        }
    }

    int shift = 0;
    int end = -1;
    std::vector<Event> output;
    output.reserve(events.size());
    for (std::size_t i = 0; i < events.size(); ++i)
    {
        Event event = events[i];
        event.time -= shift;
        switch (event.type)
        {
        case EventType::M4aTie:
            continue;
        case EventType::M4aTrackEnd:
            end = event.time;
            continue;
        case EventType::M4aResume:
            RaiseError("M4A:resume without a call in track %d", g_agbTrack);
        case EventType::M4aJump:
            if (labels.count(event.param2) == 0)
                RaiseError("Unknown M4A jump target %d in track %d", event.param2, g_agbTrack);
            break;
        case EventType::M4aCall:
        {
            const auto pattern = patterns.find(event.param2);
            if (pattern == patterns.end())
                RaiseError("Unknown M4A pattern %d in track %d", event.param2, g_agbTrack);
            const std::size_t call = i;
            while (++i < events.size() && events[i].type != EventType::M4aResume)
            {
                if (events[i].type == EventType::M4aCall)
                    RaiseError("Nested M4A markers in the playback copy of pattern %d", event.param2);
            }
            if (i == events.size())
                RaiseError("Missing M4A:resume for pattern %d", event.param2);
            const auto range = pattern->second;
            int duration = events[i].time - events[call].time;
            if (duration != events[range.second].time - events[range.first].time
                || M4aPlaybackEvents(events, call, i) != M4aPlaybackEvents(events, range.first, range.second))
                RaiseError("MIDI playback copy differs from M4A pattern %d in track %d", event.param2, g_agbTrack);
            shift += duration;
            break;
        }
        case EventType::EndOfTrack:
            if (end >= 0)
            {
                if (!output.empty() && end < output.back().time)
                    RaiseError("M4A:end precedes commands in track %d", g_agbTrack);
                event.time = end;
            }
            break;
        default:
            break;
        }
        output.push_back(event);
    }
    events.swap(output);
}

std::unique_ptr<std::vector<Event>> InsertTimingEvents(std::vector<Event>& inEvents)
{
    std::unique_ptr<std::vector<Event>> outEvents(new std::vector<Event>());

    Event timingEvent = {};
    timingEvent.time = 0;
    timingEvent.type = EventType::TimeSignature;
    timingEvent.param2 = M4A_CLOCKS_PER_WHOLE_NOTE * g_clocksPerBeat;

    for (const Event& event : inEvents)
    {
        while (EventCompare(timingEvent, event))
        {
            outEvents->push_back(timingEvent);
            timingEvent.time += timingEvent.param2;
        }

        if (event.type == EventType::TimeSignature)
        {
            if (g_agbTrack == 1 && event.param2 != timingEvent.param2)
            {
                Event originalTimingEvent = event;
                originalTimingEvent.type = EventType::OriginalTimeSignature;
                outEvents->push_back(originalTimingEvent);
            }
            timingEvent.param2 = event.param2;
            timingEvent.time = event.time + timingEvent.param2;
        }

        outEvents->push_back(event);
    }

    return outEvents;
}

std::unique_ptr<std::vector<Event>> SplitTime(std::vector<Event>& inEvents)
{
    std::unique_ptr<std::vector<Event>> outEvents(new std::vector<Event>());

    std::int32_t time = 0;

    for (const Event& event : inEvents)
    {
        std::int32_t diff = event.time - time;

        if (diff > M4A_MAX_EVENT_CLOCKS)
        {
            int wholeNoteCount = (diff - 1) / M4A_MAX_EVENT_CLOCKS;
            diff -= M4A_MAX_EVENT_CLOCKS * wholeNoteCount;

            for (int i = 0; i < wholeNoteCount; i++)
            {
                time += M4A_MAX_EVENT_CLOCKS;
                Event timeSplitEvent = {};
                timeSplitEvent.time = time;
                timeSplitEvent.type = EventType::TimeSplit;
                outEvents->push_back(timeSplitEvent);
            }
        }

        std::int32_t lutValue = g_noteDurationLUT[diff];

        if (lutValue != diff)
        {
            Event timeSplitEvent = {};
            timeSplitEvent.time = time + lutValue;
            timeSplitEvent.type = EventType::TimeSplit;
            outEvents->push_back(timeSplitEvent);
        }

        time = event.time;

        outEvents->push_back(event);
    }

    return outEvents;
}

std::unique_ptr<std::vector<Event>> CreateTies(std::vector<Event>& inEvents)
{
    std::unique_ptr<std::vector<Event>> outEvents(new std::vector<Event>());

    for (const Event& event : inEvents)
    {
        if (event.type == EventType::Note && event.param2 > M4A_MAX_EVENT_CLOCKS)
        {
            Event tieEvent = event;
            tieEvent.param2 = TIED_NOTE_DURATION;
            outEvents->push_back(tieEvent);

            Event eotEvent = {};
            eotEvent.time = event.time + event.param2;
            eotEvent.type = EventType::EndOfTie;
            eotEvent.note = event.note;
            outEvents->push_back(eotEvent);
        }
        else
        {
            outEvents->push_back(event);
        }
    }

    return outEvents;
}

void CalculateWaits(std::vector<Event>& events)
{
    g_initialWait = events[0].time;
    int wholeNoteCount = 0;

    for (unsigned i = 0; i < events.size() && events[i].type != EventType::EndOfTrack; i++)
    {
        events[i].time = events[i + 1].time - events[i].time;

        if (events[i].type == EventType::TimeSignature)
        {
            events[i].type = EventType::WholeNoteMark;
            events[i].param2 = wholeNoteCount++;
        }
    }
}

int CalculateCompressionScore(std::vector<Event>& events, int index)
{
    int score = 0;
    std::uint8_t lastParam1 = events[index].param1;
    std::uint8_t lastVelocity = 0x80u;
    EventType lastType = events[index].type;
    std::int32_t lastDuration = 0x80000000;
    std::uint8_t lastNote = 0x40u;

    if (events[index].time > 0)
        score++;

    for (int i = index + 1; !IsPatternBoundary(events[i].type); i++)
    {
        if (events[i].type == EventType::Note)
        {
            int val = 0;

            if (events[i].note != lastNote)
            {
                val++;
                lastNote = events[i].note;
            }

            if (events[i].param1 != lastVelocity)
            {
                val++;
                lastVelocity = events[i].param1;
            }

            std::int32_t duration = events[i].param2;
            std::int32_t durationCode = duration == TIED_NOTE_DURATION ? TIED_NOTE_DURATION : g_noteDurationLUT[duration];

            if (durationCode != lastDuration)
            {
                val++;
                lastDuration = durationCode;
            }

            if (duration != lastDuration)
                val++;

            if (val == 0)
                val = 1;

            score += val;
        }
        else
        {
            lastDuration = 0x80000000;

            if (events[i].type == lastType)
            {
                if ((lastType != EventType::Controller && lastType != EventType::EndOfTie) || events[i].param1 == lastParam1)
                {
                    score++;
                }
                else
                {
                    score += 2;
                }
            }
            else
            {
                score += 2;
            }
        }

        lastParam1 = events[i].param1;
        lastType = events[i].type;

        if (events[i].time)
            score++;
    }

    return score;
}

bool IsCompressionMatch(std::vector<Event>& events, int index1, int index2)
{
    if (events[index1].type != events[index2].type ||
        events[index1].note != events[index2].note ||
        events[index1].param1 != events[index2].param1 ||
        events[index1].time != events[index2].time)
        return false;

    index1++;
    index2++;

    do
    {
        if (events[index1] != events[index2])
            return false;

        index1++;
        index2++;
    } while (!IsPatternBoundary(events[index1].type));

    return IsPatternBoundary(events[index2].type);
}

void CompressWholeNote(std::vector<Event>& events, int index)
{
    for (int j = index + 1; events[j].type != EventType::EndOfTrack; j++)
    {
        while (events[j].type != EventType::WholeNoteMark)
        {
            j++;

            if (events[j].type == EventType::EndOfTrack)
                return;
        }

        if (IsCompressionMatch(events, index, j))
        {
            events[j].type = EventType::Pattern;
            events[j].param2 = events[index].param2 & 0x7FFFFFFF;
            events[index].param2 |= 0x80000000;
        }
    }
}

void Compress(std::vector<Event>& events)
{
    for (int i = 0; events[i].type != EventType::EndOfTrack; i++)
    {
        while (events[i].type != EventType::WholeNoteMark)
        {
            i++;

            if (events[i].type == EventType::EndOfTrack)
                return;
        }

        if (CalculateCompressionScore(events, i) >= 6)
        {
            CompressWholeNote(events, i);
        }
    }
}

void ReadMidiTracks()
{
    long trackHeaderStart = 14;

    ReadMidiTrackHeader(trackHeaderStart);
    ReadSeqEvents();

    g_agbTrack = 1;

    for (int midiTrack = 0; midiTrack < g_midiTrackCount; midiTrack++)
    {
        trackHeaderStart += ReadMidiTrackHeader(trackHeaderStart);

        for (g_midiChan = 0; g_midiChan < 16; g_midiChan++)
        {
            // The first track's markers were already read as sequence events.
            ReadTrackEvents(midiTrack != 0);

            if (s_minNote != 0xFF)
            {
#ifdef DEBUG
                printf("Track%d = Midi-Ch.%d\n", g_agbTrack, g_midiChan + 1);
#endif

                std::unique_ptr<std::vector<Event>> events(MergeEvents());

                // We don't need TEMPO in anything but track 1.
                if (g_agbTrack == 1)
                {
                    auto it = std::remove_if(s_seqEvents.begin(), s_seqEvents.end(), [](const Event& event) { return event.type == EventType::Tempo; });
                    s_seqEvents.erase(it, s_seqEvents.end());
                }

                const bool m4aTimeline = std::any_of(events->begin(), events->end(), [](const Event& event) {
                    return event.type == EventType::M4aTimeline;
                });
                if (m4aTimeline)
                    FoldM4aPatterns(*events);
                else if (std::any_of(events->begin(), events->end(), [](const Event& event) {
                    return event.type >= EventType::M4aLabel && event.type <= EventType::M4aTrackEnd;
                }))
                    RaiseError("M4A control markers require M4A:explicit-timing");
                ConvertTimes(*events, m4aTimeline);
                if (!m4aTimeline)
                {
                    events = InsertTimingEvents(*events);
                    events = CreateTies(*events);
                }
                std::stable_sort(events->begin(), events->end(), EventCompare);
                events = SplitTime(*events);
                CalculateWaits(*events);

                if (g_compressionEnabled && !m4aTimeline)
                    Compress(*events);

                PrintAgbTrack(*events);

                g_agbTrack++;
            }
        }
    }
}
