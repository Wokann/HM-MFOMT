#ifndef ANIMAL_ACTOR_HH
#define ANIMAL_ACTOR_HH

#include "actor_movement.hh"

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

#endif // ANIMAL_ACTOR_HH
