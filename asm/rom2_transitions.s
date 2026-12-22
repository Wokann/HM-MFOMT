    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEDC64, 0xEDDB4 - 0xEDC64
    .global __vt_29SpecialMerchantShopTransition
__vt_29SpecialMerchantShopTransition:
    .incbin "baserom_jp.gba", 0xEDDB4, 0xEDDD4 - 0xEDDB4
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
    .incbin "baserom_jp.gba", 0xEDE84, 0xEDEB4 - 0xEDE84
.else
    .incbin "baserom_us.gba", 0xEE154, 0xEE2A4 - 0xEE154
    .global __vt_29SpecialMerchantShopTransition
__vt_29SpecialMerchantShopTransition:
    .incbin "baserom_us.gba", 0xEE2A4, 0xEE2C4 - 0xEE2A4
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
    .incbin "baserom_us.gba", 0xEE374, 0xEE3A4 - 0xEE374
.endif
