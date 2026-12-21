#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0859_WeddingEvent_Gourmet_CeremonyAndNicknameSelection.h"

void EventScript_0859_WeddingEvent_Gourmet_CeremonyAndNicknameSelection(void)
{
    int var_0;
    ChangeMap(MAP_CHURCH, X(184), Y(160));
    StopAllSoundSequences();
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_PLAYER, X(200), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_IDLE);
    SetEntityPosition(ENTITY_GOURMET, X(168), Y(152), FACING_DOWN);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityPosition(ENTITY_CARTER, X(184), Y(120), FACING_DOWN);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityPosition(ENTITY_THOMAS, X(104), Y(155), FACING_RIGHT);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_MAY, X(264), Y(195), FACING_LEFT);
    SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_IDLE);
    SetEntityPosition(ENTITY_STU, X(104), Y(195), FACING_RIGHT);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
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
    if (GetEntityMapId(ENTITY_POPURI) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_POPURI);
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
    ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_CarterInvitesWeddingKiss);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    SetEntityFacing(ENTITY_GOURMET, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_GourmetPromisesHappyMarriage);
    CloseTalkWindow();
    MoveEntityXTo(ENTITY_PLAYER, X(184), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_WALK);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_KISS);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_HEART, FALSE);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    WaitFrames(90);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_IDLE);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    MoveEntityXTo(ENTITY_PLAYER, X(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_WALK);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_IDLE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_ThomasCongratulatesNewlyweds);
    CloseTalkWindow();
    MoveEntityYTo(ENTITY_PLAYER, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_GOURMET, Y(179), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WEDDING_WALK);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_WALK);
    WaitForEntityMovement(ENTITY_PLAYER);
    WaitForEntityMovement(ENTITY_GOURMET);
    SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
    MoveEntityYTo(ENTITY_PLAYER, Y(280), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_GOURMET, Y(280), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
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
    MarkNpcSpokenTo(ENTITY_GOURMET);
    MarkNpcSpokenTo(ENTITY_CARTER);
    MarkNpcSpokenTo(ENTITY_THOMAS);
    MarkNpcSpokenTo(ENTITY_MAY);
    MarkNpcSpokenTo(ENTITY_STU);
    VarSet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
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
        ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_AllSevenRingsCompletionAnnouncement);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
        VarSet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, TRUE);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    RunStaffCredits();
    ChangeMap(MAP_FARMHOUSE, X(303), Y(148));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(303), Y(148), FACING_RIGHT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_GOURMET, X(320), Y(148), FACING_LEFT);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_GourmetAsksPlayerNickname);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show4TalkChoices(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_ChoicePlayerName, gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_ChoiceChicky, gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_ChoiceHoney, gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_ChoiceCustomNickname);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            SetPlayerNicknameForSpouse(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_DefaultPlayerName);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_GourmetConfirmsNickname);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            SetPlayerNicknameForSpouse(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_ChoiceChicky);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_GourmetConfirmsNickname);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_3:
            SetPlayerNicknameForSpouse(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_ChoiceHoney);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_GourmetConfirmsNickname);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_4:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_GourmetRequestsCustomNickname);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenNameEntry(NAME_ENTRY_SPOUSE_NICKNAME, NAME_ENTRY_SINGLETON_SLOT);
            PreparePlayerForScriptedAnimation();
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_GourmetConfirmsNickname);
            CloseTalkWindow();
            break;
    }
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_GourmetExplainsContinuingWorkAfterMarriage);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_GourmetThanksPlayer);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_GOURMET);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_WeddingEvent_Gourmet_CeremonyAndNicknameSelection_PlayerAnticipatesMarriedLifeStartingTomorrow);
    CloseTalkWindow();
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
