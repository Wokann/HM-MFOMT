#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0789_NPCEvent_Carter_PlayerSneaksPastSleepingCarter.h"

void EventScript_0789_NPCEvent_Carter_PlayerSneaksPastSleepingCarter(void)
{
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_Carter_PlayerSneaksPastSleepingCarter_Narration);
    CloseTalkWindow();
    ChangeMap(MAP_NORTH_SIDE_TOWN, X(1232), Y(168));
    SetEntityPosition(ENTITY_PLAYER, X(1232), Y(168), FACING_DOWN);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    VarSet(VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
