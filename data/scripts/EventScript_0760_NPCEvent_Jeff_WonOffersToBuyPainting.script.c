#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0760_NPCEvent_Jeff_WonOffersToBuyPainting.h"

void EventScript_0760_NPCEvent_Jeff_WonOffersToBuyPainting(void)
{
    ChangeMap(MAP_SUPERMARKET_BACK_ROOM, X(92), Y(165));
    SetEntityPosition(ENTITY_JEFF, X(166), Y(145), FACING_DOWN);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    SetEntityPosition(ENTITY_SASHA, X(166), Y(165), FACING_UP);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityPosition(ENTITY_WON, X(92), Y(330), FACING_UP);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(92), Y(330), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(145), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityXTo(ENTITY_PLAYER, X(136), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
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
    SetEntityFacing(ENTITY_JEFF, FACING_LEFT);
    SetEntityFacing(ENTITY_SASHA, FACING_LEFT);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_JeffGreetsPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaGreetsPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_JeffAsksAboutFarmLifeAndOffersHelp);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaOffersPlayerHelp);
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
    WaitFrames(60);
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_WonCallsFromFrontOfStore);
    CloseTalkWindow();
    WaitFrames(30);
    ShowEntityEmote(ENTITY_SASHA, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaGoesToAnswerVisitor);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_WALK);
    MoveEntityXTo(ENTITY_SASHA, X(92), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_SASHA);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityFacing(ENTITY_JEFF, FACING_DOWN);
    SetEntityFacing(ENTITY_SASHA, FACING_DOWN);
    MoveEntityYTo(ENTITY_SASHA, Y(310), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_SASHA);
    SetEntityFacing(ENTITY_SASHA, FACING_UP);
    ShowEntityEmote(ENTITY_JEFF, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_WALK);
    MoveEntityYTo(ENTITY_JEFF, Y(165), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_JEFF);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_JeffAsksWhoArrived);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_WALK);
    MoveEntityYTo(ENTITY_SASHA, Y(145), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_WON, Y(165), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_SASHA);
    WaitForEntityMovement(ENTITY_WON);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
    SetEntityFacing(ENTITY_SASHA, FACING_RIGHT);
    SetEntityFacing(ENTITY_WON, FACING_RIGHT);
    SetEntityFacing(ENTITY_JEFF, FACING_LEFT);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaTellsJeffVisitorCameForHim);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_WALK);
    MoveEntityXTo(ENTITY_JEFF, X(136), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_JEFF);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_WonAsksWhetherJeffOwnsStore);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_JeffConfirmsAndAsksWhoWonIs);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_WonIntroducesHimselfAsTravelingSalesman);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_JeffAsksWhatWonWants);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_WonAsksWhetherJeffPaints);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_JeffSaysPaintingIsHobby);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_WonPraisesPaintingAndAsksToBuy);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaReactsToPraise);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_WON, FACING_UP);
    SetEntityFacing(ENTITY_SASHA, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_WonTellsSashaJeffHasGreatTalent);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaAsksOfferPrice);
    CloseTalkWindow();
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_WonOffers10000GPerPainting);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_SASHA, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaIsSurprisedByOffer);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_WON, FACING_RIGHT);
    SetEntityFacing(ENTITY_SASHA, FACING_RIGHT);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaUrgesJeffToSell);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_JEFF, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_JeffRefusesToSellPaintings);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_SASHA, ENTITY_EMOTE_EXCLAMATION, FALSE);
    ShowEntityEmote(ENTITY_WON, ENTITY_EMOTE_EXCLAMATION, FALSE);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_WonAsksWhyJeffRefuses);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaUrgesJeffToConsiderMoney);
    CloseTalkWindow();
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_JeffExplainsPaintingsComeFromHeartAndCannotBeSold);
#if defined(REGION_US) && !defined(UNIFY_REGIONS)
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SilentReactionToJeffsConviction);
#endif
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaCallsJeffByName);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_WonAcceptsRefusalAndAdmiresJeffsResolve);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_WALK);
    SetEntityFacing(ENTITY_WON, FACING_DOWN);
    MoveEntityYTo(ENTITY_WON, Y(330), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_WON);
    MoveEntityOffMap(ENTITY_WON);
    ShowEntityEmote(ENTITY_SASHA, ENTITY_EMOTE_HEART, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaTellsJeffSheIsProud);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_JeffThanksSashaAndReturnsToWork);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Jeff_WonOffersToBuyPainting_SashaSaysGoodbye);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_WALK);
    MoveEntityXTo(ENTITY_JEFF, X(93), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_JEFF);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityFacing(ENTITY_SASHA, FACING_DOWN);
    SetEntityFacing(ENTITY_JEFF, FACING_DOWN);
    MoveEntityYTo(ENTITY_JEFF, Y(330), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_JEFF);
    MoveEntityOffMap(ENTITY_JEFF);
    MarkNpcSpokenTo(ENTITY_JEFF);
    MarkNpcSpokenTo(ENTITY_SASHA);
    EnableScriptedNpcControl();
    PanCameraTo(X(136), Y(145), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    VarSet(VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_SASHA, EventScript_0761_NPCEvent_Jeff_WonOffersToBuyPainting_FollowupSashaDialogue);
}
