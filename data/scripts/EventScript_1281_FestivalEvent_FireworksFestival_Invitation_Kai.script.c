#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1281_FestivalEvent_FireworksFestival_Invitation_Kai.h"

void EventScript_1281_FestivalEvent_FireworksFestival_Invitation_Kai(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    if (HasMetNpc(ENTITY_KAI) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_KAI);
    }
    SetEntityFacing(ENTITY_KAI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (WasNpcSpokenToJustNow(ENTITY_KAI) == FALSE)
    {
        AddNpcFriendship(ENTITY_KAI, 5);
    }
    MarkNpcSpokenTo(ENTITY_KAI);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAI);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_KAI);
    }
    var_1 = VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED;
    var_2 = VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED;
    var_3 = VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE;
    var_4 = VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED;
    if (var_1 && var_3 && GetMarriageCandidateLove(ENTITY_KAI) < LOVE_HEART_GREEN_MIN || var_4 || var_2)
    {
        ShowTalkMessage(gText_FestivalEvent_FireworksFestival_Invitation_Kai_SummerIsAboutBeachAndFireworks);
        CloseTalkWindow();
    }
    else
    {
        if (var_3 && var_1 && GetMarriageCandidateLove(ENTITY_KAI) >= LOVE_HEART_GREEN_MIN)
        {
            ShowTalkMessage(gText_FestivalEvent_FireworksFestival_Invitation_Kai_PlayerIsThatLocationOkayYou);
            CloseTalkWindow();
            OpenTalkWindow();
            var_0 = ShowTalkPromptWith2Choices(gText_FestivalEvent_FireworksFestival_Invitation_Kai_LetsWatchThemTogether, gText_FestivalEvent_FireworksFestival_Invitation_Kai_Ask, gText_FestivalEvent_FireworksFestival_Invitation_Kai_DontAsk);
            switch (var_0)
            {
                case PROMPT_CHOICE_OPTION_1:
                    CloseTalkWindow();
                    VarSet(VAR_FIREWORKS_FESTIVAL_PARTNER, FESTIVAL_FIREWORKS_PARTNER_KAI);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_KAI);
                    ShowTalkHeartIndicator(ENTITY_KAI);
                    ShowTalkMessage(gText_FestivalEvent_FireworksFestival_Invitation_Kai_SureWhyNotThisIsA);
                    CloseTalkWindow();
                    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                    JumpToScript(EventScript_1272_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing);
                    break;
                case PROMPT_CHOICE_OPTION_2:
                    CloseTalkWindow();
                    break;
            }
        }
        else
        {
            if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
                VarSet(VAR_FIREWORKS_FESTIVAL_PARTNER, FESTIVAL_FIREWORKS_PARTNER_KAI);
                SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
                SetTalkNameplateCharacter(ENTITY_KAI);
                ShowTalkHeartIndicator(ENTITY_KAI);
                ShowTalkMessage(gText_FestivalEvent_FireworksFestival_Invitation_Kai_WhatAreYouDoingIFound);
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                JumpToScript(EventScript_1272_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing);
            }
        }
    }
    if (WasNpcSpokenToJustNow(ENTITY_RICK) && WasNpcSpokenToJustNow(ENTITY_GRAY) && WasNpcSpokenToJustNow(ENTITY_DOCTOR) && (VarGet(VAR_YEAR) == 1 && WasNpcSpokenToJustNow(ENTITY_CLIFF) || VarGet(VAR_YEAR) != 1 && (WasNpcSpokenToJustNow(ENTITY_CLIFF) || VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE)) && WasNpcSpokenToJustNow(ENTITY_KAI) && WasNpcSpokenToJustNow(ENTITY_KAREN) && WasNpcSpokenToJustNow(ENTITY_ELLI) && WasNpcSpokenToJustNow(ENTITY_ANN) && WasNpcSpokenToJustNow(ENTITY_POPURI) && WasNpcSpokenToJustNow(ENTITY_MARY))
    {
        VarSet(VAR_FIREWORKS_FESTIVAL_PARTNER, FESTIVAL_FIREWORKS_PARTNER_NONE);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        JumpToScript(EventScript_1272_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing);
    }
    SetEntityFacing(ENTITY_KAI, FACING_RIGHT);
}
