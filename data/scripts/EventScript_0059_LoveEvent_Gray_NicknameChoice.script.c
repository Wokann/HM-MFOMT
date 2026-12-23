#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0059_LoveEvent_Gray_NicknameChoice.h"

void EventScript_0059_LoveEvent_Gray_NicknameChoice(void)
{
    int var_0;
    ChangeMap(MAP_FARMHOUSE, X(303), Y(148));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(303), Y(148), FACING_RIGHT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_GRAY, X(320), Y(148), FACING_LEFT);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_Nickname_GrayIntroducesNicknameChoice);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show4TalkChoices(gText_LoveEvent_Gray_Nickname_ChoiceUsePlayerName, gText_LoveEvent_Gray_Nickname_ChoiceMyDiamond, gText_LoveEvent_Gray_Nickname_ChoiceHoney, gText_LoveEvent_Gray_Nickname_ChoiceCustomNickname);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            SetPlayerNicknameForSpouse(gText_LoveEvent_Gray_Nickname_PlayerNameNicknameValue);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_Nickname_GrayConfirmsSelectedNickname);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            SetPlayerNicknameForSpouse(gText_LoveEvent_Gray_Nickname_ChoiceMyDiamond);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_Nickname_GrayConfirmsSelectedNickname);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_3:
#if defined(REGION_US) && !defined(UNIFY_REGIONS)
            SetPlayerNicknameForSpouse(gText_LoveEvent_Gray_Nickname_HiddenJapaneseHoneyNicknameValue);
#endif
            SetPlayerNicknameForSpouse(gText_LoveEvent_Gray_Nickname_ChoiceHoney);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_Nickname_GrayConfirmsSelectedNickname);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_4:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_Nickname_GrayRequestsAnotherNickname);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenNameEntry(NAME_ENTRY_PLAYER_NICKNAME, NAME_ENTRY_SINGLETON_SLOT);
            PreparePlayerForScriptedAnimation();
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_LoveEvent_Gray_Nickname_GrayConfirmsCustomNickname);
            CloseTalkWindow();
            break;
    }
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_Nickname_GrayExplainsBlacksmithCommute);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_GRAY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_LoveEvent_Gray_Nickname_GrayThanksPlayer);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_GRAY);
    VarSet(VAR_GRAY_NICKNAME_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_LoveEvent_Gray_Nickname_GrayAnticipatesNewLife);
    CloseTalkWindow();
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
