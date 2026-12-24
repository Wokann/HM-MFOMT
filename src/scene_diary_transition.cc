#include "scene_diary_transition.hh"
#include "new_game_menu.hh"

SceneOwner DiaryTransition::CreateScene()
{
    return SceneOwner(new NewGameMenuScene(save, SceneTransitionOwner(continuation.release())));
}
