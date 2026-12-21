#ifndef HORSE_RACE_MEDAL_EXCHANGE_HH
#define HORSE_RACE_MEDAL_EXCHANGE_HH

#include "prelude.h"

enum HorseRacePrizeId {
    HORSE_RACE_PRIZE_JEWEL_OF_TRUTH = 0,
    HORSE_RACE_PRIZE_POWER_BERRY = 1,
    HORSE_RACE_PRIZE_FACIAL_PACK = 2,
    HORSE_RACE_PRIZE_SKIN_LOTION = 3,
    HORSE_RACE_PRIZE_SUNBLOCK = 4,
    HORSE_RACE_PRIZE_NECKLACE = 5,
    HORSE_RACE_PRIZE_BROOCH = 6,
    HORSE_RACE_PRIZE_DIAMOND = 7,
    HORSE_RACE_PRIZE_TRUFFLE = 8,
    HORSE_RACE_PRIZE_ADAMANTITE = 9,
    HORSE_RACE_PRIZE_DRESS = 10,
    HORSE_RACE_PRIZE_PERFUME = 11,
    HORSE_RACE_PRIZE_COUNT
};

struct HorseRacePrize {
    char name[16];
    i16 medal_cost;
};

extern HorseRacePrize const gHorseRacePrizeCatalog[HORSE_RACE_PRIZE_COUNT];

// One entry per gHorseRacePrizeCatalog entry. The native path distinguishes
// Article and Food values itself; the Power Berry slot retains its unused
// ITEM_ARTICLE_FLOWER_MOON_DROP placeholder because it has a dedicated branch.
extern u16 const gHorseRacePrizeItemIds[HORSE_RACE_PRIZE_COUNT];

#endif // HORSE_RACE_MEDAL_EXCHANGE_HH
