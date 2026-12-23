#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1325_FestivalEvent_FallHorseRace_Invitation.h"

void EventScript_1325_FestivalEvent_FallHorseRace_Invitation(void)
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
    if (VarGet(VAR_HORSE_PRESENT) == FALSE)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_FestivalEvent_FallHorseRace_Invitation_NoHorseAvailable);
        CloseTalkWindow();
        PrepareHorseRaceEntries(FESTIVAL_HORSE_RACE_ENTRIES_NPC_ONLY);
    }
    else
    {
        if (VarGet(VAR_HORSE_GROWTH_STAGE) == ANIMAL_PET_GROWTH_STAGE_YOUNG)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowTalkMessage(gText_FestivalEvent_FallHorseRace_Invitation_HorseTooYoung);
            CloseTalkWindow();
            PrepareHorseRaceEntries(FESTIVAL_HORSE_RACE_ENTRIES_NPC_ONLY);
        }
        else
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
            SetTalkNameplateCharacter(ENTITY_THOMAS);
            ShowTalkMessage(gText_FestivalEvent_FallHorseRace_Invitation_EligibleAdultHorseInvitation);
            CloseTalkWindow();
            OpenTalkWindow();
            var_0 = Show2TalkChoices(gText_FestivalEvent_FallHorseRace_Invitation_AcceptEntryChoice, gText_FestivalEvent_FallHorseRace_Invitation_DeclineEntryChoice);
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    CloseTalkWindow();
                    PrepareHorseRaceEntries(FESTIVAL_HORSE_RACE_ENTRIES_INCLUDE_PLAYER_HORSE);
                    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                    SetEntityPosition(ENTITY_THOMAS, X(242), Y(145), FACING_UP);
                    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
                    SetEntityPosition(ENTITY_FARM_HORSE, X(212), Y(145), FACING_UP);
                    SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_IDLE);
                    HideEntityEmote(ENTITY_FARM_HORSE);
                    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_THOMAS);
                    ShowTalkMessage(gText_FestivalEvent_FallHorseRace_Invitation_ThomasTakesHorseForEntry);
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_WALK);
                    SetEntityFacing(ENTITY_THOMAS, FACING_RIGHT);
                    MoveEntityXTo(ENTITY_THOMAS, X(330), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_THOMAS);
                    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
                    SetEntityFacing(ENTITY_THOMAS, FACING_LEFT);
                    SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_WALK);
                    SetEntityFacing(ENTITY_FARM_HORSE, FACING_RIGHT);
                    MoveEntityXTo(ENTITY_FARM_HORSE, X(305), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_FARM_HORSE);
                    SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_IDLE);
                    WaitFrames(30);
                    SetEntityFacing(ENTITY_FARM_HORSE, FACING_UP);
                    SetEntityFacing(ENTITY_THOMAS, FACING_UP);
                    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_WALK);
                    MoveEntityYTo(ENTITY_THOMAS, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_WALK);
                    MoveEntityYTo(ENTITY_FARM_HORSE, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_THOMAS);
                    WaitForEntityMovement(ENTITY_FARM_HORSE);
                    MoveEntityOffMap(ENTITY_THOMAS);
                    MoveEntityOffMap(ENTITY_FARM_HORSE);
                    VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_SELECTED);
                    SetContestAnimal(ANIMAL_KIND_HORSE, ANIMAL_SLOT_1);
                    VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_COMPLETED);
                    return;
                case CHOICE_OPTION_2:
                    PrepareHorseRaceEntries(FESTIVAL_HORSE_RACE_ENTRIES_NPC_ONLY);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_THOMAS);
                    ShowTalkMessage(gText_FestivalEvent_FallHorseRace_Invitation_ThomasEncouragesAttendanceAfterDecline);
                    CloseTalkWindow();
                    break;
            }
        }
    }
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_WALK);
    SetEntityFacing(ENTITY_THOMAS, FACING_RIGHT);
    MoveEntityXTo(ENTITY_THOMAS, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_THOMAS);
    SetEntityFacing(ENTITY_THOMAS, FACING_UP);
    MoveEntityYTo(ENTITY_THOMAS, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_THOMAS);
    MoveEntityOffMap(ENTITY_THOMAS);
    VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
    VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_COMPLETED);
}
