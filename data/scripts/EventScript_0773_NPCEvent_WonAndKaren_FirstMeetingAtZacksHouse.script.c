#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0773_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse.h"

void EventScript_0773_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse(void)
{
    ChangeMap(MAP_ZACK_HOUSE, X(120), Y(141));
    SetEntityPosition(ENTITY_ZACK, X(130), Y(116), FACING_DOWN);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    SetEntityPosition(ENTITY_WON, X(191), Y(141), FACING_LEFT);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(193), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(141), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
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
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_WonWelcomesPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_ZackThanksPlayerForVisiting);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_WonAdvertisesHighQualityWares);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityXTo(ENTITY_PLAYER, X(153), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_KarenGreetsZack);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityPosition(ENTITY_KAREN, X(120), Y(240), FACING_UP);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityYTo(ENTITY_KAREN, Y(141), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_ZackRemarksKarenRarelyVisits);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_KarenExplainsSheCameFromBeachToSeeShop);
    CloseTalkWindow();
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_WonAdmiresKarensBeauty);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
    ShowEntityEmote(ENTITY_KAREN, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_KarenAsksWonsIdentity);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_ZackHesitatesWhileIntroducingWon);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_WonIntroducesHimselfAsTravelingSalesman);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_KarenIntroducesHerself);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_WON, ENTITY_EMOTE_HEART, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_WonComplimentsKarensName);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_KarenAsksToSeeWares);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_WonInvitesKarenToBrowse);
    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_WonOrdersPlayerOutOfWay);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    MoveEntityYTo(ENTITY_PLAYER, Y(116), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_WonCallsPlayerAnObstructionToBusiness);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
    MoveEntityXTo(ENTITY_KAREN, X(153), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_KarenPraisesInterestingWares);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_WonOffersKarenOneFreeItemDuringGoldenServiceTime);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_KarenAcceptsFreeItem);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_WonInvitesKarenToReturn);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_KarenPromisesToReturnAndLeaves);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    SetEntityFacing(ENTITY_KAREN, FACING_LEFT);
    MoveEntityXTo(ENTITY_KAREN, X(120), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    MoveEntityYTo(ENTITY_KAREN, Y(240), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    MoveEntityOffMap(ENTITY_KAREN);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_ZackConsidersWhatToTakeDuringGoldenServiceTime);
    CloseTalkWindow();
    WaitFrames(30);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_WonEndsGoldenServiceTimeAndDemandsPayment);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
    ShowEntityEmote(ENTITY_ZACK, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    PanCameraTo(X(153), Y(116), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    WaitForCameraMovement();
    MarkNpcSpokenTo(ENTITY_WON);
    MarkNpcSpokenTo(ENTITY_ZACK);
    MarkNpcSpokenTo(ENTITY_KAREN);
    EnableScriptedNpcControl();
    VarSet(VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_WON, EventScript_0775_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_FollowupWonDialogue);
    SetEntityEventScript(ENTITY_ZACK, EventScript_0774_NPCEvent_WonAndKaren_FirstMeetingAtZacksHouse_FollowupZackDialogue);
}
