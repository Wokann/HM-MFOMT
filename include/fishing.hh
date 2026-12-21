#ifndef FISHING_HH
#define FISHING_HH

#include "prelude.h"
#include "constants/fishing.h"
#include "fishing_area.hh"

enum FishingCatchCategory {
    FISHING_CATCH_NONE,
    FISHING_CATCH_SPECIAL_ITEM,
    FISHING_CATCH_JUNK,
    FISHING_CATCH_FISH,
    FISHING_CATCH_KING_FISH,
    FISHING_CATCH_CATEGORY_COUNT,
};

// The default text has one definition in the fishing implementation.
extern char const gText_Fishing_NoCatch[];

// One record per FishingRecordId. The native reader uses a 32-byte stride.
// The old ARM ABI rounds these 30 bytes to 32; the tail is padding.
// Each seasonal row selects one of seven fishing areas: zero excludes a catch,
// abs(value) - 1 selects the rod level, and the sign selects the 70/30 pool.
// Level 7 in a row accepts any charge; mythic charge 6 accepts every level.
struct FishingCatchConfiguration {
    u8 minimum_size;
    u8 maximum_size;
    i8 rod_level_by_season[4][FISHING_AREA_COUNT];
};

extern u32 const gFishingCatchArticleIds[];
extern u16 const gFishingBiteDelaySeconds[][4];
extern i8 const gFishingCatchCategoryWeights[FISHING_AREA_COUNT][FISHING_CATCH_CATEGORY_COUNT];
extern FishingCatchConfiguration const gFishingCatchConfigurations[];

#endif // FISHING_HH
