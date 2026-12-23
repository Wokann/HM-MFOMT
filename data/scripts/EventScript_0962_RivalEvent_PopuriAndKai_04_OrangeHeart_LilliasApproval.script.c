#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0962_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval.h"

void EventScript_0962_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval(void)
{
    ChangeMap(MAP_POULTRY_FARM_HOUSE_1F, X(120), Y(95));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_RIVAL_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_POPURI, X(200), Y(128), FACING_UP);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    SetEntityPosition(ENTITY_KAI, X(176), Y(128), FACING_UP);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    SetEntityPosition(ENTITY_RICK, X(200), Y(96), FACING_DOWN);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    SetEntityPosition(ENTITY_LILLIA, X(176), Y(96), FACING_DOWN);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    if (GetEntityMapId(ENTITY_SASHA) == MAP_POULTRY_FARM_HOUSE_1F)
    {
        SetEntityPosition(ENTITY_SASHA, X(64), Y(84), FACING_UP);
        SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_KaiSaysPopuriWantsToMoveToAnotherTownWithHim);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_EXCLAMATION, FALSE);
    ShowEntityEmote(ENTITY_LILLIA, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_RickAsksWhetherPopuriReallyPlansToLeave);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_PopuriConfirmsShePlansToLeave);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_LilliaWondersWhatToDoAboutPopurisPlan);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_KaiSaysHeTriedToConvincePopuriToStay);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_RickAccusesKaiOfEncouragingPopuriToLeave);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_POPURI, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_ANGRY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_PopuriSaysLeavingWasHerOwnIdea);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_RickRefusesToLetPopuriLeave);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_ANGRY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_PopuriInsistsSheWillLeaveDespiteRicksObjection);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_LILLIA, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_LilliaAllowsPopuriToLeave);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_EXCLAMATION, FALSE);
    ShowEntityEmote(ENTITY_POPURI, ENTITY_EMOTE_EXCLAMATION, FALSE);
    ShowEntityEmote(ENTITY_KAI, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_RICK, FACING_LEFT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_RickChallengesLilliasDecision);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_PopuriCelebratesLilliasPermission);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_LILLIA, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_LilliaExplainsSheWillNotStopTheirDecision);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_LILLIA, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_LilliaRequiresKaiToMakePopuriHappy);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_KAI, ENTITY_EMOTE_AFRAID, FALSE);
    ShowEntityEmote(ENTITY_POPURI, ENTITY_EMOTE_HEART, FALSE);
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_POPURI);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_PopuriReactsToLilliasMarriageCondition);
#elif defined(REGION_US)
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_PopuriOrRickReactsToLilliasMarriageCondition);
#endif
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_KaiIsSurprisedByLilliasMarriageCondition);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_RICK);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_RickReactsToLilliasMarriageCondition);
#elif defined(REGION_US)
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_PopuriOrRickReactsToLilliasMarriageCondition);
#endif
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_LilliaTellsKaiToConsiderHerCondition);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_KAI, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_KaiLeavesToConsiderLilliasCondition);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_KAI, FACING_DOWN);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WALK);
    MoveEntityYTo(ENTITY_KAI, Y(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAI);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    SetEntityFacing(ENTITY_KAI, FACING_LEFT);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WALK);
    MoveEntityXTo(ENTITY_KAI, X(120), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAI);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    SetEntityFacing(ENTITY_KAI, FACING_DOWN);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_WALK);
    MoveEntityYTo(ENTITY_KAI, Y(224), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAI);
    MoveEntityOffMap(ENTITY_KAI);
    PanCameraTo(X(120), Y(208), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    WaitForCameraMovement();
    EnableScriptedNpcControl();
    SetEntityEventScript(ENTITY_RICK, EventScript_0963_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_FollowupRickDialogue);
    SetEntityEventScript(ENTITY_POPURI, EventScript_0964_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_FollowupPopuriDialogue);
    SetEntityEventScript(ENTITY_LILLIA, EventScript_0965_RivalEvent_PopuriAndKai_04_OrangeHeart_LilliasApproval_FollowupLilliaDialogue);
    VarSet(VAR_POPURI_KAI_RIVAL_EVENT_4_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    return;
}
