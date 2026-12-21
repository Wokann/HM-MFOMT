#include "types.h"

const u8 gIntroStoryFrame00Bg3Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_00_bg3.map.lz");

const u8 gIntroStoryFrame00Bg2Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_00_bg2.map.lz");

const u8 gIntroStoryFrame01Bg3Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_01_bg3.map.lz");

const u8 gIntroStoryFrame01Bg2Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_01_bg2.map.lz");

const u8 gIntroStoryFrame02Bg3Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_02_bg3.map.lz");

const u8 gIntroStoryFrame02Bg2Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_02_bg2.map.lz");

const u8 gIntroStoryFrame03Bg3Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_03_bg3.map.lz");

const u8 gIntroStoryFrame03Bg2Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_03_bg2.map.lz");

const u8 gIntroStoryFrame04Bg3Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_04_bg3.map.lz");

const u8 gIntroStoryFrame04Bg2Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_04_bg2.map.lz");

const u8 gIntroStoryFrame05Bg3Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_05_bg3.map.lz");

const u8 gIntroStoryFrame05Bg2Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_05_bg2.map.lz");

const u8 gIntroStoryFrame06Bg3Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_06_bg3.map.lz");

const u8 gIntroStoryFrame06Bg2Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_06_bg2.map.lz");

const u8 gIntroStoryFrame07Bg3Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_07_bg3.map.lz");

const u8 gIntroStoryFrame07Bg2Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_07_bg2.map.lz");

const u8 gIntroStoryFrame08Bg3Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_08_bg3.map.lz");

const u8 gIntroStoryFrame08Bg2Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_08_bg2.map.lz");

const u8 gIntroStoryFrame09Bg3Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_09_bg3.map.lz");

const u8 gIntroStoryFrame09Bg2Tilemap[] = INCBIN_U8("graphics/others/intro_story/frame_09_bg2.map.lz");

const u8 gIntroStoryBackgroundTiles[] = INCBIN_U8("graphics/others/intro_story/background_tiles.4bpp.lz");

const u16 gIntroStoryBackgroundPalettes[] = INCBIN_U16("graphics/others/intro_story/background_palettes.gbapal");

const u8 gIntroSceneIndexedArchiveCompressed[] = INCBIN_U8(INTRO_TITLE_ARCHIVE);

const u8 gIntroSceneStartupBg0Tilemap[] = INCBIN_U8("graphics/others/intro_startup/bg0.map.lz");

const u8 gIntroSceneStartupBg1Tilemap[] = INCBIN_U8("graphics/others/intro_startup/bg1.map.lz");

const u8 gIntroSceneStartupBg2Tilemap[] = INCBIN_U8("graphics/others/intro_startup/bg2.map.lz");

const u8 gIntroSceneStartupBg3Tilemap[] = INCBIN_U8("graphics/others/intro_startup/bg3.map.lz");

const u8 gIntroSceneStartupTiles[] = INCBIN_U8("graphics/others/intro_startup/startup_tiles.4bpp.lz");

const u16 gIntroSceneStartupPaletteBanks[] = INCBIN_U16("graphics/others/intro_startup/startup_palette_banks.gbapal");

#include "graphics/archives/intro_sprites/intro_sprites.c"

const u8 gSharedSceneBackgroundTiles[] = INCBIN_U8("graphics/others/intro_credits_background/credits_background_tiles.4bpp.lz");
const u16 gSharedSceneBackgroundPalette[] = INCBIN_U16("graphics/others/intro_credits_background/credits_background_tiles.gbapal");
const u8 gSharedSceneBackgroundLayer1Tilemap[] = INCBIN_U8("graphics/others/intro_credits_background/credits_background_layer_1.map.lz");
#if !defined(REGION_JP)
const u8 gSharedSceneBackgroundLayer0Tilemap[] = INCBIN_U8("graphics/others/intro_credits_background/credits_background_layer_0.map.lz");
#endif

#include "graphics/archives/blacksmith_cheese_maker/blacksmith_cheese_maker.c"

const u8 gUiSceneBackgroundLayer0Tilemap[] = INCBIN_U8("graphics/others/calendar_background/calendar_background_layer_0.map.lz");

const u8 gUiSceneBackgroundLayer1Tilemap[] = INCBIN_U8("graphics/others/calendar_background/calendar_background_layer_1.map.lz");

const u8 gUiSceneBackgroundLayer2Tilemap[] = INCBIN_U8("graphics/others/calendar_background/calendar_background_layer_2.map.lz");

const u8 gUiSceneBackgroundTiles[] = INCBIN_U8("graphics/others/calendar_background/calendar_background_tiles.4bpp.lz");

const u16 gCalendarBackgroundPalette[] = INCBIN_U16("graphics/others/calendar_background/calendar_background_palettes.gbapal");
