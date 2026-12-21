    .include "asm/m4a.inc"
    .include "asm/music_voice.inc"

    .section .rodata

    .include "sound/voice_groups.inc"
    .include "sound/programmable_wave_data.inc"
    .include "sound/music_player_table.inc"
    .include "sound/song_table.inc"

    .align 2, 0
    .global gSong_Unused
gSong_Unused:
    .word 0

    .include "sound/direct_sound_data.inc"
