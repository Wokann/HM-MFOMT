    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1078F8, 0x107900 - 0x1078F8
    .word gText_BeachCafeShop_WaterDescription
    .incbin "baserom_jp.gba", 0x107904, 0x10791C - 0x107904
    .word gText_BeachCafeShop_EmptyDescription
    .incbin "baserom_jp.gba", 0x107920, 0x107938 - 0x107920
    .word gText_BeachCafeShop_SpaghettiDescription
    .incbin "baserom_jp.gba", 0x10793C, 0x107954 - 0x10793C
    .word gText_BeachCafeShop_EmptyDescription
    .incbin "baserom_jp.gba", 0x107958, 0x107970 - 0x107958
    .word gText_BeachCafeShop_SnowConeDescription
    .incbin "baserom_jp.gba", 0x107974, 0x107984 - 0x107974
.else
    .incbin "baserom_us.gba", 0x10788C, 0x107894 - 0x10788C
    .word gText_BeachCafeShop_WaterDescription
    .incbin "baserom_us.gba", 0x107898, 0x1078B0 - 0x107898
    .word gText_BeachCafeShop_EmptyDescription
    .incbin "baserom_us.gba", 0x1078B4, 0x1078CC - 0x1078B4
    .word gText_BeachCafeShop_SpaghettiDescription
    .incbin "baserom_us.gba", 0x1078D0, 0x1078E8 - 0x1078D0
    .word gText_BeachCafeShop_EmptyDescription
    .incbin "baserom_us.gba", 0x1078EC, 0x107904 - 0x1078EC
    .word gText_BeachCafeShop_SnowConeDescription
    .incbin "baserom_us.gba", 0x107908, 0x107918 - 0x107908
.endif
