.DEFAULT_GOAL := all
.DELETE_ON_ERROR:

REGION ?= jp
REGIONS := jp us
BUILD := build/$(REGION)
ROM := mfomt_$(REGION)
BASE := baserom_$(REGION).gba
include config.mk

ifneq ($(DEVKITARM),)
export PATH := $(DEVKITARM)/bin:$(PATH)
endif
ifeq ($(OS),Windows_NT)
EXE := .exe
endif
HOSTCC ?= gcc
CPP := arm-none-eabi-cpp
ifeq ($(MSYSTEM),CLANGARM64)
CPP := clang --target=arm-none-eabi -mcpu=arm7tdmi -E
endif
CC1 := tools/agbcc/bin/agbcc$(EXE)
OLD_CC1 := tools/agbcc/bin/old_agbcc$(EXE)
CC1PLUS := tools/agbcc/bin/agbcp$(EXE)
ARM_CC1 := tools/agbcc/bin/agbcc_arm$(EXE)
ARM_CC1PLUS := tools/agbcc/bin/agbcp_arm$(EXE)
CPPFLAGS := -Itools/agbcc/include -Itools/libagbc++ -Iinclude -Itext/$(REGION) -I. -DREGION_$(LANGUAGE)=1 -Wno-trigraphs -fno-exceptions
CFLAGS := -g -mthumb-interwork -Wimplicit -Wparentheses -Werror -O2 -fhex-asm
CXXFLAGS := -quiet -fno-exceptions -fno-rtti -fvtable-thunks $(CFLAGS)
AS := arm-none-eabi-as
LD := arm-none-eabi-ld
OBJCOPY := arm-none-eabi-objcopy
ASFLAGS := -mcpu=arm7tdmi --defsym REGION_$(LANGUAGE)=1

include make_tools.mk
include graphics_file_rules.mk
MAP_BUILD := $(BUILD)
include map_file_rules.mk
MID_SUBDIR := sound/songs/midi
MID_BUILDDIR := $(BUILD)/$(MID_SUBDIR)
include audio_rules.mk

.PHONY: all $(REGIONS) compare clean tools
all: $(ROM).gba

$(REGIONS): | $(filter-out build/% $(foreach ext,4bpp gbapal map.lz 4bpp.lz,%.jp.$(ext) %.us.$(ext)),$(MAP_GRAPHICS)) \
    $(ALL_MID_ASM) $(DIRECT_SOUND_BINS) $(INTRO_MAPS) \
    $(INTRO_STORY_GRAPHICS) $(FONT_COMMON) $(UI_BORDER) $(FOMTSCRIPT) $(TEXT_TOOLS) $(MAPCOMPILER)
	@$(MAKE) REGION=$@ all

compare: all
	@cmp $(BASE) $(ROM).gba
	@sha1sum -c $(ROM).sha1

clean:
	$(RM) -r $(BUILD) $(ROM).gba $(ROM).elf $(ROM).map

SCRIPT_DIR := $(BUILD)/data/scripts
SCRIPT_STAMP := $(SCRIPT_DIR)/bundle.stamp
C_ASM_SRCS := $(wildcard src/*.s)
OBJECTS := $(C_ASM_SRCS:.s=.o) data/scripts/script_table.o data/scripts/scripts.o
MID_SRCS := $(wildcard $(MID_SUBDIR)/*.mid)
MID_OBJS := $(MID_SRCS:.mid=.o)
OBJECTS += data/sound_data.o $(MID_OBJS)
ifeq ($(REGION),jp)
OBJECTS += data/sound_samples_extend.jp.o
endif

TEXT_SOURCES := $(wildcard text/$(REGION)/*.c text/$(REGION)/*.cc)
INCLUDED_TEXT := game_scene_state_1.cc game_scene_state_2.cc sram_image.cc decimal_text.cc new_game_menu_1.cc new_game_menu_2.cc new_game_name_entry.cc \
    new_game_identity.cc new_game_name_input.cc animal_data.cc animal_actor.cc game_state.cc game_scene.cc player_actor.cc \
    farming_tutorial_script.cc main_menu_data.cc frisbee_core.cc frisbee_scoreboard.cc farm_status_screen.cc animal_festival_selection.cc new_game_birthday_input.cc intro_story_scene.cc records_screen.cc scroll_menu.cc \
    staff_credits.cc town_map_1.cc town_map_2.cc scene_reference_page.cc \
    scene_poultry_farm_shop_1.cc scene_poultry_farm_shop_2.cc scene_supermarket_1.cc \
    scene_supermarket_2.cc scene_clinic_shop.cc scene_inn_shop_1.cc scene_inn_shop_2.cc \
    scene_won_shop.cc scene_winery_shop.cc scene_special_merchant_shop.cc \
    scene_beach_cafe_shop_1.cc scene_beach_cafe_shop_2.cc scene_blacksmith_shop_1.cc scene_blacksmith_shop_2.cc \
    scene_carpenter_shop_1.cc scene_carpenter_shop_2.cc scene_yodel_ranch_shop_1.cc scene_yodel_ranch_shop_2.cc \
    scene_refrigerator.cc scene_rucksack.cc scene_shelf.cc scene_tool_chest.cc scene_blacksmith_upgrade.cc \
    scene_gift_wrapping.cc scene_gamecube_link.cc gamecube_link_save.cc scene_cooking_1.cc scene_cooking_2.cc \
    animal.cc fishing_results_data.cc character_names_empty.cc npc_collection.cc calendar.cc shop_common_1.cc shop_common_2.cc \
    scene_calendar_core_1.cc scene_calendar_core_2.cc scene_calendar.cc name_entry.cc fishing.cc field_render_runtime_data.cc farm_degree.cc \
    game_menu_1.cc game_menu_2.cc game_menu_3.cc game_menu_4.cc \
    horse_race_1.cc horse_race_2.cc horse_race_medal_exchange_1.cc horse_race_medal_exchange_2.cc \
    entity_actor.cc harvest_sprite_actor.cc npc_entity.cc \
    roaming_npc_actor.cc world_prop_entities.cc wild_dog_actor.cc scene_text_variables.cc script_engine.cc item_%.cc scene_%_minigame_2.cc \
    scene_chicken_festival_1.cc scene_chicken_festival_2.cc
TEXT_SOURCES := $(filter-out $(addprefix text/$(REGION)/,$(INCLUDED_TEXT)),$(TEXT_SOURCES))
TEXT_OBJECTS := $(addprefix text/,$(addsuffix .o,$(basename $(notdir $(TEXT_SOURCES)))))
SOURCE_OBJECTS := $(patsubst %.cc,%.o,$(wildcard src/*.cc))
C_SRCS := $(filter-out $(addprefix %.,$(addsuffix .c,$(REGIONS))),$(wildcard src/*.c))
C_SRCS += $(wildcard src/*.$(REGION).c graphics/others/font/*.c)
C_OBJS := $(C_SRCS:%.c=%.o)
OBJECTS += $(TEXT_OBJECTS) $(SOURCE_OBJECTS) $(C_OBJS)
-include $(TITLE_OBJECT:.o=.d) $(addprefix $(BUILD)/,$(C_OBJS:.o=.d))
-include $(addprefix $(BUILD)/,$(SOURCE_OBJECTS:.o=.d))
-include $(addprefix $(BUILD)/,$(TEXT_OBJECTS:.o=.d))

define COMPILE_SOURCE
	@mkdir -p $(@D)
	$(CPP) $(CPPFLAGS) -MMD -MP -MF $(@:.o=.d) -MT $@ $< -o $(@:.o=.i)
	$(if $(or $(filter %.c,$<),$(FOMT_C_INCBIN)),sed -i -f $(GFX_SELECTION) $(@:.o=.i) && $(TEXT_PREPROC) incbin $(@:.o=.i))
	$(TEXT_TOOL) source charmap.txt $(LANGUAGE) $(@:.o=.i) $(@:.o=.text.i) $(FOMT_TEXT_SOURCE_ARGS)
	$(1) $(2) -o $(@:.o=.s) $(@:.o=.text.i)
	$(TEXT_PREPROC) asm $(@:.o=.text.i) $(@:.o=.s)
	$(AS) $(ASFLAGS) $(@:.o=.s) -o $@
endef

ARM_IWRAM_C_OBJS := $(BUILD)/src/iwram_palette_blend.o
ARM_IWRAM_CXX_OBJS := $(addprefix $(BUILD)/src/, iwram_sprite_submit.o iwram_font.o iwram_sort.o)
$(ARM_IWRAM_C_OBJS) $(ARM_IWRAM_CXX_OBJS): CPPFLAGS += -DFOMT_ARM_CODE=1
$(ARM_IWRAM_C_OBJS): CC1 := $(ARM_CC1)
$(ARM_IWRAM_C_OBJS): CFLAGS := -quiet $(filter-out -g -fhex-asm,$(CFLAGS)) -fomit-frame-pointer -mcpu=arm7tdmi
$(ARM_IWRAM_C_OBJS): $(ARM_CC1)
$(ARM_IWRAM_CXX_OBJS): CC1PLUS := $(ARM_CC1PLUS)
$(ARM_IWRAM_CXX_OBJS): CXXFLAGS := $(filter-out -g -fhex-asm,$(CXXFLAGS)) -fomit-frame-pointer -mcpu=arm7tdmi
$(ARM_IWRAM_CXX_OBJS): $(ARM_CC1PLUS)

$(addprefix $(BUILD)/src/,m4a.o libc_string.o): CC1 := $(OLD_CC1)
$(addprefix $(BUILD)/src/,m4a.o libc_string.o): $(OLD_CC1)

$(BUILD)/src/libc_string.o: CFLAGS += -fno-builtin
$(BUILD)/src/libsram.o: CXXFLAGS := $(filter-out -O2,$(CXXFLAGS)) -O1
$(BUILD)/src/joy_bus.o: CFLAGS += -fno-common

$(TITLE_OBJECT) $(addprefix $(BUILD)/,$(C_OBJS)): $(BUILD)/%.o: %.c $(GFX_SELECTION) $(GRAPHICS_RULES) charmap.txt $(TEXT_TOOLS) $(CC1) Makefile
	$(call COMPILE_SOURCE,$(CC1),$(CFLAGS))

$(BUILD)/text/%.o: text/$(REGION)/%.c charmap.txt $(TEXT_TOOLS) $(CC1) Makefile
	$(call COMPILE_SOURCE,$(CC1),$(CFLAGS))

$(BUILD)/text/%.o: text/$(REGION)/%.cc charmap.txt $(TEXT_TOOLS) $(CC1PLUS) Makefile
	$(call COMPILE_SOURCE,$(CC1PLUS),$(CXXFLAGS))

STAFF_CREDITS_SOURCE := text/$(REGION)/staff_credits.cc
$(BUILD)/src/staff_credits.o: FOMT_TEXT_SOURCE_ARGS := $(STAFF_CREDITS_SOURCE)
$(BUILD)/src/staff_credits.o: $(STAFF_CREDITS_SOURCE)

# These translation units own their class tables and out-of-line definitions.
$(addprefix $(BUILD)/src/, \
    scene.o entity.o animal_actor_tables.o animal_actor.o \
    game_scene_controller.o ui_text_window.o main_menu_widget.o \
    intro_scene_factory.o intro_scene_lifetimes.o resource_archive_provider.o \
    new_game_menu_factory.o new_game_menu_lifetimes.o new_game_name_entry_factory.o new_game_name_entry_lifetimes.o new_game_identity.o \
    new_game_identity_lifetimes.o new_game_name_input.o new_game_name_input_lifetimes.o): CXXFLAGS += -fno-weak

$(addprefix $(BUILD)/src/, \
    animal_actor_lifetimes.o farming_tutorial_player_lifetimes.o player_actor_lifetimes.o scene_sprite_indexed.o \
    entity_actor_lifetimes.o harvest_sprite_actor_lifetimes.o npc_actor_lifetimes.o world_prop_lifetimes.o \
    world_ambient_behaviors.o scene_text_variable_lifetimes.o farming_tutorial_callbacks.o farming_tutorial.o \
    ui_text_window_commands.o hardware_dma_copy_commands.o main_menu_widget_lifetimes.o script_engine_lifetimes.o \
    ui_text_commands.o frisbee_scoreboard_lifetimes.o frisbee_lifetimes.o horse_race_lifetimes.o \
    resource_archive_lifetimes.o intro_story_lifetimes.o farm_status_screen_lifetimes.o animal_festival_selection_lifetimes.o \
    new_game_birthday_input_lifetimes.o farm_map_screen_lifetimes.o records_screen_lifetimes.o scroll_menu_lifetimes.o \
    staff_credits_lifetimes.o town_map_lifetimes.o scene_reference_page_lifetimes.o shop_scene_tables.o \
    game_menu_selection.o scene_gamecube_link_lifetimes.o scene_cooking_lifetimes.o event_state_search.o \
    harvest_sprite_target_search.o scene_calendar_lifetimes.o scene_minigames_lifetimes.o name_entry_lifetimes.o \
    world_map_command_lifetimes.o saved_map_tree.o farming_tutorial_world_lifetimes.o scene_animal_care_minigame_lifetimes.o scene_chicken_festival_lifetimes.o \
    scene_harvesting_minigame_lifetimes.o scene_watering_minigame_lifetimes.o game_menu_lifetimes.o farming_tutorial_map_lifetimes.o \
    town_map_transition.o town_map_transition_lifetimes.o scene_menu_transitions.o town_map_selection.o \
    scene_clock_transition.o scene_clock_transition_lifetimes.o game_scene_return.o game_scene_return_lifetimes.o \
    gamecube_link_scene.o gamecube_link_scene_lifetimes.o status_screen_transitions.o scene_sprite_group.o game_object.o \
    hardware_linked_list.o hardware_linked_list_lifetimes.o hardware_sound_command_lifetimes.o \
    hardware_blend.o hardware_interrupt_guard.o hardware_blend_tables.o resource_archive.o \
    hardware_context_commands.o ui_state.o font_draw.o scroll_state.o font_decimal.o scene_minigames.o name_entry.o): CXXFLAGS += -fno-weak
$(addprefix $(BUILD)/src/, \
    map_clock_status_lifetimes.o entity_visual_controller.o script_engine_base_tables.o \
    ui_vcount.o resource_sprite_renderer_tables.o scene_sprite_tables.o \
    world_map_tables.o shop_common_tables.o \
    game_scene.o game_scene_tables.o game_scene_state.o game_scene_state_tables.o game_world_tables.o \
    game_scene_controller_tables.o game_world.o game_world_interface.o \
    hardware_manager_tables.o hardware_context.o hardware_context_tables.o \
    scene_gamecube_link.o hardware_sound.o scene_sprite.o intro_story_scene.o world_sprite_effects.o): CXXFLAGS += -fno-weak -fno-implement-inlines

$(BUILD)/src/scene_reference_page_lifetimes.o: CXXFLAGS += -fno-rerun-loop-opt

$(BUILD)/src/%.o: src/%.cc charmap.txt $(TEXT_TOOLS) $(CC1PLUS) Makefile
	$(call COMPILE_SOURCE,$(CC1PLUS),$(CXXFLAGS))

-include $(SCRIPT_DIR)/scripts.d

$(SCRIPT_STAMP): Makefile $(FOMTSCRIPT) charmap.txt $(wildcard data/scripts/*.script.c) include/mfomt_scripts.h
	@mkdir -p $(@D)
	$(FOMTSCRIPT) bundle data/scripts -o $(@D) --layout packed \
		--library include/mfomt_callables.h --script-table include/mfomt_scripts.h \
		--constants include/mfomt_constants.h -I include -I text/$(REGION)/script \
		--charmap charmap.txt --dep-target $@ -D GAME_MFOMT -D REGION_$(LANGUAGE)
	@touch $@

$(SCRIPT_DIR)/script_table.o $(SCRIPT_DIR)/scripts.o: $(SCRIPT_STAMP)
	$(AS) $(ASFLAGS) $(@:.o=.s) -o $@

$(BUILD)/data/sound_data.o: asm/m4a.inc asm/music_voice.inc sound/music_player_table.inc sound/song_table.inc \
    sound/voice_groups.inc sound/voicegroups/bgm.inc \
    sound/voicegroups/sfx.inc sound/programmable_wave_data.inc sound/direct_sound_data.inc \
    $(wildcard sound/programmable_wave_samples/*.pcm) $(DIRECT_SOUND_BINS)
$(BUILD)/data/sound_samples_extend.jp.o: $(DIRECT_SOUND_BINS)

$(BUILD)/data/%.o: data/%.s Makefile
	@mkdir -p $(@D)
	$(AS) $(ASFLAGS) $< -o $@

$(BUILD)/src/%.o: src/%.s asm/macro.inc asm/gba.inc
	@mkdir -p $(@D)
	$(AS) $(ASFLAGS) $< -o $@

$(ROM).elf: $(ROM).lds tools/agbcc/lib/libgcc.a $(addprefix $(BUILD)/,$(OBJECTS))
	cd $(BUILD) && $(LD) -T ../../$< -Map ../../$(ROM).map -L../../tools/agbcc/lib -lgcc -lc $(OBJECTS) -o ../../$@

$(ROM).gba: $(ROM).elf $(GBAFIX) config.mk
	$(OBJCOPY) -O binary --gap-fill 0xff --pad-to 0x09000000 $< $@
	@$(GBAFIX) $@ -p -t"$(TITLE)" -c$(GAME_CODE) -m$(MAKER_CODE) -r$(GAME_REVISION) --silent
