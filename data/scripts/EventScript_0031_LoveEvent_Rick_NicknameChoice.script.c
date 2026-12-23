#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0031_LoveEvent_Rick_NicknameChoice.h"

void EventScript_0031_LoveEvent_Rick_NicknameChoice(void)
{
    int var_0;
    VarSet(VAR_RICK_NICKNAME_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    ChangeMap(MAP_FARMHOUSE, X(303), Y(148));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(303), Y(148), FACING_RIGHT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_RICK, X(320), Y(148), FACING_LEFT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_LoveEvent_Rick_Nickname_RickIntroducesNicknameChoice);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show4TalkChoices(gText_LoveEvent_Rick_Nickname_ChoiceUsePlayerName, gText_LoveEvent_Rick_Nickname_ChoiceChicky, gText_LoveEvent_Rick_Nickname_ChoiceHoney, gText_LoveEvent_Rick_Nickname_ChoiceCustomNickname);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            SetPlayerNicknameForSpouse(gText_LoveEvent_Rick_Nickname_PlayerNameNicknameValue);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_Nickname_RickConfirmsSelectedNickname);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            SetPlayerNicknameForSpouse(gText_LoveEvent_Rick_Nickname_ChoiceChicky);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_LoveEvent_Rick_Nickname_RickConfirmsChickyNickname);
#elif defined(REGION_US)
            ShowTalkMessage(gText_LoveEvent_Rick_Nickname_RickConfirmsSelectedNickname);
#endif
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_3:
#if defined(BUGFIX) || defined(REGION_JP)
            SetPlayerNicknameForSpouse(gText_LoveEvent_Rick_Nickname_ChoiceHoney);
#elif defined(REGION_US)
            SetPlayerNicknameForSpouse(gText_LoveEvent_Rick_Nickname_HiddenJapaneseHoneyNicknameValue);
#endif
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_Nickname_RickConfirmsSelectedNickname);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_4:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_Nickname_RickRequestsAnotherNickname);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenNameEntry(NAME_ENTRY_PLAYER_NICKNAME, NAME_ENTRY_SINGLETON_SLOT);
            PreparePlayerForScriptedAnimation();
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_Nickname_RickConfirmsCustomNickname);
            CloseTalkWindow();
            break;
    }
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_LoveEvent_Rick_Nickname_RickAsksToContinuePoultryFarmWork);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_LoveEvent_Rick_Nickname_ChoiceAllowPoultryFarmWork, gText_LoveEvent_Rick_Nickname_ChoiceDeclinePoultryFarmWork);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_Nickname_RickThanksPlayerForPermission);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_Nickname_RickReassuresPlayerAboutMarriage);
            CloseTalkWindow();
            break;
    }
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    MarkNpcSpokenTo(ENTITY_RICK);
    VarSet(VAR_RICK_NICKNAME_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_LoveEvent_Rick_Nickname_RickAnticipatesNewLife);
    CloseTalkWindow();
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
