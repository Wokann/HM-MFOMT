#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0721_NPCEvent_Saibara_VisitsEllenFirstVisit.h"

void EventScript_0721_NPCEvent_Saibara_VisitsEllenFirstVisit(void)
{
    ChangeMap(MAP_ELLEN_HOUSE, X(84), Y(156));
    SetEntityPosition(ENTITY_ELLEN, X(128), Y(96), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLEN, ANIMATION_ELLEN_IDLE);
    SetEntityPosition(ENTITY_SAIBARA, X(128), Y(240), FACING_UP);
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_IDLE);
    SetEntityPosition(ENTITY_STU, X(176), Y(118), FACING_LEFT);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(84), Y(156), FACING_RIGHT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_WALK);
    MoveEntityYTo(ENTITY_SAIBARA, Y(118), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_SAIBARA);
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_IDLE);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    ShowTalkMessage(gText_NPCEvent_Saibara_VisitsEllenFirstVisit_SaibaraApologizesForRainyDayVisit);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Saibara_VisitsEllenFirstVisit_EllenWelcomesVisit);
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Saibara_VisitsEllenFirstVisit_EllenExpressesGladness);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_SAIBARA, ENTITY_EMOTE_HEART, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    ShowTalkMessage(gText_NPCEvent_Saibara_VisitsEllenFirstVisit_SaibaraEmbarrassedlyExplainsVisit);
    CloseTalkWindow();
    WaitFrames(60);
    SetEntityFacing(ENTITY_SAIBARA, FACING_LEFT);
    ShowEntityEmote(ENTITY_SAIBARA, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    ShowTalkMessage(gText_NPCEvent_Saibara_VisitsEllenFirstVisit_SaibaraNoticesPlayerListening);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_Saibara_VisitsEllenFirstVisit_StuRevealsPlayerWasPresent);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_SAIBARA, ENTITY_EMOTE_AFRAID, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_SAIBARA, FACING_UP);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    ShowTalkMessage(gText_NPCEvent_Saibara_VisitsEllenFirstVisit_SaibaraAwkwardlyLeaves);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_WALK);
    SetEntityFacing(ENTITY_SAIBARA, FACING_DOWN);
    MoveEntityYTo(ENTITY_SAIBARA, Y(240), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_SAIBARA);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    MoveEntityOffMap(ENTITY_SAIBARA);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Saibara_VisitsEllenFirstVisit_EllenNoticesSaibarasBlushing);
    CloseTalkWindow();
    WaitFrames(30);
    VarSet(VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    MarkNpcSpokenTo(ENTITY_SAIBARA);
    AddNpcFriendship(ENTITY_ELLEN, 20);
    AddNpcFriendship(ENTITY_SAIBARA, 20);
    AddNpcFriendship(ENTITY_STU, 20);
}
