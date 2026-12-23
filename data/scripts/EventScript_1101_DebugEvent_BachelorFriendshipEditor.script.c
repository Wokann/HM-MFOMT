#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1101_DebugEvent_BachelorFriendshipEditor.h"

void EventScript_1101_DebugEvent_BachelorFriendshipEditor(void)
{
    int var_0, var_1, var_2;
    var_1 = 0;
    OpenTalkWindow();
    do
    {
        SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_MainMenuPrompt);
        var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_EditBachelorLove, gText_DebugEvent_BachelorFriendshipEditor_EditBachelorLove, gText_DebugEvent_BachelorFriendshipEditor_EditNpcFriendship, gText_DebugEvent_BachelorFriendshipEditor_RunDebugEvent1, gText_DebugEvent_BachelorFriendshipEditor_RunDebugEvent2, gText_DebugEvent_BachelorFriendshipEditor_Exit);
        switch (var_0)
        {
            case CHOICE_OPTION_1:
                do
                {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_EditBachelorLove);
#elif defined(REGION_US)
                    SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_StandardBachelorListPrompt);
#endif
                    var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_Kai, gText_DebugEvent_BachelorFriendshipEditor_Cliff, gText_DebugEvent_BachelorFriendshipEditor_Doctor, gText_DebugEvent_BachelorFriendshipEditor_Rick, gText_DebugEvent_BachelorFriendshipEditor_Gray, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                    switch (var_0)
                    {
                        case CHOICE_OPTION_1:
                            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_KAI);
                            do
                            {
                                ShowTalkHeartIndicator(ENTITY_KAI);
                                SetTextVariableToNumber(TEXT_VARIABLE_1, GetMarriageCandidateLove(ENTITY_KAI));
                                var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_KaiLoveValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_DecreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToMainMenu);
                                switch (var_0)
                                {
                                    case PROMPT_CHOICE_OPTION_1:
                                        AddMarriageCandidateLove(ENTITY_KAI, 1000);
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_2:
                                        AddMarriageCandidateLove(ENTITY_KAI, NEG(1000));
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_3:
                                        ClearTalkPortrait();
                                        var_2 = 10;
                                        break;
                                    case PROMPT_CHOICE_OPTION_4:
                                        ClearTalkPortrait();
                                        var_2 = 1;
                                        break;
                                }
                            }
                            while (var_2 == 0);
                            HideTalkHeartIndicator();
                            if (var_2 == 1)
                            {
                                var_2 = 1;
                            }
                            else
                            {
                                var_2 = 0;
                            }
                            break;
                        case CHOICE_OPTION_2:
                            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_CLIFF);
                            do
                            {
                                ShowTalkHeartIndicator(ENTITY_CLIFF);
                                SetTextVariableToNumber(TEXT_VARIABLE_1, GetMarriageCandidateLove(ENTITY_CLIFF));
                                var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_CliffLoveValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_DecreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToMainMenu);
                                switch (var_0)
                                {
                                    case PROMPT_CHOICE_OPTION_1:
                                        AddMarriageCandidateLove(ENTITY_CLIFF, 1000);
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_2:
                                        AddMarriageCandidateLove(ENTITY_CLIFF, NEG(1000));
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_3:
                                        ClearTalkPortrait();
                                        var_2 = 10;
                                        break;
                                    case PROMPT_CHOICE_OPTION_4:
                                        ClearTalkPortrait();
                                        var_2 = 1;
                                        break;
                                }
                            }
                            while (var_2 == 0);
                            HideTalkHeartIndicator();
                            if (var_2 == 1)
                            {
                                var_2 = 1;
                            }
                            else
                            {
                                var_2 = 0;
                            }
                            break;
                        case CHOICE_OPTION_3:
                            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_DOCTOR);
                            do
                            {
                                ShowTalkHeartIndicator(ENTITY_DOCTOR);
                                SetTextVariableToNumber(TEXT_VARIABLE_1, GetMarriageCandidateLove(ENTITY_DOCTOR));
                                var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_DoctorLoveValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_DecreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToMainMenu);
                                switch (var_0)
                                {
                                    case PROMPT_CHOICE_OPTION_1:
                                        AddMarriageCandidateLove(ENTITY_DOCTOR, 1000);
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_2:
                                        AddMarriageCandidateLove(ENTITY_DOCTOR, NEG(1000));
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_3:
                                        ClearTalkPortrait();
                                        var_2 = 10;
                                        break;
                                    case PROMPT_CHOICE_OPTION_4:
                                        ClearTalkPortrait();
                                        var_2 = 1;
                                        break;
                                }
                            }
                            while (var_2 == 0);
                            HideTalkHeartIndicator();
                            if (var_2 == 1)
                            {
                                var_2 = 1;
                            }
                            else
                            {
                                var_2 = 0;
                            }
                            break;
                        case CHOICE_OPTION_4:
                            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_RICK);
                            do
                            {
                                ShowTalkHeartIndicator(ENTITY_RICK);
                                SetTextVariableToNumber(TEXT_VARIABLE_1, GetMarriageCandidateLove(ENTITY_RICK));
                                var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_RickLoveValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_DecreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToMainMenu);
                                switch (var_0)
                                {
                                    case PROMPT_CHOICE_OPTION_1:
                                        AddMarriageCandidateLove(ENTITY_RICK, 1000);
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_2:
                                        AddMarriageCandidateLove(ENTITY_RICK, NEG(1000));
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_3:
                                        ClearTalkPortrait();
                                        var_2 = 10;
                                        break;
                                    case PROMPT_CHOICE_OPTION_4:
                                        ClearTalkPortrait();
                                        var_2 = 1;
                                        break;
                                }
                            }
                            while (var_2 == 0);
                            HideTalkHeartIndicator();
                            if (var_2 == 1)
                            {
                                var_2 = 1;
                            }
                            else
                            {
                                var_2 = 0;
                            }
                            break;
                        case CHOICE_OPTION_5:
                            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_GRAY);
                            do
                            {
                                ShowTalkHeartIndicator(ENTITY_GRAY);
                                SetTextVariableToNumber(TEXT_VARIABLE_1, GetMarriageCandidateLove(ENTITY_GRAY));
                                var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_GrayLoveValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_DecreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToMainMenu);
                                switch (var_0)
                                {
                                    case PROMPT_CHOICE_OPTION_1:
                                        AddMarriageCandidateLove(ENTITY_GRAY, 1000);
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_2:
                                        AddMarriageCandidateLove(ENTITY_GRAY, NEG(1000));
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_3:
                                        ClearTalkPortrait();
                                        var_2 = 10;
                                        break;
                                    case PROMPT_CHOICE_OPTION_4:
                                        ClearTalkPortrait();
                                        var_2 = 1;
                                        break;
                                }
                            }
                            while (var_2 == 0);
                            HideTalkHeartIndicator();
                            if (var_2 == 1)
                            {
                                var_2 = 1;
                            }
                            else
                            {
                                var_2 = 0;
                            }
                            break;
                        case CHOICE_OPTION_6:
                            ClearTalkPortrait();
                            var_2 = 1;
                            break;
                    }
                }
                while (var_2 == 0);
                var_2 = 0;
                break;
            case CHOICE_OPTION_2:
                do
                {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_EditBachelorLove);
#elif defined(REGION_US)
                    SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_SpecialBachelorListPrompt);
#endif
                    var_0 = Show4TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_Kappa, gText_DebugEvent_BachelorFriendshipEditor_Won, gText_DebugEvent_BachelorFriendshipEditor_Gourmet, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                    switch (var_0)
                    {
                        case CHOICE_OPTION_1:
                            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_KAPPA);
                            do
                            {
                                ShowTalkHeartIndicator(ENTITY_KAPPA);
                                SetTextVariableToNumber(TEXT_VARIABLE_1, GetMarriageCandidateLove(ENTITY_KAPPA));
                                var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_KappaLoveValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_DecreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToMainMenu);
                                switch (var_0)
                                {
                                    case PROMPT_CHOICE_OPTION_1:
                                        AddMarriageCandidateLove(ENTITY_KAPPA, 1000);
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_2:
                                        AddMarriageCandidateLove(ENTITY_KAPPA, NEG(1000));
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_3:
                                        ClearTalkPortrait();
                                        var_2 = 10;
                                        break;
                                    case PROMPT_CHOICE_OPTION_4:
                                        ClearTalkPortrait();
                                        var_2 = 1;
                                        break;
                                }
                            }
                            while (var_2 == 0);
                            HideTalkHeartIndicator();
                            if (var_2 == 1)
                            {
                                var_2 = 1;
                            }
                            else
                            {
                                var_2 = 0;
                            }
                            break;
                        case CHOICE_OPTION_2:
                            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_WON);
                            do
                            {
                                ShowTalkHeartIndicator(ENTITY_WON);
                                SetTextVariableToNumber(TEXT_VARIABLE_1, GetMarriageCandidateLove(ENTITY_WON));
                                var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_WonLoveValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_DecreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToMainMenu);
                                switch (var_0)
                                {
                                    case PROMPT_CHOICE_OPTION_1:
                                        AddMarriageCandidateLove(ENTITY_WON, 1000);
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_2:
                                        AddMarriageCandidateLove(ENTITY_WON, NEG(1000));
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_3:
                                        ClearTalkPortrait();
                                        var_2 = 10;
                                        break;
                                    case PROMPT_CHOICE_OPTION_4:
                                        ClearTalkPortrait();
                                        var_2 = 1;
                                        break;
                                }
                            }
                            while (var_2 == 0);
                            HideTalkHeartIndicator();
                            if (var_2 == 1)
                            {
                                var_2 = 1;
                            }
                            else
                            {
                                var_2 = 0;
                            }
                            break;
                        case CHOICE_OPTION_3:
                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_GOURMET);
                            do
                            {
                                ShowTalkHeartIndicator(ENTITY_GOURMET);
                                SetTextVariableToNumber(TEXT_VARIABLE_1, GetMarriageCandidateLove(ENTITY_GOURMET));
                                var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_GourmetLoveValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_DecreaseLoveBy1000, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToMainMenu);
                                switch (var_0)
                                {
                                    case PROMPT_CHOICE_OPTION_1:
                                        AddMarriageCandidateLove(ENTITY_GOURMET, 1000);
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_2:
                                        AddMarriageCandidateLove(ENTITY_GOURMET, NEG(1000));
                                        var_2 = 0;
                                        break;
                                    case PROMPT_CHOICE_OPTION_3:
                                        ClearTalkPortrait();
                                        var_2 = 10;
                                        break;
                                    case PROMPT_CHOICE_OPTION_4:
                                        ClearTalkPortrait();
                                        var_2 = 1;
                                        break;
                                }
                            }
                            while (var_2 == 0);
                            HideTalkHeartIndicator();
                            if (var_2 == 1)
                            {
                                var_2 = 1;
                            }
                            else
                            {
                                var_2 = 0;
                            }
                            break;
                        case CHOICE_OPTION_4:
                            ClearTalkPortrait();
                            var_2 = 1;
                            break;
                    }
                }
                while (var_2 == 0);
                var_2 = 0;
                break;
            case CHOICE_OPTION_3:
                do
                {
                    switch (var_1)
                    {
                        case 0:
                            SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_PageIndicator01Of11);
                            var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_PreviousPage, gText_DebugEvent_BachelorFriendshipEditor_Lillia, gText_DebugEvent_BachelorFriendshipEditor_Rick, gText_DebugEvent_BachelorFriendshipEditor_NextPage, gText_DebugEvent_BachelorFriendshipEditor_Popuri, gText_DebugEvent_BachelorFriendshipEditor_Kai);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 10;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_2:
                                    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_LILLIA);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_LILLIA));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_LilliaFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_LILLIA, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_LILLIA, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_3:
                                    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_RICK);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_RICK));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_RickFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_RICK, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_RICK, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 1;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_5:
                                    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_POPURI);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_POPURI));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_PopuriFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_POPURI, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_POPURI, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_6:
                                    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_KAI);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_KAI));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_KaiFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_KAI, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_KAI, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                            }
                            break;
                        case 1:
                            SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_PageIndicator02Of11);
                            var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_PreviousPage, gText_DebugEvent_BachelorFriendshipEditor_Doctor, gText_DebugEvent_BachelorFriendshipEditor_Elli, gText_DebugEvent_BachelorFriendshipEditor_NextPage, gText_DebugEvent_BachelorFriendshipEditor_Stu, gText_DebugEvent_BachelorFriendshipEditor_Ellen);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 0;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_2:
                                    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_DOCTOR);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_DOCTOR));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_DoctorFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_DOCTOR, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_DOCTOR, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_3:
                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_ELLI);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_ELLI));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_ElliFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_ELLI, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_ELLI, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 2;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_5:
                                    SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_STU);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_STU));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_StuFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_STU, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_STU, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_6:
                                    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_ELLEN);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_ELLEN));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_EllenFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_ELLEN, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_ELLEN, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                            }
                            break;
                        case 2:
                            SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_PageIndicator03Of11);
                            var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_PreviousPage, gText_DebugEvent_BachelorFriendshipEditor_Karen, gText_DebugEvent_BachelorFriendshipEditor_Jeff, gText_DebugEvent_BachelorFriendshipEditor_NextPage, gText_DebugEvent_BachelorFriendshipEditor_Sasha, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 1;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_2:
                                    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_KAREN);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_KAREN));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_KarenFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_KAREN, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_KAREN, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_3:
                                    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_JEFF);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_JEFF));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_JeffFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_JEFF, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_JEFF, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 3;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_5:
                                    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_SASHA);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_SASHA));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_SashaFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_SASHA, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_SASHA, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_6:
                                    ClearTalkPortrait();
                                    var_2 = 1;
                                    break;
                            }
                            break;
                        case 3:
                            SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_PageIndicator04Of11);
                            var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_PreviousPage, gText_DebugEvent_BachelorFriendshipEditor_Barley, gText_DebugEvent_BachelorFriendshipEditor_May, gText_DebugEvent_BachelorFriendshipEditor_NextPage, gText_DebugEvent_BachelorFriendshipEditor_Saibara, gText_DebugEvent_BachelorFriendshipEditor_Gray);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 2;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_2:
                                    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_BARLEY);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_BARLEY));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_BarleyFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_BARLEY, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_BARLEY, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_3:
                                    SetTalkPortrait(TALK_PORTRAIT_MAY_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_MAY);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_MAY));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_MayFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_MAY, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_MAY, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 4;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_5:
                                    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_SAIBARA);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_SAIBARA));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_SaibaraFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_SAIBARA, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_SAIBARA, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_6:
                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_GRAY);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_GRAY));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_GrayFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_GRAY, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_GRAY, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                            }
                            break;
                        case 4:
                            SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_PageIndicator05Of11);
                            var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_PreviousPage, gText_DebugEvent_BachelorFriendshipEditor_Duke, gText_DebugEvent_BachelorFriendshipEditor_Manna, gText_DebugEvent_BachelorFriendshipEditor_NextPage, gText_DebugEvent_BachelorFriendshipEditor_Thomas, gText_DebugEvent_BachelorFriendshipEditor_Harris);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 3;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_2:
                                    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_DUKE);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_DUKE));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_DukeFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_DUKE, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_DUKE, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_3:
                                    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_MANNA);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_MANNA));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_MannaFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_MANNA, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_MANNA, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 5;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_5:
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_THOMAS);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_THOMAS));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_ThomasFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_THOMAS, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_THOMAS, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_6:
                                    SetTalkPortrait(TALK_PORTRAIT_HARRIS_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_HARRIS);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_HARRIS));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_HarrisFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_HARRIS, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_HARRIS, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                            }
                            break;
                        case 5:
                            SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_PageIndicator06Of11);
                            var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_PreviousPage, gText_DebugEvent_BachelorFriendshipEditor_Basil, gText_DebugEvent_BachelorFriendshipEditor_Anna, gText_DebugEvent_BachelorFriendshipEditor_NextPage, gText_DebugEvent_BachelorFriendshipEditor_Mary, gText_DebugEvent_BachelorFriendshipEditor_Carter);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 4;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_2:
                                    SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_BASIL);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_BASIL));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_BasilFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_BASIL, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_BASIL, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_3:
                                    SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_ANNA);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_ANNA));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_AnnaFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_ANNA, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_ANNA, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 6;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_5:
                                    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_MARY);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_MARY));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_MaryFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_MARY, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_MARY, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_6:
                                    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_CARTER);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_CARTER));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_CarterFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_CARTER, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_CARTER, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                            }
                            break;
                        case 6:
                            SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_PageIndicator07Of11);
                            var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_PreviousPage, gText_DebugEvent_BachelorFriendshipEditor_Doug, gText_DebugEvent_BachelorFriendshipEditor_Ann, gText_DebugEvent_BachelorFriendshipEditor_NextPage, gText_DebugEvent_BachelorFriendshipEditor_Cliff, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 5;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_2:
                                    SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_DOUG);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_DOUG));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_DougFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_DOUG, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_DOUG, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_3:
                                    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_ANN);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_ANN));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_AnnFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_ANN, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_ANN, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 7;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_5:
                                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_CLIFF));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_CliffFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_CLIFF, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_CLIFF, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_6:
                                    ClearTalkPortrait();
                                    var_2 = 1;
                                    break;
                            }
                            break;
                        case 7:
                            SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_PageIndicator08Of11);
                            var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_PreviousPage, gText_DebugEvent_BachelorFriendshipEditor_Won, gText_DebugEvent_BachelorFriendshipEditor_Gourmet, gText_DebugEvent_BachelorFriendshipEditor_NextPage, gText_DebugEvent_BachelorFriendshipEditor_Gotz, gText_DebugEvent_BachelorFriendshipEditor_Zack);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 6;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_2:
                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_WON);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_WON));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_WonFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_WON, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_WON, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_3:
                                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_GOURMET);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_GOURMET));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_GourmetFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_GOURMET, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_GOURMET, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 8;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_5:
                                    SetTalkPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_GOTZ);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_GOTZ));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_GotzFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_GOTZ, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_GOTZ, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_6:
                                    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_ZACK);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_ZACK));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_ZackFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_ZACK, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_ZACK, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                            }
                            break;
                        case 8:
                            SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_PageIndicator09Of11);
                            var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_PreviousPage, gText_DebugEvent_BachelorFriendshipEditor_HarvestGoddess, gText_DebugEvent_BachelorFriendshipEditor_Staid, gText_DebugEvent_BachelorFriendshipEditor_NextPage, gText_DebugEvent_BachelorFriendshipEditor_Nappy, gText_DebugEvent_BachelorFriendshipEditor_Bold);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 7;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_2:
                                    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_HARVEST_GODDESS));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_HarvestGoddessFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_HARVEST_GODDESS, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_HARVEST_GODDESS, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_3:
                                    SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_STAID);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_STAID));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_StaidFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_STAID, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_STAID, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 9;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_5:
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_NAPPY));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_NappyFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_NAPPY, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_NAPPY, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_6:
                                    SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_BOLD);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_BOLD));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_BoldFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_BOLD, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_BOLD, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                            }
                            break;
                        case 9:
                            SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_PageIndicator10Of11);
                            var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_PreviousPage, gText_DebugEvent_BachelorFriendshipEditor_Chef, gText_DebugEvent_BachelorFriendshipEditor_Aqua, gText_DebugEvent_BachelorFriendshipEditor_NextPage, gText_DebugEvent_BachelorFriendshipEditor_Hoggy, gText_DebugEvent_BachelorFriendshipEditor_Timid);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 8;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_2:
                                    SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_CHEF);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_CHEF));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_ChefFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_CHEF, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_CHEF, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_3:
                                    SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_AQUA);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_AQUA));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_AquaFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_AQUA, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_AQUA, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 10;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_5:
                                    SetTalkPortrait(TALK_PORTRAIT_HOGGY_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_HOGGY);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_HOGGY));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_HoggyFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_HOGGY, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_HOGGY, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_6:
                                    SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_TIMID);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_TIMID));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_TimidFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_TIMID, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_TIMID, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                            }
                            break;
                        case 10:
                            SetTalkNameplateText(gText_DebugEvent_BachelorFriendshipEditor_PageIndicator11Of11);
                            var_0 = Show6TalkChoices(gText_DebugEvent_BachelorFriendshipEditor_PreviousPage, gText_DebugEvent_BachelorFriendshipEditor_Van, gText_DebugEvent_BachelorFriendshipEditor_LouOrRuby, gText_DebugEvent_BachelorFriendshipEditor_NextPage, gText_DebugEvent_BachelorFriendshipEditor_Child, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                            switch (var_0)
                            {
                                case CHOICE_OPTION_1:
                                    var_1 = 9;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_2:
                                    SetTalkPortrait(TALK_PORTRAIT_VAN_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_VAN);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_VAN));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_VanFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_VAN, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_VAN, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_3:
                                    SetTalkPortrait(TALK_PORTRAIT_LOU_OR_RUBY_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_LOU_OR_RUBY);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_LOU_OR_RUBY));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_LouOrRubyFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_LOU_OR_RUBY, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_LOU_OR_RUBY, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_4:
                                    var_1 = 0;
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_5:
                                    SetTalkPortrait(TALK_PORTRAIT_BABY_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_CHILD);
                                    do
                                    {
                                        SetTextVariableToNumber(TEXT_VARIABLE_1, GetNpcFriendship(ENTITY_CHILD));
                                        var_0 = ShowTalkPromptWith4Choices(gText_DebugEvent_BachelorFriendshipEditor_ChildFriendshipValueDisplay, gText_DebugEvent_BachelorFriendshipEditor_IncreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_DecreaseFriendshipBy10, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList, gText_DebugEvent_BachelorFriendshipEditor_ReturnToCharacterList);
                                        switch (var_0)
                                        {
                                            case PROMPT_CHOICE_OPTION_1:
                                                AddNpcFriendship(ENTITY_CHILD, 10);
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_2:
                                                AddNpcFriendship(ENTITY_CHILD, NEG(10));
                                                var_2 = 0;
                                                break;
                                            case PROMPT_CHOICE_OPTION_3:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                            case PROMPT_CHOICE_OPTION_4:
                                                ClearTalkPortrait();
                                                var_2 = 10;
                                                break;
                                        }
                                    }
                                    while (var_2 == 0);
                                    var_2 = 0;
                                    break;
                                case CHOICE_OPTION_6:
                                    ClearTalkPortrait();
                                    var_2 = 1;
                                    break;
                            }
                            break;
                    }
                }
                while (var_2 == 0);
                var_2 = 0;
                break;
            case CHOICE_OPTION_4:
                CloseTalkWindow();
                JumpToScript(EventScript_0433_DebugEvent_PortraitExpressionViewer);
                break;
            case CHOICE_OPTION_5:
                CloseTalkWindow();
                JumpToScript(EventScript_0432_TutorialEvent_Shopping_BuyItemsAtStoreCounter);
                break;
            case CHOICE_OPTION_6:
                var_2 = 10;
                break;
        }
    }
    while (var_2 == 0);
    CloseTalkWindow();
}
