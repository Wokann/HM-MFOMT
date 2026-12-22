    .text
    .balign 4
    .global SubmitWorldSpriteRecords
SubmitWorldSpriteRecords:
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x9E02B0, 0x9E072C - 0x9E02B0
    .global DispatchInterrupt
DispatchInterrupt:
    .incbin "baserom_jp.gba", 0x9E072C, 0x9E07F0 - 0x9E072C
    .global ApplyInterruptEnableMask
ApplyInterruptEnableMask:
    .incbin "baserom_jp.gba", 0x9E07F0, 0x9E0828 - 0x9E07F0
    .global MakeUnsignedWordHeap
MakeUnsignedWordHeap:
    .incbin "baserom_jp.gba", 0x9E0828, 0x9E08F4 - 0x9E0828
    .global SortUnsignedWordHeap
SortUnsignedWordHeap:
    .incbin "baserom_jp.gba", 0x9E08F4, 0x9E09DC - 0x9E08F4
    .global SortUnsignedWords
SortUnsignedWords:
    .incbin "baserom_jp.gba", 0x9E09DC, 0x9E0A00 - 0x9E09DC
    .global BlendRgb5PaletteBank
BlendRgb5PaletteBank:
    .incbin "baserom_jp.gba", 0x9E0A00, 0x9E0AAC - 0x9E0A00
.else
    .incbin "baserom_us.gba", 0x9D90C8, 0x9D9544 - 0x9D90C8
    .global DispatchInterrupt
DispatchInterrupt:
    .incbin "baserom_us.gba", 0x9D9544, 0x9D9608 - 0x9D9544
    .global ApplyInterruptEnableMask
ApplyInterruptEnableMask:
    .incbin "baserom_us.gba", 0x9D9608, 0x9D9640 - 0x9D9608
    .global MakeUnsignedWordHeap
MakeUnsignedWordHeap:
    .incbin "baserom_us.gba", 0x9D9640, 0x9D970C - 0x9D9640
    .global SortUnsignedWordHeap
SortUnsignedWordHeap:
    .incbin "baserom_us.gba", 0x9D970C, 0x9D97F4 - 0x9D970C
    .global SortUnsignedWords
SortUnsignedWords:
    .incbin "baserom_us.gba", 0x9D97F4, 0x9D9818 - 0x9D97F4
    .global BlendRgb5PaletteBank
BlendRgb5PaletteBank:
    .incbin "baserom_us.gba", 0x9D9818, 0x9D98C4 - 0x9D9818
.endif
