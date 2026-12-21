#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0885_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice.h"

void EventScript_0885_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice(void)
{
    int var_0, var_1;
    SetEntityFacing(ENTITY_GOURMET, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    MarkNpcSpokenTo(ENTITY_GOURMET);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkMessage(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_AreYouDoneWorking);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_Yes, gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_No);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowTalkMessage(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_ICookedAFeastForUs);
            CloseTalkWindow();
            OpenTalkWindow();
            if (VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_MyBirthday, gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_GourmetsBirthday, gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_BabySBirthday);
            }
            else
            {
                var_0 = Show3TalkChoices(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_MyBirthday, gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_GourmetsBirthday, gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_Anniversary);
            }
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_GOURMET, NEG(2000));
                    if (VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_AFRAID);
                    SetTalkNameplateCharacter(ENTITY_GOURMET);
                    ShowTalkMessage(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_NoHuhYouDontRememberYour);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    var_1 = TRUE;
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_GOURMET, 3000);
                    if (VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, 20);
                    }
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_GOURMET);
                    ShowTalkMessage(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_ThatsRightLetsCelebrate);
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
                    WaitFrames(60);
                    if (IsPlayerHoldingNothing())
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    }
                    else
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                    }
                    WaitFrames(60);
                    break;
                case CHOICE_OPTION_3:
                    CloseTalkWindow();
                    AddMarriageCandidateLove(ENTITY_GOURMET, NEG(2000));
                    if (VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        AddNpcFriendship(ENTITY_CHILD, NEG(10));
                    }
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_GOURMET);
                    if (VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_AFRAID);
                        ShowTalkMessage(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_NoHuhYouDontRememberBaby);
                    }
                    else
                    {
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_AFRAID);
                        ShowTalkMessage(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_NoHuhYouDontRememberOur);
                    }
                    CloseTalkWindow();
                    break;
            }
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowTalkMessage(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_TodayIsASpecialDaySo);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
            return;
        script_dead_jump:
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    if (var_1 == TRUE)
    {
        ShowTalkMessage(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_ItWasFunICanSleep);
    }
    else
    {
        ShowTalkMessage(gText_FamilyEvent_Gourmet_FamilyCelebrationAndAnniversaryChoice_IHaveToApologizeLater);
    }
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(ENTITY_GOURMET);
    if (VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        ClearEntityEventScript(ENTITY_CHILD);
    }
    VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
