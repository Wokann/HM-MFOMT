    .section .rodata
    .balign 4
.ifdef REGION_JP
    .word gText_FarmDegree_Shipment
    .word gText_FarmDegree_Fishing
    .word gText_FarmDegree_Animals
    .word gText_FarmDegree_People
    .word gText_FarmDegree_Cooking
    .word gText_FarmDegree_Building
    .word gText_FarmDegree_Tools
    .word gText_FarmDegree_Letters
    .word gText_FarmDegree_Events
    .word gText_FarmDegree_Heroine
    .word gText_FarmDegree_Total
.else
    .word gText_FarmDegree_Shipment
    .word gText_FarmDegree_Fishing
    .word gText_FarmDegree_Animals
    .word gText_FarmDegree_People
    .word gText_FarmDegree_Cooking
    .word gText_FarmDegree_Building
    .word gText_FarmDegree_Tools
    .word gText_FarmDegree_Letters
    .word gText_FarmDegree_Events
    .word gText_FarmDegree_Heroine
    .word gText_FarmDegree_Total
.endif
