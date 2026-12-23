#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0115_LocationTransition_EnterBeachCottageWithFestivalExitGuardAndEventStateCleanup.h"

void EventScript_0115_LocationTransition_EnterBeachCottageWithFestivalExitGuardAndEventStateCleanup(void)
{
    int var_0, var_1, var_2, var_3;
    var_0 = VarGet(VAR_SEASON);
    var_1 = VarGet(VAR_DAY);
    var_2 = VarGet(VAR_HOUR);
    var_3 = VarGet(VAR_MINUTE);
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        if (VarGet(VAR_FIREWORKS_FESTIVAL_PHASE) == FESTIVAL_PHASE_INITIAL)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            SetTalkNameplateCharacter(ENTITY_RICK);
            if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
            {
                ShowTalkHeartIndicator(ENTITY_RICK);
            }
            ShowTalkMessage(gText_LocationTransition_EnterBeachCottageWithFestivalExitGuardAndEventStateCleanup_RickBlocksExitBeforeFireworksFestival);
            CloseTalkWindow();
            return;
        }
        else
        {
            if (VarGet(VAR_KAI_YELLOW_HEART_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
            {
                VarSet(VAR_KAI_YELLOW_HEART_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                ClearEntityEventScript(ENTITY_KAI);
                DisableScriptedNpcControl();
            }
            else
            {
                if (VarGet(VAR_POPURI_KAI_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                {
                    VarSet(VAR_POPURI_KAI_RIVAL_EVENT_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                    ClearEntityEventScript(ENTITY_POPURI);
                    ClearEntityEventScript(ENTITY_KAI);
                    DisableScriptedNpcControl();
                }
                else
                {
                    if (VarGet(VAR_POPURI_KAI_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                    {
                        VarSet(VAR_POPURI_KAI_RIVAL_EVENT_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                        ClearEntityEventScript(ENTITY_KAI);
                        DisableScriptedNpcControl();
                    }
                    else
                    {
                        if (VarGet(VAR_POPURI_KAI_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                        {
                            VarSet(VAR_POPURI_KAI_RIVAL_EVENT_3_STATE, EVENT_LIFECYCLE_COMPLETED);
                            ClearEntityEventScript(ENTITY_POPURI);
                            ClearEntityEventScript(ENTITY_KAI);
                            DisableScriptedNpcControl();
                        }
                        else
                        {
                            if (VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                            {
                                VarSet(VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE, EVENT_LIFECYCLE_COMPLETED);
                                ClearEntityEventScript(ENTITY_DOCTOR);
                                ClearEntityEventScript(ENTITY_ELLI);
                                DisableScriptedNpcControl();
                            }
                        }
                    }
                }
            }
        }
        if (VarGet(VAR_BEACH_DAY_FESTIVAL_PHASE) == FESTIVAL_PHASE_INITIAL)
        {
            if (!(var_2 == 18 && var_3 == 1))
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_ZACK_ANGRY);
                SetTalkNameplateCharacter(ENTITY_ZACK);
                ShowTalkMessage(gText_LocationTransition_EnterBeachCottageWithFestivalExitGuardAndEventStateCleanup_ZackBlocksExitBeforeBeachDayFestival);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
                return;
            }
            else
            {
                PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                if (VarGet(VAR_FRISBEE_TOURNAMENT_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
                {
                    AddNpcFriendship(ENTITY_THOMAS, 20);
                    AddNpcFriendship(ENTITY_JEFF, 20);
                    AddNpcFriendship(ENTITY_SASHA, 20);
                    AddNpcFriendship(ENTITY_KAI, 20);
                    AddNpcFriendship(ENTITY_POPURI, 20);
                    AddNpcFriendship(ENTITY_ZACK, 20);
                }
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationTransition_EnterBeachCottageWithFestivalExitGuardAndEventStateCleanup_BeachDayFestivalConcludesAndReturnsPlayerToWork);
                CloseTalkWindow();
                DisableScriptedNpcControl();
                VarSet(VAR_BEACH_DAY_FESTIVAL_PHASE, FESTIVAL_PHASE_ADVANCED);
                ClearContestAnimal(ANIMAL_KIND_DOG);
                VarSet(VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
                ClearEntityEventScript(ENTITY_THOMAS);
                ClearEntityEventScript(ENTITY_JEFF);
                ClearEntityEventScript(ENTITY_SASHA);
                ClearEntityEventScript(ENTITY_KAI);
                ClearEntityEventScript(ENTITY_POPURI);
                ClearEntityEventScript(ENTITY_ZACK);
                ChangeMap(MAP_BEACH_HOUSE, X(120), Y(208));
                SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                return;
            }
        }
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_BEACH_HOUSE, X(120), Y(208));
        SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
