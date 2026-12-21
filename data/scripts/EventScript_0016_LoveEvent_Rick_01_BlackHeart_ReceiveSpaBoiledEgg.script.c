#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0016_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg.h"

void EventScript_0016_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg(void)
{
    int var_0;
    ChangeMap(MAP_POULTRY_FARM_HOUSE_1F, X(120), Y(208));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityPosition(ENTITY_RICK, X(112), Y(144), FACING_UP);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
    {
        SetEntityPosition(ENTITY_POPURI, X(136), Y(144), FACING_UP);
        SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    }
    SetEntityPosition(ENTITY_LILLIA, X(168), Y(112), FACING_LEFT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(128), Y(104), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_SPA_BOILED_EGG));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(120), Y(112), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_SPA_BOILED_EGG));
    CreateEventIcon(EVENT_ICON_SLOT_2, X(136), Y(112), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_SPA_BOILED_EGG));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Popuri_AdmiresEggs);
        CloseTalkWindow();
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Rick_ExplainsEggSupply);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Lillia_AcknowledgesRick);
    CloseTalkWindow();
    MoveEntityYTo(ENTITY_PLAYER, Y(176), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_EXCLAMATION, FALSE);
    if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
    {
        ShowEntityEmote(ENTITY_POPURI, ENTITY_EMOTE_EXCLAMATION, FALSE);
    }
    WaitFrames(60);
    SetEntityFacing(ENTITY_RICK, FACING_DOWN);
    SetEntityFacing(ENTITY_LILLIA, FACING_DOWN);
    if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
    {
        SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
    }
    if (HasMetNpc(ENTITY_RICK) == FALSE)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
        SetTalkNameplateCharacter(ENTITY_RICK);
        if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
        {
            ShowTalkHeartIndicator(ENTITY_RICK);
        }
        ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Rick_AsksIfPlayerIsNew);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
        SetTalkNameplateCharacter(ENTITY_RICK);
        if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
        {
            ShowTalkHeartIndicator(ENTITY_RICK);
        }
        ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Rick_RecognizesNewFarmer);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
        SetTalkNameplateCharacter(ENTITY_RICK);
        if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
        {
            ShowTalkHeartIndicator(ENTITY_RICK);
        }
        ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Rick_GreetsReturningPlayer);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
        SetTalkNameplateCharacter(ENTITY_RICK);
        if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
        {
            ShowTalkHeartIndicator(ENTITY_RICK);
        }
        ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Rick_InvitesPlayerToShop);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    if (HasMetNpc(ENTITY_POPURI) == FALSE)
    {
        if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_POPURI);
            ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Popuri_IntroducesHerself);
            CloseTalkWindow();
        }
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    if (HasMetNpc(ENTITY_LILLIA) == FALSE)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
        SetTalkNameplateCharacter(ENTITY_LILLIA);
        ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Lillia_IntroducesHerself);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    ShowEntityEmote(ENTITY_RICK, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_RICK);
    }
    ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Rick_AsksIfPlayerLikesEggs);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_LoveEvent_Rick_01_BlackHeart_ChoiceLovesEggs, gText_LoveEvent_Rick_01_BlackHeart_ChoiceDislikesEggs);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            VarSet(VAR_RICK_BLACK_HEART_EVENT_CHOICE, RICK_BLACK_HEART_RESPONSE_LOVE_SPA_BOILED_EGGS);
            AddMarriageCandidateLove(ENTITY_RICK, 3000);
            AddNpcFriendship(ENTITY_LILLIA, 20);
            if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
            {
                AddNpcFriendship(ENTITY_POPURI, 20);
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
            {
                ShowTalkHeartIndicator(ENTITY_RICK);
            }
            ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Rick_AsksPlayerToWait);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
            SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
            MoveEntityXTo(ENTITY_RICK, X(128), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
            if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
            {
                MoveEntityXTo(ENTITY_POPURI, X(144), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
            }
            WaitForEntityMovement(ENTITY_RICK);
            SetEntityFacing(ENTITY_RICK, FACING_UP);
            SetEntityFacing(ENTITY_LILLIA, FACING_LEFT);
            if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
            {
                SetEntityFacing(ENTITY_POPURI, FACING_LEFT);
            }
            SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
            WaitFrames(30);
            RemoveEventIcon(EVENT_ICON_SLOT_0);
            SetEntityFacing(ENTITY_RICK, FACING_LEFT);
            SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
            MoveEntityXTo(ENTITY_RICK, X(120), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_RICK);
            SetEntityFacing(ENTITY_RICK, FACING_DOWN);
            SetEntityFacing(ENTITY_LILLIA, FACING_DOWN);
            MoveEntityYTo(ENTITY_RICK, Y(160), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_RICK);
            SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
            SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_HAND_OVER_ITEM);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            SetTalkNameplateCharacter(ENTITY_RICK);
            if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
            {
                ShowTalkHeartIndicator(ENTITY_RICK);
            }
            ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Rick_GivesSpaBoiledEgg);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
            SetPlayerHeldFood(ITEM_FOOD_SPA_BOILED_EGG);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
            {
                ShowTalkHeartIndicator(ENTITY_RICK);
            }
            ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Rick_EncouragesFarmWork);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            break;
        case CHOICE_OPTION_2:
            VarSet(VAR_RICK_BLACK_HEART_EVENT_CHOICE, RICK_BLACK_HEART_RESPONSE_DISLIKE_SPA_BOILED_EGGS);
            AddMarriageCandidateLove(ENTITY_RICK, NEG(2000));
            AddNpcFriendship(ENTITY_LILLIA, NEG(10));
            if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
            {
                AddNpcFriendship(ENTITY_POPURI, NEG(10));
            }
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
            SetTalkNameplateCharacter(ENTITY_RICK);
            if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
            {
                ShowTalkHeartIndicator(ENTITY_RICK);
            }
            ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Rick_AcknowledgesDislike);
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Rick_01_BlackHeart_Rick_OffersFutureHelp);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            break;
    }
    EnableScriptedNpcControl();
    MarkNpcSpokenTo(ENTITY_RICK);
    MarkNpcSpokenTo(ENTITY_LILLIA);
    if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
    {
        MarkNpcSpokenTo(ENTITY_POPURI);
    }
    SetEntityEventScript(ENTITY_RICK, EventScript_0017_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupRickDialogue);
    SetEntityEventScript(ENTITY_POPURI, EventScript_0018_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupPopuriDialogue);
    SetEntityEventScript(ENTITY_LILLIA, EventScript_0019_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupLilliaDialogue);
    VarSet(VAR_RICK_BLACK_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
}
