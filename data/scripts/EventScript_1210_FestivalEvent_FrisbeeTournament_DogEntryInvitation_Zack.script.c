#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1210_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack.h"

void EventScript_1210_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack(void)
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
    SetEntityPosition(ENTITY_ZACK, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (VarGet(VAR_DOG_GROWTH_STAGE) == ANIMAL_PET_GROWTH_STAGE_YOUNG)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
        SetTalkNameplateCharacter(ENTITY_ZACK);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack_PuppyFestivalAnnouncement);
#elif defined(REGION_US)
        ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack_SharedPuppyAnnouncementOrAdultDogEntryInvitation);
#endif
        SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
        ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack_PuppyIneligibleExplanation);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_ZACK, FACING_RIGHT);
        SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_WALK);
        MoveEntityXTo(ENTITY_ZACK, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_ZACK);
        SetEntityFacing(ENTITY_ZACK, FACING_UP);
        MoveEntityYTo(ENTITY_ZACK, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_ZACK);
        MoveEntityOffMap(ENTITY_ZACK);
        VarSet(VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
        VarSet(VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_COMPLETED);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
        SetTalkNameplateCharacter(ENTITY_ZACK);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack_AdultDogEntryInvitation);
#elif defined(REGION_US)
        ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack_SharedPuppyAnnouncementOrAdultDogEntryInvitation);
#endif
        CloseTalkWindow();
        OpenTalkWindow();
        var_0 = Show2TalkChoices(gText_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack_ChoiceEnterDog, gText_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack_ChoiceDecline);
        switch (var_0)
        {
            case CHOICE_OPTION_1:
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                if (IsPlayerHoldingNothing() == TRUE)
                {
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                }
                else
                {
                    if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_DOG)
                    {
                        UsePlayerHeldItem();
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    }
                }
                MoveEntityOffMap(ENTITY_FARM_DOG);
                VarSet(VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_SELECTED);
                SetContestAnimal(ANIMAL_KIND_DOG, ANIMAL_SLOT_1);
                SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(212), Y(145), FACING_UP);
                SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ENTITY_AUX_RENDER_SMALL_ANIMAL);
                SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_FARM_DOG_IDLE);
                HideEntityEmote(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_ZACK_HAPPY);
                SetTalkNameplateCharacter(ENTITY_ZACK);
                ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack_ZackTakesEnteredDog);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_ZACK, FACING_RIGHT);
                SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_WALK);
                MoveEntityXTo(ENTITY_ZACK, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                WaitForEntityMovement(ENTITY_ZACK);
                SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
                SetEntityFacing(ENTITY_ZACK, FACING_LEFT);
                SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_RIGHT);
                SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_FARM_DOG_WALK);
                MoveEntityXTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(305), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
                SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_FARM_DOG_IDLE);
                WaitFrames(30);
                SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_UP);
                SetEntityFacing(ENTITY_ZACK, FACING_UP);
                SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_WALK);
                MoveEntityYTo(ENTITY_ZACK, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_FARM_DOG_WALK);
                MoveEntityYTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                WaitForEntityMovement(ENTITY_ZACK);
                WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
                SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
                SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_FARM_DOG_IDLE);
                SetEntityFacing(ENTITY_ZACK, FACING_DOWN);
                SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_UP);
                MoveEntityOffMap(ENTITY_ZACK);
                MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
                VarSet(VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_COMPLETED);
                break;
            case CHOICE_OPTION_2:
                SetTalkPortrait(TALK_PORTRAIT_ZACK_NORMAL);
                SetTalkNameplateCharacter(ENTITY_ZACK);
                ShowTalkMessage(gText_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack_DeclinedEntrySpectatorInvitation);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_ZACK, FACING_RIGHT);
                SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_WALK);
                MoveEntityXTo(ENTITY_ZACK, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                WaitForEntityMovement(ENTITY_ZACK);
                SetEntityFacing(ENTITY_ZACK, FACING_UP);
                MoveEntityYTo(ENTITY_ZACK, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                WaitForEntityMovement(ENTITY_ZACK);
                MoveEntityOffMap(ENTITY_ZACK);
                VarSet(VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
                VarSet(VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_COMPLETED);
                break;
        }
    }
}
