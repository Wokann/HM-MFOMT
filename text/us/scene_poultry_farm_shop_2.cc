#include "config.h"
#include "scene_poultry_farm_shop.hh"

char const gText_PoultryShop_PageBreak[] =
    "\p";

char const gText_PoultryShop_StatusSick[] =
    "　　　Sick ";

char const gText_PoultryShop_StatusUnhappy[] =
#ifdef BUGFIX
    "　　　Unhappy ";
#else
    "　　　Unhealthy ";
#endif

char const gText_PoultryShop_StatusHealthy[] =
    "　　　Healthy ";

char const gText_PoultryShop_StatusSpacer[] =
    " ";

#ifdef BUGFIX
char const gText_PoultryShop_AgeSingular[] =
    " year old\r\n"
    "              ";

#endif
char const gText_PoultryShop_Age[] =
#ifdef BUGFIX
    " years old\r\n"
    "              ";
#else
    "years old\r\n"
    "              ";
#endif

char const gText_PoultryShop_Spring[] =
    "Spring";

char const gText_PoultryShop_Summer[] =
    "Summer";

char const gText_PoultryShop_Autumn[] =
    "Fall";

char const gText_PoultryShop_Winter[] =
    "Winter";

char const gText_PoultryShop_DailySellingPrice[] =
    "D\r\n"
    "Selling Price　　 ";

char const gText_PoultryShop_Currency[] =
    "G";

char const gText_PoultryShop_InsufficientGold[] =
    "I'm sorry...\r\n"
    "You don't have enough gold.{Press}";

char const gText_PoultryShop_FeedBinFull[] =
    "So much Feed won't fit\r\n"
    "in your Feed Bin!{Press}";

char const gText_PoultryShop_BlankLinePair[] =
    "\r\n"
    "\r\n";

char const gText_PoultryShop_InventoryFull[] =
    "It looks like you can't\r\n"
    "hold anything more.{Press}";

char const gText_PoultryShop_CoopFull[] =
    "Your farm's Chicken Coop\r\n"
    "is already full!{Press}";

char const gText_PoultryShop_NameChickenPrompt[] =
    "The Chickens like it if you\r\n"
    "name them, you know.{Press}";

char const gText_PoultryShop_NoChickensToSell[] =
    "You don't have any\r\n"
    "Chickens you can sell...!{Press}";

char const gText_PoultryShop_NotInterested[] =
    "Are you sure you're not\r\n"
    "interested?{Press}";

char const gText_PoultryShop_PurchaseDeclined[] =
    "So you're not going\r\n"
    "to buy...?{Press}";

#ifdef UNIFY_REGIONS
char const gText_PoultryShop_PricePromptSuffix[] =
    "G";
#endif

char const gText_PoultryShop_PricePromptPrefix[] =
    "I'll buy it for ";

char const gText_PoultryShop_Yes[] =
    "Yes";

char const gText_PoultryShop_No[] =
    "No";

char const gText_PoultryShop_FeedPurchaseComplete[] =
    "Thanks! Come again.{Press}\p"
    "I'll tell Rick to put the\r\n"
    "Feed you purchased in\r\n"
    "your Feed Bin.{Press}";

char const gText_PoultryShop_PurchaseDeliveryPartial[] =
#ifdef BUGFIX
    "Thanks! Come again.{Press}\p"
#else
    "Thanks! Come gain.{Press}\p"
#endif
    "Oh...it looks like you\r\n"
    "can't hold that many. I'll\r\n"
    "ask Rick to deliver them.{Press}";

char const gText_PoultryShop_MedicinePurchaseComplete[] =
    "Thanks! Come again.\r\n"
    "I'll have Rick deliver the\r\n"
    "Medicine you bought.{Press}";

char const gText_PoultryShop_PurchaseComplete[] =
    "Thanks! Come again.{Press}";

char const gText_PoultryShop_ChickenPurchaseComplete[] =
    "I'll tell Rick to put the\r\n"
    "Chicken you purchased\r\n"
    "in your Chicken Coop.{Press}";

char const gText_PoultryShop_PurchaseMorePrompt[] =
    "Do you need anything else?{Press}";

char const gText_PoultryShop_ChickenSold[] =
    "I'll ask Rick to bring the\r\n"
    "Chickens you sold from\r\n"
    "your Chicken Coop.{Press}";
