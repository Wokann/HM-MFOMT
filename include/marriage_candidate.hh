#ifndef MARRIAGE_CANDIDATE_HH
#define MARRIAGE_CANDIDATE_HH

#include "constants/characters.h"
#include "prelude.h"

#include "npc.hh"

enum LoveHeartColor
{
    LOVE_HEART_BLACK,
    LOVE_HEART_PURPLE,
    LOVE_HEART_BLUE,
    LOVE_HEART_GREEN,
    LOVE_HEART_YELLOW,
    LOVE_HEART_ORANGE,
    LOVE_HEART_RED,
};

enum
{
    LOVE_BONUS_STAGE_COUNT = 5,
    LOVE_BONUS_PER_STAGE = 2500,
    LOVE_DAILY_CONVERSATION_GAIN = 200,
    LOVE_MISSED_CONTACT_LOSS = 200,
    LOVE_NON_SPOUSE_DECAY = 100,
    LOVE_SPOUSE_DECAY = 1000,
    LOVE_SPOUSE_CONTACT_GRACE_DAYS = 4,
    LOVE_SPOUSE_DECAY_PERCENT = 10,
    ROMANCE_EVENT_DAY_LIMIT = 7,
};

extern u8 const gLoveBonusThresholdsAverageChickenAffection[LOVE_BONUS_STAGE_COUNT];
extern u8 const gLoveBonusThresholdsChurchVisits[LOVE_BONUS_STAGE_COUNT];
extern u8 const gLoveBonusThresholdsBeachCafeOrders[LOVE_BONUS_STAGE_COUNT];
extern u8 const gLoveBonusThresholdsConsecutiveZeroFatigueDays[LOVE_BONUS_STAGE_COUNT];
extern u8 const gLoveBonusThresholdsBlacksmithPurchases[LOVE_BONUS_STAGE_COUNT];
extern u8 const gLoveBonusThresholdsAverageFriendship[LOVE_BONUS_STAGE_COUNT];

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
    void DayUpdate(bool player_married, u32 decay_roll);

    /* +14 */ u32 love : 16;
    /* +16 */ u32 player_events : 3;
    /* +16 */ u32 days_since_player_event : 3;
    /* +16 */ u32 rival_events : 3;
    /* +17 */ u32 days_since_rival_event : 3;
    /* +17 */ u32 love_bonus_stage : 3;
};

#endif // MARRIAGE_CANDIDATE_HH
