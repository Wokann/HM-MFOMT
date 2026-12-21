    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x108A20, 0x108A24 - 0x108A20
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108A28, 0x108A2C - 0x108A28
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108A30, 0x108A38 - 0x108A30
    .word gText_LivestockShop_BuyCow
    .incbin "baserom_jp.gba", 0x108A3C, 0x108A40 - 0x108A3C
    .word gText_LivestockShop_BuyCow
    .incbin "baserom_jp.gba", 0x108A44, 0x108A4C - 0x108A44
    .word gText_LivestockShop_BuySheep
    .incbin "baserom_jp.gba", 0x108A50, 0x108A54 - 0x108A50
    .word gText_LivestockShop_BuySheep
    .incbin "baserom_jp.gba", 0x108A58, 0x108A60 - 0x108A58
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108A64, 0x108A68 - 0x108A64
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108A6C, 0x108A74 - 0x108A6C
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108A78, 0x108A7C - 0x108A78
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108A80, 0x108A88 - 0x108A80
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108A8C, 0x108A90 - 0x108A8C
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108A94, 0x108A9C - 0x108A94
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108AA0, 0x108AA4 - 0x108AA0
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108AA8, 0x108AB0 - 0x108AA8
    .word gText_LivestockShop_SellCow
    .incbin "baserom_jp.gba", 0x108AB4, 0x108AB8 - 0x108AB4
    .word gText_LivestockShop_SellCow
    .incbin "baserom_jp.gba", 0x108ABC, 0x108AC4 - 0x108ABC
    .word gText_LivestockShop_SellSheep
    .incbin "baserom_jp.gba", 0x108AC8, 0x108ACC - 0x108AC8
    .word gText_LivestockShop_SellSheep
    .incbin "baserom_jp.gba", 0x108AD0, 0x108AD8 - 0x108AD0
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108ADC, 0x108AE0 - 0x108ADC
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108AE4, 0x108AEC - 0x108AE4
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108AF0, 0x108AF4 - 0x108AF0
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x108AF8, 0x108AFC - 0x108AF8
.else
    .incbin "baserom_us.gba", 0x1088B0, 0x1088B4 - 0x1088B0
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x1088B8, 0x1088BC - 0x1088B8
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x1088C0, 0x1088C8 - 0x1088C0
    .word gText_LivestockShop_BuyCow
    .incbin "baserom_us.gba", 0x1088CC, 0x1088D0 - 0x1088CC
    .word gText_LivestockShop_BuyCow
    .incbin "baserom_us.gba", 0x1088D4, 0x1088DC - 0x1088D4
    .word gText_LivestockShop_BuySheep
    .incbin "baserom_us.gba", 0x1088E0, 0x1088E4 - 0x1088E0
    .word gText_LivestockShop_BuySheep
    .incbin "baserom_us.gba", 0x1088E8, 0x1088F0 - 0x1088E8
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x1088F4, 0x1088F8 - 0x1088F4
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x1088FC, 0x108904 - 0x1088FC
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x108908, 0x10890C - 0x108908
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x108910, 0x108918 - 0x108910
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x10891C, 0x108920 - 0x10891C
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x108924, 0x10892C - 0x108924
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x108930, 0x108934 - 0x108930
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x108938, 0x108940 - 0x108938
    .word gText_LivestockShop_SellCow
    .incbin "baserom_us.gba", 0x108944, 0x108948 - 0x108944
    .word gText_LivestockShop_SellCow
    .incbin "baserom_us.gba", 0x10894C, 0x108954 - 0x10894C
    .word gText_LivestockShop_SellSheep
    .incbin "baserom_us.gba", 0x108958, 0x10895C - 0x108958
    .word gText_LivestockShop_SellSheep
    .incbin "baserom_us.gba", 0x108960, 0x108968 - 0x108960
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x10896C, 0x108970 - 0x10896C
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x108974, 0x10897C - 0x108974
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x108980, 0x108984 - 0x108980
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x108988, 0x10898C - 0x108988
.endif
