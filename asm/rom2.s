    .section .rodata
    .balign 4
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xEDAE8, 0xEDBD0 - 0xEDAE8
    .global __vt_19HardwareBlendObject
__vt_19HardwareBlendObject:
    .incbin "baserom_jp.gba", 0xEDBD0, 0xF0660 - 0xEDBD0
.else
    .incbin "baserom_us.gba", 0xEDFD8, 0xEE0C0 - 0xEDFD8
    .global __vt_19HardwareBlendObject
__vt_19HardwareBlendObject:
    .incbin "baserom_us.gba", 0xEE0C0, 0xF0B60 - 0xEE0C0
.endif
