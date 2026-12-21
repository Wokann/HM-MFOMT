#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0570_NPCEvent_Barley_BlocksYodelRanchUpstairsAccess.h"

void EventScript_0570_NPCEvent_Barley_BlocksYodelRanchUpstairsAccess(void)
{
    int var_0, var_1;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_HOUR);
        if (var_1 >= 22)
        {
            var_0 = FALSE;
        }
        if (GetNpcFriendship(ENTITY_BARLEY) <= 100)
        {
            var_0 = FALSE;
        }
        else
        {
            if (GetNpcFriendship(ENTITY_BARLEY) > 100)
            {
                var_0 = TRUE;
            }
        }
        if (var_0 == TRUE)
        {
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_YODEL_RANCH_HOUSE_2F, X(216), Y(96));
            SetEntityPosition(ENTITY_PLAYER, X(216), Y(96), FACING_UP);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            if (var_1 >= 22)
            {
                ShowTalkMessage(gText_NPCEvent_Barley_BlocksYodelRanchUpstairsAccess_BarleyWarnsYouMightGetLostUpstairs);
            }
            else
            {
                if (GetEntityMapId(ENTITY_BARLEY) != MAP_YODEL_RANCH_HOUSE_1F && GetNpcFriendship(ENTITY_BARLEY) <= 100)
                {
                    ShowTalkMessage(gText_NPCEvent_Barley_BlocksYodelRanchUpstairsAccess_HannahBlocksTheStairs);
                }
                else
                {
                    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_BARLEY);
                    ShowTalkMessage(gText_NPCEvent_Barley_BlocksYodelRanchUpstairsAccess_BarleySaysDoNotGoUpstairs);
                }
            }
            CloseTalkWindow();
            MoveEntityYTo(ENTITY_PLAYER, Y(GetEntityY(ENTITY_PLAYER) + 2), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            PanCameraTo(X(GetEntityX(ENTITY_PLAYER)), Y(GetEntityY(ENTITY_PLAYER) + 2), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
            WaitForEntityMovement(ENTITY_PLAYER);
        }
    }
}
