#include "scene_clock_transition.hh"
#include "new_game_menu.hh"

SceneOwner ClockTransition::CreateScene()
{
    return SceneOwner(new NewGameMenuScene(save, SceneTransitionOwner(continuation.release())));
}
