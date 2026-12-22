    .text
    .balign 4
    .global SubmitWorldSpriteRecords
SubmitWorldSpriteRecords:
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x9E02B0, 0x9E04E8 - 0x9E02B0
.else
    .incbin "baserom_us.gba", 0x9D90C8, 0x9D9300 - 0x9D90C8
.endif
