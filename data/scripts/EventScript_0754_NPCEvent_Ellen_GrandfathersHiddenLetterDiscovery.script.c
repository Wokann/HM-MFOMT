#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0754_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery.h"

void EventScript_0754_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery(void)
{
    ChangeMap(MAP_ELLEN_HOUSE, X(129), Y(120));
    SetEntityPosition(ENTITY_ELLEN, X(128), Y(96), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLEN, ANIMATION_ELLEN_IDLE);
    SetEntityPosition(ENTITY_ELLI, X(150), Y(96), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityPosition(ENTITY_STU, X(185), Y(103), FACING_LEFT);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(129), Y(120), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_ElliGreetsPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_StuGreetsPlayerEnthusiastically);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_EllenInvitesPlayerToStay);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_ElliAsksAboutFarmWork);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_EllenAdmiresPlayerRunningFarmAlone);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_ElliSaysSheCanLearnFromPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_EllenPraisesElliStudyingMedicineOnDayOff);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_HAPPY);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_StuPraisesHisSister);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_ElliModestlyDismissesPraise);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_ELLI, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_ElliRemembersBookToReturnToDoctor);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ELLI, FACING_UP);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_WALK);
    MoveEntityYTo(ENTITY_ELLI, Y(68), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ELLI);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_ElliFindsLetterInsideMedicalBook);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_ELLI, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_EllenAsksWhatElliFound);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_ElliExplainsLetterIsAddressedToEllen);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_EllenReactsInSurprise);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_WALK);
    MoveEntityYTo(ENTITY_ELLI, Y(96), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ELLI);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityFacing(ENTITY_ELLI, FACING_LEFT);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_GESTURE);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_ElliIdentifiesLetterFromGrandfather);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_STU_NORMAL);
    SetTalkNameplateCharacter(ENTITY_STU);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_StuReactsToGrandfathersLetter);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_ElliAsksEllenToReadLetter);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_EllenBeginsReadingLetter);
    CloseTalkWindow();
    OpenTalkWindow();
    ShowSlowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_GrandfathersHiddenLetterWrittenOnEllisBirthDay);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_ElliLearnsLetterWasWrittenOnHerBirthDay);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_EllenTreasuresLateHusbandsWrittenFeelings);
    CloseTalkWindow();
    AddNpcFriendship(ENTITY_STU, 20);
    AddNpcFriendship(ENTITY_ELLI, 20);
    AddNpcFriendship(ENTITY_ELLEN, 20);
    MarkNpcSpokenTo(ENTITY_STU);
    MarkNpcSpokenTo(ENTITY_ELLI);
    MarkNpcSpokenTo(ENTITY_ELLEN);
    EnableScriptedNpcControl();
    VarSet(VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_ELLEN, EventScript_0755_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_FollowupEllenDialogue);
    SetEntityEventScript(ENTITY_ELLI, EventScript_0756_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_FollowupElliDialogue);
    SetEntityEventScript(ENTITY_STU, EventScript_0757_NPCEvent_Ellen_GrandfathersHiddenLetterDiscovery_FollowupStuDialogue);
}
