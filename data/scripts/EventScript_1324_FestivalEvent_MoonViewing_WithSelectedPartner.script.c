#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1324_FestivalEvent_MoonViewing_WithSelectedPartner.h"

void EventScript_1324_FestivalEvent_MoonViewing_WithSelectedPartner(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6, var_7, var_8, var_9;
    switch (VarGet(VAR_FESTIVAL_MOON_VIEWING_PARTNER_INDEX))
    {
        case FESTIVAL_MOON_VIEWING_PARTNER_RICK:
            var_1 = ENTITY_RICK;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_CLIFF:
            var_1 = ENTITY_CLIFF;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_KAI:
            var_1 = ENTITY_KAI;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_GRAY:
            var_1 = ENTITY_GRAY;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_DOCTOR:
            var_1 = ENTITY_DOCTOR;
            break;
    }
    switch (var_1)
    {
        case ENTITY_RICK:
            var_3 = TALK_PORTRAIT_RICK_HAPPY;
            var_4 = 2;
            var_5 = 3;
            var_6 = 4;
            var_8 = 6;
            var_9 = 0;
            break;
        case ENTITY_CLIFF:
            var_3 = TALK_PORTRAIT_CLIFF_HAPPY;
            var_4 = 25;
            var_5 = 26;
            var_6 = 27;
            var_7 = 28;
            var_8 = 29;
            var_9 = 23;
            break;
        case ENTITY_KAI:
            var_3 = TALK_PORTRAIT_KAI_HAPPY;
            var_4 = 155;
            var_5 = 156;
            var_6 = 157;
            var_8 = 159;
            var_9 = 153;
            break;
        case ENTITY_GRAY:
            var_3 = TALK_PORTRAIT_GRAY_HAPPY;
            var_4 = 162;
            var_5 = 163;
            var_6 = 164;
            var_7 = 165;
            var_8 = 167;
            var_9 = 160;
            break;
        case ENTITY_DOCTOR:
            var_3 = TALK_PORTRAIT_DOCTOR_HAPPY;
            var_4 = 37;
            var_5 = 38;
            var_6 = 39;
            var_8 = 41;
            var_9 = 35;
            break;
    }
    switch (var_1)
    {
        case ENTITY_RICK:
            var_2 = 531;
            break;
        case ENTITY_CLIFF:
            var_2 = 647;
            break;
        case ENTITY_KAI:
            var_2 = 2366;
            break;
        case ENTITY_GRAY:
            var_2 = 2513;
            break;
        case ENTITY_DOCTOR:
            var_2 = 824;
            break;
    }
    SetEntityFacing(var_1, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(var_1);
    ShowTalkHeartIndicator(var_1);
    switch (var_1)
    {
        case ENTITY_RICK:
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_TonightIsTheMoonViewingFestival);
            break;
        case ENTITY_CLIFF:
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_LookTheMoonIsVeryBeautiful);
            break;
        case ENTITY_KAI:
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_HeyYouMadeItIJust);
            break;
        case ENTITY_GRAY:
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_GrayInvitesPlayer);
            break;
        case ENTITY_DOCTOR:
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_DoYouWantToGoTo);
            break;
    }
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FestivalEvent_MoonViewing_WithSelectedPartner_ChoiceStayUp, gText_FestivalEvent_MoonViewing_WithSelectedPartner_ChoiceGoToBed);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            AddMarriageCandidateLove(var_1, 1000);
            OpenTalkWindow();
            SetTalkPortrait(var_3);
            SetTalkNameplateCharacter(var_1);
            ShowTalkHeartIndicator(var_1);
            switch (var_1)
            {
                case ENTITY_RICK:
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_SelectedPartnerAcceptsInvitation);
                    break;
                case ENTITY_CLIFF:
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_CliffAcceptsInvitation);
                    break;
                case ENTITY_KAI:
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_KaiAcceptsInvitation);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_SelectedPartnerAcceptsInvitation);
#endif
                    break;
                case ENTITY_GRAY:
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_GrayAcceptsInvitation);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_SelectedPartnerAcceptsInvitation);
#endif
                    break;
                case ENTITY_DOCTOR:
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_DoctorAcceptsInvitation);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_SelectedPartnerAcceptsInvitation);
#endif
                    break;
            }
            CloseTalkWindow();
            MarkNpcSpokenTo(var_1);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            JumpToScript(EventScript_1323_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift);
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkNameplateCharacter(var_1);
            ShowTalkHeartIndicator(var_1);
            switch (var_1)
            {
                case ENTITY_RICK:
                    SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_ISeeThatsOkay);
                    break;
                case ENTITY_CLIFF:
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_SURPRISED);
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_ThatsTooBad);
                    break;
                case ENTITY_KAI:
                    SetTalkPortrait(TALK_PORTRAIT_KAI_AFRAID);
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_YouAreMissingOutALot);
                    break;
                case ENTITY_GRAY:
                    SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_GrayDeclinesBecauseItIsLate);
                    break;
                case ENTITY_DOCTOR:
                    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_AFRAID);
                    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_DoctorDeclinesWithRegret);
                    break;
            }
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithSelectedPartner_PlayerGoesToBedEarly);
            CloseTalkWindow();
            DisableScriptedNpcControl();
            ClearEntityEventScript(var_1);
            VarSet(VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
            MarkNpcSpokenTo(var_1);
            JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
            break;
    }
}
