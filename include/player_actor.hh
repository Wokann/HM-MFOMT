#ifndef PLAYER_ACTOR_HH
#define PLAYER_ACTOR_HH

#include "types.h"

struct AnimalActor;
typedef bool (AnimalActor::*AnimalInteractionPredicate)() const;

struct PlayerToolActionParameters
{
    u16 animation;
    u16 sound;
    i8 stamina_delta;
    i8 cursed_stamina_delta;
    u8 unk_06;
    u8 unk_07;
};

extern "C" char const gText_NotAvailable[];
extern "C" u32 const gPlayerCollisionEntitySlots[];
extern "C" u32 const gRunningPlayerCollisionEntitySlots[];
extern "C" u16 const gPlayerToolChargeAnimations[6][7];
extern "C" PlayerToolActionParameters const gPlayerToolActionParameters[6][7];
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
