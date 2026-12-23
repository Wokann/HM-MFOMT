# Graphics conversion and packing rules.
#
# Like pret/pokeemerald's graphics_file_rules.mk, this file owns generated
# graphics artifacts. Converted sheets live beside their sources, while
# compiled archives and generated headers belong to the build variant.

GRAPHICS_RULES := graphics_file_rules.mk

FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR := graphics/others/farm_status_secondary_tilemaps
INTRO_TILEMAPS_SOURCE_DIR := graphics/others/intro_story
INTRO_STARTUP_TILEMAPS_SOURCE_DIR := graphics/others/intro_startup

# One suffix selection for the dependency scan and the final INCBIN.
# Only authored files participate, never leftover generated tiles.
GFX_PROFILE := $(LANGUAGE_DIR)
GFX_SOURCES := $(wildcard graphics/*/*/*.$(GFX_PROFILE).bmp graphics/*/*/*.$(GFX_PROFILE).pal graphics/*/*/*.$(GFX_PROFILE).map)
GFX_KEYS := $(sort $(foreach f,$(GFX_SOURCES),$(basename $(basename $(f)))$(suffix $(f))))

# Indexed sheets and their OAM layout share one display profile.
INTRO_INDEXED_ARCHIVE_SOURCE_DIR := graphics/archives/intro_title_screen
gfx_tag = $(if $(filter $1,$(GFX_KEYS)),$(GFX_PROFILE))
gfx_path = $(basename $1)$(addprefix .,$(call gfx_tag,$1)).$2

# Rebuild the affected inputs when an override appears or disappears.
gfx_ext = $(if $(filter %.bmp,$1),[148]bpp,$(if $(filter %.pal,$1),gbapal,map))
gfx_rule = 's|"$(basename $1)\.\($(call gfx_ext,$1)\)\([."]\)|"$(basename $1).$(call gfx_tag,$1).\1\2|g'
GFX_SELECTION := $(BUILD_DIR)/graphics.sed
.PHONY: check_graphics
$(GFX_SELECTION): check_graphics
	@mkdir -p $(dir $@)
	@printf '%s\n' $(foreach f,$(GFX_KEYS),$(if $(call gfx_tag,$f),$(call gfx_rule,$f))) > $@.tmp
	@cmp -s $@ $@.tmp && rm -f $@.tmp || mv -f $@.tmp $@

INTRO_INDEXED_ARCHIVE_SOURCE_OBJ := $(BUILD_DIR)/$(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/intro_title_screen.o
INTRO_INDEXED_ARCHIVE_SOURCE_BIN := $(BUILD_DIR)/$(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/archive.bin
INTRO_INDEXED_ARCHIVE_OUTPUT := $(INTRO_INDEXED_ARCHIVE_SOURCE_BIN).lz
INTRO_SCENE_SIZE_HEADER := $(BUILD_DIR)/intro_scene_resource_size.hh
GFX_FLAGS := -DINTRO_TITLE_ARCHIVE='"$(INTRO_INDEXED_ARCHIVE_OUTPUT)"'

# The size header is needed while Make is still generating dependency files.
$(INTRO_INDEXED_ARCHIVE_SOURCE_OBJ): \
    $(call gfx_path,$(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_tiles.bmp,8bpp) \
    $(call gfx_path,$(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_frame_tiles.bmp,4bpp) \
    $(call gfx_path,$(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_logo_palette.pal,gbapal) \
    $(call gfx_path,$(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_frame_palettes.pal,gbapal) \
    $(call gfx_path,$(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_copyright.bmp,4bpp) \
    $(call gfx_path,$(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_copyright.pal,gbapal)

$(INTRO_INDEXED_ARCHIVE_SOURCE_BIN): $(INTRO_INDEXED_ARCHIVE_SOURCE_OBJ)
	@$(OBJCOPY) -O binary -j .rodata $< $<.bin
	@mv -f $<.bin $@

GRAPHICS_C_OBJECTS := $(BUILD_DIR)/src/farm_map_graphics.o $(BUILD_DIR)/src/map_graphics.o $(BUILD_DIR)/src/graphics.o \
    $(BUILD_DIR)/graphics/others/font/font_data.o $(BUILD_DIR)/graphics/others/font/special_glyphs.o \
    $(INTRO_INDEXED_ARCHIVE_SOURCE_OBJ)
ifeq ($(REGION_DIR),jp)
GRAPHICS_C_OBJECTS += $(BUILD_DIR)/src/opening_map_graphics.jp.o $(BUILD_DIR)/src/graphics_extend.jp.o $(BUILD_DIR)/src/player_outfit_palettes.jp.o $(BUILD_DIR)/src/player_fatigue_palettes.jp.o
endif
GRAPHICS_C_DEPS := $(GRAPHICS_C_OBJECTS:.o=.d)
GRAPHICS_CC_OBJECTS := $(BUILD_DIR)/src/field_render_farm_house_data.o \
    $(BUILD_DIR)/src/farm_map_screen.o
GRAPHICS_CC_DEPS := $(GRAPHICS_CC_OBJECTS:.o=.d)

$(GRAPHICS_C_OBJECTS) $(GRAPHICS_CC_OBJECTS): FOMT_C_INCBIN := 1
$(BUILD_DIR)/src/graphics.o $(BUILD_DIR)/src/graphics.d: private CPPFLAGS += $(GFX_FLAGS)
$(GRAPHICS_C_DEPS) $(GRAPHICS_CC_DEPS): $(GFX_SELECTION)

# Scan after CPP so the asset dependencies follow the region of the source.
define FOMT_SCAN_GRAPHICS
	$(FOMT_SCAN_C)
	@$(CPP) $(CPPFLAGS) -P $< -o $(@:.d=.incbin.c)
	@sed -i -f $(GFX_SELECTION) $(@:.d=.incbin.c)
	@assets=$$($(SCANINC) $(@:.d=.incbin.c)) && printf '%s: %s\n' '$(@:.d=.o)' "$$(printf '%s' "$$assets" | tr -d '\r' | tr '\n' ' ')" >> $@
endef

$(GRAPHICS_C_DEPS): $(BUILD_DIR)/%.d: %.c $(SCANINC) $(BUILD_RULES) $(GRAPHICS_RULES)
	$(FOMT_SCAN_GRAPHICS)

$(GRAPHICS_CC_DEPS): $(BUILD_DIR)/%.d: %.cc $(SCANINC) $(BUILD_RULES) $(GRAPHICS_RULES)
	$(FOMT_SCAN_GRAPHICS)

# The menu's three poses share the complete tile stream from group zero.
UI_HAND_CURSOR_TILES := $(call gfx_path,graphics/archives/hand_cursor/hand_cursor.bmp,4bpp)
UI_GRAPHICS_SIZE_HEADER := $(BUILD_DIR)/ui_graphics_sizes.hh

CALENDAR_BG_DIR := graphics/others/calendar_background
INTRO_CREDITS_BG_SOURCE_DIR := graphics/others/intro_credits_background
INTRO_CREDITS_BG_CHARACTER_TILES := $(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_tiles.us.4bpp
INTRO_CREDITS_BG_CHARACTER_TRAILER := $(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_tiles_trailer.bin
ANIMAL_CARE_BG_SOURCE_DIR := graphics/others/minigame_animal_care_background
CHICKEN_NAME_ENTRY_BG_SOURCE_DIR := graphics/others/festival_chicken_name_entry_background
WATERING_BG_SOURCE_DIR := graphics/others/minigame_watering_background
HARVESTING_BG_SOURCE_DIR := graphics/others/minigame_harvesting_background
HARVESTING_BG_TILES_SOURCE := $(HARVESTING_BG_SOURCE_DIR)/minigame_harvesting_background_tiles.4bpp
CHICKEN_OVERLAY_SOURCE_DIR := graphics/others/festival_chicken_overlay
FRISBEE_BG_TILES_SOURCE_DIR := graphics/others/minigame_frisbee_background

# Export the authored BMP sheets using the tile and palette counts of each native asset.
HORSE_RACE_BG_DIR := graphics/others/festival_horse_race_background
$(HORSE_RACE_BG_DIR)/festival_horse_race_background_tiles.4bpp: GFX_TILE_COUNT := 358
$(HORSE_RACE_BG_DIR)/festival_horse_race_background_palettes.gbapal: GFX_PALETTE_COLORS := 176

# The last BMP row can contain tiles outside the farmhouse fixture.
ROSE_SQUARE_FESTIVAL_DIR := graphics/maps/rose_square
$(ROSE_SQUARE_FESTIVAL_DIR)/contest_reception_tiles.4bpp: GFX_TILE_COUNT := 64
$(addprefix $(ROSE_SQUARE_FESTIVAL_DIR)/,$(addsuffix _tiles.4bpp,cooking_festival new_years_eve_noodles rice_cake_festival)): GFX_TILE_COUNT := 63
$(ROSE_SQUARE_FESTIVAL_DIR)/chicken_festival_tiles.4bpp: GFX_TILE_COUNT := 159
$(ROSE_SQUARE_FESTIVAL_DIR)/horse_race_tiles.4bpp: GFX_TILE_COUNT := 351
$(ROSE_SQUARE_FESTIVAL_DIR)/harvest_festival_tiles.4bpp: GFX_TILE_COUNT := 223

# Compression options are selected per asset to reproduce the original streams.
graphics/maps/mothers_hill_summit/mothers_hill_summit_bad_weather_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 145
graphics/maps/mothers_hill_summit/mothers_hill_summit_bad_weather_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 147
graphics/maps/mothers_hill_summit/mothers_hill_summit_new_year_sunrise_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 456
graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_bad_weather_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 456
graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_bad_weather_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 147

# Export each font sheet, then trim its glyph cells to the native twelve rows.
FONT_DIR := graphics/others/font
FONT_FILES := $(patsubst %.bmp,%.1bpp,$(wildcard $(FONT_DIR)/*.bmp))
$(FONT_FILES): FONT_TRIM := trim-grid-12-from-16
$(FONT_DIR)/%.padded.1bpp: $(FONT_DIR)/%.bmp $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@

$(FONT_DIR)/single_width_font.1bpp: FONT_GRID := 16 487
$(filter $(FONT_DIR)/double_width_font%,$(FONT_FILES)): FONT_TRIM := trim-grid-16x12-from-16x16
$(filter $(FONT_DIR)/double_width_font%,$(FONT_FILES)): FONT_GRID := 32 6922
$(FONT_DIR)/special_single_width.1bpp: FONT_GRID := 14 14
$(filter $(FONT_DIR)/special_double_width_81cd%,$(FONT_FILES)): FONT_TRIM := trim-grid-16x12-from-16x16
$(filter $(FONT_DIR)/special_single_width_c3% $(FONT_DIR)/special_double_width_81cd%,$(FONT_FILES)): FONT_GRID := 1 1

$(FONT_FILES): $(FONT_DIR)/%.1bpp: $(FONT_DIR)/%.padded.1bpp $(FONT_PAD) $(GRAPHICS_RULES)
	@$(FONT_PAD) $(FONT_TRIM) $< $@ $(FONT_GRID)

# The maps restore the sprite order from the display sheets.
$(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_copyright.%.4bpp: $(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_copyright.%.bmp $(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_copyright.%.map $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ -tile_order $(word 2,$^)

graphics/archives/actors/actor_animation_tiles_%.4bpp: graphics/archives/actors/actor_animation_tiles_%.bmp graphics/archives/actors/actor_animation_tiles_%.map $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ -tile_order $(word 2,$^)

# The last row of these BMP sheets contains image-only padding.
graphics/archives/dialogue_portraits/dialogue_portrait_tiles_00.4bpp: GFX_TILE_COUNT := 4046
graphics/archives/dialogue_portraits/dialogue_portrait_tiles_01.4bpp: GFX_TILE_COUNT := 3804
graphics/archives/dialogue_portraits/dialogue_portrait_tiles_02.4bpp: GFX_TILE_COUNT := 3736
graphics/archives/object_icons/object_icon_tiles_00.4bpp: GFX_TILE_COUNT := 116
graphics/archives/object_icons/object_icon_tiles_01.4bpp: GFX_TILE_COUNT := 181
graphics/archives/object_icons/object_icon_tiles_02.4bpp: GFX_TILE_COUNT := 76
graphics/archives/object_icons/object_icon_tiles_03.4bpp: GFX_TILE_COUNT := 68
graphics/archives/object_icons/object_icon_tiles_04.4bpp: GFX_TILE_COUNT := 72
graphics/archives/object_icons/object_icon_tiles_05.4bpp: GFX_TILE_COUNT := 92
graphics/archives/object_icons/object_icon_tiles_06.4bpp: GFX_TILE_COUNT := 80
graphics/archives/object_icons/object_icon_tiles_07.4bpp: GFX_TILE_COUNT := 84
graphics/archives/object_icons/object_icon_tiles_08.4bpp: GFX_TILE_COUNT := 96
graphics/archives/object_icons/object_icon_tiles_09.4bpp: GFX_TILE_COUNT := 68
graphics/archives/object_icons/object_icon_tiles_10.4bpp: GFX_TILE_COUNT := 74
graphics/archives/object_icons/object_icon_tiles_11.4bpp: GFX_TILE_COUNT := 64
graphics/archives/object_icons/object_icon_tiles_12.4bpp: GFX_TILE_COUNT := 108
graphics/archives/object_icons/object_icon_tiles_13.4bpp: GFX_TILE_COUNT := 303
graphics/archives/object_icons/object_icon_tiles_14.4bpp: GFX_TILE_COUNT := 96
graphics/archives/object_icons/object_icon_tiles_15.4bpp: GFX_TILE_COUNT := 74
graphics/archives/television/television_program_tiles_00.4bpp: GFX_TILE_COUNT := 224
graphics/archives/television/television_program_tiles_01.4bpp: GFX_TILE_COUNT := 256

# The object icon atlas defaults to square metatiles; four sheets are taller.
OBJ_ICON_TILES := $(patsubst %.bmp,%.4bpp,$(wildcard graphics/archives/object_icons/object_icon_tiles_*.bmp))
OBJ_ICON_TALL_TILES := $(addprefix graphics/archives/object_icons/object_icon_tiles_,$(addsuffix .4bpp,01 10 13 15))

graphics/archives/minigame_frisbee_direction_arrow/minigame_frisbee_direction_arrow_tiles.4bpp: GFX_METATILE := -mwidth 1 -mheight 2
graphics/archives/calendar_markers/calendar_markers_tiles.4bpp \
    graphics/archives/festival_horse_race_boost/festival_horse_race_boost_tiles.4bpp \
    graphics/archives/festival_horse_race_stamina_indicator/festival_horse_race_stamina_indicator_tiles.4bpp \
    graphics/archives/festival_horse_race_track_dust/festival_horse_race_track_dust_tiles.4bpp \
    graphics/archives/fireplace/fireplace_tiles.4bpp \
    graphics/archives/town_map_sprites/town_map_sprites_tiles.4bpp \
    $(filter-out $(OBJ_ICON_TALL_TILES),$(OBJ_ICON_TILES)): GFX_METATILE := -mwidth 2 -mheight 2
$(OBJ_ICON_TALL_TILES): GFX_METATILE := -mwidth 2 -mheight 4
graphics/archives/cooking_seasoning_mark/cooking_seasoning_mark_tiles.4bpp \
    graphics/archives/festival_chicken_versus_badge/festival_chicken_versus_badge_tiles.4bpp \
    $(patsubst %.bmp,%.4bpp,$(wildcard graphics/archives/television/television_program_tiles_*.bmp)): GFX_METATILE := -mwidth 4 -mheight 2
graphics/archives/dialogue_portraits/dialogue_portrait_tiles_01.4bpp \
    graphics/archives/dialogue_portraits/dialogue_portrait_tiles_02.4bpp \
    graphics/archives/festival_moon_viewing/festival_moon_viewing_tiles.4bpp: GFX_METATILE := -mwidth 4 -mheight 4

# Native streams share one suffix rule. Codec variants, search ladders and
# encoding options are target metadata; scaninc discovers the actual
# requested outputs from source references, without a second resource list.

$(CALENDAR_BG_DIR)/calendar_background_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 125
$(CALENDAR_BG_DIR)/calendar_background_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1234679
$(CALENDAR_BG_DIR)/calendar_background_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1234679
$(CALENDAR_BG_DIR)/calendar_background_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,5,6,8,10,12
$(ANIMAL_CARE_BG_SOURCE_DIR)/minigame_animal_care_background_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 3,5,6,7,8,9,10
$(ANIMAL_CARE_BG_SOURCE_DIR)/minigame_animal_care_background_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 2,5,10
$(ANIMAL_CARE_BG_SOURCE_DIR)/minigame_animal_care_background_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 2,5,7,10,11,13,15
$(CHICKEN_NAME_ENTRY_BG_SOURCE_DIR)/festival_chicken_name_entry_background_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 3,5,7
$(CHICKEN_NAME_ENTRY_BG_SOURCE_DIR)/festival_chicken_name_entry_background_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(CHICKEN_NAME_ENTRY_BG_SOURCE_DIR)/festival_chicken_name_entry_background_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 2,5,7,8,10,11,12
$(WATERING_BG_SOURCE_DIR)/minigame_watering_background_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,6,7,9,10,11
$(WATERING_BG_SOURCE_DIR)/minigame_watering_background_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 3,7,9
$(WATERING_BG_SOURCE_DIR)/minigame_watering_background_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 2,4,6,7,8,10,12 --literal-tail
$(HARVESTING_BG_SOURCE_DIR)/minigame_harvesting_background_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 2,6,10
$(HARVESTING_BG_SOURCE_DIR)/minigame_harvesting_background_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,6,9
$(HARVESTING_BG_TILES_SOURCE): GFX_TILE_COUNT := 991
HARVESTING_BG_TILES_TAIL := $(HARVESTING_BG_SOURCE_DIR)/minigame_harvesting_background_tiles_trailer.bin
$(HARVESTING_BG_TILES_SOURCE).lz: FOMT_LZ_ENCODE := encode-lz2 2,5,6,7,9,11,13 --tail=$(HARVESTING_BG_TILES_TAIL)
$(HARVESTING_BG_TILES_SOURCE).lz: $(HARVESTING_BG_TILES_TAIL)
$(CHICKEN_OVERLAY_SOURCE_DIR)/festival_chicken_overlay_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,5
$(CHICKEN_OVERLAY_SOURCE_DIR)/festival_chicken_overlay_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(CHICKEN_OVERLAY_SOURCE_DIR)/festival_chicken_overlay_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 2,5,8,9,10,11,12
$(FRISBEE_BG_TILES_SOURCE_DIR)/frisbee_beach_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 2,5,7,8,10,13,14

# Frisbee BG maps and four-frame tile animation use the same native suffix rules.
$(FRISBEE_BG_TILES_SOURCE_DIR)/background.map.lz: FOMT_LZ_ENCODE := encode-lz0 4,6
$(FRISBEE_BG_TILES_SOURCE_DIR)/overlay.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(FRISBEE_BG_TILES_SOURCE_DIR)/overlay_top.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,5
$(FRISBEE_BG_TILES_SOURCE_DIR)/animation.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 3,6,7,8,11,12,13
$(FRISBEE_BG_TILES_SOURCE_DIR)/frisbee_beach_palettes.gbapal: GFX_PALETTE_COLORS := 80
$(HORSE_RACE_BG_DIR)/festival_horse_race_background_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 3,5,7,10,11,12,14
$(HORSE_RACE_BG_DIR)/layout_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,5
$(HORSE_RACE_BG_DIR)/layout_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7
$(HORSE_RACE_BG_DIR)/layout_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 2,4,7
$(HORSE_RACE_BG_DIR)/layout_3.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,3,5
graphics/others/intro_story/background_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 2,5,8,10,12,13,15 --literal-tail
graphics/others/intro_startup/startup_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,14 --greedy --tie=exchange
graphics/others/farm_status/base_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,8,13 --greedy --tie=exchange
graphics/others/town_map_winter/winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,13 --greedy --tie=exchange
graphics/others/town_map/nonwinter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,8,10,11,12,14 --tie=exchange
graphics/others/farm_status_winter/farm_map_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 3,5,7,8,10,12,14 --tie=exchange
graphics/maps/rose_square/rose_square_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,12 --greedy --tie=exchange
$(INTRO_STARTUP_TILEMAPS_SOURCE_DIR)/bg0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,9 --parent-first
$(INTRO_STARTUP_TILEMAPS_SOURCE_DIR)/bg1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,9 --tie=first
$(INTRO_STARTUP_TILEMAPS_SOURCE_DIR)/bg2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,11
$(INTRO_STARTUP_TILEMAPS_SOURCE_DIR)/bg3.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,10 --tie=quick
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_00.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,12 --tie=heap
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_01.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,11
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_02.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,10 --tie=exchange
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_03.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,12 --tie=heap-sort
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_04.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,11
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_05.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,10 --tie=exchange
$(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,9
$(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_layer_1.us.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz0 1,10
$(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_tiles.jp.4bpp.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,9,11 --tie=last
$(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_layer_1.jp.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,9 --tie=last
$(ROSE_SQUARE_FESTIVAL_DIR)/contest_reception_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 1,4,8 --greedy --tie=exchange
$(ROSE_SQUARE_FESTIVAL_DIR)/cooking_festival_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,4,5,6,7,8,11 --filter=1
$(ROSE_SQUARE_FESTIVAL_DIR)/new_years_eve_noodles_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,4,5,6,7,8,10 --filter=1
$(ROSE_SQUARE_FESTIVAL_DIR)/chicken_festival_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 1,8,11 --greedy --tie=exchange
$(ROSE_SQUARE_FESTIVAL_DIR)/horse_race_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,6,7,8,9,11,13 --tie=exchange
$(ROSE_SQUARE_FESTIVAL_DIR)/rice_cake_festival_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,4,5,6,7,8,8
$(ROSE_SQUARE_FESTIVAL_DIR)/harvest_festival_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 1,8,12 --greedy --tie=exchange

# The intro maps share the main BG2 profile except for frames 06, 07 and 09.
$(addsuffix .lz,$(wildcard $(INTRO_TILEMAPS_SOURCE_DIR)/frame_0[0123458]_bg2.map)): FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_04_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,7
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_06_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_07_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_09_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_01_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,6,7,8,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_02_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,4,5,6,7,8,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_03_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,6,7,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_05_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,6,7,8,9
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_06_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_07_bg2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,6,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_00_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz1 2,6,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_08_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz1 4,6,8,10
$(INTRO_TILEMAPS_SOURCE_DIR)/frame_09_bg3.map.lz: FOMT_LZ_ENCODE := encode-lz1 4,6,9,11
graphics/maps/farm/farm_and_tutorial_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,14 --greedy --tie=exchange --filter=1
graphics/maps/farm/farm_day_and_tutorial_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,4 --tie=first --filter=3
graphics/maps/farm/farm_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,6
data/maps/farm/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange
data/maps/farm/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,10,13 --tie=quick --filter=4
data/maps/farm/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,8,10,11,12,11 --filter=4
graphics/maps/farm_winter/farm_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,14 --greedy --tie=exchange --filter=1
graphics/maps/farm_winter/farm_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,5
data/maps/farm/layouts/winter/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange
data/maps/farm/layouts/winter/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,10,13 --tie=first --filter=4
data/maps/farm/layouts/winter/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,8,10,11,12,11 --filter=4
graphics/maps/farm_winter/farm_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,3
graphics/maps/behind_church/behind_church_and_forest_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,11,13 --greedy --tie=exchange --filter=1
graphics/maps/behind_church/behind_church_and_forest_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,6
data/maps/forest/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,13 --greedy --tie=exchange
data/maps/forest/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=last --filter=4
data/maps/forest/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --filter=4
graphics/maps/behind_church/behind_church_and_forest_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --tie=exchange
graphics/maps/behind_church_winter/behind_church_and_forest_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
graphics/maps/behind_church_winter/behind_church_and_forest_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
data/maps/forest/layouts/winter/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,13 --greedy --tie=exchange
data/maps/forest/layouts/winter/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=last --filter=4
data/maps/forest/layouts/winter/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=last --filter=4
graphics/maps/behind_church_winter/behind_church_and_forest_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
data/maps/ellen_house/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,7,8
data/maps/ellen_house/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=4
data/maps/ellen_house/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,8 --filter=4
data/maps/supermarket_back_room/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,10
data/maps/supermarket_back_room/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,5,6,7,8,9,10 --filter=3
data/maps/supermarket_back_room/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --filter=4
graphics/maps/supermarket/supermarket_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,9,14 --greedy --tie=exchange --filter=1
graphics/maps/supermarket/supermarket_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,8
data/maps/supermarket/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,7,10 --tie=reverse --filter=3
data/maps/supermarket/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,5,6,7,8,9,9 --filter=3
data/maps/supermarket/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 2,5,11 --filter=3
data/maps/chicken_coop/layouts/upgrade_1/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,8 --tie=last
data/maps/chicken_coop/layouts/upgrade_1/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,8
data/maps/chicken_coop/layouts/upgrade_1/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,7 --tie=exchange
data/maps/chicken_coop/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8 --tie=last
data/maps/chicken_coop/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,6 --tie=quick
data/maps/chicken_coop/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,7 --tie=exchange
data/maps/mountain_cottage/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,8 --tie=heap-sort
data/maps/mountain_cottage/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,9 --filter=3
data/maps/mountain_cottage/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,9,7 --filter=3
data/maps/mineral_clinic_1f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,10 --tie=first --filter=3
data/maps/mineral_clinic_1f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,6,9,10,9 --filter=3
data/maps/mineral_clinic_1f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,11 --tie=heap --filter=4
data/maps/mineral_clinic_2f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,8,10 --tie=last
data/maps/mineral_clinic_2f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,8,10 --filter=3
data/maps/mineral_clinic_2f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,5,6,7,9,10,9 --filter=3
graphics/maps/mineral_clinic_1f/clinic_and_church_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
graphics/maps/mineral_clinic_1f/clinic_and_church_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,7,7 --tie=exchange --filter=3
data/maps/inn_1f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,9 --tie=exchange
data/maps/inn_1f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,10 --filter=3
data/maps/inn_1f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,11 --tie=exchange --filter=3
data/maps/inn_back_room/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,8,10 --tie=exchange
data/maps/inn_back_room/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,4,5,6,8,9,11 --filter=3
data/maps/inn_back_room/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,9 --tie=exchange
data/maps/inn_2f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,8,10 --tie=heap
data/maps/inn_2f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,9,11 --filter=4
data/maps/inn_2f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,9 --tie=exchange
graphics/maps/inn_1f/inn_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,14 --greedy --tie=exchange --filter=1
graphics/maps/inn_1f/inn_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --filter=3
graphics/maps/mayor_house/mayor_and_ellen_houses_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,13 --greedy --tie=exchange --filter=1
graphics/maps/mayor_house/mayor_and_ellen_houses_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,6 --tie=quick --filter=3
data/maps/basil_house_1f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,8 --filter=4
data/maps/basil_house_1f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
data/maps/basil_house_1f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8
data/maps/basil_house_2f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,10 --tie=heap-sort --filter=4
data/maps/basil_house_2f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=3
data/maps/basil_house_2f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=exchange --filter=4
data/maps/library_1f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=first --filter=3
data/maps/library_1f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,8 --filter=4
data/maps/library_1f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,9,7 --filter=4
data/maps/library_2f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=reverse-select --filter=4
data/maps/library_2f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,7 --filter=4
data/maps/library_2f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 2,5,9 --filter=3
graphics/maps/library_1f/library_and_basil_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,11,13 --greedy --tie=exchange --filter=1
graphics/maps/library_1f/library_and_basil_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,7 --filter=3
graphics/maps/harvest_sprites_hut/harvest_sprites_hut_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,7,8,9,10,13 --tie=exchange
graphics/maps/harvest_sprites_hut/harvest_sprites_hut_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 1,2,3,4,5,6,7 --filter=3
data/maps/harvest_sprites_hut/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,6,7,10 --tie=exchange --filter=4
data/maps/harvest_sprites_hut/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
data/maps/harvest_sprites_hut/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --filter=3
data/maps/mayor_house/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,10
data/maps/mayor_house/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=3
data/maps/mayor_house/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange --filter=3
graphics/maps/farmhouse/farmhouse_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,11,13 --greedy --tie=exchange --filter=1
graphics/maps/farmhouse/farmhouse_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --tie=first --filter=3
data/maps/farmhouse/layouts/upgrade_2/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,7,9 --tie=exchange
data/maps/farmhouse/layouts/upgrade_2/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,7,11 --filter=3
data/maps/farmhouse/layouts/upgrade_2/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,9 --tie=exchange --filter=3
data/maps/farmhouse/layouts/upgrade_1/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,9
data/maps/farmhouse/layouts/upgrade_1/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,6,7,9,9 --filter=4
data/maps/farmhouse/layouts/upgrade_1/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,9 --tie=exchange --filter=4
data/maps/farmhouse/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange
data/maps/farmhouse/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=4
data/maps/farmhouse/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=quick --filter=4
data/maps/behind_church/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 7,9,12 --greedy --tie=exchange
data/maps/behind_church/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,9,10 --tie=reverse-select --filter=3
data/maps/behind_church/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 8,9,11 --filter=3
data/maps/behind_church/layouts/winter/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 7,9,11 --greedy --tie=exchange
data/maps/behind_church/layouts/winter/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,9,10 --tie=exchange --filter=3
data/maps/behind_church/layouts/winter/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 8,9,10 --filter=3
graphics/maps/mineral_beach/mineral_beach_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,5
graphics/maps/mineral_beach/mineral_beach_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,14 --greedy --tie=exchange --filter=1
graphics/maps/mineral_beach_winter/mineral_beach_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,13 --greedy --tie=exchange --filter=1
graphics/maps/mothers_hill_middle/mothers_hill_middle_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,11,14 --greedy --tie=exchange --filter=1
graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,11,14 --greedy --tie=exchange --filter=1
data/maps/mothers_hill_middle/layouts/normal/layer_0.map.lz data/maps/mothers_hill_middle/layouts/winter/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 8,10,14 --greedy --tie=exchange
graphics/maps/chicken_coop/farm_animal_buildings_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,13 --greedy --tie=exchange
graphics/maps/poultry_farm_house_1f/poultry_farm_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
graphics/maps/mountain_cottage/cottages_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,12 --greedy --tie=exchange --filter=1
graphics/maps/mineral_beach/mineral_beach_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,4
graphics/maps/mineral_beach_winter/mineral_beach_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,7
graphics/maps/mineral_beach_winter/mineral_beach_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,7
data/maps/mineral_beach/layouts/winter/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,6,12
data/maps/church/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 3,6,11
data/maps/poultry_farm_house_1f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 3,5,9 --filter=3
data/maps/poultry_farm_house_2f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9 --filter=3
data/maps/mineral_beach/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,7,8,9,12 --filter=3
data/maps/mineral_beach/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,7,10,12,7 --filter=3
data/maps/mineral_beach/layouts/winter/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,7,8,9,12 --filter=3
data/maps/church/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,4,5,6,7,9,7 --filter=3
data/maps/poultry_farm_house_1f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,9 --filter=3
data/maps/poultry_farm_house_2f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,10 --filter=3
graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,6
graphics/maps/chicken_coop/farm_animal_buildings_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,8
graphics/maps/mothers_hill_middle/mothers_hill_middle_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,5 --filter=3
graphics/maps/mothers_hill_middle/mothers_hill_middle_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6
data/maps/mothers_hill_middle/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,10,14
data/maps/mothers_hill_middle/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 9,11,13 --tie=reverse
data/maps/mothers_hill_middle/layouts/winter/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,10,14 --tie=first
data/maps/mineral_beach/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 7,9,12
graphics/maps/poultry_farm_house_1f/poultry_farm_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,7 --filter=3
data/maps/poultry_farm_house_1f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --filter=4 --tie=first
data/maps/poultry_farm_house_2f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,8
data/maps/church/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,7,11 --filter=3 --tie=first
data/maps/mineral_beach/layouts/winter/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,9,12 --parent-first
data/maps/horse_stable/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=reverse --parent-first
graphics/maps/mothers_hill_middle_winter/mothers_hill_middle_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --tie=last
data/maps/horse_stable/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,9 --tie=last
graphics/maps/mountain_cottage/cottages_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,5 --filter=3 --tie=last
data/maps/mothers_hill_middle/layouts/winter/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,10,14 --tie=reverse-select
data/maps/horse_stable/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,7 --tie=shell

data/maps/zack_house/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=exchange --filter=4
data/maps/zack_house/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,10 --filter=4
data/maps/zack_house/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8 --tie=exchange
graphics/maps/north_side_town/north_side_town_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,7,10,11,13,15 --tie=exchange
graphics/maps/north_side_town/north_side_town_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 5,6,6
data/maps/north_side_town/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,9,14
data/maps/north_side_town/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,14
data/maps/north_side_town/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,14
graphics/maps/north_side_town/north_side_town_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,3 --tie=reverse
graphics/maps/north_side_town_winter/north_side_town_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,7,10,11,13,15 --tie=exchange
graphics/maps/north_side_town_winter/north_side_town_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,6
data/maps/north_side_town/layouts/winter/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,10,14 --greedy --tie=exchange
data/maps/north_side_town/layouts/winter/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,9,13
data/maps/north_side_town/layouts/winter/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 7,11,14 --tie=exchange --filter=4
graphics/maps/north_side_town_winter/north_side_town_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,6 --tie=shell
data/maps/aja_winery_1f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,7,8,10 --tie=exchange --filter=4
data/maps/aja_winery_1f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=4
data/maps/aja_winery_1f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,9 --filter=4
data/maps/aja_winery_2f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,8,10 --filter=4
data/maps/aja_winery_2f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --filter=4
data/maps/aja_winery_2f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,7,8 --filter=3
graphics/maps/aja_winery_1f/aja_winery_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,14 --greedy --tie=exchange --filter=1
graphics/maps/aja_winery_1f/aja_winery_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,6 --tie=last --filter=3
graphics/maps/mine_starting_floor/mine_floors_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 7,9,12 --greedy --tie=exchange --filter=1
graphics/maps/mine_starting_floor/mine_floors_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,5 --filter=3
data/maps/mine/layouts/starting_floor/layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
data/maps/mine/layouts/starting_floor/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
data/maps/mine/layouts/starting_floor/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
data/maps/mine/layouts/floor_multiple_of_five/layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,9,13 --filter=4
data/maps/mine/layouts/floor_multiple_of_five/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
data/maps/mine/layouts/floor_multiple_of_five/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,7,8 --filter=4
data/maps/mine/layouts/floor_multiple_of_three/layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,9,10,8 --filter=4
data/maps/mine/layouts/floor_multiple_of_three/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
data/maps/mine/layouts/floor_multiple_of_three/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=3
data/maps/mine/layouts/standard_floor/layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,9 --filter=3
data/maps/mine/layouts/standard_floor/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
data/maps/mine/layouts/standard_floor/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=3
data/maps/lake_mine_entrance/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,6,6
data/maps/lake_mine_entrance/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,7
data/maps/lake_mine_entrance/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
data/maps/mine/layouts/underground_lake/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange --filter=4
data/maps/mine/layouts/underground_lake/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
data/maps/mine/layouts/underground_lake/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=3
graphics/maps/rose_square/rose_square_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,4
data/maps/rose_square/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,10,12 --tie=reverse --filter=4
data/maps/rose_square/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,12 --tie=quick
data/maps/rose_square/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,6,11
graphics/maps/rose_square/rose_square_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,4
graphics/maps/rose_square_winter/rose_square_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,12 --greedy --tie=exchange
graphics/maps/rose_square_winter/rose_square_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
data/maps/rose_square/layouts/winter/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,10,12 --tie=shell --filter=3
data/maps/rose_square/layouts/winter/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,12 --tie=reverse
data/maps/rose_square/layouts/winter/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,11 --tie=exchange
graphics/maps/rose_square_winter/rose_square_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,5
data/maps/aja_winery_storage_1f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,6,7,10 --tie=exchange --filter=4
data/maps/aja_winery_storage_1f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=3
data/maps/aja_winery_storage_1f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange
data/maps/aja_winery_storage_b1f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,10 --filter=4
data/maps/aja_winery_storage_b1f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,9 --filter=3
data/maps/aja_winery_storage_b1f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
data/maps/beach_house/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,7,8 --tie=exchange
data/maps/beach_house/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,8 --filter=3
data/maps/beach_house/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,9,9 --filter=3
graphics/maps/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
graphics/maps/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,7 --filter=3
data/maps/kai_restaurant/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=exchange --filter=4
data/maps/kai_restaurant/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
data/maps/kai_restaurant/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,8 --filter=4
data/maps/barn/layouts/upgrade_1/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,10 --greedy --tie=exchange
data/maps/barn/layouts/upgrade_1/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,10
data/maps/barn/layouts/upgrade_1/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,10 --tie=first
data/maps/barn/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 3,8,10 --greedy --tie=exchange
data/maps/barn/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 3,6,9
data/maps/barn/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,7,9
data/maps/blacksmith/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,7,8,10 --tie=exchange --filter=3
data/maps/blacksmith/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,9 --filter=3
data/maps/blacksmith/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,8 --filter=3
graphics/maps/south_side_town/south_side_town_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
graphics/maps/south_side_town/south_side_town_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,6,6
data/maps/south_side_town/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,11,14 --greedy --tie=exchange
data/maps/south_side_town/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,13 --tie=first --filter=4
data/maps/south_side_town/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,8,13 --filter=3
graphics/maps/south_side_town/south_side_town_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,7 --tie=first
graphics/maps/south_side_town_winter/south_side_town_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
graphics/maps/south_side_town_winter/south_side_town_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,6,7
data/maps/south_side_town/layouts/winter/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,13
data/maps/south_side_town/layouts/winter/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,13 --tie=reverse --filter=3
data/maps/south_side_town/layouts/winter/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=reverse --filter=4
graphics/maps/south_side_town_winter/south_side_town_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,7 --tie=exchange
graphics/maps/mothers_hill_summit/mothers_hill_summit_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,10,13 --greedy --tie=exchange --filter=1
graphics/maps/mothers_hill_summit/mothers_hill_summit_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 5,6
data/maps/mothers_hill_summit/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 6,8,10 --filter=3
data/maps/mothers_hill_summit/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,10 --tie=exchange --filter=3
data/maps/mothers_hill_summit/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,5 --tie=exchange --filter=3
graphics/maps/mothers_hill_summit/mothers_hill_summit_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,7
graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 9,11,13 --greedy --tie=exchange --filter=1
graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 5,6
data/maps/mothers_hill_summit/layouts/winter/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,8,11 --tie=exchange --filter=3
data/maps/mothers_hill_summit/layouts/winter/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,10 --tie=exchange --filter=3
data/maps/mothers_hill_summit/layouts/winter/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=3
graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
data/maps/town_cottage/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=exchange
data/maps/town_cottage/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=4
data/maps/town_cottage/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,9,7 --filter=3
data/maps/tutorial_crop_field/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,8
data/maps/tutorial_crop_field/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,8
data/maps/tutorial_pasture/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 2,5,7 --greedy --tie=exchange
data/maps/tutorial_pasture/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
data/maps/tutorial_chicken_coop/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8 --tie=exchange
data/maps/tutorial_chicken_coop/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,8 --tie=quick
data/maps/tutorial_barn/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,8
data/maps/tutorial_barn/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=exchange
data/maps/gotz_house/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,9 --tie=reverse
data/maps/gotz_house/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,10 --filter=3
data/maps/gotz_house/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,9,9 --filter=4
graphics/maps/blacksmith/blacksmith_and_gotz_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
graphics/maps/blacksmith/blacksmith_and_gotz_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,6 --tie=reverse-select --filter=3
data/maps/yodel_ranch_house_1f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9
data/maps/yodel_ranch_house_1f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,9 --filter=3
data/maps/yodel_ranch_house_1f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,9 --filter=3
data/maps/yodel_ranch_house_2f/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,8
data/maps/yodel_ranch_house_2f/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,9 --filter=3
data/maps/yodel_ranch_house_2f/layouts/normal/layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,8 --filter=3
graphics/maps/yodel_ranch_house_1f/yodel_ranch_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
graphics/maps/yodel_ranch_house_1f/yodel_ranch_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,6 --filter=3

data/maps/opening_player_home/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
data/maps/opening_player_home/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
data/maps/opening_advertisement_montage_1/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8 --tie=exchange --filter=4
data/maps/opening_advertisement_montage_1/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,9 --filter=3
data/maps/opening_advertisement_montage_2/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,8 --tie=exchange --filter=4
data/maps/opening_advertisement_montage_2/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
data/maps/opening_advertisement_montage_3/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,9 --tie=reverse
data/maps/opening_advertisement_montage_3/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
data/maps/opening_advertisement_montage_4/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,9 --tie=quick --filter=3
data/maps/opening_advertisement_montage_4/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
data/maps/opening_phone_call_scene/layouts/normal/layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,7 --filter=3
data/maps/opening_phone_call_scene/layouts/normal/layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
graphics/maps/opening_player_home/opening_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,11,14 --greedy --tie=exchange --filter=1
graphics/maps/opening_player_home/opening_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,8

%.lz: % $(FOMT_LZ_TOOL) $(GRAPHICS_RULES)
	@$(if $(FOMT_LZ_ENCODE),$(FOMT_LZ_TOOL) $(firstword $(FOMT_LZ_ENCODE)) $< $@ $(wordlist 2,99,$(FOMT_LZ_ENCODE)),$(error Missing FoMT codec parameters for $@))

$(INTRO_CREDITS_BG_CHARACTER_TILES).lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,10,12 --greedy --tie=exchange --tail=$(INTRO_CREDITS_BG_CHARACTER_TRAILER)
$(INTRO_CREDITS_BG_CHARACTER_TILES).lz: $(INTRO_CREDITS_BG_CHARACTER_TRAILER)

# The source grid may contain unused cells after the final title tile.
TITLE_FRAME := $(call gfx_path,$(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_frame_tiles.bmp,4bpp)
TITLE_LOGO := $(call gfx_path,$(INTRO_INDEXED_ARCHIVE_SOURCE_DIR)/title_tiles.bmp,8bpp)
$(TITLE_LOGO) $(TITLE_FRAME): private GFX_TILE_CHECK := -Werror=num_tiles
$(TITLE_LOGO): GFX_TILE_COUNT := $(if $(filter jp,$(GFX_PROFILE)),364,237)
ifeq ($(GFX_PROFILE),jp)
$(TITLE_FRAME): GFX_METATILE := -mwidth 4 -mheight 2
else
$(TITLE_FRAME): GFX_TILE_COUNT := 35
endif

$(INTRO_SCENE_SIZE_HEADER): $(INTRO_INDEXED_ARCHIVE_SOURCE_BIN) $(GRAPHICS_RULES)
	@mkdir -p $(dir $@)
	@printf '#define INTRO_SCENE_RESOURCE_BYTES %s\n' "$$(wc -c < $<)" > $@
ifeq ($(GFX_PROFILE),jp)
$(INTRO_INDEXED_ARCHIVE_OUTPUT): FOMT_LZ_ENCODE := encode-huff4-lz2 3,6,8,10,12,13,15
else
$(INTRO_INDEXED_ARCHIVE_OUTPUT): FOMT_LZ_ENCODE := encode-huff8-lz2 3,5,7,9,11,13,15 --tie=exchange
endif

# Reuse the existing generated-size-header mechanism. The allocator reserves
# a power-of-two count of 32-byte OBJ tile units, rounded up for the payload.
$(UI_GRAPHICS_SIZE_HEADER): graphics/others/text_window/border.4bpp graphics/others/text_window/border.gbapal $(UI_HAND_CURSOR_TILES) $(GRAPHICS_RULES)
	@mkdir -p $(dir $@)
	@shared_tiles=$$(wc -c < graphics/others/text_window/border.4bpp); shared_palettes=$$(wc -c < graphics/others/text_window/border.gbapal); \
	bytes=$$(wc -c < $(UI_HAND_CURSOR_TILES)); units=$$((($$bytes + 31) / 32)); shift=0; capacity=1; \
	while [ $$capacity -lt $$units ]; do capacity=$$(($$capacity * 2)); shift=$$(($$shift + 1)); done; \
	printf '#define UI_SHARED_TILE_BYTES %s\n#define UI_SHARED_PALETTE_BYTES %s\n#define UI_HAND_CURSOR_TILE_BYTES %s\n#define UI_HAND_CURSOR_TILE_SIZE_SHIFT %s\n' "$$shared_tiles" "$$shared_palettes" "$$bytes" "$$shift" > $@

# Standard source-adjacent conversions mirror pret's graphics_file_rules.mk.
# Assets that need exact record packing or a retail-compatible compressor keep
# dedicated rules above; indexed tiles use these shared rules.
%.1bpp: %.bmp $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@

%.1bpp: %.png $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@

%.4bpp: %.bmp $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ $(GFX_METATILE) $(if $(GFX_TILE_COUNT),-num_tiles $(GFX_TILE_COUNT) $(GFX_TILE_CHECK))

%.4bpp: %.png $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ $(if $(GFX_TILE_COUNT),-num_tiles $(GFX_TILE_COUNT))

%.8bpp: %.bmp $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ $(if $(GFX_TILE_COUNT),-num_tiles $(GFX_TILE_COUNT) $(GFX_TILE_CHECK))

%.8bpp: %.png $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ $(if $(GFX_TILE_COUNT),-num_tiles $(GFX_TILE_COUNT))

%.gbapal: %.pal $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ $(if $(GFX_PALETTE_COLORS),-num_colors $(GFX_PALETTE_COLORS))
