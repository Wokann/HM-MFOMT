#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0024_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch.h"

void EventScript_0024_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch(void)
{
    int var_0;
    ChangeMap(MAP_POULTRY_FARM_HOUSE_1F, X(120), Y(208));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_LOVE_EVENT);
    SetEntityPosition(ENTITY_PLAYER, X(120), Y(208), FACING_UP);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityPosition(ENTITY_RICK, X(64), Y(80), FACING_UP);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
    {
        SetEntityPosition(ENTITY_POPURI, X(184), Y(104), FACING_UP);
        SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    }
    SetEntityPosition(ENTITY_LILLIA, X(216), Y(160), FACING_LEFT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(120), Y(168), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    MoveEntityYTo(ENTITY_PLAYER, Y(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_LILLIA);
    ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Lillia_WelcomesPlayer);
    CloseTalkWindow();
    if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
    {
        SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
        SetTalkNameplateCharacter(ENTITY_POPURI);
        ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Popuri_GreetsPlayer);
        CloseTalkWindow();
    }
    SetEntityFacing(ENTITY_RICK, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Rick_GreetsPlayer);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_WALK);
    MoveEntityXTo(ENTITY_RICK, X(92), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityFacing(ENTITY_RICK, FACING_DOWN);
    MoveEntityYTo(ENTITY_RICK, Y(168), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    MoveEntityXTo(ENTITY_RICK, X(104), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_RICK);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Rick_AsksAboutTreasuredPossessions);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    SetTalkNameplateCharacter(ENTITY_RICK);
    ShowTalkHeartIndicator(ENTITY_RICK);
    ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Rick_ExplainsFathersWatch);
    SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
    if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
    {
        ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Rick_MissesFatherWithPopuriPresent);
    }
    else
    {
        ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Rick_MissesFatherWithPopuriAbsent);
    }
    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
    ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Rick_AsksIfStoryWasBoring);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_LoveEvent_Rick_03_BlueHeart_ChoiceStoryWasBoring, gText_LoveEvent_Rick_03_BlueHeart_ChoiceStoryWasNotBoring);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            VarSet(VAR_RICK_BLUE_HEART_EVENT_CHOICE, RICK_BLUE_HEART_RESPONSE_BORED);
            AddMarriageCandidateLove(ENTITY_RICK, NEG(2000));
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Rick_ApologizesForBoringStory);
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Rick_EndsUnfavorableConversation);
            CloseTalkWindow();
            break;
        case CHOICE_OPTION_2:
            VarSet(VAR_RICK_BLUE_HEART_EVENT_CHOICE, RICK_BLUE_HEART_RESPONSE_NOT_BORED);
            AddMarriageCandidateLove(ENTITY_RICK, 3000);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Rick_ThanksPlayerForListening);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_HAND_OVER_ITEM);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Rick_GivesFathersWatch);
            CloseTalkWindow();
            WaitFrames(60);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
            SetPlayerHeldArticle(ITEM_ARTICLE_RICKS_WATCH);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_LoveEvent_Rick_03_BlueHeart_Rick_AsksPlayerToTreasureWatch);
            CloseTalkWindow();
            break;
    }
    EnableScriptedNpcControl();
    MarkNpcSpokenTo(ENTITY_RICK);
    MarkNpcSpokenTo(ENTITY_LILLIA);
    if (GetEntityMapId(ENTITY_POPURI) == MAP_POULTRY_FARM_HOUSE_1F)
    {
        MarkNpcSpokenTo(ENTITY_POPURI);
    }
    SetEntityEventScript(ENTITY_RICK, EventScript_0025_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupRickDialogue);
    SetEntityEventScript(ENTITY_POPURI, EventScript_0026_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupPopuriDialogue);
    SetEntityEventScript(ENTITY_LILLIA, EventScript_0027_LoveEvent_Rick_03_BlueHeart_DiscussFatherAndReceiveWatch_FollowupLilliaDialogue);
    VarSet(VAR_RICK_BLUE_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
}
