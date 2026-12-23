#ifndef FISHING_HH
#define FISHING_HH

#include "prelude.h"
#include "constants/calendar.h"
#include "constants/fishing.h"
#include "rucksack_item.hh"
#include "fishing_area.hh"

struct Location;
struct GameTime;
struct GameStateSaveImage;

enum FishingBitePeriod {
    FISHING_BITE_MORNING, // 06:00-08:59
    FISHING_BITE_DAY,     // 09:00-16:59
    FISHING_BITE_EVENING, // 17:00-19:59
    FISHING_BITE_NIGHT,   // 20:00-05:59
    FISHING_BITE_PERIOD_COUNT,
};

enum FishingCatchCategory {
    FISHING_CATCH_NONE,
    FISHING_CATCH_SPECIAL_ITEM,
    FISHING_CATCH_JUNK,
    FISHING_CATCH_FISH,
    FISHING_CATCH_KING_FISH,
    FISHING_CATCH_CATEGORY_COUNT,
};

enum {
    FISHING_REACTION_UNIT_FRAMES = 6,
    FISHING_REACTION_MIN_UNITS = 5,
    FISHING_REACTION_MAX_UNITS = 10,
    FISHING_PRIMARY_POOL_PERCENT = 70,

    FISHING_SMALL_FISH_MAX_CM = 25,
    FISHING_MEDIUM_FISH_MAX_CM = 49,
    FISHING_HUCHEN_REQUIRED_RECIPES = 3,
    FISHING_CARP_REQUIRED_SHIPMENTS = 200,
    FISHING_COELACANTH_REQUIRED_KINGS = 5,

    // Ordinary fish form the largest candidate pool.
    FISHING_CATCH_POOL_CAPACITY = FISHING_RECORD_LAKE_SMELT - FISHING_RECORD_ROCK_TROUT + 1,
};

struct FishingAttemptParameters {
    // Native assignments update the two halves of one word.
    u32 bite_delay_frames : 16;
    u32 reaction_window_frames : 16;
    i32 area;
};

// The default text has one definition in the fishing implementation.
extern char const gText_Fishing_NoCatch[];

struct FishingCatchResult {
    // The native selector constructs this empty result before choosing a catch.
    explicit FishingCatchResult(char const * empty_name = gText_Fishing_NoCatch)
        : name(empty_name),
          size(0), item(), power_berry(false), king_fish(false),
          king_fish_record(FISHING_RECORD_COUNT), new_size_record(false) {}

    char const * name;
    u16 size;
    RucksackItem item;
    bool power_berry;
    bool king_fish;
    i32 king_fish_record;
    bool new_size_record;
};

// One record per FishingRecordId. The native reader uses a 32-byte stride.
// The old ARM ABI rounds these 30 bytes to 32; the tail is padding.
// Each seasonal row selects one of seven fishing areas: zero excludes a catch,
// abs(value) - 1 selects the rod level, and the sign selects the 70/30 pool.
// A magnitude of 8 accepts any charge. Mythic charge accepts all nonzero entries.
struct FishingCatchConfiguration {
    u8 minimum_size;
    u8 maximum_size;
    i8 rod_level_by_season[NUM_SEASONS][FISHING_AREA_COUNT];
};

EXTERN_C
FishingAttemptParameters GetFishingAttemptParameters(Location const & location, GameTime const & time);
FishingCatchResult SelectFishingCatch(u32 area, u8 charge_level, GameStateSaveImage * save);
EXTERN_C_END

extern u32 const gFishingCatchArticleIds[FISHING_RECORD_BOOTS + 1];
extern u16 const gFishingBiteDelaySeconds[FISHING_AREA_COUNT][FISHING_BITE_PERIOD_COUNT];
extern i8 const gFishingCatchCategoryWeights[FISHING_AREA_COUNT][FISHING_CATCH_CATEGORY_COUNT];
extern FishingCatchConfiguration const gFishingCatchConfigurations[FISHING_RECORD_COUNT];

#endif // FISHING_HH
