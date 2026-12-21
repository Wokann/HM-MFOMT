#ifndef NEW_GAME_BIRTHDAY_INPUT_HH
#define NEW_GAME_BIRTHDAY_INPUT_HH

#include "scene.hh"
#include "unknown_types.hh"

#pragma interface "new_game_birthday_input.hh"
struct NewGameBirthdayInputCore;

struct NewGameBirthdayInputScene : AScene {
    NewGameBirthdayInputCore * core;

    NewGameBirthdayInputScene(GameDate birthday);
    virtual ~NewGameBirthdayInputScene();
    virtual SceneTransitionOwner Run();
    GameDate GetDate() const;
};

extern char const gText_NewGameBirthdayInput_Confirmation[];
extern char const gText_NewGameBirthdayInput_Yes[];
extern char const gText_NewGameBirthdayInput_No[];

#endif // NEW_GAME_BIRTHDAY_INPUT_HH
