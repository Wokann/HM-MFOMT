#include "constants/articles.h"
#include "constants/food.h"
#include "horse_race_medal_exchange.hh"

extern char const gHorseRaceMedalExchangeBadAlloc[] = "bad_alloc";

#include FOMT_TEXT_INCLUDE(horse_race_medal_exchange_1.cc)

u16 const gHorseRacePrizeItemIds[HORSE_RACE_PRIZE_COUNT] = {
    /* HORSE_RACE_PRIZE_JEWEL_OF_TRUTH */ ITEM_ARTICLE_JEWEL_OF_TRUTH,
    /* HORSE_RACE_PRIZE_POWER_BERRY */    ITEM_ARTICLE_FLOWER_MOON_DROP,
    /* HORSE_RACE_PRIZE_FACIAL_PACK */    ITEM_ARTICLE_FACIAL_PACK,
    /* HORSE_RACE_PRIZE_SKIN_LOTION */    ITEM_ARTICLE_SKIN_LOTION,
    /* HORSE_RACE_PRIZE_SUNBLOCK */       ITEM_ARTICLE_SUNBLOCK,
    /* HORSE_RACE_PRIZE_NECKLACE */       ITEM_ARTICLE_NECKLACE,
    /* HORSE_RACE_PRIZE_BROOCH */         ITEM_ARTICLE_BROOCH,
    /* HORSE_RACE_PRIZE_DIAMOND */        ITEM_ARTICLE_DIAMOND,
    /* HORSE_RACE_PRIZE_TRUFFLE */        ITEM_FOOD_TRUFFLE,
    /* HORSE_RACE_PRIZE_ADAMANTITE */     ITEM_ARTICLE_ADAMANTITE,
    /* HORSE_RACE_PRIZE_DRESS */          ITEM_ARTICLE_DRESS,
    /* HORSE_RACE_PRIZE_PERFUME */        ITEM_ARTICLE_PERFUME,
};

#include FOMT_TEXT_INCLUDE(horse_race_medal_exchange_2.cc)
