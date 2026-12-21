#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0384_LocationTransition_EnterBasilHouse1FWithEventDispatch.h"

void EventScript_0384_LocationTransition_EnterBasilHouse1FWithEventDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_3 = VarGet(VAR_HOUR);
        var_4 = VarGet(VAR_DAY_OF_WEEK);
        if (var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_WINTER && var_2 == DAY_30)
        {
            var_0 = FALSE;
        }
        else
        {
            if (var_1 == SEASON_WINTER && var_2 == DAY_24)
            {
                if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_MARY_HOUSEHOLD)
                {
                    if (var_3 >= 18)
                    {
                        var_0 = TRUE;
                    }
                }
                else
                {
                    var_0 = FALSE;
                }
            }
            else
            {
                if (VarGet(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_MARY_GRAY_WEDDING_MISSED) == TRUE)
                {
                    var_0 = FALSE;
                }
                else
                {
                    if (GetEntityMapId(ENTITY_ANNA) == MAP_BASIL_HOUSE_1F)
                    {
                        if (GetNpcFriendship(ENTITY_ANNA) <= 100)
                        {
                            if (var_3 >= 10 && var_3 < 19)
                            {
                                var_0 = TRUE;
                            }
                        }
                        else
                        {
                            if (GetNpcFriendship(ENTITY_ANNA) > 100)
                            {
                                if (var_3 >= 8 && var_3 < 20)
                                {
                                    var_0 = TRUE;
                                }
                                if (GetNpcFriendship(ENTITY_ANNA) > 200)
                                {
                                    if (var_3 >= 6 && var_3 < 22)
                                    {
                                        var_0 = TRUE;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_BASIL_HOUSE_1F, X(120), Y(208));
            SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
            if (var_1 == SEASON_WINTER && var_2 == DAY_24 && VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_MARY_HOUSEHOLD)
            {
                if (var_3 >= 18)
                {
                    JumpToScript(EventScript_1390_FestivalEvent_StarryNight_WithMaryFamily);
                }
            }
            if (VarGet(VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_4 == DAY_OF_WEEK_THURSDAY && (var_3 >= 16 && var_3 < 19) && GetNpcFriendship(ENTITY_BASIL) >= 250 && (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) && GetEntityMapId(ENTITY_BASIL) == MAP_BASIL_HOUSE_1F && GetEntityMapId(ENTITY_ANNA) == MAP_BASIL_HOUSE_1F && GetEntityMapId(ENTITY_MARY) == MAP_BASIL_HOUSE_1F && GetEntityMapId(ENTITY_GRAY) == MAP_BASIL_HOUSE_1F && HasMetNpc(ENTITY_BASIL) == TRUE && HasMetNpc(ENTITY_ANNA) == TRUE && HasMetNpc(ENTITY_MARY) == TRUE && HasMetNpc(ENTITY_GRAY) == TRUE)
            {
                VarSet(VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0735_NPCEvent_Basil_PublishingAward);
            }
            else
            {
                if (VarGet(VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_4 == DAY_OF_WEEK_SATURDAY && (var_3 >= 10 && var_3 < 13) && GetNpcFriendship(ENTITY_ANNA) >= 200 && GetEntityMapId(ENTITY_MANNA) == MAP_BASIL_HOUSE_1F && HasMetNpc(ENTITY_MANNA) == TRUE && HasMetNpc(ENTITY_ANNA) == TRUE)
                {
                    VarSet(VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0740_NPCEvent_Anna_CookingLessonsInvitationChoice);
                }
                else
                {
                    if (VarGet(VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_ANNA_COOKING_LESSONS_ACCEPTED) == TRUE && VarGet(VAR_ANNA_COOKING_LESSON_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT) < 5 && var_4 == DAY_OF_WEEK_SATURDAY && (var_3 >= 10 && var_3 < 13) && GetEntityMapId(ENTITY_MANNA) == MAP_BASIL_HOUSE_1F)
                    {
                        VarSet(VAR_ANNA_COOKING_LESSON_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0741_NPCEvent_Anna_CookingClass);
                    }
                }
            }
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterBasilHouse1FWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
