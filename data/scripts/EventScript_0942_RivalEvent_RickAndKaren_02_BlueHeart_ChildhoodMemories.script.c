#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0942_RivalEvent_RickAndKaren_02_BlueHeart_ChildhoodMemories.h"

void EventScript_0942_RivalEvent_RickAndKaren_02_BlueHeart_ChildhoodMemories(void)
{
    ChangeMap(MAP_FOREST, X(412), Y(156));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_RIVAL_EVENT);
    VarSet(VAR_RICK_KAREN_RIVAL_EVENT_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityPosition(ENTITY_PLAYER, X(612), Y(248), FACING_DOWN);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_KAREN, X(400), Y(156), FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_RICK, X(424), Y(156), FACING_LEFT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_02_BlueHeart_ChildhoodMemories_RickReminiscesAboutChildhoodGames);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_02_BlueHeart_ChildhoodMemories_KarenRecallsTagKickballAndHideAndSeek);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_02_BlueHeart_ChildhoodMemories_RickTeasesKarenAboutLosingWrestlingMatches);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_KAREN, ENTITY_EMOTE_ANGRY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_ANGRY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_02_BlueHeart_ChildhoodMemories_KarenDeniesBeingWeak);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_02_BlueHeart_ChildhoodMemories_RickRecallsKarenCryingAfterLosing);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_ANGRY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_02_BlueHeart_ChildhoodMemories_KarenRefusesToRemember);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_KAREN, ENTITY_EMOTE_ANGRY, TRUE);
    SetEntityFacing(ENTITY_KAREN, FACING_DOWN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    SetEntityFacing(ENTITY_RICK, FACING_DOWN);
    MoveEntityYTo(ENTITY_KAREN, Y(290), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    HideEntityEmote(ENTITY_KAREN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_RivalEvent_RickAndKaren_02_BlueHeart_ChildhoodMemories_RickCallsAfterAngryKaren);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
    MoveEntityYTo(ENTITY_RICK, Y(268), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    MoveEntityOffMap(ENTITY_KAREN);
    MoveEntityOffMap(ENTITY_RICK);
    PanCameraTo(X(612), Y(248), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    VarSet(VAR_RICK_KAREN_RIVAL_EVENT_2_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
