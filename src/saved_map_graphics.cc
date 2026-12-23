#include "constants/calendar.h"
#include "constants/maps.h"
#include "constants/object_icons.h"
#include "saved_map_graphics.hh"
#include "field_item_data.hh"

FieldRenderSeasonalRecordRange const gFieldRenderSeasonalRecordRanges[NUM_SEASONS] = {
    { FIELD_ITEM_RECORD_SPRING_BEGIN, FIELD_ITEM_RECORD_SPRING_END },
    { FIELD_ITEM_RECORD_SUMMER_BEGIN, FIELD_ITEM_RECORD_SUMMER_END },
    { FIELD_ITEM_RECORD_FALL_BEGIN, FIELD_ITEM_RECORD_FALL_END },
    { FIELD_ITEM_RECORD_WINTER_BEGIN, FIELD_ITEM_RECORD_WINTER_END },
};

// The tile loader and daytime palettes use the first selection.
// The nighttime palette loader uses the second.
u16 const gSavedMapFieldItemArchiveSelections[FIELD_ITEM_TOY + 1][2] = {
    /* FIELD_ITEM_BAMBOO_SHOOT       */ { ICON_FOOD_BAMBOO_SHOOT, ICON_FOOD_BAMBOO_SHOOT_NIGHT },
    /* FIELD_ITEM_WILD_GRAPES        */ { ICON_FOOD_WILD_GRAPES, ICON_FOOD_WILD_GRAPES_NIGHT },
    /* FIELD_ITEM_MUSHROOM           */ { ICON_FOOD_MUSHROOM, ICON_FOOD_MUSHROOM_NIGHT },
    /* FIELD_ITEM_POISONOUS_MUSHROOM */ { ICON_FOOD_POISONOUS_MUSHROOM, ICON_FOOD_POISONOUS_MUSHROOM_NIGHT },
    /* FIELD_ITEM_TRUFFLE            */ { ICON_FOOD_TRUFFLE, ICON_FOOD_TRUFFLE_NIGHT },
    /* FIELD_ITEM_BLUE_GRASS         */ { ICON_FOOD_BLUE_GRASS, ICON_FOOD_BLUE_GRASS_NIGHT },
    /* FIELD_ITEM_GREEN_GRASS        */ { ICON_FOOD_GREEN_GRASS, ICON_FOOD_GREEN_GRASS_NIGHT },
    /* FIELD_ITEM_RED_GRASS          */ { ICON_FOOD_RED_GRASS, ICON_FOOD_RED_GRASS_NIGHT },
    /* FIELD_ITEM_YELLOW_GRASS       */ { ICON_FOOD_YELLOW_GRASS, ICON_FOOD_YELLOW_GRASS_NIGHT },
    /* FIELD_ITEM_ORANGE_GRASS       */ { ICON_FOOD_ORANGE_GRASS, ICON_FOOD_ORANGE_GRASS_NIGHT },
    /* FIELD_ITEM_PURPLE_GRASS       */ { ICON_FOOD_PURPLE_GRASS, ICON_FOOD_PURPLE_GRASS_NIGHT },
    /* FIELD_ITEM_INDIGO_GRASS       */ { ICON_FOOD_INDIGO_GRASS, ICON_FOOD_INDIGO_GRASS_NIGHT },
    /* FIELD_ITEM_WHITE_GRASS        */ { ICON_FOOD_WHITE_GRASS, ICON_FOOD_WHITE_GRASS_NIGHT },
    /* FIELD_ITEM_APPLE              */ { ICON_FOOD_APPLE, ICON_FOOD_APPLE_NIGHT },
    /* FIELD_ITEM_MOON_DROP          */ { ICON_ARTICLE_FLOWER_MOON_DROP, ICON_ARTICLE_FLOWER_MOON_DROP_NIGHT },
    /* FIELD_ITEM_PINK_CAT           */ { ICON_ARTICLE_FLOWER_PINK_CAT, ICON_ARTICLE_FLOWER_PINK_CAT_NIGHT },
    /* FIELD_ITEM_MAGIC_BLUE         */ { ICON_ARTICLE_FLOWER_MAGIC_BLUE, ICON_ARTICLE_FLOWER_MAGIC_BLUE_NIGHT },
    /* FIELD_ITEM_TOY                */ { ICON_ARTICLE_FLOWER_TOY, ICON_ARTICLE_FLOWER_TOY_NIGHT },
};

// These native readers use the real saved-image and map-selection APIs.
// Keep their implementation dependencies after the physically earlier tables.
#include "calendar.hh"
#include "world_saved_map.hh"
#include "game_state.hh"
#include "map_data.hh"
#include "map_terrain.hh"
#include "map_selection.h"
#include "hardware_dma.hh"

u16 GetSavedMapFieldItemArchiveSelection(FieldItemKind kind, u8 use_night_palette)
{
    return gSavedMapFieldItemArchiveSelections[kind][use_night_palette];
}

u32 GameSceneSavedMap::SelectMapData()
{
    u32 season = GetCalendarEffectiveSeason(this->save->clock.calendar);
    u32 house = this->save->farm.farm_house.GetUpgradeLevel();
    u32 coop = this->save->farm.coop.GetUpgradeLevel();
    u32 barn = this->save->farm.barn.GetUpgradeLevel();
    return SelectMapDataId(this->map, season, house, coop, barn);
}

void CopyFarmMapTileAttributes(GameSceneWorldMap * map, void * destination)
{
    if (destination == 0)
        return;
    if (map->map != MAP_FARM)
        return;
    CopyHardwareDma3(map->tile_attributes, destination,
        FARM_MAP_WIDTH_TILES * FARM_MAP_HEIGHT_TILES * sizeof(*map->tile_attributes));
}

u8 GetWorldMapEnvironment(GameSceneWorldMap * map)
{
    return GetMapData(map->map_data_id)->environment;
}
