#include "constants/articles.h"
#include "constants/tools.h"
#include "scene_won_shop.hh"

extern char const gWonShopBadAlloc[] = "bad_alloc";

WonShopCatalogEntry const gWonShopCatalog[] = {
    { ITEM_ARTICLE_BALL           , 100   },
    { ITEM_ARTICLE_FRISBEE        , 5000  },
    { ITEM_ARTICLE_JEWEL_OF_TRUTH , 50000 },
    { ITEM_TOOL_SEEDS_CABBAGE     , 500   },
    { ITEM_TOOL_SEEDS_PINEAPPLE   , 1000  },
    { ITEM_TOOL_SEEDS_GREEN_PEPPER, 150   },
    { ITEM_TOOL_SEEDS_MOON_DROP   , 500   },
    { ITEM_TOOL_SEEDS_PINK_CAT    , 300   },
    { ITEM_TOOL_SEEDS_MAGIC       , 600   },
    { ITEM_TOOL_SEEDS_TOY_FLOWER  , 400   },
};

#include FOMT_TEXT_INCLUDE(scene_won_shop.cc)
