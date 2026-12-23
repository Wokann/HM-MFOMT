#include "config.h"
#include "scene_yodel_ranch_shop.hh"

char const gText_LivestockShop_PageBreak[] =
    "\p";

char const gText_LivestockShop_StatusSick[] =
    "　　　Sick　  ";

char const gText_LivestockShop_StatusUnhappy[] =
    "　　　Unhappy ";

char const gText_LivestockShop_StatusHealthy[] =
    "　　　Healthy ";

char const gText_LivestockShop_StatusSpacer[] =
    " ";

#ifdef BUGFIX
char const gText_LivestockShop_AgeSingular[] =
    " year old\r\n"
    "　　　　　    ";

#endif
char const gText_LivestockShop_Age[] =
#ifdef BUGFIX
    " years old\r\n"
#else
    "years old\r\n"
#endif
    "　　　　　    ";

char const gText_LivestockShop_Spring[] =
    "Spring";

char const gText_LivestockShop_Summer[] =
    "Summer";

char const gText_LivestockShop_Autumn[] =
    "Fall";

char const gText_LivestockShop_Winter[] =
    "Winter";

char const gText_LivestockShop_DailySellingPrice[] =
    "D\r\nSelling Price　 ";

char const gText_LivestockShop_Currency[] =
    "G";

#ifndef UNIFY_REGIONS
char const gText_LivestockShop_SecondaryStatusSick[] =
    "　　　Sick  　";

char const gText_LivestockShop_SecondaryAge[] =
    "years old \r\n　　　　　    ";
#endif

char const gText_LivestockShop_SecondaryDailySellingPrice[] =
    "D \r\nSelling Price　　 ";

char const gText_LivestockShop_InsufficientGold[] =
    "You don't have enough gold!{Press}";

char const gText_LivestockShop_FeedBinFull[] =
    "The Feed Bin is already\r\n"
    "full, don't you know...{Press}";

char const gText_LivestockShop_BlankLinePair[] =
    "\r\n"
    "\r\n";

char const gText_LivestockShop_InventoryFull[] =
    "You can't hold \r\n"
    "anything else! {Press}";

char const gText_LivestockShop_BarnFull[] =
    "The Barn is full...!{Press}";

char const gText_LivestockShop_NameAnimalPrompt[] =
    "Will you do the naming\r\n"
    "for me?{Press}";

char const gText_LivestockShop_NoCowsToSell[] =
    "There are no cows to sell\r\n"
    "right now...{Press}";

char const gText_LivestockShop_NoSheepToSell[] =
    "There are no sheep to sell\r\n"
    "right now...{Press}";

char const gText_LivestockShop_ComeAgain[] =
    "Just let me know if you\r\n"
    "want to buy anything, now.{Press}";

char const gText_LivestockShop_PurchaseConfirmation[] =
    "You're sure now?{Press}";

char const gText_LivestockShop_PricePromptPrefix[] =
    "How about ";

char const gText_LivestockShop_PricePromptSuffix[] =
    "G?";

char const gText_LivestockShop_Yes[] =
    "Yes";

char const gText_LivestockShop_No[] =
    "No";

char const gText_LivestockShop_FeedPurchaseComplete[] =
    "I'll put this Fodder\r\n"
    "in the Silo, now.{Press}";

char const gText_LivestockShop_PurchaseDeliveryPartial[] =
    "Come any time.{Press}\p"
    "Since you can't hold\r\n"
    "all of this, I'll deliver\r\n"
    "it, OK?{Press}";

char const gText_LivestockShop_PurchaseDeliveryAll[] =
    "Come any time.{Press}\p"
    "Since you can't hold\r\n"
    "anything else, I'll deliver\r\n"
    "it, OK?{Press}";

char const gText_LivestockShop_PurchaseComplete[] =
    "Come any time.{Press}";

char const gText_LivestockShop_AnimalPurchaseComplete[] =
    "I'll put 'er in the barn \r\n"
    "for you. Thanks!{Press}";

char const gText_LivestockShop_PurchaseMorePrompt[] =
    "Not interested in anything\r\n"
    "else?{Press}";

char const gText_LivestockShop_AnimalSalePrefix[] =
#ifdef BUGFIX
    "Alright...{Press}\p"
    "Then, I'll take it from\r\n";
#else
    "Alright...{Press}\p"
    "I'll bring this one with\r\n";
#endif

char const gText_LivestockShop_AnimalDelivery[] =
#ifdef BUGFIX
    " Farm's barn.{Press}";
#else
    "me now,then. Don't forget\r\n";
#endif

#ifndef BUGFIX
char const gText_LivestockShop_AnimalDelivery_2[] =
    " to come tomorrow{Press}";
#endif
