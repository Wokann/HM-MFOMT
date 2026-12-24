    .include "asm/macro.inc"
    .include "asm/gba.inc"

    .include "asm/m4a.inc"

    .syntax unified

    .text

    thumb_func_start MultByQ32
MultByQ32:

    adr    r2, 1f
    bx     r2
    .arm
1:
    umull  r2, r3, r0, r1
    add    r0, r3, 0
    bx     lr

    thumb_func_end MultByQ32

    thumb_func_start SoundMain
SoundMain:

    @ id check
    ldr    r0, .Llt_SOUND_INFO_PTR
    ldr    r0, [r0]
    ldr    r2, .Llt_ID_NUMBER
    ldr    r3, [r0, O_SoundInfo_ident]
    cmp    r2, r3
    beq    1f

    @ end if id check failed
    bx     lr

1:
    adds   r3, 1
    str    r3, [r0, O_SoundInfo_ident]

    push   {r4, r5, r6, r7, lr}
    mov    r1, r8
    mov    r2, r9
    mov    r3, r10
    mov    r4, r11
    push   {r0, r1, r2, r3, r4}
    sub    sp, 0x18

    ldrb   r1, [r0, O_SoundInfo_max_lines]
    cmp    r1, 0 @ if max_lines is 0, there is no maximum
    beq    2f

    ldr    r2, .Llt_REG_VCOUNT
    ldrb   r2, [r2]
    cmp    r2, VCOUNT_VBLANK_START
    bhs    1f

    adds   r2, VCOUNT_TOTAL_SCANLINES

1:
    adds   r1, r1, r2

2:
    str    r1, [sp, 0x14]

    ldr    r3, [r0, O_SoundInfo_mplay_head_func]
    cmp    r3, 0
    beq    1f

    ldr    r0, [r0, O_SoundInfo_mplay_head]
    bl     .Lcall_via_r3

    ldr    r0, [sp, 0x18] @ restore r0 = *SOUND_INFO_PTR

1:
    ldr    r3, [r0, O_SoundInfo_cgb_sound_func]
    bl     .Lcall_via_r3

    ldr    r0, [sp, 0x18] @ restore r0 = *SOUND_INFO_PTR

    ldr    r3, [r0, O_SoundInfo_pcm_samples_per_vblank]
    mov    r8, r3

    ldr    r5, .Llt_O_SoundInfo_pcm_buffer
    adds   r5, r0

    ldrb   r4, [r0, 4]
    subs   r7, r4, 1
    bls    1f

    ldrb   r1, [r0, 11]
    subs   r1, r1, r7
    mov    r2, r8
    muls   r2, r1, r2
    adds   r5, r5, r2

1:
    str    r5, [sp, 0x08]

    ldr    r6, .Llt_PCM_DMA_BUF_SIZE
    ldr    r3, .Llt_SoundMainRam
    bx     r3

    .align 2, 0
.Llt_SOUND_INFO_PTR:         .word SOUND_INFO_PTR
.Llt_ID_NUMBER:              .word ID_NUMBER
.Llt_SoundMainRam:           .word SoundMainRam + 1
.Llt_REG_VCOUNT:             .word REG_VCOUNT
.Llt_O_SoundInfo_pcm_buffer: .word O_SoundInfo_pcm_buffer
.Llt_PCM_DMA_BUF_SIZE:       .word PCM_DMA_BUF_SIZE

    .global SoundMainRam_load
    .type SoundMainRam_load, %function
SoundMainRam_load:

    ldrb   r3, [r0, O_SoundInfo_reverb]
    cmp    r3, 0
    beq    .LSoundMainRam_no_reverb

    adr    r1, .LSoundMainRam_reverb
    bx     r1

    .arm
.LSoundMainRam_reverb:
    cmp    r4, 2
    addeq  r7, r0, O_SoundInfo_pcm_buffer
    addne  r7, r5, r8
    mov    r4, r8

1:
    ldsb   r0, [r5, r6]
    ldsb   r1, [r5]
    add    r0, r1
    ldsb   r1, [r7, r6]
    add    r0, r1
    ldsb   r1, [r7], 1
    add    r0, r1
    mul    r1, r0, r3
    mov    r0, r1, asr 9
    tst    r0, 0x80
    addne  r0, 1
    strb   r0, [r5, r6]
    strb   r0, [r5], 1
    subs   r4, r4, 1
    bgt    1b

    adr    r0, .LSoundMainRam_end_reverb + 1 @ plus 1 because THUMB
    bx     r0

    .thumb
.LSoundMainRam_no_reverb:
    movs   r0, 0
    mov    r1, r8
    adds   r6, r5
    lsrs   r1, 3
    bcc    .LSoundMainRam_no_reverb_ok
    stm    r5!, {r0}
    stm    r6!, {r0}
.LSoundMainRam_no_reverb_ok:
    lsrs   r1, 1
    bcc    .LSoundMainRam_no_reverb_lop
    stm    r5!, {r0}
    stm    r6!, {r0}
    stm    r5!, {r0}
    stm    r6!, {r0}
.LSoundMainRam_no_reverb_lop:
    stm    r5!, {r0}
    stm    r6!, {r0}
    stm    r5!, {r0}
    stm    r6!, {r0}
    stm    r5!, {r0}
    stm    r6!, {r0}
    stm    r5!, {r0}
    stm    r6!, {r0}
    subs   r1, 1
    bgt    .LSoundMainRam_no_reverb_lop

.LSoundMainRam_end_reverb:
    ldr    r4, [sp, 0x18]

    ldr    r0, [r4, O_SoundInfo_div_freq]
    mov    r12, r0
    ldrb   r0, [r4, O_SoundInfo_max_chans]
    adds   r4, O_SoundInfo_chans

.LSoundMainRam_chan_lop:
    str    r0, [sp, 0x04]

    ldr    r3, [r4, O_SoundChannel_wav]

    ldr    r0, [sp, 0x14]
    cmp    r0, 0
    beq    2f

    ldr    r1, =REG_VCOUNT
    ldrb   r1, [r1]
    cmp    r1, VCOUNT_VBLANK_START
    bhs    1f

    adds   r1, VCOUNT_TOTAL_SCANLINES

1:
    cmp    r1, r0
    blo    2f
    b      .LSoundMainRam_end

    .pool

2:
    ldrb   r6, [r4, O_SoundChannel_flags]
    movs   r0, SOUND_CHANNEL_SF_ON
    tst    r0, r6
    bne    1f
    b      .LSoundMainRam_chan_continue

1:
    movs   r0, SOUND_CHANNEL_SF_START
    tst    r0, r6
    beq    .LSoundMainRam_update_envelope

    movs   r0, SOUND_CHANNEL_SF_STOP
    tst    r0, r6
    bne    .LSoundMainRam_stop_channel

    movs   r6, SOUND_CHANNEL_SF_ENV_ATTACK
    strb   r6, [r4, O_SoundChannel_flags]
    adds   r0, r3, 0
    adds   r0, O_WaveData_data
    str    r0, [r4, O_SoundChannel_current_ptr]
    ldr    r0, [r3, O_WaveData_size]
    str    r0, [r4, O_SoundChannel_count]
    movs   r5, 0
    strb   r5, [r4, O_SoundChannel_envelope_volume]
    str    r5, [r4, O_SoundChannel_fw]
    ldrb   r2, [r3, O_WaveData_flags]
    movs   r0, WAVE_DATA_FLAG_LOOP
    tst    r0, r2
    beq    .LSoundMainRam_attack

    movs   r0, SOUND_CHANNEL_SF_LOOP
    orrs   r6, r0
    strb   r6, [r4, O_SoundChannel_flags]
    b      .LSoundMainRam_attack

.LSoundMainRam_update_envelope:
    ldrb   r5, [r4, O_SoundChannel_envelope_volume]
    movs   r0, SOUND_CHANNEL_SF_IEC
    tst    r0, r6
    beq    .LSoundMainRam_check_release

    ldrb   r0, [r4, O_SoundChannel_pseudo_echo_length]
    subs   r0, 1
    strb   r0, [r4, O_SoundChannel_pseudo_echo_length]
    bhi    .LSoundMainRam_store_envelope

.LSoundMainRam_stop_channel:
    movs   r0, 0
    strb   r0, [r4, O_SoundChannel_flags]
    b      .LSoundMainRam_chan_continue

.LSoundMainRam_check_release:
    movs   r0, SOUND_CHANNEL_SF_STOP
    tst    r0, r6
    beq    .LSoundMainRam_check_decay

    ldrb   r0, [r4, O_SoundChannel_release]
    muls   r5, r0
    lsrs   r5, 8
    ldrb   r0, [r4, O_SoundChannel_pseudo_echo_volume]
    cmp    r5, r0
    bhi    .LSoundMainRam_store_envelope

.LSoundMainRam_start_pseudo_echo:
    ldrb   r5, [r4, O_SoundChannel_pseudo_echo_volume]
    cmp    r5, 0
    beq    .LSoundMainRam_stop_channel

    movs   r0, SOUND_CHANNEL_SF_IEC
    orrs   r6, r0
    strb   r6, [r4, O_SoundChannel_flags]
    b      .LSoundMainRam_store_envelope

.LSoundMainRam_check_decay:
    movs   r2, SOUND_CHANNEL_SF_ENV
    ands   r2, r6
    cmp    r2, SOUND_CHANNEL_SF_ENV_DECAY
    bne    .LSoundMainRam_check_attack

    ldrb   r0, [r4, O_SoundChannel_decay]
    muls   r5, r0
    lsrs   r5, 8
    ldrb   r0, [r4, O_SoundChannel_sustain]
    cmp    r5, r0
    bhi    .LSoundMainRam_store_envelope

    adds   r5, r0, 0
    beq    .LSoundMainRam_start_pseudo_echo

    subs   r6, 1
    strb   r6, [r4, O_SoundChannel_flags]
    b      .LSoundMainRam_store_envelope

.LSoundMainRam_check_attack:
    cmp    r2, SOUND_CHANNEL_SF_ENV_ATTACK
    bne    .LSoundMainRam_store_envelope

.LSoundMainRam_attack:
    ldrb   r0, [r4, O_SoundChannel_attack]
    adds   r5, r0
    cmp    r5, 0xFF
    bcc    .LSoundMainRam_store_envelope

    movs   r5, 0xFF
    subs   r6, 1
    strb   r6, [r4, O_SoundChannel_flags]

.LSoundMainRam_store_envelope:
    strb   r5, [r4, O_SoundChannel_envelope_volume]
    ldr    r0, [sp, 0x18]
    ldrb   r0, [r0, O_SoundChannel_release]
    adds   r0, 1
    muls   r0, r5
    lsrs   r5, r0, 4
    ldrb   r0, [r4, O_SoundChannel_volume_right]
    muls   r0, r5
    lsrs   r0, 8
    strb   r0, [r4, O_SoundChannel_envelope_volume_right]
    ldrb   r0, [r4, O_SoundChannel_volume_left]
    muls   r0, r5
    lsrs   r0, 8
    strb   r0, [r4, O_SoundChannel_envelope_volume_left]
    movs   r0, SOUND_CHANNEL_SF_LOOP
    ands   r0, r6
    str    r0, [sp, 0x10]
    beq    .LSoundMainRam_prepare_mix

    adds   r0, r3, 0
    adds   r0, O_WaveData_data
    ldr    r1, [r3, O_WaveData_loop_start]
    adds   r0, r1
    str    r0, [sp, 0x0C]
    ldr    r0, [r3, O_WaveData_size]
    subs   r0, r1
    str    r0, [sp, 0x10]

.LSoundMainRam_prepare_mix:
    ldr    r5, [sp, 0x8]
    ldr    r2, [r4, O_SoundChannel_count]
    ldr    r3, [r4, O_SoundChannel_current_ptr]
    adr    r0, .LSoundMainRam_mix_channel
    bx     r0

    .arm
.LSoundMainRam_mix_channel:
    str    r8, [sp]

    ldrb   r10, [r4, O_SoundChannel_envelope_volume_right]
    ldrb   r11, [r4, O_SoundChannel_envelope_volume_left]
    mov    r10, r10, lsl 16
    mov    r11, r11, lsl 16

    ldrb   r0, [r4, O_SoundChannel_type]
    tst    r0, 0x8
    beq    .LSoundMainRam_resample

.LSoundMainRam_fixed_rate:
    cmp    r2, 4
    ble    .LSoundMainRam_load_tail_word

    subs   r2, r2, r8
    movgt  lr, 0
    bgt    .LSoundMainRam_load_fixed_word

    mov    lr, r8
    add    r2, r8
    sub    r8, r2, 4
    sub    lr, r8
    ands   r2, 0x3
    moveq  r2, 4

.LSoundMainRam_load_fixed_word:
    ldr    r6, [r5]
    ldr    r7, [r5, PCM_DMA_BUF_SIZE]

.LSoundMainRam_mix_fixed_sample:
    ldsb   r0, [r3], 1
    mul    r1, r10, r0
    bic    r1, 0xFF0000
    add    r6, r1, r6, ror 8
    mul    r1, r11, r0
    bic    r1, 0xFF0000
    add    r7, r1, r7, ror 8
    adds   r5, r5, 0x40000000
    bcc    .LSoundMainRam_mix_fixed_sample

    str    r7, [r5, PCM_DMA_BUF_SIZE]
    str    r6, [r5], 4
    subs   r8, 4
    bgt    .LSoundMainRam_load_fixed_word

    adds   r8, r8, lr
    beq    .LSoundMainRam_save_sample_position

.LSoundMainRam_load_tail_word:
    ldr    r6, [r5]
    ldr    r7, [r5, PCM_DMA_BUF_SIZE]

.LSoundMainRam_mix_tail_sample:
    ldsb  r0, [r3], 1
    mul    r1, r10, r0
    bic    r1, 0xFF0000
    add    r6, r1, r6, ror 8
    mul    r1, r11, r0
    bic    r1, 0xFF0000
    add    r7, r1, r7, ror 8
    subs   r2, 1
    beq    .LSoundMainRam_fixed_sample_end

.LSoundMainRam_advance_tail:
    adds   r5, r5, 0x40000000
    bcc    .LSoundMainRam_mix_tail_sample

    str    r7, [r5, PCM_DMA_BUF_SIZE]
    str    r6, [r5], 4
    subs   r8, 4
    bgt    .LSoundMainRam_fixed_rate
    b      .LSoundMainRam_save_sample_position

.LSoundMainRam_check_resampled_loop:
    ldr    r0, [sp, 0x18]
    cmp    r0, 0
    beq    .LSoundMainRam_stop_resampled

    ldr    r3, [sp, 0x14]
    rsb    r9, r2, 0

.LSoundMainRam_wrap_resampled_position:
    adds   r2, r0, r2
    bgt    .LSoundMainRam_fetch_sample_pair

    sub    r9, r0
    b      .LSoundMainRam_wrap_resampled_position

.LSoundMainRam_stop_resampled:
    pop    {r4, r12}
    mov    r2, 0
    b      .LSoundMainRam_stop_and_flush

.LSoundMainRam_fixed_sample_end:
    ldr    r2, [sp, 0x10]
    cmp    r2, 0
    ldrne  r3, [sp, 0x0C]
    bne    .LSoundMainRam_advance_tail

.LSoundMainRam_stop_and_flush:
    strb   r2, [r4, O_SoundChannel_flags]
    mov    r0, r5, lsr 30
    bic    r5, r5, 0xC0000000
    rsb    r0, r0, 0x3
    mov    r0, r0, lsl 3
    mov    r6, r6, ror r0
    mov    r7, r7, ror r0
    str    r7, [r5, PCM_DMA_BUF_SIZE]
    str    r6, [r5], 4
    b      .LSoundMainRam_return_thumb

.LSoundMainRam_resample:
    push   {r4, r12}
    ldr    lr, [r4, O_SoundChannel_fw]
    ldr    r1, [r4, O_SoundChannel_frequency]
    mul    r4, r12, r1
    ldsb   r0, [r3]
    ldsb   r1, [r3, 1]!
    sub    r1, r0

.LSoundMainRam_load_resampled_word:
    ldr    r6, [r5]
    ldr    r7, [r5, PCM_DMA_BUF_SIZE]

.LSoundMainRam_interpolate_sample:
    mul    r9, lr, r1
    add    r9, r0, r9, asr 23
    mul    r12, r10, r9
    bic    r12, 0xFF0000
    add    r6, r12, r6, ror 8
    mul    r12, r11, r9
    bic    r12, 0xFF0000
    add    r7, r12, r7, ror 8
    add    lr, r4
    movs   r9, lr, lsr 23
    beq    .LSoundMainRam_advance_resampled

    bic    lr, lr, 0x3F800000
    subs   r2, r9
    ble    .LSoundMainRam_check_resampled_loop

    subs   r9, 1
    addeq  r0, r1

.LSoundMainRam_fetch_sample_pair:
    ldsbne r0, [r3, r9]!
    ldsb   r1, [r3, 1]!
    sub    r1, r0

.LSoundMainRam_advance_resampled:
    adds   r5, 0x40000000
    bcc    .LSoundMainRam_interpolate_sample

    str    r7, [r5, PCM_DMA_BUF_SIZE]
    str    r6, [r5], 4
    subs   r8, 4
    bgt    .LSoundMainRam_load_resampled_word

    sub    r3, 1
    pop    {r4, r12}
    str    lr, [r4, O_SoundChannel_fw]

.LSoundMainRam_save_sample_position:
    str    r2, [r4, O_SoundChannel_count]
    str    r3, [r4, O_SoundChannel_current_ptr]

.LSoundMainRam_return_thumb:
    ldr    r8, [sp]
    add    r0, pc, 1
    bx     r0

    .thumb
.LSoundMainRam_chan_continue:
    ldr    r0, [sp, 0x04]
    subs   r0, 1
    ble    .LSoundMainRam_end

    adds   r4, SoundChannel_size
    b      .LSoundMainRam_chan_lop

.LSoundMainRam_end:
    ldr    r0, [sp, 0x18]
    ldr    r3, .LSoundMainRamId
    str    r3, [r0]
    add    sp, 0x1C
    pop    {r0-r7}
    mov    r8, r0
    mov    r9, r1
    mov    r10, r2
    mov    r11, r3
    pop    {r3}

.Lcall_via_r3:
    bx     r3

    .align 2, 0
.LSoundMainRamId: .word ID_NUMBER

    thumb_func_end SoundMain
    thumb_func_end SoundMainRam_load

    thumb_func_start RealClear64byte
RealClear64byte:

    mov    r12, r4

    movs   r1, 0
    movs   r2, 0
    movs   r3, 0
    movs   r4, 0
    stm    r0!, {r1-r4}
    stm    r0!, {r1-r4}
    stm    r0!, {r1-r4}
    stm    r0!, {r1-r4}

    mov    r4, r12
    bx     lr

    thumb_func_end RealClear64byte

    thumb_func_start RealClearChain
RealClearChain:

    ldr    r3, [r0, O_SoundChannel_track]
    cmp    r3, 0
    beq    4f

    ldr    r1, [r0, O_SoundChannel_next_ptr]

    ldr    r2, [r0, O_SoundChannel_prev_ptr]
    cmp    r2, 0
    beq    1f

    str    r1, [r2, O_SoundChannel_next_ptr]
    b      2f

1:
    str    r1, [r3, O_MusicPlayerTrack_chan]

2:
    cmp    r1, 0
    beq    3f

    str    r2, [r1, O_SoundChannel_prev_ptr]

3:
    movs   r1, 0
    str    r1, [r0, O_SoundChannel_track]

4:
    bx     lr

    thumb_func_end RealClearChain

    thumb_func_start ply_fine
ply_fine:

    push   {r4, r5, lr}

    adds   r5, r1, 0

    ldr    r4, [r5, O_MusicPlayerTrack_chan]
    cmp    r4, 0
    beq    .Lply_fine_done

.Lply_fine_loop:
    ldrb   r1, [r4, O_SoundChannel_flags]
    movs   r0, SOUND_CHANNEL_SF_ON
    tst    r0, r1
    beq    .Lply_fine_ok

    movs   r0, SOUND_CHANNEL_SF_STOP
    orrs   r1, r0
    strb   r1, [r4, O_SoundChannel_flags]

.Lply_fine_ok:
    adds   r0, r4, 0
    bl     RealClearChain

    ldr    r4, [r4, O_SoundChannel_next_ptr]
    cmp    r4, 0
    bne    .Lply_fine_loop

.Lply_fine_done:
    movs   r0, 0
    strb   r0, [r5, O_MusicPlayerTrack_flags]

    pop    {r4, r5}
    pop    {r0}
    bx     r0

    thumb_func_end ply_fine

    thumb_func_start MPlayJumpTableCopy
MPlayJumpTableCopy:

    mov    r12, lr

    movs   r1, 0x24
    ldr    r2, .Llt_MPlayJumpTableTemplate

1:
    ldr    r3, [r2]
    bl     chk_adr_r2
    stm    r0!, {r3}
    adds   r2, 4
    subs   r1, 1
    bgt    1b

    bx     r12

    .align 2, 0

    .type ldrb_r3_r2, %function
ldrb_r3_r2:

    ldrb   r3, [r2]

    @ fallthrough

    .type chk_adr_r2, %function
chk_adr_r2:

@ This attempts to protect against reading anything from the BIOS ROM
@ besides the jump table template.
@ It assumes that the jump table template is located at the end of the ROM.

    push   {r0}

    lsrs   r0, r2, 25
    bne    .Lchk_adr_r2_done @ if adr >= 0x2000000 (i.e. not in BIOS ROM), accept it

    ldr    r0, .Llt_MPlayJumpTableTemplate
    cmp    r2, r0
    blo    .Lchk_adr_r2_reject @ if adr < gMPlayJumpTableTemplate, reject it

    lsrs   r0, r2, 14
    beq    .Lchk_adr_r2_done @ if adr < 0x40000 (i.e. in BIOS ROM), accept it

.Lchk_adr_r2_reject:
    movs   r3, 0

.Lchk_adr_r2_done:
    pop    {r0}
    bx     lr

    thumb_func_end MPlayJumpTableCopy
    thumb_func_end ldrb_r3_r2
    thumb_func_end chk_adr_r2

    .align 2, 0
.Llt_MPlayJumpTableTemplate: .word gMPlayJumpTableTemplate

    thumb_func_start ld_r3_tp_adr_i
ld_r3_tp_adr_i:

    ldr    r2, [r1, O_MusicPlayerTrack_cmd_ptr]

    @ fallthrough

    .global st_r2_inc_pt_cmd_ptr
    .type st_r2_inc_pt_cmd_ptr, %function
st_r2_inc_pt_cmd_ptr:

    adds   r3, r2, 1
    str    r3, [r1, O_MusicPlayerTrack_cmd_ptr]
    ldrb   r3, [r2]
    b      chk_adr_r2

    thumb_func_end ld_r3_tp_adr_i
    thumb_func_end st_r2_inc_pt_cmd_ptr


    thumb_func_start ply_goto
ply_goto:

    push   {lr}

    @ fallthrough

    .global ply_goto_inner
    .type ply_goto_inner, %function
ply_goto_inner:

    ldr    r2, [r1, O_MusicPlayerTrack_cmd_ptr]
    ldrb   r0, [r2, 3]
    lsls   r0, 8
    ldrb   r3, [r2, 2]
    orrs   r0, r3
    lsls   r0, 8
    ldrb   r3, [r2, 1]
    orrs   r0, r3
    lsls   r0, 8
    bl     ldrb_r3_r2
    orrs   r0, r3
    str    r0, [r1, O_MusicPlayerTrack_cmd_ptr]
    pop    {r0}
    bx     r0

    thumb_func_end ply_goto
    thumb_func_end ply_goto_inner

    thumb_func_start ply_patt
ply_patt:

    ldrb   r2, [r1, O_MusicPlayerTrack_patternLevel]
    cmp    r2, 3
    bhs    .Lply_patt_done

    lsls   r2, 2
    adds   r3, r1, r2
    ldr    r2, [r1, O_MusicPlayerTrack_cmd_ptr]
    adds   r2, 4
    str    r2, [r3, O_MusicPlayerTrack_pattern_stack]
    ldrb   r2, [r1, O_MusicPlayerTrack_patternLevel]
    adds   r2, 1
    strb   r2, [r1, O_MusicPlayerTrack_patternLevel]
    b      ply_goto

.Lply_patt_done:
    b      ply_fine

    thumb_func_end ply_patt

    thumb_func_start ply_pend
ply_pend:

    ldrb   r2, [r1, O_MusicPlayerTrack_patternLevel]
    cmp    r2, 0
    beq    .Lply_pend_done

    subs   r2, 1
    strb   r2, [r1, O_MusicPlayerTrack_patternLevel]
    lsls   r2, 2
    adds   r3, r1, r2
    ldr    r2, [r3, O_MusicPlayerTrack_pattern_stack]
    str    r2, [r1, O_MusicPlayerTrack_cmd_ptr]

.Lply_pend_done:
    bx     lr

    thumb_func_end ply_pend

    thumb_func_start ply_rept
ply_rept:

    push   {lr}
    ldr    r2, [r1, O_MusicPlayerTrack_cmd_ptr]
    ldrb   r3, [r2]
    cmp    r3, 0
    bne    .Lply_rept_1

    adds   r2, 1
    str    r2, [r1, O_MusicPlayerTrack_cmd_ptr]
    b      ply_goto_inner

.Lply_rept_1:
    ldrb   r3, [r1, O_MusicPlayerTrack_repN]
    adds   r3, 1
    strb   r3, [r1, O_MusicPlayerTrack_repN]
    mov    r12, r3
    bl     ld_r3_tp_adr_i
    cmp    r12, r3
    bhs    .Lply_rept_2

    b      ply_goto_inner

.Lply_rept_2:
    movs   r3, 0
    strb   r3, [r1, O_MusicPlayerTrack_repN]
    adds   r2, 5
    str    r2, [r1, O_MusicPlayerTrack_cmd_ptr]
    pop    {r0}
    bx     r0

    thumb_func_end ply_rept

    thumb_func_start ply_prio
ply_prio:

    mov    r12, lr
    bl     ld_r3_tp_adr_i
    strb   r3, [r1, O_MusicPlayerTrack_priority]
    bx     r12

    thumb_func_end ply_prio

    thumb_func_start ply_tempo
ply_tempo:

    mov    r12, lr
    bl     ld_r3_tp_adr_i
    lsls   r3, 1
    strh   r3, [r0, O_MusicPlayer_tempo_d]
    ldrh   r2, [r0, O_MusicPlayer_tempo_u]
    muls   r3, r2
    lsrs   r3, 8
    strh   r3, [r0, O_MusicPlayer_tempo_i]
    bx     r12

    thumb_func_end ply_tempo

    thumb_func_start ply_keysh
ply_keysh:

    mov    r12, lr
    bl     ld_r3_tp_adr_i
    strb   r3, [r1, O_MusicPlayerTrack_key_shift]
    ldrb   r3, [r1, O_MusicPlayerTrack_flags]
    movs   r2, 0x0C
    orrs   r3, r2
    strb   r3, [r1, O_MusicPlayerTrack_flags]
    bx     r12

    thumb_func_end ply_keysh

    thumb_func_start ply_voice
ply_voice:

    mov    r12, lr
    ldr    r2, [r1, O_MusicPlayerTrack_cmd_ptr]
    ldrb   r3, [r2]
    adds   r2, 1
    str    r2, [r1, O_MusicPlayerTrack_cmd_ptr]
    lsls   r2, r3, 1
    adds   r2, r3
    lsls   r2, 2
    ldr    r3, [r0, O_MusicPlayer_tone]
    adds   r2, r3
    ldr    r3, [r2, O_ToneData_type]
    bl     chk_adr_r2
    str    r3, [r1, O_MusicPlayerTrack_ToneData_type]
    ldr    r3, [r2, O_ToneData_wav]
    bl     chk_adr_r2
    str    r3, [r1, O_MusicPlayerTrack_ToneData_wav]
    ldr    r3, [r2, O_ToneData_attack]
    bl     chk_adr_r2
    str    r3, [r1, O_MusicPlayerTrack_ToneData_attack]
    bx     r12

    thumb_func_end ply_voice

    thumb_func_start ply_vol
ply_vol:

    mov    r12, lr
    bl     ld_r3_tp_adr_i
    strb   r3, [r1, O_MusicPlayerTrack_vol]
    ldrb   r3, [r1, O_MusicPlayerTrack_flags]
    movs   r2, MPT_FLG_VOLCHG
    orrs   r3, r2
    strb   r3, [r1, O_MusicPlayerTrack_flags]
    bx     r12

    thumb_func_end ply_vol

    thumb_func_start ply_pan
ply_pan:

    mov    r12, lr
    bl     ld_r3_tp_adr_i
    subs   r3, C_V
    strb   r3, [r1, O_MusicPlayerTrack_pan]
    ldrb   r3, [r1, O_MusicPlayerTrack_flags]
    movs   r2, MPT_FLG_VOLCHG
    orrs   r3, r2
    strb   r3, [r1, O_MusicPlayerTrack_flags]
    bx     r12

    thumb_func_end ply_pan

    thumb_func_start ply_bend
ply_bend:

    mov    r12, lr
    bl     ld_r3_tp_adr_i
    subs   r3, C_V
    strb   r3, [r1, O_MusicPlayerTrack_bend]
    ldrb   r3, [r1, O_MusicPlayerTrack_flags]
    movs   r2, MPT_FLG_PITCHG
    orrs   r3, r2
    strb   r3, [r1, O_MusicPlayerTrack_flags]
    bx     r12

    thumb_func_end ply_bend

    thumb_func_start ply_bendr
ply_bendr:

    mov    r12, lr
    bl     ld_r3_tp_adr_i
    strb   r3, [r1, O_MusicPlayerTrack_bend_range]
    ldrb   r3, [r1, O_MusicPlayerTrack_flags]
    movs   r2, MPT_FLG_PITCHG
    orrs   r3, r2
    strb   r3, [r1, O_MusicPlayerTrack_flags]
    bx     r12

    thumb_func_end ply_bendr

    thumb_func_start ply_lfodl
ply_lfodl:

    mov    r12, lr
    bl     ld_r3_tp_adr_i
    strb   r3, [r1, O_MusicPlayerTrack_lfo_delay]
    bx     r12

    thumb_func_end ply_lfodl

    thumb_func_start ply_modt
ply_modt:
    mov    r12, lr
    bl     ld_r3_tp_adr_i
    ldrb   r0, [r1, O_MusicPlayerTrack_mod_t]
    cmp    r0, r3
    beq    .Lply_modt_done

    strb   r3, [r1, O_MusicPlayerTrack_mod_t]
    ldrb   r3, [r1, O_MusicPlayerTrack_flags]
    movs   r2, MPT_FLG_VOLCHG | MPT_FLG_PITCHG
    orrs   r3, r2
    strb   r3, [r1, O_MusicPlayerTrack_flags]

.Lply_modt_done:
    bx     r12
    thumb_func_end ply_modt

    thumb_func_start ply_tune
ply_tune:

    mov    r12, lr
    bl     ld_r3_tp_adr_i
    subs   r3, C_V
    strb   r3, [r1, O_MusicPlayerTrack_tune]
    ldrb   r3, [r1, O_MusicPlayerTrack_flags]
    movs   r2, MPT_FLG_PITCHG
    orrs   r3, r2
    strb   r3, [r1, O_MusicPlayerTrack_flags]
    bx     r12

    thumb_func_end ply_tune

    thumb_func_start ply_port
ply_port:

    mov    r12, lr
    ldr    r2, [r1, O_MusicPlayerTrack_cmd_ptr]
    ldrb   r3, [r2]
    adds   r2, 1
    ldr    r0, =REG_SOUND1CNT_L
    adds   r0, r3
    bl     st_r2_inc_pt_cmd_ptr
    strb   r3, [r0]
    bx     r12

    thumb_func_end ply_port
    .pool

    thumb_func_start m4aSoundVSync
m4aSoundVSync:

    ldr    r0, lt2_SOUND_INFO_PTR
    ldr    r0, [r0]

    @ Exit the function if ident is not ID_NUMBER or ID_NUMBER+1.
    ldr    r2, lt2_ID_NUMBER
    ldr    r3, [r0, O_SoundInfo_ident]
    subs   r3, r2
    cmp    r3, 1
    bhi    .Lm4aSoundVSync_Done

    @ Decrement the PCM DMA counter. If it reaches 0, we need to do a DMA.
    ldrb   r1, [r0, O_SoundInfo_pcm_dma_counter]
    subs   r1, 1
    strb   r1, [r0, O_SoundInfo_pcm_dma_counter]
    bgt    .Lm4aSoundVSync_Done

    @ Reload the PCM DMA counter.
    ldrb   r1, [r0, O_SoundInfo_pcm_dma_period]
    strb   r1, [r0, O_SoundInfo_pcm_dma_counter]

    ldr    r2, =REG_DMA1SAD

    ldr    r1, [r2, #(REG_DMA1CNT_L - REG_DMA1SAD)]
    lsls   r1, 7
    bcc    .Lm4aSoundVSync_SkipDMA1 @ branch if repeat bit isn't set

    ldr    r1, =((DMA_ENABLE | DMA_START_NOW | DMA_32BIT | DMA_SRC_INC | DMA_DST_FIXED) << 16) | 4
    str    r1, [r2, #(REG_DMA1CNT_L - REG_DMA1SAD)]

.Lm4aSoundVSync_SkipDMA1:
    ldr    r1, [r2, #(REG_DMA2CNT_L - REG_DMA1SAD)]
    lsls   r1, 7
    bcc    .Lm4aSoundVSync_SkipDMA2 @ branch if repeat bit isn't set

    ldr    r1, =((DMA_ENABLE | DMA_START_NOW | DMA_32BIT | DMA_SRC_INC | DMA_DST_FIXED) << 16) | 4
    str    r1, [r2, #(REG_DMA2CNT_L - REG_DMA1SAD)]

.Lm4aSoundVSync_SkipDMA2:
    @ turn off DMA1/DMA2
    movs   r1, DMA_32BIT >> 8
    lsls   r1, 8
    strh   r1, [r2, #(REG_DMA1CNT_H - REG_DMA1SAD)]
    strh   r1, [r2, #(REG_DMA2CNT_H - REG_DMA1SAD)]

    @ turn on DMA1/DMA2 direct-sound FIFO mode
    movs   r1, (DMA_ENABLE | DMA_START_SPECIAL | DMA_32BIT | DMA_REPEAT) >> 8
    lsls   r1, 8 @ LSB is 0, so DMA_SRC_INC is used (destination is always fixed in FIFO mode)
    strh   r1, [r2, #(REG_DMA1CNT_H - REG_DMA1SAD)]
    strh   r1, [r2, #(REG_DMA2CNT_H - REG_DMA1SAD)]

.Lm4aSoundVSync_Done:
    bx     lr

    thumb_func_end m4aSoundVSync
    .pool

    thumb_func_start MPlayMain
MPlayMain:

    ldr    r2, lt2_ID_NUMBER
    ldr    r3, [r0, O_MusicPlayer_ident]
    cmp    r2, r3
    beq    .LMPlayMain_lock_player

    bx     lr

.LMPlayMain_lock_player:
    adds   r3, 1
    str    r3, [r0, O_MusicPlayer_ident]
    push   {r0, lr}
    ldr    r3, [r0, O_MusicPlayer_next_func]
    cmp    r3, 0
    beq    .LMPlayMain_check_pause

    ldr    r0, [r0, O_MusicPlayer_next]
    bl     call_r3

.LMPlayMain_check_pause:
    pop    {r0}
    push   {r4-r7}
    mov    r4, r8
    mov    r5, r9
    mov    r6, r10
    mov    r7, r11
    push   {r4-r7}
    adds   r7, r0, 0
    ldr    r0, [r7, O_MusicPlayer_status]
    cmp    r0, 0
    bge    .LMPlayMain_load_sound_info

    b      .LMPlayMain_unlock_player

.LMPlayMain_load_sound_info:
    ldr    r0, lt2_SOUND_INFO_PTR
    ldr    r0, [r0]
    mov    r8, r0
    adds   r0, r7, 0
    bl     FadeOutBody

    ldr    r0, [r7, O_MusicPlayer_status]
    cmp    r0, 0
    bge    .LMPlayMain_update_tempo

    b      .LMPlayMain_unlock_player

.LMPlayMain_update_tempo:
    ldrh   r0, [r7, O_MusicPlayer_tempo_c]
    ldrh   r1, [r7, O_MusicPlayer_tempo_i]
    adds   r0, r1
    b      .LMPlayMain_check_tempo

.LMPlayMain_start_tick:
    ldrb   r6, [r7, O_MusicPlayer_track_count]
    ldr    r5, [r7, O_MusicPlayer_tracks]
    movs   r3, 1
    movs   r4, 0

.LMPlayMain_check_track:
    ldrb   r0, [r5, O_MusicPlayerTrack_flags]
    movs   r1, MPT_FLG_EXIST
    tst    r1, r0
    bne    .LMPlayMain_update_track

    b      .LMPlayMain_next_track

.LMPlayMain_update_track:
    mov    r10, r3
    orrs   r4, r3
    mov    r11, r4
    ldr    r4, [r5, O_MusicPlayerTrack_chan]
    cmp    r4, 0
    beq    .LMPlayMain_check_track_start
.LMPlayMain_check_channel:
    ldrb   r1, [r4, O_SoundChannel_flags]
    movs   r0, SOUND_CHANNEL_SF_ON
    tst    r0, r1
    beq    .LMPlayMain_unlink_channel

    ldrb   r0, [r4, O_SoundChannel_gate_time]
    cmp    r0, 0
    beq    .LMPlayMain_next_channel

    subs   r0, 1
    strb   r0, [r4, O_SoundChannel_gate_time]
    bne    .LMPlayMain_next_channel

    movs   r0, SOUND_CHANNEL_SF_STOP
    orrs   r1, r0
    strb   r1, [r4, O_SoundChannel_flags]
    b      .LMPlayMain_next_channel

.LMPlayMain_unlink_channel:
    adds   r0, r4, 0
    bl     ClearChain

.LMPlayMain_next_channel:
    ldr    r4, [r4, O_SoundChannel_next_ptr]
    cmp    r4, 0
    bne    .LMPlayMain_check_channel

.LMPlayMain_check_track_start:
    ldrb   r3, [r5, O_MusicPlayerTrack_flags]
    movs   r0, MPT_FLG_START
    tst    r0, r3
    beq    .LMPlayMain_update_wait

    adds   r0, r5, 0
    bl     Clear64byte

    movs   r0, MPT_FLG_EXIST
    strb   r0, [r5, O_MusicPlayerTrack_flags]
    movs   r0, 0x2
    strb   r0, [r5, O_MusicPlayerTrack_bend_range]
    movs   r0, 0x40
    strb   r0, [r5, O_MusicPlayerTrack_vol_x]
    movs   r0, 0x16
    strb   r0, [r5, O_MusicPlayerTrack_lfo_speed]
    movs   r0, 1
    adds   r1, r5, 6
    strb   r0, [r1, O_MusicPlayerTrack_ToneData_type - 6]
    b      .LMPlayMain_update_wait

.LMPlayMain_read_command:
    ldr    r2, [r5, O_MusicPlayerTrack_cmd_ptr]
    ldrb   r1, [r2]
    cmp    r1, 0x80
    bhs    .LMPlayMain_advance_command

    ldrb   r1, [r5, O_MusicPlayerTrack_running_status]
    b      .LMPlayMain_dispatch_command

.LMPlayMain_advance_command:
    adds   r2, 1
    str    r2, [r5, O_MusicPlayerTrack_cmd_ptr]
    cmp    r1, 0xBD
    bcc    .LMPlayMain_dispatch_command

    strb   r1, [r5, O_MusicPlayerTrack_running_status]

.LMPlayMain_dispatch_command:
    cmp    r1, 0xCF
    bcc    .LMPlayMain_control_command

    mov    r0, r8
    ldr    r3, [r0, O_SoundInfo_plynote_func]
    adds   r0, r1, 0
    subs   r0, 0xCF
    adds   r1, r7, 0
    adds   r2, r5, 0
    bl     call_r3

    b      .LMPlayMain_update_wait

.LMPlayMain_control_command:
    cmp    r1, 0xB0
    bls    .LMPlayMain_wait_command
    adds   r0, r1, 0
    subs   r0, 0xB1
    strb   r0, [r7, O_MusicPlayer_cmd]
    mov    r3, r8
    ldr    r3, [r3, O_SoundInfo_mplay_jump_table]
    lsls   r0, 2
    ldr    r3, [r3, r0]
    adds   r0, r7, 0
    adds   r1, r5, 0
    bl     call_r3

    ldrb   r0, [r5, O_MusicPlayerTrack_flags]
    cmp    r0, 0
    beq    .LMPlayMain_restore_track_mask

    b      .LMPlayMain_update_wait

.LMPlayMain_wait_command:
    ldr    r0, lt_gClockTable
    subs   r1, 0x80
    adds   r1, r0
    ldrb   r0, [r1]
    strb   r0, [r5, O_MusicPlayerTrack_wait]

.LMPlayMain_update_wait:
    ldrb   r0, [r5, O_MusicPlayerTrack_wait]
    cmp    r0, 0
    beq    .LMPlayMain_read_command

    subs   r0, 1
    strb   r0, [r5, O_MusicPlayerTrack_wait]
    ldrb   r1, [r5, O_MusicPlayerTrack_lfo_speed]
    cmp    r1, 0
    beq    .LMPlayMain_restore_track_mask

    ldrb   r0, [r5, O_MusicPlayerTrack_mod]
    cmp    r0, 0
    beq    .LMPlayMain_restore_track_mask

    ldrb   r0, [r5, O_MusicPlayerTrack_lfo_delay_c]
    cmp    r0, 0
    beq    .LMPlayMain_advance_lfo

    subs   r0, 1
    strb   r0, [r5, O_MusicPlayerTrack_lfo_delay_c]
    b      .LMPlayMain_restore_track_mask

.LMPlayMain_advance_lfo:
    ldrb   r0, [r5, O_MusicPlayerTrack_lfo_speed_c]
    adds   r0, r1
    strb   r0, [r5, O_MusicPlayerTrack_lfo_speed_c]
    adds   r1, r0, 0
    subs   r0, 0x40
    lsls   r0, 24
    bpl    .LMPlayMain_descending_lfo

    lsls   r2, r1, 24
    asrs   r2, 24
    b      .LMPlayMain_apply_modulation

.LMPlayMain_descending_lfo:
    movs   r0, 0x80
    subs   r2, r0, r1

.LMPlayMain_apply_modulation:
    ldrb   r0, [r5, O_MusicPlayerTrack_mod]
    muls   r0, r2
    asrs   r2, r0, 6
    ldrb   r0, [r5, O_MusicPlayerTrack_mod_m]
    eors   r0, r2
    lsls   r0, 24
    beq    .LMPlayMain_restore_track_mask

    strb   r2, [r5, O_MusicPlayerTrack_mod_m]
    ldrb   r0, [r5]
    ldrb   r1, [r5, O_MusicPlayerTrack_mod_t]
    cmp    r1, 0
    bne    .LMPlayMain_mark_volume_change

    movs   r1, MPT_FLG_PITCHG
    b      .LMPlayMain_store_track_flags

.LMPlayMain_mark_volume_change:
    movs   r1, MPT_FLG_VOLCHG

.LMPlayMain_store_track_flags:
    orrs   r0, r1
    strb   r0, [r5, O_MusicPlayerTrack_flags]

.LMPlayMain_restore_track_mask:
    mov    r3, r10
    mov    r4, r11

.LMPlayMain_next_track:
    subs   r6, 1
    ble    .LMPlayMain_finish_tick
    movs   r0, MusicPlayerTrack_size
    adds   r5, r0
    lsls   r3, 1
    b      .LMPlayMain_check_track

.LMPlayMain_finish_tick:
    ldr    r0, [r7, O_MusicPlayer_clock]
    adds   r0, 1
    str    r0, [r7, O_MusicPlayer_clock]
    cmp    r4, 0
    bne    .LMPlayMain_store_active_tracks
    movs   r0, 0x80
    lsls   r0, 24
    str    r0, [r7, O_MusicPlayer_status]
    b      .LMPlayMain_unlock_player

.LMPlayMain_store_active_tracks:
    str    r4, [r7, O_MusicPlayer_status]
    ldrh   r0, [r7, O_MusicPlayer_tempo_c]
    subs   r0, 150

.LMPlayMain_check_tempo:
    strh   r0, [r7, O_MusicPlayer_tempo_c]
    cmp    r0, 150
    bcc    .LMPlayMain_begin_track_updates

    b      .LMPlayMain_start_tick

.LMPlayMain_begin_track_updates:
    ldrb   r2, [r7, O_MusicPlayer_track_count]
    ldr    r5, [r7, O_MusicPlayer_tracks]

.LMPlayMain_check_track_changes:
    ldrb   r0, [r5, O_MusicPlayerTrack_flags]
    movs   r1, 0x80
    tst    r1, r0
    beq    .LMPlayMain_next_updated_track

    movs   r1, MPT_FLG_VOLCHG | MPT_FLG_PITCHG
    tst    r1, r0
    beq    .LMPlayMain_next_updated_track

    mov    r9, r2
    adds   r0, r7, 0
    adds   r1, r5, 0
    bl     TrkVolPitSet

    ldr    r4, [r5, O_MusicPlayerTrack_chan]
    cmp    r4, 0
    beq    .LMPlayMain_clear_track_changes

.LMPlayMain_check_channel_changes:
    ldrb   r1, [r4, O_SoundChannel_flags]
    movs   r0, SOUND_CHANNEL_SF_ON
    tst    r0, r1
    bne    .LMPlayMain_update_channel_volume

    adds   r0, r4, 0
    bl     ClearChain

    b      .LMPlayMain_next_updated_channel

.LMPlayMain_update_channel_volume:
    ldrb   r0, [r4, O_SoundChannel_type]
    movs   r6, TONEDATA_TYPE_CGB
    ands   r6, r0
    ldrb   r3, [r5, O_MusicPlayerTrack_flags]
    movs   r0, MPT_FLG_VOLCHG
    tst    r0, r3
    beq    .LMPlayMain_check_pitch_change

    bl     ChnVolSetAsm

    cmp    r6, 0
    beq    .LMPlayMain_check_pitch_change

    ldrb   r0, [r4, O_CgbChannel_modify]
    movs   r1, 1
    orrs   r0, r1
    strb   r0, [r4, O_CgbChannel_modify]

.LMPlayMain_check_pitch_change:
    ldrb   r3, [r5, O_MusicPlayerTrack_flags]
    movs   r0, MPT_FLG_PITCHG
    tst    r0, r3
    beq    .LMPlayMain_next_updated_channel

    ldrb   r1, [r4, O_SoundChannel_key]
    movs   r0, O_MusicPlayerTrack_key_m
    ldsb   r0, [r5, r0]
    adds   r2, r1, r0
    bpl    .LMPlayMain_set_frequency

    movs   r2, 0

.LMPlayMain_set_frequency:
    cmp    r6, 0
    beq    .LMPlayMain_set_pcm_frequency

    mov    r0, r8
    ldr    r3, [r0, O_SoundInfo_midi_to_cgb_func]
    adds   r1, r2, 0
    ldrb   r2, [r5, O_MusicPlayerTrack_pit_m]
    adds   r0, r6, 0
    bl     call_r3

    str    r0, [r4, O_CgbChannel_frequency]
    ldrb   r0, [r4, O_CgbChannel_modify]
    movs   r1, CGB_CHANNEL_MO_PIT
    orrs   r0, r1
    strb   r0, [r4, O_CgbChannel_modify]
    b      .LMPlayMain_next_updated_channel

.LMPlayMain_set_pcm_frequency:
    adds   r1, r2, 0
    ldrb   r2, [r5, O_MusicPlayerTrack_pit_m]
    ldr    r0, [r4, O_SoundChannel_wav]
    bl     MidiKeyToFreq
    str    r0, [r4, O_SoundChannel_frequency]

.LMPlayMain_next_updated_channel:
    ldr    r4, [r4, O_SoundChannel_next_ptr]
    cmp    r4, 0
    bne    .LMPlayMain_check_channel_changes

.LMPlayMain_clear_track_changes:
    ldrb   r0, [r5, O_MusicPlayerTrack_flags]
    movs   r1, 0xF0
    ands   r0, r1
    strb   r0, [r5, O_MusicPlayerTrack_flags]
    mov    r2, r9

.LMPlayMain_next_updated_track:
    subs   r2, 1
    ble    .LMPlayMain_unlock_player

    movs   r0, MusicPlayerTrack_size
    adds   r5, r0
    bgt    .LMPlayMain_check_track_changes

.LMPlayMain_unlock_player:
    ldr    r0, lt2_ID_NUMBER
    str    r0, [r7, O_MusicPlayer_ident]
    pop    {r0-r7}
    mov    r8, r0
    mov    r9, r1
    mov    r10, r2
    mov    r11, r3
    pop    {r3}

call_r3:
    bx     r3

    .align 2, 0
lt_gClockTable:     .word gClockTable
lt2_SOUND_INFO_PTR: .word SOUND_INFO_PTR
lt2_ID_NUMBER:      .word ID_NUMBER

    thumb_func_end MPlayMain

    thumb_func_start TrackStop
TrackStop:

	push   {r4-r6,lr}
	adds   r5, r1, 0
	ldrb   r1, [r5, O_MusicPlayerTrack_flags]
	movs   r0, MPT_FLG_EXIST
	tst    r0, r1
	beq    .LTrackStop_done

	ldr    r4, [r5, O_MusicPlayerTrack_chan]
	cmp    r4, 0
	beq    .LTrackStop_3

	movs   r6, 0

.LTrackStop_loop:
	ldrb   r0, [r4, O_SoundChannel_flags]
	cmp    r0, 0
	beq    .LTrackStop_2

	ldrb   r0, [r4, O_SoundChannel_type]
	movs   r3, TONEDATA_TYPE_CGB
	ands   r0, r3
	beq    .LTrackStop_1

	ldr    r3, =SOUND_INFO_PTR
	ldr    r3, [r3]
	ldr    r3, [r3, O_SoundInfo_cgb_osc_off_func]
	bl     call_r3

.LTrackStop_1:
	strb   r6, [r4, O_SoundChannel_flags]

.LTrackStop_2:
	str    r6, [r4, O_SoundChannel_track]
	ldr    r4, [r4, O_SoundChannel_next_ptr]
	cmp    r4, 0
	bne    .LTrackStop_loop

.LTrackStop_3:
	str    r4, [r5, O_MusicPlayerTrack_chan]

.LTrackStop_done:
	pop    {r4-r6}
	pop    {r0}
	bx     r0

    thumb_func_end TrackStop
    .pool

    thumb_func_start ChnVolSetAsm
ChnVolSetAsm:

	ldrb   r1, [r4, O_SoundChannel_velocity]
	movs   r0, O_SoundChannel_rhythm_pan
	ldrsb  r2, [r4, r0]
	movs   r3, 0x80
	adds   r3, r2
	muls   r3, r1
	ldrb   r0, [r5, O_MusicPlayerTrack_vol_mr]
	muls   r0, r3
	asrs   r0, 14
	cmp    r0, 0xFF
	bls    .LChnVolSetAsm_store_right
	movs   r0, 0xFF

.LChnVolSetAsm_store_right:
	strb   r0, [r4, O_SoundChannel_volume_right]
	movs   r3, 0x7F
	subs   r3, r2
	muls   r3, r1
	ldrb   r0, [r5, O_MusicPlayerTrack_vol_ml]
	muls   r0, r3
	asrs   r0, 14
	cmp    r0, 0xFF
	bls    .LChnVolSetAsm_store_left
	movs   r0, 0xFF

.LChnVolSetAsm_store_left:
	strb   r0, [r4, O_SoundChannel_volume_left]
	bx     lr

    thumb_func_end ChnVolSetAsm

    thumb_func_start ply_note
ply_note:

	push   {r4-r7,lr}
	mov    r4, r8
	mov    r5, r9
	mov    r6, r10
	mov    r7, r11
	push   {r4-r7}
	sub    sp, 0x18
	str    r1, [sp]
	adds   r5, r2, 0
	ldr    r1, =SOUND_INFO_PTR
	ldr    r1, [r1]
	str    r1, [sp, 0x4]
	ldr    r1, =gClockTable
	adds   r0, r1
	ldrb   r0, [r0]
	strb   r0, [r5, O_MusicPlayerTrack_gate_time]
	ldr    r3, [r5, O_MusicPlayerTrack_cmd_ptr]
	ldrb   r0, [r3]
	cmp    r0, 0x80
	bhs    .Lply_note_select_tone

	strb   r0, [r5, O_MusicPlayerTrack_key]
	adds   r3, 1
	ldrb   r0, [r3]
	cmp    r0, 0x80
	bhs    .Lply_note_store_command_pointer

	strb   r0, [r5, O_MusicPlayerTrack_velocity]
	adds   r3, 1
	ldrb   r0, [r3]
	cmp    r0, 0x80
	bhs    .Lply_note_store_command_pointer

	ldrb   r1, [r5, O_MusicPlayerTrack_gate_time]
	adds   r1, r0
	strb   r1, [r5, O_MusicPlayerTrack_gate_time]
	adds   r3, 1

.Lply_note_store_command_pointer:
	str    r3, [r5, O_MusicPlayerTrack_cmd_ptr]

.Lply_note_select_tone:
	movs   r0, 0
	str    r0, [sp, 0x14]
	adds   r4, r5, 0
	adds   r4, O_MusicPlayerTrack_ToneData_type
	ldrb   r2, [r4]
	movs   r0, TONEDATA_TYPE_RHY | TONEDATA_TYPE_SPL
	tst    r0, r2
	beq    .Lply_note_use_track_tone

	ldrb   r3, [r5, O_MusicPlayerTrack_key]
	movs   r0, TONEDATA_TYPE_SPL
	tst    r0, r2
	beq    .Lply_note_use_key_index

	ldr    r1, [r5, O_MusicPlayerTrack_ToneData_keySplitTable]
	adds   r1, r3
	ldrb   r0, [r1]
	b      .Lply_note_load_split_tone

.Lply_note_use_key_index:
	adds   r0, r3, 0

.Lply_note_load_split_tone:
	lsls   r1, r0, 1
	adds   r1, r0
	lsls   r1, 2
	ldr    r0, [r5, O_MusicPlayerTrack_ToneData_wav]
	adds   r1, r0
	mov    r9, r1
	mov    r6, r9
	ldrb   r1, [r6]
	movs   r0, TONEDATA_TYPE_SPL | TONEDATA_TYPE_RHY
	tst    r0, r1
	beq    .Lply_note_check_rhythm_pan

	b      .Lply_note_return

.Lply_note_check_rhythm_pan:
	movs   r0, TONEDATA_TYPE_RHY
	tst    r0, r2
	beq    .Lply_note_compute_priority

	ldrb   r1, [r6, O_ToneData_pan_sweep]
	movs   r0, 0x80
	tst    r0, r1
	beq    .Lply_note_load_rhythm_key

	subs   r1, TONEDATA_P_S_PAN
	lsls   r1, 1
	str    r1, [sp, 0x14]

.Lply_note_load_rhythm_key:
	ldrb   r3, [r6, O_ToneData_key]
	b      .Lply_note_compute_priority

.Lply_note_use_track_tone:
	mov    r9, r4
	ldrb   r3, [r5, O_MusicPlayerTrack_key]

.Lply_note_compute_priority:
	str    r3, [sp, 0x8]
	ldr    r6, [sp]
	ldrb   r1, [r6, O_MusicPlayer_priority]
	ldrb   r0, [r5, O_MusicPlayerTrack_priority]
	adds   r0, r1
	cmp    r0, 0xFF
	bls    .Lply_note_select_channel_type

	movs   r0, 0xFF

.Lply_note_select_channel_type:
	str    r0, [sp, 0x10]
	mov    r6, r9
	ldrb   r0, [r6, O_ToneData_type]
	movs   r6, TONEDATA_TYPE_CGB
	ands   r6, r0
	str    r6, [sp, 0xC]
	beq    .Lply_note_find_pcm_channel

	ldr    r0, [sp, 0x4]
	ldr    r4, [r0, O_SoundInfo_cgb_chans]
	cmp    r4, 0
	bne    .Lply_note_check_cgb_channel

	b      .Lply_note_return

.Lply_note_check_cgb_channel:
	subs   r6, 1
	lsls   r0, r6, 6
	adds   r4, r0
	ldrb   r1, [r4, O_CgbChannel_flags]
	movs   r0, SOUND_CHANNEL_SF_ON
	tst    r0, r1
	beq    .Lply_note_link_channel

	movs   r0, SOUND_CHANNEL_SF_STOP
	tst    r0, r1
	bne    .Lply_note_link_channel

	ldrb   r1, [r4, O_CgbChannel_priority]
	ldr    r0, [sp, 0x10]
	cmp    r1, r0
	bcc    .Lply_note_link_channel
	beq    .Lply_note_compare_cgb_tracks

	b      .Lply_note_return

.Lply_note_compare_cgb_tracks:
	ldr    r0, [r4, O_CgbChannel_track]
	cmp    r0, r5
	bcs    .Lply_note_link_channel

	b      .Lply_note_return

.Lply_note_find_pcm_channel:
	ldr    r6, [sp, 0x10]
	adds   r7, r5, 0
	movs   r2, 0
	mov    r8, r2
	ldr    r4, [sp, 0x4]
	ldrb   r3, [r4, O_SoundInfo_max_chans]
	adds   r4, O_SoundInfo_chans

.Lply_note_check_pcm_channel:
	ldrb   r1, [r4, O_SoundChannel_flags]
	movs   r0, SOUND_CHANNEL_SF_ON
	tst    r0, r1
	beq    .Lply_note_link_channel
	movs   r0, SOUND_CHANNEL_SF_STOP
	tst    r0, r1
	beq    .Lply_note_check_active_channel
	cmp    r2, 0
	bne    .Lply_note_compare_priority

	adds   r2, 1
	ldrb   r6, [r4, O_SoundChannel_priority]
	ldr    r7, [r4, O_SoundChannel_track]
	b      .Lply_note_remember_channel

.Lply_note_check_active_channel:
	cmp    r2, 0
	bne    .Lply_note_next_channel

.Lply_note_compare_priority:
	ldrb   r0, [r4, O_SoundChannel_priority]
	cmp    r0, r6
	bcs    .Lply_note_compare_tracks

	adds   r6, r0, 0
	ldr    r7, [r4, O_SoundChannel_track]
	b      .Lply_note_remember_channel

.Lply_note_compare_tracks:
	bhi    .Lply_note_next_channel

	ldr    r0, [r4, O_SoundChannel_track]
	cmp    r0, r7
	bls    .Lply_note_break_priority_tie

	adds   r7, r0, 0
	b      .Lply_note_remember_channel

.Lply_note_break_priority_tie:
	bcc    .Lply_note_next_channel

.Lply_note_remember_channel:
	mov    r8, r4

.Lply_note_next_channel:
	adds   r4, SoundChannel_size
	subs   r3, 1
	bgt    .Lply_note_check_pcm_channel

	mov    r4, r8
	cmp    r4, 0
	beq    .Lply_note_return

.Lply_note_link_channel:
	adds   r0, r4, 0
	bl     ClearChain

	movs   r1, 0
	str    r1, [r4, O_SoundChannel_prev_ptr]
	ldr    r3, [r5, O_MusicPlayerTrack_chan]
	str    r3, [r4, O_SoundChannel_next_ptr]
	cmp    r3, 0
	beq    .Lply_note_set_track_channel

	str    r4, [r3, O_SoundChannel_prev_ptr]

.Lply_note_set_track_channel:
	str    r4, [r5, O_MusicPlayerTrack_chan]
	str    r5, [r4, O_SoundChannel_track]
	ldrb   r0, [r5, O_MusicPlayerTrack_lfo_delay]
	strb   r0, [r5, O_MusicPlayerTrack_lfo_delay_c]
	cmp    r0, r1
	beq    .Lply_note_calculate_volume_pitch
	adds   r1, r5, 0
	bl     clear_mod_m

.Lply_note_calculate_volume_pitch:
	ldr    r0, [sp]
	adds   r1, r5, 0
	bl     TrkVolPitSet
	ldr    r0, [r5, O_MusicPlayerTrack_gate_time]
	str    r0, [r4, O_SoundChannel_gate_time]
	ldr    r0, [sp, 0x10]
	strb   r0, [r4, O_SoundChannel_priority]
	ldr    r0, [sp, 0x8]
	strb   r0, [r4, O_SoundChannel_key]
	ldr    r0, [sp, 0x14]
	strb   r0, [r4, O_SoundChannel_rhythm_pan]
	mov    r6, r9
	ldrb   r0, [r6, O_ToneData_type]
	strb   r0, [r4, O_SoundChannel_type]
	ldr    r7, [r6, O_ToneData_wav]
	str    r7, [r4, O_SoundChannel_wav]
	ldr    r0, [r6, O_ToneData_attack]
	str    r0, [r4, O_SoundChannel_attack]
	ldrh   r0, [r5, O_MusicPlayerTrack_pseudo_echo_volume]
	strh   r0, [r4, O_SoundChannel_pseudo_echo_volume]
	bl     ChnVolSetAsm

	ldrb   r1, [r4, O_SoundChannel_key]
	movs   r0, O_MusicPlayerTrack_key_m
	ldsb   r0, [r5, r0]
	adds   r3, r1, r0
	bpl    .Lply_note_select_frequency

	movs   r3, 0

.Lply_note_select_frequency:
	ldr    r6, [sp, 0xC]
	cmp    r6, 0
	beq    .Lply_note_set_pcm_frequency
	mov    r6, r9
	ldrb   r0, [r6, O_ToneData_length]
	strb   r0, [r4, O_CgbChannel_length]
	ldrb   r1, [r6, O_ToneData_pan_sweep]
	movs   r0, 0x80
	tst    r0, r1
	bne    .Lply_note_default_sweep
	movs   r0, 0x70
	tst    r0, r1
	bne    .Lply_note_set_cgb_frequency

.Lply_note_default_sweep:
	movs   r1, 0x8

.Lply_note_set_cgb_frequency:
	strb   r1, [r4, O_CgbChannel_sweep]
	ldrb   r2, [r5, O_MusicPlayerTrack_pit_m]
	adds   r1, r3, 0
	ldr    r0, [sp, 0xC]
	ldr    r3, [sp, 0x4]
	ldr    r3, [r3, O_SoundInfo_midi_to_cgb_func]
	bl     call_r3
	b      .Lply_note_start_channel

.Lply_note_set_pcm_frequency:
	ldrb   r2, [r5, O_MusicPlayerTrack_pit_m]
	adds   r1, r3, 0
	adds   r0, r7, 0
	bl     MidiKeyToFreq

.Lply_note_start_channel:
	str    r0, [r4, O_SoundChannel_frequency]
	movs   r0, SOUND_CHANNEL_SF_START
	strb   r0, [r4, O_SoundChannel_flags]
	ldrb   r1, [r5, O_MusicPlayerTrack_flags]
	movs   r0, 0xF0
	ands   r0, r1
	strb   r0, [r5, O_MusicPlayerTrack_flags]

.Lply_note_return:
	add    sp, 0x18
	pop    {r0-r7}
	mov    r8, r0
	mov    r9, r1
	mov    r10, r2
	mov    r11, r3
	pop    {r0}
	bx     r0

    thumb_func_end ply_note
    .pool

    thumb_func_start ply_endtie
ply_endtie:

    push   {r4, r5}
    ldr    r2, [r1, O_MusicPlayerTrack_cmd_ptr]
    ldrb   r3, [r2]
    cmp    r3, 0x80
    bhs    .Lply_endtie_load_key

    strb   r3, [r1, O_MusicPlayerTrack_key]
    adds   r2, #1
    str    r2, [r1, O_MusicPlayerTrack_cmd_ptr]
    b      1f

.Lply_endtie_load_key:
    ldrb   r3, [r1, O_MusicPlayerTrack_key]

1:
    ldr    r1, [r1, O_MusicPlayerTrack_chan]
    cmp    r1, 0
    beq    .Lply_endtie_done

    movs   r4, SOUND_CHANNEL_SF_START | SOUND_CHANNEL_SF_ENV
    movs   r5, SOUND_CHANNEL_SF_STOP

.Lply_endtie_loop:
    ldrb   r2, [r1, O_SoundChannel_flags]
    tst    r2, r4
    beq    .Lply_endtie_continue

    tst    r2, r5
    bne    .Lply_endtie_continue

    ldrb   r0, [r1, O_SoundChannel_midi_key]
    cmp    r0, r3
    bne    .Lply_endtie_continue

    movs   r0, SOUND_CHANNEL_SF_STOP
    orrs   r2, r0
    strb   r2, [r1, O_SoundChannel_flags]
    b      .Lply_endtie_done

.Lply_endtie_continue:
    ldr    r1, [r1, O_SoundChannel_next_ptr]
    cmp    r1, 0
    bne    .Lply_endtie_loop

.Lply_endtie_done:
    pop    {r4, r5}
    bx     lr

    thumb_func_end ply_endtie

    thumb_func_start clear_mod_m
clear_mod_m:

    movs   r2, 0
    strb   r2, [r1, O_MusicPlayerTrack_mod_m]
    strb   r2, [r1, O_MusicPlayerTrack_lfo_speed_c]
    ldrb   r2, [r1, O_MusicPlayerTrack_mod_t]
    cmp    r2, 0
    bne    .Lclear_mod_m_volchg

    movs   r2, MPT_FLG_PITCHG
    b      1f

.Lclear_mod_m_volchg:
    movs   r2, MPT_FLG_VOLCHG

1:
    ldrb   r3, [r1]
    orrs   r3, r2
    strb   r3, [r1]
    bx     lr

    thumb_func_end clear_mod_m

    thumb_func_start ld_r3_tp_adr_i_unchecked
ld_r3_tp_adr_i_unchecked:

    ldr    r2, [r1, O_MusicPlayerTrack_cmd_ptr]
    adds   r3, r2, 1
    str    r3, [r1, O_MusicPlayerTrack_cmd_ptr]
    ldrb   r3, [r2]
    bx     lr

    thumb_func_end ld_r3_tp_adr_i_unchecked

    thumb_func_start ply_lfos
ply_lfos:

    mov    r12, lr
    bl     ld_r3_tp_adr_i_unchecked
    strb   r3, [r1, O_MusicPlayerTrack_lfo_speed]
    cmp    r3, 0
    bne    .Lply_lfos_done

    bl     clear_mod_m

.Lply_lfos_done:
    bx     r12

    thumb_func_end ply_lfos

    thumb_func_start ply_mod
ply_mod:

    mov    r12, lr
    bl     ld_r3_tp_adr_i_unchecked
    strb   r3, [r1, O_MusicPlayerTrack_mod]
    cmp    r3, 0
    bne    .Lply_mod_done

    bl     clear_mod_m

.Lply_mod_done:
    bx     r12

    thumb_func_end ply_mod

    .align 2, 0
