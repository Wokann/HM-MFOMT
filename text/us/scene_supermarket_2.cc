#include "scene_supermarket.hh"

char const gText_Supermarket_FoodDelivery[] =
    "Thank you very much.{Press}\p"
    "Wait.\r\n"
    "Your Rucksack is full.\r\n"
    "I'll have it delivered.{Press}";

#ifdef UNIFY_REGIONS
char const gText_Supermarket_FoodDelivery_2[] =
    "Thank you very much.{Press}\p"
    "Wait.\r\n"
    "You can't carry it all.\r\n"
    "I'll send the rest.{Press}";
#endif

char const gText_Supermarket_FoodPurchaseConfirmation[] =
    "Are you sure?{Press}";
