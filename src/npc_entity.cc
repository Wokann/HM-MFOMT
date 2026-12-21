#include "constants/animations.h"
#include "npc_entity.hh"

extern char const gNpcEntityBadAlloc[] = "bad_alloc";

#include FOMT_TEXT_INCLUDE(npc_entity.cc)

// Initializer copied to the stack when the infant chooses an idle animation.
extern ChildIdleAnimationChoice const gChildIdleAnimationChoices[] = {
    { 50, ANIMATION_CHILD_INFANT_SLEEPING },
    { 20, ANIMATION_CHILD_NEWBORN },
    { 20, ANIMATION_CHILD_INFANT_IDLE_2 },
    { 10, ANIMATION_CHILD_INFANT_IDLE_1 },
};
