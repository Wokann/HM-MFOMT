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


struct SouthTownChicken : RoamingNpcActor
{
    SouthTownChicken(GameObject * game_object, ActorLocation * saved_location, u32 index);
    virtual EntityVisualController * CreateVisualController();
    virtual void ResetLocation();
    virtual u32 SelectNextBehavior();

    u32 GetBehaviorAnimation(u32 behavior) const;
    i32 GetBehaviorSpeed(u32 behavior) const;

    /* +44 */ u8 index : 2;
};


struct SouthTownCow : RoamingNpcActor
{
    SouthTownCow(GameObject * game_object, ActorLocation * saved_location, u32 index);
    virtual EntityVisualController * CreateVisualController();
    virtual void ResetLocation();
    virtual u32 SelectNextBehavior();

    u32 GetBehaviorAnimation(u32 behavior) const;
    i32 GetBehaviorSpeed(u32 behavior) const;

    /* +44 */ u8 index : 2;
};


struct HannahActor : RoamingNpcActor
{
    enum Behavior {
        IDLE, WALK, RUN, STATIONARY_3, STATIONARY_4, STATIONARY_5,
        STATIONARY_6, STATIONARY_7, SLEEP, STATIONARY_9, STATIONARY_10,
        MOVE_11, JUMP, BEHAVIOR_COUNT,
    };

    HannahActor(GameObject * game_object, ActorLocation * saved_location);
    virtual EntityVisualController * CreateVisualController();
    virtual void ResetLocation();
    virtual u32 SelectNextBehavior();

    u32 GetBehaviorAnimation(u32 behavior) const;
    i32 GetBehaviorSpeed(u32 behavior) const;
};

struct InnSecondFloorRoamingNpc : RoamingNpcActor
{
    enum Behavior { IDLE, WALK, STATIONARY_2, BEHAVIOR_COUNT };

    InnSecondFloorRoamingNpc(GameObject * game_object, ActorLocation * saved_location);
    virtual EntityVisualController * CreateVisualController();
    virtual void ResetLocation();
    virtual u32 SelectNextBehavior();

    u32 GetBehaviorAnimation(u32 behavior) const;
    i32 GetBehaviorSpeed(u32 behavior) const;
};


EXTERN_C

// Create an owned actor that borrows its saved location.
RoamingNpcActor * CreateSouthTownChicken(GameObject * game_object,
    ActorLocation * saved_location, u32 index);
RoamingNpcActor * CreateSouthTownCow(GameObject * game_object,
    ActorLocation * saved_location, u32 index);
RoamingNpcActor * CreateHannahActor(GameObject * game_object,
    ActorLocation * saved_location);
RoamingNpcActor * CreateInnSecondFloorRoamingNpc(GameObject * game_object,
    ActorLocation * saved_location);

EXTERN_C_END

extern "C" ActorBehaviorTiming const gSouthTownChickenBehaviorTimings[];
extern "C" u16 const gSouthTownChickenBehaviorAnimations[];
extern "C" ActorBehaviorTiming const gSouthTownCowBehaviorTimings[];
extern "C" u16 const gSouthTownCowBehaviorAnimations[];
extern "C" ActorBehaviorTiming const gHannahBehaviorTimings[];
extern "C" u16 const gHannahBehaviorAnimations[];
extern "C" ActorBehaviorTiming const gInnSecondFloorRoamingNpcBehaviorTimings[];
extern "C" u16 const gInnSecondFloorRoamingNpcBehaviorAnimations[];


extern "C" char const gCppRuntimeError_EntityUiSecond[];

#endif // ROAMING_NPC_ACTOR_HH
