#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1275_FestivalEvent_FireworksFestival_Invitation_Cliff.h"

void EventScript_1275_FestivalEvent_FireworksFestival_Invitation_Cliff(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    if (HasMetNpc(ENTITY_CLIFF) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_CLIFF);
    }
    SetEntityFacing(ENTITY_CLIFF, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (WasNpcSpokenToJustNow(ENTITY_CLIFF) == FALSE)
    {
        AddNpcFriendship(ENTITY_CLIFF, 5);
    }
    MarkNpcSpokenTo(ENTITY_CLIFF);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_CLIFF);
    }
    var_1 = VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED;
    var_2 = VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED;
    var_3 = VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE;
    var_4 = VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED;
    if (var_1 && var_3 && GetMarriageCandidateLove(ENTITY_CLIFF) < LOVE_HEART_GREEN_MIN || var_4 || var_2)
    {
        ShowTalkMessage(gText_FestivalEvent_FireworksFestival_Invitation_Cliff_ImSoExcitedILoveFireworks);
        CloseTalkWindow();
    }
    else
    {
        if (var_3 && var_1 && GetMarriageCandidateLove(ENTITY_CLIFF) >= LOVE_HEART_GREEN_MIN)
        {
            ShowTalkMessage(gText_FestivalEvent_FireworksFestival_Invitation_Cliff_ImExcitedICantWait);
            CloseTalkWindow();
            OpenTalkWindow();
            var_0 = ShowTalkPromptWith2Choices(gText_FestivalEvent_FireworksFestival_Invitation_Cliff_LetsWatchThemTogether, gText_FestivalEvent_FireworksFestival_Invitation_Cliff_Ask, gText_FestivalEvent_FireworksFestival_Invitation_Cliff_DontAsk);
            switch (var_0)
            {
                case PROMPT_CHOICE_OPTION_1:
                    CloseTalkWindow();
                    VarSet(VAR_FIREWORKS_FESTIVAL_PARTNER, FESTIVAL_FIREWORKS_PARTNER_CLIFF);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkHeartIndicator(ENTITY_CLIFF);
                    ShowTalkMessage(gText_FestivalEvent_FireworksFestival_Invitation_Cliff_YouWantToWatchItTogether);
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
            if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
                VarSet(VAR_FIREWORKS_FESTIVAL_PARTNER, FESTIVAL_FIREWORKS_PARTNER_CLIFF);
                SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                SetTalkNameplateCharacter(ENTITY_CLIFF);
                ShowTalkHeartIndicator(ENTITY_CLIFF);
                ShowTalkMessage(gText_FestivalEvent_FireworksFestival_Invitation_Cliff_HeyNickNameThisIsAGood);
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                JumpToScript(EventScript_1272_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing);
            }
        }
    }
    CloseTalkWindow();
    if (WasNpcSpokenToJustNow(ENTITY_RICK) && WasNpcSpokenToJustNow(ENTITY_GRAY) && WasNpcSpokenToJustNow(ENTITY_DOCTOR) && (VarGet(VAR_YEAR) == 1 && WasNpcSpokenToJustNow(ENTITY_CLIFF) || VarGet(VAR_YEAR) != 1 && (WasNpcSpokenToJustNow(ENTITY_CLIFF) || VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE)) && WasNpcSpokenToJustNow(ENTITY_KAI) && WasNpcSpokenToJustNow(ENTITY_KAREN) && WasNpcSpokenToJustNow(ENTITY_ELLI) && WasNpcSpokenToJustNow(ENTITY_ANN) && WasNpcSpokenToJustNow(ENTITY_POPURI) && WasNpcSpokenToJustNow(ENTITY_MARY))
    {
        VarSet(VAR_FIREWORKS_FESTIVAL_PARTNER, FESTIVAL_FIREWORKS_PARTNER_NONE);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        JumpToScript(EventScript_1272_FestivalEvent_FireworksFestival_PartnerDialogueAndClosing);
    }
    SetEntityFacing(ENTITY_CLIFF, FACING_RIGHT);
}
