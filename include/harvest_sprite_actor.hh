#ifndef HARVEST_SPRITE_ACTOR_HH
#define HARVEST_SPRITE_ACTOR_HH

#include "entity_actor.hh"
#include "harvest_sprite.hh"

#pragma interface "harvest_sprite_actor.hh"

struct GameObject;
struct NpcCollection;
struct Farm;
struct HarvestSpriteActor : AActorEntity {
    HarvestSpriteActor(GameObject * world, u32 index, NpcCollection * npcs, Farm * farm);
    virtual ~HarvestSpriteActor();
    virtual void Update(EntityUpdateContext const & context);
    virtual EntityVisualController * CreateVisualController();
    virtual void ResumeNormalUpdates();
    virtual void vfunc_14();
    virtual u32 vfunc_34();

    u8 entry_index;
    HarvestSprite * harvest_sprite;
    HarvestSpriteWorkTarget * entries;
    Farm * farm;
    u8 current_behavior;
    u8 work_target_search_exhausted;
    u8 refresh_behavior_animation;
};

// Test the selected work entry before and after its shared result calculation.
extern "C" bool HasNoAvailableHarvestSpriteWorkTarget(HarvestSpriteActor * state);

// Ignore a missing visual; otherwise forward the table index and both values.
extern "C" void SetEntityUiResource(HarvestSpriteActor * state,
    u32 table_index, u32 first_value, u32 second_value);


extern "C" ActorBehaviorTiming const gHarvestSpriteWanderTimings[5];
extern "C" u16 const gEntityUiAnimationLookupTable[];
extern "C" u8 const gHarvestSpriteWorkExperienceChances[];
extern "C" u32 const gHarvestSpriteCharacterIds[];
extern "C" u32 const gHarvestSpritePaletteKinds[];
extern "C" u16 const gHarvestSpriteDialogueScripts[];
extern "C" u16 const gHarvestSpriteInitialAnimations[];
extern "C" u16 const gHarvestSpriteEffectAnimations[];


extern "C" char const gCppRuntimeError_EntityUiAfterOffsets[];

#endif // HARVEST_SPRITE_ACTOR_HH
