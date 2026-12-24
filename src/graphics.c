#include "intro_graphics.h"
#include "farm_status_graphics.h"
#include "hardware_sprite_buffer.hh"
#include "resource_archive_records.h"

#include "graphics/archives/emotion_bubbles/emotion_bubbles.c"

#include "graphics/archives/main_menu/main_menu.c"

#include "graphics/archives/weather_rain/weather_rain.c"

#include "graphics/archives/weather_snow/weather_snow.c"

#include "graphics/archives/television/television.c"

#include "graphics/archives/event_scrolling_sprites/event_scrolling_sprites.c"

#include "graphics/archives/festival_moon_viewing/festival_moon_viewing.c"

#include "graphics/archives/event_star_sparkle/event_star_sparkle.c"

#include "graphics/archives/festival_new_year_sunrise/festival_new_year_sunrise.c"

#include "graphics/archives/hand_cursor/hand_cursor.c"

#include "graphics/archives/heart_indicator/heart_indicator.c"

#include "graphics/archives/dialogue_choice_cursor/dialogue_choice_cursor.c"

#include "graphics/archives/festival_chicken_match_backdrop/festival_chicken_match_backdrop.c"

#include "graphics/archives/minigame_clear_banner/minigame_clear_banner.c"

const u8 gUiLayeredSceneAuxMap0[] = INCBIN_U8("graphics/others/festival_chicken_overlay/festival_chicken_overlay_layer_0.map.lz");

const u8 gUiLayeredSceneAuxMap1[] = INCBIN_U8("graphics/others/festival_chicken_overlay/festival_chicken_overlay_layer_1.map.lz");

const u8 gUiLayeredSceneAuxTiles[] = INCBIN_U8("graphics/others/festival_chicken_overlay/festival_chicken_overlay_tiles.4bpp.lz");

const u16 gChickenFestivalArenaPaletteBank7[] = INCBIN_U16("graphics/others/festival_chicken/chicken_arena_bank_7.gbapal");

const u8 gUiTwoLayerBackgroundMap0[] = INCBIN_U8("graphics/others/festival_chicken_name_entry_background/festival_chicken_name_entry_background_layer_0.map.lz");

const u8 gUiTwoLayerBackgroundMap1[] = INCBIN_U8("graphics/others/festival_chicken_name_entry_background/festival_chicken_name_entry_background_layer_1.map.lz");

const u8 gUiTwoLayerBackgroundTiles[] = INCBIN_U8("graphics/others/festival_chicken_name_entry_background/festival_chicken_name_entry_background_tiles.4bpp.lz");

const u16 gChickenFestivalNameEntryBackgroundPalette[] = INCBIN_U16("graphics/others/festival_chicken_name_entry_background/festival_chicken_name_entry_background_palettes.gbapal");

#include "graphics/archives/minigame_frisbee_interface/minigame_frisbee_interface.c"

#include "graphics/archives/festival_horse_race_lane_marker/festival_horse_race_lane_marker.c"

const u8 gUiThreeLayerBackgroundTilemap0[] = INCBIN_U8("graphics/others/festival_horse_race_background/layout_0.map.lz");

const u8 gUiThreeLayerBackgroundTilemap1[] = INCBIN_U8("graphics/others/festival_horse_race_background/layout_1.map.lz");

const u8 gUiThreeLayerBackgroundTilemap2[] = INCBIN_U8("graphics/others/festival_horse_race_background/layout_2.map.lz");

const u8 gUiThreeLayerBackgroundTiles[] = INCBIN_U8("graphics/others/festival_horse_race_background/festival_horse_race_background_tiles.4bpp.lz");

const u16 gUiThreeLayerBackgroundPalette[] = INCBIN_U16("graphics/others/festival_horse_race_background/festival_horse_race_background_palettes.gbapal");

const u8 gUiThreeLayerBackgroundTilemap3[] = INCBIN_U8("graphics/others/festival_horse_race_background/layout_3.map.lz");

const u8 gUiResourcePageMap0[] = INCBIN_U8("graphics/others/minigame_animal_care_background/minigame_animal_care_background_layer_0.map.lz");

const u8 gUiResourcePageMap1[] = INCBIN_U8("graphics/others/minigame_animal_care_background/minigame_animal_care_background_layer_1.map.lz");

const u8 gUiResourcePageTiles[] = INCBIN_U8("graphics/others/minigame_animal_care_background/minigame_animal_care_background_tiles.4bpp.lz");

const u16 gUiResourcePagePalette[] = INCBIN_U16("graphics/others/minigame_animal_care_background/palette_banks.gbapal");

#include "graphics/archives/festival_chicken_left_portraits/festival_chicken_left_portraits.c"

#include "graphics/archives/festival_chicken_round_label/festival_chicken_round_label.c"

const u8 gFrisbeeBackgroundTilemap[] = INCBIN_U8("graphics/others/minigame_frisbee_background/background.map.lz");

const u8 gFrisbeeOverlayTilemap[] = INCBIN_U8("graphics/others/minigame_frisbee_background/overlay.map.lz");

const u8 gFrisbeeOverlayTopTilemap[] = INCBIN_U8("graphics/others/minigame_frisbee_background/overlay_top.map.lz");

const u8 gBeachBackgroundTiles[] = INCBIN_U8("graphics/others/minigame_frisbee_background/frisbee_beach_tiles.4bpp.lz");

const u16 gFrisbeeBackgroundPalettes[] = INCBIN_U16("graphics/others/minigame_frisbee_background/frisbee_beach_palettes.gbapal");

const u8 gFrisbeeBackgroundAnimationTiles[] = INCBIN_U8("graphics/others/minigame_frisbee_background/animation.4bpp.lz");

#include "graphics/archives/minigame_frisbee_good_banner/minigame_frisbee_good_banner.c"

#include "graphics/archives/minigame_animal_care_feed/minigame_animal_care_feed.c"

#include "graphics/archives/festival_chicken_right_portraits/festival_chicken_right_portraits.c"

const u8 gHarvestingMinigameBg2TilemapLz[] = INCBIN_U8("graphics/others/minigame_harvesting_background/minigame_harvesting_background_layer_0.map.lz");

const u8 gHarvestingMinigameBg1TilemapLz[] = INCBIN_U8("graphics/others/minigame_harvesting_background/minigame_harvesting_background_layer_1.map.lz");

const u8 gHarvestingMinigameBgTilesLz[] = INCBIN_U8("graphics/others/minigame_harvesting_background/minigame_harvesting_background_tiles.4bpp.lz");

const u16 gHarvestingMinigameBgPalettes[] = INCBIN_U16("graphics/others/minigame_harvesting_background/minigame_harvesting_background_palettes.gbapal");

#include "graphics/archives/festival_horse_race_track_dust/festival_horse_race_track_dust.c"

#include "graphics/archives/festival_chicken_chicken_icon/festival_chicken_chicken_icon.c"

#include "graphics/archives/festival_horse_race_ticket_marker/festival_horse_race_ticket_marker.c"

#include "graphics/archives/festival_horse_race_stamina_indicator/festival_horse_race_stamina_indicator.c"

#include "graphics/archives/minigame_watering_soil/minigame_watering_soil.c"

#include "graphics/archives/minigame_miss_banner/minigame_miss_banner.c"

#include "graphics/archives/minigame_pause_banner/minigame_pause_banner.c"

#include "graphics/archives/minigame_start_banner/minigame_start_banner.c"

#include "graphics/archives/dust_puff/dust_puff.c"

const u8 gWateringMinigameBg2TilemapLz[] = INCBIN_U8("graphics/others/minigame_watering_background/minigame_watering_background_layer_0.map.lz");

const u8 gWateringMinigameBg1TilemapLz[] = INCBIN_U8("graphics/others/minigame_watering_background/minigame_watering_background_layer_1.map.lz");

const u8 gWateringMinigameBgTilesLz[] = INCBIN_U8("graphics/others/minigame_watering_background/minigame_watering_background_tiles.4bpp.lz");

const u16 gWateringMinigameBgPalettes[] = INCBIN_U16("graphics/others/minigame_watering_background/minigame_watering_background_palettes.gbapal");

#include "graphics/archives/festival_horse_race_boost/festival_horse_race_boost.c"

#include "graphics/archives/minigame_frisbee_direction_arrow/minigame_frisbee_direction_arrow.c"

#include "graphics/archives/golden_swirl/golden_swirl.c"

#include "graphics/archives/minigame_watering_seedling/minigame_watering_seedling.c"

#include "graphics/archives/festival_chicken_versus_badge/festival_chicken_versus_badge.c"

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
#if !defined(LANGUAGE_JP)
const u8 gSharedSceneBackgroundLayer0Tilemap[] = INCBIN_U8("graphics/others/intro_credits_background/credits_background_layer_0.map.lz");
#endif

#include "graphics/archives/blacksmith_cheese_maker/blacksmith_cheese_maker.c"

const u8 gUiSceneBackgroundLayer0Tilemap[] = INCBIN_U8("graphics/others/calendar_background/calendar_background_layer_0.map.lz");

const u8 gUiSceneBackgroundLayer1Tilemap[] = INCBIN_U8("graphics/others/calendar_background/calendar_background_layer_1.map.lz");

const u8 gUiSceneBackgroundLayer2Tilemap[] = INCBIN_U8("graphics/others/calendar_background/calendar_background_layer_2.map.lz");

const u8 gUiSceneBackgroundTiles[] = INCBIN_U8("graphics/others/calendar_background/calendar_background_tiles.4bpp.lz");

const u16 gCalendarBackgroundPalette[] = INCBIN_U16("graphics/others/calendar_background/calendar_background_palettes.gbapal");

#include "graphics/archives/calendar_interface/calendar_interface.c"

#include "graphics/archives/calendar_markers/calendar_markers.c"

const u8 gFarmStatusHarvestSpriteTaskIconTiles[] = INCBIN_U8("graphics/others/farm_status_harvest_sprite_task_ui_tile/harvest_sprite_task_ui_tile.4bpp");

const u16 gFarmStatusHarvestSpriteTaskIconPalette[] = INCBIN_U16("graphics/others/farm_status_harvest_sprite_task_ui_tile/harvest_sprite_task_ui_tile.gbapal");

const u8 gUiNumberGlyphTiles[] = INCBIN_U8("graphics/others/number_glyphs/number_glyphs_tiles.4bpp");

const u8 gFarmStatusHarvestSpritesAnimalCareBarTiles[] = INCBIN_U8("graphics/others/farm_status_harvest_sprites/animal_care_bar.4bpp");

const u16 gFarmStatusHarvestSpritesPagePalette[] = INCBIN_U16("graphics/others/farm_status_harvest_sprites/page_palette.gbapal");

const u8 gFarmStatusHarvestSpritesHarvestBarTiles[] = INCBIN_U8("graphics/others/farm_status_harvest_sprites/harvest_bar.4bpp");

const u8 gFarmStatusEarningsExpenseBarTiles[] = INCBIN_U8("graphics/others/farm_status_earnings/expense_bar.4bpp");

const u8 gFarmStatusToolsCopperBarTiles[] = INCBIN_U8("graphics/others/farm_status_tools/copper_bar.4bpp");

const u16 gFarmStatusToolsPagePalette[] = INCBIN_U16("graphics/others/farm_status_tools/page_palette.gbapal");

const u8 gFarmStatusToolsGoldBarTiles[] = INCBIN_U8("graphics/others/farm_status_tools/gold_bar.4bpp");

const u8 gFarmStatusToolsMystrileBarTiles[] = INCBIN_U8("graphics/others/farm_status_tools/mystrile_bar.4bpp");

const u8 gFarmStatusToolsSilverBarTiles[] = INCBIN_U8("graphics/others/farm_status_tools/silver_bar.4bpp");

const u8 gFarmStatusEarningsIncomeBarTiles[] = INCBIN_U8("graphics/others/farm_status_earnings/income_bar.4bpp");

const u16 gFarmStatusEarningsPagePalette[] = INCBIN_U16("graphics/others/farm_status_earnings/page_palette.gbapal");

const u8 gFarmStatusHarvestSpritesWateringBarTiles[] = INCBIN_U8("graphics/others/farm_status_harvest_sprites/watering_bar.4bpp");

const u8 gAnimalFestivalIcon01Tiles[] = INCBIN_U8("graphics/others/festival_chicken/icon_01.4bpp");

const u16 gAnimalFestivalIcon01Palette[] = INCBIN_U16("graphics/others/festival_chicken/icon_01.gbapal");

#if defined(ROM_REGION_US)
const u8 gFarmStatusRickPortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/rick.4bpp");

const u16 gFarmStatusRickPortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/rick.gbapal");
#endif

const u8 gFarmStatusChildPortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/child.4bpp");

const u16 gFarmStatusChildPortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/child.gbapal");

#if defined(ROM_REGION_US)
const u8 gFarmStatusCliffPortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/cliff.4bpp");

const u16 gFarmStatusCliffPortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/cliff.gbapal");
#endif

const u8 gAdultCowIconTiles[] = INCBIN_U8("graphics/others/festival_chicken/icon_04.4bpp");

const u16 gAdultCowIconPalette[] = INCBIN_U16("graphics/others/festival_chicken/icon_04.gbapal");

const u8 gYoungCowIconTiles[] = INCBIN_U8("graphics/others/festival_chicken/icon_05.4bpp");

const u16 gYoungCowIconPalette[] = INCBIN_U16("graphics/others/festival_chicken/icon_05.gbapal");

const u8 gPregnantCowIconTiles[] = INCBIN_U8("graphics/others/festival_chicken/icon_06.4bpp");

const u16 gPregnantCowIconPalette[] = INCBIN_U16("graphics/others/festival_chicken/icon_06.gbapal");

const u8 gCalfIconTiles[] = INCBIN_U8("graphics/others/festival_chicken/icon_07.4bpp");

const u16 gCalfIconPalette[] = INCBIN_U16("graphics/others/festival_chicken/icon_07.gbapal");

const u8 gMilkedCowIconTiles[] = INCBIN_U8("graphics/others/festival_chicken/icon_08.4bpp");

const u16 gMilkedCowIconPalette[] = INCBIN_U16("graphics/others/festival_chicken/icon_08.gbapal");

#if defined(ROM_REGION_US)
const u8 gFarmStatusDoctorPortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/doctor.4bpp");

const u16 gFarmStatusDoctorPortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/doctor.gbapal");
#endif

const u8 gAnimalFestivalIcon09Tiles[] = INCBIN_U8("graphics/others/festival_chicken/icon_09.4bpp");

const u16 gAnimalFestivalIcon09Palette[] = INCBIN_U16("graphics/others/festival_chicken/icon_09.gbapal");

const u8 gHarvestSpriteStaidIconTiles[] = INCBIN_U8("graphics/others/harvest_sprite_icons/staid.4bpp");

const u16 gHarvestSpriteStaidIconPalette[] = INCBIN_U16("graphics/others/harvest_sprite_icons/staid.gbapal");

const u8 gHarvestSpriteTimidIconTiles[] = INCBIN_U8("graphics/others/harvest_sprite_icons/timid.4bpp");

const u16 gHarvestSpriteTimidIconPalette[] = INCBIN_U16("graphics/others/harvest_sprite_icons/timid.gbapal");

const u8 gHarvestSpriteNappyIconTiles[] = INCBIN_U8("graphics/others/harvest_sprite_icons/nappy.4bpp");

const u16 gHarvestSpriteNappyIconPalette[] = INCBIN_U16("graphics/others/harvest_sprite_icons/nappy.gbapal");

const u8 gHarvestSpriteBoldIconTiles[] = INCBIN_U8("graphics/others/harvest_sprite_icons/bold.4bpp");

const u16 gHarvestSpriteBoldIconPalette[] = INCBIN_U16("graphics/others/harvest_sprite_icons/bold.gbapal");

const u8 gHarvestSpriteChefIconTiles[] = INCBIN_U8("graphics/others/harvest_sprite_icons/chef.4bpp");

const u16 gHarvestSpriteChefIconPalette[] = INCBIN_U16("graphics/others/harvest_sprite_icons/chef.gbapal");

const u8 gHarvestSpriteAquaIconTiles[] = INCBIN_U8("graphics/others/harvest_sprite_icons/aqua.4bpp");

const u16 gHarvestSpriteAquaIconPalette[] = INCBIN_U16("graphics/others/harvest_sprite_icons/aqua.gbapal");

const u8 gHarvestSpriteHoggyIconTiles[] = INCBIN_U8("graphics/others/harvest_sprite_icons/hoggy.4bpp");

const u16 gHarvestSpriteHoggyIconPalette[] = INCBIN_U16("graphics/others/harvest_sprite_icons/hoggy.gbapal");

const u8 gFarmStatusCowCountIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_00.4bpp");

const u16 gFarmStatusCowCountIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_00.gbapal");

#if defined(ROM_REGION_US)
const u8 gFarmStatusFarmerPortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/farmer.4bpp");

const u16 gFarmStatusFarmerPortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/farmer.gbapal");
#endif

const u8 gFarmStatusHarvestGoddessPortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/harvest_goddess.4bpp");

const u16 gFarmStatusHarvestGoddessPortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/harvest_goddess.gbapal");

#if defined(ROM_REGION_US)
const u8 gFarmStatusGourmetPortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/gourmet.4bpp");

const u16 gFarmStatusGourmetPortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/gourmet.gbapal");
#endif

const u8 gAnimalAffectionHeartIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_03.4bpp");

const u16 gAnimalAffectionHeartIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_03.gbapal");

const u8 gFarmStatusChickenCountIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_04.4bpp");

const u16 gFarmStatusChickenCountIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_04.gbapal");

const u8 gAdultChickenIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_05.4bpp");

const u16 gAdultChickenIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_05.gbapal");

const u8 gChickIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_06.4bpp");

const u16 gChickIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_06.gbapal");

const u8 gFarmStatusHorsePortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/horse.4bpp");

const u16 gFarmStatusHorsePortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/horse.gbapal");

const u8 gFarmStatusHarvestSpritesAnimalCareJobTiles[] = INCBIN_U8("graphics/others/farm_status_harvest_sprites/animal_care_job.4bpp");

const u16 gFarmStatusHarvestSpritesJobPalette[] = INCBIN_U16("graphics/others/farm_status_harvest_sprites/job_icons.gbapal");

const u8 gFarmStatusHarvestSpritesAnimalCareSkillTile[INCBIN_SIZE("graphics/others/farm_status_harvest_sprites/animal_care_skill.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/others/farm_status_harvest_sprites/animal_care_skill.4bpp");

const u8 gFarmStatusToolsCopperLevelTile[INCBIN_SIZE("graphics/others/farm_status_tools/copper_level.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/others/farm_status_tools/copper_level.4bpp");

const u16 gFarmStatusToolsPaletteBank1[] = INCBIN_U16("graphics/others/farm_status_tools/palette_bank_1.gbapal");

const u8 gFarmStatusHarvestSpritesHarvestJobTiles[] = INCBIN_U8("graphics/others/farm_status_harvest_sprites/harvest_job.4bpp");

const u8 gFarmStatusHarvestSpritesHarvestSkillTile[INCBIN_SIZE("graphics/others/farm_status_harvest_sprites/harvest_skill.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/others/farm_status_harvest_sprites/harvest_skill.4bpp");

const u8 gFarmStatusToolsGoldLevelTile[INCBIN_SIZE("graphics/others/farm_status_tools/gold_level.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/others/farm_status_tools/gold_level.4bpp");

const u8 gFarmStatusToolsMystrileLevelTile[INCBIN_SIZE("graphics/others/farm_status_tools/mystrile_level.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/others/farm_status_tools/mystrile_level.4bpp");

const u8 gFarmStatusToolsSilverLevelTile[INCBIN_SIZE("graphics/others/farm_status_tools/silver_level.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/others/farm_status_tools/silver_level.4bpp");

const u8 gFarmStatusHarvestSpritesWateringJobTiles[] = INCBIN_U8("graphics/others/farm_status_harvest_sprites/watering_job.4bpp");

const u8 gFarmStatusHarvestSpritesWateringSkillTile[INCBIN_SIZE("graphics/others/farm_status_harvest_sprites/watering_skill.4bpp") + 3 * 32] =
    INCBIN_U8("graphics/others/farm_status_harvest_sprites/watering_skill.4bpp");

#if defined(ROM_REGION_US)
const u8 gFarmStatusPearlRingIconTiles[] = INCBIN_U8("graphics/others/farm_status_rings/pearl.4bpp");

const u16 gFarmStatusPearlRingIconPalette[] = INCBIN_U16("graphics/others/farm_status_rings/pearl.gbapal");

const u8 gFarmStatusBlueRingIconTiles[] = INCBIN_U8("graphics/others/farm_status_rings/blue.4bpp");

const u16 gFarmStatusBlueRingIconPalette[] = INCBIN_U16("graphics/others/farm_status_rings/blue.gbapal");

const u8 gFarmStatusOrangeRingIconTiles[] = INCBIN_U8("graphics/others/farm_status_rings/orange.4bpp");

const u16 gFarmStatusOrangeRingIconPalette[] = INCBIN_U16("graphics/others/farm_status_rings/orange.gbapal");

const u8 gFarmStatusGreenRingIconTiles[] = INCBIN_U8("graphics/others/farm_status_rings/green.4bpp");

const u16 gFarmStatusGreenRingIconPalette[] = INCBIN_U16("graphics/others/farm_status_rings/green.gbapal");

const u8 gFarmStatusPurpleRingIconTiles[] = INCBIN_U8("graphics/others/farm_status_rings/purple.4bpp");

const u16 gFarmStatusPurpleRingIconPalette[] = INCBIN_U16("graphics/others/farm_status_rings/purple.gbapal");

const u8 gFarmStatusBlackRingIconTiles[] = INCBIN_U8("graphics/others/farm_status_rings/black.4bpp");

const u16 gFarmStatusBlackRingIconPalette[] = INCBIN_U16("graphics/others/farm_status_rings/black.gbapal");

const u8 gFarmStatusRedRingIconTiles[] = INCBIN_U8("graphics/others/farm_status_rings/red.4bpp");

const u16 gFarmStatusRedRingIconPalette[] = INCBIN_U16("graphics/others/farm_status_rings/red.gbapal");

const u8 gFarmStatusKappaPortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/kappa.4bpp");

const u16 gFarmStatusKappaPortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/kappa.gbapal");

const u8 gFarmStatusWonPortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/won.4bpp");

const u16 gFarmStatusWonPortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/won.gbapal");
#endif

const u8 gFarmStatusLearnedRecipeCountIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_10.4bpp");

const u16 gFarmStatusLearnedRecipeCountIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_10.gbapal");

const u8 gFarmStatusMoneyIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/money_icon.4bpp");

const u16 gFarmStatusMoneyIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/money_icon.gbapal");

const u8 gFarmStatusPowerBerryIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_13.4bpp");

const u16 gFarmStatusPowerBerryIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_13.gbapal");

const u8 gFarmStatusSheepCountIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_14.4bpp");

const u16 gFarmStatusSheepCountIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_14.gbapal");

#if defined(ROM_REGION_US)
const u8 gFarmStatusKaiPortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/kai.4bpp");

const u16 gFarmStatusKaiPortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/kai.gbapal");
#endif

const u8 gAdultSheepIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_15.4bpp");

const u16 gAdultSheepIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_15.gbapal");

const u8 gShearedSheepIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_16.4bpp");

const u16 gShearedSheepIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_16.gbapal");

const u8 gPregnantSheepIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_17.4bpp");

const u16 gPregnantSheepIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_17.gbapal");

const u8 gLambIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_18.4bpp");

const u16 gLambIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_18.gbapal");

#if defined(ROM_REGION_US)
const u8 gFarmStatusGrayPortraitTiles[] = INCBIN_U8("graphics/others/farm_status_portraits/gray.4bpp");

const u16 gFarmStatusGrayPortraitPalette[] = INCBIN_U16("graphics/others/farm_status_portraits/gray.gbapal");
#endif

const u8 gFarmStatusMysticBerryIconTiles[] = INCBIN_U8("graphics/others/farm_status_creature_icons/icon_19.4bpp");

const u16 gFarmStatusMysticBerryIconPalette[] = INCBIN_U16("graphics/others/farm_status_creature_icons/icon_19.gbapal");

#include "graphics/archives/blacksmith_mayonnaise_maker/blacksmith_mayonnaise_maker.c"

#include "graphics/archives/special_merchant_record_player/special_merchant_record_player.c"

#include "graphics/archives/shop_quantity_arrow/shop_quantity_arrow.c"

#include "graphics/archives/farm_status_resource_archive/farm_status_resource_archive.c"

#include "graphics/archives/cooking_seasoning_mark/cooking_seasoning_mark.c"

#include "graphics/archives/menu_selection_highlight/menu_selection_highlight.c"

#include "graphics/archives/blacksmith_yarn_maker/blacksmith_yarn_maker.c"

const u16 gTownMapNonWinterBaseTilemap[] = INCBIN_U16("graphics/others/town_map/bg_30.map");

const u16 gTownMapNonWinterOverlayTilemap[] = INCBIN_U16("graphics/others/town_map/bg_29.map");

const u8 gTownMapNonWinterTiles[] = INCBIN_U8("graphics/others/town_map/nonwinter_tiles.4bpp.lz");

const u16 gTownMapNonWinterPalette[] = INCBIN_U16("graphics/others/town_map/nonwinter_palette_banks.gbapal");

const u16 gTownMapMountainCottageTilemap[] = INCBIN_U16("graphics/others/town_map/town_map_mountain_cottage_tilemap.map");

const u16 gTownMapFallTilemapPatch[] = INCBIN_U16("graphics/others/town_map/town_map_fall_tilemap_patch.map");

const u16 gTownMapSummerTilemapPatch[] = INCBIN_U16("graphics/others/town_map/town_map_summer_tilemap_patch.map");

const u16 gTownMapSpringTilemapPatch[] = INCBIN_U16("graphics/others/town_map/town_map_spring_tilemap_patch.map");

const u16 gTownMapSeasideCottageTilemap[] = INCBIN_U16("graphics/others/town_map/town_map_seaside_cottage_tilemap.map");

const u16 gTownMapTownCottageTilemap[] = INCBIN_U16("graphics/others/town_map/town_map_town_cottage_tilemap.map");

const u16 gTownMapWinterBaseTilemap[] = INCBIN_U16("graphics/others/town_map/bg_30.map");

const u16 gTownMapWinterOverlayTilemap[] = INCBIN_U16("graphics/others/town_map_winter/winter_bg_29.map");

const u8 gTownMapWinterTiles[] = INCBIN_U8("graphics/others/town_map_winter/winter_tiles.4bpp.lz");

const u16 gTownMapWinterPalette[] = INCBIN_U16("graphics/others/town_map_winter/winter_palette_banks.gbapal");

const u16 gTownMapMountainCottageWinterTilemap[] = INCBIN_U16("graphics/others/town_map/town_map_mountain_cottage_winter_tilemap.map");

const u16 gTownMapSeasideCottageWinterTilemap[] = INCBIN_U16("graphics/others/town_map/town_map_seaside_cottage_winter_tilemap.map");

const u16 gTownMapTownCottageWinterTilemap[] = INCBIN_U16("graphics/others/town_map/town_map_town_cottage_winter_tilemap.map");

const u8 gMapClockStatusGlyphTiles[] = INCBIN_U8(
    "graphics/others/clock_font/clock_status_glyphs.4bpp"
#if defined(LANGUAGE_US)
    , "graphics/others/clock_font/tail.bin"
#endif
);

#include "graphics/archives/clock_indicators/clock_indicators.c"

const u32 gUiSharedTileData[] = INCBIN_U32("graphics/others/text_window/border.4bpp");

const u16 gUiSharedPaletteData[] = INCBIN_U16("graphics/others/text_window/border.gbapal");
