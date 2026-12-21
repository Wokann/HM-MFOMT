#ifndef NPC_ENTITY_HH
#define NPC_ENTITY_HH

#include "entity_actor.hh"

struct ChildIdleAnimationChoice {
    u8 weight;
    u16 animation;
};

extern "C" char const gCppRuntimeError_EntityUiFirst[];

#endif // NPC_ENTITY_HH
