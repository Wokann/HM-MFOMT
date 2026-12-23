#ifndef ANIMAL_FESTIVAL_RANKING_HH
#define ANIMAL_FESTIVAL_RANKING_HH

#include "prelude.h"

enum {
    FRISBEE_PLAYER_DOG = 0,
    FRISBEE_SCOREBOARD_CONTESTANT_COUNT = 30,
    FRISBEE_RANKING_COUNT = 10,
    FRISBEE_GAUGE_TIER_COUNT = 10,
    FRISBEE_GAUGE_TIER_WIDTH = 25,
};

// Ten gauge-limit tiers by ten NPC opponent base scores; lookup is unchecked.
extern u16 const gAnimalFestivalRankingScoreTable[FRISBEE_GAUGE_TIER_COUNT][FRISBEE_RANKING_COUNT];

struct AnimalFestivalRankingEntry
{
    u8 animal_index;
    u16 score;
};

// The save image's ten NPC opponent records use this same layout. The byte
// between animal_index and score is padding, not a third initialized field.

// Saved at +0x2C88. Generate rejects duplicate IDs against all ten records,
// including old records not yet replaced; it does not clear storage first.
struct AnimalFestivalOpponents
{
    AnimalFestivalOpponents()
    {
        AnimalFestivalRankingEntry * entry = entries;
        for (int remaining = FRISBEE_RANKING_COUNT - 1; remaining != -1; ++entry, --remaining) {
            entry->animal_index = 0;
            entry->score = 0;
        }
    }

    void Generate(u32 gauge_limit);

    AnimalFestivalRankingEntry entries[FRISBEE_RANKING_COUNT];
};

extern "C" void CopyAnimalFestivalRankingEntry(
    AnimalFestivalRankingEntry const * entries,
    AnimalFestivalRankingEntry * output,
    u32 index);

extern "C" void SetAnimalFestivalRankingEntry(
    AnimalFestivalRankingEntry * entries,
    AnimalFestivalRankingEntry const * input,
    u32 index);

#endif // ANIMAL_FESTIVAL_RANKING_HH
