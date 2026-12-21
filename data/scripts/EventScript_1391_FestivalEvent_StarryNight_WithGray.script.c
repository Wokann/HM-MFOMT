#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1391_FestivalEvent_StarryNight_WithGray.h"

void EventScript_1391_FestivalEvent_StarryNight_WithGray(void)
{
    ChangeMap(MAP_BLACKSMITH, X(120), Y(208));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_GRAY, X(72), Y(144), FACING_UP);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    SetEntityPosition(ENTITY_SAIBARA, X(120), Y(116), FACING_DOWN);
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(10);
    SetEntityFacing(ENTITY_GRAY, FACING_DOWN);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GRAY);
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithGray_OhIsItTimeOkayLets);
    CloseTalkWindow();
    if (VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == FALSE)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_GRAY);
        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
        ShowTalkHeartIndicator(ENTITY_GRAY);
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_StarryNight_WithGray_AndThisIsForYouHappy);
        CloseTalkWindow();
        PreparePlayerForScriptedAnimation();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_StarryNight_WithGray_RingObtained);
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
            ShowTalkMessage(gText_FestivalEvent_StarryNight_WithGray_AllSevenRingsCompletionAnnouncement);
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
            SetEntityPosition(ENTITY_GRAY, X(96), Y(104), FACING_RIGHT);
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            SetEntityPosition(ENTITY_GRAY, X(200), Y(118), FACING_RIGHT);
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            SetEntityPosition(ENTITY_GRAY, X(264), Y(118), FACING_RIGHT);
            break;
    }
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
    {
        case FARMHOUSE_UPGRADE_ORIGINAL:
            SetEntityPosition(ENTITY_SAIBARA, X(96), Y(124), FACING_RIGHT);
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            SetEntityPosition(ENTITY_SAIBARA, X(200), Y(132), FACING_RIGHT);
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            SetEntityPosition(ENTITY_SAIBARA, X(264), Y(132), FACING_RIGHT);
            break;
    }
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_IDLE);
    switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
    {
        case FARMHOUSE_UPGRADE_ORIGINAL:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(114), Y(116), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_CAKE));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(128), Y(116), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_FRUIT_JUICE));
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(224), Y(123), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_CAKE));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(240), Y(124), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_FRUIT_JUICE));
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(288), Y(123), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_CAKE));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(304), Y(124), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_FRUIT_JUICE));
            break;
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithGray_PlayerAreYouHappyWithThe);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_GRAY, FACING_DOWN);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GRAY);
    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithGray_GrandpaDontTalkAboutWorkTonight);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_SAIBARA, FACING_UP);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_SAIBARA);
    SetTalkPortrait(TALK_PORTRAIT_SAIBARA_ANGRY);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithGray_DontBeSillyTheToolsHave);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GRAY);
    SetTalkPortrait(TALK_PORTRAIT_GRAY_ANGRY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithGray_OhForgetItLetsEatIt);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_GRAY, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GRAY);
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    ShowTalkHeartIndicator(ENTITY_GRAY);
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithGray_AndICookedAFeastFor);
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
    AddMarriageCandidateLove(ENTITY_GRAY, 2000);
    AddNpcFriendship(ENTITY_GRAY, 30);
    AddNpcFriendship(ENTITY_SAIBARA, 30);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_StarryNight_WithGray_APartyWithGrayAndHis);
    CloseTalkWindow();
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    VarSet(VAR_STARRY_NIGHT_GRAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_NONE);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
