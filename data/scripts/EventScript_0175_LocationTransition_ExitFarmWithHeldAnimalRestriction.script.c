#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0175_LocationTransition_ExitFarmWithHeldAnimalRestriction.h"

void EventScript_0175_LocationTransition_ExitFarmWithHeldAnimalRestriction(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        if (IsPlayerRidingHorse() == TRUE)
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationTransition_ExitFarmWithHeldAnimalRestriction_YouCantGoOutsideWhileRiding);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            SetEntityFacing(ENTITY_FARM_HORSE, FACING_UP);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RIDING_HORSE_WALK);
            SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_WALK);
            MoveEntityYTo(ENTITY_PLAYER, Y(688), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            MoveEntityYTo(ENTITY_FARM_HORSE, Y(688), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            return;
        }
        if (IsPlayerHoldingNothing() == FALSE)
        {
            if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_CHICKEN)
            {
                OpenTalkWindow();
                ShowInstantTalkMessage(gText_LocationTransition_ExitFarmWithHeldAnimalRestriction_YouCantGoOusideWhileHolding);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_PLAYER, FACING_UP);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
                MoveEntityYTo(ENTITY_PLAYER, Y(688), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                WaitForEntityMovement(ENTITY_PLAYER);
                return;
            }
        }
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_FOREST, X(168), Y(24));
        SetEntityPosition(ENTITY_PLAYER, X(168), Y(24), FACING_DOWN);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
