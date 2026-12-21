#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0924_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt.h"

void EventScript_0924_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    var_4 == 0;
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_KnockAtDoor);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    do
    {
        switch (var_4)
        {
            case 0:
                var_0 = ENTITY_POPURI;
                var_1 = ANIMATION_POPURI_WALK;
                var_2 = ANIMATION_POPURI_IDLE;
                var_3 = TALK_PORTRAIT_POPURI_HAPPY;
                break;
            case 1:
                var_0 = ENTITY_MARY;
                var_1 = ANIMATION_MARY_WALK;
                var_2 = ANIMATION_MARY_IDLE;
                var_3 = TALK_PORTRAIT_MARY_HAPPY;
                break;
            case 2:
                var_0 = ENTITY_KAREN;
                var_1 = ANIMATION_KAREN_WALK;
                var_2 = ANIMATION_KAREN_IDLE;
                var_3 = TALK_PORTRAIT_KAREN_HAPPY;
                break;
            case 3:
                var_0 = ENTITY_ELLI;
                var_1 = ANIMATION_ELLI_WALK;
                var_2 = ANIMATION_ELLI_IDLE;
                var_3 = TALK_PORTRAIT_ELLI_HAPPY;
                break;
            case 4:
                var_0 = ENTITY_ANN;
                var_1 = ANIMATION_ANN_WALK;
                var_2 = ANIMATION_ANN_IDLE;
                var_3 = TALK_PORTRAIT_ANN_HAPPY;
                break;
        }
        SetEntityPosition(var_0, X(304), Y(208), FACING_UP);
        SetEntityAnimation(var_0, var_1);
        MoveEntityYTo(var_0, Y(144), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(var_0);
        SetEntityAnimation(var_0, var_2);
        OpenTalkWindow();
        SetTalkPortrait(var_3);
        SetTalkNameplateCharacter(var_0);
        switch (var_4)
        {
            case 0:
                ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_PopuriGreetsPlayer);
                break;
            case 1:
                ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_SharedMaryKarenElliGreeting);
                break;
            case 2:
                ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_SharedMaryKarenElliGreeting);
                break;
            case 3:
                ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_SharedMaryKarenElliGreeting);
                break;
            case 4:
                ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_AnnGreetsPlayer);
                break;
        }
        CloseTalkWindow();
        SetEntityFacing(var_0, FACING_RIGHT);
        SetEntityAnimation(var_0, var_1);
        switch (var_4)
        {
            case 0:
                MoveEntityXTo(var_0, X(420), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                break;
            case 1:
                MoveEntityXTo(var_0, X(404), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                break;
            case 2:
                MoveEntityXTo(var_0, X(388), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                break;
            case 3:
                MoveEntityXTo(var_0, X(372), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                break;
            case 4:
                MoveEntityXTo(var_0, X(356), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                break;
        }
        WaitForEntityMovement(var_0);
        SetEntityFacing(var_0, FACING_UP);
        SetEntityAnimation(var_0, var_2);
        var_4 = var_4 + 1;
    }
    while (var_4 < 5);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_PopuriExplainsVisitToSeeBigBed);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_AnnProposesStayingOvernight);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_KarenProposesSlumberParty);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_MaryApologizesForUnannouncedVisit);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_ElliSuggestsTryingBigBed);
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
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    SetEntityPosition(ENTITY_POPURI, X(440), Y(48 - 96), FACING_DOWN);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_BIG_BED_INITIAL_POSE);
    SetEntityPosition(ENTITY_MARY, X(430), Y(48 - 96), FACING_DOWN);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_BIG_BED_INITIAL_POSE);
    SetEntityPosition(ENTITY_KAREN, X(420), Y(48 - 96), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_BIG_BED_INITIAL_POSE);
    SetEntityPosition(ENTITY_ELLI, X(410), Y(48 - 96), FACING_DOWN);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_BIG_BED_INITIAL_POSE);
    SetEntityPosition(ENTITY_ANN, X(400), Y(48 - 96), FACING_DOWN);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_BIG_BED_INITIAL_POSE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_BIG_BED_DIALOGUE_POSE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_ANGRY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_PopuriFindsBedTooSmallForFive);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_BIG_BED_DIALOGUE_POSE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_AnnSaysSheIsFallingOffBed);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_BIG_BED_DIALOGUE_POSE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_MaryConcludesSleepoverIsImpossible);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_BIG_BED_DIALOGUE_POSE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_ElliExpressesDisappointment);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_BIG_BED_DIALOGUE_POSE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_KarenEndsAttemptAndSuggestsLeaving);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_POPURI);
    MoveEntityOffMap(ENTITY_MARY);
    MoveEntityOffMap(ENTITY_KAREN);
    MoveEntityOffMap(ENTITY_ELLI);
    MoveEntityOffMap(ENTITY_ANN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_PopuriSaysGoodbye);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MARY_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_MARY);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_MarySaysGoodnightAndLeaves);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAREN_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_KAREN);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_KarenSaysGoodbye);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_ElliSaysGoodbye);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANN);
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_AnnSaysGoodnight);
    CloseTalkWindow();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_MineralTownGirls_BigBedSleepoverAttempt_PlayerDecidesToSleep);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_POPURI);
    MarkNpcSpokenTo(ENTITY_MARY);
    MarkNpcSpokenTo(ENTITY_KAREN);
    MarkNpcSpokenTo(ENTITY_ELLI);
    MarkNpcSpokenTo(ENTITY_ANN);
    VarSet(VAR_GIRLS_SLEEP_OVER_EVENT_COMPLETED, TRUE);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
