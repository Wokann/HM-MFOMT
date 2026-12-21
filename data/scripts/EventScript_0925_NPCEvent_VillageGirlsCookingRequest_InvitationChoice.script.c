#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0925_NPCEvent_VillageGirlsCookingRequest_InvitationChoice.h"

void EventScript_0925_NPCEvent_VillageGirlsCookingRequest_InvitationChoice(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5;
    var_4 == 0;
    MarkNpcSpokenTo(ENTITY_POPURI);
    MarkNpcSpokenTo(ENTITY_MARY);
    MarkNpcSpokenTo(ENTITY_KAREN);
    MarkNpcSpokenTo(ENTITY_ELLI);
    MarkNpcSpokenTo(ENTITY_ANN);
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_GirlsKnockAtFarmhouseDoor);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    do
    {
        switch (var_4)
        {
            case 0:
                var_0 = ENTITY_POPURI;
                var_1 = ANIMATION_POPURI_WALK;
                var_2 = ANIMATION_POPURI_IDLE;
                var_3 = TALK_PORTRAIT_POPURI_HAPPY;
                break;
            case 1:
                var_0 = ENTITY_MARY;
                var_1 = ANIMATION_MARY_WALK;
                var_2 = ANIMATION_MARY_IDLE;
                var_3 = TALK_PORTRAIT_MARY_HAPPY;
                break;
            case 2:
                var_0 = ENTITY_KAREN;
                var_1 = ANIMATION_KAREN_WALK;
                var_2 = ANIMATION_KAREN_IDLE;
                var_3 = TALK_PORTRAIT_KAREN_HAPPY;
                break;
            case 3:
                var_0 = ENTITY_ELLI;
                var_1 = ANIMATION_ELLI_WALK;
                var_2 = ANIMATION_ELLI_IDLE;
                var_3 = TALK_PORTRAIT_ELLI_HAPPY;
                break;
            case 4:
                var_0 = ENTITY_ANN;
                var_1 = ANIMATION_ANN_WALK;
                var_2 = ANIMATION_ANN_IDLE;
                var_3 = TALK_PORTRAIT_ANN_HAPPY;
                break;
        }
        SetEntityPosition(var_0, X(304), Y(152), FACING_LEFT);
        SetEntityAnimation(var_0, var_1);
        MoveEntityXTo(var_0, X(240), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(var_0);
        SetEntityAnimation(var_0, var_2);
        OpenTalkWindow();
        SetTalkPortrait(var_3);
        SetTalkNameplateCharacter(var_0);
        switch (var_4)
        {
            case 0:
                ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_PopuriRequestsPlayerCookForGroup);
                break;
            case 1:
                ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_MaryGreetsPlayer);
                break;
            case 2:
                ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_KarenRequestsPlayerCookForHer);
                break;
            case 3:
                ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_ElliJoinsCookingRequest);
                break;
            case 4:
                ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_AnnSaysSheIsStarving);
                break;
        }
        CloseTalkWindow();
        SetEntityFacing(var_0, FACING_UP);
        SetEntityAnimation(var_0, var_1);
        switch (var_4)
        {
            case 0:
                MoveEntityYTo(var_0, Y(72), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                break;
            case 1:
                MoveEntityYTo(var_0, Y(88), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                break;
            case 2:
                MoveEntityYTo(var_0, Y(104), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                break;
            case 3:
                MoveEntityYTo(var_0, Y(120), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                break;
            case 4:
                MoveEntityYTo(var_0, Y(136), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                break;
        }
        WaitForEntityMovement(var_0);
        SetEntityFacing(var_0, FACING_LEFT);
        MoveEntityXTo(var_0, X(196), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(var_0);
        SetEntityAnimation(var_0, var_2);
        var_4 = var_4 + 1;
    }
    while (var_4 < 5);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_PopuriSaysGroupWillWaitAtTable);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_MaryExplainsTakingEachGirlsOrder);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_KarenExplainsCookingAndServingRequestedDishes);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_ElliWarnsAgainstServingUnrequestedDishes);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_AnnAsksPlayerToCookForEveryone);
    CloseTalkWindow();
    OpenTalkWindow();
    var_5 = Show2TalkChoices(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_ChoiceAcceptCookingRequest, gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_ChoiceDeclineCookingRequest);
    CloseTalkWindow();
    if (var_5 == CHOICE_OPTION_2)
    {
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
        var_4 = 0;
        do
        {
            switch (var_4)
            {
                case 0:
                    var_0 = ENTITY_POPURI;
                    var_3 = TALK_PORTRAIT_POPURI_NORMAL;
                    break;
                case 1:
                    var_0 = ENTITY_MARY;
                    var_3 = TALK_PORTRAIT_MARY_NORMAL;
                    break;
                case 2:
                    var_0 = ENTITY_KAREN;
                    var_3 = TALK_PORTRAIT_KAREN_NORMAL;
                    break;
                case 3:
                    var_0 = ENTITY_ELLI;
                    var_3 = TALK_PORTRAIT_ELLI_NORMAL;
                    break;
                case 4:
                    var_0 = ENTITY_ANN;
                    var_3 = TALK_PORTRAIT_ANN_AFRAID;
                    break;
            }
            OpenTalkWindow();
            SetTalkPortrait(var_3);
            SetTalkNameplateCharacter(var_0);
            switch (var_4)
            {
                case 0:
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_PopuriAcceptsRefusal);
                    break;
                case 1:
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_MarySaysTheyCannotForcePlayer);
                    break;
                case 2:
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_KarenSuggestsTryingAnotherTime);
                    break;
                case 3:
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_ElliEndsVisitAfterRefusal);
                    break;
                case 4:
                    ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_AnnRemainsHungryAfterRefusal);
                    break;
            }
            CloseTalkWindow();
            var_4 = var_4 + 1;
        }
        while (var_4 < 5);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        MoveEntityOffMap(ENTITY_POPURI);
        MoveEntityOffMap(ENTITY_MARY);
        MoveEntityOffMap(ENTITY_KAREN);
        MoveEntityOffMap(ENTITY_ELLI);
        MoveEntityOffMap(ENTITY_ANN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_PopuriSaysGoodbyeAfterRefusal);
        CloseTalkWindow();
        VarSet(VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        return;
    }
    else
    {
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
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_PopuriCelebratesAcceptance);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
        SetTalkNameplateCharacter(ENTITY_MARY);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_MarySaysGroupWillWaitAtTable);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
        SetTalkNameplateCharacter(ENTITY_KAREN);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_KarenAcknowledgesAcceptance);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
        SetTalkNameplateCharacter(ENTITY_ELLI);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_ElliInstructsPlayerToEmptyHandsBeforeOrders);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
        SetTalkNameplateCharacter(ENTITY_ANN);
        ShowTalkMessage(gText_NPCEvent_VillageGirlsCookingRequest_InvitationChoice_AnnStartsCookingRequest);
        CloseTalkWindow();
        var_4 = 0;
        do
        {
            switch (var_4)
            {
                case 0:
                    var_1 = ANIMATION_POPURI_WALK;
                    var_2 = ANIMATION_POPURI_IDLE;
                    var_0 = ENTITY_POPURI;
                    break;
                case 1:
                    var_1 = ANIMATION_MARY_WALK;
                    var_2 = ANIMATION_MARY_IDLE;
                    var_0 = ENTITY_MARY;
                    break;
                case 2:
                    var_1 = ANIMATION_KAREN_WALK;
                    var_2 = ANIMATION_KAREN_IDLE;
                    var_0 = ENTITY_KAREN;
                    break;
                case 3:
                    var_1 = ANIMATION_ELLI_WALK;
                    var_2 = ANIMATION_ELLI_IDLE;
                    var_0 = ENTITY_ELLI;
                    break;
                case 4:
                    var_1 = ANIMATION_ANN_WALK;
                    var_2 = ANIMATION_ANN_IDLE;
                    var_0 = ENTITY_ANN;
                    break;
            }
            SetEntityFacing(var_0, FACING_UP);
            SetEntityAnimation(var_0, var_1);
            switch (var_4)
            {
                case 2:
                    MoveEntityYTo(var_0, Y(99), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    break;
                case 3:
                    MoveEntityYTo(var_0, Y(116), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    break;
            }
            WaitForEntityMovement(var_0);
            SetEntityFacing(var_0, FACING_RIGHT);
            switch (var_4)
            {
                case 0:
                case 1:
                    MoveEntityXTo(var_0, X(328), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    break;
                case 2:
                    MoveEntityXTo(var_0, X(296), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    break;
                case 3:
                case 4:
                    MoveEntityXTo(var_0, X(264), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    break;
            }
            WaitForEntityMovement(var_0);
            if (var_4 <= 2)
            {
                SetEntityFacing(var_0, FACING_DOWN);
            }
            switch (var_4)
            {
                case 0:
                    MoveEntityYTo(var_0, Y(136), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    break;
                case 1:
                    MoveEntityYTo(var_0, Y(116), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    break;
            }
            WaitForEntityMovement(var_0);
            switch (var_4)
            {
                case 0:
                    SetEntityFacing(var_0, FACING_LEFT);
                    break;
                case 1:
                    SetEntityFacing(var_0, FACING_LEFT);
                    break;
            }
            SetEntityAnimation(var_0, var_2);
            var_4 = var_4 + 1;
        }
        while (var_4 < 5);
        EnableScriptedNpcControl();
        VarSet(VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
        SetEntityEventScript(ENTITY_POPURI, EventScript_0926_NPCEvent_VillageGirlsCookingRequest_PopuriOrderChoice);
        SetEntityEventScript(ENTITY_MARY, EventScript_0929_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice);
        SetEntityEventScript(ENTITY_KAREN, EventScript_0927_NPCEvent_VillageGirlsCookingRequest_KarenOrderChoice);
        SetEntityEventScript(ENTITY_ELLI, EventScript_0930_NPCEvent_VillageGirlsCookingRequest_ElliOrderChoice);
        SetEntityEventScript(ENTITY_ANN, EventScript_0928_NPCEvent_VillageGirlsCookingRequest_AnnOrderChoice);
    }
}
