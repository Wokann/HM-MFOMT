#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1132_SystemMenu_SelectAnimalCategory.h"

void EventScript_1132_SystemMenu_SelectAnimalCategory(void)
{
    int var_0;
    OpenTalkWindow();
    var_0 = ShowTalkPromptWith4Choices(gText_SystemMenu_SelectAnimalCategory_Prompt, gText_SystemMenu_SelectAnimalCategory_ChoiceChickens, gText_SystemMenu_SelectAnimalCategory_ChoiceCows, gText_SystemMenu_SelectAnimalCategory_Sheep, gText_SystemMenu_SelectAnimalCategory_ChoiceCancel);
    CloseTalkWindow();
    switch (var_0)
    {
        case PROMPT_CHOICE_OPTION_1:
            JumpToScript(EventScript_1134_TutorialEvent_ChickenCareInstructions);
            break;
        case PROMPT_CHOICE_OPTION_2:
            JumpToScript(EventScript_1133_TutorialEvent_CowCareInstructions);
            break;
        case PROMPT_CHOICE_OPTION_3:
            JumpToScript(EventScript_1135_TutorialEvent_SheepCareInstructions);
            break;
    }
    return;
}
