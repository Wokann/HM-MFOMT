#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0788_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice.h"

void EventScript_0788_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice(void)
{
    int var_0;
    ChangeMap(MAP_CHURCH, X(236), Y(95));
    SetEntityPosition(ENTITY_PLAYER, X(185), Y(212), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    if (GetEntityMapId(ENTITY_CARTER) == MAP_CHURCH)
    {
        MoveEntityOffMap(ENTITY_CARTER);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(100), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    WaitFrames(30);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    WaitFrames(10);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    WaitFrames(30);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    WaitFrames(30);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_PlayerNoticesCarterMissing);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityXTo(ENTITY_PLAYER, X(309), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    WaitFrames(30);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(60), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_PlayerFindsChurchBackDoorOpen);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ChangeMap(MAP_BEHIND_CHURCH, X(140), Y(115));
    SetEntityPosition(ENTITY_PLAYER, X(140), Y(267), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_CARTER, X(140), Y(76), FACING_UP);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_CarterEnjoysAutumnMushroomGathering);
    SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_CarterWorriesOthersWillDiscoverArea);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(135), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    ShowEntityEmote(ENTITY_CARTER, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_ANGRY);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_CarterAsksWhyPlayerFollowed);
    SetTalkPortrait(TALK_PORTRAIT_CARTER_AFRAID);
    ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_PlayerSaysDoorWasOpen);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_CarterExplainsGatheringMushrooms);
#if defined(BUGFIX) || defined(REGION_JP)
    CloseTalkWindow();
#endif
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_CARTER_AFRAID);
    SetTalkNameplateCharacter(ENTITY_CARTER);
    ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_CarterAsksPlayerNotToJudge);
    SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
    ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_CarterExplainsBackAreaIsGoodForMushrooms);
    SetTalkPortrait(TALK_PORTRAIT_CARTER_AFRAID);
    ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_CarterAsksPlayerToKeepMushroomSpotSecret);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_ChoiceKeepSecret, gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_ChoiceRefuseSecret);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_CARTER, ENTITY_EMOTE_HAPPY, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_CarterThanksPlayerForKeepingSecret);
            SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_SharedChoiceOutcomeCarterReturnsToMushrooms);
#elif defined(REGION_US)
            ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_KeepsSecretCarterReturnsToMushrooms);
#endif
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_SharedChoiceOutcomeBackDoorReminder);
#elif defined(REGION_US)
            ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_KeepsSecretBackDoorReminder);
#endif
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_CARTER, 20);
            SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_WALK);
            SetEntityFacing(ENTITY_CARTER, FACING_LEFT);
            MoveEntityXTo(ENTITY_CARTER, X(103), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CARTER);
            SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
            MoveEntityYTo(ENTITY_CARTER, Y(253), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CARTER);
            MoveEntityOffMap(ENTITY_CARTER);
            break;
        case CHOICE_OPTION_2:
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_CARTER, ENTITY_EMOTE_AFRAID, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_AFRAID);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_CarterAcceptsPlayersRefusalToKeepSecret);
            SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_SharedChoiceOutcomeCarterReturnsToMushrooms);
#elif defined(REGION_US)
            ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_RevealsSecretCarterReturnsToMushrooms);
#endif
            SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_SharedChoiceOutcomeBackDoorReminder);
#elif defined(REGION_US)
            ShowTalkMessage(gText_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice_RevealsSecretBackDoorReminder);
#endif
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_CARTER, NEG(10));
            SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_WALK);
            SetEntityFacing(ENTITY_CARTER, FACING_LEFT);
            MoveEntityXTo(ENTITY_CARTER, X(103), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CARTER);
            SetEntityFacing(ENTITY_CARTER, FACING_DOWN);
            MoveEntityYTo(ENTITY_CARTER, Y(253), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_CARTER);
            MoveEntityOffMap(ENTITY_CARTER);
            break;
    }
    PanCameraTo(X(140), Y(135), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    MarkNpcSpokenTo(ENTITY_CARTER);
    VarSet(VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
