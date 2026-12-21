#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0740_NPCEvent_Anna_CookingLessonsInvitationChoice.h"

void EventScript_0740_NPCEvent_Anna_CookingLessonsInvitationChoice(void)
{
    int var_0;
    EnableScriptedNpcControl();
    ChangeMap(MAP_BASIL_HOUSE_1F, X(120), Y(208));
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_ANNA, X(112), Y(96), FACING_DOWN);
    SetEntityAnimation(ENTITY_ANNA, ANIMATION_ANNA_IDLE);
    SetEntityPosition(ENTITY_MANNA, X(88), Y(120), FACING_RIGHT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(120), Y(120), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_MannaAsksAboutRecipeStep);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_AnnaExplainsRecipeStep);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_MannaReactsToRecipeTip);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(152), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    ShowEntityEmote(ENTITY_ANNA, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_AnnaWelcomesPlayer);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_MANNA, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_MannaGreetsPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_MannaExplainsCookingLesson);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_AnnaRespondsToMannasPraise);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_MannaInvitesPlayerToLearnCooking);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_ChoiceAskAnnaForLessons, gText_NPCEvent_Anna_CookingLessonsInvitationChoice_ChoiceDeclineBecauseBusy);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_AnnaAcceptsPlayerAsStudent);
            SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_AnnaTeachesCakeRecipe);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_MANNA, FACING_UP);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_MannaAsksForMoreLessons);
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
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_AnnaProposesRecurringCookingLessons);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_MannaIsExcitedAboutTheLessons);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_AnnaAgreesToContinueLessons);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_MANNA, FACING_DOWN);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_MannaConfirmsPlayerWillAttend);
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
            AddNpcFriendship(ENTITY_ANNA, 20);
            AddNpcFriendship(ENTITY_MANNA, 20);
            VarSet(VAR_ANNA_COOKING_LESSONS_ACCEPTED, TRUE);
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_ANGRY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_MannaCriticizesPlayerForDeclining);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_AnnaDefendsPlayersBusySchedule);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_MANNA, FACING_UP);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_MannaRequestsCakeRecipe);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_ANNA);
            ShowTalkMessage(gText_NPCEvent_Anna_CookingLessonsInvitationChoice_AnnaBeginsCakeRecipeDiscussion);
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_ANNA, NEG(10));
            AddNpcFriendship(ENTITY_MANNA, NEG(10));
            break;
    }
    MarkNpcSpokenTo(ENTITY_ANNA);
    MarkNpcSpokenTo(ENTITY_MANNA);
    DisableScriptedNpcControl();
    VarSet(VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_NORTH_SIDE_TOWN, X(200), Y(168));
    SetEntityPosition(ENTITY_PLAYER, X(200), Y(168), FACING_DOWN);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    SetGameTime(13, 0);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    DisableScriptedNpcControl();
    return;
}
