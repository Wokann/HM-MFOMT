# Generated .map.lz files change directory timestamps without changing the layout list.
LAYOUT_FILES := $(wildcard data/maps/*/layouts/*/layout.json)
LAYOUT_LIST := $(MAP_BUILD)/generated/maps/layouts.list
.PHONY: check_layouts
$(LAYOUT_LIST): check_layouts
	@mkdir -p $(@D)
	@printf '%s\n' $(LAYOUT_FILES) > $@.tmp
	@cmp -s $@ $@.tmp && rm -f $@.tmp || mv -f $@.tmp $@

MAP_LAYOUTS := data/maps/registry.json $(LAYOUT_FILES) $(LAYOUT_LIST) \
    $(wildcard data/maps/*/layouts/ data/maps/*/) data/maps
MAP_LAYOUT_TABLE := $(MAP_BUILD)/generated/maps/layouts.inc

$(MAP_LAYOUT_TABLE): $(MAP_LAYOUTS) include/map_selection.h $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) layouts > $@

MAP_LAYOUT_INPUTS := $(MAP_BUILD)/src/map_data.o $(MAP_BUILD)/src/map_data.d
$(MAP_LAYOUT_INPUTS): private CPPFLAGS += -iquote $(MAP_BUILD)
$(MAP_LAYOUT_INPUTS): $(MAP_LAYOUT_TABLE)

TERRAIN_DEFS := $(wildcard data/maps/*/terrain.json data/maps/*/layouts/*/terrain.json)
TERRAIN_TABLES := $(patsubst data/maps/%.json,$(MAP_BUILD)/generated/maps/%.inc,$(TERRAIN_DEFS))

$(MAP_LAYOUT_TABLE): $(TERRAIN_DEFS)

TERRAIN_REGION := $(REGION_DIR)

$(TERRAIN_TABLES): $(MAP_BUILD)/generated/maps/%.inc: data/maps/%.json $(MAP_LAYOUTS) $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) terrain $< $(TERRAIN_REGION) > $@

$(MAP_BUILD)/src/map_terrain.o $(MAP_BUILD)/src/map_terrain.d: $(TERRAIN_TABLES)

MAP_LOCATIONS := $(MAP_BUILD)/generated/maps/locations.inc

$(MAP_LOCATIONS): $(wildcard data/maps/*/map.json) $(MAP_LAYOUTS) $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) locations > $@

MAP_SELECTION_INPUTS := $(MAP_BUILD)/src/map_selection.o $(MAP_BUILD)/src/map_selection.d
$(MAP_SELECTION_INPUTS): private CPPFLAGS += -iquote $(MAP_BUILD)
$(MAP_SELECTION_INPUTS): $(MAP_LOCATIONS)

DOOR_DIRS := $(wildcard data/maps/*/doors)
DOOR_DEFS := $(wildcard $(addsuffix /*.json,$(DOOR_DIRS)))
DOOR_HEADER := $(MAP_BUILD)/generated/maps/doors.h
DOOR_OBJECTS := $(addprefix $(MAP_BUILD)/src/,map_graphics.o map_terrain.o field_render_rect_descriptors.o map_patch_flags.o)

# Track each source directory as well, so renamed or removed door files invalidate the header.
$(DOOR_HEADER): $(DOOR_DEFS) $(DOOR_DIRS) $(wildcard $(addsuffix /*.map,$(DOOR_DIRS))) \
                $(MAP_LAYOUTS) $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) $(DOOR_DEFS) > $@

DOOR_INPUTS := $(DOOR_OBJECTS) $(DOOR_OBJECTS:.o=.d)
$(DOOR_INPUTS): private CPPFLAGS += -iquote $(MAP_BUILD)
$(DOOR_INPUTS): $(DOOR_HEADER)

SCENE_DIRS := $(wildcard data/maps/*/scenes)
SCENE_DEFS := $(wildcard $(addsuffix /*.json,$(SCENE_DIRS)))
SCENE_TERRAIN := $(wildcard data/maps/*/scenes/*/*.terrain.json)
SCENE_GRIDS := $(patsubst data/maps/%.json,$(MAP_BUILD)/generated/maps/%.inc,$(SCENE_TERRAIN))
SCENE_TABLES := $(patsubst data/maps/%.json,$(MAP_BUILD)/generated/maps/%.inc,$(SCENE_DEFS))
SCENE_HEADER := $(MAP_BUILD)/generated/maps/placements.h

$(SCENE_TABLES) $(SCENE_GRIDS): $(MAP_BUILD)/generated/maps/%.inc: data/maps/%.json $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) scene $< > $@

$(SCENE_HEADER): $(SCENE_DEFS) $(SCENE_TERRAIN) $(SCENE_DIRS) $(wildcard data/maps/*/scenes/*/) $(MAP_LAYOUTS) $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) placements $(SCENE_DEFS) $(SCENE_TERRAIN) > $@

SCENE_DATA := $(addprefix $(MAP_BUILD)/src/,field_render_rect_descriptors.o field_render_farm_house_data.o)
SCENE_CODE := $(addprefix $(MAP_BUILD)/src/,world_map.o world_saved_map.o farm_terrain.o)
$(SCENE_DATA) $(SCENE_DATA:.o=.d): $(SCENE_TABLES)
$(SCENE_CODE) $(SCENE_CODE:.o=.d): $(SCENE_HEADER)
SCENE_TERRAIN_OBJECTS := $(addprefix $(MAP_BUILD)/src/,map_terrain.o field_render_resource_data.o)
$(SCENE_TERRAIN_OBJECTS) $(SCENE_TERRAIN_OBJECTS:.o=.d): $(SCENE_GRIDS)
SCENE_INPUTS := $(SCENE_CODE) $(MAP_BUILD)/src/field_render_resource_data.o $(MAP_BUILD)/src/field_render_farm_house_data.o
$(SCENE_INPUTS) $(SCENE_INPUTS:.o=.d): private CPPFLAGS += -iquote $(MAP_BUILD)

FIELD_ITEM_SOURCES := $(wildcard data/maps/*/field_items.json)
FIELD_ITEM_TABLE := $(MAP_BUILD)/generated/maps/field_items.inc

$(FIELD_ITEM_TABLE): $(FIELD_ITEM_SOURCES) $(wildcard data/maps/*/map.json) $(MAP_LAYOUTS) \
                     include/field_item_records.h $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) field-items $(FIELD_ITEM_SOURCES) > $@

FIELD_ITEM_INPUTS := $(MAP_BUILD)/src/field_item_records.o $(MAP_BUILD)/src/field_item_records.d
$(FIELD_ITEM_INPUTS): private CPPFLAGS += -iquote $(MAP_BUILD)
$(FIELD_ITEM_INPUTS): $(FIELD_ITEM_TABLE)

NPC_NAMES := $(notdir $(patsubst %/,%,$(wildcard data/npcs/*/)))
NPC_TABLES := $(addprefix $(MAP_BUILD)/generated/npcs/,$(NPC_NAMES))
NPC_OBJECTS := $(addprefix $(MAP_BUILD)/src/npc_schedule_,$(NPC_NAMES))
NPC_READERS := $(addprefix $(MAP_BUILD)/src/,npc_entity npc_schedule)
NPC_INPUTS := $(NPC_READERS) $(NPC_OBJECTS)

$(addsuffix .hh,$(NPC_TABLES)): $(MAP_BUILD)/generated/npcs/%.hh: data/npcs/%/schedule.json $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) schedule $< > $@

$(addsuffix .inc,$(NPC_TABLES)): $(MAP_BUILD)/generated/npcs/%.inc: data/npcs/%/schedule.json $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) schedule $< $(REGION_DIR) > $@

$(addsuffix .o,$(NPC_INPUTS)) $(addsuffix .d,$(NPC_INPUTS)): private CPPFLAGS += -iquote $(MAP_BUILD)
$(addsuffix .o,$(NPC_READERS)) $(addsuffix .d,$(NPC_READERS)): $(addsuffix .hh,$(NPC_TABLES))
$(addsuffix .o,$(NPC_OBJECTS)): $(MAP_BUILD)/src/npc_schedule_%.o: $(MAP_BUILD)/generated/npcs/%.hh $(MAP_BUILD)/generated/npcs/%.inc
$(addsuffix .d,$(NPC_OBJECTS)): $(MAP_BUILD)/src/npc_schedule_%.d: $(MAP_BUILD)/generated/npcs/%.hh $(MAP_BUILD)/generated/npcs/%.inc

FISHING_SOURCES := $(wildcard data/maps/*/fishing.json)
FISHING_TABLE := $(MAP_BUILD)/generated/maps/fishing.inc

$(FISHING_TABLE): $(FISHING_SOURCES) $(wildcard data/maps/*/map.json) $(MAP_LAYOUTS) $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) fishing $(FISHING_SOURCES) > $@

FISHING_INPUTS := $(MAP_BUILD)/src/fishing_area.o $(MAP_BUILD)/src/fishing_area.d
$(FISHING_INPUTS): private CPPFLAGS += -iquote $(MAP_BUILD)
$(FISHING_INPUTS): $(FISHING_TABLE)

TOWN_MAP_TABLES := $(addprefix $(MAP_BUILD)/generated/maps/,town_map.inc town_regions.inc)
FARM_MAP_TABLES := $(addprefix $(MAP_BUILD)/generated/maps/,farm_markers.inc farm_buildings.inc)
$(TOWN_MAP_TABLES): data/maps/town_map.json include/constants/maps.h
$(FARM_MAP_TABLES): data/maps/farm/farm_map.json
$(MAP_BUILD)/generated/maps/farm_buildings.inc: src/farm_map_graphics.c $(wildcard graphics/others/farm_status_tilemaps/*.map)

$(TOWN_MAP_TABLES) $(FARM_MAP_TABLES): $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) $(@F:.inc=) $(filter %.json,$^) > $@

TOWN_MAP_INPUTS := $(MAP_BUILD)/src/town_map.o $(MAP_BUILD)/src/town_map.d
FARM_MAP_INPUTS := $(MAP_BUILD)/src/farm_map_screen.o $(MAP_BUILD)/src/farm_map_screen.d
$(TOWN_MAP_INPUTS) $(FARM_MAP_INPUTS): private CPPFLAGS += -iquote $(MAP_BUILD)
$(TOWN_MAP_INPUTS): $(TOWN_MAP_TABLES)
$(FARM_MAP_INPUTS): $(FARM_MAP_TABLES)

RELOCATION_TABLE := $(MAP_BUILD)/generated/maps/farmhouse/relocation
$(RELOCATION_TABLE).hh $(RELOCATION_TABLE).inc: data/maps/farmhouse/relocation.json $(MAP_LAYOUTS) $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) relocation $< $(suffix $@) > $@

HOUSE_DATA_INPUTS := $(MAP_BUILD)/src/animal_data.o $(MAP_BUILD)/src/animal_data.d
HOUSE_READERS := $(MAP_BUILD)/src/game_world.o $(MAP_BUILD)/src/game_world.d
$(HOUSE_DATA_INPUTS) $(HOUSE_READERS): private CPPFLAGS += -iquote $(MAP_BUILD)
$(HOUSE_DATA_INPUTS) $(HOUSE_READERS): $(RELOCATION_TABLE).hh
$(HOUSE_DATA_INPUTS): $(RELOCATION_TABLE).inc

# Farm and festival animations surround other data in this compilation unit.
FARM_ANIMATIONS := data/maps/farm/animations.json
FESTIVAL_ANIMATIONS := data/maps/rose_square/animations.json
WORLD_ANIMATIONS := $(filter-out $(FARM_ANIMATIONS) $(FESTIVAL_ANIMATIONS),$(wildcard data/maps/*/animations.json))
ANIMATION_TABLES := $(addprefix $(MAP_BUILD)/generated/maps/,farm/animations.inc animations.inc rose_square/animations.inc)
$(MAP_BUILD)/generated/maps/farm/animations.inc: $(FARM_ANIMATIONS)
$(MAP_BUILD)/generated/maps/animations.inc: $(WORLD_ANIMATIONS)
$(MAP_BUILD)/generated/maps/rose_square/animations.inc: $(FESTIVAL_ANIMATIONS)

$(ANIMATION_TABLES): include/field_render_farm_house_data.hh $(MAPCOMPILER) map_file_rules.mk
	@mkdir -p $(@D)
	$(MAPCOMPILER) animations $(filter %.json,$^) > $@

$(MAP_BUILD)/src/field_render_farm_house_data.o $(MAP_BUILD)/src/field_render_farm_house_data.d: $(ANIMATION_TABLES)
