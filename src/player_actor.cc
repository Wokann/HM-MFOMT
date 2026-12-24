#include "entity_auxiliary_sprites.hh"
#include "world_prop_entities.hh"

#include "money_account.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "event_state.hh"
#include "map_terrain.hh"
#include "player_actor.hh"
#include "player_outfit_palettes.h"
#include "animal_actor.hh"
#include "npc_entity.hh"
#include "hardware_input.hh"
#include "farming_tutorial_player.hh"
#include "farming_tutorial_world.hh"
#include "entity_actor.hh"
#include "constants/animations.h"
#include "constants/articles.h"
#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/entities.h"
#include "constants/events.h"
#include "constants/food.h"
#include "constants/inventory.h"
#include "constants/maps.h"
#include "constants/object_icons.h"
#include "constants/products.h"
#include "constants/songs.h"
#include "constants/tools.h"
#include "constants/vars.h"
#include "constants/weather.h"
#include "map_data.hh"
#include "item.hh"
#include "mine_item_codes.h"
#include <stdlib.h>
#include "game_state.hh"
#include <string.h>
#include "game_scene.hh"
#include "game_scene_state.hh"
#include "world_runtime.hh"
#include "game_scene_actions.hh"
#include "game_scene_script_queue.hh"
#include "farmer.hh"
#include "thumb_register_scope.h"
#include <new>
#include <algorithm>

#include "mfomt_scripts.h"

extern template u8 const * std::find(u8 const *, u8 const *, u8 const &);

inline void PlayerSpriteSlots::Push(PlayerSpriteSlot const & slot)
{
        if (count < CAPACITY) {
            new (End()) PlayerSpriteSlot(slot);
            ++count;
        }
    }

extern char const gCppRuntimeError_AnimalDataSecond[] =
    "Error";

char const gText_NotAvailable[] =
#if defined(LANGUAGE_JP)
    "\x82\xC8\x82\xB5"; // "なし"
#else
    "N/A ";
#endif

// This contiguous block immediately precedes the existing Entity-UI data.
// Native callers establish the widths and offsets below; unresolved fields keep
// their original gUnk names instead of receiving speculative game meanings.

extern "C" u32 const gPlayerCollisionEntitySlots[] ALIGN(4) = {
    0x00000001, 0x00000002, 0x00000003, 0x00000004, 0x00000005,
    0x00000006, 0x00000007, 0x00000008, 0x00000009, 0x0000000A,
    0x0000000B, 0x0000000C, 0x0000000D, 0x0000000E, 0x0000000F,
    0x00000010, 0x00000011, 0x00000012, 0x00000013, 0x00000014,
    0x00000015, 0x00000016, 0x00000017, 0x00000018, 0x00000019,
    0x0000001A, 0x0000001B, 0x0000001C, 0x0000001D, 0x0000001E,
    0x0000001F, 0x00000020, 0x00000021, 0x00000022, 0x00000023,
    0x0000002C, 0x00000036, 0x00000037, 0x00000038, 0x00000039,
    0x0000003A, 0x0000003B, 0x0000003C, 0x0000003D, 0x0000003E,
    0x0000003F, 0x00000040, 0x00000041, 0x00000042, 0x00000043,
    0x00000044, 0x00000045, 0x00000046, 0x00000047, 0x00000048,
    0x00000049, 0x0000004A, 0x00000058, 0x00000059, 0x0000005A,
};

extern "C" u32 const gRunningPlayerCollisionEntitySlots[] ALIGN(1) = {
    0x0000002C, 0x00000036, 0x00000037, 0x00000038, 0x00000039,
    0x0000003A, 0x0000003B, 0x0000003C, 0x0000003D, 0x0000003E,
    0x0000003F, 0x00000040, 0x00000041, 0x00000042, 0x00000043,
    0x00000044, 0x00000045, 0x0000004A, 0x00000058, 0x00000059,
    0x0000005A,
};

extern "C" u16 const gPlayerToolChargeAnimations[CHARGEABLE_TOOL_COUNT][TOOL_CHARGE_COUNT] ALIGN(1) = {
    {
        ANIMATION_PLAYER_SICKLE_PREPARE,
        ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_1,
        ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_2,
        ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_3,
        ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_4,
        ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_5,
        ANIMATION_PLAYER_SICKLE_CHARGE_STAGE_6,
    },
    {
        ANIMATION_PLAYER_AXE_PREPARE,
        ANIMATION_PLAYER_AXE_CHARGE_STAGE_1,
        ANIMATION_PLAYER_AXE_CHARGE_STAGE_2,
        ANIMATION_PLAYER_AXE_CHARGE_STAGE_3,
        ANIMATION_PLAYER_AXE_CHARGE_STAGE_4,
        ANIMATION_PLAYER_AXE_CHARGE_STAGE_5,
        ANIMATION_PLAYER_AXE_CHARGE_STAGE_6,
    },
    {
        ANIMATION_PLAYER_WATERING_CAN_PREPARE,
        ANIMATION_PLAYER_WATERING_CAN_CHARGE_STAGE_1,
        ANIMATION_PLAYER_WATERING_CAN_CHARGE_STAGE_2,
        ANIMATION_PLAYER_WATERING_CAN_CHARGE_STAGE_3,
        ANIMATION_PLAYER_WATERING_CAN_CHARGE_STAGE_4,
        ANIMATION_PLAYER_WATERING_CAN_CHARGE_STAGE_5,
        ANIMATION_PLAYER_WATERING_CAN_CHARGE_STAGE_6,
    },
    {
        ANIMATION_PLAYER_HOE_PREPARE,
        ANIMATION_PLAYER_HOE_CHARGE_STAGE_1,
        ANIMATION_PLAYER_HOE_CHARGE_STAGE_2,
        ANIMATION_PLAYER_HOE_CHARGE_STAGE_3,
        ANIMATION_PLAYER_HOE_CHARGE_STAGE_4,
        ANIMATION_PLAYER_HOE_CHARGE_STAGE_5,
        ANIMATION_PLAYER_HOE_CHARGE_STAGE_6,
    },
    {
        ANIMATION_PLAYER_HAMMER_PREPARE,
        ANIMATION_PLAYER_HAMMER_CHARGE_STAGE_1,
        ANIMATION_PLAYER_HAMMER_CHARGE_STAGE_2,
        ANIMATION_PLAYER_HAMMER_CHARGE_STAGE_3,
        ANIMATION_PLAYER_HAMMER_CHARGE_STAGE_4,
        ANIMATION_PLAYER_HAMMER_CHARGE_STAGE_5,
        ANIMATION_PLAYER_HAMMER_CHARGE_STAGE_6,
    },
    {
        ANIMATION_PLAYER_FISHING_ROD_CHARGE_STAGE_1,
        ANIMATION_PLAYER_FISHING_ROD_CHARGE_STAGE_2,
        ANIMATION_PLAYER_FISHING_ROD_CHARGE_STAGE_3,
        ANIMATION_PLAYER_FISHING_ROD_CHARGE_STAGE_4,
        ANIMATION_PLAYER_FISHING_ROD_CHARGE_STAGE_5,
        ANIMATION_PLAYER_FISHING_ROD_CHARGE_STAGE_6,
        ANIMATION_PLAYER_FISHING_ROD_CHARGE_STAGE_7,
    },
};

extern "C" PlayerToolActionParameters const gPlayerToolActionParameters[CHARGEABLE_TOOL_COUNT][TOOL_CHARGE_COUNT] ALIGN(1) = {
    {
        { ANIMATION_PLAYER_SICKLE_SWING, 0x006F, -2, -10, 0x00, 0x00 },
        { ANIMATION_PLAYER_SICKLE_SWING, 0x0070, -3, -15, 0x00, 0x00 },
        { ANIMATION_PLAYER_SICKLE_SWING, 0x0071, -5, -25, 0x00, 0x00 },
        { ANIMATION_PLAYER_SICKLE_FINAL_SWING, 0x0072, -7, -35, 0x00, 0x00 },
        { ANIMATION_PLAYER_SICKLE_CHARGED_SWING, 0x0073, -10, -50, 0x00, 0x00 },
        { ANIMATION_PLAYER_SICKLE_CHARGED_SWING, 0x0074, -20, -100, 0x00, 0x00 },
        { ANIMATION_PLAYER_SICKLE_CHARGED_SWING, 0x0075, -35, 0, 0x00, 0x00 },
    },
    {
        { ANIMATION_PLAYER_AXE_SWING, 0x0084, -2, -10, 0x00, 0x00 },
        { ANIMATION_PLAYER_AXE_SWING, 0x0085, -4, -20, 0x00, 0x00 },
        { ANIMATION_PLAYER_AXE_SWING, 0x0086, -5, -25, 0x00, 0x00 },
        { ANIMATION_PLAYER_AXE_CHARGED_SWING, 0x0087, -8, -40, 0x00, 0x00 },
        { ANIMATION_PLAYER_AXE_CHARGED_SWING, 0x0088, -10, -50, 0x00, 0x00 },
        { ANIMATION_PLAYER_AXE_CHARGED_SWING, 0x0089, -20, -100, 0x00, 0x00 },
        { ANIMATION_PLAYER_AXE_CHARGED_SWING, 0x008A, -10, 0, 0x00, 0x00 },
    },
    {
        { ANIMATION_PLAYER_WATERING_CAN_POUR, 0x008B, -2, -10, 0x00, 0x00 },
        { ANIMATION_PLAYER_WATERING_CAN_MAX_CHARGE_POUR, 0x008C, -4, -20, 0x00, 0x00 },
        { ANIMATION_PLAYER_WATERING_CAN_MAX_CHARGE_POUR, 0x008D, -6, -30, 0x00, 0x00 },
        { ANIMATION_PLAYER_WATERING_CAN_MAX_CHARGE_POUR, 0x008E, -8, -40, 0x00, 0x00 },
        { ANIMATION_PLAYER_WATERING_CAN_MAX_CHARGE_POUR, 0x008F, -10, -50, 0x00, 0x00 },
        { ANIMATION_PLAYER_WATERING_CAN_CHARGED_POUR, 0x0090, -20, -100, 0x00, 0x00 },
        { ANIMATION_PLAYER_WATERING_CAN_CHARGED_POUR, 0x0091, -30, 0, 0x00, 0x00 },
    },
    {
        { ANIMATION_PLAYER_HOE_SWING, 0x0076, -2, -10, 0x00, 0x00 },
        { ANIMATION_PLAYER_HOE_SWING, 0x0077, -3, -15, 0x00, 0x00 },
        { ANIMATION_PLAYER_HOE_SWING, 0x0078, -4, -20, 0x00, 0x00 },
        { ANIMATION_PLAYER_HOE_SWING, 0x0079, -5, -25, 0x00, 0x00 },
        { ANIMATION_PLAYER_HOE_SWING, 0x007A, -7, -35, 0x00, 0x00 },
        { ANIMATION_PLAYER_HOE_SWING, 0x007B, -10, -100, 0x00, 0x00 },
        { ANIMATION_PLAYER_HOE_SWING, 0x007C, -40, 0, 0x00, 0x00 },
    },
    {
        { ANIMATION_PLAYER_HAMMER_SWING, 0x007D, -2, -10, 0x00, 0x00 },
        { ANIMATION_PLAYER_HAMMER_SWING, 0x007E, -4, -20, 0x00, 0x00 },
        { ANIMATION_PLAYER_HAMMER_SWING, 0x007F, -5, -25, 0x00, 0x00 },
        { ANIMATION_PLAYER_HAMMER_CHARGED_SWING, 0x0080, -8, -40, 0x00, 0x00 },
        { ANIMATION_PLAYER_HAMMER_CHARGED_SWING, 0x0081, -10, -50, 0x00, 0x00 },
        { ANIMATION_PLAYER_HAMMER_CHARGED_SWING, 0x0082, -15, -100, 0x00, 0x00 },
        { ANIMATION_PLAYER_HAMMER_CHARGED_SWING, 0x0083, -20, 0, 0x00, 0x00 },
    },
    {
        { ANIMATION_PLAYER_FISHING_ROD_CAST, 0x0095, -2, -2, 0x00, 0x00 },
        { ANIMATION_PLAYER_FISHING_ROD_CAST, 0x0096, -2, -2, 0x00, 0x00 },
        { ANIMATION_PLAYER_FISHING_ROD_CAST, 0x0097, -2, -2, 0x00, 0x00 },
        { ANIMATION_PLAYER_FISHING_ROD_CAST, 0x0098, -2, -2, 0x00, 0x00 },
        { ANIMATION_PLAYER_FISHING_ROD_CAST, 0x0099, -2, -2, 0x00, 0x00 },
        { ANIMATION_PLAYER_FISHING_ROD_CAST, 0x009A, -2, -2, 0x00, 0x00 },
        { ANIMATION_PLAYER_FISHING_ROD_CAST, 0x009B, -2, -2, 0x00, 0x00 },
    },
};

extern "C" AnimalInteractionPredicate const gAnimalToolHitPredicate =
    &AnimalActor::CanBeHit;

extern "C" u8 const gPlayerToolEffectReachByChargeLevel[] ALIGN(1) = {
    0x01, 0x02, 0x03, 0x04, 0x06, 0x0C, 0x12,
};

extern "C" u8 const gPlayerFootstepIntervalsByMovementMode[] ALIGN(1) = {
    0x00, 0x18, 0x12, 0x00, 0x00,
};

extern "C" AnimalInteractionPredicate const gCowMiraclePotionPredicate =
    &AnimalActor::CanReceiveCowMiraclePotion;

extern "C" AnimalInteractionPredicate const gSheepMiraclePotionPredicate =
    &AnimalActor::CanReceiveSheepMiraclePotion;

extern "C" AnimalInteractionPredicate const gAnimalBrushPredicate =
    &AnimalActor::CanBeBrushed;

extern "C" AnimalInteractionPredicate const gAnimalMilkPredicate =
    &AnimalActor::CanBeMilked;

extern "C" AnimalInteractionPredicate const gAnimalShearPredicate =
    &AnimalActor::CanBeSheared;

extern "C" AnimalInteractionPredicate const gAnimalMedicinePredicate =
    &AnimalActor::IsSick;

extern "C" u8 const gWateringCanCapacityByTier[] ALIGN(1) = {
    30, 45, 60, 90, 150, 255, 255,
};

extern "C" u32 const gSpringMineCollectionProducts[] ALIGN(1) = {
    PRODUCT_BLACK_GRASS,
    PRODUCT_JUNK_ORE,
    PRODUCT_COPPER,
    PRODUCT_SILVER,
    PRODUCT_GOLD,
    PRODUCT_MYSTRILE,
    PRODUCT_ORICHALC,
    PRODUCT_ADAMANTITE,
    PRODUCT_MYTHIC_STONE,
};

extern "C" u32 const gLakeMineCollectionProducts[] ALIGN(1) = {
    PRODUCT_BLACK_GRASS,
    PRODUCT_JUNK_ORE,
    PRODUCT_PINK_DIAMOND,
    PRODUCT_ALEXANDRITE,
    PRODUCT_MOON_STONE,
    PRODUCT_SAND_ROSE,
    PRODUCT_DIAMOND,
    PRODUCT_EMERALD,
    PRODUCT_RUBY,
    PRODUCT_TOPAZ,
    PRODUCT_PERIDOT,
    PRODUCT_FLUORITE,
    PRODUCT_AGATE,
    PRODUCT_AMETHYST,
};

extern "C" i32 const gPlayerSpritePaletteKinds[] ALIGN(1) = {
    WORLD_PALETTE_PLAYER, WORLD_PALETTE_TOOL_ICON, WORLD_PALETTE_PLAYER_EFFECT,
};

extern "C" i32 const gFarmingTutorialPlayerSpritePaletteKinds[] ALIGN(1) = {
    WORLD_PALETTE_PLAYER, WORLD_PALETTE_TOOL_ICON, WORLD_PALETTE_PLAYER_EFFECT,
};

// Rank of each tile in the tool action spiral, centered at [7][7].
// Native lookup searches 225 bytes and decodes coordinates with stride 15.
extern "C" u8 const gPlayerToolSpiralRanks[][15] ALIGN(1) = {
    { 0xE0, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6 },
    { 0xDF, 0xA8, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F, 0x80, 0x81, 0x82, 0x83, 0x84, 0xB7 },
    { 0xDE, 0xA7, 0x78, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x85, 0xB8 },
    { 0xDD, 0xA6, 0x77, 0x50, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x5B, 0x86, 0xB9 },
    { 0xDC, 0xA5, 0x76, 0x4F, 0x30, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x39, 0x5C, 0x87, 0xBA },
    { 0xDB, 0xA4, 0x75, 0x4E, 0x2F, 0x18, 0x09, 0x0A, 0x0B, 0x0C, 0x1F, 0x3A, 0x5D, 0x88, 0xBB },
    { 0xDA, 0xA3, 0x74, 0x4D, 0x2E, 0x17, 0x08, 0x01, 0x02, 0x0D, 0x20, 0x3B, 0x5E, 0x89, 0xBC },
    { 0xD9, 0xA2, 0x73, 0x4C, 0x2D, 0x16, 0x07, 0x00, 0x03, 0x0E, 0x21, 0x3C, 0x5F, 0x8A, 0xBD },
    { 0xD8, 0xA1, 0x72, 0x4B, 0x2C, 0x15, 0x06, 0x05, 0x04, 0x0F, 0x22, 0x3D, 0x60, 0x8B, 0xBE },
    { 0xD7, 0xA0, 0x71, 0x4A, 0x2B, 0x14, 0x13, 0x12, 0x11, 0x10, 0x23, 0x3E, 0x61, 0x8C, 0xBF },
    { 0xD6, 0x9F, 0x70, 0x49, 0x2A, 0x29, 0x28, 0x27, 0x26, 0x25, 0x24, 0x3F, 0x62, 0x8D, 0xC0 },
    { 0xD5, 0x9E, 0x6F, 0x48, 0x47, 0x46, 0x45, 0x44, 0x43, 0x42, 0x41, 0x40, 0x63, 0x8E, 0xC1 },
    { 0xD4, 0x9D, 0x6E, 0x6D, 0x6C, 0x6B, 0x6A, 0x69, 0x68, 0x67, 0x66, 0x65, 0x64, 0x8F, 0xC2 },
    { 0xD3, 0x9C, 0x9B, 0x9A, 0x99, 0x98, 0x97, 0x96, 0x95, 0x94, 0x93, 0x92, 0x91, 0x90, 0xC3 },
    { 0xD2, 0xD1, 0xD0, 0xCF, 0xCE, 0xCD, 0xCC, 0xCB, 0xCA, 0xC9, 0xC8, 0xC7, 0xC6, 0xC5, 0xC4 },
};

// Native action-state values, independent of sprite-animation resource IDs.
static inline bool IsActionInRange(i32 state, i32 first, i32 last)
{
    if (state > last || state < first)
        return false;
    return true;
}

FieldPlotType GetCropForSeed(int tool_id)
{
    switch (tool_id) {
    case ITEM_TOOL_SEEDS_TURNIP: return FIELD_PLOT_TURNIP;
    case ITEM_TOOL_SEEDS_POTATO: return FIELD_PLOT_POTATO;
    case ITEM_TOOL_SEEDS_CUCUMBER: return FIELD_PLOT_CUCUMBER;
    case ITEM_TOOL_SEEDS_STRAWBERRY: return FIELD_PLOT_STRAWBERRY;
    case ITEM_TOOL_SEEDS_CABBAGE: return FIELD_PLOT_CABBAGE;
    case ITEM_TOOL_SEEDS_TOMATO: return FIELD_PLOT_TOMATO;
    case ITEM_TOOL_SEEDS_CORN: return FIELD_PLOT_CORN;
    case ITEM_TOOL_SEEDS_ONION: return FIELD_PLOT_ONION;
    case ITEM_TOOL_SEEDS_PUMPKIN: return FIELD_PLOT_PUMPKIN;
    case ITEM_TOOL_SEEDS_PINEAPPLE: return FIELD_PLOT_PINEAPPLE;
    case ITEM_TOOL_SEEDS_EGGPLANT: return FIELD_PLOT_EGGPLANT;
    case ITEM_TOOL_SEEDS_CARROT: return FIELD_PLOT_CARROT;
    case ITEM_TOOL_SEEDS_SWEET_POTATO: return FIELD_PLOT_SWEET_POTATO;
    case ITEM_TOOL_SEEDS_SPINACH: return FIELD_PLOT_SPINACH;
    case ITEM_TOOL_SEEDS_GREEN_PEPPER: return FIELD_PLOT_GREEN_PEPPER;
    case ITEM_TOOL_SEEDS_GRASS: return FIELD_PLOT_PASTURE_GRASS;
    case ITEM_TOOL_SEEDS_MOON_DROP: return FIELD_PLOT_MOON_DROP;
    case ITEM_TOOL_SEEDS_PINK_CAT: return FIELD_PLOT_PINK_CAT;
    case ITEM_TOOL_SEEDS_MAGIC:
    {
        // Preserve the original random arithmetic and byte-sized choice.
        u8 choice = rand() % 1000 / 10;
        if (choice <= 4)
            return FIELD_PLOT_RED_MAGIC_GRASS;
        return FIELD_PLOT_BLUE_MAGIC_GRASS;
    }
    case ITEM_TOOL_SEEDS_TOY_FLOWER: return FIELD_PLOT_TOY_FLOWER;
    default: return FIELD_PLOT_WEED;
    }
}

u32 AccumulateMaxWateringCanTier(u32 max_tier, Tool const & tool)
{
    u32 tier;
    switch (tool.GetId()) {
    case ITEM_TOOL_WATERING_CAN_IRON: tier = 0; break;
    case ITEM_TOOL_WATERING_CAN_COPPER: tier = 1; break;
    case ITEM_TOOL_WATERING_CAN_SILVER: tier = 2; break;
    case ITEM_TOOL_WATERING_CAN_GOLD: tier = 3; break;
    case ITEM_TOOL_WATERING_CAN_MYSTRILE: tier = 4; break;
    case ITEM_TOOL_WATERING_CAN_CURSED:
    case ITEM_TOOL_WATERING_CAN_BLESSED: tier = 5; break;
    case ITEM_TOOL_WATERING_CAN_MYTHIC: tier = 6; break;
    default: return max_tier;
    }
    if (tier > max_tier)
        max_tier = tier;
    return max_tier;
}

extern "C" Vec2 GetTerrainEscapeOffset(MapTerrainView const & map, Box const & box)
{
    bool probe_result = IsMapTerrainBoxBlocked(map, box);
    if (probe_result) {
        i32 const up = ~((box.y2 - 1) & (PLAYER_TERRAIN_TILE_PIXELS - 1));
        i32 const down = PLAYER_TERRAIN_TILE_PIXELS - (box.y1 & (PLAYER_TERRAIN_TILE_PIXELS - 1));
        i32 const left = ~((box.x2 - 1) & (PLAYER_TERRAIN_TILE_PIXELS - 1));
        i32 const right = PLAYER_TERRAIN_TILE_PIXELS - (box.x1 & (PLAYER_TERRAIN_TILE_PIXELS - 1));

        if (!IsMapTerrainBoxBlocked(map, box.Moved(0, up)))
            return Vec2(0, up);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(0, down)))
            return Vec2(0, down);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(left, 0)))
            return Vec2(left, 0);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(right, 0)))
            return Vec2(right, 0);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(left, up)))
            return Vec2(left, up);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(right, up)))
            return Vec2(right, up);
        if (!IsMapTerrainBoxBlocked(map, box.Moved(left, down)))
            return Vec2(left, down);
        probe_result = !IsMapTerrainBoxBlocked(map, box.Moved(right, down));
        if (probe_result)
            return Vec2(right, down);
    }
    // The original-box check or the last escape probe yielded zero.
    return Vec2(probe_result, probe_result);
}

extern "C" void PlayerActorConstructionHook(PlayerActor * self);

PlayerActor::PlayerActor(GameObject * world, GameStateSaveImage * save)
    : PlayerActorBase(world, save), save_image(save), farmer(&save->farmer),
      action_state(PLAYER_ACTION_IDLE), action_timer(0), movement_mode(PLAYER_MOVE_STILL), tool_action_kind(PLAYER_TOOL_ACTION_NONE),
      tool_charge_level(TOOL_CHARGE_IRON), tool_charge_count(0), tool_charge_frames(0), tool_action_animation(0),
      caught_fish(gText_NotAvailable), action_had_effect(0), whistle_targets(0), holding_tool(false),
      tool_icon_override(PLAYER_TOOL_ICON_NO_OVERRIDE), action_move_speed_q16(0), held_graphic(),
      show_held_graphic(1), empty_handed_idle_frames(0), presented_item_kind(HELD_ITEM_KIND_NONE),
      presented_item_id(-1), presented_item_wrapped(false), interacting_animal_index(0),
      selected_animal_entity_id(WORLD_ENTITY_SLOT_COUNT), animal_push_timeout(0), animal_push_duration(0),
      action_active(0), can_open_menu(0),
      update_suspended(false), condition_action(0), footstep_frames(0), item_landing_input_delay(0),
      use_outfit_palette(1)
{
    PlayerActorConstructionHook(this);
    SetAnimIfChanged(static_cast<u16>(SelectActionAnimation()));
}

PlayerActor::~PlayerActor()
{
    SetFarmerLocation(*farmer, GetLocation());

    HeldItem const & held = farmer->held_item;
    if (!IsHeldItemEmpty(&held)) {
        switch (held.GetKind()) {
        case HELD_ITEM_KIND_FOOD:
        case HELD_ITEM_KIND_ACTOR_GRAPHIC:
            break;
        case HELD_ITEM_KIND_ARTICLE:
            if (held.GetArticle().GetId() == ITEM_ARTICLE_BALL)
                save_image->ball_location = AEntity::GetLocation();
            break;
        case HELD_ITEM_KIND_DOG:
            save_image->dog.SetLocation(GetLocation());
            break;
        case HELD_ITEM_KIND_CHICKEN: {
            Chicken * chicken = save_image->farm.coop.GetChicken(GetHeldChickenSlot(&held));
            if (chicken != nullptr)
                chicken->SetLocation(GetLocation());
            break;
        }
        case HELD_ITEM_KIND_BASKET:
            save_image->shipping_basket.SetLocation(AEntity::GetLocation());
            break;
        }
    }
}

EntityVisualController * PlayerActor::CreateVisualController()
{
    u32 priority = 2;
    if (location_map == MAP_MINERAL_CLINIC_1F) {
        u32 collapse_state = save_image->event_state.player_collapse_recovery_event_state;
        if (collapse_state == EVENT_LIFECYCLE_IN_PROGRESS)
            priority = 1;
    }
    SetObjPriority(priority);
    return new PlayerSpriteController(this);
}

void PlayerActor::RefreshVisualController()
{
    AEntity::RefreshVisualController();
    RefreshHeldItemGraphic();
}

Box PlayerActor::GetBox() const
{
    if (IsRidingHorse())
    {
        Box bounds(-7, -9, 7, 5, x_q16 >> 16, y_q16 >> 16);
        return bounds;
    }
    else
    {
        Box bounds = AActorEntity::GetBox();
        return bounds;
    }
}

void PlayerActor::SuspendNormalUpdates()
{
    normal_update_suspended = true;
    StopActorSpriteEffect(*this);
}

void PlayerActor::ResumeNormalUpdates()
{
    normal_update_suspended = false;
    StopActorSpriteEffect(*this);
}

void PlayerActor::ResetToIdle()
{
    action_state = PLAYER_ACTION_IDLE;
    movement_mode = PLAYER_MOVE_STILL;
    empty_handed_idle_frames = 0;
}

void PlayerActor::EnterHotSpringBathingState()
{
    action_state = PLAYER_ACTION_HOT_SPRING;
    action_timer = 0xFF;
}

void PlayerActor::ExitHotSpringBathingState()
{
    action_state = PLAYER_ACTION_IDLE;
}

bool PlayerActor::IsClockPausedByAction()
{
    if (!IsNormalUpdateSuspended())
        return IsActionInRange(action_state, PLAYER_ACTION_STAMINA_HALF, PLAYER_ACTION_FATIGUE_MAX);
    return false;
}

static inline void MoveTerrainProbeBoxX(Box & box, i32 step)
{
    box.x1 += step;
    box.x2 += step;
}

static inline void MoveTerrainProbeBoxY(Box & box, i32 step)
{
    box.y1 += step;
    box.y2 += step;
}

extern "C" void UpdatePlayerMovementAndCollision(PlayerActor * player);

struct PlayerStepCorners {
    u32 count;
    u8 storage[PLAYER_STEP_CORNER_COUNT * sizeof(Vec2)] ALIGN(__alignof__(Vec2));

    Vec2 * Begin()
    {
        return reinterpret_cast<Vec2 *>(storage);
    }

    Vec2 * End()
    {
        return reinterpret_cast<Vec2 *>(storage + count * sizeof(Vec2));
    }

    void Append(Vec2 const & corner)
    {
        if (count < PLAYER_STEP_CORNER_COUNT) {
            Vec2 * slot = End();
            std::construct(slot, corner);
            ++count;
        }
    }
};

struct PlayerUpdateFrame {
    PlayerStepCorners corners;
    MapTerrainView terrain_result;
    Box returned_box;
    Box bounds;
    u8 corner_inputs[PLAYER_STEP_CORNER_COUNT * 2][sizeof(Vec2)] ALIGN(__alignof__(Vec2));
    GameSceneScriptRequest request;

    explicit PlayerUpdateFrame(PlayerActor const & player)
        : returned_box(player.GetBox()), bounds(returned_box) {}
};

static inline Vec2 * ConstructPlayerStepCorner(void * storage, i32 x, i32 y)
{
    return new (storage) Vec2(x, y);
}

void PlayerActor::Update(EntityUpdateContext const & context)
{
    UpdateAction(context.input, context.minute_advanced);
    UpdatePlayerMovementAndCollision(this);

    u32 animation = static_cast<u16>(SelectActionAnimation());
    if (anim_id != animation)
        SetAnim(animation);
    if (animation_countdown)
        animation_countdown--;
    else
        animation_countdown = animation_reload;
    if (visual_controller.Get())
        visual_controller.Get()->Update();

    if ((x_speed_q16 || y_speed_q16) && action_state != PLAYER_ACTION_BACK_OUT_OF_BLOCKED_TILE) {
        PlayerUpdateFrame frame(*this);
        Box const & bounds = frame.bounds;
        frame.corners.count = 0;
        switch (facing) {
        case FACING_DOWN:
            frame.corners.Append(*ConstructPlayerStepCorner(
                frame.corner_inputs[0], bounds.x1, bounds.y2 - 1));
            frame.corners.Append(*ConstructPlayerStepCorner(
                frame.corner_inputs[1], bounds.x2 - 1, bounds.y2 - 1));
            break;
        case FACING_UP:
            frame.corners.Append(*ConstructPlayerStepCorner(
                frame.corner_inputs[2], bounds.x1, bounds.y1));
            frame.corners.Append(*ConstructPlayerStepCorner(
                frame.corner_inputs[3], bounds.x2 - 1, bounds.y1));
            break;
        case FACING_LEFT:
            frame.corners.Append(*ConstructPlayerStepCorner(
                frame.corner_inputs[4], bounds.x1, bounds.y1));
            frame.corners.Append(*ConstructPlayerStepCorner(
                frame.corner_inputs[5], bounds.x1, bounds.y2 - 1));
            break;
        case FACING_RIGHT:
            frame.corners.Append(*ConstructPlayerStepCorner(
                frame.corner_inputs[6], bounds.x2 - 1, bounds.y1));
            frame.corners.Append(*ConstructPlayerStepCorner(
                frame.corner_inputs[7], bounds.x2 - 1, bounds.y2 - 1));
            break;
        }

        GameObject * world;
        {
            u32 map_id = location_map;
            // Keep the world address separate from the terrain result slot.
            do {
                world = GetGameWorld(*this);
            } while (0);
            new (&frame.terrain_result) MapTerrainView(world->GetMapTerrain(map_id));
        }

        MapTerrainView const & terrain = frame.terrain_result;
        u32 corner_index = 0;
        FieldRenderTileAttributes const * attributes;
        u32 width;
        Vec2 * corner;
        if (corner_index < frame.corners.count) {
            attributes = terrain.attributes;
            width = terrain.width;
            corner = frame.corners.Begin();
        }
        while (corner_index < frame.corners.count) {
            i32 x = corner->x >> 3;
            i32 y = corner->y >> 3;
            FieldRenderTileAttributes const * tile;
            if (attributes && static_cast<u32>(x) <= width &&
                static_cast<u32>(y) <= terrain.height) {
                u8 const * indices = terrain.indices;
                u32 offset = y * width + x;
                if (indices)
                    offset = indices[offset];
                // Keep the selected tile in the original Thumb register.
                THUMB_REGISTER_SCOPE(2, tile = attributes + offset);
            } else {
                tile = nullptr;
            }
            if (tile && (tile->bits & FieldRenderTileAttributes::STEP_SCRIPT_MASK)) {
                {
                    world->QueueScript(frame.request.Assign(tile->fields.step_script_id, 0), SCRIPT_PRIORITY_HIGH);
                }
                break;
            }
            corner++;
            corner_index++;
        }
        Vec2 * end = frame.corners.End();
        Vec2 * begin = frame.corners.Begin();
        destroy_ptrs(begin, end);
    }

    if (context.minute_advanced) {
        ToolStack const & held_tool = save_image->farmer.held_tool;
        if (!held_tool.IsEmpty()) {
            Tool const goddess = held_tool.GetTool();
            if (goddess.GetId() == ITEM_TOOL_GEM_GODDESS)
                ChangeStaminaAndFatigue(1, 0);
        }
        if (!held_tool.IsEmpty()) {
            Tool const kappa = held_tool.GetTool();
            if (kappa.GetId() == ITEM_TOOL_GEM_KAPPA
                && AdvanceKappaGemRecoveryTimer(save_image->farmer))
                ChangeStaminaAndFatigue(0, -1);
        }
    }
}

void PlayerActor::UpdateWhileSuspended(EntityUpdateContext const & context)
{
    can_open_menu = 0;
    if (!update_suspended) {
        if (action_active) {
            UpdateAction(nullptr, false);
            u16 animation = static_cast<u16>(SelectActionAnimation());
            if (anim_id != animation)
                SetAnim(animation);
        }
        AActorEntity::UpdateWhileSuspended(context);
    }
}

bool PlayerActor::ChangeStaminaAndFatigue(i32 stamina_delta, i32 fatigue_delta)
{
    if (save_image->scripted_npc_control != 0)
        return false;
    PlayerSpriteController * visual = static_cast<PlayerSpriteController *>(visual_controller.Get());
    if (visual != nullptr)
        visual->palette_refresh_requested = 1;
    u32 stamina_before = GetFarmerStamina(*farmer);
    u32 maximum_stamina = GetFarmerMaxStamina(*farmer);
    AdjustFarmerStamina(*farmer, stamina_delta);
    u32 stamina = GetFarmerStamina(*farmer);
    u32 fatigue_before = GetFarmerFatigue(*farmer);
    AdjustFarmerFatigue(*farmer, fatigue_delta);
    u32 fatigue = GetFarmerFatigue(*farmer);
    if (stamina_delta > 0 || fatigue_delta < 0) {
        switch (condition_action) {
        case PLAYER_ACTION_STAMINA_HALF:
            if (stamina > maximum_stamina / 2)
                condition_action = 0;
            break;
        case PLAYER_ACTION_STAMINA_FIFTH:
            if (stamina > maximum_stamina / 5)
                condition_action = 0;
            break;
        case PLAYER_ACTION_STAMINA_TWENTIETH:
            if (stamina > maximum_stamina / 20)
                condition_action = 0;
            break;
        case PLAYER_ACTION_STAMINA_EMPTY:
            if (stamina != 0)
                condition_action = 0;
            break;
        case PLAYER_ACTION_FATIGUE_HALF:
            if (fatigue <= 49)
                condition_action = 0;
            break;
        case PLAYER_ACTION_FATIGUE_HIGH:
            if (fatigue <= 79)
                condition_action = 0;
            break;
        case PLAYER_ACTION_FATIGUE_MAX:
            if (fatigue != 100)
                condition_action = 0;
            break;
        }
    }
    if (fatigue_before != 100 && fatigue == 100) {
        condition_action = PLAYER_ACTION_FATIGUE_MAX;
        return true;
    }
    if (fatigue_before <= 79 && fatigue > 79)
        condition_action = PLAYER_ACTION_FATIGUE_HIGH;
    else if (fatigue_before <= 49 && fatigue > 49)
        condition_action = PLAYER_ACTION_FATIGUE_HALF;
    else if (stamina_before != 0 && stamina == 0)
        condition_action = PLAYER_ACTION_STAMINA_EMPTY;
    else if (stamina_before > maximum_stamina / 20 && stamina <= maximum_stamina / 20)
        condition_action = PLAYER_ACTION_STAMINA_TWENTIETH;
    else if (stamina_before > maximum_stamina / 5 && stamina <= maximum_stamina / 5)
        condition_action = PLAYER_ACTION_STAMINA_FIFTH;
    else if (stamina_before > maximum_stamina / 2 && stamina <= maximum_stamina / 2)
        condition_action = PLAYER_ACTION_STAMINA_HALF;
    return false;
}

u32 PlayerActor::FindUnblockedTerrainStepX(MapTerrainView const & map, Box const & bounds,
    i32 step, u32 max_steps)
{
    Box moved = bounds;
    u32 count;
    for (count = 1; count <= max_steps; ++count) {
        MoveTerrainProbeBoxX(moved, step);
        if (!IsMapTerrainBoxBlocked(map, moved))
            break;
    }
    return count;
}

u32 PlayerActor::FindUnblockedTerrainStepY(MapTerrainView const & map, Box const & bounds,
    i32 step, u32 max_steps)
{
    Box moved = bounds;
    u32 count;
    for (count = 1; count <= max_steps; ++count) {
        MoveTerrainProbeBoxY(moved, step);
        if (!IsMapTerrainBoxBlocked(map, moved))
            break;
    }
    return count;
}

extern "C" bool CanPlayerLeapFromFarmField(PlayerActor const *,
    MapTerrainView const & terrain, i32 direction, Box const & bounds)
{
    Box field(272, 176, Farm::FIELD_WIDTH * 16, Farm::FIELD_HEIGHT * 16, 1);
    if (field.Overlaps(bounds)) {
        switch (direction) {
        case FACING_DOWN:
            if (!IsMapTerrainBoxBlocked(terrain, bounds.Moved(0, bounds.y2 - bounds.y1 + 16)))
                return true;
            break;
        case FACING_UP:
            if (!IsMapTerrainBoxBlocked(terrain, bounds.Moved(0, -(bounds.y2 - bounds.y1 + 16))))
                return true;
            break;
        case FACING_LEFT:
            if (!IsMapTerrainBoxBlocked(terrain, bounds.Moved(-(bounds.x2 - bounds.x1 + 16), 0)))
                return true;
            break;
        case FACING_RIGHT:
            if (!IsMapTerrainBoxBlocked(terrain, bounds.Moved(bounds.x2 - bounds.x1 + 16, 0)))
                return true;
            break;
        }
    }
    return false;
}

static inline void SetTerrainSlideBox(i32 x1, i32 y1, i32 x2, i32 y2,
    i32 dx, i32 dy, Box & result)
{
    result.x1 = dx + x1;
    result.y1 = dy + y1;
    result.x2 = dx + x2;
    result.y2 = dy + y2;
}

extern "C" void ResolvePlayerTerrainMovement(PlayerActor * player, i32 direction, i32 distance)
{
    i32 clipped;
    // Keep the probe boxes in the original Thumb stack order.
    Box leading_probe;
    Box upper_probe;
    Box left_probe;
    Box right_probe;
    Box lower_probe;
    Box * probe;

    u32 remaining = distance;
    i32 map_id = player->location_map;
    MapTerrainView terrain = GetGameWorld(*player)->GetMapTerrain(map_id);
    // Retain the terrain result address across the four clip paths.
    MapTerrainView const * map = &terrain;
    i32 x = player->GetQ16X() >> 16;
    i32 y = player->GetQ16Y() >> 16;
    Box bounds = player->GetBox();
    switch (direction) {
    case FACING_DOWN:
        clipped = remaining;
        ClipMapTerrainMovement(*map, bounds, &clipped, nullptr, nullptr, nullptr);
        if (clipped != 0) {
            i32 delta = clipped;
            y += delta;
            bounds.y1 += delta;
            bounds.y2 += delta;
            i32 advanced = clipped;
            if (advanced < 0)
                advanced = -advanced;
            remaining -= advanced;
        }
        break;
    case FACING_UP:
        clipped = -remaining;
        ClipMapTerrainMovement(*map, bounds, nullptr, &clipped, nullptr, nullptr);
        if (clipped != 0) {
            i32 delta = clipped;
            y += delta;
            bounds.y1 += delta;
            bounds.y2 += delta;
            i32 advanced = clipped;
            if (advanced < 0)
                advanced = -advanced;
            remaining -= advanced;
        }
        break;
    case FACING_LEFT:
        clipped = -remaining;
        ClipMapTerrainMovement(*map, bounds, nullptr, nullptr, &clipped, nullptr);
        if (clipped != 0) {
            i32 delta = clipped;
            x += delta;
            bounds.x1 += delta;
            bounds.x2 += delta;
            i32 advanced = clipped;
            if (advanced < 0)
                advanced = -advanced;
            remaining -= advanced;
        }
        break;
    case FACING_RIGHT:
        clipped = remaining;
        ClipMapTerrainMovement(*map, bounds, nullptr, nullptr, nullptr, &clipped);
        if (clipped != 0) {
            i32 delta = clipped;
            x += delta;
            bounds.x1 += delta;
            bounds.x2 += delta;
            i32 advanced = clipped;
            if (advanced < 0)
                advanced = -advanced;
            remaining -= advanced;
        }
        break;
    default:
        return;
    }
    // Probe perpendicular to the intended direction only if clipping left some movement.
    if (remaining != 0) {
        i32 slide_direction = direction;
        u32 slide_distance = 0;
        leading_probe = bounds;

        switch (slide_direction) {
        case FACING_DOWN:
            probe = &leading_probe;
            ++probe->y1;
            ++probe->y2;
            break;
        case FACING_UP:
            probe = &leading_probe;
            --probe->y1;
            --probe->y2;
            break;
        case FACING_LEFT:
            MoveTerrainProbeBoxX(leading_probe, -1);
            break;
        case FACING_RIGHT:
            probe = &leading_probe;
            ++probe->x1;
            ++probe->x2;
            break;
        }
        // Keep the low-byte collision result test used by the original Thumb code.
        switch (direction) {
        case FACING_DOWN:
        case FACING_UP: {
            u32 across_left = player->FindUnblockedTerrainStepX(*map, leading_probe, -1, PLAYER_SLIDE_PROBE_PIXELS);
            slide_distance = across_left;
            if (across_left <= PLAYER_SLIDE_PROBE_PIXELS) {
                i32 left_offset = -static_cast<i32>(across_left);
                // Keep the collision-box source and offsets in the original registers.
                THUMB_REGISTER_SCOPE(2, {
                    Box const & source = bounds;
                    SetTerrainSlideBox(source.x1, source.y1, source.x2, source.y2,
                        left_offset, 0, left_probe);
                });
                if ((IsMapTerrainBoxBlocked(*map, left_probe) ^ 1) << 24) {
                    slide_direction = FACING_LEFT;
                    break;
                }
            }
            u32 across_right = player->FindUnblockedTerrainStepX(*map, leading_probe, 1, PLAYER_SLIDE_PROBE_PIXELS);
            slide_distance = across_right;
            if (across_right <= PLAYER_SLIDE_PROBE_PIXELS) {
                Box const & source = bounds;
                SetTerrainSlideBox(source.x1, source.y1, source.x2, source.y2,
                    slide_distance, 0, right_probe);
                if ((IsMapTerrainBoxBlocked(*map, right_probe) ^ 1) << 24)
                    slide_direction = FACING_RIGHT;
            }
            break;
        }
        case FACING_LEFT:
        case FACING_RIGHT: {
            u32 across_up = player->FindUnblockedTerrainStepY(*map, leading_probe, -1, PLAYER_SLIDE_PROBE_PIXELS);
            slide_distance = across_up;
            if (across_up <= PLAYER_SLIDE_PROBE_PIXELS) {
                i32 up_offset = -static_cast<i32>(across_up);
                Box const & source = bounds;
                SetTerrainSlideBox(source.x1, source.y1, source.x2, source.y2,
                    0, up_offset, upper_probe);
                if ((IsMapTerrainBoxBlocked(*map, upper_probe) ^ 1) << 24) {
                    slide_direction = FACING_UP;
                    break;
                }
            }
            u32 across_down = player->FindUnblockedTerrainStepY(*map, leading_probe, 1, PLAYER_SLIDE_PROBE_PIXELS);
            slide_distance = across_down;
            if (across_down <= PLAYER_SLIDE_PROBE_PIXELS) {
                Box const & source = bounds;
                SetTerrainSlideBox(source.x1, source.y1, source.x2, source.y2,
                    0, slide_distance, lower_probe);
                if ((IsMapTerrainBoxBlocked(*map, lower_probe) ^ 1) << 24)
                    slide_direction = FACING_DOWN;
            }
            break;
        }
        }
        if ((slide_direction == direction || slide_distance > PLAYER_MAX_SLIDE_BEFORE_JUMP) &&
            map_id == MAP_FARM && player->movement_mode == PLAYER_MOVE_RUN &&
            CanPlayerLeapFromFarmField(player, *map, direction, bounds)) {
            GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(
                AUDIO_SFX_ENTER_HOT_SPRING);
            i32 jump_distance = 0;
            i32 landing = 0;
            switch (direction) {
            case FACING_DOWN:
                jump_distance = bounds.y2 - bounds.y1 + 16;
                landing = y + jump_distance;
                break;
            case FACING_UP:
                jump_distance = -(bounds.y2 - bounds.y1 + 16);
                landing = y + jump_distance;
                break;
            case FACING_LEFT:
                jump_distance = -(bounds.x2 - bounds.x1 + 16);
                landing = x + jump_distance;
                break;
            case FACING_RIGHT:
                jump_distance = bounds.x2 - bounds.x1 + 16;
                landing = x + jump_distance;
                break;
            }
            u8 action = player->action_state;
            if (action == PLAYER_ACTION_IDLE) {
                player->action_state = PLAYER_ACTION_JUMP;
                player->action_move_speed_q16 = jump_distance * (0x10000 / PLAYER_JUMP_FRAMES);
                player->field_jump_landing_pixel = landing;
            } else if (action == PLAYER_ACTION_RIDE_HORSE) {
                player->action_state = PLAYER_ACTION_JUMP_ON_HORSE;
                player->action_move_speed_q16 = (jump_distance * 0x10000) / PLAYER_HORSE_JUMP_FRAMES;
                player->field_jump_landing_pixel = landing;
            }
        } else if (slide_direction != direction) {
            u32 side_step = std::min(slide_distance, remaining);
            switch (slide_direction) {
            case FACING_DOWN:
                y += side_step;
                break;
            case FACING_UP:
                y -= side_step;
                break;
            case FACING_LEFT:
                x -= side_step;
                break;
            case FACING_RIGHT:
                x += side_step;
                break;
            }
        }
    }
    player->x_q16 = static_cast<u32>(x) << 16;
    player->y_q16 = static_cast<u32>(y) << 16;
}

void PlayerActor::CycleRucksackWhileHolding(bool front)
{
    u32 cycles;
    if (!front)
        cycles = CycleFarmerItemBackward(*farmer);
    else
        cycles = CycleFarmerItemForward(*farmer);
    if (cycles != 0) {
        action_state = PLAYER_ACTION_CYCLE_PUT_AWAY;
        HideHeldGraphic();
        GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_RUCKSACK_ITEM_TRANSFER);
    }
}

void PlayerActor::CycleRucksackWhileEmptyHanded(bool front)
{
    u32 cycles;
    if (!front)
        cycles = CycleFarmerItemBackward(*farmer);
    else
        cycles = CycleFarmerItemForward(*farmer);
    if (cycles != 0) {
        RefreshHeldItemGraphic();
        action_state = PLAYER_ACTION_CYCLE_TAKE_OUT;
        GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_RUCKSACK_ITEM_TRANSFER);
    }
}

void PlayerActor::StoreHeldItemInRucksack()
{
    RucksackItem item = MakeRucksackItemFromHeldItem(&farmer->held_item);
    if (!item.IsEmpty()) {
        u32 slot = farmer->rucksack.GetFirstFreeItemSlot();
        if (slot != static_cast<u32>(-1)) {
            farmer->rucksack.GetItemAt(slot) = item;
            ::ClearHeldItem(&farmer->held_item);
            action_state = PLAYER_ACTION_STORE_ITEM;
            HideHeldGraphic();
            GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_RUCKSACK_ITEM_TRANSFER);
        } else {
            action_state = PLAYER_ACTION_RUCKSACK;
        }
    } else {
        action_state = PLAYER_ACTION_IDLE;
    }
}

bool PlayerActor::IsSelectedToolCursed() const
{
    ToolStack const & selected = farmer->held_tool;
    if (!selected.IsEmpty()) {
        Tool tool = farmer->GetUpgradedTool(selected.GetTool());
        switch (tool.GetId()) {
        case ITEM_TOOL_SICKLE_CURSED:
        case ITEM_TOOL_HOE_CURSED:
        case ITEM_TOOL_AXE_CURSED:
        case ITEM_TOOL_HAMMER_CURSED:
        case ITEM_TOOL_WATERING_CAN_CURSED:
        case ITEM_TOOL_FISHING_ROD_CURSED:
            return true;
        }
    }
    return false;
}

void PlayerActor::CycleSelectedTool(bool front)
{
    if (IsSelectedToolCursed()) {
        GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_ERROR);
        action_state = PLAYER_ACTION_IDLE;
    } else {
        u32 cycles;
        if (!front)
            cycles = CycleFarmerToolBackward(*farmer);
        else
            cycles = CycleFarmerToolForward(*farmer);
        if (cycles != 0) {
            action_state = PLAYER_ACTION_SHOW_SELECTED_TOOL;
            action_timer = 20;
            ShowSelectedToolGraphic();
            GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_STAR_SPARKLE);
        }
    }
}

bool PlayerActor::IsOnOverworld() const
{
    i32 map = GetMap();
    if (map <= static_cast<i32>(MAP_MOTHERS_HILL_SUMMIT))
        return true;
    return false;
}

u32 PlayerActor::GetToolFatiguePenalty() const
{
    u32 penalty = 0;
    if (IsOnOverworld()) {
        u32 weather = save_image->clock.weather_today;
        if (weather == WEATHER_RAIN || weather == WEATHER_SNOW)
            penalty = 1;
    }
    GameTime time = save_image->clock.calendar.time;
    if (time.clock_hour > 21)
        ++penalty;
    if (time.clock_hour <= 5)
        penalty += 2;
    if (GetFarmerStamina(*farmer) == 0)
        penalty += 2;
    if (IsSelectedToolCursed())
        penalty += 10;
    return penalty;
}

extern "C" bool GivePlayerTool(PlayerActor *, Tool const &);
extern "C" void GivePlayerMoney(PlayerActor *, u32 amount);

extern "C" void GivePlayerMineItem(PlayerActor * player, u32 item_code)
{
    switch (item_code) {
    case MINE_ITEM_NONE:
    case MINE_ITEM_DOWN_LADDER:
    default:
        player->action_state = PLAYER_ACTION_IDLE;
        break;
    case MINE_ITEM_POWER_BERRY:
        player->ObtainPowerBerry();
        break;
    case MINE_ITEM_SICKLE_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_SICKLE_CURSED));
        break;
    case MINE_ITEM_HOE_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_HOE_CURSED));
        break;
    case MINE_ITEM_AXE_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_AXE_CURSED));
        break;
    case MINE_ITEM_HAMMER_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_HAMMER_CURSED));
        break;
    case MINE_ITEM_WATERING_CAN_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_WATERING_CAN_CURSED));
        break;
    case MINE_ITEM_FISHING_ROD_CURSED:
        GivePlayerTool(player, Tool(ITEM_TOOL_FISHING_ROD_CURSED));
        break;
    case MINE_ITEM_TELEPORT_STONE:
        GivePlayerTool(player, Tool(ITEM_TOOL_TELEPORT_STONE));
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_ITEM_OBTAINED);
        break;
    case MINE_ITEM_MONEY:
        GivePlayerMoney(player, rand() % 16 + 5);
        break;
    case MINE_ITEM_BLACK_GRASS:
        player->SetHeldItem(RucksackItem(Food(ITEM_FOOD_BLACK_GRASS)), false);
        break;
    case MINE_ITEM_JUNK_ORE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_JUNK_ORE)), false);
        break;
    case MINE_ITEM_COPPER:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_COPPER)), false);
        break;
    case MINE_ITEM_SILVER:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_SILVER)), false);
        break;
    case MINE_ITEM_GOLD:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_GOLD)), false);
        break;
    case MINE_ITEM_MYSTRILE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_MYSTRILE)), false);
        break;
    case MINE_ITEM_ORICHALC:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_ORICHALC)), false);
        break;
    case MINE_ITEM_ADAMANTITE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_ADAMANTITE)), false);
        break;
    case MINE_ITEM_MOON_STONE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_MOON_STONE)), false);
        break;
    case MINE_ITEM_SAND_ROSE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_SAND_ROSE)), false);
        break;
    case MINE_ITEM_PINK_DIAMOND:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_PINK_DIAMOND)), false);
        break;
    case MINE_ITEM_ALEXANDRITE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_ALEXANDRITE)), false);
        break;
    case MINE_ITEM_MYTHIC_STONE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_MYTHIC_STONE)), false);
        break;
    case MINE_ITEM_DIAMOND:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_DIAMOND)), false);
        break;
    case MINE_ITEM_EMERALD:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_EMERALD)), false);
        break;
    case MINE_ITEM_RUBY:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_RUBY)), false);
        break;
    case MINE_ITEM_TOPAZ:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_TOPAZ)), false);
        break;
    case MINE_ITEM_PERIDOT:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_PERIDOT)), false);
        break;
    case MINE_ITEM_FLUORITE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_FLUORITE)), false);
        break;
    case MINE_ITEM_AGATE:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_AGATE)), false);
        break;
    case MINE_ITEM_AMETHYST:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_AMETHYST)), false);
        break;
    case MINE_ITEM_HARVEST_GODDESS_JEWEL:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_HARVEST_GODDESS_JEWEL)), false);
        break;
    case MINE_ITEM_KAPPA_JEWEL:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_KAPPA_JEWEL)), false);
        break;
    case MINE_ITEM_LITHOGRAPH:
        player->SetHeldItem(RucksackItem(Article(ITEM_ARTICLE_LITHOGRAPH)), false);
        break;
    }
}

void PlayerActor::PickUpDog()
{
    SetHeldDog(&farmer->held_item);
    RefreshHeldItemGraphic();
    action_state = PLAYER_ACTION_PICK_UP;
    switch (facing) {
    case FACING_LEFT:
        held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_PICK_UP_ITEM);
}

void PlayerActor::PickUpChicken(u8 slot)
{
    SetHeldChickenSlot(&farmer->held_item, slot);
    RefreshHeldItemGraphic();
    action_state = PLAYER_ACTION_PICK_UP;
    switch (facing) {
    case FACING_LEFT:
        held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_PICK_UP_ITEM);
}

void PlayerActor::PickUpBasket()
{
    SetHeldBasket(&farmer->held_item);
    RefreshHeldItemGraphic();
    action_state = PLAYER_ACTION_PICK_UP;
    switch (facing) {
    case FACING_LEFT:
        held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_PICK_UP_ITEM);
}

void PlayerActor::PickUpActorGraphic(u16 graphic_index)
{
    SetHeldActorGraphicIndex(&farmer->held_item, graphic_index);
    RefreshHeldItemGraphic();
    action_state = PLAYER_ACTION_PICK_UP;
    switch (facing) {
    case FACING_LEFT:
        held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_PICK_UP_ITEM);
}

void PlayerActor::PickUpRucksackItem(RucksackItem const & item, bool wrapped)
{
    Product product;
    switch (item.GetKind()) {
    case RucksackItem::KIND_FOOD:
        product = Product(item.GetFood());
        break;
    case RucksackItem::KIND_ARTICLE:
        product = Product(item.GetArticle());
        break;
    }
    ShippingBin & shipping = save_image->farm.shipping_bin;
    if (product.GetPrice() && !shipping.IsDisplayEnabled(product.GetId()))
        shipping.ForceEnableDisplay(product.GetId());
    SetHeldItemFromRucksack(&farmer->held_item, item);
    if (wrapped)
        TryWrapHeldItem(&farmer->held_item);
    RefreshHeldItemGraphic();
    action_state = PLAYER_ACTION_PICK_UP;
    switch (facing) {
    case FACING_LEFT:
        held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_PICK_UP_ITEM);
}

Product PlayerActor::GetHeldProduct() const
{
    HeldItem const & held = save_image->farmer.held_item;
    if (!IsHeldItemEmpty(&held) && !IsHeldItemWrapped(&held)) {
        switch (held.GetKind()) {
        case HELD_ITEM_KIND_FOOD:
            return Product(GetHeldFood(&held));
        case HELD_ITEM_KIND_ARTICLE:
            return Product(held.GetArticle());
        }
    }
    return Product();
}

static inline u32 SelectPlayerActionAnimation(PlayerActor & player)
{
    // Animation indices are group bases; actor facing is applied separately.
    u32 result = ANIMATION_PLAYER_IDLE_EMPTY_HANDED;
    player.tool_icon_override = PLAYER_TOOL_ICON_NO_OVERRIDE;
    switch (player.action_state) {
    case PLAYER_ACTION_IDLE:
        if (!IsHeldItemEmpty(&player.farmer->held_item)) {
            switch (player.movement_mode) {
            case PLAYER_MOVE_STILL:
                result = ANIMATION_PLAYER_IDLE_HOLDING_ITEM;
                break;
            case PLAYER_MOVE_WALK:
                result = ANIMATION_PLAYER_WALK_HOLDING_ITEM;
                break;
            case PLAYER_MOVE_RUN:
                result = ANIMATION_PLAYER_RUN_HOLDING_ITEM;
                break;
            }
        } else {
            switch (player.movement_mode) {
            case PLAYER_MOVE_STILL:
                result = ANIMATION_PLAYER_IDLE_EMPTY_HANDED;
                break;
            case PLAYER_MOVE_WALK: {
                u8 pushing = player.animal_push_timeout;
                i32 movement_animation = ANIMATION_PLAYER_MOVE_ANIMAL;
                if (!pushing)
                    movement_animation = ANIMATION_PLAYER_WALK_EMPTY_HANDED;
                result = movement_animation;
                break;
            }
            case PLAYER_MOVE_RUN: {
                u8 pushing = player.animal_push_timeout;
                i32 movement_animation = ANIMATION_PLAYER_MOVE_ANIMAL;
                if (!pushing)
                    movement_animation = ANIMATION_PLAYER_RUN_EMPTY_HANDED;
                result = movement_animation;
                break;
            }
            }
        }
        break;
    case PLAYER_ACTION_CHARGE_TOOL:
        if (!IsHeldItemEmpty(&player.farmer->held_item)) {
            goto holding;
        } else {
            i32 tool = player.tool_action_kind;
            if (tool <= PLAYER_TOOL_ACTION_FISHING_ROD) {
                if (tool < PLAYER_TOOL_ACTION_SICKLE)
                    goto standing;
                result = gPlayerToolChargeAnimations[tool][player.tool_charge_level];
                player.tool_icon_override =
                    player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
            } else {
                result = ANIMATION_PLAYER_IDLE_EMPTY_HANDED;
            }
        }
        break;
    case PLAYER_ACTION_RUCKSACK: {
        bool empty = IsHeldItemEmpty(&player.farmer->held_item);
        result = ANIMATION_PLAYER_IDLE_EMPTY_HANDED;
        if (empty)
            break;
        goto holding;
    }
    case PLAYER_ACTION_PRIMARY_INPUT:
    case PLAYER_ACTION_ITEM_SHORTCUT:
    case PLAYER_ACTION_SELECT_TOOL: {
        bool empty = IsHeldItemEmpty(&player.farmer->held_item);
        result = ANIMATION_PLAYER_IDLE_EMPTY_HANDED;
        if (!empty)
            result = ANIMATION_PLAYER_IDLE_HOLDING_ITEM;
        break;
    }
    case PLAYER_ACTION_PUT_DOWN:
        result = ANIMATION_PLAYER_PUT_DOWN;
        break;
    case PLAYER_ACTION_THROW_ITEM:
    case PLAYER_ACTION_THROW_DOG_BALL:
    case PLAYER_ACTION_USE_HELD_ITEM:
        result = ANIMATION_PLAYER_PUT_AWAY_PRESENTED_ITEM;
        break;
    case PLAYER_ACTION_EAT:
        result = ANIMATION_PLAYER_EAT;
        break;
    case PLAYER_ACTION_DRINK:
        result = ANIMATION_PLAYER_DRINK;
        break;
    case PLAYER_ACTION_CYCLE_PUT_AWAY:
        result = ANIMATION_PLAYER_CYCLE_PUT_AWAY;
        break;
    case PLAYER_ACTION_CYCLE_TAKE_OUT:
        result = ANIMATION_PLAYER_CYCLE_TAKE_OUT;
        break;
    case PLAYER_ACTION_USE_TOOL: {
        result = player.tool_action_animation;
        player.tool_icon_override =
            player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        break;
    }
    case PLAYER_ACTION_REFILL_WATERING_CAN: {
        result = ANIMATION_PLAYER_REFILL_WATERING_CAN;
        player.tool_icon_override =
            player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        break;
    }
    case PLAYER_ACTION_CUT_GRASS:
    case PLAYER_ACTION_FINISH_SICKLE_SWING:
        if (player.tool_target.spiral.swing_step == player.tool_target.spiral.swing_limit) {
        standing:
            result = ANIMATION_PLAYER_IDLE_EMPTY_HANDED;
        } else {
            i32 remaining = player.tool_target.spiral.swing_limit - player.tool_target.spiral.swing_step;
            result = ANIMATION_PLAYER_SICKLE_CHARGED_SWING;
            if (remaining == 1)
                result = ANIMATION_PLAYER_SICKLE_FINAL_SWING;
            player.tool_icon_override =
                player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        }
        break;
    case PLAYER_ACTION_TILL_SOIL:
    case PLAYER_ACTION_WATER_SOIL:
        goto standing;
    case PLAYER_ACTION_FISH_WAIT: {
        result = ANIMATION_PLAYER_FISHING_ROD_WAITING;
        player.tool_icon_override =
            player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        break;
    }
    case PLAYER_ACTION_FISH_BITE: {
        result = ANIMATION_PLAYER_FISHING_ROD_CATCH;
        player.tool_icon_override =
            player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        break;
    }
    case PLAYER_ACTION_REEL_IN: {
        result = ANIMATION_PLAYER_FISHING_ROD_COLLECT_FISH;
        player.tool_icon_override =
            player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool()).GetIconId();
        break;
    }
    case PLAYER_ACTION_WHISTLE:
        result = ANIMATION_PLAYER_WHISTLE;
        break;
    case PLAYER_ACTION_START_EMOTE:
        result = ANIMATION_PLAYER_START_EMOTE;
        break;
    case PLAYER_ACTION_EMOTE:
        result = ANIMATION_PLAYER_EMOTE;
        break;
    case PLAYER_ACTION_END_EMOTE:
        result = ANIMATION_PLAYER_END_EMOTE;
        break;
    case PLAYER_ACTION_RIDE_HORSE: {
        AActorEntity * companion = static_cast<AActorEntity *>(player.game_object->GetEntity(ENTITY_FARM_HORSE));
        switch (player.movement_mode) {
        case PLAYER_MOVE_STILL:
            result = ANIMATION_PLAYER_RIDING_HORSE_IDLE;
            companion->SetAnimIfChanged(ANIMATION_FARM_HORSE_IDLE);
            break;
        case PLAYER_MOVE_WALK:
            result = ANIMATION_PLAYER_RIDING_HORSE_WALK;
            companion->SetAnimIfChanged(ANIMATION_FARM_HORSE_WALK);
            break;
        case PLAYER_MOVE_RUN:
            result = ANIMATION_PLAYER_RIDING_HORSE_RUN;
            companion->SetAnimIfChanged(ANIMATION_FARM_HORSE_RUN);
            break;
        }
        break;
    }
    case PLAYER_ACTION_MOUNT_HORSE:
        result = ANIMATION_PLAYER_MOUNT_HORSE;
        static_cast<AActorEntity *>(player.game_object->GetEntity(ENTITY_FARM_HORSE))->SetAnimIfChanged(ANIMATION_FARM_HORSE_IDLE);
        break;
    case PLAYER_ACTION_DISMOUNT_HORSE:
        result = ANIMATION_PLAYER_DISMOUNT_HORSE;
        static_cast<AActorEntity *>(player.game_object->GetEntity(ENTITY_FARM_HORSE))->SetAnimIfChanged(ANIMATION_FARM_HORSE_IDLE);
        break;
    case PLAYER_ACTION_STAMINA_HALF:
        result = ANIMATION_PLAYER_SWEAT;
        break;
    case PLAYER_ACTION_STAMINA_FIFTH:
        result = ANIMATION_PLAYER_BACK_PAIN;
        break;
    case PLAYER_ACTION_STAMINA_TWENTIETH:
        result = ANIMATION_PLAYER_STAMINA_TWENTIETH;
        break;
    case PLAYER_ACTION_STAMINA_EMPTY:
        result = ANIMATION_PLAYER_COLLAPSE;
        break;
    case PLAYER_ACTION_FATIGUE_HALF:
        result = ANIMATION_PLAYER_HOLD_HEAD_IN_PAIN;
        break;
    case PLAYER_ACTION_FATIGUE_HIGH:
        result = ANIMATION_PLAYER_COLLAPSE_HOLDING_HEAD;
        break;
    case PLAYER_ACTION_FATIGUE_MAX:
    case PLAYER_ACTION_WAIT_FOR_RECOVERY:
        result = ANIMATION_PLAYER_FAINT_FROM_EXHAUSTION;
        break;
    case PLAYER_ACTION_JUMP: {
        bool empty = IsHeldItemEmpty(&player.farmer->held_item);
        result = ANIMATION_PLAYER_JUMP;
        if (empty)
            result -= 64;
        break;
    }
    case PLAYER_ACTION_JUMP_ON_HORSE:
        result = ANIMATION_PLAYER_RIDING_HORSE_JUMP;
        static_cast<AActorEntity *>(player.game_object->GetEntity(ENTITY_FARM_HORSE))->SetAnimIfChanged(ANIMATION_FARM_HORSE_JUMP);
        break;
    case PLAYER_ACTION_EMPTY_BASKET:
        result = ANIMATION_PLAYER_EMPTY_BASKET;
        break;
    case PLAYER_ACTION_PICK_UP:
    case PLAYER_ACTION_SHOW_CATCH:
    case PLAYER_ACTION_RECEIVE_MONEY:
    case PLAYER_ACTION_RAISE_FOOD:
    case PLAYER_ACTION_RAISE_DRINK:
        result = ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM;
        break;
    case PLAYER_ACTION_SHOW_BERRY:
    case PLAYER_ACTION_SHOW_MONEY:
    case PLAYER_ACTION_HOLD_FOOD:
    case PLAYER_ACTION_HOLD_DRINK:
    holding:
        result = ANIMATION_PLAYER_IDLE_HOLDING_ITEM;
        break;
    case PLAYER_ACTION_STORE_ITEM:
    case PLAYER_ACTION_STORE_MONEY:
        result = ANIMATION_PLAYER_RUCKSACK_DEPOSIT;
        break;
    case PLAYER_ACTION_RAISE_TOOL:
    case PLAYER_ACTION_SHOW_SELECTED_TOOL:
    case PLAYER_ACTION_RAISE_BERRY:
    case PLAYER_ACTION_RECEIVE_TOOL:
        result = ANIMATION_PLAYER_RAISE_ARMS;
        break;
    case PLAYER_ACTION_BACK_OUT_OF_BLOCKED_TILE: {
        bool const empty = IsHeldItemEmpty(&player.farmer->held_item);
        // Keep the animation index separate from the player pointer in the inlined selector.
        THUMB_REGISTER_SCOPE(5, {
            result = ANIMATION_PLAYER_WALK_EMPTY_HANDED;
            if (!empty)
                result = ANIMATION_PLAYER_WALK_HOLDING_ITEM;
        });
        break;
    }
    case PLAYER_ACTION_HOT_SPRING:
        result = player.action_timer ? ANIMATION_PLAYER_BATHE_IN_HOT_SPRING : ANIMATION_PLAYER_HOT_SPRING_IDLE;
        break;
    }
    player.use_outfit_palette = 1;
    return result;
}

static inline void ShowObtainedBerry(PlayerActor & player, u32 resource_index)
{
    PlayerHeldGraphic & graphic = player.held_graphic;
    graphic.state = PlayerHeldGraphic::VISIBLE;
    graphic.shadow_visible = false;
    graphic.SetPosition(-(8 << 16), 0, 17 << 16);

    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(player.visual_controller.Get());
    if (controller != 0) {
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), resource_index);
    }

    player.action_state = PLAYER_ACTION_RAISE_BERRY;
    player.action_timer = 120;
    player.SetAnim(static_cast<u16>(SelectPlayerActionAnimation(player)));
    GetGameWorld(player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_ITEM_OBTAINED);
    player.action_active = 1;
}

void PlayerActor::ObtainMysticBerry()
{
    MarkFarmerMysticBerryObtained(*farmer);
    ShowObtainedBerry(*this, ICON_MYSTIC_BERRY);
}

void PlayerActor::ObtainPowerBerry()
{
    AddFarmerPowerBerry(*farmer);
    ShowObtainedBerry(*this, ICON_POWER_BERRY);
}

void PlayerActor::BeginHoldingActorGraphic(u16 animation_id)
{
    action_state = PLAYER_ACTION_PICK_UP;
    PlayerHeldGraphic & graphic = held_graphic;
    graphic.state = PlayerHeldGraphic::VISIBLE;
    graphic.shadow_visible = false;
    switch (facing) {
    case FACING_LEFT:
        graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_RIGHT:
        graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
        break;
    case FACING_UP:
        graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
        break;
    case FACING_DOWN:
        graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
        break;
    }
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(visual_controller.Get());
    if (controller != 0) {
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetActorAnimationArchive(), animation_id);
    }
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    action_active = 1;
}

extern "C" bool GivePlayerTool(PlayerActor * player, Tool const & tool)
{
    PlayerHeldGraphic & graphic = player->held_graphic;
    graphic.state = PlayerHeldGraphic::VISIBLE;
    graphic.shadow_visible = false;
    graphic.SetPosition(-(8 << 16), 0, 17 << 16);
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(player->visual_controller.Get());
    if (controller != 0) {
        u16 icon = tool.GetIconId();
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), icon);
    }
    Rucksack & rucksack = player->farmer->rucksack;
    rucksack.AddAmountOfTool(tool.GetId(), 1);
    player->action_state = PLAYER_ACTION_RECEIVE_TOOL;
    player->action_timer = 120;
    player->SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*player)));
    GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_STAR_SPARKLE);
    player->action_active = 1;
    return true;
}

extern "C" void GivePlayerMoney(PlayerActor * player, u32 amount)
{
    AddMoneyToAccount(&player->save_image->money_account, amount);
    PlayerHeldGraphic & graphic = player->held_graphic;
    graphic.state = PlayerHeldGraphic::VISIBLE;
    graphic.shadow_visible = false;
    graphic.SetPosition(0, 0, PLAYER_HELD_HEIGHT_Q16);
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(player->visual_controller.Get());
    if (controller != 0) {
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), ICON_MONEY);
    }
    player->action_state = PLAYER_ACTION_RECEIVE_MONEY;
    player->SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*player)));
    GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_PICK_UP_ITEM);
    player->action_active = 1;
}

bool PlayerActor::TryShipHeldItem()
{
    HardwareMusicPlayerSlot * sound;
    u16 sequence;
    HeldItem const & held = save_image->farmer.held_item;
    if (!IsHeldItemEmpty(&held) && held.GetKind() == HELD_ITEM_KIND_BASKET) {
        if (save_image->shipping_basket.GetSize() == 0)
            return false;
        u8 * first = save_image->shipping_basket.Begin();
        u8 * last = save_image->shipping_basket.End();
        // The basket stores the native one-byte packed representation of Product.
        for (; first != last; ++first)
            GetGameWorld(*this)->ShipProduct(*reinterpret_cast<Product const *>(first));
        save_image->shipping_basket.Clear();
        held_graphic.SetPosition(0, 0, 0);
        PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(visual_controller.Get());
        if (controller != 0) {
            u32 sprite_index = ICON_BASKET_EMPTYING_DOWN + facing;
            controller->held_actor_sprite.SetResource(
                controller->entity->GetGameObject()->GetObjectIconArchive(), sprite_index);
        }
        action_state = PLAYER_ACTION_EMPTY_BASKET;
        action_active = 1;
        SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
        sound = GetGameWorld(*this)->GetSongPlayerPool().FindAvailable();
        sequence = AUDIO_SFX_SHIPMENT_DEPOSIT;
    } else {
        Product product = GetHeldProduct();
        if (product.GetPrice() == 0)
            return false;
        GetGameWorld(*this)->ShipProduct(product);
        action_active = 1;
        action_state = PLAYER_ACTION_USE_HELD_ITEM;
        SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
        sound = GetGameWorld(*this)->GetSongPlayerPool().FindAvailable();
        sequence = AUDIO_SFX_THROW_ITEM;
    }
    sound->Start(sequence);
    return true;
}

void PlayerActor::ThrowHeldItem()
{
    if (IsHeldItemEmpty(&save_image->farmer.held_item))
        return;
    action_active = 1;
    action_state = PLAYER_ACTION_THROW_ITEM;
    PlayerHeldGraphic & graphic = held_graphic;
    graphic.SetPosition(0, 0, PLAYER_HELD_HEIGHT_Q16);
    const i32 speed = (5 << 16) / 3;
    switch (facing) {
    case FACING_LEFT:
        graphic.SetVelocity(-speed, 0, 0);
        break;
    case FACING_RIGHT:
        graphic.SetVelocity(speed, 0, 0);
        break;
    case FACING_UP:
        graphic.SetVelocity(0, -speed, 0);
        break;
    case FACING_DOWN:
        graphic.SetVelocity(0, speed, 0);
        break;
    }
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_THROW_ITEM);
}

void PlayerActor::UseHeldItem()
{
    action_state = PLAYER_ACTION_USE_HELD_ITEM;
    action_active = 1;
    HeldItem const & held = save_image->farmer.held_item;
    if (!IsHeldItemEmpty(&held)) {
        switch (held.GetKind()) {
        case HELD_ITEM_KIND_DOG:
        case HELD_ITEM_KIND_CHICKEN:
            action_state = PLAYER_ACTION_PUT_DOWN;
            switch (facing) {
            case FACING_LEFT:
                held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
                break;
            case FACING_RIGHT:
                held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
                break;
            case FACING_UP:
                held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
                break;
            case FACING_DOWN:
                held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
                break;
            }
            break;
        default:
            break;
        }
    }
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_THROW_ITEM);
}

void PlayerActor::ClearHeldItem()
{
    HeldItem & held = save_image->farmer.held_item;
    if (!IsHeldItemEmpty(&held)) {
        if (held.GetKind() == HELD_ITEM_KIND_ARTICLE
            && held.GetArticle().GetId() == ITEM_ARTICLE_BALL)
            farmer->ClearDogBallOwnership();
        ::ClearHeldItem(&farmer->held_item);
        HideHeldGraphic();
    }
}

bool PlayerActor::SetHeldItem(RucksackItem const & item, bool wrapped)
{
    show_held_graphic = 1;
    if (!IsHeldItemEmpty(&save_image->farmer.held_item))
        return false;
    action_active = 1;
    PickUpRucksackItem(item, wrapped);
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    return true;
}

bool PlayerActor::GiveBasket()
{
    show_held_graphic = 1;
    if (!IsHeldItemEmpty(&save_image->farmer.held_item))
        return false;
    action_active = 1;
    PickUpBasket();
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    return true;
}

void PlayerActor::PrepareForScriptedAnimation()
{
    show_held_graphic = 0;
    held_graphic.state = PlayerHeldGraphic::HIDDEN;
    SetAnim(ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
}

void PlayerActor::RestoreAfterScriptedAnimation()
{
    show_held_graphic = 1;
    RefreshHeldItemGraphic();
    if (!IsHeldItemEmpty(&farmer->held_item)) {
        GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_PICK_UP_ITEM);
        action_state = PLAYER_ACTION_PICK_UP;
        switch (facing) {
        case FACING_LEFT:
            held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
            break;
        case FACING_RIGHT:
            held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
            break;
        case FACING_UP:
            held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
            break;
        case FACING_DOWN:
            held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
            break;
        }
    } else {
        action_state = PLAYER_ACTION_IDLE;
    }
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    // Keep the action flag address live across the animation update.
    do {
        action_active = 1;
    } while (0);
}

void PlayerActor::ShowHoldingTool(i32 tool_id)
{
    show_held_graphic = 1;
    PlayerHeldGraphic & graphic = held_graphic;
    graphic.state = PlayerHeldGraphic::VISIBLE;
    graphic.shadow_visible = false;
    graphic.SetPosition(-(8 << 16), 0, 17 << 16);
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(visual_controller.Get());
    if (controller != 0) {
        u16 icon = Tool(tool_id).GetIconId();
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), icon);
    }
    action_state = PLAYER_ACTION_RECEIVE_TOOL;
    action_timer = 120;
    SetAnim(static_cast<u16>(SelectPlayerActionAnimation(*this)));
    action_active = 1;
}

void PlayerActor::EatFood(Food const & food)
{
    show_held_graphic = 1;
    PlayerHeldGraphic & graphic = held_graphic;
    graphic.state = PlayerHeldGraphic::VISIBLE;
    graphic.shadow_visible = false;
    graphic.SetPosition(0, 0, PLAYER_HELD_HEIGHT_Q16);
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(visual_controller.Get());
    if (controller != nullptr) {
        u16 icon_index = food.GetIconId();
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), icon_index);
    }
    ChangeStaminaAndFatigue(food.GetStaminaGain(), food.GetFatigueGain());
    if (!food.IsDrink())
        action_state = PLAYER_ACTION_RAISE_FOOD;
    else
        action_state = PLAYER_ACTION_RAISE_DRINK;
    action_active = 1;
    SetAnim(ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
}

void PlayerActor::SetHeldGraphic(u32 resource_index, i32 shadow)
{
    PlayerHeldGraphic * graphic = &held_graphic;
    graphic->state = PlayerHeldGraphic::VISIBLE;
    if (shadow == 1)
        goto set_shadow;
    if (shadow != 0)
        goto update_sprite;

set_shadow:
    graphic->shadow_visible = shadow;

update_sprite:
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(visual_controller.Get());
    if (controller != nullptr)
    {
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), resource_index);
    }
}

void PlayerActor::ShowSelectedToolGraphic()
{
    PlayerHeldGraphic & graphic = held_graphic;
    graphic.state = PlayerHeldGraphic::VISIBLE;
    graphic.shadow_visible = false;
    graphic.SetPosition(-(8 << 16), 0, 17 << 16);
    PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(visual_controller.Get());
    if (controller != 0)
    {
        Farmer const * source = farmer;
        u16 icon_index = source->GetUpgradedTool(source->held_tool.GetTool()).GetIconId();
        controller->held_actor_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), icon_index);
    }
}

void PlayerActor::RefreshHeldItemGraphic()
{
    HeldItem const & held = farmer->held_item;
    if (!IsHeldItemEmpty(&held))
    {
        PlayerHeldGraphic & graphic = held_graphic;
        graphic.state = PlayerHeldGraphic::VISIBLE;
        graphic.shadow_visible = false;
        graphic.SetPosition(0, 0, PLAYER_HELD_HEIGHT_Q16);
        if (visual_controller.Get() != 0)
        {
            PlayerSpriteController * controller = static_cast<PlayerSpriteController *>(visual_controller.Get());
            if (IsHeldItemWrapped(&held))
                controller->held_actor_sprite.SetResource(
                    controller->entity->GetGameObject()->GetObjectIconArchive(), ICON_WRAPPED_GIFT);
            else
            {
                switch (held.GetKind())
                {
                case HELD_ITEM_KIND_FOOD:
                {
                    u16 icon_index = GetHeldFood(&held).GetIconId();
                    controller->held_actor_sprite.SetResource(
                        controller->entity->GetGameObject()->GetObjectIconArchive(), icon_index);
                    break;
                }
                case HELD_ITEM_KIND_ARTICLE:
                    if (held.GetArticle().GetId() == ITEM_ARTICLE_ALEXANDRITE)
                    {
                        if (IsOnOverworld())
                            controller->held_actor_sprite.SetResource(
                                controller->entity->GetGameObject()->GetObjectIconArchive(),
                                ICON_ALEXANDRITE_OUTSIDE);
                        else
                            controller->held_actor_sprite.SetResource(
                                controller->entity->GetGameObject()->GetObjectIconArchive(),
                                ICON_ARTICLE_ALEXANDRITE);
                    }
                    else
                    {
                        u16 icon_index = held.GetArticle().GetIconId();
                        controller->held_actor_sprite.SetResource(
                            controller->entity->GetGameObject()->GetObjectIconArchive(), icon_index);
                    }
                    break;
                case HELD_ITEM_KIND_DOG:
                    if (save_image->dog.GetGrowthStage() == ANIMAL_PET_GROWTH_STAGE_YOUNG)
                        controller->held_actor_sprite.SetResource(
                            controller->entity->GetGameObject()->GetActorAnimationArchive(), ANIMATION_FARM_DOG_PUPPY_HELD);
                    else
                        controller->held_actor_sprite.SetResource(
                            controller->entity->GetGameObject()->GetActorAnimationArchive(), ANIMATION_FARM_DOG_HELD);
                    break;
                case HELD_ITEM_KIND_CHICKEN:
                {
                    int slot = GetHeldChickenSlot(&held);
                    if (save_image->farm.coop.GetChicken(slot)->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_CHICK)
                        controller->held_actor_sprite.SetResource(
                            controller->entity->GetGameObject()->GetActorAnimationArchive(), ANIMATION_CHICK_HELD);
                    else
                        controller->held_actor_sprite.SetResource(
                            controller->entity->GetGameObject()->GetActorAnimationArchive(),
                            ANIMATION_CHICKEN_HELD);
                    break;
                }
                case HELD_ITEM_KIND_BASKET:
                    controller->held_actor_sprite.SetResource(
                        controller->entity->GetGameObject()->GetObjectIconArchive(), ICON_BASKET);
                    break;
                case HELD_ITEM_KIND_ACTOR_GRAPHIC:
                {
                    int icon_index = GetHeldActorGraphicIndex(&held);
                    controller->held_actor_sprite.SetResource(
                        controller->entity->GetGameObject()->GetObjectIconArchive(), icon_index);
                    break;
                }
                }
            }
        }
    }
    else
        held_graphic.state = PlayerHeldGraphic::HIDDEN;
}

void PlayerActor::HideHeldGraphic()
{
    held_graphic.state = PlayerHeldGraphic::HIDDEN;
}

extern "C" HeldItemPlacement CheckHeldItemPlacement(PlayerActor * player)
{
    HeldItem const * held_item = &player->farmer->held_item;
    if (IsHeldItemEmpty(held_item))
        return HELD_ITEM_PLACEMENT_KEEP_HELD;
    if (IsHeldItemWrapped(held_item))
        return HELD_ITEM_PLACEMENT_THROW;

    i32 water_x = player->GetQ16X() >> 16;
    // Convert Y in place to keep the two water coordinates in their original register order.
    i32 water_y = player->GetQ16Y();
    water_y >>= 16;
    i32 x = water_x;
    i32 y = water_y;

    switch (player->facing) {
    case FACING_UP:
        water_y = y - 20;
        y -= 16;
        break;
    case FACING_DOWN:
        water_y = y + 20;
        y += 16;
        break;
    case FACING_LEFT:
        water_x = x - 20;
        x -= 16;
        break;
    case FACING_RIGHT:
        water_x = x + 20;
        x += 16;
        break;
    }

    GameObject * world = GetGameWorld(*player);
    u32 map_id = player->location_map;
    MapTerrainView const & terrain = world->GetMapTerrain(map_id);

    Box dog_bounds;
    Box chicken_bounds;
    Box basket_bounds;
    Box * bounds;
    switch (held_item->GetKind()) {
    case HELD_ITEM_KIND_FOOD:
        return HELD_ITEM_PLACEMENT_THROW;
    default:
        break;
    case HELD_ITEM_KIND_ARTICLE: {
        Article const & article = held_item->GetArticle();
        if (!article.CanBeDiscarded())
            break;
        switch (article.GetId()) {
        case ITEM_ARTICLE_STONES:
            if (!IsMapTerrainFootprintOnWater(terrain, water_x, water_y))
                break;
            goto throw_item;
        case ITEM_ARTICLE_BALL:
            return HELD_ITEM_PLACEMENT_THROW_DOG_BALL;
        case ITEM_ARTICLE_BRANCHES:
        case ITEM_ARTICLE_LUMBER:
        case ITEM_ARTICLE_GOLDEN_LUMBER:
            break;
        default:
            goto throw_item;
        }

        i32 result = world->CheckFarmPlotArticlePlacement(
            Location(map_id, x, y), article);
        switch (result) {
        case FARM_PLOT_ARTICLE_BLOCKED:
            break;
        case FARM_PLOT_ARTICLE_CAN_PLACE:
            return HELD_ITEM_PLACEMENT_SET_DOWN;
        case FARM_PLOT_ARTICLE_OUTSIDE_PLOT:
            if (article.GetId() != ITEM_ARTICLE_STONES)
                goto throw_item;
            break;
        }
        break;
    }
    throw_item:
        // Keep the article paths on one throw exit for the original Thumb branch layout.
        return HELD_ITEM_PLACEMENT_THROW;
    case HELD_ITEM_KIND_DOG:
        bounds = &dog_bounds;
        goto check_bounds;
    case HELD_ITEM_KIND_CHICKEN:
        bounds = &chicken_bounds;
        goto check_bounds;
    case HELD_ITEM_KIND_BASKET:
        bounds = &basket_bounds;
    check_bounds:
        // The three held-entity kinds share the collision test.
        bounds->x1 = x - 7;
        bounds->y1 = y - 4;
        bounds->x2 = x + 7;
        bounds->y2 = y + 5;
        return IsMapTerrainBoxBlocked(terrain, *bounds)
            ? HELD_ITEM_PLACEMENT_KEEP_HELD : HELD_ITEM_PLACEMENT_SET_DOWN;
    case HELD_ITEM_KIND_ACTOR_GRAPHIC:
        break;
    }

    return HELD_ITEM_PLACEMENT_KEEP_HELD;
}

u32 PlayerActor::GetMaxWateringCanCapacity() const
{
    u32 max_tier = 0;
    ToolStack const & held = save_image->farmer.held_tool;
    if (!held.IsEmpty()) {
        Tool tool = save_image->farmer.GetUpgradedTool(held.GetTool());
        max_tier = AccumulateMaxWateringCanTier(0, tool);
    }

    Rucksack const & rucksack = save_image->farmer.rucksack;
    for (u32 index = 0; index < rucksack.GetSize(); ++index) {
        ToolStack const & stack = rucksack.GetToolAt(index);
        if (!stack.IsEmpty()) {
            Tool tool = save_image->farmer.GetUpgradedTool(stack.GetTool());
            max_tier = AccumulateMaxWateringCanTier(max_tier, tool);
        }
    }

    ToolChest const & chest = save_image->farm.farm_house.tool_chest;
    for (u32 index = 0; index < ToolChest::CAPACITY; ++index) {
        ToolStack const & stack = *chest.GetToolStackAt(index);
        if (!stack.IsEmpty()) {
            Tool tool = save_image->farmer.GetUpgradedTool(stack.GetTool());
            max_tier = AccumulateMaxWateringCanTier(max_tier, tool);
        }
    }

    u8 capacities[7];
    memcpy(capacities, gWateringCanCapacityByTier, sizeof(capacities));
    return capacities[max_tier];
}

extern "C" Box GetActorInteractionBounds(AActorEntity const & actor, i32 facing)
{
    switch (facing) {
    case FACING_UP:
        return Box(-4, -20, 4, 2, actor.x_q16 >> 16, actor.y_q16 >> 16);
    case FACING_DOWN:
        return Box(-4, -6, 4, 18, actor.x_q16 >> 16, actor.y_q16 >> 16);
    case FACING_LEFT:
        return Box(-20, -14, 4, 2, actor.x_q16 >> 16, actor.y_q16 >> 16);
    case FACING_RIGHT:
        return Box(-4, -14, 20, 2, actor.x_q16 >> 16, actor.y_q16 >> 16);
    default:
        return Box(0, 0);
    }
}

void PlayerActor::SelectNearestAnimal(AnimalInteractionPredicate predicate)
{
    GameObjectBase * world = game_object;
    u32 map = location_map;
    i32 x = x_q16 >> 16;
    i32 y = y_q16 >> 16;
    Box bounds_value = ActorBounds(GetActorInteractionBounds(*this, facing));
    Box & bounds = bounds_value;
    u32 nearest = WORLD_ENTITY_SLOT_COUNT;
    i32 nearest_distance = 0;
    for (u32 id = ENTITY_FARM_DOG; id <= ENTITY_BARN_ANIMAL_SLOT_16; ++id) {
        u32 candidate_id = id;
        AnimalActor * animal = static_cast<AnimalActor *>(world->GetEntity(id));
        if (animal != nullptr && animal->location_map == map
            && bounds.Overlaps(animal->GetBox())
            && (predicate == nullptr || (animal->*predicate)())) {
            i32 distance = SquaredPixelDistance(*animal, x, y);
            if (nearest == WORLD_ENTITY_SLOT_COUNT || nearest_distance > distance) {
                nearest = candidate_id;
                nearest_distance = distance;
            }
        }
    }
    selected_animal_entity_id = nearest;
}

void UpdatePlayerPedometer(PlayerActor const & player)
{
    u32 previous = player.farmer->GetStepCount();
    player.farmer->RecordPedometerStep();
    if (previous != player.farmer->GetStepCount()) {
        switch (player.farmer->GetStepCount()) {
        case ACHIEVEMENT_MILESTONE_10000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0831_AchievementEvent_Pedometer_10000Steps, 0),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        case ACHIEVEMENT_MILESTONE_100000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0832_AchievementEvent_Pedometer_100000Steps, 0),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        case ACHIEVEMENT_MILESTONE_1000000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0833_AchievementEvent_Pedometer_1000000Steps, 0),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        case ACHIEVEMENT_MILESTONE_10000000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0834_AchievementEvent_Pedometer_10000000StepsRingReward, 0),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        case ACHIEVEMENT_MILESTONE_100000000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0835_AchievementEvent_Pedometer_100000000Steps, 0),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        case ACHIEVEMENT_MILESTONE_1000000000: {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0836_AchievementEvent_Pedometer_1000000000Steps, 0),
                SCRIPT_PRIORITY_NORMAL);
            break;
        }
        }
    }
}

static inline FieldRenderTileAttributes const * GetTerrainTile(
    MapTerrainView const & terrain, u32 x, u32 y)
{
    FieldRenderTileAttributes const * attributes = terrain.attributes;
    u32 width = terrain.width;
    if (attributes != nullptr && x <= width && y <= terrain.height) {
        u8 const * indices = terrain.indices;
        u32 index = y * width + x;
        if (indices != nullptr)
            return attributes + indices[index];
        return attributes + index;
    }
    return nullptr;
}

bool IsActorTerrainBlocked(AActorEntity const & actor)
{
    GameObject * world = GetGameWorld(actor);
    u32 map = actor.location_map;
    MapTerrainView const & terrain = world->GetMapTerrain(map);
    Box box_value = ActorBounds(actor.GetBox());
    Box & box = box_value;
    if (IsMapTerrainBoxBlocked(terrain, box))
        return true;
    // Mine collision also rejects tiles with a step script.
    if (map >= MAP_SPRING_MINE_FLOOR_0 && map <= MAP_LAKE_MINE_FLOOR_255) {
        FieldRenderTileAttributes const * tile = GetTerrainTile(terrain, box.x1 / 8, box.y1 / 8);
        if (tile != nullptr && (tile->bits & FieldRenderTileAttributes::STEP_SCRIPT_MASK) != 0)
            return true;
        tile = GetTerrainTile(terrain, box.x1 / 8, (box.y2 - 1) / 8);
        if (tile != nullptr && (tile->bits & FieldRenderTileAttributes::STEP_SCRIPT_MASK) != 0)
            return true;
        tile = GetTerrainTile(terrain, (box.x2 - 1) / 8, box.y1 / 8);
        if (tile != nullptr && (tile->bits & FieldRenderTileAttributes::STEP_SCRIPT_MASK) != 0)
            return true;
        tile = GetTerrainTile(terrain, (box.x2 - 1) / 8, (box.y2 - 1) / 8);
        if (tile != nullptr && (tile->bits & FieldRenderTileAttributes::STEP_SCRIPT_MASK) != 0)
            return true;
    }
    return false;
}

void CheckPlayerCollectionEvents(PlayerActor const & player)
{
    if (player.save_image->mine_floor.CountHarvestGoddessJewels() == 9
        && player.save_image->event_state.harvest_goddess_jewel_exchange_event_state == EVENT_LIFECYCLE_NOT_STARTED
        && player.farmer->held_item.GetKind() == HELD_ITEM_KIND_ARTICLE
        && player.farmer->held_item.GetArticle().GetId() == ITEM_ARTICLE_HARVEST_GODDESS_JEWEL) {
        GameSceneScriptRequest request;
        GetGameWorld(player)->QueueScript(
            request.Assign(EventScript_0825_AchievementEvent_Collection_HarvestGoddessJewelsExchange, 0),
            SCRIPT_PRIORITY_HIGH);
    }
    if (player.save_image->mine_floor.CountKappaJewels() == 9
        && player.save_image->event_state.kappa_jewel_exchange_event_state == EVENT_LIFECYCLE_NOT_STARTED
        && player.farmer->held_item.GetKind() == HELD_ITEM_KIND_ARTICLE
        && player.farmer->held_item.GetArticle().GetId() == ITEM_ARTICLE_KAPPA_JEWEL) {
        GameSceneScriptRequest request;
        GetGameWorld(player)->QueueScript(
            request.Assign(EventScript_0827_AchievementEvent_Collection_KappaJewelsExchange, 0),
            SCRIPT_PRIORITY_HIGH);
    }
    if (player.save_image->event_state.achievement_collected_every_spring_mine_item_state
        == ACHIEVEMENT_EVENT_NOT_REACHED) {
        bool all_shipped = true;
        for (u32 i = 0; i < ARRAY_COUNT(gSpringMineCollectionProducts); ++i) {
            if (!player.save_image->farm.shipping_bin.IsDisplayEnabled(gSpringMineCollectionProducts[i])) {
                all_shipped = false;
                break;
            }
        }
        if (all_shipped
            && player.save_image->mine_floor.HasFoundSpringMinePowerBerry()
            && player.save_image->mine_floor.HasFoundLithograph()
            && player.save_image->mine_floor.CountHarvestGoddessJewels()
            && player.save_image->mine_floor.HasFoundTeleportStone()) {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0854_AchievementEvent_SpringMine_CollectedEveryItem, 0),
                SCRIPT_PRIORITY_HIGH);
        }
    }
    if (player.save_image->event_state.achievement_collected_every_lake_mine_item_state
        == ACHIEVEMENT_EVENT_NOT_REACHED) {
        bool all_shipped = true;
        for (u32 i = 0; i < ARRAY_COUNT(gLakeMineCollectionProducts); ++i) {
            if (!player.save_image->farm.shipping_bin.IsDisplayEnabled(gLakeMineCollectionProducts[i])) {
                all_shipped = false;
                break;
            }
        }
        if (all_shipped
            && player.save_image->cursed_tools.HaveFoundAllTools()
            && player.save_image->mine_floor.HasFoundLakeMinePowerBerry()
            && player.save_image->mine_floor.CountKappaJewels()) {
            GameSceneScriptRequest request;
            GetGameWorld(player)->QueueScript(
                request.Assign(EventScript_0855_AchievementEvent_LakeMine_CollectedEveryItem, 0),
                SCRIPT_PRIORITY_HIGH);
        }
    }
}

PlayerSpriteController::PlayerSpriteController(PlayerActor * player)
    : EntitySpriteController(player, 6, gPlayerSpritePaletteKinds, 3,
          ENTITY_AUX_RENDER_DEFAULT, ENTITY_EFFECT_OFFSET_DEFAULT, ACTOR_SPRITE_PRIORITY_FARM_INNER, true),
      held_actor_sprite(player->game_object->GetObjectIconArchive(), 0,
          player->GetGameObject(), 2, WORLD_PALETTE_HELD_ITEM, false),
      footprints(), palette_refresh_requested(0)
{
    for (u32 i = 0; i < PlayerSpriteSlots::CAPACITY; ++i)
        footprints.Push(PlayerSpriteSlot(player->game_object->GetActorAnimationArchive(), GetGameWorld(*player)));
    next_footprint = 0;
}

inline bool PlayerActor::IsHoldingActorGraphic() const
{
    u8 const & state = held_graphic.state;
    bool holding = false;
    if (state == PlayerHeldGraphic::VISIBLE)
        holding = true;
    return holding;
}

void PlayerSpriteController::Update()
{
    EntitySpriteController::Update();
    PlayerActor * player = static_cast<PlayerActor *>(entity);
    u8 frame_changed = sprite.tiles_pending_upload;
    if (player->tool_icon_override != PLAYER_TOOL_ICON_NO_OVERRIDE && frame_changed == 0)
        player->tool_icon_override = PLAYER_TOOL_ICON_NO_OVERRIDE;
    if (player->IsHoldingActorGraphic())
        held_actor_sprite.UpdateAnimation();
    for (u32 i = 0; i < PlayerSpriteSlots::CAPACITY; ++i)
        footprints[i].Update();
}

extern "C" void UpdatePlayerFootstepEffect(PlayerSpriteController & controller)
{
    AActorEntity const & actor = *static_cast<AActorEntity *>(controller.entity);
    u32 index = controller.next_footprint;
    PlayerSpriteSlots & footprints = controller.footprints;
    u8 * storage = reinterpret_cast<u8 *>(&footprints);
    u32 offset = index * sizeof(PlayerSpriteSlot) + offsetof(PlayerSpriteSlots, storage);
    i32 x = actor.GetQ16X() >> 16;
    i32 y = actor.GetQ16Y() >> 16;

    i32 const facing = actor.GetFacing();
    // Keep the alternating foot and the next slot in the same signed halfword.
    i16 step = index & 1;

    PlayerSpriteSlot & slot = *reinterpret_cast<PlayerSpriteSlot *>(storage + offset);
    slot.active = true;
    Vec2 position(x, y);
    slot.position = position;

    i32 animation;
    switch (facing) {
    case FACING_DOWN:
    default:
        animation = step + ANIMATION_PLAYER_FOOTPRINT_DOWN_0;
        break;
    case FACING_UP:
        animation = step + ANIMATION_PLAYER_FOOTPRINT_UP_0;
        break;
    case FACING_LEFT:
        animation = step + ANIMATION_PLAYER_FOOTPRINT_LEFT_0;
        break;
    case FACING_RIGHT:
        animation = step + ANIMATION_PLAYER_FOOTPRINT_RIGHT_0;
        break;
    }
    slot.sprite.SetAnimation(animation);

    step = index + 1;
    u32 const following = step;
    controller.next_footprint = following < PlayerSpriteSlots::CAPACITY ? following : 0;
}

extern "C" const u16 gPortraitArchivePaletteTrailer[];

static inline void DrawFootprint(PlayerSpriteSlot & slot, GameSceneSpriteDrawContext const & context,
    i32 camera_x, i32 camera_y)
{
    if (slot.active)
        slot.sprite.Draw(context, slot.position.x - camera_x, slot.position.y - camera_y, 0xAA, 0x8000);
}

static inline void DrawWorldHeldSprite(GameSceneIndexedSprite & sprite,
    GameSceneSpriteDrawContext const & context, i32 x, i32 y, u32 priority, u32 sort_key)
{
    // Use the same two-bit priority for all four source layers.
    u8 const uniform_priority = priority;
    u32 priorities = uniform_priority | (uniform_priority << 2) |
        (uniform_priority << 4) | (uniform_priority << 6);
    sprite.Draw(context, x, y, priorities, sort_key);
}

void PlayerSpriteController::Draw(EntityDrawContext const & context)
{
    PlayerActor * player = static_cast<PlayerActor *>(entity);
    i32 map = player->location_map;
    GameObjectBase * world = player->game_object;
    u32 frame_changed = sprite.tiles_pending_upload;
    i32 player_x = player->x_q16;
    i32 pixel_x = player_x >> 16;
    i32 player_y = player->GetQ16Y();
    i32 pixel_y = player_y >> 16;
    GameSceneSpriteDrawContext sprites(context.queue, context.buffer);
    u32 layer = GetActorSpritePriorityMode(map, pixel_x, pixel_y);
    priority_mode = layer;
    if (player->IsHoldingActorGraphic() && player->show_held_graphic) {
        PlayerHeldGraphic const & graphic = player->held_graphic;
        i32 x = ((player_x + graphic.x_offset) >> 16) - context.camera_x;
        i32 ground_y = player_y + graphic.y_offset;
        i32 y = (ground_y >> 16) - context.camera_y;
        u32 sort_key = 0x8000 - (ground_y >> 16);
        bool const shadow_visible = (graphic.shadow_visible == 1);
        if (shadow_visible)
            world->GetEntityAuxiliarySprites()->Draw(context.buffer, x, y, 0);
        i32 sprite_y = ((ground_y - graphic.height) >> 16) - context.camera_y;
        u32 priority = 2;
        if ((graphic.height >> 16) > 15) {
            if (map > MAP_MOTHERS_HILL_SUMMIT || layer == 1)
                priority = 1;
        }
        DrawWorldHeldSprite(held_actor_sprite, sprites, x, sprite_y, priority, sort_key);
    }
    for (u32 i = 0; i < PlayerSpriteSlots::CAPACITY; ++i)
        DrawFootprint(footprints[i], sprites, context.camera_x, context.camera_y);
    EntitySpriteController::Draw(context);
    if (frame_changed || palette_refresh_requested) {
        if (GetFarmerFatigue(*player->farmer) > 79) {
            u32 palette = world->ClaimSpritePaletteResource(WORLD_PALETTE_PLAYER);
            switch (GetFarmerOutfitColor(*player->farmer)) {
            case OUTFIT_COLOR_BLUE:
                world->SetSpritePaletteColors(gPortraitArchivePaletteTrailer, palette, 1);
                break;
            case OUTFIT_COLOR_PINK:
                world->SetSpritePaletteColors(gPlayerOutfitPinkFatiguePalette, palette, 1);
                break;
            case OUTFIT_COLOR_GREEN:
                world->SetSpritePaletteColors(gPlayerOutfitGreenFatiguePalette, palette, 1);
                break;
            case OUTFIT_COLOR_ORANGE:
                world->SetSpritePaletteColors(gPlayerOutfitOrangeFatiguePalette, palette, 1);
                break;
            case OUTFIT_COLOR_WHITE:
                world->SetSpritePaletteColors(gPlayerOutfitWhiteFatiguePalette, palette, 1);
                break;
            case OUTFIT_COLOR_RED:
                world->SetSpritePaletteColors(gPlayerOutfitRedFatiguePalette, palette, 1);
                break;
            }
        } else if (player->use_outfit_palette || palette_refresh_requested) {
            u32 palette = world->ClaimSpritePaletteResource(WORLD_PALETTE_PLAYER);
            switch (GetFarmerOutfitColor(*player->farmer)) {
            case OUTFIT_COLOR_BLUE:
                world->SetSpritePaletteColors(gPlayerOutfitBluePalette, palette, 1);
                break;
            case OUTFIT_COLOR_PINK:
                world->SetSpritePaletteColors(gPlayerOutfitPinkPalette, palette, 1);
                break;
            case OUTFIT_COLOR_GREEN:
                world->SetSpritePaletteColors(gPlayerOutfitGreenPalette, palette, 1);
                break;
            case OUTFIT_COLOR_ORANGE:
                world->SetSpritePaletteColors(gPlayerOutfitOrangePalette, palette, 1);
                break;
            case OUTFIT_COLOR_WHITE:
                world->SetSpritePaletteColors(gPlayerOutfitWhitePalette, palette, 1);
                break;
            case OUTFIT_COLOR_RED:
                world->SetSpritePaletteColors(gPlayerOutfitRedPalette, palette, 1);
                break;
            }
            ClearFarmerOutfitRefresh(*player->farmer);
        }
        if (player->tool_icon_override != PLAYER_TOOL_ICON_NO_OVERRIDE) {
            IndexedResourceGroupResult const & group = ResolveIndexedResourceGroup(world->GetObjectIconArchive(), player->tool_icon_override);
            u32 palette = world->ClaimSpritePaletteResource(WORLD_PALETTE_TOOL_ICON);
            world->SetSpritePaletteColors(group.palettes.data->colors, palette, 1);
        }
        palette_refresh_requested = 0;
    }
}

extern "C" PlayerActor * CreateWorldPlayerEntity(GameObject * world, GameStateSaveImage * save)
{
    return new PlayerActor(world, save);
}

PlayerActorBase::PlayerActorBase(GameObject * world, GameStateSaveImage * save)
    : AActorEntity(world, save->farmer.GetLocation(), 2, 0x192)
{
}

FarmingTutorialPlayerBase::FarmingTutorialPlayerBase(FarmingTutorialWorldBase * world)
    : AActorEntity(world, ActorLocation(Location(MAP_NONE, 0, 0), FACING_DOWN), 2, 0)
{
}

FarmingTutorialPlayer::FarmingTutorialPlayer(FarmingTutorialWorldBase * world)
    : FarmingTutorialPlayerBase(world), action(ACTION_IDLE), show_tool_countdown(0),
      graphic(), action_active(false), held_graphic_id(0),
      skip_action_update(false), holding_item(false)
{
    AEntity::RefreshVisualController();
}

EntityVisualController * FarmingTutorialPlayer::CreateVisualController()
{
    return new FarmingTutorialPlayerSpriteController(this);
}

void FarmingTutorialPlayer::UpdateWhileSuspended(
    EntityUpdateContext const & context)
{
    if (!skip_action_update)
    {
        if (action_active)
        {
            UpdateAction();

            u16 animation = (u16)GetActionAnimation();

            if (anim_id != animation)
                SetAnim(animation);
        }
    }
    else
    {
        skip_action_update = false;
    }

    AActorEntity::UpdateWhileSuspended(context);
}

void FarmingTutorialPlayer::UpdateAction()
{
    switch (action) {
    case ACTION_IDLE:
        action_active = false;
        break;
    case ACTION_THROW_ITEM: {
        graphic.UpdateMotion();
        if (IsAnimationCountdownZero()) {
            action = ACTION_IDLE;
            i32 x = GetQ16X() >> 16;
            i32 y = GetQ16Y() >> 16;
            switch (static_cast<i32>(GetFacing())) {
            case FACING_DOWN:
                y += PLAYER_ITEM_DROP_DISTANCE;
                break;
            case FACING_UP:
                y -= PLAYER_ITEM_DROP_DISTANCE;
                break;
            case FACING_LEFT:
                x -= PLAYER_ITEM_DROP_DISTANCE;
                break;
            case FACING_RIGHT:
                x += PLAYER_ITEM_DROP_DISTANCE;
                break;
            }
            Location location(GetMap(), x, y);
            // Tutorial entities use the tutorial world's extended operations.
            FarmingTutorialWorldBase * world = static_cast<FarmingTutorialWorldBase *>(game_object);
            world->ShowItemLanding(location, held_graphic_id);
            graphic.visible = 0;
            holding_item = false;
        }
        break;
    }
    case ACTION_USE_ITEM:
        if (IsAnimationCountdownZero()) {
            action = ACTION_IDLE;
            graphic.visible = 0;
            holding_item = false;
        }
        break;
    case ACTION_HOLD_ITEM:
        if (IsAnimationCountdownZero()) {
            graphic.SetPosition(0, 0, PLAYER_HELD_HEIGHT_Q16);
            action = ACTION_IDLE;
            holding_item = true;
        }
        break;
    case ACTION_SHOW_TOOL:
        if (--show_tool_countdown == 0) {
            action = ACTION_IDLE;
            graphic.visible = 0;
        }
        break;
    }
}

u32 FarmingTutorialPlayer::GetActionAnimation() const
{
    u32 animation = ANIMATION_PLAYER_IDLE_EMPTY_HANDED;

    switch (action)
    {
    case ACTION_IDLE:
        animation = !holding_item ? ANIMATION_PLAYER_IDLE_EMPTY_HANDED
                                  : ANIMATION_PLAYER_IDLE_HOLDING_ITEM;
        break;
    case ACTION_THROW_ITEM:
    case ACTION_USE_ITEM:
        animation = ANIMATION_PLAYER_PUT_AWAY_PRESENTED_ITEM;
        break;
    case ACTION_HOLD_ITEM:
        animation = ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM;
        break;
    case ACTION_SHOW_TOOL:
        animation = ANIMATION_PLAYER_RAISE_ARMS;
        break;
    }

    return animation;
}

void FarmingTutorialPlayer::ShowHoldingTool(i32 tool_id)
{
    FarmingTutorialHeldGraphic & held = graphic;
    held.visible = 1;
    held.shadow_visible = 0;
    held.SetPosition(-(8 << 16), 0, 17 << 16);
    FarmingTutorialPlayerSpriteController * controller =
        static_cast<FarmingTutorialPlayerSpriteController *>(visual_controller.Get());
    if (controller != 0) {
        Tool tool(tool_id);
        u16 index = tool.GetIconId();
        controller->resource_sprite.SetResource(
            controller->entity->GetGameObject()->GetObjectIconArchive(), index);
        controller->resource_index = index;
    }
    action = ACTION_SHOW_TOOL;
    show_tool_countdown = SHOW_TOOL_FRAMES;
    skip_action_update = true;
    SetAnim((u16)GetActionAnimation());
    action_active = true;
}

void FarmingTutorialPlayer::BeginHoldingGraphic(u16 resource_index, bool alternate_archive)
{
    held_graphic_id = resource_index;
    {
        FarmingTutorialHeldGraphic & held = graphic;
        held.visible = 1;
        held.shadow_visible = 0;
        held.SetPosition(0, 0, PLAYER_HELD_HEIGHT_Q16);
    }
    FarmingTutorialPlayerSpriteController * controller =
        static_cast<FarmingTutorialPlayerSpriteController *>(visual_controller.Get());
    if (controller != 0) {
        if (!alternate_archive)
            controller->resource_sprite.SetResource(
                controller->entity->GetGameObject()->GetObjectIconArchive(), resource_index);
        else
            controller->resource_sprite.SetResource(
                controller->entity->GetGameObject()->GetActorAnimationArchive(), resource_index);
    }
    action = ACTION_HOLD_ITEM;
    switch (static_cast<i32>(GetFacing())) {
    case FACING_LEFT:
        graphic.SetPosition(-(10 << 16), 0, 12 << 16);
        break;
    case FACING_RIGHT:
        graphic.SetPosition(10 << 16, 0, 12 << 16);
        break;
    case FACING_UP:
        graphic.SetPosition(0, -(10 << 16), 12 << 16);
        break;
    case FACING_DOWN:
        graphic.SetPosition(0, 10 << 16, 12 << 16);
        break;
    }
    skip_action_update = true;
    SetAnim((u16)GetActionAnimation());
    action_active = true;
}

void FarmingTutorialPlayer::ThrowHeldItem()
{
    switch (static_cast<i32>(GetFacing())) {
    case FACING_LEFT:
        graphic.SetVelocity(-PLAYER_ITEM_THROW_SPEED_Q16, 0, 0);
        break;
    case FACING_RIGHT:
        graphic.SetVelocity(PLAYER_ITEM_THROW_SPEED_Q16, 0, 0);
        break;
    case FACING_UP:
        graphic.SetVelocity(0, -PLAYER_ITEM_THROW_SPEED_Q16, 0);
        break;
    case FACING_DOWN:
        graphic.SetVelocity(0, PLAYER_ITEM_THROW_SPEED_Q16, 0);
        break;
    }
    action = ACTION_THROW_ITEM;
    skip_action_update = true;
    SetAnim((u16)GetActionAnimation());
    action_active = true;
}

void FarmingTutorialPlayer::UseHeldItem()
{
    action = ACTION_USE_ITEM;
    skip_action_update = true;
    SetAnim((u16)GetActionAnimation());
    action_active = true;
}

FarmingTutorialPlayerSpriteController::FarmingTutorialPlayerSpriteController(AActorEntity * entity)
    : EntitySpriteController(entity, 6, gFarmingTutorialPlayerSpritePaletteKinds,
          3, ENTITY_AUX_RENDER_DEFAULT, ENTITY_EFFECT_OFFSET_DEFAULT,
          ACTOR_SPRITE_PRIORITY_UNIFORM, true),
      resource_sprite(entity->game_object->GetObjectIconArchive(), 0, entity->GetGameObject(),
          2, WORLD_PALETTE_HELD_ITEM, false),
      resource_index(NO_RESOURCE)
{
}

void FarmingTutorialPlayerSpriteController::Update()
{
    EntitySpriteController::Update();
    FarmingTutorialPlayer * player = static_cast<FarmingTutorialPlayer *>(entity);
    if (player->graphic.IsVisible()) {
        if (resource_sprite.first_frame_pending == 0) {
            IndexedResourceUpdateResult result = UpdateIndexedResourceHandle(&resource_sprite.handle);
            if (result.flags.group_changed)
                resource_sprite.tiles_pending_upload = 1;
        } else {
            resource_sprite.first_frame_pending = 0;
        }
    }
}

void FarmingTutorialPlayerSpriteController::Draw(EntityDrawContext const & context)
{
    FarmingTutorialPlayer * player = static_cast<FarmingTutorialPlayer *>(entity);
    i32 const map_id = player->GetMap();
    GameObjectBase * const world = player->GetGameObject();
    u8 const frame_changed = sprite.tiles_pending_upload;
    i32 const x_q16 = player->GetQ16X();
    i32 const actor_x = x_q16 >> 16;
    i32 y_q16 = player->GetQ16Y();
    i32 const actor_y = y_q16 >> 16;
    GameSceneSpriteDrawContext sprites(context.queue, context.buffer);
    u32 const ground_priority = GetActorSpritePriorityMode(map_id, actor_x, actor_y);
    priority_mode = ground_priority;

    FarmingTutorialHeldGraphic const & graphic = player->graphic;
    if (graphic.IsVisible()) {
        i32 x = ((x_q16 + graphic.x_offset) >> 16) - context.camera_x;
        i32 held_y_q16 = y_q16 + graphic.y_offset;
        i32 y = (held_y_q16 >> 16) - context.camera_y;
        u32 sort_key = 0x8000 - (held_y_q16 >> 16);
        bool const shadow_visible = (graphic.shadow_visible == 1);
        if (shadow_visible)
            world->GetEntityAuxiliarySprites()->Draw(context.buffer, x, y, 0);
        i32 graphic_y = ((held_y_q16 - graphic.height) >> 16) - context.camera_y;
        u32 priority;
        if (map_id <= MAP_MOTHERS_HILL_SUMMIT) {
            priority = 1;
            if (ground_priority != 1)
                priority = 2;
        } else
            priority = 1;
        DrawWorldHeldSprite(resource_sprite, sprites, x, graphic_y, priority, sort_key);
    }

    EntitySpriteController::Draw(context);
    if (frame_changed && !graphic.IsVisible() && resource_index != NO_RESOURCE) {
        IndexedResourceArchive * archive = world->GetObjectIconArchive();
        IndexedResourceGroupResult const & group = ResolveIndexedResourceGroup(archive, resource_index);
        u32 palette = world->ClaimSpritePaletteResource(WORLD_PALETTE_TOOL_ICON);
        world->SetSpritePaletteColors(group.palettes.data->colors, palette, 1);
    }
}

extern "C" FarmingTutorialPlayer * CreateFarmingTutorialPlayer(FarmingTutorialWorldBase * world)
{
    return new FarmingTutorialPlayer(world);
}

void FarmingTutorialPlayerSpriteController::SetItemResourceAndIndex(u32 index)
{
    resource_sprite.SetResource(entity->GetGameObject()->GetObjectIconArchive(), index);
    resource_index = index;
}

void FarmingTutorialPlayerSpriteController::SetActorResource(u32 index)
{
    resource_sprite.SetResource(entity->GetGameObject()->GetActorAnimationArchive(), index);
}

void FarmingTutorialPlayerSpriteController::SetItemResource(u32 index)
{
    resource_sprite.SetResource(entity->GetGameObject()->GetObjectIconArchive(), index);
}

bool FarmingTutorialPlayer::IsActionActive() const
{
    return action_active;
}

extern "C" void PlayerActorConstructionHook(PlayerActor * self)
{
}

static inline u8 IsAnimalEntitySlot(u32 entity_id)
{
    return entity_id - ENTITY_FARM_DOG <= ENTITY_BARN_ANIMAL_SLOT_16 - ENTITY_FARM_DOG;
}

static inline void SelectAndPauseToolTarget(PlayerActor & player, AnimalInteractionPredicate predicate)
{
    player.SelectNearestAnimal(predicate);
    u32 entity_id = player.selected_animal_entity_id;
    AnimalActor * target = IsAnimalEntitySlot(entity_id)
        ? static_cast<AnimalActor *>(player.GetGameObject()->GetEntity(entity_id))
        : nullptr;
    if (target != nullptr)
        target->PauseMovement(60);
}

extern "C" void ExecuteSelectedPlayerTool(PlayerActor * player)
{
    player->action_state = PLAYER_ACTION_USE_TOOL;
    i32 stamina_delta = 0;

    switch (player->tool_action_kind) {
    case PLAYER_TOOL_ACTION_FISHING_ROD: {
        player->SetHeldGraphic(ICON_FISHING_FLOAT_AIRBORNE, 1);
        PlayerHeldGraphic & graphic = player->held_graphic;
        graphic.SetPosition(0, 0, 16 << 16);
        const i32 cast_speed = 0x1B6DB;
        const i32 rise_speed = 0x28000;
        switch (static_cast<i32>(player->GetFacing())) {
        case FACING_LEFT:
            graphic.SetVelocity(-cast_speed, 0, rise_speed);
            break;
        case FACING_RIGHT:
            graphic.SetVelocity(cast_speed, 0, rise_speed);
            break;
        case FACING_UP:
            graphic.SetVelocity(0, -cast_speed, rise_speed);
            break;
        case FACING_DOWN:
            graphic.SetVelocity(0, cast_speed, rise_speed);
            break;
        }
    }
    // Casting also uses the charge table to select the animation and sound.
    case PLAYER_TOOL_ACTION_SICKLE:
    case PLAYER_TOOL_ACTION_AXE:
    case PLAYER_TOOL_ACTION_HOE:
    case PLAYER_TOOL_ACTION_HAMMER:
        player->tool_action_animation =
            gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].animation;
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(
            gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].sound);
        if (!player->IsSelectedToolCursed())
            stamina_delta =
                gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].stamina_delta;
        else
            stamina_delta =
                gPlayerToolActionParameters[player->tool_action_kind]
                    [player->tool_charge_level].cursed_stamina_delta;
        break;

    case PLAYER_TOOL_ACTION_WATERING_CAN:
        player->tool_action_animation =
            gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].animation;
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(
            gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].sound);
        if (!player->IsSelectedToolCursed())
            stamina_delta =
                gPlayerToolActionParameters[player->tool_action_kind][player->tool_charge_level].stamina_delta;
        else
            stamina_delta =
                gPlayerToolActionParameters[player->tool_action_kind]
                    [player->tool_charge_level].cursed_stamina_delta;
        break;

    case PLAYER_TOOL_ACTION_COW_POTION:
        player->tool_action_animation = ANIMATION_PLAYER_USE_COW_MIRACLE_POTION;
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_HEAL_OR_PURIFY);
        SelectAndPauseToolTarget(*player, gCowMiraclePotionPredicate);
        stamina_delta = -4;
        break;
    case PLAYER_TOOL_ACTION_SHEEP_POTION:
        player->tool_action_animation = ANIMATION_PLAYER_USE_SHEEP_MIRACLE_POTION;
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_HEAL_OR_PURIFY);
        SelectAndPauseToolTarget(*player, gSheepMiraclePotionPredicate);
        stamina_delta = -4;
        break;
    case PLAYER_TOOL_ACTION_SEEDS:
        player->tool_action_animation = ANIMATION_PLAYER_SOW_SEEDS;
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_SOW_SEEDS);
        stamina_delta = -2;
        break;
    case PLAYER_TOOL_ACTION_BRUSH:
        player->tool_action_animation = ANIMATION_PLAYER_BRUSH_LIVESTOCK;
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_BRUSH_LIVESTOCK);
        SelectAndPauseToolTarget(*player, gAnimalBrushPredicate);
        stamina_delta = -2;
        break;
    case PLAYER_TOOL_ACTION_MILKER:
        player->tool_action_animation = ANIMATION_PLAYER_USE_MILKER;
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_MILK_COW);
        SelectAndPauseToolTarget(*player, gAnimalMilkPredicate);
        stamina_delta = -4;
        break;
    case PLAYER_TOOL_ACTION_CLIPPERS:
        player->tool_action_animation = ANIMATION_PLAYER_USE_CLIPPERS;
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_SHEAR_SHEEP);
        SelectAndPauseToolTarget(*player, gAnimalShearPredicate);
        stamina_delta = -8;
        break;
    case PLAYER_TOOL_ACTION_BELL:
        player->tool_action_animation = ANIMATION_PLAYER_RING_BELL;
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_BELL);
        stamina_delta = -4;
        break;
    case PLAYER_TOOL_ACTION_MEDICINE:
        player->tool_action_animation = ANIMATION_PLAYER_USE_ANIMAL_MEDICINE;
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_HEAL_OR_PURIFY);
        SelectAndPauseToolTarget(*player, gAnimalMedicinePredicate);
        stamina_delta = -4;
        break;
    }

    player->ChangeStaminaAndFatigue(stamina_delta, player->GetToolFatiguePenalty());
}

void PlayerActor::BeginToolRaise()
{
    action_state = PLAYER_ACTION_RAISE_TOOL;
    action_timer = 20;
    ShowSelectedToolGraphic();
    GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_STAR_SPARKLE);
    Farmer & owner = *farmer;
    Tool tool = owner.GetUpgradedTool(owner.held_tool.GetTool());
    if (tool.GetId() == ITEM_TOOL_TELEPORT_STONE)
        ChangeStaminaAndFatigue(-2, GetToolFatiguePenalty());
    else
        ChangeStaminaAndFatigue(0, GetToolFatiguePenalty());
}

void PlayerActor::AdvanceToolCharge()
{
    if (tool_charge_count != 0 && tool_charge_level < tool_charge_count - 1) {
        ++tool_charge_frames;
        if (tool_charge_frames == 20) {
            tool_charge_frames = 0;
            ++tool_charge_level;
            if (tool_charge_level == TOOL_CHARGE_CURSED_OR_BLESSED)
                GetGameWorld(*this)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_ATTENTION_CHIME);
        }
    }
}

void PlayerActor::InitializeToolCharge()
{
    tool_charge_level = TOOL_CHARGE_IRON;
    tool_charge_frames = 0;
    if (farmer->held_tool.IsEmpty()) {
        tool_action_kind = PLAYER_TOOL_ACTION_NONE;
        return;
    }
    switch (farmer->GetUpgradedTool(farmer->held_tool.GetTool()).GetId()) {
    case ITEM_TOOL_SICKLE_IRON:
    case ITEM_TOOL_SICKLE_COPPER:
    case ITEM_TOOL_SICKLE_SILVER:
    case ITEM_TOOL_SICKLE_GOLD:
    case ITEM_TOOL_SICKLE_MYSTRILE:
    case ITEM_TOOL_SICKLE_CURSED:
    case ITEM_TOOL_SICKLE_BLESSED:
    case ITEM_TOOL_SICKLE_MYTHIC:
        tool_action_kind = PLAYER_TOOL_ACTION_SICKLE;
        break;
    case ITEM_TOOL_HOE_IRON:
    case ITEM_TOOL_HOE_COPPER:
    case ITEM_TOOL_HOE_SILVER:
    case ITEM_TOOL_HOE_GOLD:
    case ITEM_TOOL_HOE_MYSTRILE:
    case ITEM_TOOL_HOE_CURSED:
    case ITEM_TOOL_HOE_BLESSED:
    case ITEM_TOOL_HOE_MYTHIC:
        tool_action_kind = PLAYER_TOOL_ACTION_HOE;
        break;
    case ITEM_TOOL_AXE_IRON:
    case ITEM_TOOL_AXE_COPPER:
    case ITEM_TOOL_AXE_SILVER:
    case ITEM_TOOL_AXE_GOLD:
    case ITEM_TOOL_AXE_MYSTRILE:
    case ITEM_TOOL_AXE_CURSED:
    case ITEM_TOOL_AXE_BLESSED:
    case ITEM_TOOL_AXE_MYTHIC:
        tool_action_kind = PLAYER_TOOL_ACTION_AXE;
        break;
    case ITEM_TOOL_HAMMER_IRON:
    case ITEM_TOOL_HAMMER_COPPER:
    case ITEM_TOOL_HAMMER_SILVER:
    case ITEM_TOOL_HAMMER_GOLD:
    case ITEM_TOOL_HAMMER_MYSTRILE:
    case ITEM_TOOL_HAMMER_CURSED:
    case ITEM_TOOL_HAMMER_BLESSED:
    case ITEM_TOOL_HAMMER_MYTHIC:
        tool_action_kind = PLAYER_TOOL_ACTION_HAMMER;
        break;
    case ITEM_TOOL_WATERING_CAN_IRON:
    case ITEM_TOOL_WATERING_CAN_COPPER:
    case ITEM_TOOL_WATERING_CAN_SILVER:
    case ITEM_TOOL_WATERING_CAN_GOLD:
    case ITEM_TOOL_WATERING_CAN_MYSTRILE:
    case ITEM_TOOL_WATERING_CAN_CURSED:
    case ITEM_TOOL_WATERING_CAN_BLESSED:
    case ITEM_TOOL_WATERING_CAN_MYTHIC:
    {
        i32 x = GetQ16X() >> 16;
        i32 y = GetQ16Y() >> 16;
        fu8 direction = facing;
        switch (direction) {
        case FACING_UP:
            y -= 16;
            break;
        case FACING_DOWN:
            y += 16;
            break;
        case FACING_LEFT:
            x -= 16;
            break;
        case FACING_RIGHT:
            x += 16;
            break;
        }
        u32 map = location_map;
        GameObject * world = GetGameWorld(*this);
        MapTerrainView const & terrain = world->GetMapTerrain(map);
        FieldRenderTileAttributes const * tile = GetTerrainTile(terrain, x >> 3, y >> 3);
        if (tile != nullptr && tile->fields.water) {
            action_state = PLAYER_ACTION_REFILL_WATERING_CAN;
            tool_action_kind = PLAYER_TOOL_ACTION_NONE;
            ChangeStaminaAndFatigue(-2, GetToolFatiguePenalty());
            world->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_WATER_SPLASH);
            return;
        }
        if (GetWateringCanWater(*farmer) != 0) {
            tool_action_kind = PLAYER_TOOL_ACTION_WATERING_CAN;
        } else {
            tool_action_kind = PLAYER_TOOL_ACTION_NONE;
            return;
        }
        break;
    }
    case ITEM_TOOL_FISHING_ROD_IRON:
    case ITEM_TOOL_FISHING_ROD_COPPER:
    case ITEM_TOOL_FISHING_ROD_SILVER:
    case ITEM_TOOL_FISHING_ROD_GOLD:
    case ITEM_TOOL_FISHING_ROD_MYSTRILE:
    case ITEM_TOOL_FISHING_ROD_CURSED:
    case ITEM_TOOL_FISHING_ROD_BLESSED:
    case ITEM_TOOL_FISHING_ROD_MYTHIC:
        tool_action_kind = PLAYER_TOOL_ACTION_FISHING_ROD;
        break;
    case ITEM_TOOL_MIRACLE_POTION_COW:
        tool_action_kind = PLAYER_TOOL_ACTION_COW_POTION;
        break;
    case ITEM_TOOL_MIRACLE_POTION_SHEEP:
        tool_action_kind = PLAYER_TOOL_ACTION_SHEEP_POTION;
        break;
    case ITEM_TOOL_SEEDS_TURNIP:
    case ITEM_TOOL_SEEDS_POTATO:
    case ITEM_TOOL_SEEDS_CUCUMBER:
    case ITEM_TOOL_SEEDS_STRAWBERRY:
    case ITEM_TOOL_SEEDS_CABBAGE:
    case ITEM_TOOL_SEEDS_TOMATO:
    case ITEM_TOOL_SEEDS_CORN:
    case ITEM_TOOL_SEEDS_ONION:
    case ITEM_TOOL_SEEDS_PUMPKIN:
    case ITEM_TOOL_SEEDS_PINEAPPLE:
    case ITEM_TOOL_SEEDS_EGGPLANT:
    case ITEM_TOOL_SEEDS_CARROT:
    case ITEM_TOOL_SEEDS_SWEET_POTATO:
    case ITEM_TOOL_SEEDS_SPINACH:
    case ITEM_TOOL_SEEDS_GREEN_PEPPER:
    case ITEM_TOOL_SEEDS_GRASS:
    case ITEM_TOOL_SEEDS_MOON_DROP:
    case ITEM_TOOL_SEEDS_PINK_CAT:
    case ITEM_TOOL_SEEDS_MAGIC:
    case ITEM_TOOL_SEEDS_TOY_FLOWER:
        tool_action_kind = PLAYER_TOOL_ACTION_SEEDS;
        break;
    case ITEM_TOOL_BRUSH:
        tool_action_kind = PLAYER_TOOL_ACTION_BRUSH;
        break;
    case ITEM_TOOL_MILKER:
        tool_action_kind = PLAYER_TOOL_ACTION_MILKER;
        break;
    case ITEM_TOOL_CLIPPERS:
        tool_action_kind = PLAYER_TOOL_ACTION_CLIPPERS;
        break;
    case ITEM_TOOL_BELL:
        tool_action_kind = PLAYER_TOOL_ACTION_BELL;
        break;
    case ITEM_TOOL_ANIMAL_MEDICINE:
        tool_action_kind = PLAYER_TOOL_ACTION_MEDICINE;
        break;
    case ITEM_TOOL_BLUE_FEATHER:
    case ITEM_TOOL_PEDOMETER:
    case ITEM_TOOL_TELEPORT_STONE:
    case ITEM_TOOL_GEM_GODDESS:
    case ITEM_TOOL_GEM_KAPPA:
    case ITEM_TOOL_GEM_TRUTH:
        tool_action_kind = PLAYER_TOOL_ACTION_RAISE;
        break;
    default:
        tool_action_kind = PLAYER_TOOL_ACTION_NONE;
        break;
    }
    switch (farmer->GetUpgradedTool(farmer->held_tool.GetTool()).GetId()) {
    case ITEM_TOOL_SICKLE_IRON:
    case ITEM_TOOL_HOE_IRON:
    case ITEM_TOOL_AXE_IRON:
    case ITEM_TOOL_HAMMER_IRON:
    case ITEM_TOOL_WATERING_CAN_IRON:
    case ITEM_TOOL_FISHING_ROD_IRON:
        tool_charge_count = TOOL_CHARGE_IRON + 1;
        break;
    case ITEM_TOOL_SICKLE_COPPER:
    case ITEM_TOOL_HOE_COPPER:
    case ITEM_TOOL_AXE_COPPER:
    case ITEM_TOOL_HAMMER_COPPER:
    case ITEM_TOOL_WATERING_CAN_COPPER:
    case ITEM_TOOL_FISHING_ROD_COPPER:
        tool_charge_count = TOOL_CHARGE_COPPER + 1;
        break;
    case ITEM_TOOL_SICKLE_SILVER:
    case ITEM_TOOL_HOE_SILVER:
    case ITEM_TOOL_AXE_SILVER:
    case ITEM_TOOL_HAMMER_SILVER:
    case ITEM_TOOL_WATERING_CAN_SILVER:
    case ITEM_TOOL_FISHING_ROD_SILVER:
        tool_charge_count = TOOL_CHARGE_SILVER + 1;
        break;
    case ITEM_TOOL_SICKLE_GOLD:
    case ITEM_TOOL_HOE_GOLD:
    case ITEM_TOOL_AXE_GOLD:
    case ITEM_TOOL_HAMMER_GOLD:
    case ITEM_TOOL_WATERING_CAN_GOLD:
    case ITEM_TOOL_FISHING_ROD_GOLD:
        tool_charge_count = TOOL_CHARGE_GOLD + 1;
        break;
    case ITEM_TOOL_SICKLE_MYSTRILE:
    case ITEM_TOOL_HOE_MYSTRILE:
    case ITEM_TOOL_AXE_MYSTRILE:
    case ITEM_TOOL_HAMMER_MYSTRILE:
    case ITEM_TOOL_WATERING_CAN_MYSTRILE:
    case ITEM_TOOL_FISHING_ROD_MYSTRILE:
        tool_charge_count = TOOL_CHARGE_MYSTRILE + 1;
        break;
    case ITEM_TOOL_SICKLE_CURSED:
    case ITEM_TOOL_SICKLE_BLESSED:
    case ITEM_TOOL_HOE_CURSED:
    case ITEM_TOOL_HOE_BLESSED:
    case ITEM_TOOL_AXE_CURSED:
    case ITEM_TOOL_AXE_BLESSED:
    case ITEM_TOOL_HAMMER_CURSED:
    case ITEM_TOOL_HAMMER_BLESSED:
    case ITEM_TOOL_WATERING_CAN_CURSED:
    case ITEM_TOOL_WATERING_CAN_BLESSED:
    case ITEM_TOOL_FISHING_ROD_CURSED:
    case ITEM_TOOL_FISHING_ROD_BLESSED:
        tool_charge_count = TOOL_CHARGE_CURSED_OR_BLESSED + 1;
        break;
    case ITEM_TOOL_SICKLE_MYTHIC:
    case ITEM_TOOL_HOE_MYTHIC:
    case ITEM_TOOL_AXE_MYTHIC:
    case ITEM_TOOL_HAMMER_MYTHIC:
    case ITEM_TOOL_WATERING_CAN_MYTHIC:
    case ITEM_TOOL_FISHING_ROD_MYTHIC:
        tool_charge_count = TOOL_CHARGE_MYTHIC + 1;
        break;
    default:
        tool_charge_count = 0;
        break;
    }
}

extern "C" void UpdatePlayerMovementAndCollision(PlayerActor * player)
{
    GameObject * world;
    u32 map_id, can_push, facing, push_duration, slot_count;
    u32 const * collision_slots;
    u32 index, slot;
    // Keep the entity result and bounds in the collision loop's original stack slots.
    AEntity * nearby[1];
    Box current_bounds, moved_bounds, entity_bounds, terrain_bounds;
    i32 y_speed;

    if (player->animal_push_timeout) {
        if (--player->animal_push_timeout == 0) {
            for (u32 animal_slot = ENTITY_FARM_DOG; animal_slot <= ENTITY_BARN_ANIMAL_SLOT_16; animal_slot++) {
                AnimalActor * animal = static_cast<AnimalActor *>(GetGameWorld(*player)->GetEntity(animal_slot));
                if (animal)
                    animal->StopBeingPushed();
            }
        } else if (player->animal_push_duration < PLAYER_ANIMAL_PUSH_MAX_FRAMES) {
            player->animal_push_duration++;
        }
    } else if (player->animal_push_duration) {
        player->animal_push_duration--;
    }

    world = GetGameWorld(*player);
    map_id = player->location_map;
    if ((player->x_speed_q16 || (y_speed = player->y_speed_q16)) &&
        player->action_state != PLAYER_ACTION_JUMP && player->action_state != PLAYER_ACTION_BACK_OUT_OF_BLOCKED_TILE) {
        current_bounds = player->GetBox();
        Box * bounds = &current_bounds;
        can_push = static_cast<u8>(player->IsRidingHorse() ^ 1);
        facing = player->facing;
        push_duration = player->animal_push_duration;
        moved_bounds = bounds->Moved(static_cast<i32>(player->x_speed_q16) >> 16,
            static_cast<i32>(player->y_speed_q16) >> 16);
        Box * next_bounds = &moved_bounds;

        if (player->movement_mode != PLAYER_MOVE_RUN) {
            slot_count = ARRAY_COUNT(gPlayerCollisionEntitySlots);
            collision_slots = gPlayerCollisionEntitySlots;
        } else {
            slot_count = ARRAY_COUNT(gRunningPlayerCollisionEntitySlots);
            collision_slots = gRunningPlayerCollisionEntitySlots;
        }
        for (index = 0; index < slot_count; index++) {
            slot = collision_slots[index];
            nearby[0] = world->GetEntity(slot);
            if (nearby[0] && nearby[0]->location_map == map_id) {
                entity_bounds = nearby[0]->GetBox();
                Box * obstacle = &entity_bounds;
                u32 already_overlaps = obstacle->Overlaps(*bounds);
                if (!already_overlaps && obstacle->Overlaps(*next_bounds)) {
                    player->x_speed_q16 = 0;
                    player->y_speed_q16 = 0;
                    if (can_push && IsAnimalEntitySlot(slot)) {
                        static_cast<AnimalActor *>(nearby[0])->RespondToPush(facing, push_duration);
                        player->animal_push_timeout = PLAYER_ANIMAL_PUSH_TIMEOUT;
                    }
                }
            }
        }
    }

    i32 x_speed = player->x_speed_q16;
    y_speed = player->y_speed_q16;
    if (x_speed == 0 && y_speed == 0)
        return;

    i32 old_x = player->x_q16;
    i32 old_y = player->y_q16;
    i32 x = x_speed + old_x;
    i32 y = y_speed + old_y;
    if (x < 0) {
        x = 0;
    } else {
        i32 limit = world->GetMapPixelWidth(map_id) << 16;
        if (x > limit)
            x = limit;
    }
    if (y < 0) {
        y = 0;
    } else {
        i32 limit = world->GetMapPixelHeight(map_id) << 16;
        if (y > limit)
            y = limit;
    }

    if (static_cast<u8>(player->action_state - PLAYER_ACTION_JUMP) <= 1) {
        player->x_q16 = x;
        player->y_q16 = y;
    } else {
        MapTerrainView const & terrain = world->GetMapTerrain(map_id);
        terrain_bounds = player->GetBox();
        if (IsMapTerrainBoxBlocked(terrain, terrain_bounds)) {
            player->x_q16 = x;
            player->y_q16 = y;
        } else {
            // Preserve the evaluation order of the translated terrain bounds.
            Box next;
            i32 dx, dy;
            dx = (x >> 16) - (old_x >> 16);
            dy = (y >> 16) - (old_y >> 16);
            {
                i32 x1 = terrain_bounds.x1;
                i32 y1 = terrain_bounds.y1;
                i32 x2 = terrain_bounds.x2;
                i32 y2 = terrain_bounds.y2;
                Box * destination = &next;
                destination->x1 = dx + x1;
                destination->y1 = dy + y1;
                destination->x2 = dx + x2;
                destination->y2 = dy + y2;
            }
            {
                bool can_move = !IsMapTerrainBoxBlocked(terrain, next);
                if (can_move) {
                    player->x_q16 = x;
                    player->y_q16 = y;
                } else if (dx > 0) {
                    ResolvePlayerTerrainMovement(player, FACING_RIGHT, dx);
                } else if (dx < 0) {
                    ResolvePlayerTerrainMovement(player, FACING_LEFT, -dx);
                } else if (dy > 0) {
                    ResolvePlayerTerrainMovement(player, FACING_DOWN, dy);
                } else if (dy < 0) {
                    ResolvePlayerTerrainMovement(player, FACING_UP, -dy);
                }
            }
        }
    }

    if (static_cast<u8>(player->IsRidingHorse())) {
        AEntity * horse = world->GetEntity(ENTITY_FARM_HORSE);
        horse->x_q16 = player->x_q16;
        horse->y_q16 = player->y_q16;
    }
}

u32 PlayerActor::SelectActionAnimation()
{
    return SelectPlayerActionAnimation(*this);
}

static inline FieldRenderTileAttributes const * FindInteractionTile(
    MapTerrainView const & terrain, u32 x, u32 y)
{
    FieldRenderTileAttributes const * attributes = terrain.attributes;
    u32 width = terrain.width;
    if (attributes && x <= width && y <= terrain.height) {
        u8 const * indices = terrain.indices;
        u32 index = width * y + x;
        FieldRenderTileAttributes const * tile;
        if (indices)
            tile = attributes + indices[index];
        else
            tile = attributes + index;
        return tile;
    }
    return nullptr;
}

extern "C" void UpdateMountedPlayerInput(PlayerActor * player, HardwareInputState * input)
{
    HardwareKeySnapshot keys = {};
    u16 pressed = 0;
    if (input) {
        keys.value = input->held;
        pressed = input->pressed;
    }

    player->movement_mode = PLAYER_MOVE_STILL;
    if (!player->condition_action && (pressed & A_BUTTON)) {
        Location target = player->AEntity::GetLocation();
        switch (player->facing) {
        case FACING_UP:
            target.y -= PLAYER_INTERACTION_DISTANCE;
            break;
        case FACING_DOWN:
            target.y += PLAYER_INTERACTION_DISTANCE;
            break;
        case FACING_LEFT:
            target.x -= PLAYER_INTERACTION_DISTANCE;
            break;
        case FACING_RIGHT:
            target.x += PLAYER_INTERACTION_DISTANCE;
            break;
        }

        u32 map_id = player->location_map;
        GameObject * world = GetGameWorld(*player);
        MapTerrainView const & terrain = world->GetMapTerrain(map_id);
        u32 const x = target.x >> 3;
        u32 const y = target.y >> 3;
        FieldRenderTileAttributes const * tile = FindInteractionTile(terrain, x, y);
        if (tile && tile->fields.interaction_script_id) {
            GameSceneScriptRequest request;
            GetGameWorld(*player)->QueueScript(
                request.Assign(tile->fields.interaction_script_id, 0), SCRIPT_PRIORITY_HIGH);
            return;
        }
    }

    i8 dx = 0;
    i8 dy = 0;
    u8 direction = player->facing;
    if (player->condition_action || (pressed & (A_BUTTON | B_BUTTON))) {
        player->action_state = PLAYER_ACTION_DISMOUNT_HORSE;
    } else {
        HardwareKeySnapshot const captured = keys;
        u32 const vertical = captured.buttons.up | captured.buttons.down;
        u32 const left_or_vertical = captured.buttons.left | vertical;
        u32 const dpad = captured.buttons.right | left_or_vertical;
        if (captured.buttons.r | dpad) {
            if (keys.buttons.left)
                direction = FACING_LEFT;
            else if (keys.buttons.right)
                direction = FACING_RIGHT;
            else if (keys.buttons.up)
                direction = FACING_UP;
            else if (keys.buttons.down)
                direction = FACING_DOWN;

            switch (direction) {
            case FACING_LEFT:
                dx = -2;
                break;
            case FACING_RIGHT:
                dx = 2;
                break;
            case FACING_UP:
                dy = -2;
                break;
            case FACING_DOWN:
                dy = 2;
                break;
            }

            u32 const control_scheme = player->save_image->display_options.control_scheme;
            if (control_scheme == 0) {
                if (!keys.buttons.r) {
                    player->movement_mode = PLAYER_MOVE_WALK;
                } else {
                    player->movement_mode = PLAYER_MOVE_RUN;
                    dx *= 2;
                    dy *= 2;
                }
            } else if (!keys.buttons.r) {
                player->movement_mode = PLAYER_MOVE_RUN;
                dx *= 2;
                dy *= 2;
            } else {
                player->movement_mode = PLAYER_MOVE_WALK;
            }
        }
    }

    player->x_speed_q16 = dx * 0x10000;
    player->y_speed_q16 = dy * 0x10000;
    if (player->facing != direction)
        player->SetAnimFacing(direction);

    AActorEntity * horse = static_cast<AActorEntity *>(GetGameWorld(*player)->GetEntity(ENTITY_FARM_HORSE));
    if (horse->facing != direction)
        horse->SetAnimFacing(direction);
}

void PlayerActor::UpdateEmoteInput(HardwareInputState * input)
{
    u32 pressed = 0;
    if (input != nullptr)
        pressed = input->pressed;
    if (condition_action || (pressed & (A_BUTTON | B_BUTTON | DPAD_RIGHT | DPAD_LEFT
        | DPAD_UP | DPAD_DOWN | R_BUTTON | L_BUTTON))) {
        StopActorSpriteEffect(*this);
        action_state = PLAYER_ACTION_END_EMOTE;
        if (pressed & DPAD_LEFT) {
            if (facing != FACING_LEFT)
                SetAnimFacing(FACING_LEFT);
        } else if (pressed & DPAD_RIGHT) {
            if (facing != FACING_RIGHT)
                SetAnimFacing(FACING_RIGHT);
        } else if (pressed & DPAD_UP) {
            if (facing != FACING_UP)
                SetAnimFacing(FACING_UP);
        } else if (pressed & DPAD_DOWN) {
            if (facing != FACING_DOWN)
                SetAnimFacing(FACING_DOWN);
        }
    }
}

void PlayerActor::UpdateToolSelectionInput(HardwareInputState * input)
{
    GameSceneScriptRequest rucksack_request;
    GameSceneScriptRequest & request = rucksack_request;
    HardwareKeySnapshot held = { 0 };
    HardwareKeySnapshot pressed;
    pressed.value = 0;
    HardwareKeySnapshot repeated = { 0 };
    if (input) {
        held.value = input->held;
        pressed.value = input->pressed;
        repeated.value = input->repeated;
    }

    if (condition_action) {
        action_state = PLAYER_ACTION_IDLE;
    } else if (held.buttons.b | held.buttons.l) {
        if (repeated.buttons.up | repeated.buttons.left) {
            CycleSelectedTool(true);
        } else {
            bool reverse_direction = repeated.buttons.down | repeated.buttons.right;
            bool reverse_request = pressed.buttons.b | reverse_direction;
            if (pressed.buttons.l | reverse_request) {
                CycleSelectedTool(false);
                return;
            }
            u8 const * const pressed_bytes = pressed.bytes;
            if (pressed_bytes[0] & A_BUTTON) {
                GetGameWorld(*this)->QueueScript(
                    request.Assign(EventScript_1042_SystemMenu_OpenRucksackMenu, 0),
                    SCRIPT_PRIORITY_HIGH);
                action_state = PLAYER_ACTION_IDLE;
            } else if (pressed_bytes[1] & (R_BUTTON >> 8)) {
                action_state = PLAYER_ACTION_IDLE;
            }
        }
    } else {
        action_state = PLAYER_ACTION_IDLE;
    }
}

extern "C" void UpdatePlayerRucksackInput(PlayerActor * player, HardwareInputState * input)
{
    GameSceneScriptRequest chord_request;
    GameSceneScriptRequest rucksack_request;
    HardwareKeySnapshot held = { 0 };
    HardwareKeySnapshot pressed = { 0 };
    HardwareKeySnapshot repeated = { 0 };

    if (input != nullptr) {
        // Copy the two hardware halfwords into the low halves of the saved key words.
        memcpy(&held.value, &input->held, sizeof(input->held));
        memcpy(&pressed.value, &input->pressed, sizeof(input->pressed));
        repeated.value = input->repeated;
    }
    if (player->condition_action) {
        player->action_state = PLAYER_ACTION_IDLE;
    } else if (held.buttons.a | held.buttons.l) {
        if (repeated.buttons.up | repeated.buttons.left) {
            if (!IsHeldItemEmpty(&player->farmer->held_item))
                player->CycleRucksackWhileHolding(true);
            else
                player->CycleRucksackWhileEmptyHanded(true);
        } else {
            bool reverse_direction = (repeated.buttons.down | repeated.buttons.right);
            bool reverse_request = (pressed.buttons.a | reverse_direction);
            if (pressed.buttons.l | reverse_request) {
                if (!IsHeldItemEmpty(&player->farmer->held_item))
                    player->CycleRucksackWhileHolding(false);
                else
                    player->CycleRucksackWhileEmptyHanded(false);
                return;
            }
            if (pressed.buttons.b) {
                if (held.buttons.a && held.buttons.l) {
                    GetGameWorld(*player)->QueueScript(
                        chord_request.Assign(EventScript_1042_SystemMenu_OpenRucksackMenu, 0),
                        SCRIPT_PRIORITY_HIGH);
                    player->action_state = PLAYER_ACTION_IDLE;
                } else if (held.buttons.a) {
                    GetGameWorld(*player)->QueueScript(
                        rucksack_request.Assign(EventScript_1042_SystemMenu_OpenRucksackMenu, 0),
                        SCRIPT_PRIORITY_HIGH);
                    player->action_state = PLAYER_ACTION_IDLE;
                } else if (held.buttons.l) {
                    if (!IsHeldItemEmpty(&player->farmer->held_item)) {
                        if (!IsHeldItemWrapped(&player->farmer->held_item)
                            && player->farmer->held_item.GetKind() == HELD_ITEM_KIND_FOOD) {
                            Food food = GetHeldFood(&player->farmer->held_item);
                            player->ChangeStaminaAndFatigue(food.GetStaminaGain(), food.GetFatigueGain());
                            if (!food.IsDrink()) {
                                player->action_state = PLAYER_ACTION_EAT;
                                GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()
                                    ->Start(AUDIO_SFX_EAT);
                            } else {
                                player->action_state = PLAYER_ACTION_DRINK;
                                GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()
                                    ->Start(AUDIO_SFX_DRINK);
                            }
                            player->HideHeldGraphic();
                            ::ClearHeldItem(&player->farmer->held_item);
                        } else {
                            player->action_state = PLAYER_ACTION_IDLE;
                        }
                    } else {
                        player->CycleSelectedTool(false);
                    }
                }
            } else if (pressed.buttons.r) {
                player->action_state = PLAYER_ACTION_IDLE;
            }
        }
    } else {
        player->action_state = PLAYER_ACTION_IDLE;
    }
}

extern "C" void UpdatePlayerItemShortcutInput(PlayerActor * player, HardwareInputState * input)
{
    HardwareKeySnapshot held = { 0 };
    HardwareKeySnapshot pressed = { 0 };
    if (input != nullptr) {
        held.value = input->held;
        pressed.value = input->pressed;
    }

    if (player->condition_action) {
        player->action_state = PLAYER_ACTION_IDLE;
        return;
    }
    u8 const * held_bytes = held.bytes;
    if (held_bytes[1] & (L_BUTTON >> 8)) {
        if (pressed.buttons.up | pressed.buttons.left) {
            if (IsHeldItemEmpty(&player->farmer->held_item)) {
                player->action_state = PLAYER_ACTION_WHISTLE;
                player->whistle_targets = PLAYER_WHISTLE_DOG;
                GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_PLAYER_WHISTLE);
            } else {
                player->action_state = PLAYER_ACTION_IDLE;
            }
            return;
        }
        if (pressed.buttons.down | pressed.buttons.right) {
            if (IsHeldItemEmpty(&player->farmer->held_item)) {
                player->action_state = PLAYER_ACTION_WHISTLE;
                player->whistle_targets = PLAYER_WHISTLE_HORSE;
                GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_PLAYER_WHISTLE);
            } else {
                player->action_state = PLAYER_ACTION_IDLE;
            }
            return;
        }
        u8 const * pressed_bytes = pressed.bytes;
        if (pressed_bytes[0] & A_BUTTON) {
            if (IsHeldItemEmpty(&player->farmer->held_item))
                player->CycleRucksackWhileEmptyHanded(true);
            else
                player->CycleRucksackWhileHolding(true);
        } else if (pressed_bytes[0] & B_BUTTON) {
            if (IsHeldItemEmpty(&player->farmer->held_item)) {
                player->CycleSelectedTool(false);
            } else if (!IsHeldItemWrapped(&player->farmer->held_item)
                && player->farmer->held_item.GetKind() == HELD_ITEM_KIND_FOOD) {
                Food food = GetHeldFood(&player->farmer->held_item);
                player->ChangeStaminaAndFatigue(food.GetStaminaGain(), food.GetFatigueGain());
                if (!food.IsDrink()) {
                    player->action_state = PLAYER_ACTION_EAT;
                    GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_EAT);
                } else {
                    player->action_state = PLAYER_ACTION_DRINK;
                    GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_DRINK);
                }
                player->HideHeldGraphic();
                ClearHeldItem(&player->farmer->held_item);
            } else {
                player->action_state = PLAYER_ACTION_IDLE;
            }
        } else if (pressed_bytes[1] & (R_BUTTON >> 8)) {
            player->action_state = PLAYER_ACTION_IDLE;
        }
    } else if (IsHeldItemEmpty(&player->farmer->held_item)) {
        player->action_state = PLAYER_ACTION_WHISTLE;
        player->whistle_targets = PLAYER_WHISTLE_DOG | PLAYER_WHISTLE_HORSE;
        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_PLAYER_WHISTLE);
    } else {
        player->action_state = PLAYER_ACTION_IDLE;
    }
}

extern "C" void UpdatePlayerToolChargeInput(PlayerActor * player, HardwareInputState * input)
{
    HardwareKeySnapshot held = { 0 };
    HardwareKeySnapshot pressed = { 0 };
    if (input != nullptr) {
        held.value = input->held;
        pressed.value = input->pressed;
    }
    if (player->condition_action) {
        player->action_state = PLAYER_ACTION_IDLE;
        return;
    }
    // The held B key and the pressed L key occupy the same bit within
    // their respective bytes in a GBA key snapshot.
    u32 tool_key_bit = B_BUTTON;
    if (static_cast<u8>(held.value & tool_key_bit)) {
        if (IsHeldItemEmpty(&player->farmer->held_item))
            player->AdvanceToolCharge();

        u32 const vertical = pressed.buttons.up | pressed.buttons.down;
        u32 const left_or_vertical = pressed.buttons.left | vertical;
        u32 const direction_bits = pressed.buttons.right | left_or_vertical;
        if (direction_bits) {
            u8 const * direction_keys = pressed.bytes;
            if (direction_keys[0] & DPAD_LEFT) {
                if (player->facing != FACING_LEFT)
                    player->SetAnimFacing(FACING_LEFT);
            } else if (direction_keys[0] & DPAD_RIGHT) {
                if (player->facing != FACING_RIGHT)
                    player->SetAnimFacing(FACING_RIGHT);
            } else if (direction_keys[0] & DPAD_UP) {
                if (player->facing != FACING_UP)
                    player->SetAnimFacing(FACING_UP);
            } else if (direction_keys[0] & DPAD_DOWN) {
                if (player->facing != FACING_DOWN)
                    player->SetAnimFacing(FACING_DOWN);
            }
            return;
        }
        u32 const shoulder_keys = pressed.bytes[1];
        // The repeated AND keeps the Thumb copy on the mask shared by R and A.
        if ((shoulder_keys & (R_BUTTON >> 8)) & shoulder_keys) {
            player->action_state = PLAYER_ACTION_IDLE;
        } else if (pressed.buttons.a) {
            GameSceneScriptRequest rucksack_request;
            GetGameWorld(*player)->QueueScript(
                rucksack_request.Assign(EventScript_1042_SystemMenu_OpenRucksackMenu, 0),
                SCRIPT_PRIORITY_HIGH);
            player->action_state = PLAYER_ACTION_IDLE;
        } else {
            // Keep the L test in a separate register from the shared button mask.
            u32 switch_selected;
            do {
                switch_selected = tool_key_bit & shoulder_keys;
            } while (0);
            if (switch_selected) {
                if (IsHeldItemEmpty(&player->farmer->held_item)) {
                    player->CycleSelectedTool(false);
                } else if (!IsHeldItemWrapped(&player->farmer->held_item)
                    && player->farmer->held_item.GetKind() == HELD_ITEM_KIND_FOOD) {
                    Food food = GetHeldFood(&player->farmer->held_item);
                    player->ChangeStaminaAndFatigue(food.GetStaminaGain(), food.GetFatigueGain());
                    if (!food.IsDrink()) {
                        player->action_state = PLAYER_ACTION_EAT;
                        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_EAT);
                    } else {
                        player->action_state = PLAYER_ACTION_DRINK;
                        GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_DRINK);
                    }
                    player->HideHeldGraphic();
                    ClearHeldItem(&player->farmer->held_item);
                } else {
                    player->action_state = PLAYER_ACTION_IDLE;
                }
            }
        }
    } else {
        if (!IsHeldItemEmpty(&player->farmer->held_item)) {
            player->StoreHeldItemInRucksack();
        } else if (player->tool_action_kind == PLAYER_TOOL_ACTION_NONE) {
            player->action_state = PLAYER_ACTION_IDLE;
        } else if (player->tool_action_kind == PLAYER_TOOL_ACTION_RAISE) {
            player->BeginToolRaise();
        } else {
            ExecuteSelectedPlayerTool(player);
        }
        return;
    }
}

struct PrimaryActionFieldPickup {
    RucksackItem item;
    Location location;
};

// The interaction target uses a word-aligned copy of the packed position.
typedef Location PrimaryActionLocation ALIGN(4);

struct PrimaryActionInputFrame {
    MapTerrainView terrain;
    GameSceneScriptRequest rucksack_request;
    HardwareKeySnapshot pressed;
    Box front;
    Box front_query;
    Box mount_bounds;
    Box mount_query;
    Vec2 escape;
    Vec2 escape_step;
    Box adjusted_mount_bounds;
    u8 horse_product_storage[sizeof(Product)];
    u8 basket_product_storage[sizeof(Product)];
    u8 ball_article_storage[sizeof(Article)];
    GameSceneScriptRequest interaction;
};

static inline void RemovePickedUpAnimal(GameObject & world, u32 slot)
{
    AnimalActor * animal = static_cast<AnimalActor *>(world.GetEntity(slot));
    if (animal)
        animal->PauseMovement(60);
    world.RemoveEntity(slot);
}

extern "C" void UpdatePlayerPrimaryActionInput(PlayerActor * player, HardwareInputState * input)
{
    Location origin;

    // Reserve a reusable stack slot for mutually exclusive terrain and pickup temporaries.
    {
        MapTerrainView terrain;
    }

    PrimaryActionInputFrame frame;
    u32 held = 0;
    // Address the key snapshot directly to keep the initial store SP-relative.
    (&frame.pressed)->value = held;
    if (input != nullptr) {
        held = input->held;
        frame.pressed.value = input->pressed;
    }
    if (player->condition_action) {
        player->action_state = PLAYER_ACTION_IDLE;
        return;
    }
    if (held & A_BUTTON) {
        u8 const * pressed = frame.pressed.bytes;
        if (pressed[0] & B_BUTTON) {
            GetGameWorld(*player)->QueueScript(
                frame.rucksack_request.Assign(EventScript_1042_SystemMenu_OpenRucksackMenu, 0),
                SCRIPT_PRIORITY_HIGH);
            player->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        if (pressed[1] & (L_BUTTON >> 8)) {
            if (!IsHeldItemEmpty(&player->farmer->held_item))
                player->CycleRucksackWhileHolding(true);
            else
                player->CycleRucksackWhileEmptyHanded(false);
            return;
        }
        if (pressed[1] & (R_BUTTON >> 8))
            player->action_state = PLAYER_ACTION_IDLE;
        return;
    }

    player->action_state = PLAYER_ACTION_IDLE;
    GameObject * world = GetGameWorld(*player);
    Location const & location = *new (&origin) Location(player->AEntity::GetLocation());
    u32 facing = player->facing;
    new (&frame.front) Box(GetActorInteractionBounds(*player, facing));
    frame.front_query = frame.front;
    // Prepare the bounds argument before resolving the virtual call.
    Box const * front_query;
    do {
        front_query = &frame.front_query;
    } while (0);
    u32 slot = world->FindNearestOverlappingEntitySlot(location, *front_query);
    i32 script_id = EventScript_None;
    i32 handled = 0;
    switch (slot) {
    case ENTITY_FARM_HORSE:
        if (player->save_image->farm.GetHorse()->GetGrowthStage() == ANIMAL_PET_GROWTH_STAGE_ADULT) {
            if (IsHeldItemEmpty(&player->farmer->held_item)) {
                u32 map_id = player->location_map;
                MapTerrainView terrain(world->GetMapTerrain(map_id));
                i32 x = player->x_q16 >> 16;
                i32 y = player->y_q16 >> 16;
                Box * bounds = &frame.mount_bounds;
                bounds->x1 = x - 7;
                bounds->y1 = y - 9;
                bounds->x2 = x + 7;
                bounds->y2 = y + 5;
                frame.mount_query = frame.mount_bounds;
                if (static_cast<u8>(IsMapTerrainBoxBlocked(terrain, frame.mount_query) ^ 1) == 0) {
                    new (&frame.escape) Vec2(GetTerrainEscapeOffset(terrain, frame.mount_query));
                    frame.escape_step = frame.escape;
                    Vec2 const * step = &frame.escape_step;
                    x += step->x;
                    y += step->y;
                    Box * bounds = &frame.adjusted_mount_bounds;
                    bounds->x1 = x - 7;
                    bounds->y1 = y - 9;
                    bounds->x2 = x + 7;
                    bounds->y2 = y + 5;
                    if (static_cast<u8>(IsMapTerrainBoxBlocked(terrain, frame.adjusted_mount_bounds) ^ 1) == 0)
                        break;
                }

                i32 horse_x = static_cast<u32>(x) << 16;
                i32 horse_y = static_cast<u32>(y) << 16;
                HorseActor * horse = static_cast<HorseActor *>(world->GetEntity(ENTITY_FARM_HORSE));
                horse->BeginRiding();
                horse->x_q16 = horse_x;
                horse->y_q16 = horse_y;
                horse->x_speed_q16 = 0;
                horse->y_speed_q16 = 0;
                switch (player->facing) {
                case FACING_UP:
                    if (horse->facing != FACING_RIGHT)
                        horse->SetAnimFacing(FACING_RIGHT);
                    break;
                case FACING_DOWN:
                    if (horse->facing != FACING_LEFT)
                        horse->SetAnimFacing(FACING_LEFT);
                    break;
                case FACING_LEFT:
                    if (horse->facing != FACING_UP)
                        horse->SetAnimFacing(FACING_UP);
                    break;
                case FACING_RIGHT:
                    if (horse->facing != FACING_DOWN)
                        horse->SetAnimFacing(FACING_DOWN);
                    break;
                }
                i32 player_x = player->x_q16;
                player->mounting_velocity_x_q16 = (horse_x - player_x) / PLAYER_HORSE_MOUNT_FRAMES;
                i32 player_y = player->y_q16;
                player->mounting_velocity_y_q16 = (horse_y - player_y) / PLAYER_HORSE_MOUNT_FRAMES;
                player->x_speed_q16 = player->mounting_velocity_x_q16;
                player->y_speed_q16 = player->mounting_velocity_y_q16;
                handled = 1;
                player->action_state = PLAYER_ACTION_MOUNT_HORSE;
            } else {
                Product value = player->GetHeldProduct();
                Product * product = new (frame.horse_product_storage) Product(value);
                if (!product->GetPrice())
                    break;
                GameObject * current_world = GetGameWorld(*player);
                current_world->ShipProduct(*product);
                player->action_state = PLAYER_ACTION_USE_HELD_ITEM;
                handled = 1;
                HorseActor * horse = static_cast<HorseActor *>(current_world->GetEntity(ENTITY_FARM_HORSE));
                if (horse != nullptr) {
                    horse->PauseMovement(60);
                    StartActorSpriteEffect(*horse, ENTITY_EMOTE_HAPPY, false);
                }
                current_world->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_SHIPMENT_DEPOSIT);
            }
        } else {
            script_id = EventScript_0009_FarmEvent_Foal_Talk;
        }
        break;

    case ENTITY_FARM_DOG:
        if (!IsHeldItemEmpty(&player->farmer->held_item))
            break;
        RemovePickedUpAnimal(*GetGameWorld(*player), slot);
        player->PickUpDog();
        return;

    case ENTITY_BASKET:
        if (IsHeldItemEmpty(&player->farmer->held_item)) {
            GetGameWorld(*player)->RemoveEntity(slot);
            player->PickUpBasket();
            return;
        } else {
            Product value = player->GetHeldProduct();
            Product * product = new (frame.basket_product_storage) Product(value);
            if (!product->GetPrice())
                break;
            ShippingBasketEntity * basket = static_cast<ShippingBasketEntity *>(
                GetGameWorld(*player)->GetEntity(ENTITY_BASKET));
            u32 size = basket->contents->GetSize();
            u32 full = 0;
            if (size == ARRAY_COUNT(basket->contents->product_ids))
                full = 1;
            if (!full) {
                basket->AppendItem(*product);
                player->action_state = PLAYER_ACTION_USE_HELD_ITEM;
                handled = 1;
                GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_SHIPMENT_DEPOSIT);
            } else {
                script_id = EventScript_1041_SystemEvent_BasketFull;
            }
        }
        break;

    case ENTITY_ANIMAL_CHICKEN_SLOT_1:
    case ENTITY_ANIMAL_CHICKEN_SLOT_2:
    case ENTITY_ANIMAL_CHICKEN_SLOT_3:
    case ENTITY_ANIMAL_CHICKEN_SLOT_4:
    case ENTITY_ANIMAL_CHICKEN_SLOT_5:
    case ENTITY_ANIMAL_CHICKEN_SLOT_6:
    case ENTITY_ANIMAL_CHICKEN_SLOT_7:
    case ENTITY_ANIMAL_CHICKEN_SLOT_8:
        if (!IsHeldItemEmpty(&player->farmer->held_item))
            break;
        RemovePickedUpAnimal(*GetGameWorld(*player), slot);
        player->PickUpChicken(static_cast<u8>(slot - ENTITY_ANIMAL_CHICKEN_SLOT_1));
        return;

    case ENTITY_BARN_ANIMAL_SLOT_1:
    case ENTITY_BARN_ANIMAL_SLOT_2:
    case ENTITY_BARN_ANIMAL_SLOT_3:
    case ENTITY_BARN_ANIMAL_SLOT_4:
    case ENTITY_BARN_ANIMAL_SLOT_5:
    case ENTITY_BARN_ANIMAL_SLOT_6:
    case ENTITY_BARN_ANIMAL_SLOT_7:
    case ENTITY_BARN_ANIMAL_SLOT_8:
    case ENTITY_BARN_ANIMAL_SLOT_9:
    case ENTITY_BARN_ANIMAL_SLOT_10:
    case ENTITY_BARN_ANIMAL_SLOT_11:
    case ENTITY_BARN_ANIMAL_SLOT_12:
    case ENTITY_BARN_ANIMAL_SLOT_13:
    case ENTITY_BARN_ANIMAL_SLOT_14:
    case ENTITY_BARN_ANIMAL_SLOT_15:
    case ENTITY_BARN_ANIMAL_SLOT_16:
    {
        u32 barn_slot = slot - ENTITY_BARN_ANIMAL_SLOT_1;
        player->interacting_animal_index = barn_slot;
        Cow * cow = player->save_image->farm.barn.GetCow(barn_slot);
        script_id = EventScript_0013_FarmEvent_Sheep_InteractionStatus;
        if (cow != nullptr)
            script_id = EventScript_0008_FarmEvent_Cow_InteractionStatus;
        break;
    }

    case ENTITY_COOP_EGG_SLOT_1:
    case ENTITY_COOP_EGG_SLOT_2:
    case ENTITY_COOP_EGG_SLOT_3:
    case ENTITY_COOP_EGG_SLOT_4:
    case ENTITY_COOP_EGG_SLOT_5:
    case ENTITY_COOP_EGG_SLOT_6:
    case ENTITY_COOP_EGG_SLOT_7:
    case ENTITY_COOP_EGG_SLOT_8:
    {
        if (!IsHeldItemEmpty(&player->farmer->held_item))
            break;
        u32 egg_slot = slot - ENTITY_COOP_EGG_SLOT_1;
        Coop::Egg const * egg = player->save_image->farm.coop.GetEgg(egg_slot);
        if (egg == nullptr)
            break;
        u32 food_id = Livestock::GetEggFoodId(egg->quality);
        GetGameWorld(*player)->RemoveEntity(slot);
        player->save_image->farm.coop.RemoveEgg(egg_slot);
        RucksackItem item = Food(food_id);
        player->PickUpRucksackItem(item, false);
        return;
    }

    case ENTITY_BALL:
    {
        if (!IsHeldItemEmpty(&player->farmer->held_item))
            break;
        DogBallEntity * ball = static_cast<DogBallEntity *>(GetGameWorld(*player)->GetEntity(ENTITY_BALL));
        if (ball->IsInFlight())
            break;
        GetGameWorld(*player)->RemoveEntity(slot);

        // Take both addresses before constructing the ball to preserve the Thumb call sequence.
        u8 storage[sizeof(RucksackItem)] ALIGN(4);
        RucksackItem * item = reinterpret_cast<RucksackItem *>(storage);
        Article * article = reinterpret_cast<Article *>(frame.ball_article_storage);
        new (article) Article(ITEM_ARTICLE_BALL);
        new (item) RucksackItem(*article);
        player->PickUpRucksackItem(*item, false);
        return;
    }

    case WORLD_ENTITY_SLOT_COUNT:
        break;
    default:
    {
        GameObject * current_world = GetGameWorld(*player);
        AActorEntity * target = static_cast<AActorEntity *>(current_world->GetInteractionTarget(slot));
        if (target != nullptr)
            script_id = static_cast<u16>(target->GetInteractionScriptId());
        break;
    }
    }

    if (handled)
        return;
    if (!script_id) {
        PrimaryActionLocation point(location);

        // Keep separate branch targets so the coordinate updates share the original Thumb tail.
        i32 const direction = player->facing;
        if (direction == FACING_UP)
            goto tile_up;
        if (direction < FACING_LEFT) {
            if (direction == FACING_DOWN)
                goto tile_down;
        } else if (direction == FACING_LEFT) {
            goto tile_left;
        } else if (direction == FACING_RIGHT) {
            goto tile_right;
        }
        goto tile_ready;

tile_up:
        point.y -= PLAYER_INTERACTION_DISTANCE;
        goto tile_ready;
tile_down:
        point.y += PLAYER_INTERACTION_DISTANCE;
        goto tile_ready;
tile_left:
        point.x -= PLAYER_INTERACTION_DISTANCE;
        goto tile_ready;
tile_right:
        point.x += PLAYER_INTERACTION_DISTANCE;
tile_ready:
        u32 map_id = player->location_map;
        GameObject * current_world = GetGameWorld(*player);
        MapTerrainView * terrain =
            new (&frame.terrain) MapTerrainView(current_world->GetMapTerrain(map_id));

        u32 const x = point.x >> 3;
        u32 const y = point.y >> 3;
        FieldRenderTileAttributes const * tile = FindInteractionTile(*terrain, x, y);
        if (tile != nullptr)
            script_id = tile->fields.interaction_script_id;
    }
    if (script_id) {
        GetGameWorld(*player)->QueueScript(frame.interaction.Assign(script_id, 0), SCRIPT_PRIORITY_HIGH);
        player->action_state = PLAYER_ACTION_IDLE;
        return;
    }

    if (!IsHeldItemEmpty(&player->farmer->held_item)) {
        switch (CheckHeldItemPlacement(player)) {
        case HELD_ITEM_PLACEMENT_THROW:
            player->action_state = PLAYER_ACTION_THROW_ITEM;
            player->held_graphic.SetPosition(0, 0, 21 * 0x10000);
            switch (player->facing) {
            case FACING_LEFT:
                player->held_graphic.SetVelocity(-PLAYER_ITEM_THROW_SPEED_Q16, 0, 0);
                break;
            case FACING_RIGHT:
                player->held_graphic.SetVelocity(PLAYER_ITEM_THROW_SPEED_Q16, 0, 0);
                break;
            case FACING_UP:
                player->held_graphic.SetVelocity(0, -PLAYER_ITEM_THROW_SPEED_Q16, 0);
                break;
            case FACING_DOWN:
                player->held_graphic.SetVelocity(0, PLAYER_ITEM_THROW_SPEED_Q16, 0);
                break;
            }
            GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_THROW_ITEM);
            break;
        case HELD_ITEM_PLACEMENT_SET_DOWN:
            player->action_state = PLAYER_ACTION_PUT_DOWN;
            switch (player->facing) {
            case FACING_LEFT:
                player->held_graphic.SetPosition(-10 * 0x10000, 0, 12 * 0x10000);
                break;
            case FACING_RIGHT:
                player->held_graphic.SetPosition(10 * 0x10000, 0, 12 * 0x10000);
                break;
            case FACING_UP:
                player->held_graphic.SetPosition(0, -10 * 0x10000, 12 * 0x10000);
                break;
            case FACING_DOWN:
                player->held_graphic.SetPosition(0, 10 * 0x10000, 12 * 0x10000);
                break;
            }
            GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_THROW_ITEM);
            break;
        case HELD_ITEM_PLACEMENT_KEEP_HELD:
            break;
        case HELD_ITEM_PLACEMENT_THROW_DOG_BALL:
        {
            player->action_state = PLAYER_ACTION_THROW_DOG_BALL;
            player->HideHeldGraphic();
            ::ClearHeldItem(&player->farmer->held_item);
            Location * saved = &player->save_image->ball_location;
            Location position(player->AEntity::GetLocation());
            *saved = position;
            GetGameWorld(*player)->RebuildEntity(ENTITY_BALL);
            DogBallEntity * ball = static_cast<DogBallEntity *>(GetGameWorld(*player)->GetEntity(ENTITY_BALL));
            if (ball == nullptr)
                return;
            ball->Throw(player->facing);
            GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_THROW_ITEM);
            break;
        }
        }
    } else {
        i32 x = player->x_q16 >> 16;
        i32 y = player->y_q16 >> 16;
        switch (player->facing) {
        case FACING_UP:
            y -= PLAYER_INTERACTION_DISTANCE;
            break;
        case FACING_DOWN:
            y += PLAYER_INTERACTION_DISTANCE;
            break;
        case FACING_LEFT:
            x -= PLAYER_INTERACTION_DISTANCE;
            break;
        case FACING_RIGHT:
            x += PLAYER_INTERACTION_DISTANCE;
            break;
        }
        PrimaryActionFieldPickup pickup;
        GameObject * current_world = GetGameWorld(*player);
        current_world->PickUpItemAtLocation(*({
            u32 const map_id = player->location_map;
            // Keep the destination address live across the packed coordinate writes.
            Location * position;
            do {
                position = &pickup.location;
            } while (0);
            new (position) Location(map_id, x, y);
        }), pickup.item);
        if (!pickup.item.IsEmpty())
            player->PickUpRucksackItem(pickup.item, false);
    }
}

extern "C" void UpdateIdlePlayerInput(PlayerActor * player, HardwareInputState * input)
{
    u8 footstep_intervals[PLAYER_MOVE_COUNT];
    HardwareKeySnapshot pressed;
    HardwareKeySnapshot held;
    HeldItem * held_item;
    u16 * idle_frames;

    u8 & active = player->action_active;
    u32 reset = 0;
    active = reset;
    player->holding_tool = false;
    if (player->condition_action) {
        player->action_state = player->condition_action;
        player->empty_handed_idle_frames = reset;
        player->condition_action = reset;
        player->PrepareForScriptedAnimation();
        return;
    }
    if (IsActorTerrainBlocked(*player)) {
        player->action_state = PLAYER_ACTION_BACK_OUT_OF_BLOCKED_TILE;
        player->empty_handed_idle_frames = 0;
        return;
    }

    // Keep the held-item address in the original Thumb register.
    do {
        held_item = &player->farmer->held_item;
    } while (0);
    if (!static_cast<u8>(IsHeldItemEmpty(held_item)) &&
        held_item->GetKind() == HELD_ITEM_KIND_ACTOR_GRAPHIC) {
        i32 graphic_index = GetHeldActorGraphicIndex(held_item);
        switch (graphic_index) {
        case ICON_POWER_BERRY: {
            HardwareMusicPlayerSlot ** song_slot;
            HardwareMusicPlayerSlot ** song_end;
            {
                GameSceneSongPlayerPool const & pool = GetGameWorld(*player)->GetSongPlayerPool();
                song_slot = pool.begin;
                song_end = pool.end;
            }

            u8 * action_state = &player->action_state;
            idle_frames = &player->empty_handed_idle_frames;
            PlayerHeldGraphic * graphic = &player->held_graphic;
            u8 * action_timer = &player->action_timer;
            HardwareMusicPlayerSlot * sound;
            // Keep the first available slot and fallback on the same call path.
            while (song_slot != song_end) {
                if (!(*song_slot)->IsUnpaused()) {
                    sound = *song_slot;
                    goto play_item_sound;
                }
                song_slot++;
            }
            sound = song_end[-1];

        play_item_sound:
            sound->Start(AUDIO_SFX_ITEM_OBTAINED);
            ClearHeldItem(&player->farmer->held_item);
            graphic->SetPosition(-8 * 0x10000, 0, 17 * 0x10000);
            *action_state = PLAYER_ACTION_RAISE_BERRY;
            *idle_frames = 0;
            *action_timer = 120;
            return;
        }
        case ICON_FOOD_APPLE_PIE:
        case ICON_FOOD_CHEESE_CAKE:
        case ICON_FOOD_COOKIES:
        case ICON_MEAL_SNOW_CONE:
        case ICON_FOOD_PIZZA:
        case ICON_FOOD_BAKED_CORN:
        case ICON_FOOD_SALAD:
        case ICON_MEAL_BOX_LUNCH:
        case ICON_MEAL_SPAGHETTI: {
            u8 * state_field = &player->action_state;
            u32 reset_idle = 0;
            *state_field = PLAYER_ACTION_HOLD_FOOD;
            player->empty_handed_idle_frames = reset_idle;
            player->action_timer = 30;
            ClearHeldItem(&player->farmer->held_item);
            return;
        }
        case ICON_FOOD_WILD_GRAPE_JUICE:
        case ICON_MEAL_MILK:
        case ICON_FOOD_PINEAPPLE_JUICE:
        case ICON_MEAL_WATER: {
            u8 * state_field = &player->action_state;
            u32 reset_idle = 0;
            *state_field = PLAYER_ACTION_HOLD_DRINK;
            player->empty_handed_idle_frames = reset_idle;
            player->action_timer = 30;
            ClearHeldItem(&player->farmer->held_item);
            return;
        }
        }
    }

    if (player->movement_mode == PLAYER_MOVE_STILL && static_cast<u8>(IsHeldItemEmpty(held_item))) {
        {
            u16 elapsed = player->empty_handed_idle_frames;
            u32 idle_limit = 600;
            idle_frames = &player->empty_handed_idle_frames;
            if (elapsed > idle_limit) {
                player->action_state = PLAYER_ACTION_START_EMOTE;
                *idle_frames = 0;
                return;
            }
            ++*idle_frames;
        }
    } else {
        player->empty_handed_idle_frames = 0;
        idle_frames = &player->empty_handed_idle_frames;
    }

    u8 movement_or_interval = player->movement_mode;
    switch (movement_or_interval) {
    case PLAYER_MOVE_STILL:
        player->footstep_frames = 0;
        break;
    case PLAYER_MOVE_WALK:
    case PLAYER_MOVE_RUN:
        player->footstep_frames++;
        break;
    }

    held.value = 0;
    pressed.value = 0;
    if (input) {
        held.value = input->held;
        pressed.value = input->pressed;
    }
    player->movement_mode = PLAYER_MOVE_STILL;
    u8 const * pressed_bytes = pressed.bytes;
    if (pressed_bytes[0] & A_BUTTON) {
        player->action_state = PLAYER_ACTION_PRIMARY_INPUT;
        *idle_frames = 0;
    } else if (pressed_bytes[0] & B_BUTTON) {
        player->action_state = PLAYER_ACTION_CHARGE_TOOL;
        *idle_frames = 0;
        if (static_cast<u8>(IsHeldItemEmpty(&player->farmer->held_item)))
            player->InitializeToolCharge();
    } else if (pressed_bytes[1] & (L_BUTTON >> 8)) {
        player->action_state = PLAYER_ACTION_ITEM_SHORTCUT;
        *idle_frames = 0;
    } else {
        u32 const vertical = held.buttons.up | held.buttons.down;
        u32 const left_or_vertical = held.buttons.left | vertical;
        u32 const dpad = held.buttons.right | left_or_vertical;
        if (held.buttons.r | dpad) {
            u8 direction = player->facing;
            u8 previous_direction = direction;
            u8 const * held_bytes = held.bytes;
            if (held_bytes[0] & DPAD_LEFT)
                direction = FACING_LEFT;
            else if (held_bytes[0] & DPAD_RIGHT)
                direction = FACING_RIGHT;
            else if (held_bytes[0] & DPAD_UP)
                direction = FACING_UP;
            else if (held_bytes[0] & DPAD_DOWN)
                direction = FACING_DOWN;

            if (direction != previous_direction) {
                player->animal_push_timeout = 0;
                for (u32 entity_id = ENTITY_FARM_DOG; entity_id <= ENTITY_BARN_ANIMAL_SLOT_16; entity_id++) {
                    AnimalActor * animal = static_cast<AnimalActor *>(GetGameWorld(*player)->GetEntity(entity_id));
                    if (animal)
                        animal->StopBeingPushed();
                }
            }
            if (player->facing != direction)
                player->SetAnimFacing(direction);

            i8 horizontal_step;
            i8 vertical_step;
            switch (player->facing) {
            default:
            case FACING_LEFT:
                horizontal_step = -1;
                vertical_step = 0;
                break;
            case FACING_RIGHT:
                horizontal_step = 1;
                vertical_step = 0;
                break;
            case FACING_UP:
                horizontal_step = 0;
                vertical_step = -1;
                break;
            case FACING_DOWN:
                horizontal_step = 0;
                vertical_step = 1;
                break;
            }

            u32 const control_scheme = player->save_image->display_options.control_scheme;
            if (control_scheme == 0) {
                if (!held.buttons.r) {
                    player->movement_mode = PLAYER_MOVE_WALK;
                } else {
                    player->movement_mode = PLAYER_MOVE_RUN;
                    horizontal_step *= 2;
                    vertical_step *= 2;
                }
            } else if (!held.buttons.r) {
                player->movement_mode = PLAYER_MOVE_RUN;
                horizontal_step *= 2;
                vertical_step *= 2;
            } else {
                player->movement_mode = PLAYER_MOVE_WALK;
            }

            player->x_speed_q16 = horizontal_step * 0x10000;
            player->y_speed_q16 = vertical_step * 0x10000;
        }
    }

    memcpy(footstep_intervals, gPlayerFootstepIntervalsByMovementMode, sizeof(footstep_intervals));
    // Reuse the movement byte local for its footstep interval, as in the Thumb code.
    movement_or_interval = footstep_intervals[player->movement_mode];
    if (movement_or_interval && player->footstep_frames >= movement_or_interval) {
        player->footstep_frames = 0;
        if (GetGameWorld(*player)->CanLeaveFootprints(player->AEntity::GetLocation())) {
            if (player->visual_controller.Get())
                UpdatePlayerFootstepEffect(*static_cast<PlayerSpriteController *>(player->visual_controller.Get()));

            if (GetCalendarEffectiveSeason(player->save_image->clock.calendar) != SEASON_WINTER)
                GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_FOOTSTEP);
            else
                GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_FOOTSTEP_SNOW);
        } else {
            GetGameWorld(*player)->GetSongPlayerPool().FindAvailable()->Start(AUDIO_SFX_FOOTSTEP);
        }
    }

    bool const advance_pedometer = (player->animation_countdown == 0);
    if (advance_pedometer) {
        if (player->movement_mode == PLAYER_MOVE_WALK) {
            UpdatePlayerPedometer(*player);
            return;
        } else if (player->movement_mode == PLAYER_MOVE_RUN) {
            UpdatePlayerPedometer(*player);
            UpdatePlayerPedometer(*player);
        }
    }
}

namespace {
static inline void OrientToolOffset(PlayerOffset & offset, u8 facing)
{
    i32 x;
    switch (facing) {
    case FACING_DOWN:
        x = offset.x;
        offset.x = offset.y;
        offset.y = x;
        break;
    case FACING_UP:
        x = offset.x;
        offset.x = -offset.y;
        offset.y = -x;
        break;
    case FACING_LEFT:
        offset.x = -offset.x;
        break;
    }
}

static inline AnimalActor * GetToolTargetAnimal(PlayerActor & player)
{
    u32 id = player.selected_animal_entity_id;
    if (IsAnimalEntitySlot(id))
        return static_cast<AnimalActor *>(GetGameWorld(player)->GetEntity(id));
    return 0;
}

static inline Tool GetCurrentPlayerTool(PlayerActor const & player)
{
    return player.farmer->GetUpgradedTool(player.farmer->held_tool.GetTool());
}

static inline void AwardPlayerToolExperience(PlayerActor & player, i32 slot)
{
    if (!player.save_image->scripted_npc_control) {
        Farmer::ToolLevel & level = ::GetMutableFarmerToolLevel(*player.farmer, slot);
        ::AddToolUpgradeExperience(level, player.action_had_effect ? 100 : 50);
    }
}

// Keep the pool lookup inline here to preserve the action handler stack layout.
static inline HardwareMusicPlayerSlot * FindPlayerActionSoundSlot(GameObject * game)
{
    return game->GetSongPlayerPool().FindAvailable();
}

static inline void PositionCaughtFish(PlayerActor * self, i32 zero)
{
    switch (self->facing) {
    case FACING_LEFT:
        self->held_graphic.SetPosition(-0xa0000, zero, 0xc0000);
        break;
    case FACING_RIGHT:
        self->held_graphic.SetPosition(0xa0000, zero, 0xc0000);
        break;
    case FACING_UP:
        self->held_graphic.SetPosition(zero, -0xa0000, 0xc0000);
        break;
    case FACING_DOWN:
        self->held_graphic.SetPosition(zero, 0xa0000, 0xc0000);
        break;
    }
}

static inline void FinishPlayerJumpMotion(PlayerActor * self)
{
    switch (self->facing) {
    case FACING_LEFT ... FACING_RIGHT: {
        i32 p = self->x_q16;
        self->x_speed_q16 = ((i32)self->field_jump_landing_pixel * 65536) - p;
    } break;
    case FACING_DOWN ... FACING_UP: {
        i32 p = self->y_q16;
        self->y_speed_q16 = ((i32)self->field_jump_landing_pixel * 65536) - p;
    } break;
    }
}

static inline void AdvancePlayerJumpMotion(PlayerActor * self)
{
    switch (self->facing) {
    case FACING_LEFT ... FACING_RIGHT:
        self->x_speed_q16 = self->action_move_speed_q16;
        break;
    case FACING_DOWN ... FACING_UP:
        self->y_speed_q16 = self->action_move_speed_q16;
        break;
    }
}

static inline bool IsMiningMap(PlayerActor const * self)
{
    bool r = false;
    i32 map = self->location_map;
    if (map >= MAP_SPRING_MINE_FLOOR_0) {
        if (map <= MAP_LAKE_MINE_FLOOR_255)
            r = true;
    }
    return r;
}

static inline void GetToolTargetCoordinates(
    PlayerActor const * self, i32 distance, i32 & x, i32 & y)
{
    x = (self->x_q16 >> 16);
    y = (self->y_q16 >> 16);
    u8 dir = self->facing;
    switch (dir) {
    case FACING_UP:
        y -= distance;
        break;
    case FACING_DOWN:
        y += distance;
        break;
    case FACING_LEFT:
        x -= distance;
        break;
    case FACING_RIGHT:
        x += distance;
        break;
    }
}

static inline bool HasPlayerCaughtFish(FishingCatchResult const & result)
{
    if (result.power_berry || !result.item.IsEmpty())
        return true;
    return false;
}
}

void PlayerActor::UpdateAction(HardwareInputState * input, bool minute_advanced)
{
    u32 stopped = 0;
    this->x_speed_q16 = stopped;
    this->y_speed_q16 = stopped;
    // Keep the zero offset live across fishing and jump actions for register allocation.
    u32 position_byte_offset = 0;
    if (this->item_landing_input_delay) {
        --this->item_landing_input_delay;
        input = 0;
    }
    this->can_open_menu = stopped;

    switch (this->action_state) {
    case PLAYER_ACTION_IDLE:
        ::UpdateIdlePlayerInput(this, input);
        this->can_open_menu = this->action_state == PLAYER_ACTION_IDLE;
        break;
    case PLAYER_ACTION_PRIMARY_INPUT:
        ::UpdatePlayerPrimaryActionInput(this, input);
        break;
    case PLAYER_ACTION_CHARGE_TOOL:
        ::UpdatePlayerToolChargeInput(this, input);
        break;
    case PLAYER_ACTION_ITEM_SHORTCUT:
        ::UpdatePlayerItemShortcutInput(this, input);
        this->can_open_menu = this->action_state == PLAYER_ACTION_ITEM_SHORTCUT;
        break;
    case PLAYER_ACTION_RUCKSACK:
        ::UpdatePlayerRucksackInput(this, input);
        break;
    case PLAYER_ACTION_SELECT_TOOL:
        this->UpdateToolSelectionInput(input);
        break;
    case PLAYER_ACTION_EMOTE:
        this->UpdateEmoteInput(input);
        this->can_open_menu = this->action_state == PLAYER_ACTION_EMOTE;
        break;
    case PLAYER_ACTION_RIDE_HORSE:
        ::UpdateMountedPlayerInput(this, input);
        break;
    case PLAYER_ACTION_HOT_SPRING: {
        if (this->condition_action) {
            if (this->condition_action == PLAYER_ACTION_FATIGUE_MAX) {
                {
                    GameSceneScriptRequest request;
                    GetGameWorld(*this)->QueueScript(
                        request.Assign(EventScript_0703_SystemEvent_PlayerCollapseClinicRecovery, 0),
                        SCRIPT_PRIORITY_LOW);
                }
                this->condition_action = 0;
                this->PrepareForScriptedAnimation();
                break;
            }
            this->condition_action = 0;
        }
        if (input && ({
                u32 k = input->repeated;
                k & 1;
            })) {
            {
                GameSceneScriptRequest request;
                GetGameWorld(*this)->QueueScript(
                    request.Assign(
                        EventScript_0094_LocationTransition_ExitHotSpringBathingRoute, 0),
                    SCRIPT_PRIORITY_HIGH);
            }
            break;
        }
        if (this->action_timer)
            --this->action_timer;
        if (minute_advanced)
            this->ChangeStaminaAndFatigue(1, -1);
        break;
    }
    case PLAYER_ACTION_USE_HELD_ITEM: {
        if (!this->IsAnimationCountdownZero())
            break;
        this->action_state = PLAYER_ACTION_IDLE;
        Farmer * farmer = this->farmer;
        HeldItem * held = &farmer->held_item;
        if (!::IsHeldItemEmpty(held)) {
            if (held->GetKind() == HELD_ITEM_KIND_ARTICLE) {
                Article article = held->GetArticle();
                if (article.GetId() == 0x35)
                    this->farmer->ClearDogBallOwnership();
            }
            ::ClearHeldItem(&this->farmer->held_item);
        }
        this->HideHeldGraphic();
        break;
    }
    case PLAYER_ACTION_THROW_DOG_BALL:
        if (this->IsAnimationCountdownZero()) {
            this->action_state = PLAYER_ACTION_IDLE;
            this->presented_item_kind = HELD_ITEM_KIND_ARTICLE;
            this->presented_item_wrapped = 0;
            this->presented_item_id = ITEM_ARTICLE_BALL;
        }
        break;
    case PLAYER_ACTION_PUT_DOWN: {
        if (!this->IsAnimationCountdownZero())
            return;
        this->action_state = PLAYER_ACTION_IDLE;
        HeldItem * held_item = &this->farmer->held_item;
        i32 front_x, front_y;
        GetToolTargetCoordinates(this, 16, front_x, front_y);
        switch (held_item->GetKind()) {
        case HELD_ITEM_KIND_FOOD:
        case HELD_ITEM_KIND_ACTOR_GRAPHIC:
            break;
        case HELD_ITEM_KIND_ARTICLE: {
            Article article = held_item->GetArticle();
            ::ClearHeldItem(&this->farmer->held_item);
            GetGameWorld(*this)->PlaceFarmPlotArticle(
                Location(this->location_map, front_x, front_y), article);
            break;
        }
        case HELD_ITEM_KIND_DOG: {
            ::ClearHeldItem(&this->farmer->held_item);
            Dog * animal = &this->save_image->dog;
            Location target(this->location_map, front_x, front_y);
            ActorLocation location(target, 0);
            animal->SetLocation(location);
            const bool first_interaction = !animal->HasBeenTalkedTo();
            if (first_interaction) {
                animal->SetTalkedTo();
                animal->AddAffection(1);
            }
            GameObject * world = GetGameWorld(*this);
            world->RebuildEntity(ENTITY_FARM_DOG);
            AnimalActor * actor = static_cast<AnimalActor *>(world->GetEntity(ENTITY_FARM_DOG));
            if (actor) {
                if (this->IsNormalUpdateSuspended())
                    actor->SuspendNormalUpdates();
                else {
                    actor->PauseMovement(60);
                    if (first_interaction)
                        ::StartActorSpriteEffect(*actor, ENTITY_EMOTE_HEART, false);
                    FindPlayerActionSoundSlot(world)->Start(AUDIO_SFX_DOG_INTERACTION);
                }
            }
            break;
        }
        case HELD_ITEM_KIND_CHICKEN: {
            Chicken * animal;
            u32 chicken_slot = ::GetHeldChickenSlot(held_item);
            animal = this->save_image->farm.coop.GetChicken(chicken_slot);
            ::ClearHeldItem(&this->farmer->held_item);
            ActorLocation location(Location(this->location_map, front_x, front_y), 0);
            animal->SetLocation(location);
            const bool first_interaction = !animal->HasBeenTalkedTo();
            if (first_interaction) {
                animal->SetTalkedTo();
                animal->AddAffection(1);
            }
            GameObject * world = GetGameWorld(*this);
            u32 entity_id = chicken_slot + ENTITY_ANIMAL_CHICKEN_SLOT_1;
            world->RebuildEntity(entity_id);
            AnimalActor * actor = static_cast<AnimalActor *>(world->GetEntity(entity_id));
            if (actor) {
                if (this->IsNormalUpdateSuspended())
                    actor->SuspendNormalUpdates();
                else {
                    actor->PauseMovement(60);
                    if (animal->IsSick())
                        ::StartActorSpriteEffect(*actor, ENTITY_EMOTE_SKULL, false);
                    else if (animal->IsUnhappy())
                        ::StartActorSpriteEffect(*actor, ENTITY_EMOTE_THINKING, false);
                    else {
                        if (first_interaction)
                            ::StartActorSpriteEffect(*actor, ENTITY_EMOTE_HEART, false);
                        HardwareMusicPlayerSlot * sound = FindPlayerActionSoundSlot(world);
                        i32 sequence = animal->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_ADULT
                            ? AUDIO_SFX_CHICKEN_CLUCK : AUDIO_SFX_CHICK_CHIRP;
                        sound->Start(sequence);
                    }
                }
            }
            break;
        }
        case HELD_ITEM_KIND_BASKET: {
            ::ClearHeldItem(&this->farmer->held_item);
            ShippingBasketContents * target_index = &this->save_image->shipping_basket;
            Location target(this->location_map, front_x, front_y);
            target_index->SetLocation(target);
            GameObject * world = GetGameWorld(*this);
            world->RebuildEntity(ENTITY_BASKET);
            break;
        }
        }

        this->HideHeldGraphic();
        return;
    }
    case PLAYER_ACTION_THROW_ITEM: {
        PlayerHeldGraphic * graphic = &this->held_graphic;
        graphic->x_offset += graphic->x_velocity;
        graphic->y_offset += graphic->y_velocity;
        graphic->vertical_velocity -= 0x4aaa;
        i32 height = graphic->height + graphic->vertical_velocity;
        if (height > 0)
            graphic->height = height;
        else {
            graphic->height = 0;
            graphic->vertical_velocity = 0;
        }
        if (!this->IsAnimationCountdownZero())
            return;
        this->action_state = PLAYER_ACTION_IDLE;
        RucksackItem item = ::MakeRucksackItemFromHeldItem(&this->farmer->held_item);
        this->presented_item_kind = this->farmer->held_item.GetKind();
        this->presented_item_wrapped = ::IsHeldItemWrapped(&this->farmer->held_item);
        switch (this->presented_item_kind) {
        case HELD_ITEM_KIND_FOOD: {
            HeldItem * held_food = &this->farmer->held_item;
            Food food = ::GetHeldFood(held_food);
            this->presented_item_id = food.GetId();
            break;
        }
        case HELD_ITEM_KIND_ARTICLE: {
            Article article = this->farmer->held_item.GetArticle();
            this->presented_item_id = article.GetId();
            break;
        }
        }
        ::ClearHeldItem(&this->farmer->held_item);
        if (this->presented_item_kind == HELD_ITEM_KIND_ARTICLE && this->presented_item_id == ITEM_ARTICLE_BALL)
            this->farmer->ClearDogBallOwnership();
        this->HideHeldGraphic();
        i32 front_x = x_q16 >> 16;
        i32 front_y = y_q16 >> 16;
        u8 dir = facing;
        switch (dir) {
        case FACING_DOWN:
            front_y += PLAYER_ITEM_DROP_DISTANCE;
            break;
        case FACING_UP:
            front_y -= PLAYER_ITEM_DROP_DISTANCE;
            break;
        case FACING_LEFT:
            front_x -= PLAYER_ITEM_DROP_DISTANCE;
            break;
        case FACING_RIGHT:
            front_x += PLAYER_ITEM_DROP_DISTANCE;
            break;
        }
        Location target(this->location_map, front_x, front_y);
        GameObject * world = GetGameWorld(*this);
        this->item_landing_input_delay = world->ShowItemLanding(target, item);
        return;
    }
    case PLAYER_ACTION_RAISE_TOOL: {
        this->action_timer--;
        if (this->action_timer != 0)
            return;
        this->action_state = PLAYER_ACTION_IDLE;
        this->holding_tool = 1;
        this->HideHeldGraphic();
        Farmer * owner = this->farmer;
        Tool tool = owner->GetUpgradedTool(owner->held_tool.GetTool());
        switch (tool.GetId()) {
        case ITEM_TOOL_PEDOMETER:
            ::UpdatePlayerPedometer(*this);
            return;
        case ITEM_TOOL_TELEPORT_STONE: {
            if (::GetFarmerFatigue(*this->farmer) == 100)
                return;
            {
                GameSceneScriptRequest request;
                GetGameWorld(*this)->QueueScript(
                    request.Assign(EventScript_1059_SystemEvent_UseTeleportStone, 0),
                    SCRIPT_PRIORITY_HIGH);
            }
            return;
        }
        case ITEM_TOOL_BLUE_FEATHER: {
            Location target = this->AEntity::GetLocation();
            const Box & bounds = ::GetActorInteractionBounds(*this, this->facing);
            i32 target_index
                = GetGameWorld(*this)->FindNearestOverlappingEntitySlot(target, bounds);
            if ((u32)(target_index - 1) <= 0x29) {

                GameObject * world = GetGameWorld(*this);
                AActorEntity * actor = static_cast<AActorEntity *>(
                    world->GetInteractionTarget(target_index));
                if (!actor)
                    return;
                i32 script = actor->GetInteractionScriptId();
                if (script) {
                    {
                        GameSceneScriptRequest request;
                        GetGameWorld(*this)->QueueScript(request.Assign(script, 0), SCRIPT_PRIORITY_HIGH);
                    }
                }
                return;
            }
            bool lake_open = false;
            GameCalendar const & calendar = save_image->clock.calendar;
            u32 day = calendar.date.GetDay() + 1;
            GameTime time = calendar.time;
            Season season = calendar.date.GetSeason();
            if (season == SEASON_WINTER) {
                if (day == 1 && time.GetHour() < 6)
                    lake_open = true;
            } else if (season == SEASON_SPRING) {
                if (day > 1 || time.GetHour() >= 6)
                    lake_open = true;
            } else {
                lake_open = true;
            }
            if (!lake_open)
                return;

            u8 direction = this->facing;
            if ((target.x >= 288 && target.x <= 336 && target.y >= 352 && target.y <= 392
                    && direction != FACING_LEFT && direction != FACING_UP)
                || (target.x >= 239 && target.x <= 423 && target.y >= 476 && target.y <= 562
                    && direction != FACING_DOWN && direction != FACING_LEFT)
                || (target.x >= 424 && target.x <= 533 && target.y >= 476 && target.y <= 562
                    && direction != FACING_DOWN && direction != FACING_RIGHT)
                || (target.x >= 380 && target.x <= 423 && target.y >= 440 && target.y <= 475
                    && direction != FACING_UP && direction != FACING_RIGHT)
                || (target.x >= 424 && target.x <= 478 && target.y >= 440 && target.y <= 475
                    && direction != FACING_UP && direction != FACING_LEFT)) {
                {
                    GameSceneScriptRequest request;
                    GetGameWorld(*this)->QueueScript(
                        request.Assign(
                            EventScript_0857_LoveEvent_Kappa_Proposal, 0),
                        SCRIPT_PRIORITY_HIGH);
                }
            }
            return;
        }
        }
        return;
    }
    case PLAYER_ACTION_USE_TOOL: {
        bool in_mine;
        if (!this->IsAnimationCountdownZero())
            goto advance_cast_graphic;
        this->action_had_effect = false;
        in_mine = IsMiningMap(this);
        switch (this->tool_action_kind) {
        case PLAYER_TOOL_ACTION_SICKLE ... PLAYER_TOOL_ACTION_AXE:
        case PLAYER_TOOL_ACTION_HOE ... PLAYER_TOOL_ACTION_HAMMER: {
            this->SelectNearestAnimal(::gAnimalToolHitPredicate);
            AnimalActor * animal = GetToolTargetAnimal(*this);
            if (animal && animal->CanBeHit())
                animal->ReactToToolHit();
        }
        }
        {
            Tool tool = GetCurrentPlayerTool(*this);
            i32 entity_id = tool.GetId();
            switch (entity_id) {
            case ITEM_TOOL_AXE_CURSED:
                if (this->save_image->cursed_tools.AdvanceToolUses(ITEM_TOOL_AXE_CURSED)) {
                    Farmer * tool_owner = this->farmer;
                    Tool blessed_tool(ITEM_TOOL_AXE_BLESSED);
                    tool_owner->held_tool = ToolStack(blessed_tool, 1);
                    {
                        GameSceneScriptRequest request;
                        GetGameWorld(*this)->QueueScript(
                            request.Assign(
                                EventScript_1058_SystemEvent_CursedToolPurificationMessage, 0),
                            SCRIPT_PRIORITY_HIGH);
                    }
                }
                break;
            case ITEM_TOOL_FISHING_ROD_CURSED:
                if (this->save_image->cursed_tools.AdvanceToolUses(ITEM_TOOL_FISHING_ROD_CURSED)) {
                    Farmer * tool_owner = this->farmer;
                    Tool blessed_tool(ITEM_TOOL_FISHING_ROD_BLESSED);
                    tool_owner->held_tool = ToolStack(blessed_tool, 1);
                    {
                        GameSceneScriptRequest request;
                        GetGameWorld(*this)->QueueScript(
                            request.Assign(
                                EventScript_1058_SystemEvent_CursedToolPurificationMessage, 0),
                            SCRIPT_PRIORITY_HIGH);
                    }
                }
                break;
            }
        }
        switch (this->tool_action_kind) {
        case PLAYER_TOOL_ACTION_SICKLE: {
            this->tool_target.spiral.ranks = ::gPlayerToolSpiralRanks[0];
            this->tool_target.spiral.swing_step = 1;
            switch (this->tool_charge_level) {
            case TOOL_CHARGE_IRON:
                this->tool_target.spiral.rank = 3;
                this->tool_target.spiral.last_rank = 3;
                this->tool_target.spiral.swing_limit = 1;
                break;
            case TOOL_CHARGE_COPPER:
                this->tool_target.spiral.rank = 2;
                this->tool_target.spiral.last_rank = 4;
                this->tool_target.spiral.swing_limit = 1;
                break;
            case TOOL_CHARGE_SILVER:
                this->tool_target.spiral.rank = 0;
                this->tool_target.spiral.last_rank = 5;
                this->tool_target.spiral.swing_limit = 1;
                break;
            case TOOL_CHARGE_GOLD:
                this->tool_target.spiral.rank = 0;
                this->tool_target.spiral.last_rank = 8;
                this->tool_target.spiral.swing_limit = 1;
                break;
            case TOOL_CHARGE_MYSTRILE:
                this->tool_target.spiral.rank = 0;
                this->tool_target.spiral.last_rank = 0x18;
                this->tool_target.spiral.swing_limit = 2;
                break;
            case TOOL_CHARGE_CURSED_OR_BLESSED:
                this->tool_target.spiral.rank = 0;
                this->tool_target.spiral.last_rank = 0x50;
                this->tool_target.spiral.swing_limit = 3;
                break;
            case TOOL_CHARGE_MYTHIC:
                this->tool_target.spiral.rank = 0;
                this->tool_target.spiral.last_rank = 0xe0;
                this->tool_target.spiral.swing_limit = 4;
                break;
            }
            this->action_state = PLAYER_ACTION_CUT_GRASS;
            return;
        }
        case PLAYER_TOOL_ACTION_AXE: {
            if (this->tool_charge_level > TOOL_CHARGE_MYSTRILE)
                this->action_had_effect = GetGameWorld(*this)->UseAxeAcrossMap(this->location_map, this->tool_charge_level);
            else {
                i32 front_x, front_y;
                GetToolTargetCoordinates(this, 16, front_x, front_y);
                this->action_had_effect = GetGameWorld(*this)->UseAxeAtLocation(
                    Location(this->location_map, front_x, front_y), this->tool_charge_level);
            }
            AwardPlayerToolExperience(*this, Farmer::TOOL_SLOT_AXE);
            this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        case PLAYER_TOOL_ACTION_WATERING_CAN: {
            this->tool_target.rectangle.column = 0;
            this->tool_target.rectangle.row = 0;
            u8 const charge = this->tool_charge_level;
            switch (charge) {
            case TOOL_CHARGE_IRON:
                this->tool_target.rectangle.first_column = 1;
                this->tool_target.rectangle.first_row = 0;
                this->tool_target.rectangle.columns = 1;
                this->tool_target.rectangle.rows = 1;
                break;
            case TOOL_CHARGE_COPPER:
                this->tool_target.rectangle.first_column = 1;
                this->tool_target.rectangle.first_row = -1;
                this->tool_target.rectangle.columns = 1;
                this->tool_target.rectangle.rows = 3;
                break;
            case TOOL_CHARGE_SILVER:
                this->tool_target.rectangle.first_column = 1;
                this->tool_target.rectangle.first_row = -1;
                this->tool_target.rectangle.columns = 2;
                this->tool_target.rectangle.rows = 3;
                break;
            case TOOL_CHARGE_GOLD:
                this->tool_target.rectangle.first_column = 1;
                this->tool_target.rectangle.first_row = -1;
                this->tool_target.rectangle.columns = 3;
                this->tool_target.rectangle.rows = 3;
                break;
            case TOOL_CHARGE_MYSTRILE:
                this->tool_target.rectangle.first_column = 1;
                this->tool_target.rectangle.first_row = -2;
                this->tool_target.rectangle.columns = 3;
                this->tool_target.rectangle.rows = 5;
                break;
            case TOOL_CHARGE_CURSED_OR_BLESSED:
                this->tool_target.rectangle.first_column = 1;
                this->tool_target.rectangle.first_row = -6;
                this->tool_target.rectangle.columns = 6;
                this->tool_target.rectangle.rows = 13;
                break;
            case TOOL_CHARGE_MYTHIC:
                this->tool_target.rectangle.first_column = 1;
                this->tool_target.rectangle.first_row = -10;
                this->tool_target.rectangle.columns = 12;
                this->tool_target.rectangle.rows = 21;
                break;
            }
            this->action_state = PLAYER_ACTION_WATER_SOIL;
            return;
        }
        case PLAYER_TOOL_ACTION_HOE: {
            if (in_mine) {
                i32 front_x, front_y;
                GetToolTargetCoordinates(this, 16, front_x, front_y);
                u32 mined_item;
                this->action_had_effect = GetGameWorld(*this)->DigMineSoil(
                    Location(this->location_map, front_x, front_y), mined_item);
                AwardPlayerToolExperience(*this, Farmer::TOOL_SLOT_HOE);
                ::GivePlayerMineItem(this, mined_item);
                return;
            }
            this->tool_target.hoe.column = 0;
            this->hoe_coins = 0;
            this->hoe_power_berry = false;
            GetGameWorld(*this)->OnHoeSwingStart();
            this->tool_target.hoe.end_column =
                ::gPlayerToolEffectReachByChargeLevel[this->tool_charge_level];
            if (this->tool_charge_level <= TOOL_CHARGE_MYSTRILE) {
                this->tool_target.hoe.active_rows[0] = 0;
                this->tool_target.hoe.active_rows[1] = 0;
                this->tool_target.hoe.active_rows[2] = 1;
                this->tool_target.hoe.active_rows[3] = 0;
                this->tool_target.hoe.active_rows[4] = 0;
            } else if (this->tool_charge_level <= TOOL_CHARGE_CURSED_OR_BLESSED) {
                this->tool_target.hoe.active_rows[0] = 0;
                this->tool_target.hoe.active_rows[1] = 1;
                this->tool_target.hoe.active_rows[2] = 1;
                this->tool_target.hoe.active_rows[3] = 1;
                this->tool_target.hoe.active_rows[4] = 0;
            } else if (this->tool_charge_level <= TOOL_CHARGE_MYTHIC) {
                this->tool_target.hoe.active_rows[0] = 1;
                this->tool_target.hoe.active_rows[1] = 1;
                this->tool_target.hoe.active_rows[2] = 1;
                this->tool_target.hoe.active_rows[3] = 1;
                this->tool_target.hoe.active_rows[4] = 1;
            }
            this->action_state = PLAYER_ACTION_TILL_SOIL;
            return;
        }
        case PLAYER_TOOL_ACTION_HAMMER: {
            if (in_mine) {
                i32 front_x, front_y;
                GetToolTargetCoordinates(this, 16, front_x, front_y);
                u32 mined_item;
                this->action_had_effect = GetGameWorld(*this)->BreakMineRock(
                    Location(this->location_map, front_x, front_y), mined_item);
                AwardPlayerToolExperience(*this, Farmer::TOOL_SLOT_HAMMER);
                ::GivePlayerMineItem(this, mined_item);
                return;
            }
            if (this->tool_charge_level == TOOL_CHARGE_MYTHIC)
                this->action_had_effect = GetGameWorld(*this)->UseHammerAcrossMap(this->location_map, this->tool_charge_level);
            else if (this->tool_charge_level == TOOL_CHARGE_CURSED_OR_BLESSED) {
                for (i32 row = 0; row <= 8; row++)
                    for (i32 column = 0; column <= 8; column++) {
                        PlayerOffset target_offset;
                        target_offset.x = column + 1;
                        target_offset.y = row - 4;
                        OrientToolOffset(target_offset, this->facing);
                        this->action_had_effect
                            = (this->action_had_effect != 0)
                            | (GetGameWorld(*this)->UseHammerAtLocation(
                                   Location(this->location_map,
                                       (this->x_q16 >> 16) + target_offset.x * 16,
                                       (this->y_q16 >> 16) + target_offset.y * 16),
                                   this->tool_charge_level)
                                != 0);
                    }
            } else {
                i32 front_x, front_y;
                GetToolTargetCoordinates(this, 16, front_x, front_y);
                this->action_had_effect = GetGameWorld(*this)->UseHammerAtLocation(
                    Location(this->location_map, front_x, front_y), this->tool_charge_level);
            }
            AwardPlayerToolExperience(*this, Farmer::TOOL_SLOT_HAMMER);
            this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        case PLAYER_TOOL_ACTION_FISHING_ROD: {
            PlayerHeldGraphic & held_visual = this->held_graphic;
            held_visual.x_offset += held_visual.x_velocity;
            held_visual.y_offset += held_visual.y_velocity;
            held_visual.vertical_velocity -= 0x3829;
            i32 height = held_visual.height + held_visual.vertical_velocity;
            if (height > 0)
                held_visual.height = height;
            else {
                held_visual.height = 0;
                held_visual.vertical_velocity = 0;
            }
            u16 map_id = this->location_map;
            i32 front_x, front_y;
            front_x = this->x_q16 >> 16;
            front_y = this->y_q16 >> 16;
            {
                u8 direction = this->facing;
                switch (direction) {
                case FACING_DOWN:
                    front_y += 48;
                    break;
                case FACING_UP:
                    front_y -= 48;
                    break;
                case FACING_LEFT:
                    front_x -= 48;
                    break;
                case FACING_RIGHT:
                    front_x += 48;
                    break;
                }
            }
            GameObject * world = GetGameWorld(*this);
            MapTerrainView const & terrain = world->GetMapTerrain(map_id);
            FieldRenderTileAttributes const * tile
                = ::GetTerrainTile(terrain, front_x >> 3, front_y >> 3);
            if (tile && tile->fields.water) {
                FindPlayerActionSoundSlot(world)->Start(AUDIO_SFX_THROWN_ITEM_LANDS);
                u32 idle = PLAYER_ACTION_IDLE;
                this->fishing_elapsed_frames = 0;
                Location target(map_id, front_x, front_y);
                GameStateClock const * clock = world->GetClock();
                this->fishing_attempt = ::GetFishingAttemptParameters(target, clock->calendar.time);
                FishingCatchResult no_catch(::gText_NotAvailable);
                this->caught_fish = no_catch;
                if (!this->fishing_attempt.area
                    && !(this->save_image->event_state.kappa_daily_appearance_event_state)) {
                    i32 kappa_roll = (::rand() >> 4) & 255;
                    if (kappa_roll + static_cast<i32>(position_byte_offset >> 16 >> 16) <= 1) {
                        {
                            GameSceneScriptRequest request;
                            world->QueueScript(
                                request.Assign(
                                    EventScript_0826_NPCEvent_Kappa_DailyOfferingAppearance, 0),
                                SCRIPT_PRIORITY_HIGH);
                        }
                        this->action_state = idle;
                        this->HideHeldGraphic();
                        return;
                    }
                }
                this->action_state = PLAYER_ACTION_FISH_WAIT;
                this->SetHeldGraphic(ICON_FISHING_FLOAT_WAIT, 0);
                return;
            }
            FishingCatchResult no_catch(::gText_NotAvailable);
            this->caught_fish = no_catch;
            this->action_state = PLAYER_ACTION_REEL_IN;
            this->SetHeldGraphic(ICON_FISHING_FLOAT_AIRBORNE, 1);
            return;
        }
        case PLAYER_TOOL_ACTION_SEEDS: {
            Tool tool = GetCurrentPlayerTool(*this);
            if (tool.GetId() == 0x44) {
                for (i32 row = 0; row <= 2; row++)
                    for (i32 column = 0; column <= 2; column++) {
                        Tool seed_tool = GetCurrentPlayerTool(*this);
                        FieldPlotType crop = ::GetCropForSeed(seed_tool.GetId());
                        GetGameWorld(*this)->SowSeedsAt(
                            Location(this->location_map, (this->x_q16 >> 16) + column * 16 - 16,
                                (this->y_q16 >> 16) + row * 16 - 16),
                            crop);
                    }
            } else {
                Tool seed_tool = GetCurrentPlayerTool(*this);
                FieldPlotType crop = ::GetCropForSeed(seed_tool.GetId());
                for (i32 row = 0; row <= 2; row++)
                    for (i32 column = 0; column <= 2; column++) {
                        GetGameWorld(*this)->SowSeedsAt(
                            Location(this->location_map, (this->x_q16 >> 16) + column * 16 - 16,
                                (this->y_q16 >> 16) + row * 16 - 16),
                            crop);
                    }
            }
            this->farmer->held_tool.SubtractAmount(1);
            this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        case PLAYER_TOOL_ACTION_COW_POTION: {
            i32 script = 3;
            AnimalActor * animal = GetToolTargetAnimal(*this);
            if (animal && animal->CanReceiveCowMiraclePotion()) {
                Barn & barn = this->save_image->farm.barn;
                i32 pregnancy_stall = barn.GetFreePregnancyStall();
                if (pregnancy_stall >= 0) {
                    u32 animal_slot = (u32)this->selected_animal_entity_id - 0x36;
                    if (animal_slot <= 15) {
                        animal->StartCowPregnancy();
                        this->save_image->farm.barn.MoveToPregnancyStall(
                            pregnancy_stall, animal_slot);
                        this->interacting_animal_index = animal_slot;
                        script = 1;
                    }
                }
            }
            {
                GameSceneScriptRequest request;
                GetGameWorld(*this)->QueueScript(request.Assign(script, 0), SCRIPT_PRIORITY_HIGH);
            }
            this->farmer->held_tool.SubtractAmount(1);
            this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        case PLAYER_TOOL_ACTION_SHEEP_POTION: {
            i32 script = 3;
            AnimalActor * animal = GetToolTargetAnimal(*this);
            if (animal && animal->CanReceiveSheepMiraclePotion()) {
                Barn & barn = this->save_image->farm.barn;
                i32 pregnancy_stall = barn.GetFreePregnancyStall();
                if (pregnancy_stall >= 0) {
                    u32 animal_slot = (u32)this->selected_animal_entity_id - 0x36;
                    if (animal_slot <= 15) {
                        animal->StartSheepPregnancy();
                        this->save_image->farm.barn.MoveToPregnancyStall(
                            pregnancy_stall, animal_slot);
                        this->interacting_animal_index = animal_slot;
                        script = 1;
                    }
                }
            }
            {
                GameSceneScriptRequest request;
                GetGameWorld(*this)->QueueScript(request.Assign(script, 0), SCRIPT_PRIORITY_HIGH);
            }
            this->farmer->held_tool.SubtractAmount(1);
            this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        case PLAYER_TOOL_ACTION_MEDICINE: {
            i32 script = 3;
            AnimalActor * animal = GetToolTargetAnimal(*this);
            if (animal && animal->IsSick()) {
                animal->CureSickness();
                script = 2;
            }
            {
                GameSceneScriptRequest request;
                GetGameWorld(*this)->QueueScript(request.Assign(script, 0), SCRIPT_PRIORITY_HIGH);
            }
            this->farmer->held_tool.SubtractAmount(1);
            this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        case PLAYER_TOOL_ACTION_BRUSH: {
            AnimalActor * animal = GetToolTargetAnimal(*this);
            if (animal && animal->CanBeBrushed())
                animal->Brush();
            this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        case PLAYER_TOOL_ACTION_MILKER: {
            AnimalActor * animal = GetToolTargetAnimal(*this);
            if (animal && animal->CanBeMilked()) {
                u32 milk = Livestock::GetMilkFoodId(animal->Milk());
                this->SetHeldItem(RucksackItem(Food(milk)), 0);
            }
            if (::IsHeldItemEmpty(&this->save_image->farmer.held_item))
                this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        case PLAYER_TOOL_ACTION_CLIPPERS: {
            AnimalActor * animal = GetToolTargetAnimal(*this);
            if (animal && animal->CanBeSheared()) {
                u32 wool = Livestock::GetWoolArticleId(animal->Shear());
                this->SetHeldItem(RucksackItem(Article(wool)), 0);
            }
            if (::IsHeldItemEmpty(&this->save_image->farmer.held_item))
                this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        case PLAYER_TOOL_ACTION_BELL: {
            const Location & target = this->AEntity::GetLocation();
            for (u32 entity_id = 0x2b; entity_id <= 0x45; entity_id++) {
                GameObject * world = GetGameWorld(*this);
                AnimalActor * animal = static_cast<AnimalActor *>(
                    world->GetEntity(entity_id));
                if (animal)
                    animal->RespondToBell(target);
            }
            this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        default:
            this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
    advance_cast_graphic:
        if (this->tool_action_kind == PLAYER_TOOL_ACTION_FISHING_ROD) {
            PlayerHeldGraphic & held_visual = this->held_graphic;
            held_visual.x_offset += held_visual.x_velocity;
            held_visual.y_offset += held_visual.y_velocity;
            held_visual.vertical_velocity -= 0x3829;
            i32 height = held_visual.height + held_visual.vertical_velocity;
            if (height > 0)
                held_visual.height = height;
            else {
                held_visual.height = 0;
                held_visual.vertical_velocity = 0;
            }
        }
        return;
    }
    case PLAYER_ACTION_FISH_WAIT: {
        if (this->condition_action) {
            this->action_state = PLAYER_ACTION_REEL_IN;
            this->SetHeldGraphic(ICON_FISHING_FLOAT_AIRBORNE, 1);
            break;
        }
        if (input && ({
                u32 k = input->pressed;
                k & 2;
            })) {
            this->action_state = PLAYER_ACTION_REEL_IN;
            this->SetHeldGraphic(ICON_FISHING_FLOAT_AIRBORNE, 1);
            break;
        }
        if (!this->fishing_attempt.bite_delay_frames)
            break;
        if (++this->fishing_elapsed_frames != this->fishing_attempt.bite_delay_frames)
            break;
        this->fishing_elapsed_frames = 0;
        i32 chance = this->tool_charge_level == TOOL_CHARGE_MYTHIC ? 60 : 30;
        if (((::rand() >> 2) % 100) > chance)
            break;
        this->action_state = PLAYER_ACTION_FISH_BITE;
        this->SetHeldGraphic(ICON_FISHING_FLOAT_BITE, 0);
        ::StartActorSpriteEffect(*this, ENTITY_EMOTE_EXCLAMATION, false);
        this->action_had_effect = true;
        break;
    }
    case PLAYER_ACTION_FISH_BITE: {
        if (++this->fishing_elapsed_frames == this->fishing_attempt.reaction_window_frames) {
            this->fishing_elapsed_frames = 0;
            this->action_state = PLAYER_ACTION_FISH_WAIT;
            this->SetHeldGraphic(ICON_FISHING_FLOAT_WAIT, 0);
        }
        if (input && ({
                u32 k = input->pressed;
                k & 2;
            })) {
            FishingCatchResult event = ::SelectFishingCatch(
                this->fishing_attempt.area, this->tool_charge_level, this->save_image);
            this->caught_fish = event;
            this->action_state = PLAYER_ACTION_REEL_IN;
            this->SetHeldGraphic(ICON_FISHING_FLOAT_AIRBORNE, 1);
        }
        break;
    }
    case PLAYER_ACTION_REEL_IN: {
        if (!this->IsAnimationCountdownZero())
            return;
        this->HideHeldGraphic();
        AwardPlayerToolExperience(*this, Farmer::TOOL_SLOT_FISHING_ROD);
        if (HasPlayerCaughtFish(this->caught_fish)) {
            if (this->caught_fish.power_berry) {
                this->ObtainPowerBerry();
                return;
            }
            if (this->caught_fish.king_fish) {
                switch (this->caught_fish.king_fish_record) {
                default:
                case FISHING_RECORD_JAPANESE_HUCHEN:
                    ::SetHeldActorGraphicIndex(&this->farmer->held_item, ICON_KING_FISH_HELD_JAPANESE_HUCHEN);
                    break;
                case FISHING_RECORD_MONKFISH:
                    ::SetHeldActorGraphicIndex(&this->farmer->held_item, ICON_KING_FISH_HELD_MONKFISH);
                    break;
                case FISHING_RECORD_CATFISH:
                    ::SetHeldActorGraphicIndex(&this->farmer->held_item, ICON_KING_FISH_HELD_CATFISH);
                    break;
                case FISHING_RECORD_CARP:
                    ::SetHeldActorGraphicIndex(&this->farmer->held_item, ICON_KING_FISH_HELD_CARP);
                    break;
                case FISHING_RECORD_COELACANTH:
                    ::SetHeldActorGraphicIndex(&this->farmer->held_item, ICON_KING_FISH_HELD_COELACANTH);
                    break;
                case FISHING_RECORD_SQUID:
                    ::SetHeldActorGraphicIndex(&this->farmer->held_item, ICON_KING_FISH_HELD_SQUID);
                    break;
                }
                this->RefreshHeldItemGraphic();
                {
                    i32 horizontal_offset = 0;
                    this->action_state = PLAYER_ACTION_SHOW_CATCH;
                    PositionCaughtFish(this, horizontal_offset);
                }
                FindPlayerActionSoundSlot(GetGameWorld(*this))->Start(AUDIO_SFX_PICK_UP_ITEM);
                return;
            }
            if (!this->caught_fish.item.IsEmpty()) {
                ::SetHeldItemFromRucksack(&this->farmer->held_item, this->caught_fish.item);

                this->RefreshHeldItemGraphic();
                this->action_state = PLAYER_ACTION_SHOW_CATCH;
                PositionCaughtFish(this, 0);
                FindPlayerActionSoundSlot(GetGameWorld(*this))->Start(AUDIO_SFX_PICK_UP_ITEM);
                return;
            }
            this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        this->action_state = PLAYER_ACTION_IDLE;
        return;
    }
    case PLAYER_ACTION_SHOW_CATCH: {
        if (!this->IsAnimationCountdownZero())
            break;
        {
            GameSceneScriptRequest request;
            GetGameWorld(*this)->QueueScript(
                request.Assign(EventScript_1044_AchievementEvent_Fishing_MilestoneReward, 0),
                SCRIPT_PRIORITY_HIGH);
        }
        this->action_state = PLAYER_ACTION_IDLE;
        held_graphic.SetPosition(0, 0, PLAYER_HELD_HEIGHT_Q16);
        break;
    }
    case PLAYER_ACTION_TILL_SOIL: {
        GameObject * world = GetGameWorld(*this);
        for (u32 lane = 0; lane <= 4; lane++) {
            if (this->tool_target.hoe.active_rows[lane]) {
                PlayerOffset tile_offset;
                tile_offset.x = this->tool_target.hoe.column + 1;
                tile_offset.y = (i32)lane - 2;
                OrientToolOffset(tile_offset, this->facing);
                u32 map_id = this->location_map;
                Location target(map_id, (this->x_q16 >> 16) + tile_offset.x * 16,
                    (this->y_q16 >> 16) + tile_offset.y * 16);
                MapTerrainView const & terrain = world->GetMapTerrain(map_id);

                FieldRenderTileAttributes const * tile
                    = ::GetTerrainTile(terrain, target.x / 8, target.y / 8);
                if (!tile)
                    continue;
                if (tile->fields.blocks_movement || tile->fields.water) {
                    this->tool_target.hoe.active_rows[lane] = 0;
                    continue;
                }
                u32 dig_result = world->DigFarmSoil(target);
                if (dig_result == FIELD_TILL_POWER_BERRY && this->save_image->farm.HasFoundFieldPowerBerry())
                    dig_result = FIELD_TILL_SUCCESS;
                switch (dig_result) {
                case FIELD_TILL_NO_EFFECT:
                case FIELD_TILL_SUCCESS:
                case FIELD_TILL_MOLE:
                    break;
                case FIELD_TILL_COINS: {
                    i32 random_value = ::rand();
                    this->hoe_coins += random_value % 16 + 5;
                    break;
                }
                case FIELD_TILL_POWER_BERRY:
                    this->save_image->farm.MarkFieldPowerBerryFound();
                    this->hoe_power_berry = true;
                    break;
                }
                this->action_had_effect |= (dig_result != 0);
            }
        }
        ++this->tool_target.hoe.column;
        if (this->tool_target.hoe.column != this->tool_target.hoe.end_column)
            return;
        AwardPlayerToolExperience(*this, Farmer::TOOL_SLOT_HOE);
        if (this->hoe_power_berry)
            this->ObtainPowerBerry();
        else if (this->hoe_coins)
            ::GivePlayerMoney(this, this->hoe_coins);
        else
            this->action_state = PLAYER_ACTION_IDLE;
        world->SpawnPendingFarmMoles();
        return;
    }
    case PLAYER_ACTION_CUT_GRASS: {
        if (this->tool_target.spiral.swing_step != this->tool_target.spiral.swing_limit
            && this->IsAnimationCountdownZero())
            ++this->tool_target.spiral.swing_step;
        u8 const * ranks = this->tool_target.spiral.ranks;
        u8 const * ranks_end = ranks + 15 * 15;
        u8 const * rank_position
            = std::find(ranks, ranks_end, this->tool_target.spiral.rank);
        if (rank_position != ranks_end) {
            u32 index = rank_position - ranks;
            PlayerOffset tile_offset;
            tile_offset.x = index % 15 - 7;
            tile_offset.y = index / 15 - 7;
            OrientToolOffset(tile_offset, this->facing);
            Location target(this->location_map, (this->x_q16 >> 16) + tile_offset.x * 16,
                (this->y_q16 >> 16) + tile_offset.y * 16);
            this->action_had_effect
                = (this->action_had_effect != 0)
                | (GetGameWorld(*this)->UseSickleAtLocation(target) != 0);
        }
        if (this->tool_target.spiral.last_rank <= this->tool_target.spiral.rank) {
            AwardPlayerToolExperience(*this, Farmer::TOOL_SLOT_SICKLE);
            if (this->IsAnimationCountdownZero())
                this->action_state = PLAYER_ACTION_IDLE;
            else
                this->action_state = PLAYER_ACTION_FINISH_SICKLE_SWING;
        } else
            ++this->tool_target.spiral.rank;
        return;
    }
    case PLAYER_ACTION_FINISH_SICKLE_SWING:
        if (this->IsAnimationCountdownZero())
            this->action_state = PLAYER_ACTION_IDLE;
        break;
    case PLAYER_ACTION_REFILL_WATERING_CAN:
        if (PLAYER_ANIMATION_FINISHED(this)) {
            this->action_state = PLAYER_ACTION_IDLE;
            {
                u32 capacity = this->GetMaxWateringCanCapacity();
                ::SetWateringCanWater(*this->farmer, capacity);
            }
        }
        break;
    case PLAYER_ACTION_WATER_SOIL: {
        if (::GetWateringCanWater(*this->farmer) == 0) {
            AwardPlayerToolExperience(*this, Farmer::TOOL_SLOT_WATERING_CAN);
            this->action_state = PLAYER_ACTION_IDLE;
            return;
        }
        PlayerOffset water_offset;
        water_offset.x = this->tool_target.rectangle.first_column
            + this->tool_target.rectangle.column;
        water_offset.y = this->tool_target.rectangle.first_row
            + this->tool_target.rectangle.row;
        OrientToolOffset(water_offset, this->facing);
        this->action_had_effect
            = (this->action_had_effect != 0)
            | (static_cast<u8>(GetGameWorld(*this)->WaterFarmSoil(
                   Location(this->location_map, (this->x_q16 >> 16) + water_offset.x * 16,
                       (this->y_q16 >> 16) + water_offset.y * 16)))
                != 0);

        ::ConsumeWateringCanWater(*this->farmer, 1);
        if (++this->tool_target.rectangle.row != this->tool_target.rectangle.rows)
            return;
        if (++this->tool_target.rectangle.column == this->tool_target.rectangle.columns) {
            AwardPlayerToolExperience(*this, Farmer::TOOL_SLOT_WATERING_CAN);
            this->action_state = PLAYER_ACTION_IDLE;
        } else
            this->tool_target.rectangle.row = 0;
        return;
    }
    case PLAYER_ACTION_SHOW_SELECTED_TOOL:
        if (--this->action_timer == 0) {
            this->action_state = PLAYER_ACTION_SELECT_TOOL;
            this->HideHeldGraphic();
        }
        break;
    case PLAYER_ACTION_WHISTLE: {
        if (!PLAYER_ANIMATION_FINISHED(this))
            break;
        GameObject * game = GetGameWorld(*this);
        Location position = this->GetLocation();
        if (this->whistle_targets & PLAYER_WHISTLE_DOG) {
            DogActor * dog = static_cast<DogActor *>(game->GetEntity(ENTITY_FARM_DOG));
            if (dog)
                dog->RespondToCall(position);
        }
        if (this->whistle_targets & PLAYER_WHISTLE_HORSE) {
            HorseActor * horse = static_cast<HorseActor *>(game->GetEntity(ENTITY_FARM_HORSE));
            if (horse)
                horse->RespondToCall(position);
        }
        for (i32 i = ENTITY_LILLIA; i <= ENTITY_CHILD; ++i) {
            ANpcEntity * npc = static_cast<ANpcEntity *>(game->GetEntity(i));
            if (npc)
                ::PauseNpcNearLocation(*npc, position);
        }
        this->action_state = PLAYER_ACTION_IDLE;
        break;
    }
    case PLAYER_ACTION_STORE_ITEM:
        if (PLAYER_ANIMATION_FINISHED(this))
            this->action_state = PLAYER_ACTION_RUCKSACK;
        break;
    case PLAYER_ACTION_CYCLE_PUT_AWAY:
        if (PLAYER_ANIMATION_FINISHED(this)) {
            this->RefreshHeldItemGraphic();
            this->action_state = PLAYER_ACTION_CYCLE_TAKE_OUT;
            FindPlayerActionSoundSlot(GetGameWorld(*this))->Start(AUDIO_SFX_RUCKSACK_ITEM_TRANSFER);
        }
        break;
    case PLAYER_ACTION_CYCLE_TAKE_OUT:
        if (PLAYER_ANIMATION_FINISHED(this))
            this->action_state = PLAYER_ACTION_RUCKSACK;
        break;
    case PLAYER_ACTION_START_EMOTE:
        if (PLAYER_ANIMATION_FINISHED(this)) {
            this->action_state = PLAYER_ACTION_EMOTE;
            ::StartActorSpriteEffect(*this, ENTITY_EMOTE_SLEEP, true);
        }
        break;
    case PLAYER_ACTION_MOUNT_HORSE: {
        if (PLAYER_ANIMATION_FINISHED(this)) {
            HorseActor * horse = static_cast<HorseActor *>(
                GetGameWorld(*this)->GetEntity(ENTITY_FARM_HORSE));
            this->x_q16 = horse->x_q16;
            this->y_q16 = horse->y_q16;
            this->x_speed_q16 = 0;
            this->y_speed_q16 = 0;
            u32 facing = horse->facing;
            if (this->facing != facing)
                this->SetAnimFacing(facing);
            this->action_state = PLAYER_ACTION_RIDE_HORSE;
        } else {
            this->x_speed_q16 = this->mounting_velocity_x_q16;
            this->y_speed_q16 = this->mounting_velocity_y_q16;
        }
        break;
    }
    case PLAYER_ACTION_DISMOUNT_HORSE:
        if (PLAYER_ANIMATION_FINISHED(this)) {
            HorseActor * horse = static_cast<HorseActor *>(
                GetGameWorld(*this)->GetEntity(ENTITY_FARM_HORSE));
            horse->EndRiding();
            this->action_state = PLAYER_ACTION_IDLE;
        }
        break;
    case PLAYER_ACTION_PICK_UP:
        if (PLAYER_ANIMATION_FINISHED(this)) {
            i32 center;
            this->action_state = (center = 0);
            this->held_graphic.SetPosition(center, center, PLAYER_HELD_HEIGHT_Q16);
            ::CheckPlayerCollectionEvents(*this);
        }
        break;
    case PLAYER_ACTION_EAT:
    case PLAYER_ACTION_DRINK:
    case PLAYER_ACTION_END_EMOTE:
        if (PLAYER_ANIMATION_FINISHED(this))
            this->action_state = PLAYER_ACTION_IDLE;
        break;
    case PLAYER_ACTION_STAMINA_HALF:
    case PLAYER_ACTION_STAMINA_FIFTH:
    case PLAYER_ACTION_STAMINA_TWENTIETH:
    case PLAYER_ACTION_STAMINA_EMPTY:
    case PLAYER_ACTION_FATIGUE_HALF:
    case PLAYER_ACTION_FATIGUE_HIGH:
        if (PLAYER_ANIMATION_FINISHED(this))
            this->RestoreAfterScriptedAnimation();
        break;
    case PLAYER_ACTION_FATIGUE_MAX:
        if (PLAYER_ANIMATION_FINISHED(this)) {
            i32 event_context = 0;
            this->action_state = PLAYER_ACTION_WAIT_FOR_RECOVERY;
            {
                GameSceneScriptRequest request;
                GetGameWorld(*this)->QueueScript(
                    request.Assign(
                        EventScript_0703_SystemEvent_PlayerCollapseClinicRecovery, event_context),
                    SCRIPT_PRIORITY_LOW);
            }
        }
        break;
    case PLAYER_ACTION_JUMP_ON_HORSE: {
        if (PLAYER_ANIMATION_FINISHED(this)) {
            u32 stopped = PLAYER_MOVE_STILL;
            this->action_state = PLAYER_ACTION_RIDE_HORSE;
            this->movement_mode = stopped;
            FinishPlayerJumpMotion(this);
            ::UpdatePlayerPedometer(*this);
        }

        else
            AdvancePlayerJumpMotion(this);
        break;
    }
    case PLAYER_ACTION_JUMP: {
        i32 next;
        if (PLAYER_ANIMATION_FINISHED(this)) {
            this->action_state = PLAYER_ACTION_IDLE;
            this->movement_mode = PLAYER_MOVE_STILL;
            FinishPlayerJumpMotion(this);
            {
                PlayerHeldGraphic * held = &this->held_graphic;
                bool holding_graphic;
                // Keep the landing state in a separate register from the height.
                do {
                    holding_graphic = false;
                } while (0);
                if (held->state == PlayerHeldGraphic::VISIBLE)
                    holding_graphic = true;
                if (holding_graphic) {
                    next = PLAYER_HELD_HEIGHT_Q16;
                    held->height = next;
                }
            }
            ::UpdatePlayerPedometer(*this);
            break;
        }
        u32 const time = static_cast<u16>(this->animation_countdown);
        if (time <= PLAYER_JUMP_FRAMES)
            AdvancePlayerJumpMotion(this);
        {
            // Keep the state read separate from the cursor used to write the jump height.
            PlayerHeldGraphic & graphic = this->held_graphic;
            PlayerHeldGraphic * held;
            next = 0;
            {
                u8 state = graphic.state;
                held = reinterpret_cast<PlayerHeldGraphic *>(
                    position_byte_offset + reinterpret_cast<uptr>(&graphic));
                next = (state == PlayerHeldGraphic::VISIBLE);
            }
            if (next) {
                // Preserve the separate height and cursor registers in this animation.
                next = held->height + (reinterpret_cast<uptr>(this) >> 16 >> 16);
                i32 const old = next;
                switch (time) {
                case PLAYER_JUMP_FRAMES:
                case PLAYER_JUMP_DESCENT_FRAMES_LEFT:
                    next = PLAYER_HELD_JUMP_HEIGHT_Q16;
                    break;
                case PLAYER_JUMP_PEAK_FRAMES_LEFT:
                    next = PLAYER_HELD_JUMP_PEAK_Q16;
                    break;
                }
                if (next != old)
                    held->height = next;
            }
        }
        break;
    }
    case PLAYER_ACTION_EMPTY_BASKET:
        if (PLAYER_ANIMATION_FINISHED(this)) {
            this->RefreshHeldItemGraphic();
            this->action_state = PLAYER_ACTION_IDLE;
        }
        break;
    case PLAYER_ACTION_RAISE_BERRY:
        if (--this->action_timer == 0) {
            this->action_state = PLAYER_ACTION_SHOW_BERRY;
            this->action_timer = 30;
            held_graphic.SetPosition(0, 0, PLAYER_HELD_HEIGHT_Q16);
        }
        break;
    case PLAYER_ACTION_SHOW_BERRY:
        if (--this->action_timer == 0) {
            this->action_state = PLAYER_ACTION_EAT;
            this->HideHeldGraphic();
            FindPlayerActionSoundSlot(GetGameWorld(*this))->Start(AUDIO_SFX_EAT);
        }
        break;
    case PLAYER_ACTION_RECEIVE_MONEY:
        if (PLAYER_ANIMATION_FINISHED(this)) {
            this->action_state = PLAYER_ACTION_SHOW_MONEY;
            this->action_timer = 30;
        }
        break;
    case PLAYER_ACTION_SHOW_MONEY:
        if (--this->action_timer == 0) {
            this->action_state = PLAYER_ACTION_STORE_MONEY;
            FindPlayerActionSoundSlot(GetGameWorld(*this))->Start(AUDIO_SFX_RUCKSACK_ITEM_TRANSFER);
            this->HideHeldGraphic();
            return;
        }
        break;
    case PLAYER_ACTION_STORE_MONEY:
        if (PLAYER_ANIMATION_FINISHED(this))
            this->action_state = PLAYER_ACTION_IDLE;
        break;
    case PLAYER_ACTION_RAISE_FOOD:
        if (PLAYER_ANIMATION_FINISHED(this)) {
            this->action_state = PLAYER_ACTION_HOLD_FOOD;
            this->action_timer = 30;
        }
        break;
    case PLAYER_ACTION_HOLD_FOOD:
        if (--this->action_timer == 0) {
            FindPlayerActionSoundSlot(GetGameWorld(*this))->Start(AUDIO_SFX_EAT);
            this->held_graphic.state = PlayerHeldGraphic::HIDDEN;
            this->action_state = PLAYER_ACTION_EAT;
        }
        break;
    case PLAYER_ACTION_RAISE_DRINK:
        if (PLAYER_ANIMATION_FINISHED(this)) {
            this->action_state = PLAYER_ACTION_HOLD_DRINK;
            this->action_timer = 30;
        }
        break;
    case PLAYER_ACTION_HOLD_DRINK:
        if (--this->action_timer == 0) {
            FindPlayerActionSoundSlot(GetGameWorld(*this))->Start(AUDIO_SFX_DRINK);
            this->held_graphic.state = PlayerHeldGraphic::HIDDEN;
            this->action_state = PLAYER_ACTION_DRINK;
        }
        break;
    case PLAYER_ACTION_RECEIVE_TOOL:
        if (--this->action_timer == 0) {
            ::CheckPlayerCollectionEvents(*this);
            this->RestoreAfterScriptedAnimation();
        }
        break;
    case PLAYER_ACTION_BACK_OUT_OF_BLOCKED_TILE: {
        if (::IsActorTerrainBlocked(*this)) {
            u8 facing = this->facing;
            switch (facing) {
            case FACING_DOWN:
                this->y_speed_q16 = static_cast<u32>(-65536);
                break;
            case FACING_UP:
                this->y_speed_q16 = 65536;
                break;
            case FACING_RIGHT:
                this->x_speed_q16 = static_cast<u32>(-65536);
                break;
            case FACING_LEFT:
                this->x_speed_q16 = 65536;
                break;
            }
            break;
        }
        this->action_state = PLAYER_ACTION_IDLE;
        break;
    }
    case PLAYER_ACTION_WAIT_FOR_RECOVERY:
        stopped = 0;
        break;
    }
    return;
}

void PlayerSpriteController::RequestPaletteRefresh()
{
    palette_refresh_requested = 1;
}

void PlayerSpriteController::SetActorResource(u32 index)
{
    held_actor_sprite.SetResource(entity->GetGameObject()->GetActorAnimationArchive(), index);
}

void PlayerSpriteController::SetItemResource(u32 index)
{
    held_actor_sprite.SetResource(entity->GetGameObject()->GetObjectIconArchive(), index);
}

AnimalActor * PlayerActor::GetSelectedAnimal() const
{
    u32 entity_id = selected_animal_entity_id;
    if (IsAnimalEntitySlot(entity_id))
        return static_cast<AnimalActor *>(GetGameObject()->GetEntity(entity_id));
    return nullptr;
}

u32 PlayerActor::IsActionTargetEntityId(u32 entity_id) const
{
    return IsAnimalEntitySlot(entity_id);
}

void PlayerActor::OrientOffset(PlayerOffset & offset, i32 facing) const
{
    i32 x;
    switch (facing) {
    case FACING_DOWN: {
        x = offset.x;
        offset.x = offset.y;
        offset.y = x;
        break;
    }
    case FACING_UP: {
        x = offset.x;
        offset.x = -offset.y;
        offset.y = -x;
        break;
    }
    case FACING_LEFT:
        offset.x = -offset.x;
        break;
    }
}

PlayerHeldGraphic * PlayerActor::GetHeldGraphic()
{
    return &held_graphic;
}

u8 PlayerActor::GetUseOutfitPalette() const
{
    return use_outfit_palette;
}

u8 PlayerActor::GetUpdateSuspended() const
{
    return update_suspended;
}

void PlayerActor::SetUpdateSuspended(u8 suspended)
{
    update_suspended = suspended;
}

FishingCatchResult const * PlayerActor::GetCaughtFish()
{
    return &caught_fish;
}

u8 PlayerActor::CanOpenMenu() const
{
    return can_open_menu;
}

i32 PlayerActor::IsPresentedItemGiftWrapped()
{
    return presented_item_wrapped;
}

i32 PlayerActor::GetPresentedItemId()
{
    return presented_item_id;
}

i32 PlayerActor::GetPresentedItemKind()
{
    return presented_item_kind;
}

i32 PlayerActor::GetInteractingAnimalIndex()
{
    return interacting_animal_index;
}

bool PlayerActor::IsHoldingTool()
{
    return holding_tool;
}

bool PlayerActor::IsRidingHorse() const
{
    bool riding = false;
    if (action_state == PLAYER_ACTION_RIDE_HORSE || action_state == PLAYER_ACTION_JUMP_ON_HORSE)
        riding = true;
    return riding;
}

u8 PlayerActor::IsActionActive() const
{
    return action_active;
}

Box GetMountedPlayerBounds(i32 x, i32 y)
{
    return Box(-7, -9, 7, 5, x, y);
}
