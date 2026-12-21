#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0762_NPCEvent_JeffAndSasha_StoreCreditLesson.h"

void EventScript_0762_NPCEvent_JeffAndSasha_StoreCreditLesson(void)
{
    ChangeMap(MAP_SUPERMARKET, X(193), Y(153));
    SetEntityPosition(ENTITY_JEFF, X(228), Y(115), FACING_LEFT);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    SetEntityPosition(ENTITY_SASHA, X(205), Y(115), FACING_RIGHT);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityPosition(ENTITY_DUKE, X(144), Y(307), FACING_UP);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(144), Y(307), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_SashaScoldsJeffForAllowingStoreCredit);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_HURT);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffComplainsOfStomachPainToAvoidArgument);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(213), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityXTo(ENTITY_PLAYER, X(228), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    MoveEntityYTo(ENTITY_PLAYER, Y(148), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    SetEntityFacing(ENTITY_JEFF, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffGreetsPlayer);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_SASHA, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_SashaStopsJeffFromAvoidingArgument);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_SASHA, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_SashaExplainsJeffLetsTownspeopleBuyOnCredit);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_SASHA, FACING_RIGHT);
    SetEntityFacing(ENTITY_JEFF, FACING_LEFT);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_SashaExplainsUnpaidCreditLeavesStoreWithoutMoney);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffTrustsCustomersPromisesToPay);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_SashaAsksWhetherCustomersHavePaid);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_HURT);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffAdmitsTheyHaveNotPaid);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_SashaRebukesJeffForNotLearningFromUnpaidBills);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_JEFF, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_SashaTellsJeffToRequirePaymentFromNextCustomer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffPromisesToRequirePayment);
    CloseTalkWindow();
    WaitFrames(60 * 2);
    SetEntityFacing(ENTITY_SASHA, FACING_DOWN);
    SetEntityFacing(ENTITY_JEFF, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_SashaNoticesCustomerAndAsksPlayerToWatch);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    SetEntityPosition(ENTITY_SASHA, X(134), Y(315), FACING_RIGHT);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(134), Y(315), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_WALK);
    MoveEntityYTo(ENTITY_DUKE, Y(213), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_DUKE);
    SetEntityFacing(ENTITY_DUKE, FACING_RIGHT);
    MoveEntityXTo(ENTITY_DUKE, X(228), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_DUKE);
    SetEntityFacing(ENTITY_DUKE, FACING_UP);
    MoveEntityYTo(ENTITY_DUKE, Y(148), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_DUKE);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_DukeGreetsJeff);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffReturnsDukesGreetingNervously);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_DukeSaysHeCameToShop);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffInvitesDukeToTakeHisTimeNervously);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_DukeAsksJeffToPutPurchaseOnHisTab);
    CloseTalkWindow();
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffHesitatesToAskForPayment);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_DukeAsksWhyJeffHesitates);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_ANGRY);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffAsksDukeToPayCash);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_DukeReactsToPaymentRequest);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffPleadsWithDukeToPay);
    SetTalkPortrait(TALK_PORTRAIT_JEFF_ANGRY);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffRefusesMoreCredit);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_DUKE, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DUKE_ANGRY);
    SetTalkNameplateCharacter(ENTITY_DUKE);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_DukeRefusesPurchaseBecauseHeHasNoCash);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffAcceptsDukesDecision);
    CloseTalkWindow();
    WaitFrames(30);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_WALK);
    SetEntityFacing(ENTITY_DUKE, FACING_DOWN);
    MoveEntityYTo(ENTITY_DUKE, Y(213), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_DUKE);
    SetEntityFacing(ENTITY_DUKE, FACING_LEFT);
    MoveEntityXTo(ENTITY_DUKE, X(144), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_DUKE);
    SetEntityFacing(ENTITY_DUKE, FACING_DOWN);
    MoveEntityYTo(ENTITY_DUKE, Y(307), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_DUKE);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    MoveEntityOffMap(ENTITY_DUKE);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    SetEntityPosition(ENTITY_SASHA, X(205), Y(115), FACING_RIGHT);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(227), Y(153), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_JEFF, FACING_LEFT);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_SashaPraisesJeff);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffIsSurprisedHeRefusedCredit);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_SashaEncouragesJeffToRequirePaymentFromOthers);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffPromisesToContinueRequiringPayment);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_SashaPraisesJeffsResolve);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_JeffAndSasha_StoreCreditLesson_JeffRealizesRefusingCreditWasNotSoHard);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_JEFF);
    MarkNpcSpokenTo(ENTITY_SASHA);
    EnableScriptedNpcControl();
    VarSet(VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_SASHA, EventScript_0764_NPCEvent_JeffAndSasha_StoreCreditLesson_FollowupSashaDialogue);
    SetEntityEventScript(ENTITY_JEFF, EventScript_0763_NPCEvent_JeffAndSasha_StoreCreditLesson_FollowupJeffDialogue);
}
