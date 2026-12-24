#ifndef HORSE_RACE_DATA_HH
#define HORSE_RACE_DATA_HH

#include "prelude.h"

enum HorseRaceRunnerIndex {
    HORSE_RACE_RUNNER_1,
    HORSE_RACE_RUNNER_2,
    HORSE_RACE_RUNNER_3,
    HORSE_RACE_RUNNER_4,
    HORSE_RACE_RUNNER_COUNT,
};

enum {
    HORSE_RACE_MEDAL_LIMIT = 99999,
    HORSE_RACE_ROUND_COUNT = 3,
    HORSE_RACE_ENTRANT_COUNT = HORSE_RACE_ROUND_COUNT * HORSE_RACE_RUNNER_COUNT,
    HORSE_RACE_PLAYER_ROUND_INDEX = 2,
    HORSE_RACE_PLAYER_RUNNER_INDEX = HORSE_RACE_RUNNER_3,
};

// Saved entrants occupy twelve name IDs and four eight-byte race records.
// The two bytes after the odds are native word-alignment padding.
struct HorseRaceSavedEntry {
    u8 adequacy;
    u8 affection;
    u8 contestant_name_id;
    i16 odds;
} ALIGN(4);

// Only the low 24 bits of the final word are initialized. Entrants and the
// high byte retain their native uninitialized storage until preparation.
struct HorseRaceSaveData {
    // Three rounds of four names; entries below hold only the current round.
    u8 contestant_name_ids[HORSE_RACE_ENTRANT_COUNT];
    HorseRaceSavedEntry entries[HORSE_RACE_RUNNER_COUNT];
    u8 round_index : 2; // 0..2 while racing, 3 when all rounds are over.
    u32 medals : 17;
    bool power_berry_redeemed : 1;
    bool jewel_of_truth_redeemed : 1;
    u8 player_horse_entered : 1;
    bool race_cancelled : 1; // The scene resumes the event with FESTIVAL_HORSE_RACE_INTERFACE_CANCELLED.
    bool player_horse_won : 1;
    u32 : 8;
    HorseRaceSaveData() : round_index(HORSE_RACE_ROUND_COUNT), medals(0),
        power_berry_redeemed(false), jewel_of_truth_redeemed(false), player_horse_entered(false),
        race_cancelled(false), player_horse_won(false) {}
};

#endif // HORSE_RACE_DATA_HH
