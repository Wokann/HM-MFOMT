#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1226_FestivalEvent_ChickenFestival_EntryInvitation.h"

void EventScript_1226_FestivalEvent_ChickenFestival_EntryInvitation(void)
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
    SetEntityPosition(ENTITY_RICK, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    var_1 = NEG(1);
    var_0 = 2;
    var_5 = 0;
    var_2 = 0;
    var_3 = 0;
    for (var_4 = ANIMAL_CHICKEN_SLOT_1; var_4 < 8; var_4++)
    {
        if (DoesAnimalExist(ANIMAL_KIND_CHICKEN, var_4))
        {
            var_5++;
            if (GetAnimalGrowthStage(ANIMAL_KIND_CHICKEN, var_4) == ANIMAL_CHICKEN_GROWTH_STAGE_ADULT)
            {
                if (IsAnimalSick(ANIMAL_KIND_CHICKEN, var_4) == FALSE)
                {
                    var_3++;
                }
            }
            else
            {
                var_2++;
            }
        }
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_RICK);
    }
    if (var_5 == 0)
    {
        if (VarGet(VAR_RICK_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
        {
            ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_NoChickensUnmarriedPlayer);
        }
        else
        {
            ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_NoChickensMarriedToRick);
        }
    }
    else
    {
        if (var_2 >= var_5)
        {
            if (VarGet(VAR_RICK_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
            {
#if defined(REGION_JP)
                ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_OnlyBabyChicksUnmarriedPlayer);
#elif defined(REGION_US)
                ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_OnlyBabyChicksAnyMarriageState);
#endif
            }
            else
            {
#if defined(REGION_JP)
                ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_OnlyBabyChicksMarriedToRick);
#elif defined(REGION_US)
                ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_OnlyBabyChicksAnyMarriageState);
#endif
            }
        }
        else
        {
            if (var_3 > 0)
            {
                if (VarGet(VAR_RICK_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
#if defined(REGION_JP)
                    ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_HealthyAdultChickenEntryPromptUnmarriedPlayer);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_HealthyAdultChickenEntryPromptAnyMarriageState);
#endif
                }
                else
                {
#if defined(REGION_JP)
                    ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_HealthyAdultChickenEntryPromptMarriedToRick);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_HealthyAdultChickenEntryPromptAnyMarriageState);
#endif
                }
                CloseTalkWindow();
                OpenTalkWindow();
                var_0 = Show2TalkChoices(gText_FestivalEvent_ChickenFestival_EntryInvitation_ChoiceEnterChicken, gText_FestivalEvent_ChickenFestival_EntryInvitation_NoThanks);
                CloseTalkWindow();
                if (var_0 == CHOICE_OPTION_1)
                {
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_RICK);
                    if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                    {
                        ShowTalkHeartIndicator(ENTITY_RICK);
                    }
                    ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_WillYouSelectWhichChickenYou);
                    CloseTalkWindow();
                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                    var_1 = SelectFestivalAnimal(FESTIVAL_ANIMAL_CHICKEN);
                    SetEntityPosition(ENTITY_RICK, X(228), Y(145), FACING_UP);
                    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
                    if (IsPlayerHoldingNothing() == TRUE)
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    }
                    else
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                    }
                    if (var_1 != NEG(-ANIMAL_CHICKEN_SLOT_NONE))
                    {
                        SetTextVariableToAnimalName(TEXT_VARIABLE_1, ANIMAL_KIND_CHICKEN, var_1);
                        if (!IsPlayerHoldingNothing() && GetPlayerHeldItemKind() == HELD_ITEM_KIND_CHICKEN && GetPlayerHeldChickenSlot() == var_1)
                        {
                            UsePlayerHeldItem();
                        }
                        MoveEntityOffMap(ENTITY_ANIMAL_CHICKEN_SLOT_1 + var_1);
                        VarSet(VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_SELECTED);
                        SetContestAnimal(ANIMAL_KIND_CHICKEN, var_1);
                        SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(212), Y(145), FACING_UP);
                        SetEntityAuxRenderProfile(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ENTITY_AUX_RENDER_SMALL_ANIMAL);
                        SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
                        HideEntityEmote(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
                    }
                    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                }
                if (var_1 == NEG(-ANIMAL_CHICKEN_SLOT_NONE))
                {
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_RICK);
                }
            }
            else
            {
                if (VarGet(VAR_RICK_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
                    ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_ChickenFestivalInvitationWithoutEligibleChickenUsingPlayerName);
                }
                else
                {
#if defined(REGION_JP)
                    ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_ChickenFestivalInvitationWithoutEligibleChickenUsingNickname);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_ChickenFestivalInvitationWithoutEligibleChickenUsingPlayerName);
#endif
                }
            }
        }
    }
    if (var_1 == NEG(-ANIMAL_CHICKEN_SLOT_NONE))
    {
        ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_ThomasInvitesPlayerToCheerWithoutAnEligibleChicken);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
        SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
        MoveEntityXTo(ENTITY_RICK, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_RICK);
        SetEntityFacing(ENTITY_RICK, FACING_UP);
        MoveEntityYTo(ENTITY_RICK, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_RICK);
        MoveEntityOffMap(ENTITY_RICK);
        VarSet(VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
        VarSet(VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_COMPLETED);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
        SetTalkNameplateCharacter(ENTITY_RICK);
        if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
        {
            ShowTalkHeartIndicator(ENTITY_RICK);
        }
        ShowTalkMessage(gText_FestivalEvent_ChickenFestival_EntryInvitation_ThomasAcceptsTheSelectedChicken);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
        SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
        MoveEntityXTo(ENTITY_RICK, X(325), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_RICK);
        SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
        SetEntityFacing(ENTITY_RICK, FACING_LEFT);
        SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
        SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_RIGHT);
        MoveEntityXTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(305), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
        SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
        WaitFrames(30);
        SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_UP);
        SetEntityFacing(ENTITY_RICK, FACING_UP);
        SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
        MoveEntityYTo(ENTITY_RICK, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
        MoveEntityYTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_RICK);
        WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
        MoveEntityOffMap(ENTITY_RICK);
        MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
        SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
        VarSet(VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_COMPLETED);
    }
}
