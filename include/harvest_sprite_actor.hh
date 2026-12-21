#ifndef HARVEST_SPRITE_ACTOR_HH
#define HARVEST_SPRITE_ACTOR_HH

#include "entity_actor.hh"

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
