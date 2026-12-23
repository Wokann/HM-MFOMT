#ifndef LIVESTOCK_HH
#define LIVESTOCK_HH

#include "prelude.h"

#include "animal.hh"
#include "constants/articles.h"
#include "constants/food.h"

struct LivestockDayUpdateInfo
{
    struct AgeDeathRateEntry
    {
        /* +00 */ u16 age;
        /* +02 */ u8 death_rate;
    };

    /* +00 */ u8 fed_happy_rate;
    /* +01 */ u8 unfed_unhappy_rate;
    /* +02 */ u8 unhappy_sick_rates[7];
    /* +09 */ u8 neglect_death_rates[5];
    /* +10 */ AgeDeathRateEntry natural_death_rates[4];
};


struct Livestock : public Animal
{
    enum
    {
        PRODUCT_RANK_S_MAX_AFFECTION = 100,
        PRODUCT_RANK_M_MAX_AFFECTION = 200,
        PRODUCT_RANK_P_OUTDOOR_MINUTES = 600 * 60,
        PRODUCT_RANK_X_ROLL_COUNT = 255,
        MAX_CURRENT_OUTDOOR_MINUTES = 511,
        MAX_TOTAL_OUTDOOR_MINUTES = 0xFFFF,
        MAX_DAYS_FED = 31,
        MAX_DAYS_UNHAPPY = 7,
        MAX_DAYS_SICK = 7,
    };

    enum ProductRank
    {
        PRODUCT_RANK_S,
        PRODUCT_RANK_M,
        PRODUCT_RANK_L,
        PRODUCT_RANK_G,
        PRODUCT_RANK_P,
        PRODUCT_RANK_X,
    };

    Livestock(char const * name, ActorLocation const & location, u32 age, u32 days_fed);
    Livestock(ActorLocation const & location, u32 age, u32 days_fed);
    Livestock(Livestock const & other);

    u32 GetDaysFed() const;
    bool HasBeenFed() const;
    bool IsUnhappy() const;
    bool IsSick() const;
    // Native callers compare the complete enum result, not a truncated byte.
    i32 GetLifeState() const;
    u32 GetCurrentOutdoorMinutes() const;
    u32 GetOutdoorMinutes() const;
    ProductRank GetProductRank() const;

    static u32 GetMilkFoodId(ProductRank rank);
    static u32 GetWoolArticleId(ProductRank rank);
    static u32 GetEggFoodId(u32 rank);
    void AddOutdoorMinutes(u32 minutes);
    void ResetCurrentOutdoorMinutes();
    void SetSick();
    void ResetSick();
    void SetUnhappy();
    void ResetUnhappy();
    void SetFed();
    void DayUpdate(LivestockDayUpdateInfo const * info);

    /* +1C */ u32 days_fed : 5;
    /* +1C */ bool fed : 1;
    /* +1C */ bool unhappy : 1;
    /* +1C */ bool sick : 1;
    /* +1D */ u32 life_state : 2;
    /* +1D */ u32 days_unhappy : 3;
    /* +1D */ u32 days_sick : 3;
    /* +1E */ u32 current_outdoor_minutes : 9;
    /* +1E */ u32 total_outdoor_minutes : 16;
};

inline u32 Livestock::GetMilkFoodId(ProductRank rank)
{
    u32 id = ITEM_FOOD_MILK_S;
    switch (rank) {
    case PRODUCT_RANK_S:
        id = ITEM_FOOD_MILK_S;
        break;
    case PRODUCT_RANK_M:
        id = ITEM_FOOD_MILK_M;
        break;
    case PRODUCT_RANK_L:
        id = ITEM_FOOD_MILK_L;
        break;
    case PRODUCT_RANK_G:
        id = ITEM_FOOD_MILK_G;
        break;
    case PRODUCT_RANK_P:
        id = ITEM_FOOD_MILK_P;
        break;
    case PRODUCT_RANK_X:
        id = ITEM_FOOD_MILK_X;
        break;
    }
    return id;
}

inline u32 Livestock::GetWoolArticleId(ProductRank rank)
{
    u32 id = ITEM_ARTICLE_WOOL_S;
    switch (rank) {
    case PRODUCT_RANK_S:
        id = ITEM_ARTICLE_WOOL_S;
        break;
    case PRODUCT_RANK_M:
        id = ITEM_ARTICLE_WOOL_M;
        break;
    case PRODUCT_RANK_L:
        id = ITEM_ARTICLE_WOOL_L;
        break;
    case PRODUCT_RANK_G:
        id = ITEM_ARTICLE_WOOL_G;
        break;
    case PRODUCT_RANK_P:
        id = ITEM_ARTICLE_WOOL_P;
        break;
    case PRODUCT_RANK_X:
        id = ITEM_ARTICLE_WOOL_X;
        break;
    }
    return id;
}

// Eggs store a three-bit quality. Unassigned values yield a regular egg.
inline u32 Livestock::GetEggFoodId(u32 rank)
{
    u32 id = ITEM_FOOD_REGULAR_QUALITY_EGG;
    switch (rank) {
    case PRODUCT_RANK_S:
        id = ITEM_FOOD_REGULAR_QUALITY_EGG;
        break;
    case PRODUCT_RANK_M:
        id = ITEM_FOOD_GOOD_QUALITY_EGG;
        break;
    case PRODUCT_RANK_L:
        id = ITEM_FOOD_HIGH_QUALITY_EGG;
        break;
    case PRODUCT_RANK_G:
        id = ITEM_FOOD_GOLDEN_EGG;
        break;
    case PRODUCT_RANK_P:
        id = ITEM_FOOD_P_EGG;
        break;
    case PRODUCT_RANK_X:
        id = ITEM_FOOD_X_EGG;
        break;
    }
    return id;
}

#endif // LIVESTOCK_HH
