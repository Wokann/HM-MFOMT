GRAPHICS_RULES := graphics_file_rules.mk
FONT_DIR := graphics/others/font
FONT_FILES := $(patsubst %.bmp,%.1bpp,$(wildcard $(FONT_DIR)/*.bmp))
FONT_COMMON := $(FONT_DIR)/single_width_font.1bpp $(FONT_DIR)/double_width_font.1bpp
FONT_JP := $(FONT_DIR)/special_double_width_81cd.jp.1bpp
FONT_US := $(FONT_DIR)/special_single_width.1bpp $(FONT_DIR)/special_single_width_c3.1bpp

$(BUILD)/$(FONT_DIR)/font_data.o: $(FONT_COMMON)
$(BUILD)/$(FONT_DIR)/special_glyphs.o: $(FONT_$(LANGUAGE))

# The editor sheets use sixteen rows per cell. Only twelve are stored in ROM.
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

CLOCK_DIR := graphics/archives/clock_indicators
CLOCK_TILES := $(patsubst %.bmp,%.4bpp,$(wildcard $(CLOCK_DIR)/*.$(REGION).bmp))
CLOCK_PALETTES := $(CLOCK_DIR)/clock_indicators_000.$(REGION).gbapal
UI_BORDER := graphics/others/text_window/border.4bpp graphics/others/text_window/border.gbapal

UI_GRAPHICS_SIZE_HEADER := $(BUILD)/ui_graphics_sizes.hh
UI_HAND_CURSOR_TILES := graphics/archives/hand_cursor/hand_cursor.4bpp
$(UI_GRAPHICS_SIZE_HEADER): graphics/others/text_window/border.4bpp graphics/others/text_window/border.gbapal $(UI_HAND_CURSOR_TILES) $(GRAPHICS_RULES)
	@mkdir -p $(dir $@)
	@shared_tiles=$$(wc -c < graphics/others/text_window/border.4bpp); shared_palettes=$$(wc -c < graphics/others/text_window/border.gbapal); \
	bytes=$$(wc -c < $(UI_HAND_CURSOR_TILES)); units=$$((($$bytes + 31) / 32)); shift=0; capacity=1; \
	while [ $$capacity -lt $$units ]; do capacity=$$(($$capacity * 2)); shift=$$(($$shift + 1)); done; \
	printf '#define UI_SHARED_TILE_BYTES %s\n#define UI_SHARED_PALETTE_BYTES %s\n#define UI_HAND_CURSOR_TILE_BYTES %s\n#define UI_HAND_CURSOR_TILE_SIZE_SHIFT %s\n' "$$shared_tiles" "$$shared_palettes" "$$bytes" "$$shift" > $@

$(BUILD)/src/ui_state.o $(BUILD)/src/new_game_menu.o $(BUILD)/src/new_game_name_input.o: private CPPFLAGS += -I$(BUILD)
$(BUILD)/src/ui_state.o $(BUILD)/src/new_game_menu.o $(BUILD)/src/new_game_name_input.o: $(UI_GRAPHICS_SIZE_HEADER)

$(BUILD)/src/graphics.o: $(CLOCK_TILES) $(CLOCK_PALETTES) $(UI_BORDER) \
    graphics/others/clock_font/clock_status_glyphs.$(REGION).4bpp
ifeq ($(REGION),us)
$(BUILD)/src/graphics.o: graphics/others/clock_font/tail.bin
endif

# Resolve regional files in the preprocessed INCBIN paths.
REGIONAL_IMAGES := $(wildcard graphics/*/*/*.$(REGION).bmp graphics/*/*/*.$(REGION).pal graphics/*/*/*.$(REGION).map)
GFX_SELECTION := $(BUILD)/graphics.sed
$(GFX_SELECTION): $(GRAPHICS_RULES) $(REGIONAL_IMAGES)
	@mkdir -p $(@D)
	@printf '%s\n' $(foreach f,$(sort $(basename $(REGIONAL_IMAGES))),'s@"$(basename $(f))\.\([148]bpp\|gbapal\|map\)\(\.lz\)\?"@"$(f).\1\2"@g') > $@

%.4bpp: %.bmp $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ $(GFX_METATILE) $(if $(GFX_TILE_COUNT),-num_tiles $(GFX_TILE_COUNT))

%.gbapal: %.pal $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ $(if $(GFX_PALETTE_COLORS),-num_colors $(GFX_PALETTE_COLORS))

TITLE_DIR := graphics/archives/intro_title_screen
TITLE_OBJECT := $(BUILD)/$(TITLE_DIR)/intro_title_screen.o
TITLE_ARCHIVE := $(BUILD)/$(TITLE_DIR)/archive.bin
TITLE_TILES := $(TITLE_DIR)/title_tiles.$(REGION).8bpp \
    $(TITLE_DIR)/title_frame_tiles.$(REGION).4bpp $(TITLE_DIR)/title_copyright.$(REGION).4bpp
TITLE_PALETTES := $(patsubst %.pal,%.gbapal,$(wildcard $(TITLE_DIR)/*.$(REGION).pal))

$(TITLE_OBJECT): $(TITLE_TILES) $(TITLE_PALETTES)

$(TITLE_DIR)/title_tiles.jp.8bpp: GFX_TILE_COUNT := 364
$(TITLE_DIR)/title_tiles.us.8bpp: GFX_TILE_COUNT := 237
$(TITLE_DIR)/title_frame_tiles.jp.4bpp: GFX_METATILE := -mwidth 4 -mheight 2
$(TITLE_DIR)/title_frame_tiles.us.4bpp: GFX_TILE_COUNT := 35

$(TITLE_DIR)/title_tiles.%.8bpp: $(TITLE_DIR)/title_tiles.%.bmp $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ -num_tiles $(GFX_TILE_COUNT) -Werror=num_tiles

$(TITLE_DIR)/title_frame_tiles.%.4bpp: $(TITLE_DIR)/title_frame_tiles.%.bmp $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ $(GFX_METATILE) $(if $(GFX_TILE_COUNT),-num_tiles $(GFX_TILE_COUNT) -Werror=num_tiles)

$(TITLE_DIR)/title_copyright.%.4bpp: $(TITLE_DIR)/title_copyright.%.bmp $(TITLE_DIR)/title_copyright.%.map $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ -tile_order $(word 2,$^)

$(TITLE_ARCHIVE): $(TITLE_OBJECT)
	$(OBJCOPY) -O binary -j .rodata $< $@

ifeq ($(REGION),jp)
TITLE_ENCODER := encode-huff4-lz2
TITLE_OPTIONS := 3,6,8,10,12,13,15
else
TITLE_ENCODER := encode-huff8-lz2
TITLE_OPTIONS := 3,5,7,9,11,13,15 --tie=exchange
endif

$(TITLE_ARCHIVE).lz: $(TITLE_ARCHIVE) $(FOMT_LZ_TOOL) $(GRAPHICS_RULES)
	$(FOMT_LZ_TOOL) $(TITLE_ENCODER) $< $@ $(TITLE_OPTIONS)

FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR := graphics/others/farm_status_secondary_tilemaps
graphics/others/farm_status/base_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,8,13 --greedy --tie=exchange
graphics/others/farm_status_winter/farm_map_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 3,5,7,8,10,12,14 --tie=exchange
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_00.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,12 --tie=heap
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_01.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,11
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_02.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,10 --tie=exchange
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_03.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,12 --tie=heap-sort
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_04.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,11
$(FARM_STATUS_SECONDARY_TILEMAP_SOURCE_DIR)/secondary_05.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,10 --tie=exchange

INTRO_TILEMAPS_SOURCE_DIR := graphics/others/intro_story
INTRO_STORY_GRAPHICS := $(addsuffix .lz,$(wildcard $(INTRO_TILEMAPS_SOURCE_DIR)/frame_*.map)) \
    $(INTRO_TILEMAPS_SOURCE_DIR)/background_tiles.4bpp.lz $(INTRO_TILEMAPS_SOURCE_DIR)/background_palettes.gbapal

graphics/others/intro_story/background_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 2,5,8,10,12,13,15 --literal-tail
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

%.lz: % $(FOMT_LZ_TOOL) $(GRAPHICS_RULES)
	@$(if $(FOMT_LZ_ENCODE),$(FOMT_LZ_TOOL) $(firstword $(FOMT_LZ_ENCODE)) $< $@ $(wordlist 2,99,$(FOMT_LZ_ENCODE)),$(error Missing FoMT codec parameters for $@))

CALENDAR_BG_DIR := graphics/others/calendar_background
INTRO_CREDITS_BG_SOURCE_DIR := graphics/others/intro_credits_background
INTRO_CREDITS_BG_CHARACTER_TILES := $(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_tiles.us.4bpp
INTRO_CREDITS_BG_CHARACTER_TRAILER := $(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_tiles_trailer.bin
$(CALENDAR_BG_DIR)/calendar_background_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 125
$(CALENDAR_BG_DIR)/calendar_background_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1234679
$(CALENDAR_BG_DIR)/calendar_background_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1234679
$(CALENDAR_BG_DIR)/calendar_background_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,5,6,8,10,12
graphics/others/intro_startup/startup_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,14 --greedy --tie=exchange
$(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,9
$(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_layer_1.us.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz0 1,10
$(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_tiles.jp.4bpp.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,9,11 --tie=last
$(INTRO_CREDITS_BG_SOURCE_DIR)/credits_background_layer_1.jp.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,9 --tie=last
$(INTRO_CREDITS_BG_CHARACTER_TILES).lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,10,12 --greedy --tie=exchange --tail=$(INTRO_CREDITS_BG_CHARACTER_TRAILER)
$(INTRO_CREDITS_BG_CHARACTER_TILES).lz: $(INTRO_CREDITS_BG_CHARACTER_TRAILER)

INTRO_STARTUP := graphics/others/intro_startup
INTRO_MAPS := $(patsubst %.map,%.map.lz,$(wildcard $(INTRO_STARTUP)/*.map))

$(INTRO_STARTUP)/bg0.map.lz: OPTIONS := 4,7,9 --parent-first
$(INTRO_STARTUP)/bg1.map.lz: OPTIONS := 4,7,9 --tie=first
$(INTRO_STARTUP)/bg2.map.lz: OPTIONS := 3,8,11
$(INTRO_STARTUP)/bg3.map.lz: OPTIONS := 3,7,10 --tie=quick

$(INTRO_MAPS): %.map.lz: %.map $(FOMT_LZ_TOOL) $(GRAPHICS_RULES)
	$(FOMT_LZ_TOOL) encode-huff4-lz3 $< $@ $(OPTIONS)

$(BUILD)/src/graphics.o $(BUILD)/src/graphics.assets.mk: private CPPFLAGS += -DINTRO_TITLE_ARCHIVE='"$(TITLE_ARCHIVE).lz"'
$(BUILD)/src/graphics.o: $(TITLE_ARCHIVE).lz $(INTRO_MAPS) $(INTRO_STORY_GRAPHICS)

graphics/archives/dialogue_portraits/dialogue_portrait_tiles_00.4bpp: GFX_TILE_COUNT := 4046
graphics/archives/dialogue_portraits/dialogue_portrait_tiles_01.4bpp: GFX_TILE_COUNT := 3804
graphics/archives/dialogue_portraits/dialogue_portrait_tiles_02.4bpp: GFX_TILE_COUNT := 3736
graphics/archives/dialogue_portraits/dialogue_portrait_tiles_01.4bpp \
    graphics/archives/dialogue_portraits/dialogue_portrait_tiles_02.4bpp: GFX_METATILE := -mwidth 4 -mheight 4

graphics/archives/actors/actor_animation_tiles_%.4bpp: graphics/archives/actors/actor_animation_tiles_%.bmp graphics/archives/actors/actor_animation_tiles_%.map $(GFX_TOOL) $(GRAPHICS_RULES)
	@$(GFX_TOOL) $< $@ -tile_order $(word 2,$^)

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

OBJ_ICON_TILES := $(patsubst %.bmp,%.4bpp,$(wildcard graphics/archives/object_icons/object_icon_tiles_*.bmp))
OBJ_ICON_TALL_TILES := $(addprefix graphics/archives/object_icons/object_icon_tiles_,$(addsuffix .4bpp,01 10 13 15))

graphics/archives/town_map_sprites/town_map_sprites_tiles.4bpp \
    $(filter-out $(OBJ_ICON_TALL_TILES),$(OBJ_ICON_TILES)): GFX_METATILE := -mwidth 2 -mheight 2
$(OBJ_ICON_TALL_TILES): GFX_METATILE := -mwidth 2 -mheight 4

MAP_DATA_SOURCE_DIR := graphics/maps
MAP_GRAPHICS_OBJECTS := $(BUILD)/src/farm_map_graphics.o $(BUILD)/src/map_graphics.o $(BUILD)/src/graphics.o
ifeq ($(REGION),jp)
MAP_GRAPHICS_OBJECTS += $(BUILD)/src/opening_map_graphics.jp.o $(BUILD)/src/graphics_extend.jp.o $(BUILD)/src/player_outfit_palettes.jp.o $(BUILD)/src/player_fatigue_palettes.jp.o
endif
GRAPHICS_CC_OBJECTS := $(BUILD)/src/farm_map_screen.o
GRAPHICS_CC_DEPS := $(GRAPHICS_CC_OBJECTS:.o=.assets.mk)
$(GRAPHICS_CC_OBJECTS): FOMT_C_INCBIN := 1
MAP_GRAPHICS_DEPS := $(MAP_GRAPHICS_OBJECTS:.o=.assets.mk) $(GRAPHICS_CC_DEPS)

# Scan the expanded frame lists and archive includes for generated assets.
$(MAP_GRAPHICS_OBJECTS:.o=.assets.mk): $(BUILD)/%.assets.mk: %.c
$(GRAPHICS_CC_DEPS): $(BUILD)/%.assets.mk: %.cc
$(MAP_GRAPHICS_DEPS): $(SCANINC) $(GFX_SELECTION) $(GRAPHICS_RULES) Makefile
	@mkdir -p $(@D)
	@$(CPP) $(CPPFLAGS) -P -MMD -MP -MF $@ -MT $@ $(firstword $(filter %.c %.cc,$^)) -o $(@:.assets.mk=.incbin.c)
	@sed -i -f $(GFX_SELECTION) $(@:.assets.mk=.incbin.c)
	@assets=$$($(SCANINC) $(@:.assets.mk=.incbin.c)) && \
	    deps=$$(printf '%s' "$$assets" | tr -d '\r' | tr '\n' ' ') && \
	    printf 'MAP_GRAPHICS += %s\n$(@:.assets.mk=.o): %s\n' "$$deps" "$$deps" >> $@

ifneq ($(filter-out clean tools tools/%,$(or $(MAKECMDGOALS),all)),)
-include $(MAP_GRAPHICS_DEPS)
endif

graphics/archives/beach_house_sprites/beach_house_sprites_tiles.4bpp: GFX_METATILE := -mwidth 4 -mheight 4
graphics/archives/fireplace/fireplace_tiles.4bpp: GFX_METATILE := -mwidth 2 -mheight 2

ROSE_SQUARE_FESTIVAL_DIR := graphics/maps/rose_square
$(ROSE_SQUARE_FESTIVAL_DIR)/contest_reception_tiles.4bpp: GFX_TILE_COUNT := 64
$(addprefix $(ROSE_SQUARE_FESTIVAL_DIR)/,$(addsuffix _tiles.4bpp,cooking_festival new_years_eve_noodles rice_cake_festival)): GFX_TILE_COUNT := 63
$(ROSE_SQUARE_FESTIVAL_DIR)/chicken_festival_tiles.4bpp: GFX_TILE_COUNT := 159
$(ROSE_SQUARE_FESTIVAL_DIR)/horse_race_tiles.4bpp: GFX_TILE_COUNT := 351
$(ROSE_SQUARE_FESTIVAL_DIR)/harvest_festival_tiles.4bpp: GFX_TILE_COUNT := 223
graphics/maps/mothers_hill_summit/mothers_hill_summit_bad_weather_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 145
graphics/maps/mothers_hill_summit/mothers_hill_summit_bad_weather_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 147
graphics/maps/mothers_hill_summit/mothers_hill_summit_new_year_sunrise_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 456
graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_bad_weather_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 456
graphics/maps/mothers_hill_summit_winter/mothers_hill_summit_winter_bad_weather_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 147
graphics/maps/rose_square/rose_square_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,12 --greedy --tie=exchange
$(ROSE_SQUARE_FESTIVAL_DIR)/contest_reception_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 1,4,8 --greedy --tie=exchange
$(ROSE_SQUARE_FESTIVAL_DIR)/cooking_festival_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,4,5,6,7,8,11 --filter=1
$(ROSE_SQUARE_FESTIVAL_DIR)/new_years_eve_noodles_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,4,5,6,7,8,10 --filter=1
$(ROSE_SQUARE_FESTIVAL_DIR)/chicken_festival_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 1,8,11 --greedy --tie=exchange
$(ROSE_SQUARE_FESTIVAL_DIR)/horse_race_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,6,7,8,9,11,13 --tie=exchange
$(ROSE_SQUARE_FESTIVAL_DIR)/rice_cake_festival_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,4,5,6,7,8,8
$(ROSE_SQUARE_FESTIVAL_DIR)/harvest_festival_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 1,8,12 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/farm/farm_and_tutorial_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/farm/farm_day_and_tutorial_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,4 --tie=first --filter=3
$(MAP_DATA_SOURCE_DIR)/farm/farm_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,6
$(MAP_DATA_SOURCE_DIR)/farm/farm_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/farm/farm_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,10,13 --tie=quick --filter=4
$(MAP_DATA_SOURCE_DIR)/farm/farm_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,8,10,11,12,11 --filter=4
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,5
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,10,13 --tie=first --filter=4
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,8,10,11,12,11 --filter=4
$(MAP_DATA_SOURCE_DIR)/farm_winter/farm_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,3
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_and_forest_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,11,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_and_forest_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,6
$(MAP_DATA_SOURCE_DIR)/forest/forest_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,13 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/forest/forest_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=last --filter=4
$(MAP_DATA_SOURCE_DIR)/forest/forest_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --filter=4
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_and_forest_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_and_forest_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_and_forest_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
$(MAP_DATA_SOURCE_DIR)/forest_winter/forest_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,13 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/forest_winter/forest_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=last --filter=4
$(MAP_DATA_SOURCE_DIR)/forest_winter/forest_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=last --filter=4
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_and_forest_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
$(MAP_DATA_SOURCE_DIR)/ellen_house/ellen_house_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,7,8
$(MAP_DATA_SOURCE_DIR)/ellen_house/ellen_house_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/ellen_house/ellen_house_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/supermarket_back_room/supermarket_back_room_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,10
$(MAP_DATA_SOURCE_DIR)/supermarket_back_room/supermarket_back_room_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,5,6,7,8,9,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/supermarket_back_room/supermarket_back_room_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --filter=4
$(MAP_DATA_SOURCE_DIR)/supermarket/supermarket_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,9,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/supermarket/supermarket_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,8
$(MAP_DATA_SOURCE_DIR)/supermarket/supermarket_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,7,10 --tie=reverse --filter=3
$(MAP_DATA_SOURCE_DIR)/supermarket/supermarket_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,5,6,7,8,9,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/supermarket/supermarket_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 2,5,11 --filter=3
$(MAP_DATA_SOURCE_DIR)/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,8 --tie=last
$(MAP_DATA_SOURCE_DIR)/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,8
$(MAP_DATA_SOURCE_DIR)/chicken_coop_upgrade_1/chicken_coop_upgrade1_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,7 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/chicken_coop/chicken_coop_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8 --tie=last
$(MAP_DATA_SOURCE_DIR)/chicken_coop/chicken_coop_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,6 --tie=quick
$(MAP_DATA_SOURCE_DIR)/chicken_coop/chicken_coop_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,7 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/mountain_cottage/mountain_cottage_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,8 --tie=heap-sort
$(MAP_DATA_SOURCE_DIR)/mountain_cottage/mountain_cottage_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mountain_cottage/mountain_cottage_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,9,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_1f/mineral_clinic_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,10 --tie=first --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_1f/mineral_clinic_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,6,9,10,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_1f/mineral_clinic_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,11 --tie=heap --filter=4
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_2f/mineral_clinic_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,8,10 --tie=last
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_2f/mineral_clinic_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,8,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_2f/mineral_clinic_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,5,6,7,9,10,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_1f/clinic_and_church_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mineral_clinic_1f/clinic_and_church_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,7,7 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/inn_1f/inn_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,8,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/inn_1f/inn_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/inn_1f/inn_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,11 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/inn_back_room/inn_back_room_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,8,10 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/inn_back_room/inn_back_room_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,4,5,6,8,9,11 --filter=3
$(MAP_DATA_SOURCE_DIR)/inn_back_room/inn_back_room_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/inn_2f/inn_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,8,10 --tie=heap
$(MAP_DATA_SOURCE_DIR)/inn_2f/inn_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,9,11 --filter=4
$(MAP_DATA_SOURCE_DIR)/inn_2f/inn_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/inn_1f/inn_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/inn_1f/inn_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --filter=3
$(MAP_DATA_SOURCE_DIR)/mayor_house/mayor_and_ellen_houses_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mayor_house/mayor_and_ellen_houses_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,6 --tie=quick --filter=3
$(MAP_DATA_SOURCE_DIR)/basil_house_1f/basil_house_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/basil_house_1f/basil_house_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/basil_house_1f/basil_house_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8
$(MAP_DATA_SOURCE_DIR)/basil_house_2f/basil_house_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,10 --tie=heap-sort --filter=4
$(MAP_DATA_SOURCE_DIR)/basil_house_2f/basil_house_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/basil_house_2f/basil_house_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/library_1f/library_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=first --filter=3
$(MAP_DATA_SOURCE_DIR)/library_1f/library_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/library_1f/library_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,9,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/library_2f/library_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=reverse-select --filter=4
$(MAP_DATA_SOURCE_DIR)/library_2f/library_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/library_2f/library_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 2,5,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/library_1f/library_and_basil_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,11,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/library_1f/library_and_basil_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/harvest_sprites_hut/harvest_sprites_hut_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,7,8,9,10,13 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/harvest_sprites_hut/harvest_sprites_hut_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 1,2,3,4,5,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/harvest_sprites_hut/harvest_sprites_hut_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,6,7,10 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/harvest_sprites_hut/harvest_sprites_hut_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/harvest_sprites_hut/harvest_sprites_hut_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mayor_house/mayor_house_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,10
$(MAP_DATA_SOURCE_DIR)/mayor_house/mayor_house_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/mayor_house/mayor_house_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/farmhouse/farmhouse_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,11,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/farmhouse/farmhouse_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --tie=first --filter=3
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_2/farmhouse_upgrade2_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,7,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_2/farmhouse_upgrade2_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,7,11 --filter=3
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_2/farmhouse_upgrade2_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,9 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_1/farmhouse_upgrade1_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,6,9
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_1/farmhouse_upgrade1_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,6,7,9,9 --filter=4
$(MAP_DATA_SOURCE_DIR)/farmhouse_upgrade_1/farmhouse_upgrade1_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,9 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/farmhouse/farmhouse_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/farmhouse/farmhouse_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/farmhouse/farmhouse_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=quick --filter=4
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 7,9,12 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,9,10 --tie=reverse-select --filter=3
$(MAP_DATA_SOURCE_DIR)/behind_church/behind_church_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 8,9,11 --filter=3
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 7,9,11 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,9,10 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/behind_church_winter/behind_church_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 8,9,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,5
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,11,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,11,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_layer_0.map.lz $(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 8,10,14 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/chicken_coop/farm_animal_buildings_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,13 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_1f/poultry_farm_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mountain_cottage/cottages_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,12 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,4
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,7
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,7
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,6,12
$(MAP_DATA_SOURCE_DIR)/church/church_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 3,6,11
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_1f/poultry_farm_house_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 3,5,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_2f/poultry_farm_house_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,7,8,9,12 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,7,10,12,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,4,7,8,9,12 --filter=3
$(MAP_DATA_SOURCE_DIR)/church/church_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,4,5,6,7,9,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_1f/poultry_farm_house_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_2f/poultry_farm_house_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,6
$(MAP_DATA_SOURCE_DIR)/chicken_coop/farm_animal_buildings_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,8
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,5 --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,10,14
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle/mothers_hill_middle_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 9,11,13 --tie=reverse
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,10,14 --tie=first
$(MAP_DATA_SOURCE_DIR)/mineral_beach/mineral_beach_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 7,9,12
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_1f/poultry_farm_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_1f/poultry_farm_house_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --filter=4 --tie=first
$(MAP_DATA_SOURCE_DIR)/poultry_farm_house_2f/poultry_farm_house_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,8
$(MAP_DATA_SOURCE_DIR)/church/church_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,7,11 --filter=3 --tie=first
$(MAP_DATA_SOURCE_DIR)/mineral_beach_winter/mineral_beach_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,9,12 --parent-first
$(MAP_DATA_SOURCE_DIR)/horse_stable/horse_stable_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=reverse --parent-first
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,6 --tie=last
$(MAP_DATA_SOURCE_DIR)/horse_stable/horse_stable_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,9 --tie=last
$(MAP_DATA_SOURCE_DIR)/mountain_cottage/cottages_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,5 --filter=3 --tie=last
$(MAP_DATA_SOURCE_DIR)/mothers_hill_middle_winter/mothers_hill_middle_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 8,10,14 --tie=reverse-select
$(MAP_DATA_SOURCE_DIR)/horse_stable/horse_stable_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,7 --tie=shell
$(MAP_DATA_SOURCE_DIR)/zack_house/zack_house_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/zack_house/zack_house_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/zack_house/zack_house_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,7,10,11,13,15 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 5,6,6
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,9,14
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,14
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,14
$(MAP_DATA_SOURCE_DIR)/north_side_town/north_side_town_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,3 --tie=reverse
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,7,10,11,13,15 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,6
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,10,14 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,9,13
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 7,11,14 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/north_side_town_winter/north_side_town_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,6 --tie=shell
$(MAP_DATA_SOURCE_DIR)/aja_winery_1f/aja_winery_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,7,8,10 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_1f/aja_winery_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_1f/aja_winery_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,9 --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_2f/aja_winery_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,8,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_2f/aja_winery_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_2f/aja_winery_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,7,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/aja_winery_1f/aja_winery_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/aja_winery_1f/aja_winery_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,6 --tie=last --filter=3
$(MAP_DATA_SOURCE_DIR)/mine_starting_floor/mine_floors_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 7,9,12 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mine_starting_floor/mine_floors_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,4,5 --filter=3
$(MAP_DATA_SOURCE_DIR)/mine_starting_floor/mine_starting_floor_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/mine_starting_floor/mine_starting_floor_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
$(MAP_DATA_SOURCE_DIR)/mine_starting_floor/mine_starting_floor_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,9,13 --filter=4
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_five/mine_floor_multiple_of_five_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,3,4,5,6,7,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,9,10,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
$(MAP_DATA_SOURCE_DIR)/mine_floor_multiple_of_three/mine_floor_multiple_of_three_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/mine_standard_floor/mine_standard_floor_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/mine_standard_floor/mine_standard_floor_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
$(MAP_DATA_SOURCE_DIR)/mine_standard_floor/mine_standard_floor_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/lake_mine_entrance/lake_mine_entrance_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,6,6
$(MAP_DATA_SOURCE_DIR)/lake_mine_entrance/lake_mine_entrance_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,7
$(MAP_DATA_SOURCE_DIR)/lake_mine_entrance/lake_mine_entrance_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/lake_mine_underground_lake/lake_mine_underground_lake_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/lake_mine_underground_lake/lake_mine_underground_lake_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,2,3
$(MAP_DATA_SOURCE_DIR)/lake_mine_underground_lake/lake_mine_underground_lake_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/rose_square/rose_square_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,4
$(MAP_DATA_SOURCE_DIR)/rose_square/rose_square_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,10,12 --tie=reverse --filter=4
$(MAP_DATA_SOURCE_DIR)/rose_square/rose_square_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,12 --tie=quick
$(MAP_DATA_SOURCE_DIR)/rose_square/rose_square_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,6,11
$(MAP_DATA_SOURCE_DIR)/rose_square/rose_square_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,4
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,9,12 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,10,12 --tie=shell --filter=3
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,12 --tie=reverse
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,11 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/rose_square_winter/rose_square_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,5
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_1f/aja_winery_storage_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,6,7,10 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_1f/aja_winery_storage_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_1f/aja_winery_storage_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/aja_winery_storage_b1f/aja_winery_storage_b_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/beach_house/beach_house_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,7,8 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/beach_house/beach_house_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/beach_house/beach_house_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,9,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/supermarket_back_room/supermarket_back_room_kai_restaurant_and_zack_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/kai_restaurant/kai_restaurant_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/kai_restaurant/kai_restaurant_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/kai_restaurant/kai_restaurant_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,8 --filter=4
$(MAP_DATA_SOURCE_DIR)/barn_upgrade_1/barn_upgrade1_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,9,10 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/barn_upgrade_1/barn_upgrade1_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,10
$(MAP_DATA_SOURCE_DIR)/barn_upgrade_1/barn_upgrade1_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,10 --tie=first
$(MAP_DATA_SOURCE_DIR)/barn/barn_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 3,8,10 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/barn/barn_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 3,6,9
$(MAP_DATA_SOURCE_DIR)/barn/barn_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,7,9
$(MAP_DATA_SOURCE_DIR)/blacksmith/blacksmith_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz2 2,3,4,5,7,8,10 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/blacksmith/blacksmith_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/blacksmith/blacksmith_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,7,8,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,6,6
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,11,14 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,13 --tie=first --filter=4
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 5,8,13 --filter=3
$(MAP_DATA_SOURCE_DIR)/south_side_town/south_side_town_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,7 --tie=first
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 4,6,7
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,13
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,11,13 --tie=reverse --filter=3
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,8,13 --tie=reverse --filter=4
$(MAP_DATA_SOURCE_DIR)/south_side_town_winter/south_side_town_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,7 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 6,10,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 5,6
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz3 6,8,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,10 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,5,5 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit/mothers_hill_summit_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,7
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 9,11,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_day_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 5,6
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 6,8,11 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 1,6,10 --tie=exchange --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/mothers_hill_summit_winter/mothers_hill_summit_winter_night_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz3 1,4,6
$(MAP_DATA_SOURCE_DIR)/town_cottage/town_cottage_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/town_cottage/town_cottage_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,10 --filter=4
$(MAP_DATA_SOURCE_DIR)/town_cottage/town_cottage_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,9,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/tutorial_crop_field/tutorial_crop_field_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,8
$(MAP_DATA_SOURCE_DIR)/tutorial_crop_field/tutorial_crop_field_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,8
$(MAP_DATA_SOURCE_DIR)/tutorial_pasture/tutorial_pasture_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 2,5,7 --greedy --tie=exchange
$(MAP_DATA_SOURCE_DIR)/tutorial_pasture/tutorial_pasture_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/tutorial_chicken_coop/tutorial_chicken_coop_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/tutorial_chicken_coop/tutorial_chicken_coop_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,7,8 --tie=quick
$(MAP_DATA_SOURCE_DIR)/tutorial_barn/tutorial_barn_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,8
$(MAP_DATA_SOURCE_DIR)/tutorial_barn/tutorial_barn_layer_1.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,5,9 --tie=exchange
$(MAP_DATA_SOURCE_DIR)/gotz_house/gotz_house_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,7,9 --tie=reverse
$(MAP_DATA_SOURCE_DIR)/gotz_house/gotz_house_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,7,10 --filter=3
$(MAP_DATA_SOURCE_DIR)/gotz_house/gotz_house_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz2 2,3,4,5,6,9,9 --filter=4
$(MAP_DATA_SOURCE_DIR)/blacksmith/blacksmith_and_gotz_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/blacksmith/blacksmith_and_gotz_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,6 --tie=reverse-select --filter=3
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,9
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_1f/yodel_ranch_house_1f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,8
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_2f/yodel_ranch_house_2f_layer_2.map.lz: FOMT_LZ_ENCODE := encode-lz3 4,5,8 --filter=3
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_1f/yodel_ranch_house_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 5,10,13 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/yodel_ranch_house_1f/yodel_ranch_house_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,5,6 --filter=3

$(MAP_DATA_SOURCE_DIR)/opening_player_home/opening_player_home_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,6,7 --filter=4
$(MAP_DATA_SOURCE_DIR)/opening_player_home/opening_player_home_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(MAP_DATA_SOURCE_DIR)/opening_advertisement_montage_1/opening_advertisement_montage_1_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 2,5,8 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/opening_advertisement_montage_1/opening_advertisement_montage_1_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,8,9 --filter=3
$(MAP_DATA_SOURCE_DIR)/opening_advertisement_montage_2/opening_advertisement_montage_2_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 5,7,8 --tie=exchange --filter=4
$(MAP_DATA_SOURCE_DIR)/opening_advertisement_montage_2/opening_advertisement_montage_2_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(MAP_DATA_SOURCE_DIR)/opening_advertisement_montage_3/opening_advertisement_montage_3_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 4,6,9 --tie=reverse
$(MAP_DATA_SOURCE_DIR)/opening_advertisement_montage_3/opening_advertisement_montage_3_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(MAP_DATA_SOURCE_DIR)/opening_advertisement_montage_4/opening_advertisement_montage_4_layer_0.map.lz: FOMT_LZ_ENCODE := encode-huff4-lz3 3,6,9 --tie=quick --filter=3
$(MAP_DATA_SOURCE_DIR)/opening_advertisement_montage_4/opening_advertisement_montage_4_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(MAP_DATA_SOURCE_DIR)/opening_phone_call_scene/opening_phone_call_scene_layer_0.map.lz: FOMT_LZ_ENCODE := encode-lz2 1,2,3,4,5,7,7 --filter=3
$(MAP_DATA_SOURCE_DIR)/opening_phone_call_scene/opening_phone_call_scene_layer_1.map.lz: FOMT_LZ_ENCODE := encode-lz3 1,5,9
$(MAP_DATA_SOURCE_DIR)/opening_player_home/opening_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,11,14 --greedy --tie=exchange --filter=1
$(MAP_DATA_SOURCE_DIR)/opening_player_home/opening_palette.gbapal.lz: FOMT_LZ_ENCODE := encode-lz0 6,8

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

graphics/archives/television/television_program_tiles_00.4bpp: GFX_TILE_COUNT := 224
graphics/archives/television/television_program_tiles_01.4bpp: GFX_TILE_COUNT := 256

graphics/archives/minigame_frisbee_direction_arrow/minigame_frisbee_direction_arrow_tiles.4bpp: GFX_METATILE := -mwidth 1 -mheight 2
graphics/archives/calendar_markers/calendar_markers_tiles.4bpp \
    graphics/archives/festival_horse_race_boost/festival_horse_race_boost_tiles.4bpp \
    graphics/archives/festival_horse_race_stamina_indicator/festival_horse_race_stamina_indicator_tiles.4bpp \
    graphics/archives/festival_horse_race_track_dust/festival_horse_race_track_dust_tiles.4bpp: GFX_METATILE := -mwidth 2 -mheight 2
graphics/archives/cooking_seasoning_mark/cooking_seasoning_mark_tiles.4bpp \
    graphics/archives/festival_chicken_versus_badge/festival_chicken_versus_badge_tiles.4bpp \
    $(patsubst %.bmp,%.4bpp,$(wildcard graphics/archives/television/television_program_tiles_*.bmp)): GFX_METATILE := -mwidth 4 -mheight 2
graphics/archives/festival_moon_viewing/festival_moon_viewing_tiles.4bpp: GFX_METATILE := -mwidth 4 -mheight 4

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

graphics/others/town_map_winter/winter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz3 4,10,13 --greedy --tie=exchange
graphics/others/town_map/nonwinter_tiles.4bpp.lz: FOMT_LZ_ENCODE := encode-huff8-lz2 2,5,8,10,11,12,14 --tie=exchange
