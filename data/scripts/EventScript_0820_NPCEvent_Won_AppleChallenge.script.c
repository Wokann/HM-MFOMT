#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0820_NPCEvent_Won_AppleChallenge.h"

void EventScript_0820_NPCEvent_Won_AppleChallenge(void)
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
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonOffersThreeRareApples);
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonExplainsApplesAreSpecial);
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonIntroducesSUGDWApple);
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonExpandsSUGDWName);
    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_ReactsToLongAppleName);
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonIntroducesHMSGBApple);
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonExpandsHMSGBName);
    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_ReactsToLongAppleName);
#elif defined(REGION_US)
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonStrugglesToRememberHMSGBName);
#endif
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonIntroducesAEPFEApple);
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonExpandsAEPFEName);
    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_ReactsToLongAppleName);
#elif defined(REGION_US)
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonPraisesAEPFEName);
#endif
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonUrgesPlayerToTasteApple);
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonOffersEachAppleFor500G);
    var_0 = ShowTalkPromptWith4Choices(gText_NPCEvent_Won_AppleChallenge_AppleSelectionPrompt, gText_NPCEvent_Won_AppleChallenge_SelectSUGDWApple, gText_NPCEvent_Won_AppleChallenge_SelectHMSGBApple, gText_NPCEvent_Won_AppleChallenge_SelectAEPFEApple, gText_NPCEvent_Won_AppleChallenge_DeclineApplePurchase);
    switch (var_0)
    {
        case PROMPT_CHOICE_OPTION_1:
            ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonThanksPlayerForBuyingApple);
            CloseTalkWindow();
            SetPlayerHeldFood(ITEM_FOOD_SUGDW_APPLE);
            SubtractMoney(500);
            AddMarriageCandidateLove(ENTITY_WON, 3000);
            break;
        case PROMPT_CHOICE_OPTION_2:
            ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonThanksPlayerForBuyingApple);
            CloseTalkWindow();
            SetPlayerHeldFood(ITEM_FOOD_HMSGB_APPLE);
            SubtractMoney(500);
            AddMarriageCandidateLove(ENTITY_WON, 3000);
            break;
        case PROMPT_CHOICE_OPTION_3:
            ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonThanksPlayerForBuyingApple);
            CloseTalkWindow();
            SetPlayerHeldFood(ITEM_FOOD_AEPFE_APPLE);
            SubtractMoney(500);
            AddMarriageCandidateLove(ENTITY_WON, 3000);
            break;
        case PROMPT_CHOICE_OPTION_4:
            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
            SetTalkNameplateCharacter(ENTITY_WON);
            ShowTalkMessage(gText_NPCEvent_Won_AppleChallenge_WonMocksPlayerForLacking500G);
            CloseTalkWindow();
            AddMarriageCandidateLove(ENTITY_WON, NEG(2000));
            break;
    }
    SetEntityFacing(ENTITY_WON, FACING_RIGHT);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_WALK);
    MoveEntityXTo(ENTITY_WON, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_WON);
    SetEntityFacing(ENTITY_WON, FACING_UP);
    MoveEntityYTo(ENTITY_WON, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_WON);
    MoveEntityOffMap(ENTITY_WON);
    MarkNpcSpokenTo(ENTITY_WON);
    VarSet(VAR_WON_APPLE_CHALLENGE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
