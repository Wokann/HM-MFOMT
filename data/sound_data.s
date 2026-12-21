    .include "asm/m4a.inc"
    .include "asm/music_voice.inc"

    .section .rodata

    .include "sound/voice_groups.inc"
    .include "sound/programmable_wave_data.inc"
    .include "sound/music_player_table.inc"

    .align 2, 0
    .global gSongTable
gSongTable:
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x146A64, 0x1470FC - 0x146A64
.else
    .incbin "baserom_us.gba", 0x144FF4, 0x14568C - 0x144FF4
.endif

    .align 2, 0
    .global gSong_Unused
gSong_Unused:
    .word 0

    .include "sound/direct_sound_data.inc"
