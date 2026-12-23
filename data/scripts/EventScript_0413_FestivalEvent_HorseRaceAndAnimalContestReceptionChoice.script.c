#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0413_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice.h"

void EventScript_0413_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5;
    var_1 = VarGet(VAR_HOUR);
    var_2 = VarGet(VAR_MINUTE);
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        if (VarGet(VAR_SPRING_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL || VarGet(VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
        {
            if (!(var_1 == 18 && var_2 == 1))
            {
                MarkNpcSpokenTo(ENTITY_THOMAS);
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_AreYouReadyToRaceOr);
                CloseTalkWindow();
                OpenTalkWindow();
                var_0 = Show4TalkChoices(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_BeginRace, gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_PlaceABet, gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_Exchange, gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_Nothing);
                switch (var_0)
                {
                    case CHOICE_OPTION_1:
                        CloseTalkWindow();
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                        SetTalkNameplateCharacter(ENTITY_THOMAS);
                        ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_SoYoureReadyToBegin);
                        CloseTalkWindow();
                        OpenTalkWindow();
                        var_0 = Show2TalkChoices(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_Yes, gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_No);
                        switch (var_0)
                        {
                            case CHOICE_OPTION_1:
                                CloseTalkWindow();
                                OpenTalkWindow();
                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                SetTalkNameplateCharacter(ENTITY_THOMAS);
                                ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_GreatLetsStartThen);
                                CloseTalkWindow();
                                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                var_3 = RunHorseRace(FESTIVAL_HORSE_RACE_MODE_COMPETE);
                                switch (var_3)
                                {
                                    case FESTIVAL_HORSE_RACE_INTERFACE_CANCELLED:
                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        break;
                                    case FESTIVAL_HORSE_RACE_INTERFACE_CLOSED_WITHOUT_RESULT:
                                        FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
                                        break;
                                    case FESTIVAL_HORSE_RACE_INTERFACE_PLAYER_WON:
                                        if (VarGet(VAR_SPRING_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
                                        {
                                            VarSet(VAR_SPRING_FESTIVAL_HORSE_RACE_RESULT, FESTIVAL_HORSE_RACE_RESULT_WON);
                                            JumpToScript(EventScript_1178_FestivalEvent_SpringHorseRace_PlayerVictory);
                                        }
                                        else
                                        {
                                            VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_RESULT, FESTIVAL_HORSE_RACE_RESULT_WON);
                                            JumpToScript(EventScript_1344_FestivalEvent_FallHorseRace_PlayerVictory);
                                        }
                                        break;
                                    case FESTIVAL_HORSE_RACE_INTERFACE_PLAYER_LOST:
                                        if (VarGet(VAR_SPRING_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
                                        {
                                            VarSet(VAR_SPRING_FESTIVAL_HORSE_RACE_RESULT, FESTIVAL_HORSE_RACE_RESULT_NOT_WON);
                                            JumpToScript(EventScript_1161_FestivalEvent_SpringHorseRace_Competition);
                                        }
                                        else
                                        {
                                            VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_RESULT, FESTIVAL_HORSE_RACE_RESULT_NOT_WON);
                                            JumpToScript(EventScript_1327_FestivalEvent_FallHorseRace_Competition);
                                        }
                                        break;
                                }
                                break;
                            case CHOICE_OPTION_2:
                                CloseTalkWindow();
                                OpenTalkWindow();
                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                SetTalkNameplateCharacter(ENTITY_THOMAS);
                                ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_SoYoureNotReadyAfterAll);
                                CloseTalkWindow();
                                break;
                        }
                        break;
                    case CHOICE_OPTION_2:
                        CloseTalkWindow();
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                        SetTalkNameplateCharacter(ENTITY_THOMAS);
                        ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_BettingScreenSelectButtonInstructions);
                        CloseTalkWindow();
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        var_3 = RunHorseRace(FESTIVAL_HORSE_RACE_MODE_BETTING);
                        switch (var_3)
                        {
                            case FESTIVAL_HORSE_RACE_INTERFACE_CANCELLED:
                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                break;
                            case FESTIVAL_HORSE_RACE_INTERFACE_CLOSED_WITHOUT_RESULT:
                                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
                                break;
                            case FESTIVAL_HORSE_RACE_INTERFACE_PLAYER_WON:
                                if (VarGet(VAR_SPRING_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
                                {
                                    VarSet(VAR_SPRING_FESTIVAL_HORSE_RACE_RESULT, FESTIVAL_HORSE_RACE_RESULT_WON);
                                    JumpToScript(EventScript_1178_FestivalEvent_SpringHorseRace_PlayerVictory);
                                }
                                else
                                {
                                    VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_RESULT, FESTIVAL_HORSE_RACE_RESULT_WON);
                                    JumpToScript(EventScript_1344_FestivalEvent_FallHorseRace_PlayerVictory);
                                }
                                break;
                            case FESTIVAL_HORSE_RACE_INTERFACE_PLAYER_LOST:
                                if (VarGet(VAR_SPRING_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
                                {
                                    VarSet(VAR_SPRING_FESTIVAL_HORSE_RACE_RESULT, FESTIVAL_HORSE_RACE_RESULT_NOT_WON);
                                    JumpToScript(EventScript_1161_FestivalEvent_SpringHorseRace_Competition);
                                }
                                else
                                {
                                    VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_RESULT, FESTIVAL_HORSE_RACE_RESULT_NOT_WON);
                                    JumpToScript(EventScript_1327_FestivalEvent_FallHorseRace_Competition);
                                }
                                break;
                        }
                        break;
                    case CHOICE_OPTION_3:
                        if (IsPlayerHoldingNothing() == TRUE)
                        {
                            CloseTalkWindow();
                            OpenTalkWindow();
                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_THOMAS);
                            ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_MedalExchangeConfirmation);
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            OpenHorseRaceMedalExchange();
                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        }
                        else
                        {
                            CloseTalkWindow();
                            OpenTalkWindow();
                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_THOMAS);
                            ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_ExchangeBlockedWhileHoldingItem);
                            CloseTalkWindow();
                        }
                        break;
                    case CHOICE_OPTION_4:
                        CloseTalkWindow();
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                        SetTalkNameplateCharacter(ENTITY_THOMAS);
                        ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_SoYoureNotReadyAfterAll);
                        CloseTalkWindow();
                        break;
                }
            }
            else
            {
                MarkNpcSpokenTo(ENTITY_THOMAS);
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_MedalExchangeInquiry);
                CloseTalkWindow();
                OpenTalkWindow();
                var_0 = Show2TalkChoices(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_MenuExchangeMedalsForPrizes, gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_Nothing);
                switch (var_0)
                {
                    case CHOICE_OPTION_1:
                        if (IsPlayerHoldingNothing() == TRUE)
                        {
                            CloseTalkWindow();
                            OpenTalkWindow();
                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_THOMAS);
                            ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_MedalExchangeConfirmation);
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            OpenHorseRaceMedalExchange();
                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        }
                        else
                        {
                            CloseTalkWindow();
                            OpenTalkWindow();
                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_THOMAS);
                            ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_ExchangeBlockedWhileHoldingItem);
                            CloseTalkWindow();
                        }
                        break;
                    case CHOICE_OPTION_2:
                        CloseTalkWindow();
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                        SetTalkNameplateCharacter(ENTITY_THOMAS);
                        ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_SoYoureNotReadyAfterAll);
                        CloseTalkWindow();
                        break;
                }
            }
        }
        else
        {
            if (VarGet(VAR_COW_FESTIVAL_SESSION_STATE) == FESTIVAL_PHASE_INITIAL)
            {
                if (!(var_1 == 18 && var_2 == 1))
                {
                    var_4 = GetContestAnimalIndex(ANIMAL_KIND_COW);
                    if (HasMetNpc(ENTITY_BARLEY) == FALSE)
                    {
                        MarkNpcSpokenTo(ENTITY_BARLEY);
                    }
                    SetEntityFacing(ENTITY_BARLEY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_BARLEY);
                    ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_CowContestJudgingStartPrompt);
                    CloseTalkWindow();
                    OpenTalkWindow();
                    var_0 = Show2TalkChoices(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_LetsStart, gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_NotYet);
                    switch (var_0)
                    {
                        case CHOICE_OPTION_1:
                            CloseTalkWindow();
                            OpenTalkWindow();
                            SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_BARLEY);
                            ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_GreatLetsGetStartedThen);
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            if (WasNpcSpokenToToday(ENTITY_BARLEY) == FALSE)
                            {
                                AddNpcFriendship(ENTITY_BARLEY, 5);
                            }
                            MarkNpcSpokenTo(ENTITY_BARLEY);
                            SetEntityFacing(ENTITY_BARLEY, FACING_DOWN);
                            if (GetAnimalAffection(ANIMAL_KIND_COW, var_4) >= 200)
                            {
                                VarSet(VAR_COW_FESTIVAL_PLAYER_RESULT, FESTIVAL_CONTEST_RESULT_WON);
                            }
                            if (VarGet(VAR_COW_FESTIVAL_PLAYER_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
                            {
                                JumpToScript(EventScript_1270_FestivalEvent_CowFestival_PlayerVictory);
                            }
                            else
                            {
                                JumpToScript(EventScript_1257_FestivalEvent_CowFestival_PostJudgingSceneSetup);
                            }
                            break;
                        case CHOICE_OPTION_2:
                            CloseTalkWindow();
                            OpenTalkWindow();
                            SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_BARLEY);
                            ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_LetMeKnowWhenYoureReady);
                            CloseTalkWindow();
                            if (WasNpcSpokenToToday(ENTITY_BARLEY) == FALSE)
                            {
                                AddNpcFriendship(ENTITY_BARLEY, 5);
                            }
                            MarkNpcSpokenTo(ENTITY_BARLEY);
                            SetEntityFacing(ENTITY_BARLEY, FACING_DOWN);
                            break;
                    }
                }
                else
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_Table);
                    CloseTalkWindow();
                }
            }
            else
            {
                if (VarGet(VAR_SHEEP_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
                {
                    if (!(var_1 == 18 && var_2 == 1))
                    {
                        var_5 = GetContestAnimalIndex(ANIMAL_KIND_SHEEP);
                        if (HasMetNpc(ENTITY_BARLEY) == FALSE)
                        {
                            MarkNpcSpokenTo(ENTITY_BARLEY);
                        }
                        SetEntityFacing(ENTITY_BARLEY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                        SetTalkNameplateCharacter(ENTITY_BARLEY);
                        ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_SheepContestJudgingStartPrompt);
                        CloseTalkWindow();
                        OpenTalkWindow();
                        var_0 = Show2TalkChoices(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_LetsStart, gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_NotYet);
                        switch (var_0)
                        {
                            case CHOICE_OPTION_1:
                                CloseTalkWindow();
                                OpenTalkWindow();
                                SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                                SetTalkNameplateCharacter(ENTITY_BARLEY);
                                ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_GreatLetsGetStartedThen);
                                CloseTalkWindow();
                                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                if (WasNpcSpokenToToday(ENTITY_BARLEY) == FALSE)
                                {
                                    AddNpcFriendship(ENTITY_BARLEY, 5);
                                }
                                MarkNpcSpokenTo(ENTITY_BARLEY);
                                SetEntityFacing(ENTITY_BARLEY, FACING_DOWN);
                                if (GetAnimalAffection(ANIMAL_KIND_SHEEP, var_5) >= 200)
                                {
                                    VarSet(VAR_SHEEP_FESTIVAL_RESULT, FESTIVAL_CONTEST_RESULT_WON);
                                }
                                if (VarGet(VAR_SHEEP_FESTIVAL_RESULT) == FESTIVAL_CONTEST_RESULT_WON)
                                {
                                    JumpToScript(EventScript_1369_FestivalEvent_SheepFestival_PlayerVictory);
                                }
                                else
                                {
                                    JumpToScript(EventScript_1357_FestivalEvent_SheepFestival_ClosingAnnouncement);
                                }
                                break;
                            case CHOICE_OPTION_2:
                                CloseTalkWindow();
                                OpenTalkWindow();
                                SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                                SetTalkNameplateCharacter(ENTITY_BARLEY);
                                ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_LetMeKnowWhenYoureReady);
                                CloseTalkWindow();
                                if (WasNpcSpokenToToday(ENTITY_BARLEY) == FALSE)
                                {
                                    AddNpcFriendship(ENTITY_BARLEY, 5);
                                }
                                MarkNpcSpokenTo(ENTITY_BARLEY);
                                SetEntityFacing(ENTITY_BARLEY, FACING_DOWN);
                                break;
                        }
                    }
                    else
                    {
                        OpenTalkWindow();
                        ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_Table);
                        CloseTalkWindow();
                    }
                }
                else
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_Table);
                    CloseTalkWindow();
                }
            }
        }
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_FestivalEvent_HorseRaceAndAnimalContestReceptionChoice_Table);
        CloseTalkWindow();
    }
}
