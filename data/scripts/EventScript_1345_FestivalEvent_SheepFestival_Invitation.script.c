#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1345_FestivalEvent_SheepFestival_Invitation.h"

void EventScript_1345_FestivalEvent_SheepFestival_Invitation(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5;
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
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    var_1 = NEG(-ANIMAL_SLOT_NOT_SELECTED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    if (CountLivestockByLifeState(ANIMAL_KIND_SHEEP, LIVESTOCK_LIFE_STATE_ALIVE) == 0)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FestivalEvent_SheepFestival_Invitation_NoSheepAvailable);
        CloseTalkWindow();
    }
    else
    {
        var_2 = 0;
        var_3 = 0;
        var_4 = 0;
        for (var_5 = ANIMAL_SLOT_1; var_5 < 16; var_5++)
        {
            if (IsCowAtBarnSlot(var_5) == FALSE)
            {
                if (GetAnimalGrowthStage(ANIMAL_KIND_SHEEP, var_5) == ANIMAL_SHEEP_GROWTH_STAGE_ADULT)
                {
                    var_3++;
                    if (IsAnimalSick(ANIMAL_KIND_SHEEP, var_5) == FALSE && IsAnimalPregnant(ANIMAL_KIND_SHEEP, var_5) == FALSE && IsSheepSheared(var_5) == FALSE)
                    {
                        var_4++;
                    }
                }
                else
                {
                    var_2++;
                }
            }
        }
        if (var_2 > 0 && var_3 == 0)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
            SetTalkNameplateCharacter(ENTITY_BARLEY);
            ShowTalkMessage(gText_FestivalEvent_SheepFestival_Invitation_OnlyLambsAvailable);
            CloseTalkWindow();
        }
        else
        {
            if (var_4 > 0)
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                SetTalkNameplateCharacter(ENTITY_BARLEY);
                ShowTalkMessage(gText_FestivalEvent_SheepFestival_Invitation_EligibleSheepInvitation);
                CloseTalkWindow();
                OpenTalkWindow();
                var_0 = Show2TalkChoices(gText_FestivalEvent_SheepFestival_Invitation_AcceptEntryChoice, gText_FestivalEvent_SheepFestival_Invitation_DeclineEntryChoice);
                CloseTalkWindow();
                if (var_0 == CHOICE_OPTION_1)
                {
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_BARLEY);
                    ShowTalkMessage(gText_FestivalEvent_SheepFestival_Invitation_PromptSelectEligibleSheep);
                    CloseTalkWindow();
                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                    var_1 = SelectFestivalAnimal(FESTIVAL_ANIMAL_SHEEP);
                    if (var_1 != NEG(-ANIMAL_SLOT_NOT_SELECTED))
                    {
                        SetTextVariableToAnimalName(TEXT_VARIABLE_1, ANIMAL_KIND_SHEEP, var_1);
                        SetEntityPosition(ENTITY_BARLEY, X(242), Y(145), FACING_UP);
                        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
                        SetEntityPosition(ENTITY_BARN_ANIMAL_SLOT_1 + var_1, X(212), Y(145), FACING_UP);
                        SetEntityAnimation(ENTITY_BARN_ANIMAL_SLOT_1 + var_1, ANIMATION_SHEEP_IDLE);
                        HideEntityEmote(ENTITY_BARN_ANIMAL_SLOT_1 + var_1);
                    }
                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                }
                else
                {
                    var_1 = NEG(-ANIMAL_SLOT_NOT_SELECTED);
                }
                if (var_1 == NEG(-ANIMAL_SLOT_NOT_SELECTED))
                {
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_BARLEY);
                    ShowTalkMessage(gText_FestivalEvent_SheepFestival_Invitation_BarleyRespondsToDeclinedEntry);
                    CloseTalkWindow();
                }
            }
            else
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                SetTalkNameplateCharacter(ENTITY_BARLEY);
                ShowTalkMessage(gText_FestivalEvent_SheepFestival_Invitation_NoEligibleAdultSheep);
                CloseTalkWindow();
            }
        }
    }
    if (var_1 == NEG(-ANIMAL_SLOT_NOT_SELECTED))
    {
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
        SetEntityFacing(ENTITY_BARLEY, FACING_RIGHT);
        MoveEntityXTo(ENTITY_BARLEY, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARLEY);
        SetEntityFacing(ENTITY_BARLEY, FACING_UP);
        MoveEntityYTo(ENTITY_BARLEY, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARLEY);
        MoveEntityOffMap(ENTITY_BARLEY);
        VarSet(VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
        VarSet(VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_COMPLETED);
        return;
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
        SetTalkNameplateCharacter(ENTITY_BARLEY);
        ShowTalkMessage(gText_FestivalEvent_SheepFestival_Invitation_BarleyTakesSelectedSheepForEntry);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
        SetEntityFacing(ENTITY_BARLEY, FACING_RIGHT);
        MoveEntityXTo(ENTITY_BARLEY, X(330), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARLEY);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
        SetEntityFacing(ENTITY_BARLEY, FACING_LEFT);
        SetEntityAnimation(ENTITY_BARN_ANIMAL_SLOT_1 + var_1, ANIMATION_SHEEP_WALK);
        SetEntityFacing(ENTITY_BARN_ANIMAL_SLOT_1 + var_1, FACING_RIGHT);
        MoveEntityXTo(ENTITY_BARN_ANIMAL_SLOT_1 + var_1, X(305), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARN_ANIMAL_SLOT_1 + var_1);
        SetEntityAnimation(ENTITY_BARN_ANIMAL_SLOT_1 + var_1, ANIMATION_SHEEP_IDLE);
        WaitFrames(30);
        SetEntityFacing(ENTITY_BARN_ANIMAL_SLOT_1 + var_1, FACING_UP);
        SetEntityFacing(ENTITY_BARLEY, FACING_UP);
        SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
        MoveEntityYTo(ENTITY_BARLEY, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        SetEntityAnimation(ENTITY_BARN_ANIMAL_SLOT_1 + var_1, ANIMATION_SHEEP_WALK);
        MoveEntityYTo(ENTITY_BARN_ANIMAL_SLOT_1 + var_1, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_BARLEY);
        WaitForEntityMovement(ENTITY_BARN_ANIMAL_SLOT_1 + var_1);
        MoveEntityOffMap(ENTITY_BARLEY);
        MoveEntityOffMap(ENTITY_BARN_ANIMAL_SLOT_1 + var_1);
        SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
        VarSet(VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_SELECTED);
        SetContestAnimal(ANIMAL_KIND_SHEEP, var_1);
        VarSet(VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_COMPLETED);
    }
}
