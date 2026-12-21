#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0704_NPCEvent_RickAndPopuri_RushToSickLillia.h"

void EventScript_0704_NPCEvent_RickAndPopuri_RushToSickLillia(void)
{
    EnableScriptedNpcControl();
    ChangeMap(MAP_POULTRY_FARM_HOUSE_1F, X(192), Y(80));
    MoveEntityOffMap(ENTITY_POPURI);
    MoveEntityOffMap(ENTITY_RICK);
    SetEntityPosition(ENTITY_PLAYER, X(192), Y(80), FACING_RIGHT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_LILLIA, X(216), Y(80), FACING_LEFT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_RickAndPopuri_RushToSickLillia_LilliaClosesStoreDueToIllness);
    CloseTalkWindow();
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
    WaitFrames(60);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_RickAndPopuri_RushToSickLillia_LilliaSaysChildrenRushedAway);
    CloseTalkWindow();
    SetEntityPosition(ENTITY_RICK, X(120), Y(224), FACING_UP);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
    MoveEntityYTo(ENTITY_RICK, Y(152), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
    MoveEntityXTo(ENTITY_RICK, X(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityFacing(ENTITY_RICK, FACING_UP);
    MoveEntityYTo(ENTITY_RICK, Y(98), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    MoveEntityXTo(ENTITY_RICK, X(216), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityFacing(ENTITY_RICK, FACING_UP);
    SetEntityFacing(ENTITY_LILLIA, FACING_DOWN);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_RickAndPopuri_RushToSickLillia_RickArrivesBreathless);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_RickAndPopuri_RushToSickLillia_LilliaAsksWhereRickRan);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_RickAndPopuri_RushToSickLillia_RickExplainsBuyingMedicineAtClinic);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_LILLIA, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_RickAndPopuri_RushToSickLillia_LilliaThanksRickForThoughtfulness);
    CloseTalkWindow();
    SetEntityPosition(ENTITY_POPURI, X(120), Y(224), FACING_UP);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
    MoveEntityYTo(ENTITY_POPURI, Y(152), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_POPURI);
    SetEntityFacing(ENTITY_POPURI, FACING_RIGHT);
    MoveEntityXTo(ENTITY_POPURI, X(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_POPURI);
    SetEntityFacing(ENTITY_POPURI, FACING_UP);
    MoveEntityYTo(ENTITY_POPURI, Y(98), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_POPURI);
    SetEntityFacing(ENTITY_POPURI, FACING_RIGHT);
    SetEntityFacing(ENTITY_RICK, FACING_LEFT);
    MoveEntityXTo(ENTITY_POPURI, X(208), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_POPURI);
    MoveEntityXTo(ENTITY_POPURI, X(212), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityXTo(ENTITY_RICK, X(226), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_POPURI);
    SetEntityFacing(ENTITY_POPURI, FACING_UP);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_RickAndPopuri_RushToSickLillia_PopuriArrivesWithMedicine);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_RickAndPopuri_RushToSickLillia_RickRealizesPopuriAlsoWentForMedicine);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_POPURI, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_RickAndPopuri_RushToSickLillia_PopuriNotesTheyBothBoughtMedicine);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_POPURI, FACING_UP);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_NPCEvent_RickAndPopuri_RushToSickLillia_LilliaThanksChildrenForConcern);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_RickAndPopuri_RushToSickLillia_PopuriUrgesLilliaToRest);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_LILLIA);
    VarSet(VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    VarSet(VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_STATE, TRUE);
    EnableScriptedNpcControl();
    SetEntityEventScript(ENTITY_POPURI, EventScript_0706_NPCEvent_Rick_WorriesAboutLilliasHealth_FollowupPopuriDialogue);
    SetEntityEventScript(ENTITY_RICK, EventScript_0705_NPCEvent_Rick_WorriesAboutLilliasHealth);
    SetEntityEventScript(ENTITY_LILLIA, EventScript_0707_NPCEvent_Rick_WorriesAboutLilliasHealth_FollowupLilliaDialogue);
    return;
}
