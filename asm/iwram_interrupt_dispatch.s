    .text
    .balign 4
.ifdef REGION_JP
    .global DispatchInterrupt
DispatchInterrupt:
    .incbin "baserom_jp.gba", 0x9E072C, 0x9E07F0 - 0x9E072C
    .global ApplyInterruptEnableMask
ApplyInterruptEnableMask:
    .incbin "baserom_jp.gba", 0x9E07F0, 0x9E0824 - 0x9E07F0
.else
    .global DispatchInterrupt
DispatchInterrupt:
    .incbin "baserom_us.gba", 0x9D9544, 0x9D9608 - 0x9D9544
    .global ApplyInterruptEnableMask
ApplyInterruptEnableMask:
    .incbin "baserom_us.gba", 0x9D9608, 0x9D963C - 0x9D9608
.endif
