#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0735_NPCEvent_Basil_PublishingAward.h"

void EventScript_0735_NPCEvent_Basil_PublishingAward(void)
{
    EnableScriptedNpcControl();
    ChangeMap(MAP_BASIL_HOUSE_1F, X(68), Y(80));
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(152), FACING_LEFT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_BASIL, X(48), Y(80), FACING_DOWN);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    SetEntityPosition(ENTITY_ANNA, X(28), Y(100), FACING_UP);
    SetEntityAnimation(ENTITY_ANNA, ANIMATION_ANNA_IDLE);
    SetEntityPosition(ENTITY_MARY, X(48), Y(100), FACING_UP);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_IDLE);
    SetEntityPosition(ENTITY_GRAY, X(68), Y(100), FACING_UP);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_AnnaCongratulatesBasil);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_MaryCongratulatesBasil);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_GrayCongratulatesBasil);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_BASIL, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_BasilThanksFamilyAndFriends);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityXTo(ENTITY_PLAYER, X(88), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    MoveEntityYTo(ENTITY_PLAYER, Y(80), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    MoveEntityXTo(ENTITY_PLAYER, X(68), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_BasilWelcomesPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_MaryAnnouncesBasilsBookAward);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_BasilDownplaysAward);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_GrayAffirmsAwardImportance);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_MaryAffirmsFamilyPride);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(30);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_BasilAcceptsPraise);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_AnnaRenewsLoveForBasil);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BASIL_HAPPY);
    SetTalkNameplateCharacter(ENTITY_BASIL);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_BasilReactsEmbarrassed);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_BASIL);
    MarkNpcSpokenTo(ENTITY_MARY);
    EnableScriptedNpcControl();
    VarSet(VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_BASIL, EventScript_0736_NPCEvent_Basil_PublishingAward_FollowupBasilDialogue);
    SetEntityEventScript(ENTITY_ANNA, EventScript_0738_NPCEvent_Basil_PublishingAward_FollowupAnnaDialogue);
    SetEntityEventScript(ENTITY_MARY, EventScript_0737_NPCEvent_Basil_PublishingAward_FollowupMaryDialogue);
    SetEntityEventScript(ENTITY_GRAY, EventScript_0739_NPCEvent_Basil_PublishingAward_FollowupGrayDialogue);
    return;
}
