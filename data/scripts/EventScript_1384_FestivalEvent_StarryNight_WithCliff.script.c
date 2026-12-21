#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1384_FestivalEvent_StarryNight_WithCliff.h"

void EventScript_1384_FestivalEvent_StarryNight_WithCliff(void)
{
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == TRUE)
    {
        ChangeMap(MAP_AJA_WINERY_STORAGE_1F, X(120), Y(208));
        SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
        SetEntityPosition(ENTITY_CLIFF, X(64), Y(136), FACING_LEFT);
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    }
    else
    {
        ChangeMap(MAP_INN_1F, X(184), Y(320));
        SetEntityPosition(ENTITY_PLAYER, X(184), Y(320), FACING_UP);
        SetEntityPosition(ENTITY_CLIFF, X(144), Y(264), FACING_LEFT);
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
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
    if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == TRUE)
    {
        MoveEntityYTo(ENTITY_PLAYER, Y(136), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    }
    else
    {
        MoveEntityYTo(ENTITY_PLAYER, Y(272), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    }
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    WaitFrames(10);
    SetEntityFacing(ENTITY_CLIFF, FACING_RIGHT);
    WaitFrames(10);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithCliff_OhIsItTimeOkayLets);
    CloseTalkWindow();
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
            SetEntityPosition(ENTITY_CLIFF, X(96), Y(112), FACING_RIGHT);
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            SetEntityPosition(ENTITY_CLIFF, X(200), Y(126), FACING_RIGHT);
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            SetEntityPosition(ENTITY_CLIFF, X(264), Y(126), FACING_RIGHT);
            break;
    }
    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
    {
        case FARMHOUSE_UPGRADE_ORIGINAL:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(114), Y(116), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE_PIE));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(128), Y(116), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_GRAPE_JUICE));
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(224), Y(123), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE_PIE));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(240), Y(124), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_GRAPE_JUICE));
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(288), Y(123), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE_PIE));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(304), Y(124), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_GRAPE_JUICE));
            break;
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithCliff_SinceYouProvidedUsWithA);
    CloseTalkWindow();
    if (VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == FALSE)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_CLIFF);
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
        ShowTalkHeartIndicator(ENTITY_CLIFF);
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_StarryNight_WithCliff_AndThisIsForYouHappy);
        CloseTalkWindow();
        PreparePlayerForScriptedAnimation();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_StarryNight_WithCliff_RingObtained);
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
            ShowTalkMessage(gText_FestivalEvent_StarryNight_WithCliff_AllSevenRingsCompletionAnnouncement);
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
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_CLIFF);
    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
    ShowTalkHeartIndicator(ENTITY_CLIFF);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithCliff_ThankYou);
    CloseTalkWindow();
    if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == TRUE)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_CLIFF);
        SetTalkPortrait(TALK_PORTRAIT_CLIFF_COLLAPSED);
        ShowTalkHeartIndicator(ENTITY_CLIFF);
        ShowTalkMessage(gText_FestivalEvent_StarryNight_WithCliff_ThisYearIsAlmostOverThe);
        CloseTalkWindow();
    }
    AddMarriageCandidateLove(ENTITY_CLIFF, 2000);
    AddNpcFriendship(ENTITY_CLIFF, 30);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithCliff_APartyWithCliffItWas);
    CloseTalkWindow();
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    VarSet(VAR_STARRY_NIGHT_CLIFF_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_NONE);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
