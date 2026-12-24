#ifndef SCENE_DIARY_TRANSITION_HH
#define SCENE_DIARY_TRANSITION_HH

#include "scene.hh"

struct GameStateSaveImage;

#pragma interface "scene_diary_transition.hh"

struct DiaryTransition : SceneTransition {
    DiaryTransition(GameStateSaveImage * image, SceneTransitionOwner next);
    virtual SceneOwner CreateScene();
    GameStateSaveImage * save;
    SceneTransitionOwner continuation;
};


#pragma interface "game_scene.hh"

inline DiaryTransition::DiaryTransition(GameStateSaveImage * image, SceneTransitionOwner next)
    : save(image), continuation(next) {}


#endif // SCENE_DIARY_TRANSITION_HH
