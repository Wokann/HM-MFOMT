#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0385_LocationTransition_EnterLibrary1FWithEventDispatch.h"

void EventScript_0385_LocationTransition_EnterLibrary1FWithEventDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_4 = VarGet(VAR_HOUR);
        var_3 = VarGet(VAR_DAY_OF_WEEK);
        var_5 = VarGet(VAR_WEATHER_TODAY);
        var_6 = VarGet(VAR_YEAR);
        if (var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30)
        {
            var_0 = FALSE;
        }
        else
        {
            if (VarGet(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_MARY_GRAY_WEDDING_MISSED) == TRUE)
            {
                var_0 = FALSE;
            }
            if (GetEntityMapId(ENTITY_MARY) == MAP_LIBRARY_1F)
            {
                if (var_4 >= 9 && var_4 < 16)
                {
                    var_0 = TRUE;
                }
            }
        }
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_LIBRARY_1F, X(120), Y(208));
            SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
            if (VarGet(VAR_MARY_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_3 == DAY_OF_WEEK_MONDAY) && (var_4 >= 10 && var_4 < 16) && VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && GetEntityMapId(ENTITY_MARY) == MAP_LIBRARY_1F && IsPlayerHoldingNothing() == TRUE)
            {
                VarSet(VAR_MARY_INTRODUCTION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0083_NPCEvent_Mary_Introduction);
            }
            if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_MARY_GRAY_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_3 == DAY_OF_WEEK_MONDAY) && (var_4 >= 13 && var_4 < 16) && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_GREEN_MIN && GetEntityMapId(ENTITY_GRAY) == MAP_LIBRARY_1F && GetEntityMapId(ENTITY_MARY) == MAP_LIBRARY_1F)
            {
                VarSet(VAR_MARY_GRAY_RIVAL_EVENT_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0997_RivalEvent_MaryAndGray_02_BlueHeart_LibraryNovelOffer);
            }
            else
            {
                if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_MARY_GRAY_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_6 >= 4 && (var_3 == DAY_OF_WEEK_THURSDAY || var_3 == DAY_OF_WEEK_SATURDAY) && (var_4 >= 13 && var_4 < 16) && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_RED_MIN && GetEntityMapId(ENTITY_GRAY) == MAP_LIBRARY_1F && GetEntityMapId(ENTITY_MARY) == MAP_LIBRARY_1F)
                {
                    VarSet(VAR_MARY_GRAY_RIVAL_EVENT_4_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_1001_RivalEvent_MaryAndGray_04_OrangeHeart_BlacksmithSkillTestPromise);
                }
            }
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterLibrary1FWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
