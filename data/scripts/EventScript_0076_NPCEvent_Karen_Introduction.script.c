#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0076_NPCEvent_Karen_Introduction.h"

void EventScript_0076_NPCEvent_Karen_Introduction(void)
{
    int var_0;
    ChangeMap(MAP_SUPERMARKET, X(145), Y(275));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(145), Y(274), FACING_UP);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityPosition(ENTITY_KAREN, X(145), Y(227), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_SASHA, X(175), Y(115), FACING_DOWN);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityPosition(ENTITY_JEFF, X(226), Y(115), FACING_DOWN);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_Karen_Introduction_Welcome);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_KAREN, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    if (HasMetNpc(ENTITY_KAREN) == FALSE)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
        SetTalkNameplateCharacter(ENTITY_KAREN);
        ShowTalkMessage(gText_NPCEvent_Karen_Introduction_IveNeverSeenYouAroundHere);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
        SetTalkNameplateCharacter(ENTITY_KAREN);
        ShowTalkMessage(gText_NPCEvent_Karen_Introduction_SoYoureTheNewGirlAt);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
        SetTalkNameplateCharacter(ENTITY_KAREN);
        ShowTalkMessage(gText_NPCEvent_Karen_Introduction_HiTherePlayerDidYouCome);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
        SetTalkNameplateCharacter(ENTITY_KAREN);
        ShowTalkMessage(gText_NPCEvent_Karen_Introduction_KarenInvitesPlayerToBrowseTheStore);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_Karen_Introduction_IfYouJustStartedThenYou);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Karen_Introduction_HelpMe, gText_NPCEvent_Karen_Introduction_ChoiceAgreeToHelpKaren);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            AddNpcFriendship(ENTITY_KAREN, 20);
            AddNpcFriendship(ENTITY_JEFF, 20);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_NPCEvent_Karen_Introduction_JustWaitOneSecond);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
            MoveEntityXTo(ENTITY_KAREN, X(184), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            PanCameraTo(X(155), Y(136), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
            WaitForEntityMovement(ENTITY_KAREN);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
            SetEntityFacing(ENTITY_KAREN, FACING_UP);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
            MoveEntityYTo(ENTITY_KAREN, Y(152), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_KAREN);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
            WaitForCameraMovement();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_NPCEvent_Karen_Introduction_DadCanWeGiveHerOne);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_JEFF, ENTITY_EMOTE_EXCLAMATION, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
            SetTalkNameplateCharacter(ENTITY_JEFF);
            ShowTalkMessage(gText_NPCEvent_Karen_Introduction_OhComeOn);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_KAREN, ENTITY_EMOTE_ANGRY, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_ANGRY);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_NPCEvent_Karen_Introduction_WhateverHappenedToKindnessToStrangers);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_SASHA, FACING_RIGHT);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
            SetTalkNameplateCharacter(ENTITY_SASHA);
            ShowTalkMessage(gText_NPCEvent_Karen_Introduction_WhyDontYouShowHerSome);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_JEFF_AFRAID);
            SetTalkNameplateCharacter(ENTITY_JEFF);
            ShowTalkMessage(gText_NPCEvent_Karen_Introduction_OK);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_KAREN, ENTITY_EMOTE_HAPPY, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_NPCEvent_Karen_Introduction_KarenThanksJeff);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
            SetTalkNameplateCharacter(ENTITY_SASHA);
            ShowTalkMessage(gText_NPCEvent_Karen_Introduction_IKnewThereWasAReason);
            CloseTalkWindow();
            PanCameraTo(X(145), Y(274), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
            SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
            MoveEntityYTo(ENTITY_KAREN, Y(258), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_KAREN);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
            SetEntityFacing(ENTITY_KAREN, FACING_LEFT);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
            MoveEntityXTo(ENTITY_KAREN, X(145), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_KAREN);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
            SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
            WaitForCameraMovement();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_NPCEvent_Karen_Introduction_HereYouAreThisIsOn);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_GESTURE);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RAISE_ARMS);
            ShowPlayerHoldingTool(ITEM_TOOL_SEEDS_GRASS);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            if (GetFirstFreeRucksackToolSlot() != NEG(-RUCKSACK_SLOT_NOT_FOUND))
            {
                AddToolToRucksack(ITEM_TOOL_SEEDS_GRASS, 1);
            }
            else
            {
                SetPlayerHeldTool(ITEM_TOOL_SEEDS_GRASS, 1);
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_NPCEvent_Karen_Introduction_ItTakesALotOfWork);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityFacing(ENTITY_SASHA, FACING_DOWN);
            EnableScriptedNpcControl();
            MarkNpcSpokenTo(ENTITY_KAREN);
            MarkNpcSpokenTo(ENTITY_JEFF);
            MarkNpcSpokenTo(ENTITY_SASHA);
            SetEntityEventScript(ENTITY_KAREN, EventScript_0078_NPCEvent_Karen_Introduction_FollowupKarenDialogue);
            SetEntityEventScript(ENTITY_SASHA, EventScript_0079_NPCEvent_Karen_Introduction_FollowupSashaDialogue);
            SetEntityEventScript(ENTITY_JEFF, EventScript_0077_NPCEvent_Karen_Introduction_FollowupJeffDialogue);
            VarSet(VAR_KAREN_INTRODUCTION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
            break;
        case CHOICE_OPTION_2:
            AddNpcFriendship(ENTITY_JEFF, 20);
            AddNpcFriendship(ENTITY_SASHA, 20);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAREN);
            ShowTalkMessage(gText_NPCEvent_Karen_Introduction_JustLetMeKnowIfYou);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            EnableScriptedNpcControl();
            MarkNpcSpokenTo(ENTITY_KAREN);
            MarkNpcSpokenTo(ENTITY_JEFF);
            MarkNpcSpokenTo(ENTITY_SASHA);
            SetEntityEventScript(ENTITY_KAREN, EventScript_0078_NPCEvent_Karen_Introduction_FollowupKarenDialogue);
            SetEntityEventScript(ENTITY_SASHA, EventScript_0079_NPCEvent_Karen_Introduction_FollowupSashaDialogue);
            SetEntityEventScript(ENTITY_JEFF, EventScript_0077_NPCEvent_Karen_Introduction_FollowupJeffDialogue);
            VarSet(VAR_KAREN_INTRODUCTION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
            break;
    }
}
