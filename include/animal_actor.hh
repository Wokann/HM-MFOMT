#ifndef ANIMAL_ACTOR_HH
#define ANIMAL_ACTOR_HH

#include "entity_actor.hh"

extern char const gCppRuntimeError_AnimalData[];
extern char const gText_AnimalDataFallbackNone[];
extern ActorBehaviorTiming const gDogBehaviorTimings[2][2][13];
extern u16 const gDogBehaviorAnimations[2][13];
extern ActorBehaviorTiming const gHorseBehaviorTimings[2][2][7];
extern u16 const gHorseBehaviorAnimations[2][7];
extern ActorBehaviorTiming const gChickenBehaviorTimings[2][2][2][5];
extern u16 const gChickenBehaviorAnimations[2][5];
extern ActorBehaviorTiming const gCowBehaviorTimings[2][4][2][7];
extern u16 const gCowBehaviorAnimations[4][7];
extern ActorBehaviorTiming const gSheepBehaviorTimings[2][4][2][7];
extern u16 const gSheepBehaviorAnimations[4][7];

struct GameObject;

struct AnimalActor : AActorEntity
{
    AnimalActor(GameObject * world, ActorLocation const & location, u32 animation);
    virtual ~AnimalActor();
    virtual Box GetBox() const;
    virtual void Update(EntityUpdateContext const & context);

    /* vt+3C */ virtual void RespondToBell(Location const & origin);
    /* vt+40 */ virtual void vfunc_40();
    /* vt+44 */ virtual bool CanBeHit() const;
    /* vt+48 */ virtual bool CanReceiveCowMiraclePotion() const;
    /* vt+4C */ virtual bool CanReceiveSheepMiraclePotion() const;
    /* vt+50 */ virtual bool CanBeBrushed() const;
    /* vt+54 */ virtual bool CanBeMilked() const;
    /* vt+58 */ virtual bool CanBeSheared() const;
    /* vt+5C */ virtual bool IsSick() const;

    bool sound_requested;
};

#endif // ANIMAL_ACTOR_HH
