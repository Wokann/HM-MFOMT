#include <algorithm>
#include <cstdio>
#include <cstdint>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "error.h"
#include "export.h"

namespace
{
using Bytes = std::vector<std::uint8_t>;

class Binary
{
public:
    const Bytes bytes;

    std::uint8_t Byte(std::size_t offset) const
    {
        if (offset >= bytes.size())
            RaiseError("Read past the end of the M4A object or track data");
        return bytes[offset];
    }

    std::uint32_t Half(std::size_t offset) const
    {
        return Byte(offset) | (std::uint32_t(Byte(offset + 1)) << 8);
    }

    std::uint32_t Word(std::size_t offset) const
    {
        return Half(offset) | (Half(offset + 2) << 16);
    }

    std::string String(std::size_t offset) const
    {
        std::string value;
        for (char byte; (byte = Byte(offset++)) != 0;)
            value += byte;
        return value;
    }
};

struct Score
{
    Binary data;
    std::uint32_t header;
    std::string name;
    std::string voicegroup;
    std::set<std::uint32_t> pointers;
};

Score ReadScore(const char* path, const char* songName)
{
    std::ifstream input(path, std::ios::binary);
    if (!input)
        RaiseError("Cannot open %s", path);
    const Binary elf{{std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()}};
    if (elf.Word(0) != 0x464C457F || elf.Byte(4) != 1 || elf.Byte(5) != 1
        || elf.Half(16) != 1 || elf.Half(18) != 40)
        RaiseError("Expected a little-endian ARM ELF object");

    const auto sectionTable = elf.Word(32);
    const auto sectionSize = elf.Half(46);
    const auto sectionCount = elf.Half(48);
    auto field = [&](std::uint32_t section, std::uint32_t offset) {
        if (section >= sectionCount || offset + 4 > sectionSize)
            RaiseError("Invalid ELF section");
        return elf.Word(sectionTable + section * sectionSize + offset);
    };

    std::uint32_t symtab = 1;
    while (symtab < sectionCount && field(symtab, 4) != 2)
        ++symtab;
    if (symtab == sectionCount)
        RaiseError("Missing ELF symbol table");
    const auto symOffset = field(symtab, 16);
    const auto symSize = field(symtab, 36);
    const auto strOffset = field(field(symtab, 24), 16);
    if (symSize < 16)
        RaiseError("Invalid ELF symbol size");
    auto symbolName = [&](std::uint32_t index) {
        return elf.String(strOffset + elf.Word(symOffset + index * symSize));
    };

    std::uint32_t section = 0;
    std::uint32_t header = 0;
    std::string selected;
    const auto symbolCount = field(symtab, 20) / symSize;
    for (std::uint32_t i = 1; i < symbolCount; ++i)
    {
        const auto at = symOffset + i * symSize;
        const auto owner = elf.Half(at + 14);
        if (owner == 0 || owner >= sectionCount || (elf.Byte(at + 12) >> 4) == 0 || (field(owner, 8) & 2) == 0)
            continue;
        const auto name = symbolName(i);
        if (songName && name != songName)
            continue;
        if (!selected.empty())
            RaiseError("Specify the song symbol when the object defines multiple global labels");
        selected = name;
        section = owner;
        header = elf.Word(at + 4);
    }
    if (!section)
        RaiseError("No song symbol found in %s", path);

    const std::size_t offset = field(section, 16);
    const std::size_t size = field(section, 20);
    if (offset > elf.bytes.size() || size > elf.bytes.size() - offset)
        RaiseError("Invalid M4A object section bounds");
    Score score{{Bytes(elf.bytes.begin() + offset, elf.bytes.begin() + offset + size)}, header, selected, {}, {}};
    for (std::uint32_t i = 1; i < sectionCount; ++i)
    {
        if (field(i, 4) != 9 || field(i, 28) != section || field(i, 24) != symtab)
            continue;
        const auto relocOffset = field(i, 16);
        const auto relocSize = field(i, 36);
        if (relocSize < 8)
            RaiseError("Invalid ELF relocation size");
        const auto count = field(i, 20) / relocSize;
        for (std::uint32_t j = 0; j < count; ++j)
        {
            const auto at = relocOffset + j * relocSize;
            const auto target = elf.Word(at);
            const auto info = elf.Word(at + 4);
            if ((info & 0xff) != 2)
                continue;
            if (target == header + 4)
                score.voicegroup = symbolName(info >> 8);
            else
                score.pointers.insert(target);
        }
    }
    if (score.voicegroup.empty())
        RaiseError("Missing M4A voicegroup relocation");
    return score;
}

enum Command
{
    Wait = 0x80,
    Fine = 0xB1,
    Jump,
    Pattern,
    Return,
    Priority = 0xBA,
    Tempo,
    KeyShift,
    Voice,
    Volume,
    Pan,
    Bend,
    BendRange,
    LfoSpeed,
    LfoDelay,
    Modulation,
    ModulationType,
    Tune = 0xC8,
    EndTie = 0xCE,
    Tie,
};

const unsigned clockLengths[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
    16, 17, 18, 19, 20, 21, 22, 23, 24, 28, 30, 32, 36, 40, 42,
    44, 48, 52, 54, 56, 60, 64, 66, 68, 72, 76, 78, 80, 84, 88,
    90, 92, 96,
};

struct Message
{
    unsigned tick;
    Bytes data;
};

struct Track
{
    unsigned end = 0;
    std::vector<Message> events;

    void Add(unsigned time, std::initializer_list<std::uint8_t> data)
    {
        events.push_back({time, data});
    }

    void Marker(unsigned time, const std::string& text)
    {
        Bytes event{0xff, 6, static_cast<std::uint8_t>(text.size())};
        event.insert(event.end(), text.begin(), text.end());
        events.push_back({time, std::move(event)});
    }
};

std::map<unsigned, unsigned> ReadLabels(const Score& score, unsigned start, unsigned end)
{
    std::map<unsigned, unsigned> labels;
    for (auto pointer = score.pointers.upper_bound(start); pointer != score.pointers.end() && *pointer < end; ++pointer)
    {
        const auto command = score.data.Byte(*pointer - 1);
        if (command == Pattern || command == Jump)
        {
            const auto target = score.data.Word(*pointer);
            if (target < start || target >= end)
                RaiseError("M4A branch leaves its track");
            labels.emplace(target, 0);
        }
    }
    unsigned number = 1;
    for (auto& label : labels)
        label.second = number++;
    return labels;
}

Track ReadTrack(const Score& score, Track& conductor, unsigned start, unsigned end, unsigned channel)
{
    const auto& stream = score.data;
    const auto labels = ReadLabels(score, start, end);
    Track track;
    unsigned pos = start;
    unsigned tick = 0;
    unsigned running = 0;
    std::uint8_t key = 0;
    std::uint8_t velocity = 0;
    std::vector<unsigned> returns;
    std::set<std::uint8_t> ties;
    bool afterJump = false;
    bool keyShiftSeen = false;
    const auto noteOn = static_cast<std::uint8_t>(0x90 | channel);
    const auto noteOff = static_cast<std::uint8_t>(0x80 | channel);
    const auto control = static_cast<std::uint8_t>(0xb0 | channel);
    const auto program = static_cast<std::uint8_t>(0xc0 | channel);
    const auto bend = static_cast<std::uint8_t>(0xe0 | channel);

    for (unsigned commands = 0; commands < 1000000; ++commands)
    {
        if (pos >= end)
            RaiseError("M4A track %u ends before FINE", channel + 1);
        const auto label = labels.find(pos);
        if (label != labels.end() && returns.empty())
            track.Marker(tick, "M4A:label " + std::to_string(label->second));
        unsigned op = stream.Byte(pos);
        if (op < Wait)
            op = running;
        else
        {
            ++pos;
            if (op >= Voice)
                running = op;
        }

        if (op >= Wait && op < Fine)
        {
            tick += clockLengths[op - Wait];
            if (returns.empty())
                track.Marker(tick, "M4A:wait");
        }
        else if (op == Fine)
        {
            for (auto note : ties)
                track.Add(tick, {noteOff, note, 64});
            track.Marker(tick, "M4A:end");
            track.end = tick;
            return track;
        }
        else if (op == Pattern || op == Jump)
        {
            const auto target = stream.Word(pos);
            if (!score.pointers.count(pos) || !labels.count(target))
                RaiseError("Invalid M4A branch target in track %u", channel + 1);
            pos += 4;
            const auto id = std::to_string(labels.at(target));
            if (op == Pattern)
            {
                if (returns.size() == 3)
                    RaiseError("M4A pattern stack overflow in track %u", channel + 1);
                if (returns.empty())
                    track.Marker(tick, "M4A:call " + id);
                returns.push_back(pos);
                pos = target;
            }
            else
            {
                if (target >= pos - 5 || !returns.empty() || afterJump)
                    RaiseError("Expected a terminal backward M4A jump in track %u", channel + 1);
                track.Marker(tick, "M4A:jump " + id);
                afterJump = true;
            }
        }
        else if (op == Return)
        {
            if (returns.empty())
                track.Marker(tick, "M4A:return");
            else
            {
                pos = returns.back();
                returns.pop_back();
                if (returns.empty())
                    track.Marker(tick, "M4A:resume");
            }
        }
        else if (op == KeyShift)
        {
            if (stream.Byte(pos++) != 0 || keyShiftSeen)
                RaiseError("Expected one zero M4A key shift in track %u", channel + 1);
            keyShiftSeen = true;
        }
        else if (op == Tempo)
        {
            const auto tempo = stream.Byte(pos++);
            if (tempo < 2)
                RaiseError("M4A tempo is outside the MIDI tempo range");
            const auto micros = (30000000u + tempo / 2) / tempo;
            conductor.Add(tick, {0xff, 0x51, 3, static_cast<std::uint8_t>(micros >> 16),
                                 static_cast<std::uint8_t>(micros >> 8), static_cast<std::uint8_t>(micros)});
        }
        else if (op == Voice)
            track.Add(tick, {program, stream.Byte(pos++)});
        else if (op == Bend)
            track.Add(tick, {bend, 0, stream.Byte(pos++)});
        else if (op == EndTie)
        {
            const bool explicitNote = stream.Byte(pos) < Wait;
            if (explicitNote)
                key = stream.Byte(pos++);
            if (returns.empty())
                track.Marker(tick, (explicitNote ? "M4A:eot-key " : "M4A:eot ") + std::to_string(key));
            if (ties.erase(key))
                track.Add(tick, {noteOff, key, 64});
        }
        else if (op >= Tie)
        {
            unsigned duration = clockLengths[op - Tie];
            if (stream.Byte(pos) < Wait)
            {
                key = stream.Byte(pos++);
                if (stream.Byte(pos) < Wait)
                {
                    velocity = stream.Byte(pos++);
                    if (stream.Byte(pos) < Wait)
                        duration += stream.Byte(pos++);
                }
            }
            if (op == Tie)
            {
                ties.insert(key);
                track.Marker(tick, "M4A:tie " + std::to_string(key));
            }
            else
                track.Add(tick + duration, {noteOff, key, 64});
            if (velocity == 0)
                RaiseError("Zero-velocity M4A note cannot be represented as a MIDI note-on");
            track.Add(tick, {noteOn, key, velocity});
        }
        else
        {
            static const std::map<unsigned, std::uint8_t> controllers = {
                {Priority, 39}, {Volume, 7}, {Pan, 10}, {BendRange, 20}, {LfoSpeed, 21}, {LfoDelay, 26},
                {Modulation, 1}, {ModulationType, 22}, {Tune, 24},
            };
            const auto cc = controllers.find(op);
            if (cc == controllers.end())
                RaiseError("Unsupported M4A opcode 0x%02x in track %u", op, channel + 1);
            if (op == Volume && tick == 0 && !keyShiftSeen)
                track.Marker(tick, "M4A:initial-vol");
            track.Add(tick, {control, cc->second, stream.Byte(pos++)});
        }
    }
    RaiseError("M4A track %u did not terminate", channel + 1);
}

void WriteVLQ(Bytes& buffer, unsigned value)
{
    if (value >= 0x10000000)
        RaiseError("MIDI event delta exceeds four bytes");
    for (unsigned shift = 21; shift > 0; shift -= 7)
    {
        if (value >> shift)
            buffer.push_back(0x80 | ((value >> shift) & 0x7f));
    }
    buffer.push_back(value & 0x7f);
}

void WriteWord(std::ostream& output, std::uint32_t value)
{
    for (int shift = 24; shift >= 0; shift -= 8)
        output.put(static_cast<char>(value >> shift));
}

void WriteTrack(std::ostream& output, Track& track)
{
    std::stable_sort(track.events.begin(), track.events.end(), [](const Message& a, const Message& b) {
        return a.tick < b.tick;
    });
    Bytes buffer;
    unsigned tick = 0;
    for (const auto& event : track.events)
    {
        WriteVLQ(buffer, event.tick - tick);
        buffer.insert(buffer.end(), event.data.begin(), event.data.end());
        tick = event.tick;
    }
    WriteVLQ(buffer, std::max(tick, track.end) - tick);
    buffer.insert(buffer.end(), {0xff, 0x2f, 0});
    output.write("MTrk", 4);
    WriteWord(output, buffer.size());
    output.write(reinterpret_cast<const char*>(buffer.data()), buffer.size());
}
} // namespace

void ExportMidi(const char* objectPath, const char* midiPath, const char* songName)
{
    const auto score = ReadScore(objectPath, songName);
    const auto count = score.data.Byte(score.header);
    if (count == 0 || count > 16 || score.data.Byte(score.header + 1) != 0)
        RaiseError("Unsupported M4A song header");
    std::vector<unsigned> offsets;
    for (unsigned i = 0; i < count; ++i)
    {
        const auto at = score.header + 8 + i * 4;
        if (!score.pointers.count(at))
            RaiseError("Missing M4A track relocation");
        offsets.push_back(score.data.Word(at));
    }
    offsets.push_back(score.header);
    if (!std::is_sorted(offsets.begin(), offsets.end()))
        RaiseError("M4A tracks must precede the header in playback order");

    std::vector<Track> tracks(count + 1);
    tracks[0].Marker(0, "M4A:explicit-timing");
    for (unsigned i = 0; i < count; ++i)
    {
        tracks[i + 1] = ReadTrack(score, tracks[0], offsets[i], offsets[i + 1], i);
        tracks[0].end = std::max(tracks[0].end, tracks[i + 1].end);
    }

    std::ofstream output(midiPath, std::ios::binary);
    if (!output)
        RaiseError("Cannot create %s", midiPath);
    output.write("MThd", 4);
    WriteWord(output, 6);
    const char header[] = {0, 1, 0, static_cast<char>(tracks.size()), 0, 24};
    output.write(header, sizeof(header));
    for (auto& track : tracks)
        WriteTrack(output, track);
    output.close();
    if (!output)
        RaiseError("Could not write %s", midiPath);

    std::printf("-L%s -P%u -E", score.name.c_str(), score.data.Byte(score.header + 2));
    if (score.voicegroup.compare(0, 10, "voicegroup") == 0)
        std::printf(" -G%s", score.voicegroup.c_str() + 10);
    if (score.data.Byte(score.header + 3) & 0x80)
        std::printf(" -R%u", score.data.Byte(score.header + 3) & 0x7f);
    std::puts("");
}
