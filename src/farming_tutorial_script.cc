#include "farming_tutorial_script.hh"
#include FOMT_TEXT_INCLUDE(farming_tutorial_script.cc)
#include "mfomt_scripts.h"

u16 const gFarmingTutorialScriptIds[] ALIGN(2) = {
    EventScript_1136_TutorialEvent_CropFarmingInstructions,
    EventScript_1132_SystemMenu_SelectAnimalCategory,
};

#include "farming_tutorial.hh"
#include "game_scene_actions.hh"

void FarmingTutorialScene::Push(i32 value)
{
    stack.Push(value);
}
