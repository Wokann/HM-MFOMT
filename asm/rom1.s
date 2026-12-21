    .text
    .global _start
_start:
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0, 0xEDA1C
.else
    .incbin "baserom_us.gba", 0, 0xEDF0C
.endif
