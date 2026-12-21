    .section .rodata
    .balign 4
.ifdef REGION_JP
    .word gText_Menu_Diary
    .word gText_Menu_Rucksack
    .word gText_Menu_WorldMap
    .word gText_Menu_FarmMap
    .word gText_Menu_Earnings
    .word gText_Menu_Memo
    .word gText_Menu_Tutorial
    .incbin "baserom_jp.gba", 0xFA218, 0x10145C - 0xFA218
.else
    .word gText_Menu_Diary
    .word gText_Menu_Rucksack
    .word gText_Menu_WorldMap
    .word gText_Menu_FarmMap
    .word gText_Menu_Earnings
    .word gText_Menu_Memo
    .word gText_Menu_Tutorial
    .incbin "baserom_us.gba", 0xFA278, 0x1014BC - 0xFA278
.endif
