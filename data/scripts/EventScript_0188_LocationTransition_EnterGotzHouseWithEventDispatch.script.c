#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0188_LocationTransition_EnterGotzHouseWithEventDispatch.h"

void EventScript_0188_LocationTransition_EnterGotzHouseWithEventDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_3 = VarGet(VAR_HOUR);
        var_4 = VarGet(VAR_DAY_OF_WEEK);
        var_5 = VarGet(VAR_WEATHER_TODAY);
        var_6 = VarGet(VAR_YEAR);
        if (GetEntityMapId(ENTITY_GOTZ) == MAP_GOTZ_HOUSE)
        {
            if (GetNpcFriendship(ENTITY_GOTZ) <= 100)
            {
                if (var_3 >= 10 && var_3 < 19)
                {
                    var_0 = TRUE;
                }
            }
            else
            {
                if (GetNpcFriendship(ENTITY_GOTZ) > 100)
                {
                    if (var_3 >= 8 && var_3 < 20)
                    {
                        var_0 = TRUE;
                    }
                    if (GetNpcFriendship(ENTITY_GOTZ) > 200)
                    {
                        if (var_3 >= 6 && var_3 < 22)
                        {
                            var_0 = TRUE;
                        }
                    }
                }
            }
        }
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_GOTZ_HOUSE, X(120), Y(208));
            SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
            if (VarGet(VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_6 >= 3 && var_5 == WEATHER_SUNNY && var_1 == SEASON_SUMMER && (var_3 >= 13 && var_3 < 22) && GetNpcFriendship(ENTITY_GOTZ) < 100 && HasMetNpc(ENTITY_GOTZ) == TRUE && GetEntityMapId(ENTITY_GOTZ) == MAP_GOTZ_HOUSE)
            {
                VarSet(VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0808_NPCEvent_Gotz_LosesMotivation);
            }
            else
            {
                if (VarGet(VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GOTZ_WORK_SUSPENDED) == TRUE && VarGet(VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 != SEASON_SUMMER && var_5 == WEATHER_SUNNY && (var_3 >= 13 && var_3 < 22) && GetNpcFriendship(ENTITY_GOTZ) >= 150 && GetEntityMapId(ENTITY_GOTZ) == MAP_GOTZ_HOUSE)
                {
                    VarSet(VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0809_NPCEvent_Gotz_RegainsMotivation);
                }
                else
                {
                    if (VarGet(VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_4 == DAY_OF_WEEK_SUNDAY && (var_3 >= 10 && var_3 < 13) && GetNpcFriendship(ENTITY_GOTZ) >= 200 && HasMetNpc(ENTITY_GOTZ) == TRUE && HasMetNpc(ENTITY_HARRIS) == TRUE && GetEntityMapId(ENTITY_GOTZ) == MAP_GOTZ_HOUSE && GetEntityMapId(ENTITY_HARRIS) == MAP_GOTZ_HOUSE)
                    {
                        VarSet(VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0810_NPCEvent_GotzAndHarris_PatrolDiscussion);
                    }
                }
            }
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterGotzHouseWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
