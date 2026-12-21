#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0801_FamilyEvent_Doug_BirthdayGiftFromAnn.h"

void EventScript_0801_FamilyEvent_Doug_BirthdayGiftFromAnn(void)
{
    EnableScriptedNpcControl();
    ChangeMap(MAP_INN_BACK_ROOM, X(68), Y(80));
    SetEntityPosition(ENTITY_PLAYER, X(103), Y(224), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_DOUG, X(48), Y(80), FACING_UP);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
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
    SetEntityFacing(ENTITY_DOUG, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_FamilyEvent_Doug_BirthdayGiftFromAnn_DougAsksPlayerToReturnLaterWhileBusy);
    CloseTalkWindow();
    SetEntityPosition(ENTITY_ANN, X(36), Y(224), FACING_UP);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WALK);
    MoveEntityYTo(ENTITY_ANN, Y(100), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ANN);
    SetEntityFacing(ENTITY_ANN, FACING_RIGHT);
    MoveEntityXTo(ENTITY_ANN, X(48), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ANN);
    SetEntityFacing(ENTITY_ANN, FACING_UP);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityFacing(ENTITY_DOUG, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_FamilyEvent_Doug_BirthdayGiftFromAnn_AnnCallsForDoug);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_FamilyEvent_Doug_BirthdayGiftFromAnn_DougAsksWhyAnnLeftStore);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_FamilyEvent_Doug_BirthdayGiftFromAnn_AnnSaysSheHasPresentForDoug);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_FamilyEvent_Doug_BirthdayGiftFromAnn_DougAsksAboutPresent);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_FamilyEvent_Doug_BirthdayGiftFromAnn_AnnGivesPresent);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_GESTURE);
    WaitFrames(30);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    ShowEntityEmote(ENTITY_DOUG, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_AFRAID);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_FamilyEvent_Doug_BirthdayGiftFromAnn_DougAsksReasonForPresent);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_FamilyEvent_Doug_BirthdayGiftFromAnn_AnnRemindsDougOfHisBirthday);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_FamilyEvent_Doug_BirthdayGiftFromAnn_DougRemembersBirthdayAndThanksAnn);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_FamilyEvent_Doug_BirthdayGiftFromAnn_AnnReturnsToStore);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOUG_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DOUG);
    ShowTalkMessage(gText_FamilyEvent_Doug_BirthdayGiftFromAnn_DougThanksAnn);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WALK);
    SetEntityFacing(ENTITY_ANN, FACING_LEFT);
    MoveEntityXTo(ENTITY_ANN, X(36), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ANN);
    SetEntityFacing(ENTITY_ANN, FACING_DOWN);
    MoveEntityYTo(ENTITY_ANN, Y(224), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ANN);
    MoveEntityOffMap(ENTITY_ANN);
    MarkNpcSpokenTo(ENTITY_DOUG);
    EnableScriptedNpcControl();
    VarSet(VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_DOUG, EventScript_0802_FamilyEvent_Doug_BirthdayGiftFromAnn_FollowupDougDialogue);
    return;
}
