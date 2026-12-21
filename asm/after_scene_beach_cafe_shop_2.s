    .section .rodata
    .balign 4
.ifdef REGION_JP
    .word gText_Blacksmith_ToolUpgradeMenuLabel
    .incbin "baserom_jp.gba", 0x107B8C, 0x107B94 - 0x107B8C
    .word gText_Blacksmith_ToolUpgradeTitle
    .incbin "baserom_jp.gba", 0x107B98, 0x107B9C - 0x107B98
    .word gText_Blacksmith_Empty
    .incbin "baserom_jp.gba", 0x107BA0, 0x107BA8 - 0x107BA0
    .word gText_Blacksmith_Empty
    .incbin "baserom_jp.gba", 0x107BAC, 0x107BB0 - 0x107BAC
    .word gText_Blacksmith_Empty
    .incbin "baserom_jp.gba", 0x107BB4, 0x107BBC - 0x107BB4
    .word gText_Blacksmith_Empty
    .incbin "baserom_jp.gba", 0x107BC0, 0x107BC4 - 0x107BC0
    .word gText_Blacksmith_Empty
    .incbin "baserom_jp.gba", 0x107BC8, 0x107BD0 - 0x107BC8
    .word gText_Blacksmith_Empty
    .incbin "baserom_jp.gba", 0x107BD4, 0x107BD8 - 0x107BD4
    .word gText_Blacksmith_MakeMayonnaiseMaker
    .incbin "baserom_jp.gba", 0x107BDC, 0x107BE4 - 0x107BDC
    .word gText_Blacksmith_CostAdamantite
    .incbin "baserom_jp.gba", 0x107BE8, 0x107BEC - 0x107BE8
    .word gText_Blacksmith_MakeCheeseMaker
    .incbin "baserom_jp.gba", 0x107BF0, 0x107BF8 - 0x107BF0
    .word gText_Blacksmith_CostAdamantite
    .incbin "baserom_jp.gba", 0x107BFC, 0x107C00 - 0x107BFC
    .word gText_Blacksmith_MakeYarnMaker
    .incbin "baserom_jp.gba", 0x107C04, 0x107C0C - 0x107C04
    .word gText_Blacksmith_CostAdamantite
    .incbin "baserom_jp.gba", 0x107C10, 0x107C14 - 0x107C10
    .word gText_Blacksmith_MakeNecklace
    .incbin "baserom_jp.gba", 0x107C18, 0x107C20 - 0x107C18
    .word gText_Blacksmith_CostOrichalc
    .incbin "baserom_jp.gba", 0x107C24, 0x107C28 - 0x107C24
    .word gText_Blacksmith_MakeEarrings
    .incbin "baserom_jp.gba", 0x107C2C, 0x107C34 - 0x107C2C
    .word gText_Blacksmith_CostOrichalc
    .incbin "baserom_jp.gba", 0x107C38, 0x107C3C - 0x107C38
    .word gText_Blacksmith_MakeBracelet
    .incbin "baserom_jp.gba", 0x107C40, 0x107C48 - 0x107C40
    .word gText_Blacksmith_CostOrichalc
    .incbin "baserom_jp.gba", 0x107C4C, 0x107C50 - 0x107C4C
    .word gText_Blacksmith_MakeBroach
    .incbin "baserom_jp.gba", 0x107C54, 0x107C5C - 0x107C54
    .word gText_Blacksmith_CostOrichalc
.else
    .word gText_Blacksmith_ToolUpgradeMenuLabel
    .incbin "baserom_us.gba", 0x107AC0, 0x107AC8 - 0x107AC0
    .word gText_Blacksmith_ToolUpgradeTitle
    .incbin "baserom_us.gba", 0x107ACC, 0x107AD0 - 0x107ACC
    .word gText_Blacksmith_Empty
    .incbin "baserom_us.gba", 0x107AD4, 0x107ADC - 0x107AD4
    .word gText_Blacksmith_Empty
    .incbin "baserom_us.gba", 0x107AE0, 0x107AE4 - 0x107AE0
    .word gText_Blacksmith_Empty
    .incbin "baserom_us.gba", 0x107AE8, 0x107AF0 - 0x107AE8
    .word gText_Blacksmith_Empty
    .incbin "baserom_us.gba", 0x107AF4, 0x107AF8 - 0x107AF4
    .word gText_Blacksmith_Empty
    .incbin "baserom_us.gba", 0x107AFC, 0x107B04 - 0x107AFC
    .word gText_Blacksmith_Empty
    .incbin "baserom_us.gba", 0x107B08, 0x107B0C - 0x107B08
    .word gText_Blacksmith_MakeMayonnaiseMaker
    .incbin "baserom_us.gba", 0x107B10, 0x107B18 - 0x107B10
    .word gText_Blacksmith_CostAdamantite
    .incbin "baserom_us.gba", 0x107B1C, 0x107B20 - 0x107B1C
    .word gText_Blacksmith_MakeCheeseMaker
    .incbin "baserom_us.gba", 0x107B24, 0x107B2C - 0x107B24
    .word gText_Blacksmith_CostAdamantite
    .incbin "baserom_us.gba", 0x107B30, 0x107B34 - 0x107B30
    .word gText_Blacksmith_MakeYarnMaker
    .incbin "baserom_us.gba", 0x107B38, 0x107B40 - 0x107B38
    .word gText_Blacksmith_CostAdamantite
    .incbin "baserom_us.gba", 0x107B44, 0x107B48 - 0x107B44
    .word gText_Blacksmith_MakeNecklace
    .incbin "baserom_us.gba", 0x107B4C, 0x107B54 - 0x107B4C
    .word gText_Blacksmith_CostOrichalc
    .incbin "baserom_us.gba", 0x107B58, 0x107B5C - 0x107B58
    .word gText_Blacksmith_MakeEarrings
    .incbin "baserom_us.gba", 0x107B60, 0x107B68 - 0x107B60
    .word gText_Blacksmith_CostOrichalc
    .incbin "baserom_us.gba", 0x107B6C, 0x107B70 - 0x107B6C
    .word gText_Blacksmith_MakeBracelet
    .incbin "baserom_us.gba", 0x107B74, 0x107B7C - 0x107B74
    .word gText_Blacksmith_CostOrichalc
    .incbin "baserom_us.gba", 0x107B80, 0x107B84 - 0x107B80
    .word gText_Blacksmith_MakeBroach
    .incbin "baserom_us.gba", 0x107B88, 0x107B90 - 0x107B88
    .word gText_Blacksmith_CostOrichalc
.endif
