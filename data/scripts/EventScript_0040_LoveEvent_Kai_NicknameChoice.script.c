#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0040_LoveEvent_Kai_NicknameChoice.h"

void EventScript_0040_LoveEvent_Kai_NicknameChoice(void)
{
    int var_0;
    VarSet(VAR_KAI_NICKNAME_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    ChangeMap(MAP_FARMHOUSE, X(303), Y(148));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(303), Y(148), FACING_RIGHT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_KAI, X(320), Y(148), FACING_LEFT);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkHeartIndicator(ENTITY_KAI);
    ShowTalkMessage(gText_LoveEvent_Kai_Nickname_KaiIntroducesNicknameChoice);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show4TalkChoices(gText_LoveEvent_Kai_Nickname_ChoiceUsePlayerName, gText_LoveEvent_Kai_Nickname_ChoicePrettyCoral, gText_LoveEvent_Kai_Nickname_ChoiceHoney, gText_LoveEvent_Kai_Nickname_ChoiceCustomNickname);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            SetPlayerNicknameForSpouse(gText_LoveEvent_Kai_Nickname_PlayerNameNicknameValue);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_BLUSHING);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_LoveEvent_Kai_Nickname_KaiConfirmsPlayerNameNickname);
#elif defined(REGION_US)
            ShowTalkMessage(gText_LoveEvent_Kai_Nickname_KaiConfirmsSelectedNickname);
#endif
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            SetPlayerNicknameForSpouse(gText_LoveEvent_Kai_Nickname_ChoicePrettyCoral);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_BLUSHING);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_LoveEvent_Kai_Nickname_KaiConfirmsSelectedNickname);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_3:
            SetPlayerNicknameForSpouse(gText_LoveEvent_Kai_Nickname_ChoiceHoney);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_BLUSHING);
            SetTalkNameplateCharacter(ENTITY_KAI);
#if defined(BUGFIX) || defined(REGION_JP)
            ShowTalkHeartIndicator(ENTITY_KAI);
#endif
            ShowTalkMessage(gText_LoveEvent_Kai_Nickname_KaiConfirmsSelectedNickname);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_4:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_LoveEvent_Kai_Nickname_KaiRequestsAnotherNickname);
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenNameEntry(NAME_ENTRY_PLAYER_NICKNAME, NAME_ENTRY_SINGLETON_SLOT);
            PreparePlayerForScriptedAnimation();
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_BLUSHING);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_LoveEvent_Kai_Nickname_KaiConfirmsCustomNickname);
            CloseTalkWindow();
            break;
    }
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkHeartIndicator(ENTITY_KAI);
    ShowTalkMessage(gText_LoveEvent_Kai_Nickname_KaiAsksAboutSeasonalWork);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_LoveEvent_Kai_Nickname_ChoiceAllowSeasonalWork, gText_LoveEvent_Kai_Nickname_ChoiceDeclineSeasonalWork);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_LoveEvent_Kai_Nickname_KaiThanksPlayerForPermission);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_LoveEvent_Kai_Nickname_KaiReassuresPlayerAboutTimeTogether);
            CloseTalkWindow();
            break;
    }
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    MarkNpcSpokenTo(ENTITY_KAI);
    VarSet(VAR_KAI_NICKNAME_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_LoveEvent_Kai_Nickname_KaiAnticipatesNewLife);
    CloseTalkWindow();
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
