#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0075_NPCEvent_Popuri_IntroductionReturnChickenChoice.h"

void EventScript_0075_NPCEvent_Popuri_IntroductionReturnChickenChoice(void)
{
    int var_0;
    ChangeMap(MAP_SOUTH_SIDE_TOWN, X(471), Y(171));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(320), Y(171), FACING_RIGHT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityPosition(ENTITY_POPURI, X(471), Y(300), FACING_UP);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(471), Y(300), FACING_UP);
    SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    MoveEntityXTo(ENTITY_PLAYER, X(471), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_PopuriCallsForTheEscapingChickenToWait);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
    MoveEntityYTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, Y(GetEntityY(ENTITY_PLAYER) + 8), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
    SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_PopuriAgainOrdersTheChickenToWait);
    CloseTalkWindow();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
    MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
    BeginHoldingActorGraphic(ANIMATION_CHICKEN_HELD);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
    MoveEntityYTo(ENTITY_POPURI, Y(202), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_POPURI);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    ShowEntityEmote(ENTITY_POPURI, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
    MoveEntityYTo(ENTITY_POPURI, Y(GetEntityY(ENTITY_PLAYER) + 16), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_POPURI);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    if (HasMetNpc(ENTITY_POPURI) == FALSE)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_ANGRY);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_BadChickenDontRunAwayAgain);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_PopuriThanksPlayerForCatchingTheChicken);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
        WaitFrames(60);
        UsePlayerHeldItem();
        SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(GetEntityX(ENTITY_PLAYER) - 16), Y(GetEntityY(ENTITY_PLAYER)), FACING_DOWN);
        SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        WaitFrames(60);
        SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_IDontThinkIveSeenYou);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_AhYoureTheNewGirlIn);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_HuhICantTakeMyEyes);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
        WaitFrames(60);
        UsePlayerHeldItem();
        SetEntityPosition(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(GetEntityX(ENTITY_PLAYER) - 16), Y(GetEntityY(ENTITY_PLAYER)), FACING_DOWN);
        SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_ThanksAgainChickensAreReallyHard);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_PopuriAsksWhetherPlayerLikesChickens);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_IDo, gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_IDont);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            AddNpcFriendship(ENTITY_POPURI, 20);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_POPURI);
            ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_IThoughtSoILoveChickens);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_POPURI, ENTITY_EMOTE_HAPPY, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_POPURI);
            ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_IveGotToBringHerBack);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_POPURI);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_Shared_PopuriTakesChickenHomeAfterEitherChoice);
#elif defined(REGION_US)
            ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_PopuriTakesChickenHomeAfterPlayerLikesChickens);
#endif
            CloseTalkWindow();
            SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
            MoveEntityYTo(ENTITY_POPURI, Y(242), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_POPURI);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
            SetEntityFacing(ENTITY_POPURI, FACING_UP);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityYTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, Y(GetEntityY(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0) + 16), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_RIGHT);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityXTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(GetEntityX(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0) + 16), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_DOWN);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityYTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, Y(226), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_POPURI, FACING_RIGHT);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
            MoveEntityXTo(ENTITY_POPURI, X(572), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_POPURI);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
            SetEntityFacing(ENTITY_POPURI, FACING_LEFT);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityYTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, Y(242), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_RIGHT);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityXTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(556), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_POPURI, FACING_UP);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
            MoveEntityYTo(ENTITY_POPURI, Y(228), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_POPURI);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            MoveEntityOffMap(ENTITY_POPURI);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityXTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(572), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_UP);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityYTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, Y(228), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
            MarkNpcSpokenTo(ENTITY_POPURI);
            VarSet(VAR_POPURI_INTRODUCTION_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
            break;
        case CHOICE_OPTION_2:
            AddNpcFriendship(ENTITY_POPURI, NEG(10));
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_POPURI_ANGRY);
            SetTalkNameplateCharacter(ENTITY_POPURI);
#if defined(UNIFY_REGIONS) || defined(REGION_JP) || !defined(BUGFIX)
            ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_PopuriProtestsThatChickensAreCute);
#endif
#if defined(REGION_US) && !defined(UNIFY_REGIONS)
            ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_PopuriRepeatsProtestThatChickensAreCute);
#endif
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_POPURI_SURPRISED);
            SetTalkNameplateCharacter(ENTITY_POPURI);
            ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_WellThenWhatAreYouDoing);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_POPURI_SURPRISED);
            SetTalkNameplateCharacter(ENTITY_POPURI);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_Shared_PopuriTakesChickenHomeAfterEitherChoice);
#elif defined(REGION_US)
            ShowTalkMessage(gText_NPCEvent_Popuri_IntroductionReturnChickenChoice_PopuriTakesChickenHomeAfterPlayerDislikesChickens);
#endif
            CloseTalkWindow();
            SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
            MoveEntityYTo(ENTITY_POPURI, Y(242), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_POPURI);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
            SetEntityFacing(ENTITY_POPURI, FACING_UP);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityYTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, Y(GetEntityY(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0) + 16), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_RIGHT);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityXTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(GetEntityX(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0) + 16), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_DOWN);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityYTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, Y(226), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_POPURI, FACING_RIGHT);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
            MoveEntityXTo(ENTITY_POPURI, X(572), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_POPURI);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
            SetEntityFacing(ENTITY_POPURI, FACING_LEFT);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityYTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, Y(242), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_RIGHT);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityXTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(556), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_POPURI, FACING_UP);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
            MoveEntityYTo(ENTITY_POPURI, Y(228), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_POPURI);
            SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            MoveEntityOffMap(ENTITY_POPURI);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityXTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, X(572), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            SetEntityFacing(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, FACING_UP);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_WALK);
            MoveEntityYTo(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, Y(228), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            SetEntityAnimation(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0, ANIMATION_CHICKEN_IDLE);
            MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
            MarkNpcSpokenTo(ENTITY_POPURI);
            VarSet(VAR_POPURI_INTRODUCTION_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
            break;
    }
    RefreshAllNpcSchedules();
}
