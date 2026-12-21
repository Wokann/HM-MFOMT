#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0749_NPCEvent_Harris_AjaLetterAdviceChoice.h"

void EventScript_0749_NPCEvent_Harris_AjaLetterAdviceChoice(void)
{
    int var_0;
    SetEntityPosition(ENTITY_HARRIS, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_HARRIS, ANIMATION_HARRIS_IDLE);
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
    SetTalkPortrait(TALK_PORTRAIT_HARRIS_AFRAID);
    SetTalkNameplateCharacter(ENTITY_HARRIS);
    ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterAdviceChoice_HarrisAsksToTalkLateAtNight);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Harris_AjaLetterAdviceChoice_ChoiceHearHarrisOut, gText_NPCEvent_Harris_AjaLetterAdviceChoice_ChoiceDeclineConversation);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_HARRIS_AFRAID);
            SetTalkNameplateCharacter(ENTITY_HARRIS);
            ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterAdviceChoice_HarrisRevealsSecretCrushOnAja);
            CloseTalkWindow();
            ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_EXCLAMATION, FALSE);
            WaitFrames(60);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_HARRIS_AFRAID);
            SetTalkNameplateCharacter(ENTITY_HARRIS);
            ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterAdviceChoice_HarrisExplainsDifficultyWritingLetter);
            SetTalkPortrait(TALK_PORTRAIT_HARRIS_NORMAL);
            ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterAdviceChoice_HarrisAsksWhatToWriteToAja);
            CloseTalkWindow();
            OpenTalkWindow();
            var_0 = Show2TalkChoices(gText_NPCEvent_Harris_AjaLetterAdviceChoice_ChoiceAdviseHarrisToConfessFeelings, gText_NPCEvent_Harris_AjaLetterAdviceChoice_ChoiceTellHarrisToDecideForHimself);
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    VarSet(VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE, HARRIS_AJA_LETTER_ADVICE_TELL_HER_FEELINGS);
                    AddNpcFriendship(ENTITY_HARRIS, 20);
                    CloseTalkWindow();
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_HARRIS_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_HARRIS);
                    ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterAdviceChoice_HarrisAgreesSimpleHonestyIsBest);
                    SetTalkPortrait(TALK_PORTRAIT_HARRIS_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterAdviceChoice_HarrisThanksPlayerAndDecidesToConfess);
                    CloseTalkWindow();
                    break;
                case CHOICE_OPTION_2:
                    AddNpcFriendship(ENTITY_HARRIS, NEG(20));
                    VarSet(VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE, HARRIS_AJA_LETTER_ADVICE_THINK_FOR_YOURSELF);
                    CloseTalkWindow();
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_HARRIS_AFRAID);
                    SetTalkNameplateCharacter(ENTITY_HARRIS);
                    ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterAdviceChoice_HarrisApologizesAndLeavesAfterAdviceRefusal);
                    CloseTalkWindow();
                    break;
            }
            break;
        case CHOICE_OPTION_2:
            VarSet(VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE, HARRIS_AJA_LETTER_ADVICE_THINK_FOR_YOURSELF);
            CloseTalkWindow();
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_HARRIS_AFRAID);
            SetTalkNameplateCharacter(ENTITY_HARRIS);
            ShowTalkMessage(gText_NPCEvent_Harris_AjaLetterAdviceChoice_HarrisApologizesAndRemindsPlayerToLockDoors);
            CloseTalkWindow();
            break;
    }
    SetEntityAnimation(ENTITY_HARRIS, ANIMATION_HARRIS_WALK);
    SetEntityFacing(ENTITY_HARRIS, FACING_RIGHT);
    MoveEntityXTo(ENTITY_HARRIS, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_HARRIS);
    SetEntityFacing(ENTITY_HARRIS, FACING_UP);
    MoveEntityYTo(ENTITY_HARRIS, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_HARRIS);
    MoveEntityOffMap(ENTITY_HARRIS);
    VarSet(VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    MarkNpcSpokenTo(ENTITY_HARRIS);
}
