#ifndef HARVEST_SPRITE_ACTOR_HH
#define HARVEST_SPRITE_ACTOR_HH

#include "entity_actor.hh"
#include "harvest_sprite.hh"

#pragma interface "harvest_sprite_actor.hh"

// The work actor adds one resource sprite to the common two-sprite controller.
// Its drawing path reads signed world coordinates and a frame countdown.
struct HarvestSpriteController : EntitySpriteController {
    HarvestSpriteController(AActorEntity * entity);
    virtual void Update();
    virtual void Draw(EntityDrawContext const & context);

    GameSceneIndexedSprite resource_sprite;
    i16 resource_x;
    i16 resource_y;
    u16 duration;
};

// This actor borrows its saved harvest sprite, the seven shared work targets,
// and the farm. Native construction allocates 0x44 bytes and calls AActorEntity.
struct NpcCollection;
struct Farm;
struct HarvestSpriteActor : AActorEntity {
    HarvestSpriteActor(GameObject * world, u32 index, NpcCollection * npcs, Farm * farm);
    virtual ~HarvestSpriteActor();
    virtual void Update(EntityUpdateContext const & context);
    virtual EntityVisualController * CreateVisualController();
    virtual void ResumeNormalUpdates();
    virtual void ReleaseVisualController();
    virtual u32 GetInteractionScriptId();

    u8 entry_index;
    HarvestSprite * harvest_sprite;
    HarvestSpriteWorkTarget * entries;
    Farm * farm;
    u8 current_behavior;
    u8 work_target_search_exhausted;
    u8 refresh_behavior_animation;
};



extern "C" HarvestSpriteWorkTarget SelectHarvestSpriteWorkTarget(Farm * farm,
    GameObject * world, Location const & location, HarvestSprite::Task task,
    HarvestSpriteWorkTarget const * entries);

// Resolve fixed work locations or the current map of the selected target entity.
extern "C" u32 GetHarvestSpriteWorkTargetMap(HarvestSpriteWorkTarget const * target,
    Farm const * farm, GameObject const * world);

// Missing target entities use (0, 0); positions are signed world pixels.
extern "C" Vec2 GetHarvestSpriteTargetEntityPosition(GameObject const * world, u32 entity_id);
extern "C" bool RollHarvestSpriteWorkChance(u32 friendship);

// Movement speed in Q16 pixels per frame while traveling to a work target.
extern "C" u32 GetHarvestSpriteWorkMovementSpeed(u32 task_experience);

// Test the selected work entry before and after its shared result calculation.
extern "C" bool HasNoAvailableHarvestSpriteWorkTarget(HarvestSpriteActor * state);

extern "C" void SetHarvestSpriteBehavior(HarvestSpriteActor * state, i32 behavior,
    i32 facing, i32 speed);
extern "C" bool TryAssignHarvestSpriteWorkTarget(HarvestSpriteActor * state);
extern "C" void AttemptHarvestSpriteWork(HarvestSpriteActor * state);
extern "C" bool TryStartHarvestSpriteReturnHome(HarvestSpriteActor * state);

// Look up this sprite's animation for the selected behavior.
extern "C" u32 GetHarvestSpriteBehaviorAnimation(HarvestSpriteActor const * state, u32 behavior);

// Allow the actor to search for another work target.
extern "C" void ResetHarvestSpriteWorkTargetSearch(HarvestSpriteActor * state);

// Ignore a missing visual; otherwise forward the table index and both values.
extern "C" void SetEntityUiResource(HarvestSpriteActor * state,
    u32 table_index, u32 first_value, u32 second_value);

// Resolve the resource, store the setup halfwords and reset its duration to 60.
extern "C" void InitializeEntityUiResourceFromTable(HarvestSpriteController * state,
    u32 table_index, u32 first_value, u32 second_value);

extern "C" u32 GetEntityUiResourceTableIndex(HarvestSpriteActor const * state);

extern "C" HarvestSpriteController * GetEntityUiResourceSetup(HarvestSpriteActor const * state);

extern "C" void SetSelectedEntityUiResource(HarvestSpriteActor * state,
    u32 first_value, u32 second_value);


extern "C" ActorBehaviorTiming const gHarvestSpriteWanderTimings[5];
extern "C" u16 const gEntityUiAnimationLookupTable[];
extern "C" u8 const gHarvestSpriteWorkExperienceChances[];
extern "C" u32 const gHarvestSpriteCharacterIds[HARVEST_SPRITE_COUNT];
extern "C" u32 const gHarvestSpritePaletteKinds[HARVEST_SPRITE_COUNT];
extern "C" u16 const gHarvestSpriteDialogueScripts[HARVEST_SPRITE_COUNT];
extern "C" u16 const gHarvestSpriteInitialAnimations[HARVEST_SPRITE_COUNT];
extern "C" u16 const gHarvestSpriteEffectAnimations[];


extern "C" char const gCppRuntimeError_EntityUiAfterOffsets[];

#endif // HARVEST_SPRITE_ACTOR_HH
