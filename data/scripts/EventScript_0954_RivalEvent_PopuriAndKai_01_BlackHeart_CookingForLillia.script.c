#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0954_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia.h"

void EventScript_0954_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia(void)
{
    ChangeMap(MAP_MINERAL_BEACH, X(160), Y(120));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_RIVAL_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(24), Y(280), FACING_RIGHT);
    if (IsPlayerHoldingNothing())
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_POPURI, X(152), Y(120), FACING_RIGHT);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    SetEntityPosition(ENTITY_KAI, X(168), Y(120), FACING_LEFT);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ShowEntityEmote(ENTITY_POPURI, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia_PopuriPraisesKaisCookingAndForeignFood);
    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia_PopuriAsksHowKaiKnowsOtherTowns);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_POPURI, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia_KaiExplainsWinterTravelAndForeignCuisine);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia_PopuriIsImpressedByKaisTravels);
    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia_PopuriWondersWhetherKaisCookingCouldHelpLillia);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_KAI, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia_CookingForLillia);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_POPURI, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia_PopuriAsksIfKaiReallyWillCookForLillia);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia_KaiPromisesToCookForLillia);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia_PopuriThanksKai);
    CloseTalkWindow();
    PanCameraTo(X(24), Y(280), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    EnableScriptedNpcControl();
    SetEntityEventScript(ENTITY_POPURI, EventScript_0955_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia_FollowupPopuriDialogue);
    SetEntityEventScript(ENTITY_KAI, EventScript_0956_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia_FollowupKaiDialogue);
    VarSet(VAR_POPURI_KAI_RIVAL_EVENT_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    return;
}
