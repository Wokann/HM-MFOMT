#ifndef MARRIAGE_CANDIDATE_HH
#define MARRIAGE_CANDIDATE_HH

#include "prelude.h"

#include "npc.hh"

extern u8 const gRickLoveThresholds[];
extern u8 const gCliffLoveThresholds[];
extern u8 const gKaiLoveThresholds[];
extern u8 const gDoctorLoveThresholds[];
extern u8 const gGrayLoveThresholds[];
extern u8 const gAverageFriendshipLoveThresholds[];

// Event counts advance to these stages when a script completes.
enum PlayerRomanceStage
{
    PLAYER_ROMANCE_NONE = 0,
    PLAYER_ROMANCE_BLACK_HEART = 1,
    PLAYER_ROMANCE_PURPLE_HEART = 2,
    PLAYER_ROMANCE_BLUE_HEART = 3,
    PLAYER_ROMANCE_YELLOW_HEART = 4,
    PLAYER_ROMANCE_PROPOSAL = 5,
    PLAYER_ROMANCE_MARRIED = 6,
};

enum RivalRomanceStage
{
    RIVAL_ROMANCE_NONE = 0,
    RIVAL_ROMANCE_EVENT_1 = 1,
    RIVAL_ROMANCE_EVENT_2 = 2,
    RIVAL_ROMANCE_EVENT_3 = 3,
    RIVAL_ROMANCE_EVENT_4 = 4,
    RIVAL_ROMANCE_MARRIED = 5,
};

struct MarriageCandidate : public Npc
{
    MarriageCandidate(ActorLocation const & location);

    u32 GetLove() const;
    u32 GetPlayerEventCount() const;
    u32 GetRivalDaysForPlayerEvent() const;
    u32 GetRivalEventCount() const;
    u32 GetDaysSinceRivalEvent() const;
    u32 GetLoveBonusStage() const;
    void AddLove(int amount);
    void SubtractLove(int amount);
    void SetLove(int amount);
    void PlayerEventUpdate();
    void RivalEventUpdate();
    void AdvanceLoveBonusStage();
    void DayUpdate(bool decay_love, u32 decay_roll);

    /* +14 */ u32 love : 16;
    /* +16 */ u32 player_events : 3;
    /* +16 */ u32 days_since_player_event : 3;
    /* +16 */ u32 rival_events : 3;
    /* +17 */ u32 days_since_rival_event : 3;
    /* +17 */ u32 love_bonus_stage : 3;
};

#endif // MARRIAGE_CANDIDATE_HH
