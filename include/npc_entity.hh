#ifndef NPC_ENTITY_HH
#define NPC_ENTITY_HH

#include "entity_actor.hh"
#include "npc_schedule.hh"

struct GameObject;
struct GameStateSaveImage;
struct Npc;

#pragma interface "npc_entity.hh"
struct ANpcEntity : public AActorEntity
{
    ANpcEntity(GameObject * game_object, Npc * npc, GameStateSaveImage const * context, ScheduleInfo const * schedule,
        u32 idle_animation, u32 walking_animation, u32 default_script);
    ~ANpcEntity();

    virtual void vfunc_14();
    virtual void Update(EntityUpdateContext const & context);
    virtual void ResumeNormalUpdates();
    // The NPC override chooses its explicit script or its default script ID.
    virtual u32 vfunc_34();
    virtual void SetEventScript(i32 script_id);
    /* vt+3C */ virtual void UpdateSchedule(i32 refresh_kind);
};

struct ChildIdleAnimationChoice {
    u8 weight;
    u16 animation;
};

extern "C" char const gCppRuntimeError_EntityUiFirst[];

#endif // NPC_ENTITY_HH
