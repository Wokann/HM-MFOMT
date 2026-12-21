#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1386_FestivalEvent_StarryNight_WithDoctorClosing.h"

void EventScript_1386_FestivalEvent_StarryNight_WithDoctorClosing(void)
{
    ChangeMap(MAP_MINERAL_CLINIC_1F, X(184), Y(320));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    SetEntityPosition(ENTITY_PLAYER, X(184), Y(320), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_DOCTOR, X(184), Y(288), FACING_DOWN);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithDoctorClosing_DoctorSuggestsFetchingCarter);
    CloseTalkWindow();
    if (VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == FALSE)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_DOCTOR);
        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
        ShowTalkHeartIndicator(ENTITY_DOCTOR);
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_StarryNight_WithDoctorClosing_AndThisIsForYouHappy);
        CloseTalkWindow();
        PreparePlayerForScriptedAnimation();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_StarryNight_WithDoctorClosing_RingObtained);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RAISE_ARMS);
        WaitFrames(60);
        RestorePlayerAfterScriptedAnimation();
        VarSet(VAR_STARRY_NIGHT_RING_OBTAINED, TRUE);
        if (VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == TRUE && VarGet(VAR_TEN_MILLION_STEPS_RING_OBTAINED) == TRUE && VarGet(VAR_BIRTHDAY_RING_OBTAINED) == TRUE && VarGet(VAR_WEDDING_RING_OBTAINED) == TRUE && VarGet(VAR_MAILBOX_RING_OBTAINED) == TRUE && VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == TRUE && VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == TRUE && VarGet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE) != TRUE)
        {
            FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
            OpenTalkWindow();
            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_WithDoctorClosing_AllSevenRingsCompletionAnnouncement);
            CloseTalkWindow();
            MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
            VarSet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, TRUE);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        }
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
    }
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
    {
        case FARMHOUSE_UPGRADE_ORIGINAL:
            ChangeMap(MAP_FARMHOUSE, X(144), Y(112));
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            ChangeMap(MAP_FARMHOUSE, X(269), Y(116));
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            ChangeMap(MAP_FARMHOUSE, X(296), Y(126));
            break;
    }
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
    {
        case FARMHOUSE_UPGRADE_ORIGINAL:
            SetEntityPosition(ENTITY_PLAYER, X(144), Y(112), FACING_LEFT);
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            SetEntityPosition(ENTITY_PLAYER, X(264), Y(126), FACING_LEFT);
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            SetEntityPosition(ENTITY_PLAYER, X(328), Y(126), FACING_LEFT);
            break;
    }
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
    {
        case FARMHOUSE_UPGRADE_ORIGINAL:
            SetEntityPosition(ENTITY_DOCTOR, X(96), Y(124), FACING_RIGHT);
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            SetEntityPosition(ENTITY_DOCTOR, X(200), Y(118), FACING_RIGHT);
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            SetEntityPosition(ENTITY_DOCTOR, X(264), Y(118), FACING_RIGHT);
            break;
    }
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
    {
        case FARMHOUSE_UPGRADE_ORIGINAL:
            SetEntityPosition(ENTITY_CARTER, X(96), Y(104), FACING_RIGHT);
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            SetEntityPosition(ENTITY_CARTER, X(200), Y(132), FACING_RIGHT);
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            SetEntityPosition(ENTITY_CARTER, X(264), Y(132), FACING_RIGHT);
            break;
    }
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
    {
        case FARMHOUSE_UPGRADE_ORIGINAL:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(114), Y(116), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE_PIE));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(128), Y(116), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_HOT_MILK));
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(224), Y(123), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE_PIE));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(240), Y(124), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_HOT_MILK));
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(288), Y(123), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE_PIE));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(304), Y(124), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_HOT_MILK));
            break;
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithDoctorClosing_ThisIsFunCarterAndI);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_CARTER);
    SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithDoctorClosing_YoureRightOurFamiliesLiveFar);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
    ShowTalkHeartIndicator(ENTITY_DOCTOR);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithDoctorClosing_ThisIsANicePartyI);
    CloseTalkWindow();
    AddMarriageCandidateLove(ENTITY_DOCTOR, 2000);
    AddNpcFriendship(ENTITY_DOCTOR, 30);
    AddNpcFriendship(ENTITY_CARTER, 30);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithDoctorClosing_APartyWithDoctorAndCarter);
    CloseTalkWindow();
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    VarSet(VAR_STARRY_NIGHT_DOCTOR_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_NONE);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
