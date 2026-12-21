#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0439_LocationTransition_EnterMineralBeachWithFestivalDispatch.h"

void EventScript_0439_LocationTransition_EnterMineralBeachWithFestivalDispatch(void)
{
    int var_0, var_1, var_2;
    var_0 = VarGet(VAR_SEASON);
    var_1 = VarGet(VAR_DAY);
    var_2 = VarGet(VAR_HOUR);
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        if (VarGet(VAR_WEATHER_TODAY) == WEATHER_TYPHOON)
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterMineralBeachWithFestivalDispatch_TyphoonBlocksOutdoorTravel);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
            }
            MoveEntityYTo(ENTITY_PLAYER, Y(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            return;
        }
        if (VarGet(VAR_WEATHER_TODAY) == WEATHER_SNOWSTORM)
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterMineralBeachWithFestivalDispatch_SnowstormBlocksOutdoorTravel);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
            }
            MoveEntityYTo(ENTITY_PLAYER, Y(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            return;
        }
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_MINERAL_BEACH, X(260), Y(504));
        SetEntityPosition(ENTITY_PLAYER, X(260), Y(504), FACING_DOWN);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
        if (VarGet(VAR_FRISBEE_TOURNAMENT_SESSION_STATE) == FESTIVAL_PHASE_INACTIVE && var_0 == SEASON_SUMMER && var_1 == DAY_01)
        {
            if (var_2 >= 6 && var_2 < 10)
            {
                JumpToScript(EventScript_0702_FestivalEvent_DogFrisbeeTournament_ScheduleAnnouncement);
            }
            if (var_2 >= 10 && var_2 < 18)
            {
                VarSet(VAR_FRISBEE_TOURNAMENT_SESSION_STATE, FESTIVAL_PHASE_INITIAL);
                JumpToScript(EventScript_1211_FestivalEvent_FrisbeeTournament_Opening);
            }
        }
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
