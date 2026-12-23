#include "constants/articles.h"
#include "spouse_gift.hh"

#include "item.hh"

EXTERN_C

// GetRandomSpouseGiftArticleId tests each weight inclusively and subtracts
// rejected weights from the same eight-bit roll.
SpouseGiftArticleWeightEntry const gSpouseGiftArticleSelectionEntries[5] = {
    { 125, 0, ITEM_ARTICLE_AMETHYST },
    { 43 , 0, ITEM_ARTICLE_TOPAZ },
    { 43 , 0, ITEM_ARTICLE_RUBY },
    { 43 , 0, ITEM_ARTICLE_DIAMOND },
    { 1  , 0, ITEM_ARTICLE_PINK_DIAMOND },
};

EXTERN_C_END
