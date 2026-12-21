    .equiv M4A_TRACKS_PER_PLAYER, 8

    .section ewram_data, "aw", %nobits
    .align 2, 0
    .global gMusicPlayerTrackA
gMusicPlayerTrackA:
    .space MusicPlayerTrack_size * M4A_TRACKS_PER_PLAYER
    .size gMusicPlayerTrackA, .-gMusicPlayerTrackA

    .global gMusicPlayerTrackB
gMusicPlayerTrackB:
    .space MusicPlayerTrack_size * M4A_TRACKS_PER_PLAYER
    .size gMusicPlayerTrackB, .-gMusicPlayerTrackB

    .global gMusicPlayerTrackC
gMusicPlayerTrackC:
    .space MusicPlayerTrack_size * M4A_TRACKS_PER_PLAYER
    .size gMusicPlayerTrackC, .-gMusicPlayerTrackC

    .global gMusicPlayerTrackD
gMusicPlayerTrackD:
    .space MusicPlayerTrack_size * M4A_TRACKS_PER_PLAYER
    .size gMusicPlayerTrackD, .-gMusicPlayerTrackD

    .global gMusicPlayerTrackE
gMusicPlayerTrackE:
    .space MusicPlayerTrack_size * M4A_TRACKS_PER_PLAYER
    .size gMusicPlayerTrackE, .-gMusicPlayerTrackE

    .section .rodata
    .align 2, 0
    .global gMusicPlayerTable
gMusicPlayerTable:
    music_player gMusicPlayerA, gMusicPlayerTrackA, M4A_TRACKS_PER_PLAYER, 0
    music_player gMusicPlayerB, gMusicPlayerTrackB, M4A_TRACKS_PER_PLAYER, 0
    music_player gMusicPlayerC, gMusicPlayerTrackC, M4A_TRACKS_PER_PLAYER, 0
    music_player gMusicPlayerD, gMusicPlayerTrackD, M4A_TRACKS_PER_PLAYER, 0
    music_player gMusicPlayerE, gMusicPlayerTrackE, M4A_TRACKS_PER_PLAYER, 0
    .global gMusicPlayerTableEnd
gMusicPlayerTableEnd:
