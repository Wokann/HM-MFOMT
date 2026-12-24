#ifndef SCENE_TEXT_VARIABLES_HH
#define SCENE_TEXT_VARIABLES_HH

#include "scene_text_variable_lifetimes.hh"

struct GameStateSaveImage;

extern char const gText_Scene_GoldenLumberPlayerName[];
extern char const gText_Scene_NoHorseName[];
extern char const gText_Scene_NoChildName[];


#pragma interface "scene_text_variables.hh"

// Borrow the save image and own the four encoded strings substituted for Var1-4.
// Limits count bytes, not characters; native setters do not validate slot IDs.
struct GameSceneTextVariables : ScriptTextVariableStore
{
    enum Code {
        PLAYER_NAME = 0xFF21,
        HORSE_NAME,
        DOG_NAME,
        FARM_NAME,
        VARIABLE_1,
        VARIABLE_2,
        VARIABLE_3,
        VARIABLE_4,
        PLAYER_NICKNAME,
        CHILD_NAME,
        LINK_PARTNER_FARM_NAME,
        LINK_PARTNER_PLAYER_NAME,
        LINK_PARTNER_CHILD_NAME,
    };
#if defined(LANGUAGE_JP)
    enum { MAX_VALUE_BYTES = 20 };
#elif defined(LANGUAGE_US)
    enum { MAX_VALUE_BYTES = 28 };
#endif
    GameSceneTextVariables(GameStateSaveImage * image);
    virtual UiTextSubstitution Lookup(u32 code);
    void Set(u32 slot, char const * text);

    GameStateSaveImage const * save;
    FixedStr<MAX_VALUE_BYTES> values[VARIABLE_4 - VARIABLE_1 + 1];
};

#endif
