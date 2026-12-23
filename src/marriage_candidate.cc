#include "marriage_candidate.hh"

#include <stdlib.h> // rand

// Each row is indexed by the five-stage counter in NpcCollection::DayUpdate.
u8 const gLoveBonusThresholdsAverageChickenAffection[] = {
    150, 180, 210, 230, 255,
};

u8 const gLoveBonusThresholdsChurchVisits[] = {
    10, 20, 30, 40, 50,
};

u8 const gLoveBonusThresholdsBeachCafeOrders[] = {
    5, 10, 15, 20, 25,
};

u8 const gLoveBonusThresholdsConsecutiveZeroFatigueDays[] = {
    15, 30, 45, 60, 75,
};

u8 const gLoveBonusThresholdsBlacksmithPurchases[] = {
    15, 25, 35, 45, 55,
};

u8 const gLoveBonusThresholdsAverageFriendship[] = {
    90, 130, 170, 210, 250,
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

    if ((int)total < 0)
        total = 0;
    else if (LOVE_MAX < total)
        total = LOVE_MAX;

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
    if (love_bonus_stage < LOVE_BONUS_STAGE_COUNT)
    {
        love_bonus_stage++;
    }
}

void MarriageCandidate::DayUpdate(bool player_married, u32 decay_roll)
{
    if (HasBeenSpokenToToday())
        AddLove(LOVE_DAILY_CONVERSATION_GAIN);

    Npc::DayUpdate(decay_roll);

    if (GetDaysSinceLastContact() != 0 && decay_roll < NPC_MISSED_CONTACT_DECAY_PERCENT)
        SubtractLove(LOVE_MISSED_CONTACT_LOSS);

    if (player_married)
    {
        if (player_events > PLAYER_ROMANCE_PROPOSAL)
        {
            if (LOVE_SPOUSE_CONTACT_GRACE_DAYS < GetDaysSinceLastContact()
                && (rand() % 100) < LOVE_SPOUSE_DECAY_PERCENT)
                SubtractLove(LOVE_SPOUSE_DECAY);
        }
        else
        {
            SubtractLove(LOVE_NON_SPOUSE_DECAY);
        }
    }

    if (days_since_player_event < ROMANCE_EVENT_DAY_LIMIT)
        days_since_player_event++;

    if (days_since_rival_event < ROMANCE_EVENT_DAY_LIMIT)
        days_since_rival_event++;
}
