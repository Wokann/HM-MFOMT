#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0747_NPCEvent_Thomas_RandomItemRequestChoice.h"

void EventScript_0747_NPCEvent_Thomas_RandomItemRequestChoice(void)
{
    int var_0, var_1;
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
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasAsksPlayerForHelp);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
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
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasRemembersPlayerIsBusy);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasExplainsBoastingMatchWithNeighboringMayor);
    var_1 = RandomIntInclusive(0, 9);
    switch (var_1)
    {
        case 0:
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasRequestsDiamondToday);
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX, THOMAS_RANDOM_ITEM_REQUEST_DIAMOND);
            break;
        case 1:
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasRequestsBraceletToday);
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX, THOMAS_RANDOM_ITEM_REQUEST_BRACELET);
            break;
        case 2:
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasRequestsGreenPepperToday);
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX, THOMAS_RANDOM_ITEM_REQUEST_GREEN_PEPPER);
            break;
        case 3:
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasRequestsGoldenEggToday);
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX, THOMAS_RANDOM_ITEM_REQUEST_GOLDEN_EGG);
            break;
        case 4:
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasRequestsBlackGrassToday);
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX, THOMAS_RANDOM_ITEM_REQUEST_BLACK_GRASS);
            break;
        case 5:
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasRequestsWhiteGrassToday);
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX, THOMAS_RANDOM_ITEM_REQUEST_WHITE_GRASS);
            break;
        case 6:
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasRequestsTruffleToday);
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX, THOMAS_RANDOM_ITEM_REQUEST_TRUFFLE);
            break;
        case 7:
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasRequestsMoonStoneToday);
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX, THOMAS_RANDOM_ITEM_REQUEST_MOON_STONE);
            break;
        case 8:
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasRequestsAEPFEAppleToday);
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX, THOMAS_RANDOM_ITEM_REQUEST_AEPFE_APPLE);
            break;
        case 9:
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasRequestsRiceCakeToday);
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX, THOMAS_RANDOM_ITEM_REQUEST_RICE_CAKE);
            break;
    }
    ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasExplainsUrgencyAndFearOfLosingFace);
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasAsksPlayerToAcceptRequest);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Thomas_RandomItemRequestChoice_ChoiceAcceptRequest, gText_NPCEvent_Thomas_RandomItemRequestChoice_ChoiceDeclineRequest);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasThanksPlayerAndSchedulesSevenPmPickup);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
            WaitFrames(30);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            }
            AddNpcFriendship(ENTITY_THOMAS, NEG(10));
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_CHOICE, THOMAS_RANDOM_ITEM_REQUEST_ACCEPTED);
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestChoice_ThomasExpressesDisappointmentAndHandlesRequestHimself);
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_THOMAS, NEG(10));
            VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_CHOICE, THOMAS_RANDOM_ITEM_REQUEST_DECLINED);
            break;
    }
    SetEntityFacing(ENTITY_THOMAS, FACING_RIGHT);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_WALK);
    MoveEntityXTo(ENTITY_THOMAS, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_THOMAS);
    SetEntityFacing(ENTITY_THOMAS, FACING_UP);
    MoveEntityYTo(ENTITY_THOMAS, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_THOMAS);
    MoveEntityOffMap(ENTITY_THOMAS);
    MarkNpcSpokenTo(ENTITY_THOMAS);
    VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    RefreshAllNpcSchedules();
    return;
}
