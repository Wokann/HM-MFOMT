#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0932_MinigameEvent_Won_AppleShuffle.h"

void EventScript_0932_MinigameEvent_Won_AppleShuffle(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6, var_7, var_8, var_9;
    ChangeMap(MAP_ZACK_HOUSE, X(120), Y(208));
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_WON, X(120), Y(104), FACING_DOWN);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
    CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    var_1 = 0;
    var_5 = APPLE_SHUFFLE_POSITION_LEFT;
    var_6 = APPLE_SHUFFLE_POSITION_CENTER;
    var_7 = APPLE_SHUFFLE_POSITION_RIGHT;
    do
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_WON);
        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
        if (VarGet(VAR_WON_APPLE_SHUFFLE_GAME_INTRODUCED) == FALSE)
        {
            ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonIntroducesChallengeOnFirstPlay);
            CloseTalkWindow();
            VarSet(VAR_WON_APPLE_SHUFFLE_GAME_INTRODUCED, TRUE);
            OpenTalkWindow();
            SetTalkNameplateCharacter(ENTITY_WON);
            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
        }
        ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonIdentifiesLeftApple);
        CloseTalkWindow();
        RemoveEventIcon(EVENT_ICON_SLOT_0);
        CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
        WaitFrames(2);
        RemoveEventIcon(EVENT_ICON_SLOT_0);
        CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_WON);
        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
        if (var_5 == APPLE_SHUFFLE_POSITION_LEFT)
        {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SuperAppleNameLeftOrCenter);
#elif defined(REGION_US)
            ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SharedSuperAppleNameAnyPosition);
#endif
        }
        else
        {
            if (var_6 == APPLE_SHUFFLE_POSITION_LEFT)
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_HyperAppleNameLeftOrCenter);
#elif defined(REGION_US)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SharedHyperAppleNameAnyPosition);
#endif
            }
            else
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_AngelAppleNameLeftOrCenter);
#elif defined(REGION_US)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SharedAngelAppleNameAnyPosition);
#endif
            }
        }
        ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonIdentifiesCenterApple);
        CloseTalkWindow();
        RemoveEventIcon(EVENT_ICON_SLOT_1);
        CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
        WaitFrames(2);
        RemoveEventIcon(EVENT_ICON_SLOT_1);
        CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_WON);
        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
        if (var_5 == APPLE_SHUFFLE_POSITION_CENTER)
        {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SuperAppleNameLeftOrCenter);
#elif defined(REGION_US)
            ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SharedSuperAppleNameAnyPosition);
#endif
        }
        else
        {
            if (var_6 == APPLE_SHUFFLE_POSITION_CENTER)
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_HyperAppleNameLeftOrCenter);
#elif defined(REGION_US)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SharedHyperAppleNameAnyPosition);
#endif
            }
            else
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_AngelAppleNameLeftOrCenter);
#elif defined(REGION_US)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SharedAngelAppleNameAnyPosition);
#endif
            }
        }
        ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonIdentifiesRightApple);
        CloseTalkWindow();
        RemoveEventIcon(EVENT_ICON_SLOT_2);
        CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
        WaitFrames(2);
        RemoveEventIcon(EVENT_ICON_SLOT_2);
        CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_WON);
        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
        if (var_5 == APPLE_SHUFFLE_POSITION_RIGHT)
        {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SuperAppleNameRight);
#elif defined(REGION_US)
            ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SharedSuperAppleNameAnyPosition);
#endif
        }
        else
        {
            if (var_6 == APPLE_SHUFFLE_POSITION_RIGHT)
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_HyperAppleNameRight);
#elif defined(REGION_US)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SharedHyperAppleNameAnyPosition);
#endif
            }
            else
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_AngelAppleNameRight);
#elif defined(REGION_US)
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_SharedAngelAppleNameAnyPosition);
#endif
            }
        }
        ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonAnnouncesShuffleAndTrackingChallenge);
        CloseTalkWindow();
        switch (var_1)
        {
            case 0:
                var_2 = 30;
                break;
            case 1:
                var_2 = 20;
                break;
            case 2:
                var_2 = 15;
                break;
            case 3:
                var_2 = 10;
                break;
            case 4:
                var_2 = 7;
                break;
            case 5:
                var_2 = 5;
                break;
            case 6:
                var_2 = 3;
                break;
            case 7:
                var_2 = 1;
                break;
        }
        var_3 = RandomIntInclusive(0, 5);
        switch (var_3)
        {
            case APPLE_SHUFFLE_TRANSFORMATION_KEEP_POSITIONS:
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                switch (var_5)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_5 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_5 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_5 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                }
                switch (var_6)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_6 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_6 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_6 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                }
                switch (var_7)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_7 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_7 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_7 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                }
                break;
            case APPLE_SHUFFLE_TRANSFORMATION_SWAP_CENTER_RIGHT:
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                switch (var_5)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_5 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_5 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_5 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                }
                switch (var_6)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_6 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_6 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_6 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                }
                switch (var_7)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_7 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_7 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_7 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                }
                break;
            case APPLE_SHUFFLE_TRANSFORMATION_SWAP_LEFT_CENTER:
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                switch (var_5)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_5 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_5 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_5 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                }
                switch (var_6)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_6 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_6 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_6 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                }
                switch (var_7)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_7 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_7 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_7 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                }
                break;
            case APPLE_SHUFFLE_TRANSFORMATION_ROTATE_RIGHT:
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                switch (var_5)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_5 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_5 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_5 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                }
                switch (var_6)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_6 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_6 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_6 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                }
                switch (var_7)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_7 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_7 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_7 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                }
                break;
            case APPLE_SHUFFLE_TRANSFORMATION_ROTATE_LEFT:
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                switch (var_5)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_5 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_5 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_5 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                }
                switch (var_6)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_6 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_6 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_6 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                }
                switch (var_7)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_7 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_7 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_7 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                }
                break;
            case APPLE_SHUFFLE_TRANSFORMATION_SWAP_LEFT_RIGHT:
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(122), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(138), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(125), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(127), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(133), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(130), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(132), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(128), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(135), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(137), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(123), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(102), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(118), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(115), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(107), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(113), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(110), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(112), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(108), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(105), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(117), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(103), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_1);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(var_2);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(105), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(135), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(110), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(130), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(115), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(125), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(120), Y(140), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(120), Y(148), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(125), Y(141), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(115), Y(147), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(130), Y(142), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(110), Y(146), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(135), Y(143), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(105), Y(145), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                WaitFrames(1);
                RemoveEventIcon(EVENT_ICON_SLOT_0);
                RemoveEventIcon(EVENT_ICON_SLOT_2);
                CreateEventIcon(EVENT_ICON_SLOT_0, X(100), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                CreateEventIcon(EVENT_ICON_SLOT_2, X(140), Y(144), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
                switch (var_5)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_5 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_5 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_5 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                }
                switch (var_6)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_6 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_6 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_6 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                }
                switch (var_7)
                {
                    case APPLE_SHUFFLE_POSITION_LEFT:
                        var_7 = APPLE_SHUFFLE_POSITION_RIGHT;
                        break;
                    case APPLE_SHUFFLE_POSITION_CENTER:
                        var_7 = APPLE_SHUFFLE_POSITION_CENTER;
                        break;
                    case APPLE_SHUFFLE_POSITION_RIGHT:
                        var_7 = APPLE_SHUFFLE_POSITION_LEFT;
                        break;
                }
                break;
        }
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_WON);
        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
        switch (RandomIntInclusive(1, 3))
        {
            case 1:
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonAsksForSuperApplePosition);
                var_4 = APPLE_SHUFFLE_APPLE_SUPER;
                break;
            case 2:
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonAsksForHyperApplePosition);
                var_4 = APPLE_SHUFFLE_APPLE_HYPER;
                break;
            case 3:
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonAsksForAngelApplePosition);
                var_4 = APPLE_SHUFFLE_APPLE_ANGEL;
                break;
        }
        CloseTalkWindow();
        OpenTalkWindow();
        var_0 = Show3TalkChoices(gText_MinigameEvent_Won_AppleShuffle_ChoiceLeftApple, gText_MinigameEvent_Won_AppleShuffle_ChoiceCenterApple, gText_MinigameEvent_Won_AppleShuffle_ChoiceRightApple);
        CloseTalkWindow();
        switch (var_0)
        {
            case CHOICE_OPTION_1:
                if (var_4 == APPLE_SHUFFLE_APPLE_SUPER && var_5 == APPLE_SHUFFLE_POSITION_LEFT || var_4 == APPLE_SHUFFLE_APPLE_HYPER && var_6 == APPLE_SHUFFLE_POSITION_LEFT || var_4 == APPLE_SHUFFLE_APPLE_ANGEL && var_7 == APPLE_SHUFFLE_POSITION_LEFT)
                {
                    var_8 = TRUE;
                }
                break;
            case CHOICE_OPTION_2:
                if (var_4 == APPLE_SHUFFLE_APPLE_SUPER && var_5 == APPLE_SHUFFLE_POSITION_CENTER || var_4 == APPLE_SHUFFLE_APPLE_HYPER && var_6 == APPLE_SHUFFLE_POSITION_CENTER || var_4 == APPLE_SHUFFLE_APPLE_ANGEL && var_7 == APPLE_SHUFFLE_POSITION_CENTER)
                {
                    var_8 = TRUE;
                }
                break;
            case CHOICE_OPTION_3:
                if (var_4 == APPLE_SHUFFLE_APPLE_SUPER && var_5 == APPLE_SHUFFLE_POSITION_RIGHT || var_4 == APPLE_SHUFFLE_APPLE_HYPER && var_6 == APPLE_SHUFFLE_POSITION_RIGHT || var_4 == APPLE_SHUFFLE_APPLE_ANGEL && var_7 == APPLE_SHUFFLE_POSITION_RIGHT)
                {
                    var_8 = TRUE;
                }
                break;
        }
        OpenTalkWindow();
        if (var_8 == TRUE)
        {
            SetTalkNameplateCharacter(ENTITY_WON);
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonConfirmsCorrectAnswer);
            var_1 = var_1 + 1;
            var_8 = FALSE;
            if (var_1 < 10)
            {
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_FAST);
                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_FAST);
                ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonAnnouncesFasterNextRound);
            }
        }
        else
        {
            SetTalkNameplateCharacter(ENTITY_WON);
            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
            ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonEndsRoundAfterIncorrectAnswer);
            var_9 = TRUE;
        }
        CloseTalkWindow();
    }
    while (var_1 < 10 && var_9 == FALSE);
    if (var_9 == FALSE)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_WON);
        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
        ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonRewardsTenCorrectAnswers);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        SetPlayerHeldFood(ITEM_FOOD_QUEEN_OF_THE_NIGHT_OR_MYSTERY_FLOWER);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        WaitFrames(60);
        AddMarriageCandidateLove(ENTITY_WON, 1000);
    }
    else
    {
        if (var_1 != 0)
        {
            OpenTalkWindow();
            SetTalkNameplateCharacter(ENTITY_WON);
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonRewardsPartialStreakWithTickets);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
            SetPlayerHeldArticle(ITEM_ARTICLE_MYSTERY_TICKET);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            WaitFrames(60);
            AddArticleToRucksack(ITEM_ARTICLE_MYSTERY_TICKET, var_1 / 2);
            AddMarriageCandidateLove(ENTITY_WON, 10 * var_1);
        }
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_WON);
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    ShowTalkMessage(gText_MinigameEvent_Won_AppleShuffle_WonStoresApplesAfterGame);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_FAST);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    RemoveEventIcon(EVENT_ICON_SLOT_2);
    SetEntityPosition(ENTITY_WON, X(192), Y(140), FACING_LEFT);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
    MarkNpcSpokenTo(ENTITY_WON);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_FAST);
    return;
}
