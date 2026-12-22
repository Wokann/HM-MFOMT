    .text
    .balign 4
.ifdef REGION_JP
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
