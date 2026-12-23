#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0746_FarmEvent_FarmIntroduction_ShippingTutorial.h"

void EventScript_0746_FarmEvent_FarmIntroduction_ShippingTutorial(void)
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
    SetEntityPosition(ENTITY_THOMAS, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ThomasExplainsBasicControls);
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ThomasOffersDetailedTutorial);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ChoiceOpenDetailedTutorial, gText_FarmEvent_FarmIntroduction_ShippingTutorial_ChoiceSkipDetailedTutorial);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ThomasOpensTutorialTopicMenu);
            CloseTalkWindow();
            do
            {
                OpenTalkWindow();
                var_0 = Show4TalkChoices(gText_FarmEvent_FarmIntroduction_ShippingTutorial_MenuCrops, gText_FarmEvent_FarmIntroduction_ShippingTutorial_MenuAnimals, gText_FarmEvent_FarmIntroduction_ShippingTutorial_MenuUsefulTips, gText_FarmEvent_FarmIntroduction_ShippingTutorial_MenuQuit);
                CloseTalkWindow();
                switch (var_0)
                {
                    case CHOICE_OPTION_1:
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenFarmingTutorial(FARMING_TUTORIAL_CROPS);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        break;
                    case CHOICE_OPTION_2:
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        OpenFarmingTutorial(FARMING_TUTORIAL_ANIMALS);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        break;
                    case CHOICE_OPTION_3:
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        ShowReferencePage(REFERENCE_PAGE_USEFUL_CONTROLS);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        break;
                }
            }
            while (var_0 != CHOICE_OPTION_4);
            OpenTalkWindow();
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ThomasExplainsTutorialCanBeReviewedLater);
            break;
    }
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ThomasAdvisesEarningMoney);
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ThomasSuggestsExploringNearbyFarms);
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ThomasExplainsPedometerGift);
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ThomasDeparts);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_THOMAS, FACING_RIGHT);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_WALK);
    MoveEntityXTo(ENTITY_THOMAS, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_THOMAS);
    SetEntityFacing(ENTITY_THOMAS, FACING_UP);
    MoveEntityYTo(ENTITY_THOMAS, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_THOMAS);
    MoveEntityOffMap(ENTITY_THOMAS);
    SetEntityPosition(ENTITY_ZACK, X(319), Y(0), FACING_DOWN);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_WALK);
    MoveEntityYTo(ENTITY_ZACK, Y(145), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    SetEntityFacing(ENTITY_ZACK, FACING_LEFT);
    MoveEntityXTo(ENTITY_ZACK, X(228), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    SetEntityFacing(ENTITY_ZACK, FACING_UP);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ZackIntroducesShippingService);
    CloseTalkWindow();
    PanCameraTo(X(228), Y(201), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    SetEntityFacing(ENTITY_ZACK, FACING_DOWN);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_WALK);
    MoveEntityYTo(ENTITY_ZACK, Y(171), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    SetEntityFacing(ENTITY_ZACK, FACING_RIGHT);
    MoveEntityXTo(ENTITY_ZACK, X(257), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    SetEntityFacing(ENTITY_ZACK, FACING_DOWN);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(171), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitForCameraMovement();
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ZackExplainsShippingBinAndPickupTime);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ZACK, FACING_LEFT);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ZACK);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ZackExplainsFestivalDayClosures);
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ZackPausesAfterJoke);
    SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ZackPointsOutBarnAndCoopShippingBins);
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ZackListsShippableProducts);
    SetTalkPortrait(TALK_PORTRAIT_ZACK_ANGRY);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ZackWarnsAgainstOverwork);
    SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
    ShowTalkMessage(gText_FarmEvent_FarmIntroduction_ShippingTutorial_ZackRepeatsFivePmPickupAndDeparts);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ZACK, FACING_UP);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_WALK);
    MoveEntityYTo(ENTITY_ZACK, Y(145), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    SetEntityFacing(ENTITY_ZACK, FACING_RIGHT);
    MoveEntityXTo(ENTITY_ZACK, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    SetEntityFacing(ENTITY_ZACK, FACING_UP);
    MoveEntityYTo(ENTITY_ZACK, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ZACK);
    MoveEntityOffMap(ENTITY_ZACK);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    PanCameraTo(X(228), Y(171), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    WaitForCameraMovement();
    MarkNpcSpokenTo(ENTITY_THOMAS);
    MarkNpcSpokenTo(ENTITY_ZACK);
    VarSet(VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
