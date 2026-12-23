#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0351_LocationInteraction_FarmhouseBedSleepForDayChoice.h"

void EventScript_0351_LocationInteraction_FarmhouseBedSleepForDayChoice(void)
{
    int var_0, var_1, var_2, var_3;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_RIGHT)
    {
        if (VarGet(VAR_WEATHER_TODAY) == WEATHER_TYPHOON || VarGet(VAR_WEATHER_TODAY) == WEATHER_SNOWSTORM)
        {
            if (WasNpcSpokenToToday(ENTITY_HARVEST_GODDESS) == FALSE)
            {
                if (RandomIntInclusive(0, 10) == 0)
                {
                    JumpToScript(EventScript_0920_WeatherEvent_TyphoonOrSnowstormFarmhousePowerOutage);
                }
            }
        }
        if (VarGet(VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            OpenTalkWindow();
            switch (RandomIntInclusive(0, 4))
            {
                case 0:
                    SetTalkNameplateCharacter(ENTITY_POPURI);
                    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
                    break;
                case 1:
                    SetTalkNameplateCharacter(ENTITY_MARY);
                    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
                    break;
                case 2:
                    SetTalkNameplateCharacter(ENTITY_KAREN);
                    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
                    break;
                case 3:
                    SetTalkNameplateCharacter(ENTITY_ELLI);
                    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                    break;
                case 4:
                    SetTalkNameplateCharacter(ENTITY_ANN);
                    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                    break;
            }
            ShowTalkMessage(gText_LocationInteraction_FarmhouseBedSleepForDayChoice_WhatAreYouDoing);
            CloseTalkWindow();
            return;
        }
        var_0 = VarGet(VAR_SEASON);
        var_1 = VarGet(VAR_DAY);
        var_2 = VarGet(VAR_HOUR);
        OpenTalkWindow();
        var_3 = ShowTalkPromptWith2Choices(gText_LocationInteraction_FarmhouseBedSleepForDayChoice_TurnInForTheDay, gText_LocationInteraction_FarmhouseBedSleepForDayChoice_Yes, gText_LocationInteraction_FarmhouseBedSleepForDayChoice_No);
        CloseTalkWindow();
        switch (var_3)
        {
            case PROMPT_CHOICE_OPTION_1:
                PreparePlayerForScriptedAnimation();
                if (Y(GetEntityY(ENTITY_PLAYER)) != Y(76))
                {
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
                    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
                    MoveEntityYTo(ENTITY_PLAYER, Y(76), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_PLAYER);
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
                }
                switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
                {
                    case FARMHOUSE_UPGRADE_ORIGINAL:
                        if (X(GetEntityX(ENTITY_PLAYER)) != X(193))
                        {
                            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
                            MoveEntityXTo(ENTITY_PLAYER, X(193), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                            WaitForEntityMovement(ENTITY_PLAYER);
                            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                        }
                        break;
                    case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
                        if (X(GetEntityX(ENTITY_PLAYER)) != X(313))
                        {
                            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
                            MoveEntityXTo(ENTITY_PLAYER, X(313), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                            WaitForEntityMovement(ENTITY_PLAYER);
                            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                        }
                        break;
                    case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
                        if (VarGet(VAR_FARMHOUSE_HAS_LARGE_BED) == TRUE && VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetNpcFriendship(ENTITY_KAREN) >= 100 && GetNpcFriendship(ENTITY_POPURI) >= 100 && GetNpcFriendship(ENTITY_ANN) >= 100 && GetNpcFriendship(ENTITY_MARY) >= 100 && GetNpcFriendship(ENTITY_ELLI) >= 100 && VarGet(VAR_WEATHER_TODAY) != WEATHER_TYPHOON && VarGet(VAR_WEATHER_TODAY) != WEATHER_SNOWSTORM && VarGet(VAR_HOUR) >= 20 && VarGet(VAR_GIRLS_SLEEP_OVER_EVENT_COMPLETED) == FALSE)
                        {
                            JumpToScript(EventScript_0924_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt);
                        }
                        if (X(GetEntityX(ENTITY_PLAYER)) != X(377))
                        {
                            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
                            MoveEntityXTo(ENTITY_PLAYER, X(377), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                            WaitForEntityMovement(ENTITY_PLAYER);
                            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                        }
                        break;
                }
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_HIGH_JUMP);
                WaitFrames(12);
                MoveEntityXToQ16(ENTITY_PLAYER, X(GetEntityX(ENTITY_PLAYER) + 16), ENTITY_MOVE_SPEED_Q16_HALF_PIXEL_PER_FRAME);
                WaitFrames(32);
                switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
                {
                    case FARMHOUSE_UPGRADE_ORIGINAL:
                        SetEntityPosition(ENTITY_PLAYER, X(200), Y(NEG(46)), FACING_DOWN);
                        break;
                    case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
                        SetEntityPosition(ENTITY_PLAYER, X(320), Y(NEG(46)), FACING_DOWN);
                        break;
                    case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
                        SetEntityPosition(ENTITY_PLAYER, X(384), Y(NEG(46)), FACING_DOWN);
                        break;
                }
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SLEEPING_IN_BED);
                WaitFrames(30);
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                ChangePlayerStaminaAndFatigue(50, NEG(5));
                if (var_0 == SEASON_SPRING && (var_1 == DAY_14 && (var_2 >= 18 && var_2 <= 23) || var_1 == DAY_15 && (var_2 >= 0 && var_2 <= 5)) && (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                {
                    JumpToScript(EventScript_1158_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift);
                }
                else
                {
                    if (var_0 == SEASON_WINTER && (var_1 == DAY_25 && (var_2 >= 21 && var_2 <= 23)))
                    {
                        JumpToScript(EventScript_1393_FestivalEvent_StockingGift_ThomasDelivery);
                    }
                    else
                    {
                        if (var_0 == SEASON_WINTER && var_1 == DAY_30 && var_2 >= 6 || var_0 == SEASON_SPRING && var_1 == DAY_01 && var_2 < 6)
                        {
                            JumpToScript(EventScript_1130_FestivalEvent_NewYearsEve_BadDreams);
                        }
                    }
                }
                JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
                break;
            case PROMPT_CHOICE_OPTION_2:
                break;
        }
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_LocationInteraction_FarmhouseBedSleepForDayChoice_InstructionsInspectBedFromLeftSideToSleep);
        CloseTalkWindow();
    }
}
