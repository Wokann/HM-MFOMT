#include "frisbee_core.hh"
#include "constants/articles.h"

extern char const gFrisbeeCoreBadAlloc[] = "bad_alloc";

// Rows are 50-point affection bands. Columns are daily throws capped at five.
extern u8 const gFrisbeePracticeRefusalChance[5][6] ALIGN(1) = {
    {   0,  50, 100, 100, 100, 100 },
    {   0,  10, 100, 100, 100, 100 },
    {   0,   0,  50, 100, 100, 100 },
    {   0,   0,   0,  50, 100, 100 },
    {   0,   0,   0,   0,  50, 100 },
};

// Rows are eight-pixel cursor bands. Columns are 25-point dog skill bands.
extern u8 const gFrisbeeThrowFailedRollOutcomes[12][11] ALIGN(1) = {
    { 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3 },
    { 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3 },
    { 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3 },
    { 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3 },
    { 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3 },
    { 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
};

extern u8 const gFrisbeeThrowPassedRollOutcomes[12][11] ALIGN(1) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2 },
    { 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
};

// Both native resource-selection readers load these IDs with LDRH.
extern u16 const gFrisbeeContestantPaletteResourceIds[] ALIGN(2) = {
    0x0659, 0x0665, 0x0671,
};

extern u8 const gAnimalFestivalRewardChanceWeights[] ALIGN(1) = {
    3, 10, 10, 15, 20, 20, 12, 10,
};

extern u32 const gAnimalFestivalRewardArticleIds[] ALIGN(4) = {
    ITEM_ARTICLE_FOSSIL_OF_FISH,
    ITEM_ARTICLE_AGATE,
    ITEM_ARTICLE_GOLD,
    ITEM_ARTICLE_SILVER,
    ITEM_ARTICLE_COPPER,
    ITEM_ARTICLE_BRANCHES,
    ITEM_ARTICLE_FISH_BONES,
    ITEM_ARTICLE_EMPTY_CAN,
};

#include FOMT_TEXT_INCLUDE(frisbee_core.cc)
