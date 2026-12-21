#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0301_NPCEvent_Anna_BlocksBasilHouseUpstairsAccess.h"

void EventScript_0301_NPCEvent_Anna_BlocksBasilHouseUpstairsAccess(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_4 = VarGet(VAR_HOUR);
        var_3 = VarGet(VAR_DAY_OF_WEEK);
        if (GetNpcFriendship(ENTITY_BASIL) <= 200)
        {
            var_0 = FALSE;
        }
        else
        {
            var_0 = TRUE;
        }
        if (var_0 == TRUE)
        {
            if (VarGet(VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_ANNA_ANGRY);
                SetTalkNameplateCharacter(ENTITY_ANNA);
                ShowTalkMessage(gText_NPCEvent_Anna_BlocksBasilHouseUpstairsAccess_AnnaSaysUpstairsIsNotCleaned);
                CloseTalkWindow();
                MoveEntityYTo(ENTITY_PLAYER, Y(GetEntityY(ENTITY_PLAYER) + 2), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                PanCameraTo(X(GetEntityX(ENTITY_PLAYER)), Y(GetEntityY(ENTITY_PLAYER) + 2), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
                WaitForEntityMovement(ENTITY_PLAYER);
                return;
            }
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_BASIL_HOUSE_2F, X(216), Y(88));
            SetEntityPosition(ENTITY_PLAYER, X(216), Y(88), FACING_UP);
            if (VarGet(VAR_BASIL_LETTER_ADVICE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_3 != DAY_OF_WEEK_MONDAY && (var_4 >= 13 && var_4 < 16) && var_1 == SEASON_SPRING && GetNpcFriendship(ENTITY_BASIL) > 200 && VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && HasMetNpc(ENTITY_BASIL) == TRUE && GetEntityMapId(ENTITY_BASIL) == MAP_BASIL_HOUSE_2F)
            {
                VarSet(VAR_BASIL_LETTER_ADVICE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0733_NPCEvent_Basil_LetterAdvice);
            }
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_ANGRY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_BlocksBasilHouseUpstairsAccess_AnnaSaysDoNotGoUpstairs);
            CloseTalkWindow();
            MoveEntityYTo(ENTITY_PLAYER, Y(GetEntityY(ENTITY_PLAYER) + 2), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            PanCameraTo(X(GetEntityX(ENTITY_PLAYER)), Y(GetEntityY(ENTITY_PLAYER) + 2), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
            WaitForEntityMovement(ENTITY_PLAYER);
        }
    }
}
