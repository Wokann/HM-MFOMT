#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0350_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice.h"

void EventScript_0350_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice(void)
{
    int var_0;
    if (VarGet(VAR_KAI_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
        SetTalkNameplateCharacter(ENTITY_KAI);
        ShowTalkHeartIndicator(ENTITY_KAI);
        ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_KaiAnniversaryExitQuestion);
        CloseTalkWindow();
        return;
    }
    else
    {
        if (VarGet(VAR_CLIFF_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_Shared_CliffRickAndGrayAnniversaryExitQuestion);
            CloseTalkWindow();
            return;
        }
        else
        {
            if (VarGet(VAR_DOCTOR_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                SetTalkNameplateCharacter(ENTITY_DOCTOR);
                ShowTalkHeartIndicator(ENTITY_DOCTOR);
                ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_DoctorAnniversaryExitQuestion);
                CloseTalkWindow();
                return;
            }
            else
            {
                if (VarGet(VAR_RICK_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                {
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_RICK);
                    ShowTalkHeartIndicator(ENTITY_RICK);
                    ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_Shared_CliffRickAndGrayAnniversaryExitQuestion);
                    CloseTalkWindow();
                    return;
                }
                else
                {
                    if (VarGet(VAR_GRAY_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                    {
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                        SetTalkNameplateCharacter(ENTITY_GRAY);
                        ShowTalkHeartIndicator(ENTITY_GRAY);
                        ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_Shared_CliffRickAndGrayAnniversaryExitQuestion);
                        CloseTalkWindow();
                        return;
                    }
                    else
                    {
                        if (VarGet(VAR_WON_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                        {
                            OpenTalkWindow();
                            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_WON);
                            ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_WonSpouseFamilyExitQuestion);
                            CloseTalkWindow();
                            return;
                        }
                        else
                        {
                            if (VarGet(VAR_GOURMET_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                            {
                                OpenTalkWindow();
                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                SetTalkNameplateCharacter(ENTITY_GOURMET);
                                ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_GourmetAnniversaryExitQuestion);
                                CloseTalkWindow();
                                return;
                            }
                            else
                            {
                                if (VarGet(VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                {
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_KAPPA);
                                    ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_KappaSpouseFamilyExitQuestion);
                                    CloseTalkWindow();
                                    return;
                                }
                                else
                                {
                                    if (VarGet(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                    {
                                        OpenTalkWindow();
                                        SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
                                        SetTalkNameplateCharacter(ENTITY_KAI);
                                        ShowTalkHeartIndicator(ENTITY_KAI);
                                        ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_Shared_KaiCliffDoctorRickAndGrayFamilyEventExitQuestion);
                                        CloseTalkWindow();
                                        return;
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                        {
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                                            SetTalkNameplateCharacter(ENTITY_CLIFF);
                                            ShowTalkHeartIndicator(ENTITY_CLIFF);
                                            ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_Shared_KaiCliffDoctorRickAndGrayFamilyEventExitQuestion);
                                            CloseTalkWindow();
                                            return;
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                            {
                                                OpenTalkWindow();
                                                SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                                                SetTalkNameplateCharacter(ENTITY_DOCTOR);
                                                ShowTalkHeartIndicator(ENTITY_DOCTOR);
                                                ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_Shared_KaiCliffDoctorRickAndGrayFamilyEventExitQuestion);
                                                CloseTalkWindow();
                                                return;
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                {
                                                    OpenTalkWindow();
                                                    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                                                    SetTalkNameplateCharacter(ENTITY_RICK);
                                                    ShowTalkHeartIndicator(ENTITY_RICK);
                                                    ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_Shared_KaiCliffDoctorRickAndGrayFamilyEventExitQuestion);
                                                    CloseTalkWindow();
                                                    return;
                                                }
                                                else
                                                {
                                                    if (VarGet(VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                    {
                                                        OpenTalkWindow();
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                        SetTalkNameplateCharacter(ENTITY_GRAY);
                                                        ShowTalkHeartIndicator(ENTITY_GRAY);
                                                        ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_Shared_KaiCliffDoctorRickAndGrayFamilyEventExitQuestion);
                                                        CloseTalkWindow();
                                                        return;
                                                    }
                                                    else
                                                    {
                                                        if (VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                        {
                                                            OpenTalkWindow();
                                                            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                            SetTalkNameplateCharacter(ENTITY_WON);
                                                            ShowTalkHeartIndicator(ENTITY_WON);
                                                            ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_WonSpouseFamilyExitQuestion);
                                                            CloseTalkWindow();
                                                            return;
                                                        }
                                                        else
                                                        {
                                                            if (VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                            {
                                                                OpenTalkWindow();
                                                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                                SetTalkNameplateCharacter(ENTITY_GOURMET);
                                                                ShowTalkHeartIndicator(ENTITY_GOURMET);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                                ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_GourmetFamilyEventExitQuestion);
#elif defined(REGION_US)
                                                                ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_GourmetAnniversaryExitQuestion);
#endif
                                                                CloseTalkWindow();
                                                                return;
                                                            }
                                                            else
                                                            {
                                                                if (VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                {
                                                                    OpenTalkWindow();
                                                                    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                                                                    SetTalkNameplateCharacter(ENTITY_KAPPA);
                                                                    ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_KappaSpouseFamilyExitQuestion);
                                                                    CloseTalkWindow();
                                                                    return;
                                                                }
                                                                else
                                                                {
                                                                    if (VarGet(VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                    {
                                                                        OpenTalkWindow();
                                                                        ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_YouCantLeaveBabyAlone);
                                                                        CloseTalkWindow();
                                                                        return;
                                                                    }
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (VarGet(VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        OpenTalkWindow();
        switch (RandomIntInclusive(0, 4))
        {
            case 0:
                SetTalkNameplateCharacter(ENTITY_POPURI);
                SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
                break;
            case 1:
                SetTalkNameplateCharacter(ENTITY_MARY);
                SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
                break;
            case 2:
                SetTalkNameplateCharacter(ENTITY_KAREN);
                SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
                break;
            case 3:
                SetTalkNameplateCharacter(ENTITY_ELLI);
                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                break;
            case 4:
                SetTalkNameplateCharacter(ENTITY_ANN);
                SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                break;
        }
        ShowTalkMessage(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_WhatAreYouDoing);
        CloseTalkWindow();
        return;
    }
    OpenTalkWindow();
    var_0 = ShowTalkPromptWith2Choices(gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_ChoiceTakeBath, gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_Yes, gText_LocationInteraction_FarmhouseBathroomUseAndFamilyExitChoice_No);
    CloseTalkWindow();
    if (var_0 == PROMPT_CHOICE_OPTION_2)
    {
        return;
    }
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
    OpenDoor(DOOR_FARMHOUSE_BATHROOM);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityXTo(ENTITY_PLAYER, X(20), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    MoveEntityYTo(ENTITY_PLAYER, Y(52), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    ChangePlayerStaminaAndFatigue(20, NEG(20));
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_WATERING_CAN_POUR);
    WaitFrames(10);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_WATERING_CAN_POUR);
    WaitFrames(10);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_WATERING_CAN_POUR);
    WaitFrames(120);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_THROWN_ITEM_LANDS);
    WaitFrames(60);
    if (VarGet(VAR_HOUR) == 5 && VarGet(VAR_MINUTE) >= 30)
    {
        CloseDoor(DOOR_FARMHOUSE_BATHROOM);
        SetGameTime(6, 0);
        ClearPreservedPlayerLocation();
        ChangePlayerStaminaAndFatigue(0, 10);
        JumpToScript(EventScript_1048_SystemEvent_AdvanceToNextDay);
    }
    else
    {
        if (VarGet(VAR_MINUTE) >= 30)
        {
            if (VarGet(VAR_HOUR) == 23)
            {
                SetGameTime(0, VarGet(VAR_MINUTE) - 30);
            }
            else
            {
                SetGameTime(VarGet(VAR_HOUR) + 1, VarGet(VAR_MINUTE) - 30);
            }
        }
        else
        {
            SetGameTime(VarGet(VAR_HOUR), VarGet(VAR_MINUTE) + 30);
        }
    }
    SetEntityPosition(ENTITY_PLAYER, X(20), Y(52), FACING_DOWN);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(64), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    CloseDoor(DOOR_FARMHOUSE_BATHROOM);
}
