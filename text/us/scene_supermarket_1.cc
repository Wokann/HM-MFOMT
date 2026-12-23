#include "config.h"
#include "scene_supermarket.hh"

char const gText_Supermarket_EquipmentCapacityFull[] =
    "I'm afraid you\r\n"
    "can't equip anything more...{Press}";

char const gText_Supermarket_BlankLinePair[] =
    "\r\n"
    "\r\n";

char const gText_Supermarket_InsufficientGold[] =
    "Um...well...You don't\r\n"
    "seem to have enough Gold...{Press}";

char const gText_Supermarket_ThankYou[] =
    "Thank you very much!{Press}";

char const gText_Supermarket_PurchaseConfirmation[] =
    "Really?\r\n"
    "Are you sure?{Press}";

char const gText_Supermarket_PurchaseMorePrompt[] =
    "Do you need anything else?{Press}";

char const gText_Supermarket_EquipmentDelivery[] =
    "Thank you very much.{Press}\p"
    "Wait a minute.\r\n"
    "Your Rucksack is full.\r\n"
    "I'll have it delivered.{Press}";

char const gText_Supermarket_DeliveryPartial[] =
    "Thank you very much.{Press}\p"
    "Wait.\r\n"
#ifdef BUGFIX
    "You can't carry it all.\r\n"
    "I'll send the rest.{Press}";
#else
    "You can't carry any more.\r\n"
    "I'll have it delivered.{Press}";
#endif
