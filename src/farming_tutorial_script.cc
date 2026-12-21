#include "farming_tutorial_script.hh"

extern char const gSceneTextVariablesBadAlloc[] = "bad_alloc";

#include FOMT_TEXT_INCLUDE(farming_tutorial_script.cc)
#include "mfomt_scripts.h"

u16 const gFarmingTutorialScriptIds[] ALIGN(2) = {
    EventScript_1136_TutorialEvent_CropFarmingInstructions,
    EventScript_1132_SystemMenu_SelectAnimalCategory,
};

extern char const gFarmingTutorialBadAlloc[] = "bad_alloc";
extern char const gFarmingTutorialTransitionBadAlloc[] = "bad_alloc";
