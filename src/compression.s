    .include "asm/macro.inc"
    .syntax unified

    @ Only Unpack uses the ordinary C ABI. Helpers share the bit buffer in
    @ r2/r3, bit count/result in r4, workspace in r7 and state in r8-r11.
    @ The LZ copier also returns through its explicit even continuation labels.
    @ Do not expose these internal register protocols as C declarations.
    .section .text, "ax", %progbits
    .thumb

    thumb_func_start Unpack
Unpack:
    push {r4, r5, r6, r7, lr}
    mov r4, r8
    mov r5, sb
    mov r6, sl
    mov r7, fp
    push {r4, r5, r6, r7}
    ldr r2, .LUnpackReserveWorkspace @ =0xFFFFFBE0
    add sp, r2
    mov r7, sp
    ldm r0!, {r4}
    lsrs r4, r4, #8
    push {r4}
    mov r8, r4
    subs r1, #2
    add r8, r1
    movs r2, #0
    adds r3, r2, #0
    movs r4, #8
    bl ReadUnpackBits
    str r4, [r7]
    adds r6, r4, #0
    lsls r4, r4, #0x1b
    lsrs r4, r4, #0x1e
    subs r4, #1
    beq .LUnpackUseHuffman4
    subs r4, #1
    beq .LUnpackUseHuffman8
    ldr r5, .LUnpackRawReader @ =ReadUnpackRawByte
    b .LUnpackSelectPacketDecoder
.LUnpackUseHuffman4:
    movs r4, #4
    ldr r5, .LUnpackHuffman4Reader @ =ReadUnpackHuffman4Byte
    b .LUnpackBuildTree
.LUnpackUseHuffman8:
    movs r4, #8
    ldr r5, .LUnpackHuffman8Reader @ =ReadUnpackHuffman8Byte
.LUnpackBuildTree:
    bl BuildUnpackHuffmanTree
.LUnpackSelectPacketDecoder:
    mov sb, r5
    push {r1}
    lsls r6, r6, #0x1d
    lsrs r6, r6, #0x1d
    subs r6, #1
    beq .LUnpackDecodeLz1
    subs r6, #1
    beq .LUnpackDecodeLz2
    subs r6, #1
    beq .LUnpackDecodeLz3
    subs r6, #1
    beq .LUnpackDecodeRaw
    bl DecodeUnpackLz0
    b .LUnpackSelectDelta
.LUnpackDecodeLz1:
    bl DecodeUnpackLz1
    b .LUnpackSelectDelta
.LUnpackDecodeLz2:
    bl DecodeUnpackLz2
    b .LUnpackSelectDelta
.LUnpackDecodeLz3:
    bl DecodeUnpackLz3
    b .LUnpackSelectDelta
.LUnpackDecodeRaw:
    bl DecodeUnpackRawBytes
.LUnpackSelectDelta:
    pop {r0}
    ldr r4, [r7]
    lsls r4, r4, #0x18
    lsrs r4, r4, #0x1d
    subs r4, #1
    beq .LUnpackUndoNibbleDelta
    subs r4, #1
    beq .LUnpackUndoByteDelta
    subs r4, #1
    beq .LUnpackUndoHalfwordDelta
    subs r4, #1
    beq .LUnpackUndoByteLaneDelta
    b .LUnpackReturn
.LUnpackUndoNibbleDelta:
    bl UndoUnpackNibbleDelta
    b .LUnpackReturn
.LUnpackUndoByteDelta:
    bl UndoUnpackByteDelta
    b .LUnpackReturn
.LUnpackUndoHalfwordDelta:
    bl UndoUnpackHalfwordDelta
    b .LUnpackReturn
.LUnpackUndoByteLaneDelta:
    bl UndoUnpackByteLaneDelta
.LUnpackReturn:
    pop {r0}
    ldr r2, .LUnpackReleaseWorkspace @ =0x00000420
    add sp, r2
    pop {r4, r5, r6, r7}
    mov r8, r4
    mov sb, r5
    mov sl, r6
    mov fp, r7
    pop {r4, r5, r6, r7}
    pop {r1}
    bx r1

    thumb_func_start BuildUnpackHuffmanTree
BuildUnpackHuffmanTree:
    push {r1, r5, r6, lr}
    mov sl, r4
    movs r6, #1
    subs r5, r6, #2
    lsls r6, r4
    adds r4, r5, #0
    adds r1, r7, #0
    adds r1, #0x20
.LHuffmanClearNodes:
    stm r1!, {r4, r5}
    subs r6, #2
    bgt .LHuffmanClearNodes
    movs r4, #0x20
    mov fp, r4
    movs r5, #0
    mov ip, r5
    mov r6, sl
    lsls r6, r6, #1
.LHuffmanReadLevel:
    lsls r5, r5, #1
    mov r4, sl
    bl ReadUnpackBits
    tst r4, r4
    beq .LHuffmanNextLevel
    push {r6}
.LHuffmanInsertCode:
    mov sb, r4
    movs r1, #0x20
    mov r6, ip
    tst r6, r6
    beq .LHuffmanStoreLeaf
.LHuffmanFollowBranch:
    adds r4, r5, #0
    lsrs r4, r6
    lsls r4, r4, #0x1f
    lsrs r4, r4, #0x1e
    adds r4, r4, r1
    ldrsh r1, [r7, r4]
    tst r1, r1
    bpl .LHuffmanNextBit
    mov r1, fp
    adds r1, #4
    mov fp, r1
    strh r1, [r7, r4]
.LHuffmanNextBit:
    subs r6, #1
    bne .LHuffmanFollowBranch
.LHuffmanStoreLeaf:
    lsls r6, r5, #0x1f
    lsrs r6, r6, #0x1e
    adds r6, r6, r1
    mov r4, sl
    bl ReadUnpackBits
    mvns r4, r4
    strh r4, [r7, r6]
    adds r5, #1
    mov r4, sb
    subs r4, #1
    bne .LHuffmanInsertCode
    pop {r6}
.LHuffmanNextLevel:
    movs r1, #1
    add ip, r1
    subs r6, #1
    bne .LHuffmanReadLevel
    pop {r1, r5, r6, pc}

    non_word_aligned_thumb_func_start ReadUnpackRawByte
ReadUnpackRawByte:
    movs r4, #8
    b ReadUnpackBits

    non_word_aligned_thumb_func_start ReadUnpackHuffman4Byte
ReadUnpackHuffman4Byte:
    push {r5, r6, lr}
    bl ReadUnpackHuffmanSymbol
    lsls r6, r4, #4
    bl ReadUnpackHuffmanSymbol
    orrs r4, r6
    pop {r5, r6, pc}

    non_word_aligned_thumb_func_start ReadUnpackHuffman8Byte
ReadUnpackHuffman8Byte:
    push {r5, lr}
    bl ReadUnpackHuffmanSymbol
    pop {r5, pc}

    non_word_aligned_thumb_func_start ReadUnpackHuffmanSymbol
ReadUnpackHuffmanSymbol:
    movs r4, #0x20
.LHuffmanReadBit:
    subs r3, #1
    bmi RefillUnpackHuffmanBits
.LHuffmanSelectChild:
    lsrs r5, r2, #0x1f
    lsls r2, r2, #1
    lsls r5, r5, #1
    adds r5, r5, r4
    ldrsh r4, [r7, r5]
    tst r4, r4
    bpl .LHuffmanReadBit
    mvns r4, r4
    bx lr

    non_word_aligned_thumb_func_start RefillUnpackHuffmanBits
RefillUnpackHuffmanBits:
    ldm r0!, {r2}
    adds r3, #0x20
    b .LHuffmanSelectChild
    non_word_aligned_thumb_func_start ReadUnpackBits
ReadUnpackBits:
    push {r5, r6, lr}
    movs r5, #0x20
    subs r5, r5, r4
    adds r6, r2, #0
    lsrs r6, r5
    subs r3, r3, r4
    bmi RefillUnpackBitField
    lsls r2, r4
    adds r4, r6, #0
    pop {r5, r6, pc}

    thumb_func_start RefillUnpackBitField
RefillUnpackBitField:
    ldm r0!, {r2}
    rsbs r5, r3, #0
    adds r4, r2, #0
    lsls r2, r5
    adds r3, #0x20
    lsrs r4, r3
    orrs r4, r6
    pop {r5, r6, pc}
    .align 2, 0
.LUnpackReserveWorkspace: .word 0xFFFFFBE0
.LUnpackRawReader: .word ReadUnpackRawByte
.LUnpackHuffman4Reader: .word ReadUnpackHuffman4Byte
.LUnpackHuffman8Reader: .word ReadUnpackHuffman8Byte
.LUnpackReleaseWorkspace: .word 0x00000420
