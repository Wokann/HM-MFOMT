#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1370_FestivalEvent_PumpkinFestival_TreatVisit_May.h"

void EventScript_1370_FestivalEvent_PumpkinFestival_TreatVisit_May(void)
{
    int var_0, var_1;
    VarSet(VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    switch (GetPlayerHeldItemKind())
    {
        case HELD_ITEM_KIND_FOOD:
            switch (GetPlayerHeldFoodId())
            {
                case ITEM_FOOD_CHOCOLATE:
                case ITEM_FOOD_PUMPKIN_PUDDING:
                case ITEM_FOOD_SWEET_POTATOES:
                case ITEM_FOOD_BAKED_SWEET_POTATO:
                case ITEM_FOOD_CHEESE_CAKE:
                case ITEM_FOOD_APPLE_PIE:
                case ITEM_FOOD_BAKED_APPLE:
                case ITEM_FOOD_COOKIES:
                case ITEM_FOOD_CHOCOLATE_COOKIES:
                case ITEM_FOOD_ICE_CREAM:
                case ITEM_FOOD_CAKE:
                case ITEM_FOOD_CHOCOLATE_CAKE:
                case ITEM_FOOD_PUDDING:
                case ITEM_FOOD_MOON_DUMPLINGS:
                case ITEM_FOOD_RICE_CAKE:
                case ITEM_FOOD_ROASTED_RICE_CAKE:
                case ITEM_FOOD_PANCAKES:
                case ITEM_FOOD_CANDIED_POTATO:
                    var_0 = 16;
                    break;
            }
            break;
    }
    var_1 = GetEntityFacing(ENTITY_MAY);
    SetEntityFacing(ENTITY_MAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (HasMetNpc(ENTITY_MAY) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MAY);
    }
    if (WasNpcSpokenToJustNow(ENTITY_MAY) == FALSE)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_MAY);
        SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_May_TodayIsThePumpkinFestivalYou);
        CloseTalkWindow();
        VarSet(VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
    }
    else
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_MAY);
        if (IsPlayerHoldingNothing())
        {
            SetTalkPortrait(TALK_PORTRAIT_MAY_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_May_ImWaiting);
            CloseTalkWindow();
            VarSet(VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        }
        else
        {
            if (var_0 == 16)
            {
                AddNpcFriendship(ENTITY_MAY, 20);
                SetTalkPortrait(TALK_PORTRAIT_MAY_HAPPY);
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_May_MayThanksPlayerAndLeaves);
                CloseTalkWindow();
                UsePlayerHeldItem();
                if (X(GetEntityX(ENTITY_MAY)) != X(340))
                {
                    SetEntityFacing(ENTITY_MAY, FACING_RIGHT);
                    SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_WALK);
                    MoveEntityXTo(ENTITY_MAY, X(340), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_MAY);
                    SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_IDLE);
                }
                SetEntityFacing(ENTITY_MAY, FACING_UP);
                SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_WALK);
                MoveEntityYTo(ENTITY_MAY, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                WaitForEntityMovement(ENTITY_MAY);
                SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_IDLE);
                MoveEntityOffMap(ENTITY_MAY);
                VarSet(VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                RefreshAllNpcSchedules();
            }
            else
            {
                SetTalkPortrait(TALK_PORTRAIT_MAY_AFRAID);
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_May_ThisIsntATreat);
                CloseTalkWindow();
                VarSet(VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
            }
        }
    }
    SetEntityFacing(ENTITY_MAY, var_1);
    MarkNpcSpokenTo(ENTITY_MAY);
}
