#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1372_FestivalEvent_PumpkinFestival_TreatVisit_Popuri.h"

void EventScript_1372_FestivalEvent_PumpkinFestival_TreatVisit_Popuri(void)
{
    int var_0, var_1;
    VarSet(VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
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
    var_1 = GetEntityFacing(ENTITY_POPURI);
    SetEntityFacing(ENTITY_POPURI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (HasMetNpc(ENTITY_POPURI) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_POPURI);
    }
    if (WasNpcSpokenToJustNow(ENTITY_POPURI) == FALSE)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_POPURI);
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_Popuri_IThinkItsUnfairThatOnly);
        CloseTalkWindow();
        VarSet(VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
    }
    else
    {
        OpenTalkWindow();
        if (IsPlayerHoldingNothing())
        {
            SetTalkNameplateCharacter(ENTITY_POPURI);
            SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_Popuri_PopuriAsksForCandy);
            CloseTalkWindow();
            VarSet(VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        }
        else
        {
            if (var_0 == 16)
            {
                AddNpcFriendship(ENTITY_POPURI, 20);
                SetTalkNameplateCharacter(ENTITY_POPURI);
                SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_Popuri_PopuriThanksPlayerForCandy);
                CloseTalkWindow();
                UsePlayerHeldItem();
                if (X(GetEntityX(ENTITY_POPURI)) != X(340))
                {
                    SetEntityFacing(ENTITY_POPURI, FACING_RIGHT);
                    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
                    MoveEntityXTo(ENTITY_POPURI, X(340), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_POPURI);
                    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
                }
                SetEntityFacing(ENTITY_POPURI, FACING_UP);
                SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
                MoveEntityYTo(ENTITY_POPURI, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                WaitForEntityMovement(ENTITY_POPURI);
                SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
                MoveEntityOffMap(ENTITY_POPURI);
                VarSet(VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                RefreshAllNpcSchedules();
            }
            else
            {
                SetTalkNameplateCharacter(ENTITY_POPURI);
                SetTalkPortrait(TALK_PORTRAIT_POPURI_ANGRY);
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_TreatVisit_Popuri_AreYouTryingToTrickMe);
                CloseTalkWindow();
                VarSet(VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
            }
        }
    }
    SetEntityFacing(ENTITY_POPURI, var_1);
    MarkNpcSpokenTo(ENTITY_POPURI);
}
