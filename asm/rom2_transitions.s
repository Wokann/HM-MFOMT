    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_17TownMapTransition
__vt_17TownMapTransition:
    .incbin "baserom_jp.gba", 0xEDC64, 0xEDC74 - 0xEDC64
    .global __vt_23TownMapReturnTransition
__vt_23TownMapReturnTransition:
    .incbin "baserom_jp.gba", 0xEDC74, 0xEDC84 - 0xEDC74
    .global __vt_22GameCubeLinkTransition
__vt_22GameCubeLinkTransition:
    .incbin "baserom_jp.gba", 0xEDC84, 0xEDC94 - 0xEDC84
    .global __vt_20IntroStoryTransition
__vt_20IntroStoryTransition:
    .incbin "baserom_jp.gba", 0xEDC94, 0xEDCA4 - 0xEDC94
    .global __vt_33FestivalAnimalSelectionTransition
__vt_33FestivalAnimalSelectionTransition:
    .incbin "baserom_jp.gba", 0xEDCA4, 0xEDCB4 - 0xEDCA4
    .global __vt_24SavedNameEntryTransition
__vt_24SavedNameEntryTransition:
    .incbin "baserom_jp.gba", 0xEDCB4, 0xEDCC4 - 0xEDCB4
    .global __vt_31HarvestSpriteWateringTransition
__vt_31HarvestSpriteWateringTransition:
    .incbin "baserom_jp.gba", 0xEDCC4, 0xEDCD4 - 0xEDCC4
    .global __vt_33HarvestSpriteHarvestingTransition
__vt_33HarvestSpriteHarvestingTransition:
    .incbin "baserom_jp.gba", 0xEDCD4, 0xEDCE4 - 0xEDCD4
    .global __vt_33HarvestSpriteAnimalCareTransition
__vt_33HarvestSpriteAnimalCareTransition:
    .incbin "baserom_jp.gba", 0xEDCE4, 0xEDCF4 - 0xEDCE4
    .global __vt_32ChickenFestivalContestTransition
__vt_32ChickenFestivalContestTransition:
    .incbin "baserom_jp.gba", 0xEDCF4, 0xEDD04 - 0xEDCF4
    .global __vt_18CalendarTransition
__vt_18CalendarTransition:
    .incbin "baserom_jp.gba", 0xEDD04, 0xEDD14 - 0xEDD04
    .global __vt_22RefrigeratorTransition
__vt_22RefrigeratorTransition:
    .incbin "baserom_jp.gba", 0xEDD14, 0xEDD24 - 0xEDD14
    .global __vt_15ShelfTransition
__vt_15ShelfTransition:
    .incbin "baserom_jp.gba", 0xEDD24, 0xEDD34 - 0xEDD24
    .global __vt_19ToolChestTransition
__vt_19ToolChestTransition:
    .incbin "baserom_jp.gba", 0xEDD34, 0xEDD44 - 0xEDD34
    .global __vt_22RucksackMenuTransition
__vt_22RucksackMenuTransition:
    .incbin "baserom_jp.gba", 0xEDD44, 0xEDD54 - 0xEDD44
    .global __vt_27FrisbeeScoreboardTransition
__vt_27FrisbeeScoreboardTransition:
    .incbin "baserom_jp.gba", 0xEDD54, 0xEDD64 - 0xEDD54
    .global __vt_17FrisbeeTransition
__vt_17FrisbeeTransition:
    .incbin "baserom_jp.gba", 0xEDD64, 0xEDD74 - 0xEDD64
    .global __vt_32HorseRaceMedalExchangeTransition
__vt_32HorseRaceMedalExchangeTransition:
    .incbin "baserom_jp.gba", 0xEDD74, 0xEDD84 - 0xEDD74
    .global __vt_19HorseRaceTransition
__vt_19HorseRaceTransition:
    .incbin "baserom_jp.gba", 0xEDD84, 0xEDD94 - 0xEDD84
    .global __vt_17CookingTransition
__vt_17CookingTransition:
    .incbin "baserom_jp.gba", 0xEDD94, 0xEDDA4 - 0xEDD94
    .global __vt_23ReferencePageTransition
__vt_23ReferencePageTransition:
    .incbin "baserom_jp.gba", 0xEDDA4, 0xEDDB4 - 0xEDDA4
    .global __vt_29SpecialMerchantShopTransition
__vt_29SpecialMerchantShopTransition:
    .incbin "baserom_jp.gba", 0xEDDB4, 0xEDDC4 - 0xEDDB4
    .global __vt_22StaffCreditsTransition
__vt_22StaffCreditsTransition:
    .incbin "baserom_jp.gba", 0xEDDC4, 0xEDDD4 - 0xEDDC4
    .global __vt_22GiftWrappingTransition
__vt_22GiftWrappingTransition:
    .incbin "baserom_jp.gba", 0xEDDD4, 0xEDDE4 - 0xEDDD4
    .global __vt_24YodelRanchShopTransition
__vt_24YodelRanchShopTransition:
    .incbin "baserom_jp.gba", 0xEDDE4, 0xEDDF4 - 0xEDDE4
    .global __vt_25PoultryFarmShopTransition
__vt_25PoultryFarmShopTransition:
    .incbin "baserom_jp.gba", 0xEDDF4, 0xEDE04 - 0xEDDF4
    .global __vt_20WineryShopTransition
__vt_20WineryShopTransition:
    .incbin "baserom_jp.gba", 0xEDE04, 0xEDE14 - 0xEDE04
    .global __vt_17InnShopTransition
__vt_17InnShopTransition:
    .incbin "baserom_jp.gba", 0xEDE14, 0xEDE24 - 0xEDE14
    .global __vt_23BeachCafeShopTransition
__vt_23BeachCafeShopTransition:
    .incbin "baserom_jp.gba", 0xEDE24, 0xEDE34 - 0xEDE24
    .global __vt_17WonShopTransition
__vt_17WonShopTransition:
    .incbin "baserom_jp.gba", 0xEDE34, 0xEDE44 - 0xEDE34
    .global __vt_23CarpenterShopTransition
__vt_23CarpenterShopTransition:
    .incbin "baserom_jp.gba", 0xEDE44, 0xEDE54 - 0xEDE44
    .global __vt_20ClinicShopTransition
__vt_20ClinicShopTransition:
    .incbin "baserom_jp.gba", 0xEDE54, 0xEDE64 - 0xEDE54
    .global __vt_24BlacksmithShopTransition
__vt_24BlacksmithShopTransition:
    .incbin "baserom_jp.gba", 0xEDE64, 0xEDE74 - 0xEDE64
    .global __vt_29SupermarketPurchaseTransition
__vt_29SupermarketPurchaseTransition:
    .incbin "baserom_jp.gba", 0xEDE74, 0xEDE84 - 0xEDE74
    .global __vt_21SupermarketTransition
__vt_21SupermarketTransition:
    .incbin "baserom_jp.gba", 0xEDE84, 0xEDE94 - 0xEDE84
    .global __vt_26TownMapSelectionTransition
__vt_26TownMapSelectionTransition:
    .incbin "baserom_jp.gba", 0xEDE94, 0xEDEA4 - 0xEDE94
    .global __vt_15ClockTransition
__vt_15ClockTransition:
    .incbin "baserom_jp.gba", 0xEDEA4, 0xEDEB4 - 0xEDEA4
.else
    .global __vt_17TownMapTransition
__vt_17TownMapTransition:
    .incbin "baserom_us.gba", 0xEE154, 0xEE164 - 0xEE154
    .global __vt_23TownMapReturnTransition
__vt_23TownMapReturnTransition:
    .incbin "baserom_us.gba", 0xEE164, 0xEE174 - 0xEE164
    .global __vt_22GameCubeLinkTransition
__vt_22GameCubeLinkTransition:
    .incbin "baserom_us.gba", 0xEE174, 0xEE184 - 0xEE174
    .global __vt_20IntroStoryTransition
__vt_20IntroStoryTransition:
    .incbin "baserom_us.gba", 0xEE184, 0xEE194 - 0xEE184
    .global __vt_33FestivalAnimalSelectionTransition
__vt_33FestivalAnimalSelectionTransition:
    .incbin "baserom_us.gba", 0xEE194, 0xEE1A4 - 0xEE194
    .global __vt_24SavedNameEntryTransition
__vt_24SavedNameEntryTransition:
    .incbin "baserom_us.gba", 0xEE1A4, 0xEE1B4 - 0xEE1A4
    .global __vt_31HarvestSpriteWateringTransition
__vt_31HarvestSpriteWateringTransition:
    .incbin "baserom_us.gba", 0xEE1B4, 0xEE1C4 - 0xEE1B4
    .global __vt_33HarvestSpriteHarvestingTransition
__vt_33HarvestSpriteHarvestingTransition:
    .incbin "baserom_us.gba", 0xEE1C4, 0xEE1D4 - 0xEE1C4
    .global __vt_33HarvestSpriteAnimalCareTransition
__vt_33HarvestSpriteAnimalCareTransition:
    .incbin "baserom_us.gba", 0xEE1D4, 0xEE1E4 - 0xEE1D4
    .global __vt_32ChickenFestivalContestTransition
__vt_32ChickenFestivalContestTransition:
    .incbin "baserom_us.gba", 0xEE1E4, 0xEE1F4 - 0xEE1E4
    .global __vt_18CalendarTransition
__vt_18CalendarTransition:
    .incbin "baserom_us.gba", 0xEE1F4, 0xEE204 - 0xEE1F4
    .global __vt_22RefrigeratorTransition
__vt_22RefrigeratorTransition:
    .incbin "baserom_us.gba", 0xEE204, 0xEE214 - 0xEE204
    .global __vt_15ShelfTransition
__vt_15ShelfTransition:
    .incbin "baserom_us.gba", 0xEE214, 0xEE224 - 0xEE214
    .global __vt_19ToolChestTransition
__vt_19ToolChestTransition:
    .incbin "baserom_us.gba", 0xEE224, 0xEE234 - 0xEE224
    .global __vt_22RucksackMenuTransition
__vt_22RucksackMenuTransition:
    .incbin "baserom_us.gba", 0xEE234, 0xEE244 - 0xEE234
    .global __vt_27FrisbeeScoreboardTransition
__vt_27FrisbeeScoreboardTransition:
    .incbin "baserom_us.gba", 0xEE244, 0xEE254 - 0xEE244
    .global __vt_17FrisbeeTransition
__vt_17FrisbeeTransition:
    .incbin "baserom_us.gba", 0xEE254, 0xEE264 - 0xEE254
    .global __vt_32HorseRaceMedalExchangeTransition
__vt_32HorseRaceMedalExchangeTransition:
    .incbin "baserom_us.gba", 0xEE264, 0xEE274 - 0xEE264
    .global __vt_19HorseRaceTransition
__vt_19HorseRaceTransition:
    .incbin "baserom_us.gba", 0xEE274, 0xEE284 - 0xEE274
    .global __vt_17CookingTransition
__vt_17CookingTransition:
    .incbin "baserom_us.gba", 0xEE284, 0xEE294 - 0xEE284
    .global __vt_23ReferencePageTransition
__vt_23ReferencePageTransition:
    .incbin "baserom_us.gba", 0xEE294, 0xEE2A4 - 0xEE294
    .global __vt_29SpecialMerchantShopTransition
__vt_29SpecialMerchantShopTransition:
    .incbin "baserom_us.gba", 0xEE2A4, 0xEE2B4 - 0xEE2A4
    .global __vt_22StaffCreditsTransition
__vt_22StaffCreditsTransition:
    .incbin "baserom_us.gba", 0xEE2B4, 0xEE2C4 - 0xEE2B4
    .global __vt_22GiftWrappingTransition
__vt_22GiftWrappingTransition:
    .incbin "baserom_us.gba", 0xEE2C4, 0xEE2D4 - 0xEE2C4
    .global __vt_24YodelRanchShopTransition
__vt_24YodelRanchShopTransition:
    .incbin "baserom_us.gba", 0xEE2D4, 0xEE2E4 - 0xEE2D4
    .global __vt_25PoultryFarmShopTransition
__vt_25PoultryFarmShopTransition:
    .incbin "baserom_us.gba", 0xEE2E4, 0xEE2F4 - 0xEE2E4
    .global __vt_20WineryShopTransition
__vt_20WineryShopTransition:
    .incbin "baserom_us.gba", 0xEE2F4, 0xEE304 - 0xEE2F4
    .global __vt_17InnShopTransition
__vt_17InnShopTransition:
    .incbin "baserom_us.gba", 0xEE304, 0xEE314 - 0xEE304
    .global __vt_23BeachCafeShopTransition
__vt_23BeachCafeShopTransition:
    .incbin "baserom_us.gba", 0xEE314, 0xEE324 - 0xEE314
    .global __vt_17WonShopTransition
__vt_17WonShopTransition:
    .incbin "baserom_us.gba", 0xEE324, 0xEE334 - 0xEE324
    .global __vt_23CarpenterShopTransition
__vt_23CarpenterShopTransition:
    .incbin "baserom_us.gba", 0xEE334, 0xEE344 - 0xEE334
    .global __vt_20ClinicShopTransition
__vt_20ClinicShopTransition:
    .incbin "baserom_us.gba", 0xEE344, 0xEE354 - 0xEE344
    .global __vt_24BlacksmithShopTransition
__vt_24BlacksmithShopTransition:
    .incbin "baserom_us.gba", 0xEE354, 0xEE364 - 0xEE354
    .global __vt_29SupermarketPurchaseTransition
__vt_29SupermarketPurchaseTransition:
    .incbin "baserom_us.gba", 0xEE364, 0xEE374 - 0xEE364
    .global __vt_21SupermarketTransition
__vt_21SupermarketTransition:
    .incbin "baserom_us.gba", 0xEE374, 0xEE384 - 0xEE374
    .global __vt_26TownMapSelectionTransition
__vt_26TownMapSelectionTransition:
    .incbin "baserom_us.gba", 0xEE384, 0xEE394 - 0xEE384
    .global __vt_15ClockTransition
__vt_15ClockTransition:
    .incbin "baserom_us.gba", 0xEE394, 0xEE3A4 - 0xEE394
.endif
