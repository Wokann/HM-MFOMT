#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0433_DebugEvent_PortraitExpressionViewer.h"

void EventScript_0433_DebugEvent_PortraitExpressionViewer(void)
{
    int unused_0, var_1, var_2, var_3, var_4;
    var_2 = 0;
    var_3 = 0;
    var_4 = 1;
    OpenTalkWindow();
    ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_PeoplesExpressions);
    do
    {
        switch (var_4)
        {
            case 1:
                SetTalkNameplateCharacter(ENTITY_LILLIA);
                break;
            case 2:
                SetTalkNameplateCharacter(ENTITY_RICK);
                break;
            case 3:
                SetTalkNameplateCharacter(ENTITY_POPURI);
                break;
            case 4:
                SetTalkNameplateCharacter(ENTITY_BARLEY);
                break;
            case 5:
                SetTalkNameplateCharacter(ENTITY_MAY);
                break;
            case 6:
                SetTalkNameplateCharacter(ENTITY_SAIBARA);
                break;
            case 7:
                SetTalkNameplateCharacter(ENTITY_GRAY);
                break;
            case 8:
                SetTalkNameplateCharacter(ENTITY_DUKE);
                break;
            case 9:
                SetTalkNameplateCharacter(ENTITY_MANNA);
                break;
            case 10:
                SetTalkNameplateCharacter(ENTITY_BASIL);
                break;
            case 11:
                SetTalkNameplateCharacter(ENTITY_ANNA);
                break;
            case 12:
                SetTalkNameplateCharacter(ENTITY_MARY);
                break;
            case 13:
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                break;
            case 14:
                SetTalkNameplateCharacter(ENTITY_HARRIS);
                break;
            case 15:
                SetTalkNameplateCharacter(ENTITY_ELLEN);
                break;
            case 16:
                SetTalkNameplateCharacter(ENTITY_STU);
                break;
            case 17:
                SetTalkNameplateCharacter(ENTITY_JEFF);
                break;
            case 18:
                SetTalkNameplateCharacter(ENTITY_SASHA);
                break;
            case 19:
                SetTalkNameplateCharacter(ENTITY_KAREN);
                break;
            case 20:
                SetTalkNameplateCharacter(ENTITY_DOCTOR);
                break;
            case 21:
                SetTalkNameplateCharacter(ENTITY_ELLI);
                break;
            case 22:
                SetTalkNameplateCharacter(ENTITY_CARTER);
                break;
            case 23:
                SetTalkNameplateCharacter(ENTITY_CLIFF);
                break;
            case 24:
                SetTalkNameplateCharacter(ENTITY_DOUG);
                break;
            case 25:
                SetTalkNameplateCharacter(ENTITY_ANN);
                break;
            case 26:
                SetTalkNameplateCharacter(ENTITY_KAI);
                break;
            case 27:
                SetTalkNameplateCharacter(ENTITY_GOTZ);
                break;
            case 28:
                SetTalkNameplateCharacter(ENTITY_ZACK);
                break;
            case 29:
                SetTalkNameplateCharacter(ENTITY_WON);
                break;
            case 30:
                SetTalkNameplateCharacter(ENTITY_GOURMET);
                break;
            case 31:
                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                break;
            case 32:
                SetTalkNameplateCharacter(ENTITY_KAPPA);
                break;
            case 33:
                SetTalkNameplateCharacter(ENTITY_VAN);
                break;
            case 34:
                SetTalkNameplateCharacter(ENTITY_LOU_OR_RUBY);
                break;
            case 35:
                SetTalkNameplateText(gText_DebugEvent_PortraitExpressionViewer_Kid);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                break;
#endif
            case 36:
                SetTalkNameplateCharacter(ENTITY_STAID);
                break;
            case 37:
                SetTalkNameplateCharacter(ENTITY_NAPPY);
                break;
            case 38:
                SetTalkNameplateCharacter(ENTITY_BOLD);
                break;
            case 39:
                SetTalkNameplateCharacter(ENTITY_CHEF);
                break;
            case 40:
                SetTalkNameplateCharacter(ENTITY_AQUA);
                break;
            case 41:
                SetTalkNameplateCharacter(ENTITY_HOGGY);
                break;
            case 42:
                SetTalkNameplateCharacter(ENTITY_TIMID);
                break;
        }
        var_1 = Show5TalkChoices(gText_DebugEvent_PortraitExpressionViewer_Character, gText_DebugEvent_PortraitExpressionViewer_Expressions, gText_DebugEvent_PortraitExpressionViewer_Exit, gText_DebugEvent_PortraitExpressionViewer_NextPerson, gText_DebugEvent_PortraitExpressionViewer_NextExpressions);
        switch (var_1)
        {
            case CHOICE_OPTION_1:
                ClearTalkPortrait();
                var_3 = 8;
                if (var_4 == 1)
                {
                    var_4 = 42;
                }
                else
                {
                    var_4 = var_4 - 1;
                }
                break;
            case CHOICE_OPTION_2:
                if (var_3 == 0)
                {
                    var_3 = 7;
                }
                else
                {
                    var_3 = var_3 - 1;
                }
                break;
            case CHOICE_OPTION_3:
                CloseTalkWindow();
                return;
            script_dead_jump:
            case CHOICE_OPTION_4:
                ClearTalkPortrait();
                var_3 = 8;
                if (var_4 == 42)
                {
                    var_4 = 1;
                }
                else
                {
                    var_4 = var_4 + 1;
                }
                break;
            case CHOICE_OPTION_5:
                if (var_3 >= 7)
                {
                    var_3 = 0;
                }
                else
                {
                    var_3 = var_3 + 1;
                }
                break;
        }
        switch (var_4)
        {
            case 1:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_LILLIA_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_LILLIA_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 2:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_RICK_SURPRISED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        SetTalkPortrait(TALK_PORTRAIT_RICK_WEDDING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Marriage);
                        break;
                    case 7:
                        SetTalkPortrait(TALK_PORTRAIT_RICK_BLUSHING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Exception);
                        break;
                }
                break;
            case 3:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
#elif defined(REGION_US)
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
#endif
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_POPURI_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_POPURI_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_POPURI_SURPRISED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        SetTalkPortrait(TALK_PORTRAIT_POPURI_BLUSHING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Shy);
                        break;
                    case 6:
                        SetTalkPortrait(TALK_PORTRAIT_POPURI_WEDDING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Marriage);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 4:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_BARLEY_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_BARLEY_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 5:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_MAY_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_MAY_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_MAY_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 6:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_SAIBARA_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_SAIBARA_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_SAIBARA_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 7:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Shy);
                        break;
                    case 6:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_WEDDING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Marriage);
                        break;
                    case 7:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Exception);
                        break;
                }
                break;
            case 8:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_DUKE_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 9:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_MANNA_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 10:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_BASIL_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_BASIL_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 11:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_ANNA_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_ANNA_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 12:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_MARY_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_MARY_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_MARY_SURPRISED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        SetTalkPortrait(TALK_PORTRAIT_MARY_BLUSHING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Shy);
                        break;
                    case 6:
                        SetTalkPortrait(TALK_PORTRAIT_MARY_WEDDING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Marriage);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 13:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 14:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_HARRIS_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_HARRIS_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_HARRIS_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_HARRIS_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 15:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_ELLEN_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_ELLEN_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 16:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_STU_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_STU_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        SetTalkPortrait(TALK_PORTRAIT_STU_CRYING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Exception);
                        break;
                }
                break;
            case 17:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_JEFF_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        SetTalkPortrait(TALK_PORTRAIT_JEFF_HURT);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Exception);
                        break;
                }
                break;
            case 18:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_SASHA_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_SASHA_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 19:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_KAREN_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_KAREN_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_KAREN_SURPRISED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        SetTalkPortrait(TALK_PORTRAIT_KAREN_BLUSHING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Shy);
                        break;
                    case 6:
                        SetTalkPortrait(TALK_PORTRAIT_KAREN_WEDDING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Marriage);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 20:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_SURPRISED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_WEDDING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Marriage);
                        break;
                    case 7:
                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_BLUSHING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Exception);
                        break;
                }
                break;
            case 21:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Shy);
                        break;
                    case 6:
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_WEDDING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Marriage);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 22:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_CARTER_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_CARTER_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 23:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_SURPRISED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_BLUSHING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Shy);
                        break;
                    case 6:
                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_WEDDING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Marriage);
                        break;
                    case 7:
                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_COLLAPSED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Exception);
                        break;
                }
                break;
            case 24:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_DOUG_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_DOUG_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 25:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_ANN_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        SetTalkPortrait(TALK_PORTRAIT_ANN_BLUSHING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Shy);
                        break;
                    case 6:
                        SetTalkPortrait(TALK_PORTRAIT_ANN_WEDDING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Marriage);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 26:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_KAI_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_KAI_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        SetTalkPortrait(TALK_PORTRAIT_KAI_WEDDING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Marriage);
                        break;
                    case 7:
                        SetTalkPortrait(TALK_PORTRAIT_KAI_BLUSHING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Exception);
                        break;
                }
                break;
            case 27:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_GOTZ_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_GOTZ_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_GOTZ_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 28:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_ZACK_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_ZACK_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 29:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_AngryA);
                        break;
                    case 3:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_SadA);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 30:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 31:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_SadA);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 32:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_HappyA);
                        break;
                    case 2:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_AngryA);
                        break;
                    case 3:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_SadA);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 33:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_VAN_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_VAN_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_VAN_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_VAN_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 34:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_LOU_OR_RUBY_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_LOU_OR_RUBY_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_LOU_OR_RUBY_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_LOU_OR_RUBY_AFRAID);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 35:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_CHILD_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        SetTalkPortrait(TALK_PORTRAIT_CHILD_HAPPY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Happy);
                        break;
                    case 2:
                        SetTalkPortrait(TALK_PORTRAIT_CHILD_ANGRY);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Angry);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_CHILD_CRYING);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        SetTalkPortrait(TALK_PORTRAIT_CHILD_INDIGNANT);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Troubled);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 36:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_STAID_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_HappyA);
                        break;
                    case 2:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_AngryA);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_STAID_SCARED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 37:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_HappyA);
                        break;
                    case 2:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_AngryA);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 38:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_BOLD_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_HappyA);
                        break;
                    case 2:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_AngryA);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_BOLD_SCARED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 39:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_CHEF_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_HappyA);
                        break;
                    case 2:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_AngryA);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_CHEF_SCARED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 40:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_AQUA_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_HappyA);
                        break;
                    case 2:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_AngryA);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_AQUA_SCARED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 41:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_HOGGY_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_HappyA);
                        break;
                    case 2:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_AngryA);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_HOGGY_SCARED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
            case 42:
                switch (var_3)
                {
                    case 0:
                        SetTalkPortrait(TALK_PORTRAIT_TIMID_NORMAL);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Normal);
                        break;
                    case 1:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_HappyA);
                        break;
                    case 2:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_AngryA);
                        break;
                    case 3:
                        SetTalkPortrait(TALK_PORTRAIT_TIMID_SCARED);
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_Sad);
                        break;
                    case 4:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_TroubledA);
                        break;
                    case 5:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoShyFace);
                        break;
                    case 6:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoMarriageFace);
                        break;
                    case 7:
                        ClearTalkPortrait();
                        ShowTalkMessage(gText_DebugEvent_PortraitExpressionViewer_NoExceptions);
                        break;
                }
                break;
        }
    }
    while (var_2 == 0);
    return;
}
