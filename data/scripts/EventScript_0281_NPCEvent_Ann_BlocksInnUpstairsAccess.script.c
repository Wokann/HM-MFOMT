#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0281_NPCEvent_Ann_BlocksInnUpstairsAccess.h"

void EventScript_0281_NPCEvent_Ann_BlocksInnUpstairsAccess(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        if (VarGet(VAR_ANN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANN);
            ShowTalkHeartIndicator(ENTITY_ANN);
            ShowTalkMessage(gText_NPCEvent_Ann_BlocksInnUpstairsAccess);
            CloseTalkWindow();
            MoveEntityYTo(ENTITY_PLAYER, Y(GetEntityY(ENTITY_PLAYER) + 2), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            PanCameraTo(X(GetEntityX(ENTITY_PLAYER)), Y(GetEntityY(ENTITY_PLAYER) + 2), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
            WaitForEntityMovement(ENTITY_PLAYER);
            return;
        }
        var_0 = VarGet(VAR_SEASON);
        var_1 = VarGet(VAR_DAY);
        var_3 = VarGet(VAR_HOUR);
        var_2 = VarGet(VAR_DAY_OF_WEEK);
        var_4 = VarGet(VAR_WEATHER_TODAY);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_INN_2F, X(40), Y(248));
        SetEntityPosition(ENTITY_PLAYER, X(40), Y(248), FACING_UP);
        if (VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_0 == SEASON_SUMMER) && (var_1 >= DAY_06 && var_1 <= DAY_30) && !(var_2 == DAY_OF_WEEK_SATURDAY) && (var_3 >= 19 && var_3 < 21) && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_CLIFF) < LOVE_HEART_PURPLE_MIN && HasMetNpc(ENTITY_ANN) == TRUE && HasMetNpc(ENTITY_CLIFF) == TRUE && GetEntityMapId(ENTITY_ANN) == MAP_INN_1F && (GetEntityMapId(ENTITY_CLIFF) == MAP_INN_1F || GetEntityMapId(ENTITY_CLIFF) == MAP_INN_2F))
        {
            VarSet(VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
            JumpToScript(EventScript_0974_RivalEvent_AnnAndCliff_01_BlackHeart_InnHelpOffer);
        }
        else
        {
            if (VarGet(VAR_GRAY_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GRAY_PURPLE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_2 == DAY_OF_WEEK_SUNDAY || var_2 == DAY_OF_WEEK_TUESDAY || var_2 == DAY_OF_WEEK_THURSDAY || var_2 == DAY_OF_WEEK_SATURDAY) && (var_3 >= 17 && var_3 < 20) && IsPlayerHoldingNothing() == TRUE && GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_PURPLE_MIN && GetEntityMapId(ENTITY_GRAY) == MAP_INN_2F)
            {
                VarSet(VAR_GRAY_PURPLE_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0052_LoveEvent_Gray_02_PurpleHeart_DiscussBecomingMasterBlacksmith);
            }
        }
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
