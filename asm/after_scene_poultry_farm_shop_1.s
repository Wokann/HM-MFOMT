    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1065D0, 0x1065D4 - 0x1065D0
    .word gText_PoultryShop_Empty
    .incbin "baserom_jp.gba", 0x1065D8, 0x1065DC - 0x1065D8
    .word gText_PoultryShop_Empty
    .incbin "baserom_jp.gba", 0x1065E0, 0x1065E8 - 0x1065E0
    .word gText_PoultryShop_Empty
    .incbin "baserom_jp.gba", 0x1065EC, 0x1065F0 - 0x1065EC
    .word gText_PoultryShop_Empty
    .incbin "baserom_jp.gba", 0x1065F4, 0x1065FC - 0x1065F4
    .word gText_PoultryShop_BuyChicken
    .incbin "baserom_jp.gba", 0x106600, 0x106604 - 0x106600
    .word gText_PoultryShop_BuyChicken
    .incbin "baserom_jp.gba", 0x106608, 0x106610 - 0x106608
    .word gText_PoultryShop_SellChicken
    .incbin "baserom_jp.gba", 0x106614, 0x106618 - 0x106614
    .word gText_PoultryShop_SellChicken
    .incbin "baserom_jp.gba", 0x10661C, 0x106624 - 0x10661C
    .word gText_PoultryShop_Empty
    .incbin "baserom_jp.gba", 0x106628, 0x10662C - 0x106628
    .word gText_PoultryShop_Empty
    .incbin "baserom_jp.gba", 0x106630, 0x106634 - 0x106630
.else
    .incbin "baserom_us.gba", 0x1066B0, 0x1066B4 - 0x1066B0
    .word gText_PoultryShop_Empty
    .incbin "baserom_us.gba", 0x1066B8, 0x1066BC - 0x1066B8
    .word gText_PoultryShop_Empty
    .incbin "baserom_us.gba", 0x1066C0, 0x1066C8 - 0x1066C0
    .word gText_PoultryShop_Empty
    .incbin "baserom_us.gba", 0x1066CC, 0x1066D0 - 0x1066CC
    .word gText_PoultryShop_Empty
    .incbin "baserom_us.gba", 0x1066D4, 0x1066DC - 0x1066D4
    .word gText_PoultryShop_BuyChicken
    .incbin "baserom_us.gba", 0x1066E0, 0x1066E4 - 0x1066E0
    .word gText_PoultryShop_BuyChicken
    .incbin "baserom_us.gba", 0x1066E8, 0x1066F0 - 0x1066E8
    .word gText_PoultryShop_SellChicken
    .incbin "baserom_us.gba", 0x1066F4, 0x1066F8 - 0x1066F4
    .word gText_PoultryShop_SellChicken
    .incbin "baserom_us.gba", 0x1066FC, 0x106704 - 0x1066FC
    .word gText_PoultryShop_Empty
    .incbin "baserom_us.gba", 0x106708, 0x10670C - 0x106708
    .word gText_PoultryShop_Empty
    .incbin "baserom_us.gba", 0x106710, 0x106714 - 0x106710
.endif
