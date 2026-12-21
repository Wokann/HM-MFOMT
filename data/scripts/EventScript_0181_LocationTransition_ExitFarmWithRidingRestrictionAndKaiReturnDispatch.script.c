#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0181_LocationTransition_ExitFarmWithRidingRestrictionAndKaiReturnDispatch.h"

void EventScript_0181_LocationTransition_ExitFarmWithRidingRestrictionAndKaiReturnDispatch(void)
{
    int var_0, var_1, var_2, var_3;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        if (IsPlayerRidingHorse() == TRUE)
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationTransition_ExitFarmWithRidingRestrictionAndKaiReturnDispatch_YouCantGoOutsideWhileRiding);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
            SetEntityFacing(ENTITY_FARM_HORSE, FACING_DOWN);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RIDING_HORSE_WALK);
            SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_WALK);
            MoveEntityYTo(ENTITY_PLAYER, Y(64), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            MoveEntityYTo(ENTITY_FARM_HORSE, Y(64), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            return;
        }
        if (IsPlayerHoldingNothing() == FALSE)
        {
            if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_CHICKEN)
            {
                OpenTalkWindow();
                ShowInstantTalkMessage(gText_LocationTransition_ExitFarmWithRidingRestrictionAndKaiReturnDispatch_YouCantGoOutsideWhileHolding);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
                MoveEntityYTo(ENTITY_PLAYER, Y(56), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                WaitForEntityMovement(ENTITY_PLAYER);
                return;
            }
        }
        var_0 = VarGet(VAR_SEASON);
        var_1 = VarGet(VAR_DAY);
        var_2 = VarGet(VAR_HOUR);
        var_3 = VarGet(VAR_YEAR);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_SOUTH_SIDE_TOWN, X(104), Y(496));
        SetEntityPosition(ENTITY_PLAYER, X(104), Y(496), FACING_UP);
        if (VarGet(VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_3 == 1 && var_0 == SEASON_SPRING && var_1 == DAY_30 && (var_2 >= 9 && var_2 < 19) && GetEntityMapId(ENTITY_LILLIA) != MAP_SOUTH_SIDE_TOWN && GetEntityMapId(ENTITY_RICK) != MAP_SOUTH_SIDE_TOWN && GetEntityMapId(ENTITY_POPURI) != MAP_SOUTH_SIDE_TOWN && GetEntityMapId(ENTITY_BARLEY) != MAP_SOUTH_SIDE_TOWN && GetEntityMapId(ENTITY_GRAY) != MAP_SOUTH_SIDE_TOWN && GetEntityMapId(ENTITY_SAIBARA) != MAP_SOUTH_SIDE_TOWN && GetEntityMapId(ENTITY_SASHA) != MAP_SOUTH_SIDE_TOWN)
        {
            VarSet(VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
            JumpToScript(EventScript_0805_NPCEvent_Kai_ReturnsForSummer);
        }
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
