    .text
    .thumb
.ifdef REGION_JP
    .global ReadSramFast_Core
    .thumb_func
ReadSramFast_Core:
    .incbin "baserom_jp.gba", 0xDAEB4, 0xDAED8 - 0xDAEB4
    .global ReadSramFast
    .thumb_func
ReadSramFast:
    .incbin "baserom_jp.gba", 0xDAED8, 0xDB010 - 0xDAED8
    .global WriteSramFastAndVerify
    .thumb_func
WriteSramFastAndVerify:
    .incbin "baserom_jp.gba", 0xDB010, 0xDB048 - 0xDB010
    .global _call_via_r0
    .thumb_func
_call_via_r0:
    .incbin "baserom_jp.gba", 0xDB048, 0xDB04C - 0xDB048
    .global _call_via_r1
    .thumb_func
_call_via_r1:
    .incbin "baserom_jp.gba", 0xDB04C, 0xDB050 - 0xDB04C
    .global _call_via_r2
    .thumb_func
_call_via_r2:
    .incbin "baserom_jp.gba", 0xDB050, 0xDB054 - 0xDB050
    .global _call_via_r3
    .thumb_func
_call_via_r3:
    .incbin "baserom_jp.gba", 0xDB054, 0xDB058 - 0xDB054
    .global _call_via_r4
    .thumb_func
_call_via_r4:
    .incbin "baserom_jp.gba", 0xDB058, 0xDB05C - 0xDB058
    .global _call_via_r5
    .thumb_func
_call_via_r5:
    .incbin "baserom_jp.gba", 0xDB05C, 0xDB060 - 0xDB05C
    .global _call_via_r6
    .thumb_func
_call_via_r6:
    .incbin "baserom_jp.gba", 0xDB060, 0xDB064 - 0xDB060
    .global _call_via_r7
    .thumb_func
_call_via_r7:
    .incbin "baserom_jp.gba", 0xDB064, 0xDB078 - 0xDB064
    .global _call_via_ip
    .thumb_func
_call_via_ip:
    .incbin "baserom_jp.gba", 0xDB078, 0xDB084 - 0xDB078
    .global memcmp
    .thumb_func
memcmp:
    .incbin "baserom_jp.gba", 0xDB084, 0xDB0D0 - 0xDB084
    .global memcpy
    .thumb_func
memcpy:
    .incbin "baserom_jp.gba", 0xDB0D0, 0xDB134 - 0xDB0D0
    .global memmove
    .thumb_func
memmove:
    .incbin "baserom_jp.gba", 0xDB134, 0xDB1C0 - 0xDB134
    .global memset
    .thumb_func
memset:
    .incbin "baserom_jp.gba", 0xDB1C0, 0xDB218 - 0xDB1C0
    .global strcat
    .thumb_func
strcat:
    .incbin "baserom_jp.gba", 0xDB218, 0xDB264 - 0xDB218
    .global strcpy
    .thumb_func
strcpy:
    .incbin "baserom_jp.gba", 0xDB264, 0xDB2B4 - 0xDB264
    .global strlen
    .thumb_func
strlen:
    .incbin "baserom_jp.gba", 0xDB2B4, 0xDB2FC - 0xDB2B4
    .global RetryMemoryAllocation
    .thumb_func
RetryMemoryAllocation:
    .incbin "baserom_jp.gba", 0xDB2FC, 0xDB324 - 0xDB2FC
.else
    .global ReadSramFast_Core
    .thumb_func
ReadSramFast_Core:
    .incbin "baserom_us.gba", 0xDB3A0, 0xDB3C4 - 0xDB3A0
    .global ReadSramFast
    .thumb_func
ReadSramFast:
    .incbin "baserom_us.gba", 0xDB3C4, 0xDB4FC - 0xDB3C4
    .global WriteSramFastAndVerify
    .thumb_func
WriteSramFastAndVerify:
    .incbin "baserom_us.gba", 0xDB4FC, 0xDB534 - 0xDB4FC
    .global _call_via_r0
    .thumb_func
_call_via_r0:
    .incbin "baserom_us.gba", 0xDB534, 0xDB538 - 0xDB534
    .global _call_via_r1
    .thumb_func
_call_via_r1:
    .incbin "baserom_us.gba", 0xDB538, 0xDB53C - 0xDB538
    .global _call_via_r2
    .thumb_func
_call_via_r2:
    .incbin "baserom_us.gba", 0xDB53C, 0xDB540 - 0xDB53C
    .global _call_via_r3
    .thumb_func
_call_via_r3:
    .incbin "baserom_us.gba", 0xDB540, 0xDB544 - 0xDB540
    .global _call_via_r4
    .thumb_func
_call_via_r4:
    .incbin "baserom_us.gba", 0xDB544, 0xDB548 - 0xDB544
    .global _call_via_r5
    .thumb_func
_call_via_r5:
    .incbin "baserom_us.gba", 0xDB548, 0xDB54C - 0xDB548
    .global _call_via_r6
    .thumb_func
_call_via_r6:
    .incbin "baserom_us.gba", 0xDB54C, 0xDB550 - 0xDB54C
    .global _call_via_r7
    .thumb_func
_call_via_r7:
    .incbin "baserom_us.gba", 0xDB550, 0xDB564 - 0xDB550
    .global _call_via_ip
    .thumb_func
_call_via_ip:
    .incbin "baserom_us.gba", 0xDB564, 0xDB570 - 0xDB564
    .global memcmp
    .thumb_func
memcmp:
    .incbin "baserom_us.gba", 0xDB570, 0xDB5BC - 0xDB570
    .global memcpy
    .thumb_func
memcpy:
    .incbin "baserom_us.gba", 0xDB5BC, 0xDB620 - 0xDB5BC
    .global memmove
    .thumb_func
memmove:
    .incbin "baserom_us.gba", 0xDB620, 0xDB6AC - 0xDB620
    .global memset
    .thumb_func
memset:
    .incbin "baserom_us.gba", 0xDB6AC, 0xDB704 - 0xDB6AC
    .global strcat
    .thumb_func
strcat:
    .incbin "baserom_us.gba", 0xDB704, 0xDB750 - 0xDB704
    .global strcpy
    .thumb_func
strcpy:
    .incbin "baserom_us.gba", 0xDB750, 0xDB7A0 - 0xDB750
    .global strlen
    .thumb_func
strlen:
    .incbin "baserom_us.gba", 0xDB7A0, 0xDB7E8 - 0xDB7A0
    .global RetryMemoryAllocation
    .thumb_func
RetryMemoryAllocation:
    .incbin "baserom_us.gba", 0xDB7E8, 0xDB810 - 0xDB7E8
.endif
