#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1371_FestivalEvent_PumpkinFestival_TreatVisit_Stu.h"

void EventScript_1371_FestivalEvent_PumpkinFestival_TreatVisit_Stu(void)
{
    int var_0, var_1;
    VarSet(VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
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
    var_1 = GetEntityFacing(ENTITY_STU);
    SetEntityFacing(ENTITY_STU, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (HasMetNpc(ENTITY_STU) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_STU);
    }
    if (WasNpcSpokenToJustNow(ENTITY_STU) == FALSE)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_STU);
        SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_Stu_TodayIsThePumpkinFestivalYou);
        CloseTalkWindow();
        VarSet(VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
    }
    else
    {
        OpenTalkWindow();
        if (IsPlayerHoldingNothing())
        {
            SetTalkNameplateCharacter(ENTITY_STU);
            SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_Stu_HurryUpAndGiveMeSome);
            CloseTalkWindow();
            VarSet(VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        }
        else
        {
            if (var_0 == 16)
            {
                AddNpcFriendship(ENTITY_STU, 20);
                SetTalkNameplateCharacter(ENTITY_STU);
                SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_Stu_StuThanksPlayerAndLeaves);
                CloseTalkWindow();
                UsePlayerHeldItem();
                if (X(GetEntityX(ENTITY_STU)) != X(340))
                {
                    SetEntityFacing(ENTITY_STU, FACING_RIGHT);
                    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_WALK);
                    MoveEntityXTo(ENTITY_STU, X(340), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_STU);
                    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
                }
                SetEntityFacing(ENTITY_STU, FACING_UP);
                SetEntityAnimation(ENTITY_STU, ANIMATION_STU_WALK);
                MoveEntityYTo(ENTITY_STU, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                WaitForEntityMovement(ENTITY_STU);
                SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
                MoveEntityOffMap(ENTITY_STU);
                VarSet(VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                RefreshAllNpcSchedules();
            }
            else
            {
                SetTalkNameplateCharacter(ENTITY_STU);
                SetTalkPortrait(TALK_PORTRAIT_STU_ANGRY);
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_Stu_YouCantFoolMeThisIsnt);
                CloseTalkWindow();
                VarSet(VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
            }
        }
    }
    SetEntityFacing(ENTITY_STU, var_1);
    MarkNpcSpokenTo(ENTITY_STU);
}
