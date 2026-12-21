#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0745_NPCEvent_Mary_GathersGrassForBasilsResearchChoice.h"

void EventScript_0745_NPCEvent_Mary_GathersGrassForBasilsResearchChoice(void)
{
    int var_0;
    EnableScriptedNpcControl();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_MARY, X(648), Y(128), FACING_LEFT);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(668), Y(128), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    ShowEntityEmote(ENTITY_MARY, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_NPCEvent_Mary_GathersGrassForBasilsResearchChoice_MarySearchesForResearchGrass);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(128), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    MoveEntityXTo(ENTITY_PLAYER, X(668), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    ShowEntityEmote(ENTITY_MARY, ENTITY_EMOTE_EXCLAMATION, FALSE);
    SetEntityFacing(ENTITY_MARY, FACING_RIGHT);
    MoveEntityXTo(ENTITY_MARY, X(644), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_NPCEvent_Mary_GathersGrassForBasilsResearchChoice_MaryGreetsPlayer);
    SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Mary_GathersGrassForBasilsResearchChoice_MaryAsksAboutPlayersMarriedLife);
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
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_NPCEvent_Mary_GathersGrassForBasilsResearchChoice_MaryExplainsResearchGrassErrand);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Mary_GathersGrassForBasilsResearchChoice_ChoicePraiseHerHelp, gText_NPCEvent_Mary_GathersGrassForBasilsResearchChoice_ChoiceRespondNeutrally);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
            SetTalkNameplateCharacter(ENTITY_MARY);
            ShowTalkMessage(gText_NPCEvent_Mary_GathersGrassForBasilsResearchChoice_MaryExplainsSheEnjoysHelpingBasil);
            SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
            ShowTalkMessage(gText_NPCEvent_Mary_GathersGrassForBasilsResearchChoice_MaryEndsConversationAndReturnsHome);
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_MARY, 20);
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_MARY_SURPRISED);
            SetTalkNameplateCharacter(ENTITY_MARY);
            ShowTalkMessage(gText_NPCEvent_Mary_GathersGrassForBasilsResearchChoice_MaryDefendsHelpingBasilsResearch);
            SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
            ShowTalkMessage(gText_NPCEvent_Mary_GathersGrassForBasilsResearchChoice_MaryEndsConversationAndReturnsHome);
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_MARY, NEG(10));
            break;
    }
    SetEntityFacing(ENTITY_MARY, FACING_LEFT);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_WALK);
    MoveEntityXTo(ENTITY_MARY, X(464), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_MARY);
    MoveEntityOffMap(ENTITY_MARY);
    MarkNpcSpokenTo(ENTITY_MARY);
    DisableScriptedNpcControl();
    VarSet(VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
