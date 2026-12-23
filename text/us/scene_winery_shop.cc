#include "scene_winery_shop.hh"

char const gText_WineryShop_InventoryFull[] =
    "I'd be glad to sell it to\r\n"
    "you, but since you can't \r\n"
    "hold anything else...{Press}";

char const gText_WineryShop_BlankLinePair[] =
    "\r\n"
    "\r\n";

char const gText_WineryShop_InsufficientGold[] =
    "Sorry to say this, but you\r\n"
    "don't have enough Gold.{Press}";

char const gText_WineryShop_ReturnCustomer[] =
    "Thanks again. \r\n"
    "Come any time!{Press}";

char const gText_WineryShop_NoPurchase[] =
    "Just let me know if you\r\n"
    "need any help.{Press}";

char const gText_WineryShop_Delivery[] =
#ifdef BUGFIX
    // The player already took part of the order.
    "Thanks again!\r\n"
    "What's this? You can't seem\r\n"
    "to carry it all.{Press}\p"
    "Don't worry, though, I'll\r\n"
    "have my husband deliver\r\n"
    "the rest!{Press}";
#else
    "Thanks again!\r\n"
    "What's this? You can't seem\r\n"
    "to hold anything else. {Press}\p"
    "Don't worry, though, I'll\r\n"
    "have my husband deliver it!{Press}";
#endif

#ifdef BUGFIX
char const gText_WineryShop_Delivery_2[] =
    "Thanks again!\r\n"
    "What's this? You can't seem\r\n"
    "to hold anything else. {Press}\p"
    "Don't worry, though, I'll\r\n"
    "have my husband deliver it!{Press}";
#endif

char const gText_WineryShop_PurchaseComplete[] =
    "Come any time now!{Press}";

char const gText_WineryShop_PurchaseMorePrompt[] =
    "Are you looking to buy\r\n"
    "something else now?{Press}";
