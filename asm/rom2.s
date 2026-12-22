    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_10ScrollMenu
__vt_10ScrollMenu:
    .incbin "baserom_jp.gba", 0xEFBC8, 0xEFBD8 - 0xEFBC8
    .global __vt_14ScrollMenuPage
__vt_14ScrollMenuPage:
    .incbin "baserom_jp.gba", 0xEFBD8, 0xEFBE8 - 0xEFBD8
    .global __vt_16StaffCreditsCore
__vt_16StaffCreditsCore:
    .incbin "baserom_jp.gba", 0xEFBE8, 0xEFBF4 - 0xEFBE8
    .global __vt_17StaffCreditsScene
__vt_17StaffCreditsScene:
    .incbin "baserom_jp.gba", 0xEFBF4, 0xEFC04 - 0xEFBF4
    .global __vt_13TownMapUiCore
__vt_13TownMapUiCore:
    .incbin "baserom_jp.gba", 0xEFC04, 0xEFC10 - 0xEFC04
    .global __vt_14TownMapUiScene
__vt_14TownMapUiScene:
    .incbin "baserom_jp.gba", 0xEFC10, 0xEFC20 - 0xEFC10
    .global __vt_22ReferencePageSceneCore
__vt_22ReferencePageSceneCore:
    .incbin "baserom_jp.gba", 0xEFC20, 0xEFC2C - 0xEFC20
    .global __vt_18ReferencePageScene
__vt_18ReferencePageScene:
    .incbin "baserom_jp.gba", 0xEFC2C, 0xEFC3C - 0xEFC2C
    .global __vt_24PoultryFarmShopSceneCore
__vt_24PoultryFarmShopSceneCore:
    .incbin "baserom_jp.gba", 0xEFC3C, 0xEFC48 - 0xEFC3C
    .global __vt_20PoultryFarmShopScene
__vt_20PoultryFarmShopScene:
    .incbin "baserom_jp.gba", 0xEFC48, 0xEFC58 - 0xEFC48
    .global __vt_28SupermarketPurchaseSceneCore
__vt_28SupermarketPurchaseSceneCore:
    .incbin "baserom_jp.gba", 0xEFC58, 0xEFC64 - 0xEFC58
    .global __vt_20SupermarketSceneCore
__vt_20SupermarketSceneCore:
    .incbin "baserom_jp.gba", 0xEFC64, 0xEFC70 - 0xEFC64
    .global __vt_24SupermarketPurchaseScene
__vt_24SupermarketPurchaseScene:
    .incbin "baserom_jp.gba", 0xEFC70, 0xEFC80 - 0xEFC70
    .global __vt_16SupermarketScene
__vt_16SupermarketScene:
    .incbin "baserom_jp.gba", 0xEFC80, 0xEFC90 - 0xEFC80
    .global __vt_19ClinicShopSceneCore
__vt_19ClinicShopSceneCore:
    .incbin "baserom_jp.gba", 0xEFC90, 0xEFC9C - 0xEFC90
    .global __vt_15ClinicShopScene
__vt_15ClinicShopScene:
    .incbin "baserom_jp.gba", 0xEFC9C, 0xEFCAC - 0xEFC9C
    .global __vt_16InnShopSceneCore
__vt_16InnShopSceneCore:
    .incbin "baserom_jp.gba", 0xEFCAC, 0xEFCB8 - 0xEFCAC
    .global __vt_12InnShopScene
__vt_12InnShopScene:
    .incbin "baserom_jp.gba", 0xEFCB8, 0xEFCC8 - 0xEFCB8
    .global __vt_16WonShopSceneCore
__vt_16WonShopSceneCore:
    .incbin "baserom_jp.gba", 0xEFCC8, 0xEFCD4 - 0xEFCC8
    .global __vt_12WonShopScene
__vt_12WonShopScene:
    .incbin "baserom_jp.gba", 0xEFCD4, 0xEFCE4 - 0xEFCD4
    .global __vt_19WineryShopSceneCore
__vt_19WineryShopSceneCore:
    .incbin "baserom_jp.gba", 0xEFCE4, 0xEFCF0 - 0xEFCE4
    .global __vt_15WineryShopScene
__vt_15WineryShopScene:
    .incbin "baserom_jp.gba", 0xEFCF0, 0xEFD00 - 0xEFCF0
    .global __vt_28SpecialMerchantShopSceneCore
__vt_28SpecialMerchantShopSceneCore:
    .incbin "baserom_jp.gba", 0xEFD00, 0xEFD0C - 0xEFD00
    .global __vt_24SpecialMerchantShopScene
__vt_24SpecialMerchantShopScene:
    .incbin "baserom_jp.gba", 0xEFD0C, 0xEFD1C - 0xEFD0C
    .global __vt_22BeachCafeShopSceneCore
__vt_22BeachCafeShopSceneCore:
    .incbin "baserom_jp.gba", 0xEFD1C, 0xEFD28 - 0xEFD1C
    .global __vt_18BeachCafeShopScene
__vt_18BeachCafeShopScene:
    .incbin "baserom_jp.gba", 0xEFD28, 0xEFD38 - 0xEFD28
    .global __vt_23BlacksmithShopSceneCore
__vt_23BlacksmithShopSceneCore:
    .incbin "baserom_jp.gba", 0xEFD38, 0xEFD44 - 0xEFD38
    .global __vt_30BlacksmithShopResultTransition
__vt_30BlacksmithShopResultTransition:
    .incbin "baserom_jp.gba", 0xEFD44, 0xEFD54 - 0xEFD44
    .global __vt_19BlacksmithShopScene
__vt_19BlacksmithShopScene:
    .incbin "baserom_jp.gba", 0xEFD54, 0xEFD64 - 0xEFD54
    .global __vt_22CarpenterShopSceneCore
__vt_22CarpenterShopSceneCore:
    .incbin "baserom_jp.gba", 0xEFD64, 0xEFD70 - 0xEFD64
    .global __vt_18CarpenterShopScene
__vt_18CarpenterShopScene:
    .incbin "baserom_jp.gba", 0xEFD70, 0xEFD80 - 0xEFD70
    .global __vt_23YodelRanchShopSceneCore
__vt_23YodelRanchShopSceneCore:
    .incbin "baserom_jp.gba", 0xEFD80, 0xEFD8C - 0xEFD80
    .global __vt_19YodelRanchShopScene
__vt_19YodelRanchShopScene:
    .incbin "baserom_jp.gba", 0xEFD8C, 0xEFD9C - 0xEFD8C
    .global __vt_21RefrigeratorSceneCore
__vt_21RefrigeratorSceneCore:
    .incbin "baserom_jp.gba", 0xEFD9C, 0xEFDA8 - 0xEFD9C
    .global __vt_17RefrigeratorScene
__vt_17RefrigeratorScene:
    .incbin "baserom_jp.gba", 0xEFDA8, 0xEFDB8 - 0xEFDA8
    .global __vt_16RucksackMenuCore
__vt_16RucksackMenuCore:
    .incbin "baserom_jp.gba", 0xEFDB8, 0xEFDC4 - 0xEFDB8
    .global __vt_17RucksackMenuScene
__vt_17RucksackMenuScene:
    .incbin "baserom_jp.gba", 0xEFDC4, 0xEFDD4 - 0xEFDC4
    .global __vt_14ShelfSceneCore
__vt_14ShelfSceneCore:
    .incbin "baserom_jp.gba", 0xEFDD4, 0xEFDE0 - 0xEFDD4
    .global __vt_10ShelfScene
__vt_10ShelfScene:
    .incbin "baserom_jp.gba", 0xEFDE0, 0xEFDF0 - 0xEFDE0
    .global __vt_18ToolChestSceneCore
__vt_18ToolChestSceneCore:
    .incbin "baserom_jp.gba", 0xEFDF0, 0xEFDFC - 0xEFDF0
    .global __vt_14ToolChestScene
__vt_14ToolChestScene:
    .incbin "baserom_jp.gba", 0xEFDFC, 0xEFE0C - 0xEFDFC
    .global __vt_29BlacksmithShopResultSceneCore
__vt_29BlacksmithShopResultSceneCore:
    .incbin "baserom_jp.gba", 0xEFE0C, 0xEFE18 - 0xEFE0C
    .global __vt_25BlacksmithShopResultScene
__vt_25BlacksmithShopResultScene:
    .incbin "baserom_jp.gba", 0xEFE18, 0xEFE28 - 0xEFE18
    .global __vt_21GiftWrappingSceneCore
__vt_21GiftWrappingSceneCore:
    .incbin "baserom_jp.gba", 0xEFE28, 0xEFE34 - 0xEFE28
    .global __vt_17GiftWrappingScene
__vt_17GiftWrappingScene:
    .incbin "baserom_jp.gba", 0xEFE34, 0xEFE44 - 0xEFE34
    .global __vt_18GameCubeLinkUiCore.18JoyBusLinkProtocol
__vt_18GameCubeLinkUiCore.18JoyBusLinkProtocol:
    .incbin "baserom_jp.gba", 0xEFE44, 0xEFF50 - 0xEFE44
    .global __vt_18GameCubeLinkUiCore
__vt_18GameCubeLinkUiCore:
    .incbin "baserom_jp.gba", 0xEFF50, 0xEFF5C - 0xEFF50
    .global __vt_18JoyBusLinkProtocol
__vt_18JoyBusLinkProtocol:
    .incbin "baserom_jp.gba", 0xEFF5C, 0xF0068 - 0xEFF5C
    .global __vt_19GameCubeLinkUiScene
__vt_19GameCubeLinkUiScene:
    .incbin "baserom_jp.gba", 0xF0068, 0xF0078 - 0xF0068
    .global __vt_17LinkBlockProtocol
__vt_17LinkBlockProtocol:
    .incbin "baserom_jp.gba", 0xF0078, 0xF017C - 0xF0078
    .global __vt_16LinkWordProtocol
__vt_16LinkWordProtocol:
    .incbin "baserom_jp.gba", 0xF017C, 0xF0280 - 0xF017C
    .global __vt_16CookingSceneCore
__vt_16CookingSceneCore:
    .incbin "baserom_jp.gba", 0xF0280, 0xF028C - 0xF0280
    .global __vt_20CookingTextVariables
__vt_20CookingTextVariables:
    .incbin "baserom_jp.gba", 0xF028C, 0xF029C - 0xF028C
    .global __vt_12CookingScene
__vt_12CookingScene:
    .incbin "baserom_jp.gba", 0xF029C, 0xF02AC - 0xF029C
    .global __vt_17CalendarSceneCore
__vt_17CalendarSceneCore:
    .incbin "baserom_jp.gba", 0xF02AC, 0xF02B8 - 0xF02AC
    .global __vt_21CalendarTextVariables
__vt_21CalendarTextVariables:
    .incbin "baserom_jp.gba", 0xF02B8, 0xF02C8 - 0xF02B8
    .global __vt_13CalendarScene
__vt_13CalendarScene:
    .incbin "baserom_jp.gba", 0xF02C8, 0xF02D8 - 0xF02C8
    .global __vt_26HarvestSpriteWateringScene
__vt_26HarvestSpriteWateringScene:
    .incbin "baserom_jp.gba", 0xF02D8, 0xF02E8 - 0xF02D8
    .global __vt_28HarvestSpriteHarvestingScene
__vt_28HarvestSpriteHarvestingScene:
    .incbin "baserom_jp.gba", 0xF02E8, 0xF02F8 - 0xF02E8
    .global __vt_28HarvestSpriteAnimalCareScene
__vt_28HarvestSpriteAnimalCareScene:
    .incbin "baserom_jp.gba", 0xF02F8, 0xF0308 - 0xF02F8
    .global __vt_27ChickenFestivalContestScene
__vt_27ChickenFestivalContestScene:
    .incbin "baserom_jp.gba", 0xF0308, 0xF0318 - 0xF0308
    .global __vt_19SavedNameEntryScene
__vt_19SavedNameEntryScene:
    .incbin "baserom_jp.gba", 0xF0318, 0xF0328 - 0xF0318
    .global __vt_19GameSceneSpriteBase
__vt_19GameSceneSpriteBase:
    .incbin "baserom_jp.gba", 0xF0328, 0xF0334 - 0xF0328
    .global __vt_17GameSceneWorldMap
__vt_17GameSceneWorldMap:
    .incbin "baserom_jp.gba", 0xF0334, 0xF035C - 0xF0334
    .global __vt_25MapViewportTilemapCommand
__vt_25MapViewportTilemapCommand:
    .incbin "baserom_jp.gba", 0xF035C, 0xF036C - 0xF035C
    .global __vt_17GameSceneSavedMap
__vt_17GameSceneSavedMap:
    .incbin "baserom_jp.gba", 0xF036C, 0xF0394 - 0xF036C
    .global __vt_20FarmingTutorialWorld
__vt_20FarmingTutorialWorld:
    .incbin "baserom_jp.gba", 0xF0394, 0xF0454 - 0xF0394
    .global __vt_20FarmingTutorialActor
__vt_20FarmingTutorialActor:
    .incbin "baserom_jp.gba", 0xF0454, 0xF0490 - 0xF0454
    .global __vt_24FarmingTutorialWorldBase
__vt_24FarmingTutorialWorldBase:
    .incbin "baserom_jp.gba", 0xF0490, 0xF0550 - 0xF0490
    .global __vt_27HarvestSpriteAnimalCareCore
__vt_27HarvestSpriteAnimalCareCore:
    .incbin "baserom_jp.gba", 0xF0550, 0xF055C - 0xF0550
    .global __vt_30HarvestSpriteAnimalCareUiScene
__vt_30HarvestSpriteAnimalCareUiScene:
    .incbin "baserom_jp.gba", 0xF055C, 0xF056C - 0xF055C
    .global __vt_27ChickenFestivalMinigameCore
__vt_27ChickenFestivalMinigameCore:
    .incbin "baserom_jp.gba", 0xF056C, 0xF0578 - 0xF056C
    .global __vt_28ChickenFestivalMinigameScene
__vt_28ChickenFestivalMinigameScene:
    .incbin "baserom_jp.gba", 0xF0578, 0xF0588 - 0xF0578
    .global __vt_27HarvestSpriteHarvestingCore
__vt_27HarvestSpriteHarvestingCore:
    .incbin "baserom_jp.gba", 0xF0588, 0xF0594 - 0xF0588
    .global __vt_30HarvestSpriteHarvestingUiScene
__vt_30HarvestSpriteHarvestingUiScene:
    .incbin "baserom_jp.gba", 0xF0594, 0xF05A4 - 0xF0594
    .global __vt_25HarvestSpriteWateringCore
__vt_25HarvestSpriteWateringCore:
    .incbin "baserom_jp.gba", 0xF05A4, 0xF05B0 - 0xF05A4
    .global __vt_28HarvestSpriteWateringUiScene
__vt_28HarvestSpriteWateringUiScene:
    .incbin "baserom_jp.gba", 0xF05B0, 0xF05C0 - 0xF05B0
    .global __vt_14ShopScreenCore
__vt_14ShopScreenCore:
    .incbin "baserom_jp.gba", 0xF05C0, 0xF05F0 - 0xF05C0
    .global __vt_23GameSceneMenuCorePrefix
__vt_23GameSceneMenuCorePrefix:
    .incbin "baserom_jp.gba", 0xF05F0, 0xF05FC - 0xF05F0
    .global __vt_19GameMenuSpritePanel
__vt_19GameMenuSpritePanel:
    .incbin "baserom_jp.gba", 0xF05FC, 0xF060C - 0xF05FC
    .global __vt_20GameMenuTilemapPanel
__vt_20GameMenuTilemapPanel:
    .incbin "baserom_jp.gba", 0xF060C, 0xF061C - 0xF060C
    .global __vt_13GameMenuPanel
__vt_13GameMenuPanel:
    .incbin "baserom_jp.gba", 0xF061C, 0xF062C - 0xF061C
    .global __vt_26GameSceneMenuSelectionCore
__vt_26GameSceneMenuSelectionCore:
    .incbin "baserom_jp.gba", 0xF062C, 0xF0638 - 0xF062C
    .global __vt_18FarmingTutorialMap
__vt_18FarmingTutorialMap:
    .incbin "baserom_jp.gba", 0xF0638, 0xF0660 - 0xF0638
.else
    .global __vt_10ScrollMenu
__vt_10ScrollMenu:
    .incbin "baserom_us.gba", 0xF00C8, 0xF00D8 - 0xF00C8
    .global __vt_14ScrollMenuPage
__vt_14ScrollMenuPage:
    .incbin "baserom_us.gba", 0xF00D8, 0xF00E8 - 0xF00D8
    .global __vt_16StaffCreditsCore
__vt_16StaffCreditsCore:
    .incbin "baserom_us.gba", 0xF00E8, 0xF00F4 - 0xF00E8
    .global __vt_17StaffCreditsScene
__vt_17StaffCreditsScene:
    .incbin "baserom_us.gba", 0xF00F4, 0xF0104 - 0xF00F4
    .global __vt_13TownMapUiCore
__vt_13TownMapUiCore:
    .incbin "baserom_us.gba", 0xF0104, 0xF0110 - 0xF0104
    .global __vt_14TownMapUiScene
__vt_14TownMapUiScene:
    .incbin "baserom_us.gba", 0xF0110, 0xF0120 - 0xF0110
    .global __vt_22ReferencePageSceneCore
__vt_22ReferencePageSceneCore:
    .incbin "baserom_us.gba", 0xF0120, 0xF012C - 0xF0120
    .global __vt_18ReferencePageScene
__vt_18ReferencePageScene:
    .incbin "baserom_us.gba", 0xF012C, 0xF013C - 0xF012C
    .global __vt_24PoultryFarmShopSceneCore
__vt_24PoultryFarmShopSceneCore:
    .incbin "baserom_us.gba", 0xF013C, 0xF0148 - 0xF013C
    .global __vt_20PoultryFarmShopScene
__vt_20PoultryFarmShopScene:
    .incbin "baserom_us.gba", 0xF0148, 0xF0158 - 0xF0148
    .global __vt_28SupermarketPurchaseSceneCore
__vt_28SupermarketPurchaseSceneCore:
    .incbin "baserom_us.gba", 0xF0158, 0xF0164 - 0xF0158
    .global __vt_20SupermarketSceneCore
__vt_20SupermarketSceneCore:
    .incbin "baserom_us.gba", 0xF0164, 0xF0170 - 0xF0164
    .global __vt_24SupermarketPurchaseScene
__vt_24SupermarketPurchaseScene:
    .incbin "baserom_us.gba", 0xF0170, 0xF0180 - 0xF0170
    .global __vt_16SupermarketScene
__vt_16SupermarketScene:
    .incbin "baserom_us.gba", 0xF0180, 0xF0190 - 0xF0180
    .global __vt_19ClinicShopSceneCore
__vt_19ClinicShopSceneCore:
    .incbin "baserom_us.gba", 0xF0190, 0xF019C - 0xF0190
    .global __vt_15ClinicShopScene
__vt_15ClinicShopScene:
    .incbin "baserom_us.gba", 0xF019C, 0xF01AC - 0xF019C
    .global __vt_16InnShopSceneCore
__vt_16InnShopSceneCore:
    .incbin "baserom_us.gba", 0xF01AC, 0xF01B8 - 0xF01AC
    .global __vt_12InnShopScene
__vt_12InnShopScene:
    .incbin "baserom_us.gba", 0xF01B8, 0xF01C8 - 0xF01B8
    .global __vt_16WonShopSceneCore
__vt_16WonShopSceneCore:
    .incbin "baserom_us.gba", 0xF01C8, 0xF01D4 - 0xF01C8
    .global __vt_12WonShopScene
__vt_12WonShopScene:
    .incbin "baserom_us.gba", 0xF01D4, 0xF01E4 - 0xF01D4
    .global __vt_19WineryShopSceneCore
__vt_19WineryShopSceneCore:
    .incbin "baserom_us.gba", 0xF01E4, 0xF01F0 - 0xF01E4
    .global __vt_15WineryShopScene
__vt_15WineryShopScene:
    .incbin "baserom_us.gba", 0xF01F0, 0xF0200 - 0xF01F0
    .global __vt_28SpecialMerchantShopSceneCore
__vt_28SpecialMerchantShopSceneCore:
    .incbin "baserom_us.gba", 0xF0200, 0xF020C - 0xF0200
    .global __vt_24SpecialMerchantShopScene
__vt_24SpecialMerchantShopScene:
    .incbin "baserom_us.gba", 0xF020C, 0xF021C - 0xF020C
    .global __vt_22BeachCafeShopSceneCore
__vt_22BeachCafeShopSceneCore:
    .incbin "baserom_us.gba", 0xF021C, 0xF0228 - 0xF021C
    .global __vt_18BeachCafeShopScene
__vt_18BeachCafeShopScene:
    .incbin "baserom_us.gba", 0xF0228, 0xF0238 - 0xF0228
    .global __vt_23BlacksmithShopSceneCore
__vt_23BlacksmithShopSceneCore:
    .incbin "baserom_us.gba", 0xF0238, 0xF0244 - 0xF0238
    .global __vt_30BlacksmithShopResultTransition
__vt_30BlacksmithShopResultTransition:
    .incbin "baserom_us.gba", 0xF0244, 0xF0254 - 0xF0244
    .global __vt_19BlacksmithShopScene
__vt_19BlacksmithShopScene:
    .incbin "baserom_us.gba", 0xF0254, 0xF0264 - 0xF0254
    .global __vt_22CarpenterShopSceneCore
__vt_22CarpenterShopSceneCore:
    .incbin "baserom_us.gba", 0xF0264, 0xF0270 - 0xF0264
    .global __vt_18CarpenterShopScene
__vt_18CarpenterShopScene:
    .incbin "baserom_us.gba", 0xF0270, 0xF0280 - 0xF0270
    .global __vt_23YodelRanchShopSceneCore
__vt_23YodelRanchShopSceneCore:
    .incbin "baserom_us.gba", 0xF0280, 0xF028C - 0xF0280
    .global __vt_19YodelRanchShopScene
__vt_19YodelRanchShopScene:
    .incbin "baserom_us.gba", 0xF028C, 0xF029C - 0xF028C
    .global __vt_21RefrigeratorSceneCore
__vt_21RefrigeratorSceneCore:
    .incbin "baserom_us.gba", 0xF029C, 0xF02A8 - 0xF029C
    .global __vt_17RefrigeratorScene
__vt_17RefrigeratorScene:
    .incbin "baserom_us.gba", 0xF02A8, 0xF02B8 - 0xF02A8
    .global __vt_16RucksackMenuCore
__vt_16RucksackMenuCore:
    .incbin "baserom_us.gba", 0xF02B8, 0xF02C4 - 0xF02B8
    .global __vt_17RucksackMenuScene
__vt_17RucksackMenuScene:
    .incbin "baserom_us.gba", 0xF02C4, 0xF02D4 - 0xF02C4
    .global __vt_14ShelfSceneCore
__vt_14ShelfSceneCore:
    .incbin "baserom_us.gba", 0xF02D4, 0xF02E0 - 0xF02D4
    .global __vt_10ShelfScene
__vt_10ShelfScene:
    .incbin "baserom_us.gba", 0xF02E0, 0xF02F0 - 0xF02E0
    .global __vt_18ToolChestSceneCore
__vt_18ToolChestSceneCore:
    .incbin "baserom_us.gba", 0xF02F0, 0xF02FC - 0xF02F0
    .global __vt_14ToolChestScene
__vt_14ToolChestScene:
    .incbin "baserom_us.gba", 0xF02FC, 0xF030C - 0xF02FC
    .global __vt_29BlacksmithShopResultSceneCore
__vt_29BlacksmithShopResultSceneCore:
    .incbin "baserom_us.gba", 0xF030C, 0xF0318 - 0xF030C
    .global __vt_25BlacksmithShopResultScene
__vt_25BlacksmithShopResultScene:
    .incbin "baserom_us.gba", 0xF0318, 0xF0328 - 0xF0318
    .global __vt_21GiftWrappingSceneCore
__vt_21GiftWrappingSceneCore:
    .incbin "baserom_us.gba", 0xF0328, 0xF0334 - 0xF0328
    .global __vt_17GiftWrappingScene
__vt_17GiftWrappingScene:
    .incbin "baserom_us.gba", 0xF0334, 0xF0344 - 0xF0334
    .global __vt_18GameCubeLinkUiCore.18JoyBusLinkProtocol
__vt_18GameCubeLinkUiCore.18JoyBusLinkProtocol:
    .incbin "baserom_us.gba", 0xF0344, 0xF0450 - 0xF0344
    .global __vt_18GameCubeLinkUiCore
__vt_18GameCubeLinkUiCore:
    .incbin "baserom_us.gba", 0xF0450, 0xF045C - 0xF0450
    .global __vt_18JoyBusLinkProtocol
__vt_18JoyBusLinkProtocol:
    .incbin "baserom_us.gba", 0xF045C, 0xF0568 - 0xF045C
    .global __vt_19GameCubeLinkUiScene
__vt_19GameCubeLinkUiScene:
    .incbin "baserom_us.gba", 0xF0568, 0xF0578 - 0xF0568
    .global __vt_17LinkBlockProtocol
__vt_17LinkBlockProtocol:
    .incbin "baserom_us.gba", 0xF0578, 0xF067C - 0xF0578
    .global __vt_16LinkWordProtocol
__vt_16LinkWordProtocol:
    .incbin "baserom_us.gba", 0xF067C, 0xF0780 - 0xF067C
    .global __vt_16CookingSceneCore
__vt_16CookingSceneCore:
    .incbin "baserom_us.gba", 0xF0780, 0xF078C - 0xF0780
    .global __vt_20CookingTextVariables
__vt_20CookingTextVariables:
    .incbin "baserom_us.gba", 0xF078C, 0xF079C - 0xF078C
    .global __vt_12CookingScene
__vt_12CookingScene:
    .incbin "baserom_us.gba", 0xF079C, 0xF07AC - 0xF079C
    .global __vt_17CalendarSceneCore
__vt_17CalendarSceneCore:
    .incbin "baserom_us.gba", 0xF07AC, 0xF07B8 - 0xF07AC
    .global __vt_21CalendarTextVariables
__vt_21CalendarTextVariables:
    .incbin "baserom_us.gba", 0xF07B8, 0xF07C8 - 0xF07B8
    .global __vt_13CalendarScene
__vt_13CalendarScene:
    .incbin "baserom_us.gba", 0xF07C8, 0xF07D8 - 0xF07C8
    .global __vt_26HarvestSpriteWateringScene
__vt_26HarvestSpriteWateringScene:
    .incbin "baserom_us.gba", 0xF07D8, 0xF07E8 - 0xF07D8
    .global __vt_28HarvestSpriteHarvestingScene
__vt_28HarvestSpriteHarvestingScene:
    .incbin "baserom_us.gba", 0xF07E8, 0xF07F8 - 0xF07E8
    .global __vt_28HarvestSpriteAnimalCareScene
__vt_28HarvestSpriteAnimalCareScene:
    .incbin "baserom_us.gba", 0xF07F8, 0xF0808 - 0xF07F8
    .global __vt_27ChickenFestivalContestScene
__vt_27ChickenFestivalContestScene:
    .incbin "baserom_us.gba", 0xF0808, 0xF0818 - 0xF0808
    .global __vt_19SavedNameEntryScene
__vt_19SavedNameEntryScene:
    .incbin "baserom_us.gba", 0xF0818, 0xF0828 - 0xF0818
    .global __vt_19GameSceneSpriteBase
__vt_19GameSceneSpriteBase:
    .incbin "baserom_us.gba", 0xF0828, 0xF0834 - 0xF0828
    .global __vt_17GameSceneWorldMap
__vt_17GameSceneWorldMap:
    .incbin "baserom_us.gba", 0xF0834, 0xF085C - 0xF0834
    .global __vt_25MapViewportTilemapCommand
__vt_25MapViewportTilemapCommand:
    .incbin "baserom_us.gba", 0xF085C, 0xF086C - 0xF085C
    .global __vt_17GameSceneSavedMap
__vt_17GameSceneSavedMap:
    .incbin "baserom_us.gba", 0xF086C, 0xF0894 - 0xF086C
    .global __vt_20FarmingTutorialWorld
__vt_20FarmingTutorialWorld:
    .incbin "baserom_us.gba", 0xF0894, 0xF0954 - 0xF0894
    .global __vt_20FarmingTutorialActor
__vt_20FarmingTutorialActor:
    .incbin "baserom_us.gba", 0xF0954, 0xF0990 - 0xF0954
    .global __vt_24FarmingTutorialWorldBase
__vt_24FarmingTutorialWorldBase:
    .incbin "baserom_us.gba", 0xF0990, 0xF0A50 - 0xF0990
    .global __vt_27HarvestSpriteAnimalCareCore
__vt_27HarvestSpriteAnimalCareCore:
    .incbin "baserom_us.gba", 0xF0A50, 0xF0A5C - 0xF0A50
    .global __vt_30HarvestSpriteAnimalCareUiScene
__vt_30HarvestSpriteAnimalCareUiScene:
    .incbin "baserom_us.gba", 0xF0A5C, 0xF0A6C - 0xF0A5C
    .global __vt_27ChickenFestivalMinigameCore
__vt_27ChickenFestivalMinigameCore:
    .incbin "baserom_us.gba", 0xF0A6C, 0xF0A78 - 0xF0A6C
    .global __vt_28ChickenFestivalMinigameScene
__vt_28ChickenFestivalMinigameScene:
    .incbin "baserom_us.gba", 0xF0A78, 0xF0A88 - 0xF0A78
    .global __vt_27HarvestSpriteHarvestingCore
__vt_27HarvestSpriteHarvestingCore:
    .incbin "baserom_us.gba", 0xF0A88, 0xF0A94 - 0xF0A88
    .global __vt_30HarvestSpriteHarvestingUiScene
__vt_30HarvestSpriteHarvestingUiScene:
    .incbin "baserom_us.gba", 0xF0A94, 0xF0AA4 - 0xF0A94
    .global __vt_25HarvestSpriteWateringCore
__vt_25HarvestSpriteWateringCore:
    .incbin "baserom_us.gba", 0xF0AA4, 0xF0AB0 - 0xF0AA4
    .global __vt_28HarvestSpriteWateringUiScene
__vt_28HarvestSpriteWateringUiScene:
    .incbin "baserom_us.gba", 0xF0AB0, 0xF0AC0 - 0xF0AB0
    .global __vt_14ShopScreenCore
__vt_14ShopScreenCore:
    .incbin "baserom_us.gba", 0xF0AC0, 0xF0AF0 - 0xF0AC0
    .global __vt_23GameSceneMenuCorePrefix
__vt_23GameSceneMenuCorePrefix:
    .incbin "baserom_us.gba", 0xF0AF0, 0xF0AFC - 0xF0AF0
    .global __vt_19GameMenuSpritePanel
__vt_19GameMenuSpritePanel:
    .incbin "baserom_us.gba", 0xF0AFC, 0xF0B0C - 0xF0AFC
    .global __vt_20GameMenuTilemapPanel
__vt_20GameMenuTilemapPanel:
    .incbin "baserom_us.gba", 0xF0B0C, 0xF0B1C - 0xF0B0C
    .global __vt_13GameMenuPanel
__vt_13GameMenuPanel:
    .incbin "baserom_us.gba", 0xF0B1C, 0xF0B2C - 0xF0B1C
    .global __vt_26GameSceneMenuSelectionCore
__vt_26GameSceneMenuSelectionCore:
    .incbin "baserom_us.gba", 0xF0B2C, 0xF0B38 - 0xF0B2C
    .global __vt_18FarmingTutorialMap
__vt_18FarmingTutorialMap:
    .incbin "baserom_us.gba", 0xF0B38, 0xF0B60 - 0xF0B38
.endif
