#include "new_game_data.hh"
#include FOMT_TEXT_INCLUDE(new_game_menu_1.cc)

// Six native rows, each with a label and its two choices. JP shares the numbered
// choices with the control row; overseas ROMs have distinct control text.
extern NewGameMenuLabelRow const gNewGameMenuLabels[6] = {
    { gText_NewGameMenu_Diary          , gText_NewGameMenu_Save          , gText_NewGameMenu_Load },
    { gText_NewGameMenu_Blank          , gText_NewGameMenu_ChoiceNumber1 , gText_NewGameMenu_ChoiceNumber2 },
#if defined(REGION_JP)
    { gText_NewGameMenu_ControlSettings, gText_NewGameMenu_ChoiceNumber1 , gText_NewGameMenu_ChoiceNumber2},
#elif defined(REGION_US)
    { gText_NewGameMenu_ControlSettings, gText_NewGameMenu_ControlOption1, gText_NewGameMenu_ControlOption2},
#endif
    { gText_NewGameMenu_ClockDisplay   , gText_NewGameMenu_Yes           , gText_NewGameMenu_No },
    { gText_NewGameMenu_FaceDisplay    , gText_NewGameMenu_Yes           , gText_NewGameMenu_No },
    { gText_NewGameMenu_NameDisplay    , gText_NewGameMenu_Yes           , gText_NewGameMenu_No },
};

#include FOMT_TEXT_INCLUDE(new_game_menu_2.cc)
