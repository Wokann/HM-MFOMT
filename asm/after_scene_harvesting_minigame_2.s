    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x1110B0, 0x1110BC - 0x1110B0
    .global gWateringMinigameDifficulties
gWateringMinigameDifficulties:
    .incbin "baserom_jp.gba", 0x1110BC, 0x1110E0 - 0x1110BC
.else
    .incbin "baserom_us.gba", 0x110DAC, 0x110DB8 - 0x110DAC
    .global gWateringMinigameDifficulties
gWateringMinigameDifficulties:
    .incbin "baserom_us.gba", 0x110DB8, 0x110DDC - 0x110DB8
.endif
