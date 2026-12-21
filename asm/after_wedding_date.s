    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x110638, 0x110650 - 0x110638
    .global gAnimalCareInitialSpriteXPositions
gAnimalCareInitialSpriteXPositions:
    .incbin "baserom_jp.gba", 0x110650, 0x110664 - 0x110650
    .global gAnimalCareInitialFeedPositions
gAnimalCareInitialFeedPositions:
    .incbin "baserom_jp.gba", 0x110664, 0x110690 - 0x110664
.else
    .incbin "baserom_us.gba", 0x1102E8, 0x110300 - 0x1102E8
    .global gAnimalCareInitialSpriteXPositions
gAnimalCareInitialSpriteXPositions:
    .incbin "baserom_us.gba", 0x110300, 0x110314 - 0x110300
    .global gAnimalCareInitialFeedPositions
gAnimalCareInitialFeedPositions:
    .incbin "baserom_us.gba", 0x110314, 0x110340 - 0x110314
.endif
