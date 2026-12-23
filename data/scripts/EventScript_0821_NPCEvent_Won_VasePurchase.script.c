#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0821_NPCEvent_Won_VasePurchase.h"

void EventScript_0821_NPCEvent_Won_VasePurchase(void)
{
    int var_0;
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_WON, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Won_VasePurchase_WonComplimentsFarmhouse);
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Won_VasePurchase_WonOffersVaseFor5000G);
    var_0 = Show2TalkChoices(gText_NPCEvent_Won_VasePurchase_BuyVaseChoice, gText_NPCEvent_Won_VasePurchase_DeclineVaseChoice);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            SetTalkNameplateCharacter(ENTITY_WON);
            ShowTalkMessage(gText_NPCEvent_Won_VasePurchase_WonClaimsVaseIsRareMingDynastyPiece);
            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
            ShowTalkMessage(gText_NPCEvent_Won_VasePurchase_WonSaysPlayerMustSupplyFlowers);
            VarSet(VAR_FARMHOUSE_HAS_VASE, TRUE);
            SubtractMoney(5000);
            AddMarriageCandidateLove(ENTITY_WON, 3000);
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
            SetTalkNameplateCharacter(ENTITY_WON);
            ShowTalkMessage(gText_NPCEvent_Won_VasePurchase_WonClaimsBeautyBenefitsSoul);
            AddMarriageCandidateLove(ENTITY_WON, NEG(2000));
            break;
    }
    CloseTalkWindow();
    SetEntityFacing(ENTITY_WON, FACING_RIGHT);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_WALK);
    MoveEntityXTo(ENTITY_WON, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_WON);
    SetEntityFacing(ENTITY_WON, FACING_UP);
    MoveEntityYTo(ENTITY_WON, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_WON);
    MoveEntityOffMap(ENTITY_WON);
    MarkNpcSpokenTo(ENTITY_WON);
    VarSet(VAR_WON_VASE_PURCHASE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
