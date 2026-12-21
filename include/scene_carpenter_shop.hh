#ifndef SCENE_CARPENTER_SHOP_HH
#define SCENE_CARPENTER_SHOP_HH

#include "prelude.h"
#include "gotz.hh"

struct CarpenterCatalogEntry
{
    char const * menu_text;
    u32 gold_cost;
    u32 lumber_cost;
    Gotz::Construction construction;
    char const * detail_text;
};

extern CarpenterCatalogEntry const gCarpenterCatalog[];

extern char const gText_Carpenter_Lumber[];
extern char const gText_Carpenter_GoldenLumber[];
extern char const gText_Carpenter_HouseExtension[];
extern char const gText_Carpenter_HouseExtensionFirstCost[];
extern char const gText_Carpenter_HouseExtensionSecondCost[];
extern char const gText_Carpenter_AddBathtub[];
extern char const gText_Carpenter_BathtubCost[];
extern char const gText_Carpenter_ExpandChickenCoop[];
extern char const gText_Carpenter_ChickenCoopCost[];
extern char const gText_Carpenter_ExpandBarn[];
extern char const gText_Carpenter_BarnCost[];
extern char const gText_Carpenter_BuildVacationHouse[];
extern char const gText_Carpenter_VacationHouseCost[];
extern char const gText_Carpenter_RemodelWindow[];
extern char const gText_Carpenter_Rebuild[];
extern char const gText_Carpenter_RemodelDoghouse[];
extern char const gText_Carpenter_RemodelMailbox[];
extern char const gText_Carpenter_SquareWindowWithShutters[];
extern char const gText_Carpenter_WindowCost[];
extern char const gText_Carpenter_SquareWindowWithoutShutters[];
extern char const gText_Carpenter_RoundWindow[];
extern char const gText_Carpenter_RedDoghouse[];
extern char const gText_Carpenter_DoghouseCost[];
extern char const gText_Carpenter_BlueDoghouse[];
extern char const gText_Carpenter_StrangeDoghouse[];
extern char const gText_Carpenter_RedMailbox[];
extern char const gText_Carpenter_MailboxCost[];
extern char const gText_Carpenter_BlueMailbox[];
extern char const gText_Carpenter_StrangeMailbox[];
extern char const gText_Carpenter_RebuildRequirements[];
extern char const gText_Carpenter_InsufficientGold[];
extern char const gText_Carpenter_LumberBinFull[];
extern char const gText_Carpenter_LumberHeader[];
extern char const gText_Carpenter_EquipmentFull[];
extern char const gText_Carpenter_GoldenLumberHeader[];
extern char const gText_Carpenter_CannotAcceptAnotherJob[];
extern char const gText_Carpenter_InsufficientLumber[];
extern char const gText_Carpenter_ThreeDayConfirmation[];
extern char const gText_Carpenter_NeedAnythingElse[];
extern char const gText_Carpenter_AreYouSureNow[];
extern char const gText_Carpenter_SameCurrentShape[];
extern char const gText_Carpenter_StoreLumber[];
extern char const gText_Carpenter_DeliveryAll[];
extern char const gText_Carpenter_DeliverySome[];
extern char const gText_Carpenter_PurchaseComplete[];
extern char const gText_Carpenter_Build[];
extern char const gText_Carpenter_DontBuild[];
extern char const gText_Carpenter_Upgrade[];
extern char const gText_Carpenter_DontUpgrade[];
extern char const gText_Carpenter_StartUpgradeTomorrow[];
extern char const gText_Carpenter_AreYouSureNow_2[];
extern char const gText_Carpenter_NeedAnythingMore[];
extern char const gText_Carpenter_InitialPageBreak[];

#endif // SCENE_CARPENTER_SHOP_HH
