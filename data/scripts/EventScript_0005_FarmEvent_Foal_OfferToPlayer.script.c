#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0005_FarmEvent_Foal_OfferToPlayer.h"

void EventScript_0005_FarmEvent_Foal_OfferToPlayer(void)
{
    int var_0, var_1, var_2;
    var_2 = 0;
    CreateFarmHorse(FALSE, ANIMAL_HORSE_AGE_STAGE_FOAL, MAP_FARM, X(207), Y(145));
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_BARLEY, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    SetEntityPosition(ENTITY_FARM_HORSE, X(207), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FOAL_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_FarmEvent_Foal_OfferToPlayer_Barley_RequestIntroduction);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_BARLEY, FACING_LEFT);
    WaitFrames(60);
    SetEntityFacing(ENTITY_BARLEY, FACING_UP);
    do
    {
        switch (var_2)
        {
            case 0:
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
                SetTalkNameplateCharacter(ENTITY_BARLEY);
                ShowTalkMessage(gText_FarmEvent_Foal_OfferToPlayer_Barley_ExplainsFoalNeedsHome);
                CloseTalkWindow();
                break;
            case 1:
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
                SetTalkNameplateCharacter(ENTITY_BARLEY);
                ShowTalkMessage(gText_FarmEvent_Foal_OfferToPlayer_Barley_DeclineRetry);
                CloseTalkWindow();
                break;
            case 2:
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
                SetTalkNameplateCharacter(ENTITY_BARLEY);
                ShowTalkMessage(gText_FarmEvent_Foal_OfferToPlayer_Barley_FinalConfirmation);
                CloseTalkWindow();
                break;
        }
        OpenTalkWindow();
        var_0 = Show2TalkChoices(gText_FarmEvent_Foal_OfferToPlayer_ChoiceAccept, gText_FarmEvent_Foal_OfferToPlayer_ChoiceDecline);
        CloseTalkWindow();
        switch (var_0)
        {
            case CHOICE_OPTION_1:
                var_1 = FALSE;
                break;
            case CHOICE_OPTION_2:
                var_1 = TRUE;
                ++var_2;
                break;
        }
    }
    while (var_1 != FALSE && var_2 < 3);
    if (var_1 != FALSE)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_ANGRY);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FarmEvent_Foal_OfferToPlayer_Barley_DeclinedResponse);
        CloseTalkWindow();
        AddNpcFriendship(ENTITY_BARLEY, NEG(10));
        SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
        SetEntityFacing(ENTITY_BARLEY, FACING_RIGHT);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
        MoveEntityXTo(ENTITY_BARLEY, X(337), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARLEY);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
        SetEntityFacing(ENTITY_BARLEY, FACING_LEFT);
        SetEntityFacing(ENTITY_FARM_HORSE, FACING_RIGHT);
        SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FOAL_WALK);
        MoveEntityXTo(ENTITY_FARM_HORSE, X(305), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_FARM_HORSE);
        SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FOAL_IDLE);
        WaitFrames(30);
        SetEntityFacing(ENTITY_FARM_HORSE, FACING_UP);
        SetEntityFacing(ENTITY_BARLEY, FACING_UP);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
        MoveEntityYTo(ENTITY_BARLEY, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FOAL_WALK);
        MoveEntityYTo(ENTITY_FARM_HORSE, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARLEY);
        WaitForEntityMovement(ENTITY_FARM_HORSE);
        MoveEntityOffMap(ENTITY_BARLEY);
        MoveEntityOffMap(ENTITY_FARM_HORSE);
        RemoveFarmHorse(FALSE, 0);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_HAPPY);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FarmEvent_Foal_OfferToPlayer_Barley_AcceptedThanks);
        CloseTalkWindow();
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        OpenNameEntry(NAME_ENTRY_HORSE, NAME_ENTRY_SINGLETON_SLOT);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FarmEvent_Foal_OfferToPlayer_Barley_HorseCareInstructions);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_BARLEY, FACING_LEFT);
        WaitFrames(30);
        SetEntityFacing(ENTITY_BARLEY, FACING_UP);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FarmEvent_Foal_OfferToPlayer_Barley_MovesFoalToStable);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
        SetEntityFacing(ENTITY_BARLEY, FACING_RIGHT);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
        SetEntityFacing(ENTITY_FARM_HORSE, FACING_RIGHT);
        SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FOAL_WALK);
        MoveEntityXTo(ENTITY_BARLEY, X(500), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        MoveEntityXTo(ENTITY_FARM_HORSE, X(500), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARLEY);
        WaitForEntityMovement(ENTITY_FARM_HORSE);
        RelocateEntityToMap(ENTITY_FARM_HORSE, MAP_HORSE_STABLE, X(84), Y(124));
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
        SetEntityFacing(ENTITY_BARLEY, FACING_LEFT);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
        MoveEntityXTo(ENTITY_BARLEY, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARLEY);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FarmEvent_Foal_OfferToPlayer_Barley_PromisesToCheckOnFoal);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_BARLEY, FACING_UP);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
        MoveEntityYTo(ENTITY_BARLEY, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARLEY);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
        MoveEntityOffMap(ENTITY_BARLEY);
        AddNpcFriendship(ENTITY_BARLEY, 10);
    }
    VarSet(VAR_BARLEY_FOAL_OFFER_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
}
