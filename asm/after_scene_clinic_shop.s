    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x106F38, 0x106F40 - 0x106F38
    .word gText_InnShop_WaterDescription
    .incbin "baserom_jp.gba", 0x106F44, 0x106F5C - 0x106F44
    .word gText_InnShop_BoxLunchDescription
    .incbin "baserom_jp.gba", 0x106F60, 0x106F78 - 0x106F60
    .word gText_InnShop_Empty
    .incbin "baserom_jp.gba", 0x106F7C, 0x106F94 - 0x106F7C
    .word gText_InnShop_Empty
    .incbin "baserom_jp.gba", 0x106F98, 0x106FB0 - 0x106F98
    .word gText_InnShop_Empty
    .incbin "baserom_jp.gba", 0x106FB4, 0x106FCC - 0x106FB4
    .word gText_InnShop_Empty
    .incbin "baserom_jp.gba", 0x106FD0, 0x106FE8 - 0x106FD0
    .word gText_InnShop_Empty
    .incbin "baserom_jp.gba", 0x106FEC, 0x107004 - 0x106FEC
    .word gText_InnShop_Empty
    .incbin "baserom_jp.gba", 0x107008, 0x107020 - 0x107008
    .word gText_InnShop_MilkDescription
    .incbin "baserom_jp.gba", 0x107024, 0x107034 - 0x107024
.else
    .incbin "baserom_us.gba", 0x107004, 0x10700C - 0x107004
    .word gText_InnShop_WaterDescription
    .incbin "baserom_us.gba", 0x107010, 0x107028 - 0x107010
    .word gText_InnShop_BoxLunchDescription
    .incbin "baserom_us.gba", 0x10702C, 0x107044 - 0x10702C
    .word gText_InnShop_Empty
    .incbin "baserom_us.gba", 0x107048, 0x107060 - 0x107048
    .word gText_InnShop_Empty
    .incbin "baserom_us.gba", 0x107064, 0x10707C - 0x107064
    .word gText_InnShop_Empty
    .incbin "baserom_us.gba", 0x107080, 0x107098 - 0x107080
    .word gText_InnShop_Empty
    .incbin "baserom_us.gba", 0x10709C, 0x1070B4 - 0x10709C
    .word gText_InnShop_Empty
    .incbin "baserom_us.gba", 0x1070B8, 0x1070D0 - 0x1070B8
    .word gText_InnShop_Empty
    .incbin "baserom_us.gba", 0x1070D4, 0x1070EC - 0x1070D4
    .word gText_InnShop_MilkDescription
    .incbin "baserom_us.gba", 0x1070F0, 0x107100 - 0x1070F0
.endif
