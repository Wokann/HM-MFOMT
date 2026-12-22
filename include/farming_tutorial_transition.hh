#ifndef FARMING_TUTORIAL_TRANSITION_HH
#define FARMING_TUTORIAL_TRANSITION_HH

#include "scene.hh"

#pragma interface "farming_tutorial_transition.hh"

// Crops and animal-care tutorials run in this dedicated script host.
// Both entry paths transfer their continuation and one complete kind word.
struct FarmingTutorialTransition : SceneTransition {
    FarmingTutorialTransition(SceneTransitionOwner next, i32 value);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    i32 kind;
};


#endif // FARMING_TUTORIAL_TRANSITION_HH
