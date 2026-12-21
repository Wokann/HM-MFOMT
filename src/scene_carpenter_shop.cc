#include "scene_carpenter_shop.hh"

extern char const gCarpenterBadAlloc[] = "bad_alloc";

#include FOMT_TEXT_INCLUDE(scene_carpenter_shop_1.cc)

CarpenterCatalogEntry const gCarpenterCatalog[] = {
    { gText_Carpenter_Lumber                     , 50       , 0  , Gotz::CONSTRUCTION_NONE                   , nullptr },
    { gText_Carpenter_GoldenLumber               , 100000   , 0  , Gotz::CONSTRUCTION_NONE                   , nullptr },
    { gText_Carpenter_HouseExtension             , 3000     , 200, Gotz::CONSTRUCTION_UPGRADE_FARMHOUSE      , gText_Carpenter_HouseExtensionFirstCost },
    { gText_Carpenter_HouseExtension             , 10000    , 700, Gotz::CONSTRUCTION_UPGRADE_FARMHOUSE      , gText_Carpenter_HouseExtensionSecondCost },
    { gText_Carpenter_AddBathtub                 , 30000    , 580, Gotz::CONSTRUCTION_UPGRADE_FARMHOUSE      , gText_Carpenter_BathtubCost },
    { gText_Carpenter_ExpandChickenCoop          , 5000     , 420, Gotz::CONSTRUCTION_UPGRADE_COOP           , gText_Carpenter_ChickenCoopCost },
    { gText_Carpenter_ExpandBarn                 , 6800     , 500, Gotz::CONSTRUCTION_UPGRADE_BARN           , gText_Carpenter_BarnCost },
#if defined(REGION_JP)
    { gText_Carpenter_BuildVacationHouse         , 10000000 , 999, Gotz::CONSTRUCTION_BUILD_TOWN_COTTAGE     , gText_Carpenter_VacationHouseCost },
#elif defined(REGION_US)
    { gText_Carpenter_BuildVacationHouse         , 100000000, 999, Gotz::CONSTRUCTION_BUILD_TOWN_COTTAGE     , gText_Carpenter_VacationHouseCost },
#endif
    { gText_Carpenter_RemodelWindow              , 0        , 0  , Gotz::CONSTRUCTION_NONE                   , gText_Carpenter_Rebuild },
    { gText_Carpenter_RemodelDoghouse            , 0        , 0  , Gotz::CONSTRUCTION_NONE                   , gText_Carpenter_Rebuild },
    { gText_Carpenter_RemodelMailbox             , 0        , 0  , Gotz::CONSTRUCTION_NONE                   , gText_Carpenter_Rebuild },
    { gText_Carpenter_SquareWindowWithShutters   , 25000    , 300, Gotz::CONSTRUCTION_WINDOW_WITH_SHUTTERS   , gText_Carpenter_WindowCost },
    { gText_Carpenter_SquareWindowWithoutShutters, 25000    , 300, Gotz::CONSTRUCTION_WINDOW_WITHOUT_SHUTTERS, gText_Carpenter_WindowCost },
    { gText_Carpenter_RoundWindow                , 25000    , 300, Gotz::CONSTRUCTION_ROUND_WINDOW           , gText_Carpenter_WindowCost },
    { gText_Carpenter_RedDoghouse                , 20000    , 500, Gotz::CONSTRUCTION_RED_DOGHOUSE           , gText_Carpenter_DoghouseCost },
    { gText_Carpenter_BlueDoghouse               , 20000    , 500, Gotz::CONSTRUCTION_BLUE_DOGHOUSE          , gText_Carpenter_DoghouseCost },
    { gText_Carpenter_StrangeDoghouse            , 20000    , 500, Gotz::CONSTRUCTION_STRANGE_DOGHOUSE       , gText_Carpenter_DoghouseCost },
    { gText_Carpenter_RedMailbox                 , 10000    , 200, Gotz::CONSTRUCTION_RED_MAILBOX            , gText_Carpenter_MailboxCost },
    { gText_Carpenter_BlueMailbox                , 10000    , 200, Gotz::CONSTRUCTION_BLUE_MAILBOX           , gText_Carpenter_MailboxCost },
    { gText_Carpenter_StrangeMailbox             , 10000    , 200, Gotz::CONSTRUCTION_STRANGE_MAILBOX        , gText_Carpenter_MailboxCost },
};

#include FOMT_TEXT_INCLUDE(scene_carpenter_shop_2.cc)
