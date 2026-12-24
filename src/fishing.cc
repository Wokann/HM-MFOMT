#include "constants/articles.h"
#include "constants/calendar.h"
#include "constants/fishing.h"
#include "constants/food.h"
#include "constants/products.h"
#include "fishing.hh"

#include <stddef.h>

char const gText_Fishing_NoCatch[] =
#if defined(LANGUAGE_JP)
    "\x82\xC8\x82\xB5"; // "なし"
#else
    "N/A ";
#endif

u32 const gFishingCatchArticleIds[FISHING_RECORD_BOOTS + 1] = {
    ITEM_ARTICLE_PIRATE_TREASURE,
    ITEM_ARTICLE_FOSSIL_OF_FISH,
    ITEM_ARTICLE_WEEDS,
    ITEM_ARTICLE_MESSAGE_IN_A_BOTTLE,
    ITEM_ARTICLE_EMPTY_CAN,
    ITEM_ARTICLE_BRANCHES,
    ITEM_ARTICLE_FISH_BONES,
    ITEM_ARTICLE_BOOTS,
};

u16 const gFishingBiteDelaySeconds[FISHING_AREA_COUNT][FISHING_BITE_PERIOD_COUNT] = {
    { 0x0004, 0x0006, 0x0003, 0x0005 },
    { 0x0004, 0x0006, 0x0003, 0x0005 },
    { 0x0003, 0x0005, 0x0003, 0x0004 },
    { 0x0003, 0x0005, 0x0003, 0x0004 },
    { 0x0002, 0x0004, 0x0002, 0x0004 },
    { 0x0006, 0x0006, 0x0006, 0x0006 },
    { 0x000A, 0x000A, 0x000A, 0x000A },
};

i8 const gFishingCatchCategoryWeights[FISHING_AREA_COUNT][FISHING_CATCH_CATEGORY_COUNT] = {
    // No catch, special item, junk, fish, king fish.
    {  8,  0,  5, 84,  3 }, // Mountain lake
    { 10,  0, 10, 80,  0 }, // Upstream
    { 10,  0, 10, 80,  0 }, // Goddess pond
    {  8,  0, 15, 74,  3 }, // Downstream
    {  7, 10, 20, 60,  3 }, // Sea
    {  8,  0,  5, 84,  3 }, // Lake mine entrance
    { 97,  0,  0,  0,  3 }, // Hot spring
};

FishingCatchConfiguration const gFishingCatchConfigurations[FISHING_RECORD_COUNT] = {
    { 0x00, 0x00, {
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 6, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x00, 0x00, {
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 6, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x00, 0x00, {
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
    } },
    { 0x00, 0x00, {
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x00, 0x00, {
        { 8, 8, 8, 8, 8, 8, 8 },
        { 8, 8, 8, 8, 8, 8, 8 },
        { 8, 8, 8, 8, 8, 8, 8 },
        { 8, 8, 8, 8, 8, 8, 8 },
    } },
    { 0x00, 0x00, {
        { -8, -8, -8, -8, -8, -8, -8 },
        { -8, -8, -8, -8, -8, -8, -8 },
        { -8, -8, -8, -8, -8, -8, -8 },
        { -8, -8, -8, -8, -8, -8, -8 },
    } },
    { 0x00, 0x00, {
        { 8, 8, 8, 8, 8, 8, 8 },
        { 8, 8, 8, 8, 8, 8, 8 },
        { 8, 8, 8, 8, 8, 8, 8 },
        { 8, 8, 8, 8, 8, 8, 8 },
    } },
    { 0x00, 0x00, {
        { 8, 8, 8, 8, 8, 8, 8 },
        { 8, 8, 8, 8, 8, 8, 8 },
        { 8, 8, 8, 8, 8, 8, 8 },
        { 8, 8, 8, 8, 8, 8, 8 },
    } },
    { 0x14, 0x28, {
        { 0, 0, 0, 0, 3, 0, 0 },
        { 0, 0, 0, 0, -3, 0, 0 },
        { 0, 0, 0, 0, -3, 0, 0 },
        { 0, 0, 0, 0, 3, 0, 0 },
    } },
    { 0x14, 0x28, {
        { 0, 0, 0, 0, 3, 0, 0 },
        { 0, 0, 0, 0, 3, 0, 0 },
        { 0, 0, 0, 0, 3, 0, 0 },
        { 0, 0, 0, 0, -3, 0, 0 },
    } },
    { 0x0A, 0x0F, {
        { 1, 1, 0, 0, 0, 0, 0 },
        { 1, 1, 0, 0, 0, 0, 0 },
        { 1, 1, 0, 0, 0, 0, 0 },
        { 1, 1, 0, 0, 0, 0, 0 },
    } },
    { 0x0A, 0x19, {
        { -1, -1, 0, 0, 0, 0, 0 },
        { 1, 1, 0, 0, 0, 0, 0 },
        { 1, 1, 0, 0, 0, 0, 0 },
        { -1, -1, 0, 0, 0, 0, 0 },
    } },
    { 0x14, 0x28, {
        { 0, 0, 0, 0, 3, 0, 0 },
        { 0, 0, 0, 0, 3, 0, 0 },
        { 0, 0, 0, 0, -3, 0, 0 },
        { 0, 0, 0, 0, -3, 0, 0 },
    } },
    { 0x0F, 0x19, {
        { 0, 0, 0, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 1, 0, 0 },
    } },
    { 0x0F, 0x32, {
        { 0, 4, 0, 0, 0, 0, 0 },
        { 0, 4, 0, 0, 0, 0, 0 },
        { 0, 4, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x0F, 0x23, {
        { 0, 0, 2, 2, 0, 0, 0 },
        { 0, 0, 2, 2, 0, 0, 0 },
        { 0, 0, 2, 2, 0, 0, 0 },
        { 0, 0, 2, 2, 0, 0, 0 },
    } },
    { 0x32, 0x64, {
        { 0, 0, 0, -5, 0, 0, 0 },
        { 0, 0, 0, 5, 0, 0, 0 },
        { 0, 0, 0, 5, 0, 0, 0 },
        { 0, 0, 0, -5, 0, 0, 0 },
    } },
    { 0x07, 0x0F, {
        { 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 1, 0, 0, 0 },
    } },
    { 0x46, 0x5A, {
        { 0, 0, 0, 0, -5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x28, 0x3C, {
        { 0, 0, 0, 0, -4, 0, 0 },
        { 0, 0, 0, 0, -4, 0, 0 },
        { 0, 0, 0, 0, 4, 0, 0 },
        { 0, 0, 0, 0, 4, 0, 0 },
    } },
    { 0x14, 0x1E, {
        { 0, 0, 0, 0, -2, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, -2, 0, 0 },
        { 0, 0, 0, 0, 2, 0, 0 },
    } },
    { 0x07, 0x14, {
        { 0, 0, 1, 1, 0, 0, 0 },
        { 0, 0, 1, -1, 0, 0, 0 },
        { 0, 0, 1, 1, 0, 0, 0 },
        { 0, 0, -1, -1, 0, 0, 0 },
    } },
    { 0x0A, 0x1E, {
        { 0, 0, 2, 2, 0, 0, 0 },
        { 0, 0, 2, 2, 0, 0, 0 },
        { 0, 0, 2, 2, 0, 0, 0 },
        { 0, 0, -2, -2, 0, 0, 0 },
    } },
    { 0x32, 0x46, {
        { 0, 0, 0, 0, -4, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 4, 0, 0 },
        { 0, 0, 0, 0, 4, 0, 0 },
    } },
    { 0x32, 0x64, {
        { 0, 0, 0, 5, 0, 0, 0 },
        { 0, 0, 0, 5, 0, 0, 0 },
        { 0, 0, 0, 5, 0, 0, 0 },
        { 0, 0, 0, 5, 0, 0, 0 },
    } },
    { 0x1E, 0x46, {
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, -4, 0, 0, 0 },
        { 0, 0, 0, 4, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x1E, 0x32, {
        { 0, 0, 0, 0, -4, 0, 0 },
        { 0, 0, 0, 0, -4, 0, 0 },
        { 0, 0, 0, 0, 4, 0, 0 },
        { 0, 0, 0, 0, 4, 0, 0 },
    } },
    { 0x14, 0x28, {
        { 0, 0, 0, 0, 3, 0, 0 },
        { 0, 0, 0, 0, -3, 0, 0 },
        { 0, 0, 0, 0, -3, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x50, 0x64, {
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, -5, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
    } },
    { 0x14, 0x28, {
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 3, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x64, 0xB4, {
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, -5, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x50, 0x64, {
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, -5, 0, 0 },
    } },
    { 0x1E, 0x32, {
        { 0, 0, 0, 0, -4, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 4, 0, 0 },
    } },
    { 0x05, 0x0C, {
        { 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, -1, 0, 0, 0 },
        { 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x0F, 0x19, {
        { 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, 1, 0, 0, 0 },
        { 0, 0, 0, -1, 0, 0, 0 },
        { 0, 0, 0, 1, 0, 0, 0 },
    } },
    { 0x32, 0x64, {
        { 5, 5, 0, 0, 0, 0, 0 },
        { 5, 5, 0, 0, 0, 0, 0 },
        { 5, 5, 0, 0, 0, 0, 0 },
        { 5, 5, 0, 0, 0, 0, 0 },
    } },
    { 0x0F, 0x1E, {
        { 0, 0, 0, 0, 1, 0, 0 },
        { 0, 0, 0, 0, 1, 0, 0 },
        { 0, 0, 0, 0, -1, 0, 0 },
        { 0, 0, 0, 0, 1, 0, 0 },
    } },
    { 0x32, 0x64, {
        { 0, 0, 0, 5, 0, 0, 0 },
        { 0, 0, 0, 5, 0, 0, 0 },
        { 0, 0, 0, 5, 0, 0, 0 },
        { 0, 0, 0, 5, 0, 0, 0 },
    } },
    { 0x0A, 0x14, {
        { 0, 0, 0, 0, -1, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, -1, 0, 0 },
        { 0, 0, 0, 0, 1, 0, 0 },
    } },
    { 0x3C, 0x50, {
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
    } },
    { 0x28, 0x32, {
        { 0, 0, 0, 0, -4, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 4, 0, 0 },
    } },
    { 0x1E, 0x32, {
        { 4, 4, 4, 4, 0, 0, 0 },
        { 4, 4, 4, 4, 0, 0, 0 },
        { 4, 4, 4, 4, 0, 0, 0 },
        { -4, -4, -4, -4, 0, 0, 0 },
    } },
    { 0x50, 0x64, {
        { 0, 0, 0, 0, -5, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
    } },
    { 0x0F, 0x19, {
        { 1, 1, 1, 1, 0, 0, 0 },
        { 1, 1, 1, 1, 0, 0, 0 },
        { 1, 1, 1, 1, 0, 0, 0 },
        { -1, -1, -1, -1, 0, 0, 0 },
    } },
    { 0x19, 0x32, {
        { 4, 0, 4, 0, 0, 0, 0 },
        { 4, 0, 4, 0, 0, 0, 0 },
        { 4, 0, 4, 0, 0, 0, 0 },
        { 4, 0, 4, 0, 0, 0, 0 },
    } },
    { 0x14, 0x28, {
        { 0, 0, 0, 0, 3, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, -3, 0, 0 },
        { 0, 0, 0, 0, -3, 0, 0 },
    } },
    { 0x96, 0xFA, {
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
    } },
    { 0x96, 0xFA, {
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, 5, 0, 0 },
        { 0, 0, 0, 0, -5, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x14, 0x1E, {
        { 0, 0, 0, 0, 2, 0, 0 },
        { 0, 0, 0, 0, 2, 0, 0 },
        { 0, 0, 0, 0, 2, 0, 0 },
        { 0, 0, 0, 0, 2, 0, 0 },
    } },
    { 0x14, 0x1E, {
        { 0, 0, 0, 0, 2, 0, 0 },
        { 0, 0, 0, 0, -2, 0, 0 },
        { 0, 0, 0, 0, -2, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x14, 0x1E, {
        { 0, 2, 0, 0, 0, 0, 0 },
        { 0, -2, 0, 0, 0, 0, 0 },
        { 0, 2, 0, 0, 0, 0, 0 },
        { 0, -2, 0, 0, 0, 0, 0 },
    } },
    { 0x28, 0x50, {
        { 0, 0, -5, -5, 0, 0, 0 },
        { 0, 0, 5, 5, 0, 0, 0 },
        { 0, 0, 5, 5, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x0A, 0x0F, {
        { 0, 0, -1, -1, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, -1, -1, 0, 0, 0 },
        { 0, 0, 1, 1, 0, 0, 0 },
    } },
    { 0x96, 0x96, {
        { 0, 0, 0, 6, 0, 0, 0 },
        { 0, 0, 0, 6, 0, 0, 0 },
        { 0, 0, 0, 6, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x64, 0x64, {
        { 0, 0, 0, 0, 6, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 6, 0, 0 },
    } },
    { 0x78, 0x78, {
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 6 },
    } },
    { 0x50, 0x50, {
        { 6, 0, 0, 0, 0, 0, 0 },
        { 6, 0, 0, 0, 0, 0, 0 },
        { 6, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
    } },
    { 0x9B, 0x9B, {
        { 0, 0, 0, 0, 0, 6, 0 },
        { 0, 0, 0, 0, 0, 6, 0 },
        { 0, 0, 0, 0, 0, 6, 0 },
        { 0, 0, 0, 0, 0, 6, 0 },
    } },
    { 0x32, 0x32, {
        { 0, 0, 0, 0, 6, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 6, 0, 0 },
    } },
};

#include "game_state.hh"

#include <stdlib.h>

extern "C" FishingAttemptParameters GetFishingAttemptParameters(Location const & location, GameTime const & time)
{
    FishingAttemptParameters result;
    result.area = GetFishingArea(location);
    if (result.area == FISHING_AREA_NONE) {
        result.bite_delay_frames = 0;
        result.reaction_window_frames = 0;
    } else {
        // Inclusive hour ranges: 06-08, 09-16, 17-19, then the remaining hours.
        u32 period = FISHING_BITE_NIGHT;
        if (static_cast<u8>(time.GetHour() - 6) <= 2)
            period = FISHING_BITE_MORNING;
        else if (static_cast<u8>(time.GetHour() - 9) <= 7)
            period = FISHING_BITE_DAY;
        else if (static_cast<u8>(time.GetHour() - 17) <= 2)
            period = FISHING_BITE_EVENING;
        result.bite_delay_frames = gFishingBiteDelaySeconds[result.area][period] * 60;
        i32 reaction_units = 0;
        i32 sample = rand() >> 8;
        switch (result.area) {
        case FISHING_AREA_MOUNTAIN_LAKE:
        case FISHING_AREA_UPSTREAM:
        case FISHING_AREA_GODDESS_POND:
        case FISHING_AREA_DOWNSTREAM:
        case FISHING_AREA_SEA:
        case FISHING_AREA_LAKE_MINE_ENTRANCE:
        case FISHING_AREA_HOT_SPRING:
            reaction_units = sample % (FISHING_REACTION_MAX_UNITS - FISHING_REACTION_MIN_UNITS + 1)
                + FISHING_REACTION_MIN_UNITS;
            break;
        }
        result.reaction_window_frames = reaction_units * FISHING_REACTION_UNIT_FRAMES;
    }
    return result;
}

extern "C" FishingCatchResult SelectFishingCatch(u32 area, u8 charge_level, GameStateSaveImage * save)
{
    i32 selected = 0;
    FishingCatchResult result;
    i8 category = FISHING_CATCH_NONE;
    i8 roll = (rand() >> 8) % 100;
    i8 cumulative = 0;
    for (i32 index = 0; index < FISHING_CATCH_CATEGORY_COUNT; ++index) {
        u8 weight = gFishingCatchCategoryWeights[area][index];
        if (static_cast<i8>(weight) > 0) {
            i32 sum = cumulative + weight;
            cumulative = sum;
            if (roll < static_cast<i8>(sum)) {
                category = index;
                break;
            }
        }
    }

    i32 first = FISHING_RECORD_PIRATE_FORTUNE;
    i32 last = 0;
    switch (category) {
    case FISHING_CATCH_SPECIAL_ITEM:
        last = FISHING_RECORD_MESSAGE_BOTTLE;
        break;
    case FISHING_CATCH_JUNK:
        first = FISHING_RECORD_EMPTY_CAN;
        last = FISHING_RECORD_BOOTS;
        break;
    case FISHING_CATCH_FISH:
        first = FISHING_RECORD_ROCK_TROUT;
        last = FISHING_RECORD_LAKE_SMELT;
        break;
    case FISHING_CATCH_KING_FISH:
        first = FISHING_RECORD_JAPANESE_HUCHEN;
        last = FISHING_RECORD_SQUID;
        break;
    default:
        selected = -1;
        break;
    }

    if (selected != -1) {
        i8 secondary_count = 0;
        i8 primary_count = 0;
        i8 const * requirements = nullptr;
        i8 secondary[FISHING_CATCH_POOL_CAPACITY];
        i8 primary[FISHING_CATCH_POOL_CAPACITY];
        for (i32 index = 0; index < FISHING_CATCH_POOL_CAPACITY; ++index) {
            secondary[index] = 0;
            primary[index] = 0;
        }

        i32 index = first;
        if (index < last + 1) {
            // Each season starts at its own field in the first record.
            i8 const * const table = reinterpret_cast<i8 const *>(&gFishingCatchConfigurations);
            u8 season = save->clock.calendar.date.GetSeason();
            for (; index < last + 1; ++index) {
                switch (season) {
                case SEASON_SPRING:
                    requirements = table
                        + offsetof(FishingCatchConfiguration, rod_level_by_season[SEASON_SPRING])
                        + index * sizeof(FishingCatchConfiguration);
                    break;
                case SEASON_SUMMER:
                    requirements = table
                        + offsetof(FishingCatchConfiguration, rod_level_by_season[SEASON_SUMMER])
                        + index * sizeof(FishingCatchConfiguration);
                    break;
                case SEASON_FALL:
                    requirements = table
                        + offsetof(FishingCatchConfiguration, rod_level_by_season[SEASON_FALL])
                        + index * sizeof(FishingCatchConfiguration);
                    break;
                case SEASON_WINTER:
                    requirements = table
                        + offsetof(FishingCatchConfiguration, rod_level_by_season[SEASON_WINTER])
                        + index * sizeof(FishingCatchConfiguration);
                    break;
                }

                // The magnitude encodes charge plus one. The sign selects the pool.
                u8 level = requirements[area];
                i8 value = requirements[area];
                if (!value)
                    continue;
                if (value < 0)
                    level = -value;
                // Subtract in the high byte to retain the unsigned wrap before the signed comparison.
                level = ((static_cast<u32>(level) << 24) + (255u << 24)) >> 24;
                if (charge_level == TOOL_CHARGE_MYTHIC || level == TOOL_CHARGE_COUNT)
                    level = charge_level;
                if (charge_level != static_cast<i8>(level))
                    continue;
                if (requirements[area] > 0) {
                    primary[primary_count] = index;
                    ++primary_count;
                } else if (requirements[area] < 0) {
                    secondary[secondary_count] = index;
                    ++secondary_count;
                }
            }
        }

        if (primary_count == 0 && secondary_count == 0) {
            selected = -1;
        } else {
            // Draw 70:30 only when both pools contain a candidate.
            if (primary_count > 0 && secondary_count > 0) {
                if ((rand() >> 8) % 100 < FISHING_PRIMARY_POOL_PERCENT)
                    secondary_count = 0;
                else
                    primary_count = 0;
            }
            if (primary_count > secondary_count) {
                selected = primary_count;
                requirements = primary;
            } else {
                selected = secondary_count;
                requirements = secondary;
            }
            if (selected > 1)
                selected = (rand() >> 8) % selected;
            else
                selected = 0;
            selected = requirements[selected];

            switch (selected) {
            case FISHING_RECORD_POWER_BERRY:
                if (save->fishing_records.GetCatchCount(FISHING_RECORD_POWER_BERRY) != 0)
                    selected = -1;
                break;
            case FISHING_RECORD_MESSAGE_BOTTLE:
                if (save->fishing_records.GetCatchCount(FISHING_RECORD_MESSAGE_BOTTLE) != 0)
                    selected = -1;
                break;
            case FISHING_RECORD_JAPANESE_HUCHEN:
                if (save->fishing_records.GetCatchCount(FISHING_RECORD_JAPANESE_HUCHEN) != 0) {
                    selected = -1;
                } else {
                    CookingRecipeRecord recipe;
                    i32 learned = 0;
                    for (i32 index = 0; index < save->cooking_recipes.record_count; ++index) {
                        save->cooking_recipes.CopyRecipe(&recipe, index);
                        switch (recipe.recipe_id) {
                        case ITEM_FOOD_SUSHI + 1:
                        case ITEM_FOOD_SASHIMI + 1:
                        case ITEM_FOOD_GRILLED_FISH + 1:
                            if (recipe.learned)
                                ++learned;
                            break;
                        }
                    }
                    if (learned < FISHING_HUCHEN_REQUIRED_RECIPES)
                        selected = -1;
                }
                break;
            case FISHING_RECORD_MONKFISH:
                if (save->fishing_records.GetCatchCount(FISHING_RECORD_MONKFISH) != 0) {
                    selected = -1;
                } else {
                    u8 const hour = save->clock.calendar.time.clock_hour;
                    if (static_cast<u8>(hour - 8) <= 11)
                        selected = -1;
                }
                break;
            case FISHING_RECORD_CATFISH:
                if (save->fishing_records.GetCatchCount(FISHING_RECORD_CATFISH) != 0)
                    selected = -1;
                break;
            case FISHING_RECORD_CARP:
                if (save->fishing_records.GetCatchCount(FISHING_RECORD_CARP) != 0) {
                    selected = -1;
                } else {
                    u32 shipped = 0;
                    if (save->farm.shipping_bin.IsDisplayEnabled(PRODUCT_SMALL_FISH))
                        shipped = save->farm.shipping_bin.GetAmountShipped(PRODUCT_SMALL_FISH);
                    if (save->farm.shipping_bin.IsDisplayEnabled(PRODUCT_MEDIUM_FISH))
                        shipped += save->farm.shipping_bin.GetAmountShipped(PRODUCT_MEDIUM_FISH);
                    if (save->farm.shipping_bin.IsDisplayEnabled(PRODUCT_LARGE_FISH))
                        shipped += save->farm.shipping_bin.GetAmountShipped(PRODUCT_LARGE_FISH);
                    if (shipped < FISHING_CARP_REQUIRED_SHIPMENTS)
                        selected = -1;
                }
                break;
            case FISHING_RECORD_COELACANTH:
                if (save->fishing_records.GetCatchCount(FISHING_RECORD_COELACANTH) != 0) {
                    selected = -1;
                } else {
                    u8 other_kings = save->fishing_records.GetCatchCount(FISHING_RECORD_JAPANESE_HUCHEN) != 0;
                    if (save->fishing_records.GetCatchCount(FISHING_RECORD_MONKFISH) != 0)
                        ++other_kings;
                    if (save->fishing_records.GetCatchCount(FISHING_RECORD_CATFISH) != 0)
                        ++other_kings;
                    if (save->fishing_records.GetCatchCount(FISHING_RECORD_CARP) != 0)
                        ++other_kings;
                    if (save->fishing_records.GetCatchCount(FISHING_RECORD_SQUID) != 0)
                        ++other_kings;
                    if (other_kings < FISHING_COELACANTH_REQUIRED_KINGS)
                        selected = -1;
                }
                break;
            case FISHING_RECORD_SQUID:
                if (save->fishing_records.GetCatchCount(FISHING_RECORD_SQUID) != 0)
                    selected = -1;
                else if (!save->HasOfferedSmallFishAtBeach())
                    selected = -1;
                break;
            }
        }
    }

    if (selected == -1)
        result.size = 0;
    else if (selected <= FISHING_RECORD_BOOTS) {
        if (selected != FISHING_RECORD_POWER_BERRY) {
            // Materialize the article before reusing its ID for the displayed name.
            u32 article;
            Article item(article = gFishingCatchArticleIds[selected]);
            result.item = RucksackItem(item);
            result.name = Article(article).GetName();
            result.size = 0;
        } else {
            result.power_berry = true;
            result.name = save->fishing_records.GetName(FISHING_RECORD_POWER_BERRY);
            result.size = 0;
        }
    } else {
        result.size = gFishingCatchConfigurations[selected].minimum_size;
        i32 range = gFishingCatchConfigurations[selected].maximum_size - result.size;
        if (range > 0)
            result.size += (rand() >> 8) % (range + 1);
        u32 food = ITEM_FOOD_LARGE_FISH;
        if (result.size <= FISHING_SMALL_FISH_MAX_CM)
            food = ITEM_FOOD_SMALL_FISH;
        else if (result.size <= FISHING_MEDIUM_FISH_MAX_CM)
            food = ITEM_FOOD_MEDIUM_FISH;
        result.item = RucksackItem(Food(food));
        result.name = save->fishing_records.GetName(selected);
        if (selected > FISHING_RECORD_LAKE_SMELT) {
            result.king_fish = true;
            result.king_fish_record = selected;
        }
    }

    if (selected != -1) {
        bool first_catch = save->fishing_records.GetMaximumSize(selected) == 0;
        bool updated = save->fishing_records.RegisterCatch(selected, result.size);
        if (!first_catch && updated)
            result.new_size_record = true;
    }
    return result;
}
