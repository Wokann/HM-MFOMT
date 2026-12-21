#ifndef NEW_GAME_NAME_INPUT_HH
#define NEW_GAME_NAME_INPUT_HH

#include "scene.hh"
#include "unknown_types.hh"

#pragma interface "new_game_name_input.hh"
struct NewGameNameInputCore;

struct NewGameNameInputScene : AScene {
    NewGameNameInputScene(char const * prompt, char const * initial_name);
    virtual ~NewGameNameInputScene();
    virtual SceneTransitionOwner Run();
    char const * GetName() const;
    NewGameNameInputCore * core;
};

#endif // NEW_GAME_NAME_INPUT_HH
