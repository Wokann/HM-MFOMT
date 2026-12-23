#ifndef ROAMING_NPC_ACTOR_HH
#define ROAMING_NPC_ACTOR_HH

#include "entity_actor.hh"

#pragma interface "roaming_npc_actor.hh"
struct RoamingNpcActor : AActorEntity
{
    RoamingNpcActor(GameObject * game_object, ActorLocation * saved_location,
        u32 animation, u32 interaction_script_id);
    virtual ~RoamingNpcActor();

    virtual Box GetBox() const;
    virtual void RefreshVisualController();
    virtual void ReleaseVisualController();
    virtual void Update(EntityUpdateContext const & context);
    virtual u32 GetInteractionScriptId();
    /* vt+3C */ virtual void ResetLocation() = 0;
    /* vt+40 */ virtual u32 SelectNextBehavior() = 0;

    void SetRoamingSpeed(i32 speed_q16);
    bool IsVisualAnimationComplete() const;
    void ApplyRoamingMovement(ActorMovementBounds * bounds);
    void SetAvoidanceBox(Box const & box);
    void ClearAvoidanceBox();

    /* +30 */ ActorLocation * saved_location;
    /* +34 */ Box avoidance_box;
    /* +3C */ u16 interaction_script_id;
    /* +3E */ u16 behavior_countdown;
    /* +40 */ bool use_saved_location;
};


struct SouthTownRoamingNpc1 : RoamingNpcActor
{
    SouthTownRoamingNpc1(GameObject * game_object, ActorLocation * saved_location, u32 index);
    virtual EntityVisualController * CreateVisualController();
    virtual void ResetLocation();
    virtual u32 SelectNextBehavior();

    u32 GetBehaviorAnimation(u32 behavior) const;
    i32 GetBehaviorSpeed(u32 behavior) const;

    /* +44 */ u8 index : 2;
};


struct SouthTownRoamingNpc2 : RoamingNpcActor
{
    SouthTownRoamingNpc2(GameObject * game_object, ActorLocation * saved_location, u32 index);
    virtual EntityVisualController * CreateVisualController();
    virtual void ResetLocation();
    virtual u32 SelectNextBehavior();

    u32 GetBehaviorAnimation(u32 behavior) const;
    i32 GetBehaviorSpeed(u32 behavior) const;

    /* +44 */ u8 index : 2;
};


struct YodelRanchHouseRoamingNpc : RoamingNpcActor
{
    YodelRanchHouseRoamingNpc(GameObject * game_object, ActorLocation * saved_location);
    virtual EntityVisualController * CreateVisualController();
    virtual void ResetLocation();
    virtual u32 SelectNextBehavior();

    u32 GetBehaviorAnimation(u32 behavior) const;
    i32 GetBehaviorSpeed(u32 behavior) const;
};

struct InnSecondFloorRoamingNpc : RoamingNpcActor
{
    InnSecondFloorRoamingNpc(GameObject * game_object, ActorLocation * saved_location);
    virtual EntityVisualController * CreateVisualController();
    virtual void ResetLocation();
    virtual u32 SelectNextBehavior();

    u32 GetBehaviorAnimation(u32 behavior) const;
    i32 GetBehaviorSpeed(u32 behavior) const;
};


EXTERN_C

// Create an owned actor that borrows its saved location.
RoamingNpcActor * CreateSouthTownRoamingNpc1(GameObject * game_object,
    ActorLocation * saved_location, u32 index);
RoamingNpcActor * CreateSouthTownRoamingNpc2(GameObject * game_object,
    ActorLocation * saved_location, u32 index);
RoamingNpcActor * CreateYodelRanchHouseRoamingNpc(GameObject * game_object,
    ActorLocation * saved_location);
RoamingNpcActor * CreateInnSecondFloorRoamingNpc(GameObject * game_object,
    ActorLocation * saved_location);

EXTERN_C_END

extern "C" ActorBehaviorTiming const gSouthTownRoamingNpc1BehaviorTimings[];
extern "C" u16 const gSouthTownRoamingNpc1BehaviorAnimations[];
extern "C" ActorBehaviorTiming const gSouthTownRoamingNpc2BehaviorTimings[];
extern "C" u16 const gSouthTownRoamingNpc2BehaviorAnimations[];
extern "C" ActorBehaviorTiming const gYodelRanchHouseRoamingNpcBehaviorTimings[];
extern "C" u16 const gYodelRanchHouseRoamingNpcBehaviorAnimations[];
extern "C" ActorBehaviorTiming const gInnSecondFloorRoamingNpcBehaviorTimings[];
extern "C" u16 const gInnSecondFloorRoamingNpcBehaviorAnimations[];


extern "C" char const gCppRuntimeError_EntityUiSecond[];

#endif // ROAMING_NPC_ACTOR_HH
