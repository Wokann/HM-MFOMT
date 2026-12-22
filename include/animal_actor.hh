#ifndef ANIMAL_ACTOR_HH
#define ANIMAL_ACTOR_HH

#include "entity_actor.hh"
#include "livestock.hh"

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

#pragma interface "animal_actor.hh"

// All farm animals and the visiting wild dog share this 35-word interface.
// The sound gate is the only field added to AActorEntity.
struct AnimalActor : AActorEntity {
    AnimalActor(GameObject * world, ActorLocation const & location, u32 animation);
    virtual ~AnimalActor();
    virtual Box GetBox() const;
    virtual void Update(EntityUpdateContext const & context);
    void RequestSound(u32 song_id);

    /* vt+3C */ virtual void RespondToBell(Location const & origin);
    /* vt+40 */ virtual void vfunc_40();
    /* vt+44 */ virtual bool CanBeHit() const;
    /* vt+48 */ virtual bool CanReceiveCowMiraclePotion() const;
    /* vt+4C */ virtual bool CanReceiveSheepMiraclePotion() const;
    /* vt+50 */ virtual bool CanBeBrushed() const;
    /* vt+54 */ virtual bool CanBeMilked() const;
    /* vt+58 */ virtual bool CanBeSheared() const;
    /* vt+5C */ virtual bool IsSick() const;
    /* vt+60 */ virtual bool CanBeAttackedByWildDog() const;
    /* vt+64 */ virtual void ReactToToolHit();
    /* vt+68 */ virtual void StartCowPregnancy();
    /* vt+6C */ virtual void StartSheepPregnancy();
    /* vt+70 */ virtual void Brush();
    /* vt+74 */ virtual Livestock::ProductRank Milk();
    /* vt+78 */ virtual Livestock::ProductRank Shear();
    /* vt+7C */ virtual void CureSickness();
    /* vt+80 */ virtual void ReactToDogAttack();
    /* vt+84 */ virtual void RespondToPush(u32 facing, u32 frames);
    /* vt+88 */ virtual void PauseMovement(u32 frames) = 0;

    bool sound_requested;
};

#endif // ANIMAL_ACTOR_HH
