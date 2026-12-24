    .include "asm/macro.inc"
    .syntax unified

    @ Packet and delta decoders share Unpack's internal register ABI.
    @ ReadUnpackBits is a real entry in the stream decoder, not a C call.
    .section .text, "ax", %progbits
    .thumb

    thumb_func_start DecodeUnpackRawBytes
DecodeUnpackRawBytes:
    push {lr}
    mov r6, r8
    subs r6, r6, r1
.LUnpackRawReadByte:
    mov lr, pc
    bx sb
.LUnpackRawAppendByte:
    adds r1, #1
    lsls r5, r1, #31
    bmi .LUnpackRawAdvance
    lsls r4, r4, #8
    add r4, sl
    strh r4, [r1, #0]
.LUnpackRawAdvance:
    mov sl, r4
    subs r6, #1
    bne .LUnpackRawReadByte
    pop {r4}
    bx r4

    thumb_func_start DecodeUnpackLz0
DecodeUnpackLz0:
    push {lr}
    movs r5, #2
    bl ReadUnpackDistanceLadder
    ldr r4, .LUnpackLz0ReturnAddress
    mov ip, r4
.LUnpackLz0ReadTag:
    movs r4, #2
    bl ReadUnpackBits
    cmp r4, #2
    blo .LUnpackLz0ReadDistance
    beq .LUnpackLz0ReadLiteralCount
    movs r4, #6
    bl ReadUnpackBits
    adds r6, r4, #1
    movs r4, #8
    bl ReadUnpackBits
    adds r1, #1
    lsls r5, r1, #0x1f
    bmi .LUnpackLz0RepeatByte
    lsls r4, r4, #8
    add r4, sl
    strh r4, [r1]
.LUnpackLz0RepeatByte:
    mov sl, r4
    movs r5, #1
    b CopyUnpackBackReference
.LUnpackLz0ReadDistance:
    lsls r5, r4, #2
    adds r5, r5, r7
    ldrb r4, [r5, #6]
    bl ReadUnpackBits
    ldrh r5, [r5, #4]
    adds r5, r5, r4
    movs r4, #6
    bl ReadUnpackBits
    adds r6, r4, #3
    b CopyUnpackBackReference
.LUnpackLz0ReadLiteralCount:
    movs r4, #6
    bl ReadUnpackBits
    adds r6, r4, #1
.LUnpackLz0ReadLiteral:
    mov lr, pc
    bx sb
.LUnpackLz0AppendLiteral:
    adds r1, #1
    lsls r5, r1, #31
    bmi .LUnpackLz0NextLiteral
    lsls r4, r4, #8
    add r4, sl
    strh r4, [r1, #0]
.LUnpackLz0NextLiteral:
    mov sl, r4
    subs r6, #1
    bne .LUnpackLz0ReadLiteral
.LUnpackLz0Continue:
    cmp r1, r8
    bcc .LUnpackLz0ReadTag
    pop {r4}
    bx r4

    non_word_aligned_thumb_func_start DecodeUnpackLz1
DecodeUnpackLz1:
    push {lr}
    movs r5, #4
    bl ReadUnpackDistanceLadder
    ldr r4, .LUnpackLz1ReturnAddress
    mov ip, r4
.LUnpackLz1ReadFlag:
    subs r3, #1
    bmi .LUnpackLz1RefillFlag
.LUnpackLz1TestFlag:
    lsls r2, r2, #1
    blo .LUnpackLz1ReadLiteral
    movs r4, #2
    bl ReadUnpackBits
    lsls r5, r4, #2
    adds r5, r5, r7
    ldrb r4, [r5, #6]
    bl ReadUnpackBits
    ldrh r5, [r5, #4]
    adds r5, r5, r4
    movs r4, #4
    bl ReadUnpackBits
    adds r6, r4, #3
    b CopyUnpackBackReference
.LUnpackLz1ReadLiteral:
    mov lr, pc
    bx sb
.LUnpackLz1AppendLiteral:
    adds r1, #1
    lsls r6, r1, #31
    bmi .LUnpackLz1FinishLiteral
    lsls r4, r4, #8
    add r4, sl
    strh r4, [r1, #0]
.LUnpackLz1FinishLiteral:
    mov sl, r4
.LUnpackLz1Continue:
    cmp r1, r8
    bcc .LUnpackLz1ReadFlag
    pop {r4}
    bx r4
.LUnpackLz1RefillFlag:
    ldm r0!, {r2}
    adds r3, #0x20
    b .LUnpackLz1TestFlag

    thumb_func_start DecodeUnpackLz2
DecodeUnpackLz2:
    push {lr}
    movs r5, #7
    bl ReadUnpackDistanceLadder
    ldr r4, .LUnpackLz2ReturnAddress
    mov ip, r4
.LUnpackLz2ReadFlag:
    subs r3, #1
    bmi .LUnpackLz2RefillFlag
.LUnpackLz2TestFlag:
    lsls r2, r2, #1
    blo .LUnpackLz2ReadLiteral
    movs r4, #3
    bl ReadUnpackBits
    cmp r4, #7
    beq .LUnpackLz2StartLongRun
    lsls r5, r4, #2
    adds r5, r5, r7
    ldrb r4, [r5, #6]
    bl ReadUnpackBits
    ldrh r5, [r5, #4]
    adds r5, r5, r4
    movs r4, #4
    bl ReadUnpackBits
    adds r6, r4, #3
    b CopyUnpackBackReference
.LUnpackLz2StartLongRun:
    movs r6, #0
.LUnpackLz2ReadLongCount:
    movs r4, #4
    bl ReadUnpackBits
    lsls r6, r6, #4
    adds r6, r6, r4
    lsrs r6, r6, #1
    bhs .LUnpackLz2ReadLongCount
    subs r3, #1
    bmi .LUnpackLz2RefillLongFlag
.LUnpackLz2TestLongFlag:
    lsls r2, r2, #1
    blo .LUnpackLz2StartLiteralRun
    movs r4, #3
    bl ReadUnpackBits
    lsls r5, r4, #2
    adds r5, r5, r7
    ldrb r4, [r5, #6]
    bl ReadUnpackBits
    ldrh r5, [r5, #4]
    adds r5, r5, r4
    movs r4, #4
    bl ReadUnpackBits
    lsls r6, r6, #4
    adds r6, r6, r4
    adds r6, #3
    b CopyUnpackBackReference
.LUnpackLz2StartLiteralRun:
    adds r6, #1
.LUnpackLz2ReadRunByte:
    mov lr, pc
    bx sb
.LUnpackLz2AppendRunByte:
    adds r1, #1
    lsls r5, r1, #31
    bmi .LUnpackLz2NextRunByte
    lsls r4, r4, #8
    add r4, sl
    strh r4, [r1, #0]
.LUnpackLz2NextRunByte:
    mov sl, r4
    subs r6, #1
    bne .LUnpackLz2ReadRunByte
    b .LUnpackLz2Continue
.LUnpackLz2ReadLiteral:
    mov lr, pc
    bx sb
.LUnpackLz2AppendLiteral:
    adds r1, #1
    lsls r5, r1, #31
    bmi .LUnpackLz2FinishLiteral
    lsls r4, r4, #8
    add r4, sl
    strh r4, [r1, #0]
.LUnpackLz2FinishLiteral:
    mov sl, r4
.LUnpackLz2Continue:
    cmp r1, r8
    bcc .LUnpackLz2ReadFlag
    pop {r4}
    bx r4
.LUnpackLz2RefillFlag:
    ldm r0!, {r2}
    adds r3, #0x20
    b .LUnpackLz2TestFlag
.LUnpackLz2RefillLongFlag:
    ldm r0!, {r2}
    adds r3, #0x20
    b .LUnpackLz2TestLongFlag

    thumb_func_start DecodeUnpackLz3
DecodeUnpackLz3:
    push {lr}
    movs r5, #3
    bl ReadUnpackDistanceLadder
.LUnpackLz3ReadFlag:
    subs r3, #1
    bmi .LUnpackLz3RefillFlag
.LUnpackLz3TestFlag:
    lsls r2, r2, #1
    bhs .LUnpackLz3ReadDistanceClass
    mov lr, pc
    bx sb
.LUnpackLz3ReadLiteralHighByte:
    adds r5, r4, #0
    mov lr, pc
    bx sb
    lsls r4, r4, #8
    orrs r4, r5
    adds r1, #2
    strh r4, [r1, #0]
    b .LUnpackLz3CheckEnd
.LUnpackLz3ReadDistanceClass:
    movs r4, #2
    bl ReadUnpackBits
    cmp r4, #3
    beq .LUnpackLz3StartLongRun
    lsls r5, r4, #2
    adds r5, r5, r7
    ldrb r4, [r5, #6]
    bl ReadUnpackBits
    ldrh r5, [r5, #4]
    adds r5, r5, r4
    lsls r5, r5, #1
    movs r4, #3
    bl ReadUnpackBits
    adds r6, r4, #2
    b .LUnpackLz3GetCopySource
.LUnpackLz3StartLongRun:
    movs r6, #0
.LUnpackLz3ReadLongCount:
    movs r4, #3
    bl ReadUnpackBits
    lsls r6, r6, #3
    adds r6, r6, r4
    lsrs r6, r6, #1
    bhs .LUnpackLz3ReadLongCount
    subs r3, #1
    bmi .LUnpackLz3RefillLongFlag
.LUnpackLz3TestLongFlag:
    lsls r2, r2, #1
    blo .LUnpackLz3StartLiteralRun
    movs r4, #2
    bl ReadUnpackBits
    lsls r5, r4, #2
    adds r5, r5, r7
    ldrb r4, [r5, #6]
    bl ReadUnpackBits
    ldrh r5, [r5, #4]
    adds r5, r5, r4
    lsls r5, r5, #1
    movs r4, #3
    bl ReadUnpackBits
    lsls r6, r6, #3
    adds r6, r6, r4
    adds r6, #2
    b .LUnpackLz3GetCopySource
.LUnpackLz3StartLiteralRun:
    adds r6, #1
.LUnpackLz3ReadRunLowByte:
    mov lr, pc
    bx sb
.LUnpackLz3ReadRunHighByte:
    adds r5, r4, #0
    mov lr, pc
    bx sb
    lsls r4, r4, #8
    adds r4, r4, r5
    adds r1, #2
    strh r4, [r1, #0]
    subs r6, #1
    bne .LUnpackLz3ReadRunLowByte
    b .LUnpackLz3CheckEnd
.LUnpackLz3GetCopySource:
    subs r5, r1, r5
.LUnpackLz3CopyHalfword:
    adds r5, #2
    ldrh r4, [r5]
    adds r1, #2
    strh r4, [r1]
    subs r6, #1
    bne .LUnpackLz3CopyHalfword
.LUnpackLz3CheckEnd:
    cmp r1, r8
    blo .LUnpackLz3ReadFlag
    pop {r4}
    bx r4
.LUnpackLz3RefillFlag:
    ldm r0!, {r2}
    adds r3, #0x20
    b .LUnpackLz3TestFlag
.LUnpackLz3RefillLongFlag:
    ldm r0!, {r2}
    adds r3, #0x20
    b .LUnpackLz3TestLongFlag
    .global CopyUnpackBackReference
    .thumb_func
CopyUnpackBackReference:
    mov lr, ip
    push {r2, lr}
    mov r2, sl
    cmp r5, #1
    beq RepeatUnpackPreviousByte
    lsls r4, r5, #0x1f
    bne CopyUnpackOddDistanceBackReference
    subs r5, r1, r5
    lsls r4, r5, #0x1f
    beq .LUnpackCopyAlignedPair
    adds r5, #1
    ldrh r4, [r5]
    lsrs r4, r4, #8
    lsls r4, r4, #8
    orrs r4, r2
    adds r1, #1
    strh r4, [r1]
    subs r6, #1
    beq .LUnpackFinishAlignedCopy
.LUnpackCopyAlignedPair:
    adds r5, #2
    ldrh r4, [r5]
    adds r1, #2
    strh r4, [r1]
    subs r6, #2
    bgt .LUnpackCopyAlignedPair
    lsls r4, r4, #0x18
    lsrs r2, r4, #0x18
    adds r1, r1, r6
.LUnpackFinishAlignedCopy:
    mov sl, r2
    pop {r2, pc}

    thumb_func_start CopyUnpackOddDistanceBackReference
CopyUnpackOddDistanceBackReference:
    subs r5, r1, r5
    lsls r4, r5, #0x1f
    beq .LUnpackAlignOddCopy
    adds r5, #1
    ldrh r2, [r5]
    lsrs r2, r2, #8
    adds r1, #1
    subs r6, #1
    beq .LUnpackFinishOddCopy
.LUnpackAlignOddCopy:
    subs r1, #1
.LUnpackCopyOddPair:
    adds r5, #2
    ldrh r4, [r5]
    lsls r4, r4, #8
    orrs r4, r2
    adds r1, #2
    strh r4, [r1]
    lsrs r2, r4, #0x10
    subs r6, #2
    bgt .LUnpackCopyOddPair
    adds r6, #1
    adds r1, r1, r6
.LUnpackFinishOddCopy:
    mov sl, r2
    pop {r2, pc}

    non_word_aligned_thumb_func_start RepeatUnpackPreviousByte
RepeatUnpackPreviousByte:
    lsls r4, r1, #0x1f
    bpl .LUnpackLoadPreviousByte
    lsls r4, r2, #8
    orrs r4, r2
    adds r1, #1
    adds r6, #1
    b .LUnpackStoreRepeat
.LUnpackLoadPreviousByte:
    ldrh r4, [r1]
    lsrs r4, r4, #8
    lsls r2, r4, #8
    orrs r4, r2
.LUnpackAdvanceRepeat:
    adds r1, #2
.LUnpackStoreRepeat:
    strh r4, [r1]
    subs r6, #2
    bgt .LUnpackAdvanceRepeat
    lsrs r2, r4, #8
    adds r1, r1, r6
    mov sl, r2
    pop {r2, pc}

    thumb_func_start ReadUnpackDistanceLadder
ReadUnpackDistanceLadder:
    push {r1, r7, lr}
    movs r6, #1
.LUnpackReadDistanceClass:
    movs r4, #4
    bl ReadUnpackBits
    adds r4, #1
    strb r4, [r7, #6]
    strh r6, [r7, #4]
    adds r7, #4
    movs r1, #1
    lsls r1, r4
    adds r6, r6, r1
    subs r5, #1
    bne .LUnpackReadDistanceClass
    pop {r1, r7, pc}
    .align 2, 0
    @ LZ modes 0/1/2 return from the shared back-reference copier here.
    @ These even labels are popped into pc, not used as Thumb function pointers.
.LUnpackLz0ReturnAddress: .word .LUnpackLz0Continue
.LUnpackLz1ReturnAddress: .word .LUnpackLz1Continue
.LUnpackLz2ReturnAddress: .word .LUnpackLz2Continue

    thumb_func_start UndoUnpackNibbleDelta
UndoUnpackNibbleDelta:
    movs r6, #0xf
    movs r5, #0
.LUnpackNextNibbleDelta:
    ldrh r2, [r0, #2]
    lsrs r1, r2, #4
    lsrs r3, r2, #0xc
    lsrs r4, r2, #8
    adds r1, r1, r5
    adds r2, r2, r1
    adds r3, r3, r2
    adds r5, r4, r3
    ands r1, r6
    ands r2, r6
    ands r5, r6
    lsls r1, r1, #4
    lsls r3, r3, #0xc
    lsls r4, r5, #8
    orrs r1, r2
    orrs r1, r3
    orrs r1, r4
    strh r1, [r0, #2]
    adds r0, #2
    cmp r0, r8
    blo .LUnpackNextNibbleDelta
    bx lr

    thumb_func_start UndoUnpackByteDelta
UndoUnpackByteDelta:
    movs r5, #0xff
    movs r4, #0
.LUnpackNextByteDelta:
    ldrh r2, [r0, #2]
    lsrs r3, r2, #8
    adds r2, r2, r4
    ands r2, r5
    adds r4, r3, r2
    lsls r1, r4, #8
    orrs r1, r2
    strh r1, [r0, #2]
    adds r0, #2
    cmp r0, r8
    blo .LUnpackNextByteDelta
    bx lr

    thumb_func_start UndoUnpackHalfwordDelta
UndoUnpackHalfwordDelta:
    movs r4, #0
.LUnpackNextHalfwordDelta:
    ldrh r2, [r0, #2]
    adds r4, r4, r2
    strh r4, [r0, #2]
    adds r0, #2
    cmp r0, r8
    blo .LUnpackNextHalfwordDelta
    bx lr

    thumb_func_start UndoUnpackByteLaneDelta
UndoUnpackByteLaneDelta:
    movs r3, #0xff
    lsls r6, r3, #8
    movs r4, #0
    movs r5, #0
.LUnpackNextByteLaneDelta:
    ldrh r2, [r0, #2]
    adds r4, r4, r2
    ands r4, r3
    adds r5, r5, r2
    ands r5, r6
    adds r1, r5, #0
    orrs r1, r4
    strh r1, [r0, #2]
    adds r0, #2
    cmp r0, r8
    blo .LUnpackNextByteLaneDelta
    bx lr
