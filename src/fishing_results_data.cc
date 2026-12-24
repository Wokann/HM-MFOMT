#include <stddef.h>
#include "constants/fishing.h"
#include "constants/object_icons.h"
#include "config.h"
#include "fishing_results_data.hh"

FishingRecords::FishingRecords() {
    FishingRecord * record = records;
    for (i32 remaining = FISHING_RECORD_COUNT - 1; remaining != -1; --remaining) {
        record->count = 0;
        record->maximum_size = 0;
        ++record;
    }
}

// A catch always updates its counter, including when it is not a new size
// record. The return value reports only a change to the maximum size.
bool FishingRecords::RegisterCatch(u32 index, u32 size) {
    u32 new_maximum = size;
    bool changed = false;
    u32 * count = &records[index].count;
    if (*count < FISHING_CATCH_COUNT_MAX) ++*count;
    // Index the size column from the full array to keep its address independent of count.
    u8 * maximum_base = reinterpret_cast<u8 *>(&records) + offsetof(FishingRecord, maximum_size);
    u32 * maximum = reinterpret_cast<u32 *>(maximum_base + index * sizeof(FishingRecord));
    if (new_maximum > *maximum) {
        *maximum = new_maximum;
        changed = true;
    }
    return changed;
}

bool FishingRecords::HasCaughtEveryFishSpecies() const {
    bool result = true;
    for (u32 index = FISHING_RECORD_ROCK_TROUT; index <= FISHING_RECORD_SQUID; ++index)
        if (records[index].count == 0) result = false;
    return result;
}

u32 FishingRecords::GetTotalFishCaught() const {
    u32 result = 0;
    for (u32 index = FISHING_RECORD_ROCK_TROUT; index <= FISHING_RECORD_SQUID; ++index) {
        // Preserve the native word-sized addition before applying its cap.
        result += records[index].count;
        if (result >= FISHING_CATCH_COUNT_MAX) result = FISHING_CATCH_COUNT_MAX;
    }
    return result;
}

u32 FishingRecords::GetCatchCount(u32 index) const {
    FishingRecord const * record = records + index;
    return record->count;
}

u32 FishingRecords::GetMaximumSize(u32 index) const {
    return records[index].maximum_size;
}

// The fishing records page resolves these icons through the common object archive.
u32 FishingRecords::GetKingFishRecordIconId(u32 index) const {
    switch (index) {
    default:
    case FISHING_RECORD_JAPANESE_HUCHEN: return ICON_KING_FISH_RECORD_JAPANESE_HUCHEN;
    case FISHING_RECORD_MONKFISH: return ICON_KING_FISH_RECORD_MONKFISH;
    case FISHING_RECORD_CATFISH: return ICON_KING_FISH_RECORD_CATFISH;
    case FISHING_RECORD_CARP: return ICON_KING_FISH_RECORD_CARP;
    case FISHING_RECORD_COELACANTH: return ICON_KING_FISH_RECORD_COELACANTH;
    case FISHING_RECORD_SQUID: return ICON_KING_FISH_RECORD_SQUID;
    }
}

char const * FishingRecords::GetName(u32 index) const {
    return gFishingRecordNames[index];
}

#include FOMT_TEXT_INCLUDE(fishing_results_data.cc)

// Indexed directly by the native FishingRecordId domain.  When a regional
// ROM uses one physical string for multiple records, the table repeats that
// same pointer instead of introducing an assembler alias.
char const * const gFishingRecordNames[FISHING_RECORD_COUNT] = {
    gText_FishingRecord_PirateFortune,
    gText_FishingRecord_FossilOfFish,
    gText_FishingRecord_PowerBerry,
    gText_FishingRecord_MessageBottle,
    gText_FishingRecord_EmptyCan,
    gText_FishingRecord_Branch,
    gText_FishingRecord_FishBones,
    gText_FishingRecord_Boots,
    gText_FishingRecord_RockTrout,
    gText_FishingRecord_Scad,
    gText_FishingRecord_Fatminnow,
    gText_FishingRecord_CherrySalmon,
    gText_FishingRecord_Pigfish,
    gText_FishingRecord_Sardine,
    gText_FishingRecord_MountainTrout,
    gText_FishingRecord_Whitefish,
    gText_FishingRecord_Eel,
    gText_FishingRecord_Bitterling,
    gText_FishingRecord_Bonito,
    gText_FishingRecord_Fluke,
    gText_FishingRecord_Filefish,
    gText_FishingRecord_GoldenCarp,
#if defined(LANGUAGE_JP) || defined(BUGFIX)
    gText_FishingRecord_SilverCrucian,
#elif defined(LANGUAGE_US)
    // BUG: The original overseas name identifies ginbuna as silver carp.
    gText_FishingRecord_SilverCarp,
#endif
    gText_FishingRecord_KelpBass,
    gText_FishingRecord_Bighead,
    gText_FishingRecord_Salmon,
    gText_FishingRecord_Mackerel,
    gText_FishingRecord_Needlefish,
    gText_FishingRecord_SpanishMackerel,
    gText_FishingRecord_SauryPike,
    gText_FishingRecord_Dorado,
    gText_FishingRecord_RedSnapper,
    gText_FishingRecord_Cod,
    gText_FishingRecord_Roach,
    gText_FishingRecord_BrownHakeling,
    gText_FishingRecord_RainbowTrout,
    gText_FishingRecord_Herring,
    // Overseas retail builds share this name with record 22; BUGFIX separates them.
    gText_FishingRecord_SilverCarp,
    gText_FishingRecord_Sandfish,
    gText_FishingRecord_Flounder,
    gText_FishingRecord_Blowfish,
    gText_FishingRecord_BlackBass,
    gText_FishingRecord_Yellowtail,
    gText_FishingRecord_Bluegill,
    gText_FishingRecord_CrucianCarp,
    gText_FishingRecord_Greenling,
    gText_FishingRecord_Tuna,
    gText_FishingRecord_OceanSunfish,
    gText_FishingRecord_Lionfish,
    gText_FishingRecord_Rockfish,
    gText_FishingRecord_LargeSalmon,
    gText_FishingRecord_Snakehead,
    gText_FishingRecord_LakeSmelt,
    gText_FishingRecord_JapaneseHuchen,
    gText_FishingRecord_Monkfish,
    gText_FishingRecord_Catfish,
    gText_FishingRecord_Carp,
    gText_FishingRecord_Coelacanth,
    gText_FishingRecord_Squid,
};
