#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1381_FestivalEvent_StarryNight_InvitationMailDelivery.h"

void EventScript_1381_FestivalEvent_StarryNight_InvitationMailDelivery(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6;
    VarSet(VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    var_1 = 4;
    var_2 = TRUE;
    var_3 = TRUE;
    var_4 = TRUE;
    var_5 = TRUE;
    if (GetMarriageCandidateLove(ENTITY_RICK) < LOVE_HEART_GREEN_MIN || VarGet(VAR_STARRY_NIGHT_RICK_INVITATION_HANDLED) == TRUE || (VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        var_1 = var_1 - 1;
        var_2 = FALSE;
    }
    if (GetMarriageCandidateLove(ENTITY_CLIFF) < LOVE_HEART_GREEN_MIN || VarGet(VAR_STARRY_NIGHT_CLIFF_INVITATION_HANDLED) == TRUE || (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) || VarGet(VAR_YEAR) > 2 && VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) != TRUE)
    {
        var_1 = var_1 - 1;
        var_3 = FALSE;
    }
    if (GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_GREEN_MIN || VarGet(VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED) == TRUE || (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        var_1 = var_1 - 1;
        var_4 = FALSE;
    }
    if (GetMarriageCandidateLove(ENTITY_DOCTOR) < LOVE_HEART_GREEN_MIN || VarGet(VAR_STARRY_NIGHT_DOCTOR_INVITATION_HANDLED) == TRUE || (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        var_1 = var_1 - 1;
        var_5 = FALSE;
    }
    ChangeMap(MAP_FARM, X(228), Y(120));
    SetEntityPosition(ENTITY_PLAYER, X(228), Y(120), FACING_DOWN);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    if (var_1 == 0)
    {
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        return;
    }
    SetEntityPosition(ENTITY_THOMAS, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    switch (var_1)
    {
        case 1:
            SetTextVariableToString(TEXT_VARIABLE_1, gText_FestivalEvent_StarryNight_InvitationMailDelivery_OneAvailableInvitationCount);
            break;
        case 2:
            SetTextVariableToString(TEXT_VARIABLE_1, gText_FestivalEvent_StarryNight_InvitationMailDelivery_TwoAvailableInvitationsCount);
            break;
        case 3:
            SetTextVariableToString(TEXT_VARIABLE_1, gText_FestivalEvent_StarryNight_InvitationMailDelivery_ThreeAvailableInvitationsCount);
            break;
        case 4:
            SetTextVariableToString(TEXT_VARIABLE_1, gText_FestivalEvent_StarryNight_InvitationMailDelivery_FourAvailableInvitationsCount);
            break;
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_InvitationMailDelivery_ThomasDeliversInvitationLettersAndRequestsReplies);
    CloseTalkWindow();
    var_6 = 0;
    do
    {
        CloseTalkWindow();
        if (var_2 == TRUE)
        {
            VarSet(VAR_STARRY_NIGHT_RICK_INVITATION_HANDLED, TRUE);
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ShowReferencePage(REFERENCE_PAGE_STARRY_NIGHT_INVITATION_RICK);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            var_0 = ShowTalkPromptWith2Choices(gText_FestivalEvent_StarryNight_InvitationMailDelivery_WhatShouldIDo, gText_FestivalEvent_StarryNight_InvitationMailDelivery_ThisIsTheOne, gText_FestivalEvent_StarryNight_InvitationMailDelivery_Reject);
            switch (var_0)
            {
                case PROMPT_CHOICE_OPTION_1:
                    CloseTalkWindow();
                    VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_RICK);
                    var_6 = 1;
                    break;
                case PROMPT_CHOICE_OPTION_2:
                    ShowTalkMessage(gText_FestivalEvent_StarryNight_InvitationMailDelivery_ISeeLeaveItToMe);
                    break;
            }
        }
        if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_NONE)
        {
            if (var_3 == TRUE)
            {
                VarSet(VAR_STARRY_NIGHT_CLIFF_INVITATION_HANDLED, TRUE);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == TRUE)
                {
                    ShowReferencePage(REFERENCE_PAGE_STARRY_NIGHT_INVITATION_CLIFF_WINERY);
                }
                else
                {
                    ShowReferencePage(REFERENCE_PAGE_STARRY_NIGHT_INVITATION_CLIFF_INN);
                }
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                var_0 = ShowTalkPromptWith2Choices(gText_FestivalEvent_StarryNight_InvitationMailDelivery_WhatShouldIDo, gText_FestivalEvent_StarryNight_InvitationMailDelivery_ThisIsTheOne, gText_FestivalEvent_StarryNight_InvitationMailDelivery_Reject);
                switch (var_0)
                {
                    case PROMPT_CHOICE_OPTION_1:
                        CloseTalkWindow();
                        VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_CLIFF);
                        var_6 = 1;
                        break;
                    case PROMPT_CHOICE_OPTION_2:
                        ShowTalkMessage(gText_FestivalEvent_StarryNight_InvitationMailDelivery_ISeeLeaveItToMe);
                        break;
                }
            }
        }
        if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_NONE)
        {
            if (var_4 == TRUE)
            {
                VarSet(VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED, TRUE);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                ShowReferencePage(REFERENCE_PAGE_STARRY_NIGHT_INVITATION_GRAY);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                var_0 = ShowTalkPromptWith2Choices(gText_FestivalEvent_StarryNight_InvitationMailDelivery_WhatShouldIDo, gText_FestivalEvent_StarryNight_InvitationMailDelivery_ThisIsTheOne, gText_FestivalEvent_StarryNight_InvitationMailDelivery_Reject);
                switch (var_0)
                {
                    case PROMPT_CHOICE_OPTION_1:
                        CloseTalkWindow();
                        VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_GRAY);
                        var_6 = 1;
                        break;
                    case PROMPT_CHOICE_OPTION_2:
                        ShowTalkMessage(gText_FestivalEvent_StarryNight_InvitationMailDelivery_ISeeLeaveItToMe);
                        break;
                }
            }
        }
        if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_NONE)
        {
            if (var_5 == TRUE)
            {
                VarSet(VAR_STARRY_NIGHT_DOCTOR_INVITATION_HANDLED, TRUE);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                ShowReferencePage(REFERENCE_PAGE_STARRY_NIGHT_INVITATION_DOCTOR);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                var_0 = ShowTalkPromptWith2Choices(gText_FestivalEvent_StarryNight_InvitationMailDelivery_WhatShouldIDo, gText_FestivalEvent_StarryNight_InvitationMailDelivery_ThisIsTheOne, gText_FestivalEvent_StarryNight_InvitationMailDelivery_Reject);
                switch (var_0)
                {
                    case PROMPT_CHOICE_OPTION_1:
                        CloseTalkWindow();
                        VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_DOCTOR);
                        var_6 = 1;
                        break;
                    case PROMPT_CHOICE_OPTION_2:
                        ShowTalkMessage(gText_FestivalEvent_StarryNight_InvitationMailDelivery_ISeeLeaveItToMe);
                        break;
                }
            }
        }
        if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_NONE)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            var_0 = ShowTalkPromptWith2Choices(gText_FestivalEvent_StarryNight_InvitationMailDelivery_DeclineInvitationThisYear, gText_FestivalEvent_StarryNight_InvitationMailDelivery_Yes, gText_FestivalEvent_StarryNight_InvitationMailDelivery_No);
            switch (var_0)
            {
                case PROMPT_CHOICE_OPTION_1:
                    ShowTalkMessage(gText_FestivalEvent_StarryNight_InvitationMailDelivery_ISeeLeaveItToMe);
                    var_6 = 10;
                    break;
                case PROMPT_CHOICE_OPTION_2:
                    var_6 = 0;
                    break;
            }
        }
    }
    while (var_6 == 0);
    if (var_6 == 1)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_FestivalEvent_StarryNight_InvitationMailDelivery_OkayHellBeHappyLeaveIt);
    }
    CloseTalkWindow();
    SetEntityFacing(ENTITY_THOMAS, FACING_RIGHT);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_WALK);
    MoveEntityXTo(ENTITY_THOMAS, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_THOMAS);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityFacing(ENTITY_THOMAS, FACING_UP);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_WALK);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityYTo(ENTITY_THOMAS, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_THOMAS);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    MoveEntityOffMap(ENTITY_THOMAS);
    return;
}
