#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0151_LocationTransition_ExitChurchWithEventStateCleanupAndMusicFestivalGuard.h"

void EventScript_0151_LocationTransition_ExitChurchWithEventStateCleanupAndMusicFestivalGuard(void)
{
    int var_0;
    script_nodisc(var_0 = 1);
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        if (VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE, EVENT_LIFECYCLE_COMPLETED);
            ClearEntityEventScript(ENTITY_CLIFF);
            ClearEntityEventScript(ENTITY_CARTER);
            DisableScriptedNpcControl();
        }
        else
        {
            if (VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_WEDDING_IN_PROGRESS)
            {
                DisableScriptedNpcControl();
                VarSet(VAR_RICK_KAREN_WEDDING_MISSED, TRUE);
                VarSet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_SINGLE);
            }
            else
            {
                if (VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_WEDDING_IN_PROGRESS)
                {
                    DisableScriptedNpcControl();
                    VarSet(VAR_POPURI_KAI_WEDDING_MISSED, TRUE);
                    VarSet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_SINGLE);
                }
                else
                {
                    if (VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_WEDDING_IN_PROGRESS)
                    {
                        DisableScriptedNpcControl();
                        VarSet(VAR_ANN_CLIFF_WEDDING_MISSED, TRUE);
                        VarSet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_SINGLE);
                    }
                    else
                    {
                        if (VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_WEDDING_IN_PROGRESS)
                        {
                            DisableScriptedNpcControl();
                            VarSet(VAR_MARY_GRAY_WEDDING_MISSED, TRUE);
                            VarSet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_SINGLE);
                        }
                        else
                        {
                            if (VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_WEDDING_IN_PROGRESS)
                            {
                                DisableScriptedNpcControl();
                                VarSet(VAR_ELLI_DOCTOR_WEDDING_MISSED, TRUE);
                                VarSet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_SINGLE);
                            }
                            else
                            {
                                if (VarGet(VAR_MUSIC_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
                                {
                                    SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_CARTER_ANGRY);
                                    SetTalkNameplateCharacter(ENTITY_CARTER);
                                    ShowTalkMessage(gText_LocationTransition_ExitChurchWithEventStateCleanupAndMusicFestivalGuard_CarterBlocksExitDuringMusicFestival);
                                    CloseTalkWindow();
                                    var_0 = 0;
                                }
                                else
                                {
                                    if (VarGet(VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                    {
                                        VarSet(VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                        ClearEntityEventScript(ENTITY_CARTER);
                                        DisableScriptedNpcControl();
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (var_0)
        {
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_NORTH_SIDE_TOWN, X(1232), Y(168));
            SetEntityPosition(ENTITY_PLAYER, X(1232), Y(168), FACING_DOWN);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            MoveEntityYTo(ENTITY_PLAYER, Y(292), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
        }
    }
}
