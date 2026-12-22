#include <new>
#include "intro_scene.hh"
#include "new_game_name_entry.hh"
#include "new_game_menu.hh"

SceneOwner IntroNameEntryTransition::CreateScene()
{
    return SceneOwner(new NewGameNameEntryScene);
}

SceneOwner IntroMenuTransition::CreateScene()
{
    return SceneOwner(new NewGameMenuScene);
}
