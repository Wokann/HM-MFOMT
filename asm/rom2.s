    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_23IndexedResourceProvider
__vt_23IndexedResourceProvider:
    .incbin "baserom_jp.gba", 0xEDA78, 0xEDBD0 - 0xEDA78
    .global __vt_19HardwareBlendObject
__vt_19HardwareBlendObject:
    .incbin "baserom_jp.gba", 0xEDBD0, 0xF0660 - 0xEDBD0
.else
    .global __vt_23IndexedResourceProvider
__vt_23IndexedResourceProvider:
    .incbin "baserom_us.gba", 0xEDF68, 0xEE0C0 - 0xEDF68
    .global __vt_19HardwareBlendObject
__vt_19HardwareBlendObject:
    .incbin "baserom_us.gba", 0xEE0C0, 0xF0B60 - 0xEE0C0
.endif
