#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1046_MineEvent_DescendFloorAndReportDepth.h"

void EventScript_1046_MineEvent_DescendFloorAndReportDepth(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6;
    OpenTalkWindow();
    var_0 = ShowTalkPromptWith2Choices(gText_MineEvent_DescendFloorAndReportDepth_DescendPrompt, gText_MineEvent_DescendFloorAndReportDepth_ChoiceYes, gText_MineEvent_DescendFloorAndReportDepth_ChoiceNo);
    CloseTalkWindow();
    switch (var_0)
    {
        case PROMPT_CHOICE_OPTION_1:
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            DescendMineFloor();
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            var_3 = VarGet(VAR_HOUR);
            var_4 = VarGet(VAR_MINUTE);
            if (var_4 == 59)
            {
                var_4 = 0;
                if (var_3 == 23)
                {
                    var_3 = 0;
                }
                else
                {
                    var_3++;
                }
            }
            else
            {
                var_4++;
            }
            SetGameTime(var_3, var_4);
            if (var_3 == 6 && var_4 == 0)
            {
                OpenTalkWindow();
                ShowTalkMessage(gText_MineEvent_DescendFloorAndReportDepth_ReachedMorningWithoutSleep);
                CloseTalkWindow();
                var_5 = VarGet(VAR_PLAYER_FATIGUE);
                ClearPreservedPlayerLocation();
                ChangePlayerStaminaAndFatigue(0, 10);
                var_6 = VarGet(VAR_PLAYER_FATIGUE);
                if (var_5 < var_6)
                {
                    if (var_6 == 100)
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_FAINT_FROM_EXHAUSTION);
                        WaitFrames(194);
                        JumpToScript(EventScript_0703_SystemEvent_PlayerCollapseClinicRecovery);
                    }
                    else
                    {
                        if (var_5 < 80 && 80 <= var_6)
                        {
                            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_COLLAPSE_HOLDING_HEAD);
                            WaitFrames(282);
                        }
                        else
                        {
                            if (var_5 < 50 && 50 <= var_6)
                            {
                                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_HOLD_HEAD_IN_PAIN);
                                WaitFrames(240);
                            }
                        }
                    }
                }
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                JumpToScript(EventScript_1048_SystemEvent_AdvanceToNextDay);
            }
            var_1 = GetEntityMapId(ENTITY_PLAYER);
            if (MAP_SPRING_MINE_FLOOR_0 <= var_1 && var_1 < MAP_SPRING_MINE_FLOOR_0 + 256)
            {
                var_2 = var_1 - 58;
                if (VarGet(VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE) == ACHIEVEMENT_EVENT_NOT_REACHED && var_2 == 100)
                {
                    JumpToScript(EventScript_0851_AchievementEvent_SpringMine_ReachedB100);
                }
                else
                {
                    if (VarGet(VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE) == ACHIEVEMENT_EVENT_NOT_REACHED && var_2 == 200)
                    {
                        JumpToScript(EventScript_0852_AchievementEvent_SpringMine_ReachedB200);
                    }
                    else
                    {
                        if (VarGet(VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE) == ACHIEVEMENT_EVENT_NOT_REACHED && var_2 == 255)
                        {
                            JumpToScript(EventScript_0853_AchievementEvent_SpringMine_ReachedBottom);
                        }
                        else
                        {
                            SetTextVariableToNumber(TEXT_VARIABLE_1, var_2);
                            OpenTalkWindow();
                            ShowInstantTalkMessage(gText_MineEvent_DescendFloorAndReportDepth_SpringMineFloorLabel);
                            CloseTalkWindow();
                        }
                    }
                }
            }
            else
            {
                if (MAP_LAKE_MINE_FLOOR_0 <= var_1 && var_1 < MAP_LAKE_MINE_FLOOR_0 + 256)
                {
                    var_2 = var_1 - 314;
                    SetTextVariableToNumber(TEXT_VARIABLE_1, var_2);
                    OpenTalkWindow();
                    ShowInstantTalkMessage(gText_MineEvent_DescendFloorAndReportDepth_LakeMineFloorLabel);
                    CloseTalkWindow();
                }
            }
            break;
        case PROMPT_CHOICE_OPTION_2:
            break;
    }
}
