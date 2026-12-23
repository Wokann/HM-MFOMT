#ifndef PLAYER_ACTOR_HH
#define PLAYER_ACTOR_HH

#include "constants/field.h"
#include "player_actor_lifetimes.hh"
#include "fishing.hh"

struct PlayerOffset {
    i32 x;
    i32 y;
};

struct RucksackItem;
struct Article;
struct Food;
struct Product;
struct GameStateSaveImage;
struct Farmer;
struct MapTerrainView;
struct AnimalActor;
typedef bool (AnimalActor::*AnimalInteractionPredicate)() const;

enum {
    PLAYER_STEP_CORNER_COUNT = 4,
    PLAYER_TERRAIN_TILE_PIXELS = 8,
    PLAYER_SLIDE_PROBE_PIXELS = 8,
    PLAYER_MAX_SLIDE_BEFORE_JUMP = 3,
    PLAYER_ANIMAL_PUSH_MAX_FRAMES = 90,
    PLAYER_ANIMAL_PUSH_TIMEOUT = 8,
    PLAYER_HORSE_MOUNT_FRAMES = 24,
    PLAYER_HORSE_JUMP_FRAMES = 12,
    PLAYER_JUMP_FRAMES = 16,
    PLAYER_JUMP_PEAK_FRAMES_LEFT = 12,
    PLAYER_JUMP_DESCENT_FRAMES_LEFT = 4,
    PLAYER_HELD_HEIGHT_Q16 = 21 << 16,
    PLAYER_HELD_JUMP_HEIGHT_Q16 = 29 << 16,
    PLAYER_HELD_JUMP_PEAK_Q16 = 33 << 16,
    PLAYER_INTERACTION_DISTANCE = 16,
    PLAYER_ITEM_DROP_DISTANCE = 20,
    PLAYER_ITEM_THROW_SPEED_Q16 = 0x1AAAA,
    PLAYER_TOOL_ICON_NO_OVERRIDE = 0xFFFF,
};

// Keep the countdown test local to the action to preserve Thumb spill order.
#define PLAYER_ANIMATION_FINISHED(actor) \
    ({ \
        bool finished = false; \
        if ((actor)->animation_countdown == 0) \
            finished = true; \
        finished; \
    })

enum HeldItemPlacement {
    HELD_ITEM_PLACEMENT_THROW,
    HELD_ITEM_PLACEMENT_SET_DOWN,
    HELD_ITEM_PLACEMENT_KEEP_HELD,
    HELD_ITEM_PLACEMENT_THROW_DOG_BALL,
};

enum PlayerMovementMode {
    PLAYER_MOVE_STILL = 0,
    PLAYER_MOVE_WALK = 1,
    PLAYER_MOVE_RUN = 2,
    PLAYER_MOVE_COUNT,
};

enum PlayerToolActionKind {
    PLAYER_TOOL_ACTION_SICKLE = 0,
    PLAYER_TOOL_ACTION_AXE = 1,
    PLAYER_TOOL_ACTION_WATERING_CAN = 2,
    PLAYER_TOOL_ACTION_HOE = 3,
    PLAYER_TOOL_ACTION_HAMMER = 4,
    PLAYER_TOOL_ACTION_FISHING_ROD = 5,
    PLAYER_TOOL_ACTION_COW_POTION = 6,
    PLAYER_TOOL_ACTION_SHEEP_POTION = 7,
    PLAYER_TOOL_ACTION_SEEDS = 8,
    PLAYER_TOOL_ACTION_BRUSH = 9,
    PLAYER_TOOL_ACTION_MILKER = 10,
    PLAYER_TOOL_ACTION_CLIPPERS = 11,
    PLAYER_TOOL_ACTION_BELL = 12,
    PLAYER_TOOL_ACTION_MEDICINE = 13,
    PLAYER_TOOL_ACTION_RAISE = 14,
    PLAYER_TOOL_ACTION_NONE = 15,
    CHARGEABLE_TOOL_COUNT = PLAYER_TOOL_ACTION_FISHING_ROD + 1,
};

enum PlayerActionState {
    PLAYER_ACTION_IDLE = 0,
    PLAYER_ACTION_PRIMARY_INPUT = 1,
    PLAYER_ACTION_CHARGE_TOOL = 2,
    PLAYER_ACTION_ITEM_SHORTCUT = 3,
    PLAYER_ACTION_RUCKSACK = 4,
    PLAYER_ACTION_SELECT_TOOL = 5,
    PLAYER_ACTION_EMOTE = 6,
    PLAYER_ACTION_RIDE_HORSE = 7,
    PLAYER_ACTION_HOT_SPRING = 8,
    PLAYER_ACTION_USE_TOOL = 9,
    PLAYER_ACTION_RAISE_TOOL = 10,
    PLAYER_ACTION_THROW_ITEM = 11,
    PLAYER_ACTION_THROW_DOG_BALL = 12,
    PLAYER_ACTION_PUT_DOWN = 13,
    PLAYER_ACTION_USE_HELD_ITEM = 14,
    PLAYER_ACTION_EAT = 15,
    PLAYER_ACTION_DRINK = 16,
    PLAYER_ACTION_PICK_UP = 17,
    PLAYER_ACTION_STORE_ITEM = 18,
    PLAYER_ACTION_CYCLE_PUT_AWAY = 19,
    PLAYER_ACTION_CYCLE_TAKE_OUT = 20,
    PLAYER_ACTION_SHOW_SELECTED_TOOL = 21,
    PLAYER_ACTION_WHISTLE = 22,
    PLAYER_ACTION_START_EMOTE = 23,
    PLAYER_ACTION_END_EMOTE = 24,
    PLAYER_ACTION_TILL_SOIL = 25,
    PLAYER_ACTION_WATER_SOIL = 26,
    PLAYER_ACTION_REFILL_WATERING_CAN = 27,
    PLAYER_ACTION_CUT_GRASS = 28,
    PLAYER_ACTION_FINISH_SICKLE_SWING = 29,
    PLAYER_ACTION_FISH_WAIT = 30,
    PLAYER_ACTION_FISH_BITE = 31,
    PLAYER_ACTION_REEL_IN = 32,
    PLAYER_ACTION_SHOW_CATCH = 33,
    PLAYER_ACTION_MOUNT_HORSE = 34,
    PLAYER_ACTION_DISMOUNT_HORSE = 35,
    PLAYER_ACTION_STAMINA_HALF = 36,
    PLAYER_ACTION_STAMINA_FIFTH = 37,
    PLAYER_ACTION_STAMINA_TWENTIETH = 38,
    PLAYER_ACTION_STAMINA_EMPTY = 39,
    PLAYER_ACTION_FATIGUE_HALF = 40,
    PLAYER_ACTION_FATIGUE_HIGH = 41,
    PLAYER_ACTION_FATIGUE_MAX = 42,
    PLAYER_ACTION_WAIT_FOR_RECOVERY = 43,
    PLAYER_ACTION_JUMP = 44,
    PLAYER_ACTION_JUMP_ON_HORSE = 45,
    PLAYER_ACTION_EMPTY_BASKET = 46,
    PLAYER_ACTION_RAISE_BERRY = 47,
    PLAYER_ACTION_SHOW_BERRY = 48,
    PLAYER_ACTION_RECEIVE_MONEY = 49,
    PLAYER_ACTION_SHOW_MONEY = 50,
    PLAYER_ACTION_STORE_MONEY = 51,
    PLAYER_ACTION_RECEIVE_TOOL = 52,
    PLAYER_ACTION_BACK_OUT_OF_BLOCKED_TILE = 53,
    PLAYER_ACTION_RAISE_FOOD = 54,
    PLAYER_ACTION_RAISE_DRINK = 55,
    PLAYER_ACTION_HOLD_FOOD = 56,
    PLAYER_ACTION_HOLD_DRINK = 57,
};

enum PlayerWhistleTarget {
    PLAYER_WHISTLE_DOG = 1,
    PLAYER_WHISTLE_HORSE = 2,
};

// Q16 offsets, planar velocity and vertical motion of the held graphic.
struct PlayerHeldGraphic
{
    enum State {
        HIDDEN = 0,
        VISIBLE = 1,
    };

    u8 state;
    u8 shadow_visible;
    i32 x_offset;
    i32 y_offset;
    i32 x_velocity;
    i32 y_velocity;
    i32 height;
    i32 vertical_velocity;

    PlayerHeldGraphic()
        : state(HIDDEN), shadow_visible(0), x_offset(0), y_offset(0),
          x_velocity(0), y_velocity(0), height(0), vertical_velocity(0) {}

    void SetPosition(i32 x, i32 y, i32 z)
    {
        x_offset = x;
        y_offset = y;
        height = z;
    }

    void SetVelocity(i32 x, i32 y, i32 z)
    {
        x_velocity = x;
        y_velocity = y;
        vertical_velocity = z;
    }
};

#pragma interface "player_actor.hh"

// The actor owns the bytes through use_outfit_palette at +0xC6.
struct PlayerActor : PlayerActorBase {
    PlayerActor(GameObject * world, GameStateSaveImage * save);
    virtual ~PlayerActor();
    virtual void Update(EntityUpdateContext const & context);
    virtual Box GetBox() const;
    virtual EntityVisualController * CreateVisualController();
    virtual void RefreshVisualController();
    virtual void UpdateWhileSuspended(EntityUpdateContext const & context);
    virtual void SuspendNormalUpdates();
    virtual void ResumeNormalUpdates();
    // Shadow values other than 0 and 1 leave the existing flag unchanged.
    void SetHeldGraphic(u32 resource_index, i32 shadow);
    void ShowSelectedToolGraphic();
    void RefreshHeldItemGraphic();
    void HideHeldGraphic();
    Product GetHeldProduct() const;
    u32 GetToolFatiguePenalty() const;
    void BeginToolRaise();
    void AdvanceToolCharge();
    void InitializeToolCharge();
    void UpdateEmoteInput(HardwareInputState * input);
    void UpdateToolSelectionInput(HardwareInputState * input);
    void SelectNearestAnimal(AnimalInteractionPredicate predicate);
    AnimalActor * GetSelectedAnimal() const;
    void OrientOffset(PlayerOffset & offset, i32 facing) const;
    void PickUpDog();
    void PickUpChicken(u8 slot);
    void PickUpBasket();
    void PickUpActorGraphic(u16 graphic_index);
    void PickUpRucksackItem(RucksackItem const & item, bool wrapped);
    void CycleRucksackWhileHolding(bool front);
    void CycleRucksackWhileEmptyHanded(bool front);
    void StoreHeldItemInRucksack();
    bool IsSelectedToolCursed() const;
    void CycleSelectedTool(bool front);
    void UpdateAction(HardwareInputState * input, bool minute_advanced);
    u32 SelectActionAnimation();
    PlayerHeldGraphic * GetHeldGraphic();
    u8 GetUseOutfitPalette() const;
    u32 IsActionTargetEntityId(u32 entity_id) const;
    bool IsOnOverworld() const;
    /* vt+3C */ virtual u8 IsActionActive() const;
    /* vt+40 */ virtual bool IsRidingHorse() const;
    /* vt+44 */ virtual bool IsHoldingTool();
    /* vt+48 */ virtual bool TryShipHeldItem();
    /* vt+4C */ virtual void ThrowHeldItem();
    /* vt+50 */ virtual void UseHeldItem();
    /* vt+54 */ virtual void ClearHeldItem();
    /* vt+58 */ virtual void EatFood(Food const & food);
    /* vt+5C */ virtual bool SetHeldItem(RucksackItem const & item, bool wrapped);
    /* vt+60 */ virtual bool GiveBasket();
    /* vt+64 */ virtual bool ChangeStaminaAndFatigue(i32 stamina_delta, i32 fatigue_delta);
    /* vt+68 */ virtual void BeginHoldingActorGraphic(u16 animation_id);
    // Paired player hooks prepare and restore direct script animation control.
    /* vt+6C */ virtual void PrepareForScriptedAnimation();
    /* vt+70 */ virtual void RestoreAfterScriptedAnimation();
    /* vt+74 */ virtual void ShowHoldingTool(i32 tool_id);
    /* vt+78 */ virtual i32 GetInteractingAnimalIndex();
    /* vt+7C */ virtual void ObtainMysticBerry();
    /* vt+80 */ virtual void ObtainPowerBerry();
    /* vt+84 */ virtual i32 GetPresentedItemKind();
    /* vt+88 */ virtual i32 GetPresentedItemId();
    /* vt+8C */ virtual i32 IsPresentedItemGiftWrapped();
    // The caller borrows the catch stored on the player.
    /* vt+90 */ virtual FishingCatchResult const * GetCaughtFish();
    // Native byte getter at +0xC1; its gameplay role remains unknown.
    /* vt+94 */ virtual u8 CanOpenMenu() const;
    // World clock guard, distinct from the player update-suspension byte.
    /* vt+98 */ virtual bool IsClockPausedByAction();
    /* vt+9C */ virtual void SetUpdateSuspended(u8 suspended);
    /* vt+A0 */ virtual u8 GetUpdateSuspended() const;
    /* vt+A4 */ virtual void ResetToIdle();
    /* vt+A8 */ virtual void EnterHotSpringBathingState();
    /* vt+AC */ virtual void ExitHotSpringBathingState();
    u32 FindUnblockedTerrainStepX(MapTerrainView const & map, Box const & bounds,
        i32 step, u32 max_steps);
    u32 FindUnblockedTerrainStepY(MapTerrainView const & map, Box const & bounds,
        i32 step, u32 max_steps);
    u32 GetMaxWateringCanCapacity() const;

    u8 actor_unknown[4];
    GameStateSaveImage * save_image;
    Farmer * farmer;
    inline bool IsHoldingActorGraphic() const;

    u8 action_state;
    u8 action_timer;
    u8 movement_mode;
    u8 tool_action_kind;
    u8 tool_charge_level;
    u8 tool_charge_count;
    u8 tool_charge_frames;
    u16 tool_action_animation;
    // Only the active tool uses its targeting view.
    union ToolTarget {
        struct {
            u8 const * ranks;
            u8 rank;
            u8 last_rank;
            u8 swing_step;
            u8 swing_limit;
        } spiral;
        struct {
            i8 first_column;
            i8 first_row;
            // The sweep advances these counters within the packed coordinate word.
            u8 column : 8;
            u8 row : 8;
            u8 columns;
            u8 rows;
        } rectangle;
        struct {
            u8 column;
            u8 end_column;
            u8 active_rows[5];
        } hoe;
    } tool_target;
    u16 hoe_coins;
    bool hoe_power_berry;
    u16 fishing_elapsed_frames;
    FishingAttemptParameters fishing_attempt;
    FishingCatchResult caught_fish;
    bool action_had_effect;
    u8 whistle_targets;
    bool holding_tool;
    u16 tool_icon_override;
    i32 action_move_speed_q16;
    // Destination along the facing axis for the farm-field jump.
    i16 field_jump_landing_pixel;
    PlayerHeldGraphic held_graphic;
    u8 show_held_graphic;
    u16 empty_handed_idle_frames;
    i32 presented_item_kind;
    i32 presented_item_id;
    bool presented_item_wrapped;
    u8 interacting_animal_index;
    u8 selected_animal_entity_id;
    u8 animal_push_timeout;
    u8 animal_push_duration;
    // Reapply this velocity until the mounting animation finishes.
    i32 mounting_velocity_x_q16;
    i32 mounting_velocity_y_q16;
    u8 action_active;
    u8 can_open_menu;
    u8 update_suspended;
    u8 condition_action;
    u8 footstep_frames;
    u8 item_landing_input_delay;
    u8 use_outfit_palette;

private:
    PlayerActor();
};

Box GetMountedPlayerBounds(i32 x, i32 y);

struct Tool;

EXTERN_C
FieldPlotType GetCropForSeed(int tool_id);
u32 AccumulateMaxWateringCanTier(u32 max_tier, Tool const & tool);
EXTERN_C_END

EXTERN_C
void UpdatePlayerPedometer(PlayerActor const & player);
bool IsActorTerrainBlocked(AActorEntity const & actor);
void CheckPlayerCollectionEvents(PlayerActor const & player);
// Front-facing rectangle used by actor interaction and range selection.
// Invalid directions produce the original zero rectangle.
Box GetActorInteractionBounds(AActorEntity const & actor, i32 facing);
EXTERN_C_END

struct PlayerToolActionParameters
{
    u16 animation;
    u16 sound;
    i8 stamina_delta;
    i8 cursed_stamina_delta;
    u8 tool_action_unknown_5;
    u8 tool_action_unknown_6;
};

extern "C" char const gText_NotAvailable[];
extern "C" u32 const gPlayerCollisionEntitySlots[];
extern "C" u32 const gRunningPlayerCollisionEntitySlots[];
extern "C" u16 const gPlayerToolChargeAnimations[CHARGEABLE_TOOL_COUNT][TOOL_CHARGE_COUNT];
extern "C" PlayerToolActionParameters const gPlayerToolActionParameters[CHARGEABLE_TOOL_COUNT][TOOL_CHARGE_COUNT];
extern "C" AnimalInteractionPredicate const gAnimalToolHitPredicate;
extern "C" u8 const gPlayerToolEffectReachByChargeLevel[];
extern "C" u8 const gPlayerFootstepIntervalsByMovementMode[];
extern "C" AnimalInteractionPredicate const gCowMiraclePotionPredicate;
extern "C" AnimalInteractionPredicate const gSheepMiraclePotionPredicate;
extern "C" AnimalInteractionPredicate const gAnimalBrushPredicate;
extern "C" AnimalInteractionPredicate const gAnimalMilkPredicate;
extern "C" AnimalInteractionPredicate const gAnimalShearPredicate;
extern "C" AnimalInteractionPredicate const gAnimalMedicinePredicate;
extern "C" u8 const gWateringCanCapacityByTier[];
extern "C" u32 const gSpringMineCollectionProducts[9];
extern "C" u32 const gLakeMineCollectionProducts[14];
extern "C" i32 const gPlayerSpritePaletteKinds[3];
extern "C" i32 const gFarmingTutorialPlayerSpritePaletteKinds[];
extern "C" u8 const gPlayerToolSpiralRanks[][15];

extern char const gCppRuntimeError_AnimalDataSecond[];

#endif // PLAYER_ACTOR_HH
