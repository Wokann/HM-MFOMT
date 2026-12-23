#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0726_NPCEvent_DukeAndManna_GrapeHarvestJobOffer.h"

void EventScript_0726_NPCEvent_DukeAndManna_GrapeHarvestJobOffer(void)
{
    int var_0;
    ChangeMap(MAP_AJA_WINERY_1F, X(92), Y(153));
    SetEntityPosition(ENTITY_PLAYER, X(92), Y(153), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_MANNA, X(92), Y(124), FACING_DOWN);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_CanYouHelpOutUntilAbout);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_OfCourse, gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_ChoiceDeclineHarvestWork);
    script_switch_compact (var_0)
    {
        case CHOICE_OPTION_1:
            if (IsPlayerHoldingNothing() == FALSE)
            {
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
                SetTalkNameplateCharacter(ENTITY_MANNA);
                ShowSlowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_YouCantWorkWithSomethingIn);
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                ChangeMap(MAP_NORTH_SIDE_TOWN, X(232), Y(488));
                SetEntityPosition(ENTITY_PLAYER, X(232), Y(488), FACING_DOWN);
                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                return;
            }
            else
            {
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
                SetTalkNameplateCharacter(ENTITY_MANNA);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowSlowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_MannaWorkEncouragement);
#elif defined(REGION_US)
                ShowSlowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_SharedMannaOrDukeWorkEncouragement);
#endif
                CloseTalkWindow();
                VarSet(VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                ChangeMap(MAP_NORTH_SIDE_TOWN, X(348), Y(483));
                if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == TRUE)
                {
                    SetEntityPosition(ENTITY_CLIFF, X(329), Y(474), FACING_RIGHT);
                    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
                }
                SetEntityPosition(ENTITY_PLAYER, X(348), Y(483), FACING_RIGHT);
                if (IsPlayerHoldingNothing() == TRUE)
                {
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                }
                else
                {
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                }
                SetEntityPosition(ENTITY_DUKE, X(371), Y(483), FACING_LEFT);
                SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
                SetTalkNameplateCharacter(ENTITY_DUKE);
                if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE)
                {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_DukeWorkEncouragement);
#elif defined(REGION_US)
                    ShowSlowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_SharedMannaOrDukeWorkEncouragement);
#endif
                    CloseTalkWindow();
                }
                else
                {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_DoAGoodJobYouTwo);
#elif defined(REGION_US)
                    ShowSlowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_DoAGoodJobYouTwo);
#endif
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
                    WaitFrames(60);
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    WaitFrames(30);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                    {
                        ShowTalkHeartIndicator(ENTITY_CLIFF);
                    }
                    ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_DukeWarnsAgainstSlackingOff);
                    CloseTalkWindow();
                    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
                    WaitFrames(30);
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
                    WaitFrames(60);
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                }
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                ChangeMap(MAP_NORTH_SIDE_TOWN, X(232), Y(508));
                SetGameTime(17, 0);
                AddMoney(1000);
                AddNpcFriendship(ENTITY_DUKE, 20);
                AddNpcFriendship(ENTITY_MANNA, 20);
                if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE)
                {
                    SetEntityPosition(ENTITY_PLAYER, X(232), Y(508), FACING_UP);
                    if (IsPlayerHoldingNothing() == TRUE)
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    }
                    else
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                    }
                }
                else
                {
                    SetEntityPosition(ENTITY_PLAYER, X(217), Y(508), FACING_UP);
                    if (IsPlayerHoldingNothing() == TRUE)
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    }
                    else
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                    }
                    SetEntityPosition(ENTITY_CLIFF, X(241), Y(508), FACING_UP);
                    SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
                }
                SetEntityPosition(ENTITY_MANNA, X(217), Y(487), FACING_DOWN);
                SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
                SetEntityPosition(ENTITY_DUKE, X(243), Y(487), FACING_DOWN);
                SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
                SetTalkNameplateCharacter(ENTITY_DUKE);
                ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_ThanksForHelpingOutIveDeposited);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
                SetTalkNameplateCharacter(ENTITY_MANNA);
                ShowSlowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_ThanksForAllYourHelpHere);
                CloseTalkWindow();
                SetPlayerHeldFood(ITEM_FOOD_WINE);
                WaitFrames(60);
                PlaySoundSequence(AUDIO_START, AUDIO_SFX_DRINK);
                ClearPlayerHeldItem();
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_DRINK);
                WaitFrames(72);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                WaitFrames(30);
                SetPlayerHeldFood(ITEM_FOOD_CHEESE_S);
                WaitFrames(60);
                PlaySoundSequence(AUDIO_START, AUDIO_SFX_EAT);
                ClearPlayerHeldItem();
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_EAT);
                WaitFrames(24);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                WaitFrames(30);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
                SetTalkNameplateCharacter(ENTITY_DUKE);
                ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_LookForwardToTastingTheWine);
                CloseTalkWindow();
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
                WaitFrames(60);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                WaitFrames(30);
                if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE)
                {
                    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                    MoveEntityOffMap(ENTITY_DUKE);
                    MoveEntityOffMap(ENTITY_MANNA);
                    ChangeMap(MAP_NORTH_SIDE_TOWN, X(232), Y(508));
                    SetEntityPosition(ENTITY_PLAYER, X(232), Y(508), FACING_DOWN);
                    if (IsPlayerHoldingNothing() == TRUE)
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    }
                    else
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                    }
                }
                else
                {
                    WaitFrames(60);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_DUKE_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_DUKE);
                    ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_CliffWhatDoYouThinkAbout);
                    CloseTalkWindow();
                    ShowEntityEmote(ENTITY_CLIFF, ENTITY_EMOTE_EXCLAMATION, FALSE);
                    WaitFrames(60);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_CliffIsSurprisedByTheJobOffer);
                    CloseTalkWindow();
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_MANNA);
                    ShowSlowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_WithAjaGoneOffToThe);
                    CloseTalkWindow();
                    ShowEntityEmote(ENTITY_CLIFF, ENTITY_EMOTE_EXCLAMATION, FALSE);
                    WaitFrames(60);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_CliffAcceptsThePermanentJob);
                    CloseTalkWindow();
                    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
                    SetEntityFacing(ENTITY_CLIFF, FACING_LEFT);
                    WaitFrames(30);
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                    {
                        ShowTalkHeartIndicator(ENTITY_CLIFF);
                    }
                    ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_ThisIsAllThanksToYou);
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
                    WaitFrames(60);
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    WaitFrames(30);
                    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                    MoveEntityOffMap(ENTITY_DUKE);
                    MoveEntityOffMap(ENTITY_MANNA);
                    MoveEntityOffMap(ENTITY_CLIFF);
                    ChangeMap(MAP_NORTH_SIDE_TOWN, X(217), Y(508));
                    SetEntityPosition(ENTITY_PLAYER, X(217), Y(508), FACING_DOWN);
                    if (IsPlayerHoldingNothing() == TRUE)
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    }
                    else
                    {
                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                    }
                    AddNpcFriendship(ENTITY_CLIFF, 20);
                }
                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                VarSet(VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
            }
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_NORTH_SIDE_TOWN, X(231), Y(484));
            if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == TRUE)
            {
                SetEntityPosition(ENTITY_CLIFF, X(330), Y(472), FACING_RIGHT);
                SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
            }
            SetEntityPosition(ENTITY_PLAYER, X(231), Y(484), FACING_DOWN);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            }
            SetEntityPosition(ENTITY_DUKE, X(316), Y(483), FACING_RIGHT);
            SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            WaitFrames(30);
            SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
            MoveEntityXTo(ENTITY_PLAYER, X(262), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityFacing(ENTITY_DUKE, FACING_LEFT);
            if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == TRUE)
            {
                SetEntityFacing(ENTITY_CLIFF, FACING_LEFT);
            }
            WaitFrames(30);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            WaitFrames(30);
            if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE)
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
                SetTalkNameplateCharacter(ENTITY_DUKE);
                ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_ImGladToHaveYouWith);
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_CliffReturnsToWork);
                CloseTalkWindow();
                PlacePlayerAtFarmhouseBed();
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                SetGameTime(17, 0);
                AddNpcFriendship(ENTITY_DUKE, NEG(10));
                AddNpcFriendship(ENTITY_MANNA, NEG(10));
                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            }
            else
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_DUKE_NORMAL);
                SetTalkNameplateCharacter(ENTITY_DUKE);
                ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_ThanksForThinkingOfInvitingCliff);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                SetTalkNameplateCharacter(ENTITY_CLIFF);
                if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                {
                    ShowTalkHeartIndicator(ENTITY_CLIFF);
                }
                ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_DukeSendsEveryoneBackToWork);
                CloseTalkWindow();
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                ShowTalkMessage(gText_NPCEvent_DukeAndManna_GrapeHarvestJobOffer_InspiredByCliffsThrivingAtWinery);
                CloseTalkWindow();
                PlacePlayerAtFarmhouseBed();
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                SetGameTime(17, 0);
                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            }
            break;
        script_dead_jump:
            VarSet(VAR_CLIFF_WINERY_EMPLOYMENT_STATUS, CLIFF_WINERY_PERMANENT_EMPLOYEE);
    }
    MarkNpcSpokenTo(ENTITY_MANNA);
    MarkNpcSpokenTo(ENTITY_DUKE);
    if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == TRUE)
    {
        MarkNpcSpokenTo(ENTITY_CLIFF);
    }
}
