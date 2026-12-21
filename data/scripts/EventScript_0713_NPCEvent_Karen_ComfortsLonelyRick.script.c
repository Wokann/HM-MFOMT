#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0713_NPCEvent_Karen_ComfortsLonelyRick.h"

void EventScript_0713_NPCEvent_Karen_ComfortsLonelyRick(void)
{
    EnableScriptedNpcControl();
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_RIVAL_EVENT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_KAREN, X(120), Y(80), FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_RICK, X(144), Y(80), FACING_LEFT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(120), Y(112), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    MoveEntityYTo(ENTITY_PLAYER, Y(144), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitForCameraMovement();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_Karen_ComfortsLonelyRick_RickBroodsAboutFamily);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_Karen_ComfortsLonelyRick_KarenAsksWhyRickIsDown);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_Karen_ComfortsLonelyRick_RickWondersWhenRodWillReturn);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_Karen_ComfortsLonelyRick_KarenNotesRodsConstantTravel);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_Karen_ComfortsLonelyRick_RickFeelsAloneAfterPopurisMarriage);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_Karen_ComfortsLonelyRick_KarenPromisesToHelpAtStore);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_NPCEvent_Karen_ComfortsLonelyRick_RickThanksKarenForHerSupport);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_Karen_ComfortsLonelyRick_KarenSaysSpousesSupportEachOther);
    CloseTalkWindow();
    PanCameraTo(X(120), Y(144), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    EnableScriptedNpcControl();
    VarSet(VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_RICK, EventScript_0714_NPCEvent_RickAndKaren_MarriedDialogueInteractWithRick);
    SetEntityEventScript(ENTITY_KAREN, EventScript_0715_NPCEvent_RickAndKaren_MarriedDialogueInteractWithKaren);
    return;
}
