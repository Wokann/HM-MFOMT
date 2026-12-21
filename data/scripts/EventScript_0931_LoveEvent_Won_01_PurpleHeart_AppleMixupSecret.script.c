#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0931_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret.h"

void EventScript_0931_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret(void)
{
    ChangeMap(MAP_ZACK_HOUSE, X(120), Y(208));
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_WON, X(120), Y(136), FACING_LEFT);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(64), Y(160), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(72), Y(128), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
    CreateEventIcon(EVENT_ICON_SLOT_2, X(64), Y(152), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
    CreateEventIcon(EVENT_ICON_SLOT_3, X(80), Y(120), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
    CreateEventIcon(EVENT_ICON_SLOT_4, X(104), Y(112), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
    CreateEventIcon(EVENT_ICON_SLOT_5, X(96), Y(160), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_APPLE));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(100);
    ShowEntityEmote(ENTITY_WON, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret_WonAdmitsMixingAppleVarieties);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_WON, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret_WonDismissesMixupBecauseCustomersWillNotKnow);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret_WonPlansCleanupBeforeDiscovery);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_WON, FACING_DOWN);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret_WonPausesBeforeNoticingPlayer);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_WON, ENTITY_EMOTE_EXCLAMATION, FALSE);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ATTENTION_CHIME);
    MoveEntityYTo(ENTITY_WON, Y(112), ENTITY_MOVE_SPEED_5_PIXELS_PER_FRAME);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret_WonRealizesPlayerOverheard);
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    ShowTalkMessage(gText_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret_WonAsksWhetherPlayerWasListening);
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
    ShowEntityEmote(ENTITY_WON, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret_WonClaimsMixupAdmissionWasAJoke);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_WON, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    WaitFrames(60);
    SetEntityFacing(ENTITY_WON, FACING_LEFT);
    WaitFrames(20);
    RemoveEventIcon(EVENT_ICON_SLOT_4);
    SetEntityFacing(ENTITY_WON, FACING_DOWN);
    MoveEntityYTo(ENTITY_WON, Y(184), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_WALK);
    WaitForEntityMovement(ENTITY_WON);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret_WonOffersAppleForPlayersSilence);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
    switch (RandomIntInclusive(0, 3))
    {
        case 0:
            SetPlayerHeldFood(ITEM_FOOD_APPLE);
            break;
        case 1:
            SetPlayerHeldFood(ITEM_FOOD_SUGDW_APPLE);
            break;
        case 2:
            SetPlayerHeldFood(ITEM_FOOD_HMSGB_APPLE);
            break;
        case 3:
            SetPlayerHeldFood(ITEM_FOOD_AEPFE_APPLE);
            break;
    }
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
    SetTalkNameplateCharacter(ENTITY_WON);
    ShowTalkMessage(gText_LoveEvent_Won_01_PurpleHeart_AppleMixupSecret_WonDismissesPlayerToFinishCleanup);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_MINERAL_BEACH, X(212), Y(120));
    SetEntityPosition(ENTITY_PLAYER, X(212), Y(120), FACING_DOWN);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    MarkNpcSpokenTo(ENTITY_WON);
    VarSet(VAR_WON_PURPLE_HEART_APPLE_MIXUP_EVENT_COMPLETED, TRUE);
    AddMarriageCandidateLove(ENTITY_WON, 1000);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    RemoveEventIcon(EVENT_ICON_SLOT_2);
    RemoveEventIcon(EVENT_ICON_SLOT_3);
    RemoveEventIcon(EVENT_ICON_SLOT_5);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
}
