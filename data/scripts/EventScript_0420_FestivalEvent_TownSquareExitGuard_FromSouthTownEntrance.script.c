#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0420_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance.h"

void EventScript_0420_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance(void)
{
    int var_0, var_1, var_2, var_3, unused_4, unused_5, unused_6, var_7;
    script_nodisc(var_7 = 1);
    var_0 = VarGet(VAR_SEASON);
    var_1 = VarGet(VAR_DAY);
    var_2 = VarGet(VAR_HOUR);
    var_3 = VarGet(VAR_MINUTE);
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        if (VarGet(VAR_COOKING_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
        {
            if (WasNpcSpokenToToday(ENTITY_GOURMET) == FALSE)
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_CookingFestivalCompetitionNotStartedExitWarning);
                CloseTalkWindow();
                var_7 = 0;
            }
            else
            {
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                VarSet(VAR_COOKING_FESTIVAL_ACTIVE, FESTIVAL_PHASE_ADVANCED);
                ClearEntityEventScript(ENTITY_THOMAS);
                ClearEntityEventScript(ENTITY_DOCTOR);
                ClearEntityEventScript(ENTITY_CARTER);
                ClearEntityEventScript(ENTITY_GOURMET);
                ClearEntityEventScript(ENTITY_ZACK);
                ClearEntityEventScript(ENTITY_ANN);
                ClearEntityEventScript(ENTITY_GOTZ);
                ClearEntityEventScript(ENTITY_KAREN);
                ClearEntityEventScript(ENTITY_DOUG);
                ClearEntityEventScript(ENTITY_SASHA);
                ClearEntityEventScript(ENTITY_MANNA);
                ClearEntityEventScript(ENTITY_RICK);
                ClearEntityEventScript(ENTITY_LILLIA);
                DisableScriptedNpcControl();
                OpenTalkWindow();
                ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_CookingFestivalDepartureMealPlanning);
                CloseTalkWindow();
                PlacePlayerAtFarmhouseBed();
                SetGameTime(12, 0);
                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                return;
            }
        }
        else
        {
            if (VarGet(VAR_COOKING_FESTIVAL_COMPLETED) == FESTIVAL_PHASE_INITIAL)
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_CookingFestivalJudgingNotStartedExitWarning);
                CloseTalkWindow();
                var_7 = 0;
            }
            else
            {
                if (VarGet(VAR_HARVEST_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
                {
                    if (VarGet(VAR_HARVEST_FESTIVAL_SESSION_PHASE) == HARVEST_FESTIVAL_SESSION_JUDGING_STARTED)
                    {
                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        VarSet(VAR_HARVEST_FESTIVAL_ACTIVE, FESTIVAL_PHASE_ADVANCED);
                        ClearEntityEventScript(ENTITY_THOMAS);
                        ClearEntityEventScript(ENTITY_ELLI);
                        ClearEntityEventScript(ENTITY_CARTER);
                        ClearEntityEventScript(ENTITY_ANN);
                        ClearEntityEventScript(ENTITY_GOTZ);
                        ClearEntityEventScript(ENTITY_KAREN);
                        ClearEntityEventScript(ENTITY_DOUG);
                        ClearEntityEventScript(ENTITY_MARY);
                        ClearEntityEventScript(ENTITY_SASHA);
                        ClearEntityEventScript(ENTITY_ANNA);
                        ClearEntityEventScript(ENTITY_MANNA);
                        DisableScriptedNpcControl();
                        OpenTalkWindow();
                        ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_PlayerReturnsToWorkAfterFestival);
                        CloseTalkWindow();
                        PlacePlayerAtFarmhouseBed();
                        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                        return;
                    }
                    else
                    {
                        VarSet(VAR_HARVEST_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INACTIVE);
                        ClearEntityEventScript(ENTITY_THOMAS);
                        ClearEntityEventScript(ENTITY_ELLI);
                        ClearEntityEventScript(ENTITY_CARTER);
                        ClearEntityEventScript(ENTITY_ANN);
                        ClearEntityEventScript(ENTITY_GOTZ);
                        ClearEntityEventScript(ENTITY_KAREN);
                        ClearEntityEventScript(ENTITY_DOUG);
                        ClearEntityEventScript(ENTITY_MARY);
                        ClearEntityEventScript(ENTITY_SASHA);
                        ClearEntityEventScript(ENTITY_ANNA);
                        ClearEntityEventScript(ENTITY_MANNA);
                        DisableScriptedNpcControl();
                    }
                }
                else
                {
                    if (VarGet(VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                    {
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                        SetTalkNameplateCharacter(ENTITY_THOMAS);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_NewYearRiceCakeFestivalNotStartedExitWarning);
#elif defined(REGION_US)
                        ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_Shared_RiceCakeNoodlesAndChickenFestivalNotStartedExitWarning);
#endif
                        CloseTalkWindow();
                        var_7 = 0;
                    }
                    else
                    {
                        if (VarGet(VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                        {
                            OpenTalkWindow();
                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                            SetTalkNameplateCharacter(ENTITY_THOMAS);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                            ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_NewYearsEveNoodleFestivalNotFinishedExitWarning);
#elif defined(REGION_US)
                            ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_Shared_RiceCakeNoodlesAndChickenFestivalNotStartedExitWarning);
#endif
                            CloseTalkWindow();
                            var_7 = 0;
                        }
                        else
                        {
                            if (VarGet(VAR_SPRING_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
                            {
                                if (!(var_2 == 18 && var_3 == 1))
                                {
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    SetTalkNameplateCharacter(ENTITY_THOMAS);
                                    ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_HorseRaceStillInProgressExitWarning);
                                    CloseTalkWindow();
                                    var_7 = 0;
                                }
                                else
                                {
                                    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    OpenTalkWindow();
                                    ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_PlayerReturnsToWorkAfterFestival);
                                    CloseTalkWindow();
                                    DisableScriptedNpcControl();
                                    VarSet(VAR_SPRING_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE, FESTIVAL_PHASE_ADVANCED);
                                    ClearContestAnimal(ANIMAL_KIND_HORSE);
                                    VarSet(VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
                                    ClearEntityEventScript(ENTITY_RICK);
                                    ClearEntityEventScript(ENTITY_POPURI);
                                    ClearEntityEventScript(ENTITY_BARLEY);
                                    ClearEntityEventScript(ENTITY_MAY);
                                    ClearEntityEventScript(ENTITY_SAIBARA);
                                    ClearEntityEventScript(ENTITY_DUKE);
                                    ClearEntityEventScript(ENTITY_MANNA);
                                    ClearEntityEventScript(ENTITY_THOMAS);
                                    ClearEntityEventScript(ENTITY_HARRIS);
                                    ClearEntityEventScript(ENTITY_JEFF);
                                    ClearEntityEventScript(ENTITY_SASHA);
                                    ClearEntityEventScript(ENTITY_KAREN);
                                    ClearEntityEventScript(ENTITY_DOUG);
                                    ClearEntityEventScript(ENTITY_ANN);
                                    ClearEntityEventScript(ENTITY_ZACK);
                                    PlacePlayerAtFarmhouseBed();
                                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                                    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                    return;
                                }
                            }
                            else
                            {
                                if (VarGet(VAR_CHICKEN_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
                                {
                                    if (!(var_2 == 18 && var_3 == 1))
                                    {
                                        OpenTalkWindow();
                                        SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
                                        SetTalkNameplateCharacter(ENTITY_RICK);
                                        if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                                        {
                                            ShowTalkHeartIndicator(ENTITY_RICK);
                                        }
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                        ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_ChickenFestivalStillInProgressExitWarning);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_Shared_RiceCakeNoodlesAndChickenFestivalNotStartedExitWarning);
#endif
                                        CloseTalkWindow();
                                        var_7 = 0;
                                    }
                                    else
                                    {
                                        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        OpenTalkWindow();
                                        ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_PlayerReturnsToWorkAfterFestival);
                                        CloseTalkWindow();
                                        DisableScriptedNpcControl();
                                        VarSet(VAR_CHICKEN_FESTIVAL_ACTIVE, FESTIVAL_PHASE_ADVANCED);
                                        ClearContestAnimal(ANIMAL_KIND_CHICKEN);
                                        VarSet(VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
                                        ClearEntityEventScript(ENTITY_RICK);
                                        ClearEntityEventScript(ENTITY_BARLEY);
                                        ClearEntityEventScript(ENTITY_SAIBARA);
                                        ClearEntityEventScript(ENTITY_DUKE);
                                        ClearEntityEventScript(ENTITY_THOMAS);
                                        ClearEntityEventScript(ENTITY_POPURI);
                                        ClearEntityEventScript(ENTITY_DOUG);
                                        PlacePlayerAtFarmhouseBed();
                                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                                        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                        return;
                                    }
                                }
                                else
                                {
                                    if (VarGet(VAR_COW_FESTIVAL_SESSION_STATE) == FESTIVAL_PHASE_INITIAL)
                                    {
                                        if (!(var_2 == 18 && var_3 == 1))
                                        {
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
                                            SetTalkNameplateCharacter(ENTITY_BARLEY);
                                            ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_CowFestivalStillInProgressExitWarning);
                                            CloseTalkWindow();
                                            var_7 = 0;
                                        }
                                        else
                                        {
                                            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            OpenTalkWindow();
                                            ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_PlayerReturnsToWorkAfterFestival);
                                            CloseTalkWindow();
                                            DisableScriptedNpcControl();
                                            VarSet(VAR_COW_FESTIVAL_SESSION_STATE, FESTIVAL_PHASE_ADVANCED);
                                            ClearContestAnimal(ANIMAL_KIND_COW);
                                            VarSet(VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
                                            ClearEntityEventScript(ENTITY_RICK);
                                            ClearEntityEventScript(ENTITY_POPURI);
                                            ClearEntityEventScript(ENTITY_BARLEY);
                                            ClearEntityEventScript(ENTITY_MAY);
                                            ClearEntityEventScript(ENTITY_BASIL);
                                            ClearEntityEventScript(ENTITY_MARY);
                                            ClearEntityEventScript(ENTITY_THOMAS);
                                            ClearEntityEventScript(ENTITY_STU);
                                            ClearEntityEventScript(ENTITY_DOCTOR);
                                            ClearEntityEventScript(ENTITY_ELLI);
                                            ClearEntityEventScript(ENTITY_CARTER);
                                            MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1);
                                            MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2);
                                            MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3);
                                            ClearEntityEventScript(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1);
                                            ClearEntityEventScript(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2);
                                            ClearEntityEventScript(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3);
                                            PlacePlayerAtFarmhouseBed();
                                            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                                            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            return;
                                        }
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
                                        {
                                            if (!(var_2 == 18 && var_3 == 1))
                                            {
                                                OpenTalkWindow();
                                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                                SetTalkNameplateCharacter(ENTITY_THOMAS);
                                                ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_HorseRaceStillInProgressExitWarning);
                                                CloseTalkWindow();
                                                var_7 = 0;
                                            }
                                            else
                                            {
                                                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                OpenTalkWindow();
                                                ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_PlayerReturnsToWorkAfterFestival);
                                                CloseTalkWindow();
                                                DisableScriptedNpcControl();
                                                VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE, FESTIVAL_PHASE_ADVANCED);
                                                ClearContestAnimal(ANIMAL_KIND_HORSE);
                                                VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
                                                ClearEntityEventScript(ENTITY_THOMAS);
                                                ClearEntityEventScript(ENTITY_BARLEY);
                                                ClearEntityEventScript(ENTITY_SAIBARA);
                                                ClearEntityEventScript(ENTITY_ZACK);
                                                ClearEntityEventScript(ENTITY_GOTZ);
                                                ClearEntityEventScript(ENTITY_GRAY);
                                                ClearEntityEventScript(ENTITY_MARY);
                                                ClearEntityEventScript(ENTITY_DOUG);
                                                ClearEntityEventScript(ENTITY_ELLI);
                                                ClearEntityEventScript(ENTITY_DOCTOR);
                                                ClearEntityEventScript(ENTITY_CARTER);
                                                ClearEntityEventScript(ENTITY_LILLIA);
                                                ClearEntityEventScript(ENTITY_RICK);
                                                ClearEntityEventScript(ENTITY_HARRIS);
                                                ClearEntityEventScript(ENTITY_DUKE);
                                                PlacePlayerAtFarmhouseBed();
                                                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                                                FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                return;
                                            }
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_SHEEP_FESTIVAL_ACTIVE) == FESTIVAL_PHASE_INITIAL)
                                            {
                                                if (!(var_2 == 18 && var_3 == 1))
                                                {
                                                    OpenTalkWindow();
                                                    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                                                    SetTalkNameplateCharacter(ENTITY_BARLEY);
                                                    ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_SheepFestivalStillInProgressExitWarning);
                                                    CloseTalkWindow();
                                                    var_7 = 0;
                                                }
                                                else
                                                {
                                                    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    OpenTalkWindow();
                                                    ShowTalkMessage(gText_FestivalEvent_TownSquareExitGuard_FromSouthTownEntrance_PlayerReturnsToWorkAfterFestival);
                                                    CloseTalkWindow();
                                                    DisableScriptedNpcControl();
                                                    VarSet(VAR_SHEEP_FESTIVAL_ACTIVE, FESTIVAL_PHASE_ADVANCED);
                                                    ClearContestAnimal(ANIMAL_KIND_SHEEP);
                                                    VarSet(VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
                                                    ClearEntityEventScript(ENTITY_RICK);
                                                    ClearEntityEventScript(ENTITY_KAREN);
                                                    ClearEntityEventScript(ENTITY_BARLEY);
                                                    ClearEntityEventScript(ENTITY_MAY);
                                                    ClearEntityEventScript(ENTITY_HARRIS);
                                                    ClearEntityEventScript(ENTITY_ANNA);
                                                    ClearEntityEventScript(ENTITY_THOMAS);
                                                    ClearEntityEventScript(ENTITY_GOTZ);
                                                    ClearEntityEventScript(ENTITY_GRAY);
                                                    ClearEntityEventScript(ENTITY_JEFF);
                                                    MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1);
                                                    MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2);
                                                    MoveEntityOffMap(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3);
                                                    ClearEntityEventScript(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1);
                                                    ClearEntityEventScript(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2);
                                                    ClearEntityEventScript(ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3);
                                                    PlacePlayerAtFarmhouseBed();
                                                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                                                    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                                    return;
                                                }
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                {
                                                    VarSet(VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                    ClearEntityEventScript(ENTITY_SASHA);
                                                    ClearEntityEventScript(ENTITY_ANNA);
                                                    ClearEntityEventScript(ENTITY_MANNA);
                                                    DisableScriptedNpcControl();
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        if (var_7)
        {
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_SOUTH_SIDE_TOWN, X(1272), Y(24));
            SetEntityPosition(ENTITY_PLAYER, X(1272), Y(24), FACING_DOWN);
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            MoveEntityYTo(ENTITY_PLAYER, Y(396), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
        }
    }
}
