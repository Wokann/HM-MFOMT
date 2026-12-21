#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0030_LoveEvent_Rick_Wedding.h"

void EventScript_0030_LoveEvent_Rick_Wedding(void)
{
    ChangeMap(MAP_CHURCH, X(184), Y(160));
    StopAllSoundSequences();
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_PLAYER, X(200), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_IDLE);
    SetEntityPosition(ENTITY_RICK, X(168), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(184), Y(120), FACING_DOWN);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_THOMAS, X(104), Y(155), FACING_RIGHT);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_MAY, X(264), Y(195), FACING_LEFT);
    SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_IDLE);
    SetEntityPosition(ENTITY_STU, X(104), Y(195), FACING_RIGHT);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    SetEntityPosition(ENTITY_POPURI, X(296), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    SetEntityPosition(ENTITY_LILLIA, X(256), Y(155), FACING_LEFT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    if (GetEntityMapId(ENTITY_CLIFF) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_CLIFF);
    }
    if (GetEntityMapId(ENTITY_DOCTOR) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_DOCTOR);
    }
    if (GetEntityMapId(ENTITY_DUKE) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_DUKE);
    }
    if (GetEntityMapId(ENTITY_MANNA) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_MANNA);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CEREMONIAL_CHIME);
    WaitFrames(60 * 3);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CEREMONIAL_CHIME);
    WaitFrames(60 * 3);
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_WEDDING);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_LoveEvent_Rick_Wedding_Carter_PronouncesMarriage);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_WEDDING);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_LoveEvent_Rick_Wedding_Rick_PledgesHappyFamily);
    CloseTalkWindow();
    MoveEntityXTo(ENTITY_RICK, X(184), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_WALK);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_KISS);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_HEART, FALSE);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_KISS);
    WaitFrames(90);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_IDLE);
    MoveEntityXTo(ENTITY_RICK, X(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_WALK);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_IDLE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityFacing(ENTITY_RICK, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_LoveEvent_Rick_Wedding_Thomas_CongratulatesCouple);
    CloseTalkWindow();
    MoveEntityYTo(ENTITY_PLAYER, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_RICK, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_WALK);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WEDDING_WALK);
    WaitForEntityMovement(ENTITY_PLAYER);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
    SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
    SetEntityFacing(ENTITY_LILLIA, FACING_DOWN);
    MoveEntityYTo(ENTITY_PLAYER, Y(280), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_RICK, Y(280), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_WALK);
    SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_WALK);
    MoveEntityXTo(ENTITY_STU, X(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityXTo(ENTITY_MAY, X(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_STU);
    WaitForEntityMovement(ENTITY_MAY);
    SetEntityFacing(ENTITY_STU, FACING_DOWN);
    SetEntityFacing(ENTITY_MAY, FACING_DOWN);
    MoveEntityYTo(ENTITY_STU, Y(280), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_MAY, Y(280), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_STU);
    WaitForEntityMovement(ENTITY_MAY);
    WaitFrames(60 * 2);
    AddNpcFriendship(ENTITY_CARTER, 20);
    AddNpcFriendship(ENTITY_THOMAS, 20);
    AddNpcFriendship(ENTITY_MAY, 20);
    AddNpcFriendship(ENTITY_STU, 20);
    AddNpcFriendship(ENTITY_POPURI, 255);
    AddNpcFriendship(ENTITY_LILLIA, 255);
    MarkNpcSpokenTo(ENTITY_RICK);
    MarkNpcSpokenTo(ENTITY_CARTER);
    MarkNpcSpokenTo(ENTITY_THOMAS);
    MarkNpcSpokenTo(ENTITY_MAY);
    MarkNpcSpokenTo(ENTITY_STU);
    MarkNpcSpokenTo(ENTITY_POPURI);
    MarkNpcSpokenTo(ENTITY_LILLIA);
    VarSet(VAR_RICK_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
    VarSet(VAR_WEDDING_RING_OBTAINED, TRUE);
    if (VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == TRUE && VarGet(VAR_TEN_MILLION_STEPS_RING_OBTAINED) == TRUE && VarGet(VAR_BIRTHDAY_RING_OBTAINED) == TRUE && VarGet(VAR_WEDDING_RING_OBTAINED) == TRUE && VarGet(VAR_MAILBOX_RING_OBTAINED) == TRUE && VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == TRUE && VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == TRUE && VarGet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE) != TRUE)
    {
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
        ShowTalkMessage(gText_LoveEvent_Rick_Wedding_AllSevenRingsCompletionAnnouncement);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        VarSet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, TRUE);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    RunStaffCredits();
    JumpToScript(EventScript_0031_LoveEvent_Rick_NicknameChoice);
}
