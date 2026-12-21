#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1283_FestivalEvent_MusicFestival_Invitation_Carter.h"

void EventScript_1283_FestivalEvent_MusicFestival_Invitation_Carter(void)
{
    int var_0;
    ChangeMap(MAP_FARM, X(228), Y(120));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_AUTUMN);
    SetEntityPosition(ENTITY_PLAYER, X(228), Y(120), FACING_DOWN);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_CARTER, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_FestivalEvent_MusicFestival_Invitation_Carter_WereHavingTheMusicFestivalTomorrow);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_FestivalEvent_MusicFestival_Invitation_Carter_IdLoveTo, gText_FestivalEvent_MusicFestival_Invitation_Carter_ChoiceDeclineBecauseBusy);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_FestivalEvent_MusicFestival_Invitation_Carter_InThatCaseYouCanPlay);
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_FestivalEvent_MusicFestival_Invitation_Carter_DontBeLateTomorrow);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
            SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_WALK);
            MoveEntityXTo(ENTITY_CARTER, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CARTER);
            SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
            SetEntityFacing(ENTITY_CARTER, FACING_UP);
            SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_WALK);
            SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
            MoveEntityYTo(ENTITY_CARTER, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CARTER);
            SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
            MoveEntityOffMap(ENTITY_CARTER);
            MarkNpcSpokenTo(ENTITY_CARTER);
            VarSet(VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED, TRUE);
            VarSet(VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_COMPLETED);
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_FestivalEvent_MusicFestival_Invitation_Carter_YoullBeAbleToHearKarens);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_CARTER, FACING_RIGHT);
            SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_WALK);
            MoveEntityXTo(ENTITY_CARTER, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CARTER);
            SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
            SetEntityFacing(ENTITY_CARTER, FACING_UP);
            SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_WALK);
            SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
            MoveEntityYTo(ENTITY_CARTER, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CARTER);
            SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
            MoveEntityOffMap(ENTITY_CARTER);
            MarkNpcSpokenTo(ENTITY_CARTER);
            VarSet(VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED, FALSE);
            VarSet(VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_COMPLETED);
            break;
    }
}
