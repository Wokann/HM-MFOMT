#ifndef STATUS_SCREEN_TRANSITIONS_CONSTRUCTION_HH
#define STATUS_SCREEN_TRANSITIONS_CONSTRUCTION_HH

#include "status_screen_transitions.hh"

inline FarmStatusScreenTransition::FarmStatusScreenTransition(SceneTransitionOwner next, GameStateSaveImage * image, u8 argument)
    : continuation(next), save(image), unk_0C(argument) {}

inline RecordsScreenTransition::RecordsScreenTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline FarmMapScreenTransition::FarmMapScreenTransition(GameStateSaveImage * image, SceneTransitionOwner next)
    : save(image), continuation(next) {}

#endif // STATUS_SCREEN_TRANSITIONS_CONSTRUCTION_HH
