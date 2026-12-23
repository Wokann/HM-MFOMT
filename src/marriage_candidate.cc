#include "marriage_candidate.hh"

#include <stdlib.h> // rand

// Each row is indexed by the five-stage counter in NpcCollection::DayUpdate.
u8 const gRickLoveThresholds[] = {
    0x96, 0xB4, 0xD2, 0xE6, 0xFF,
};

u8 const gCliffLoveThresholds[] = {
    0x0A, 0x14, 0x1E, 0x28, 0x32,
};

u8 const gKaiLoveThresholds[] = {
    0x05, 0x0A, 0x0F, 0x14, 0x19,
};

u8 const gDoctorLoveThresholds[] = {
    0x0F, 0x1E, 0x2D, 0x3C, 0x4B,
};

u8 const gGrayLoveThresholds[] = {
    0x0F, 0x19, 0x23, 0x2D, 0x37,
};

u8 const gAverageFriendshipLoveThresholds[] = {
    0x5A, 0x82, 0xAA, 0xD2, 0xFA,
};

MarriageCandidate::MarriageCandidate(ActorLocation const & location)
    : Npc(location)
{
    love = 0;
    player_events = PLAYER_ROMANCE_NONE;
    days_since_player_event = 0;
    rival_events = RIVAL_ROMANCE_NONE;
    days_since_rival_event = 0;
    love_bonus_stage = 0;
}

u32 MarriageCandidate::GetLove() const
{
    return love;
}

u32 MarriageCandidate::GetPlayerEventCount() const
{
    return player_events;
}

// The player-event timer query also reads the rival counter.
u32 MarriageCandidate::GetRivalDaysForPlayerEvent() const
{
    return days_since_rival_event;
}

u32 MarriageCandidate::GetRivalEventCount() const
{
    return rival_events;
}

u32 MarriageCandidate::GetDaysSinceRivalEvent() const
{
    return days_since_rival_event;
}

u32 MarriageCandidate::GetLoveBonusStage() const
{
    return love_bonus_stage;
}

void MarriageCandidate::AddLove(int amount)
{
    u32 total = love + amount;

    // Clamps the value between 0 and 0xFFFF
    if ((int)total < 0)
        total = 0;
    else if (0xFFFF < total)
        total = 0xFFFF;

    love = total;
}

void MarriageCandidate::SubtractLove(int amount)
{
    AddLove(-amount);
}

void MarriageCandidate::SetLove(int amount)
{
    love = amount;
}

void MarriageCandidate::PlayerEventUpdate()
{
    if (player_events < PLAYER_ROMANCE_MARRIED)
    {
        player_events++;
        days_since_player_event = 0;
    }
}

void MarriageCandidate::RivalEventUpdate()
{
    if (rival_events < RIVAL_ROMANCE_MARRIED)
    {
        rival_events++;
        days_since_rival_event = 0;
    }
}

void MarriageCandidate::AdvanceLoveBonusStage()
{
    if (love_bonus_stage < 5)
    {
        love_bonus_stage++;
    }
}

void MarriageCandidate::DayUpdate(bool decay_love, u32 decay_roll)
{
    if (HasBeenSpokenToToday())
        AddLove(200);

    Npc::DayUpdate(decay_roll);

    if (GetDaysSinceLastSpoken() != 0 && decay_roll < 10)
        SubtractLove(200);

    if (decay_love)
    {
        if (player_events > PLAYER_ROMANCE_PROPOSAL)
        {
            if (4 < GetDaysSinceLastSpoken() && (rand() % 100) < 10)
                SubtractLove(1000);
        }
        else
        {
            SubtractLove(100);
        }
    }

    if (days_since_player_event < 7)
        days_since_player_event++;

    if (days_since_rival_event < 7)
        days_since_rival_event++;
}
