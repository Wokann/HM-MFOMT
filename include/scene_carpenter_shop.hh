#ifndef SCENE_CARPENTER_SHOP_HH
#define SCENE_CARPENTER_SHOP_HH

#include "config.h"
#include "scene.hh"
#include "smart_ptr.hh"

#include "gotz.hh"
#include "shop_common.hh"
#include "ui_text_rows.hh"
#include "utility/fixed_str.hh"

enum CarpenterShopProduct {
    CARPENTER_BUY_LUMBER = 0,
    CARPENTER_BUY_GOLDEN_LUMBER = 1,
    CARPENTER_FIRST_HOUSE_EXTENSION = 2,
    CARPENTER_SECOND_HOUSE_EXTENSION = 3,
    CARPENTER_ADD_BATHTUB = 4,
    CARPENTER_EXPAND_COOP = 5,
    CARPENTER_EXPAND_BARN = 6,
    CARPENTER_BUILD_TOWN_COTTAGE = 7,
    CARPENTER_REMODEL_WINDOW = 8,
    CARPENTER_REMODEL_DOGHOUSE = 9,
    CARPENTER_REMODEL_MAILBOX = 10,
    CARPENTER_WINDOW_WITH_SHUTTERS = 11,
    CARPENTER_WINDOW_WITHOUT_SHUTTERS = 12,
    CARPENTER_ROUND_WINDOW = 13,
    CARPENTER_RED_DOGHOUSE = 14,
    CARPENTER_BLUE_DOGHOUSE = 15,
    CARPENTER_STRANGE_DOGHOUSE = 16,
    CARPENTER_RED_MAILBOX = 17,
    CARPENTER_BLUE_MAILBOX = 18,
    CARPENTER_STRANGE_MAILBOX = 19,
    CARPENTER_PRODUCT_COUNT,
};

enum { CARPENTER_REMODEL_CHOICE_COUNT = 3 };

enum CarpenterShopPhase {
    CARPENTER_SELECT_PRODUCT,
    CARPENTER_SELECT_REMODEL,
    CARPENTER_CHOOSE_QUANTITY,
    CARPENTER_CLOSE_MAIN_MESSAGE,
    CARPENTER_CLOSE_REMODEL_MESSAGE,
    CARPENTER_REBUILD_MAIN_CATALOG,
    CARPENTER_OFFER_CONSTRUCTION,
    CARPENTER_CONFIRM_CONSTRUCTION,
    CARPENTER_OFFER_REMODEL,
    CARPENTER_CONFIRM_REMODEL,
    CARPENTER_OFFER_MORE,
    CARPENTER_LEAVE_SHOP,
};

#pragma interface "scene_carpenter_shop.hh"

struct GameStateSaveImage;

typedef UiTextTileBuffer<18> CarpenterShopLabelTiles;

struct CarpenterShopSceneCore;

struct CarpenterShopScene : AScene {
    CarpenterShopScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~CarpenterShopScene();
    virtual SceneTransitionOwner Run();

    SmartPtr<CarpenterShopSceneCore> core;
    SceneTransitionOwner continuation;
};

struct CarpenterShopSceneCore : ShopScreenCore {
    CarpenterShopSceneCore(GameStateSaveImage * image);
    virtual ~CarpenterShopSceneCore();
    // The returned tile row becomes the scroll area's bottom limit.
    i32 DrawCatalog();
    i32 DrawRemodelChoices(i32 category);
    void UpdateDescription(u32 selection);
    void Run();

    FixedStr<99> quantity_description;
    i32 phase;
    bool has_purchased;
    ShopScreenList<u32, CARPENTER_REMODEL_CHOICE_COUNT> remodel_catalog;
    CarpenterShopLabelTiles label_tiles[CARPENTER_PRODUCT_COUNT];
    FixedStr<127> remodel_description;
    bool lumber_bin_was_full;
};

// The catalog includes stock, construction jobs and remodel menu entries.
struct CarpenterCatalogEntry
{
    char const * menu_text;
    u32 gold_cost;
    u32 lumber_cost;
    Gotz::Construction construction;
    char const * detail_text;
};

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
#if defined(REGION_US) && !defined(UNIFY_REGIONS)
extern char const gText_Carpenter_AreYouSureNow_2[];
#endif
extern char const gText_Carpenter_NeedAnythingMore[];
extern char const gText_Carpenter_InitialPageBreak[];

extern CarpenterCatalogEntry const gCarpenterCatalog[CARPENTER_PRODUCT_COUNT];

#endif // SCENE_CARPENTER_SHOP_HH
