#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0367_LocationTransition_EnterFarmWithDailyEventDispatch.h"

void EventScript_0367_LocationTransition_EnterFarmWithDailyEventDispatch(void)
{
    int unused_0, var_1, var_2, var_3, var_4, var_5, var_6;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_DOWN)
    {
        if (VarGet(VAR_WEATHER_TODAY) == WEATHER_TYPHOON)
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_TyphoonBlocksOutdoorTravel);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
            }
            MoveEntityYTo(ENTITY_PLAYER, Y(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            return;
        }
        if (VarGet(VAR_WEATHER_TODAY) == WEATHER_SNOWSTORM)
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_SnowstormBlocksOutdoorTravel);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            if (IsPlayerHoldingNothing() == TRUE)
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
            }
            else
            {
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
            }
            MoveEntityYTo(ENTITY_PLAYER, Y(200), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            return;
        }
        if (VarGet(VAR_KAI_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            SetTalkNameplateCharacter(ENTITY_KAI);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_HeyNickNameWhereAreYouGoing);
            CloseTalkWindow();
            return;
        }
        else
        {
            if (VarGet(VAR_CLIFF_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CLIFF);
                ShowTalkHeartIndicator(ENTITY_CLIFF);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_CliffRickOrGrayAsksWhereYouAreGoing);
#elif defined(REGION_US)
                ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_HeyNickNameWhereAreYouGoing);
#endif
                CloseTalkWindow();
                return;
            }
            else
            {
                if (VarGet(VAR_DOCTOR_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                {
                    OpenTalkWindow();
                    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                    SetTalkNameplateCharacter(ENTITY_DOCTOR);
                    ShowTalkHeartIndicator(ENTITY_DOCTOR);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_DoctorAsksWhereYouAreGoing);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_HeyNickNameWhereAreYouGoing);
#endif
                    CloseTalkWindow();
                    return;
                }
                else
                {
                    if (VarGet(VAR_RICK_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                    {
                        OpenTalkWindow();
                        SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                        SetTalkNameplateCharacter(ENTITY_RICK);
                        ShowTalkHeartIndicator(ENTITY_RICK);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_CliffRickOrGrayAsksWhereYouAreGoing);
#elif defined(REGION_US)
                        ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_HeyNickNameWhereAreYouGoing);
#endif
                        CloseTalkWindow();
                        return;
                    }
                    else
                    {
                        if (VarGet(VAR_GRAY_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                        {
                            OpenTalkWindow();
                            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                            SetTalkNameplateCharacter(ENTITY_GRAY);
                            ShowTalkHeartIndicator(ENTITY_GRAY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                            ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_CliffRickOrGrayAsksWhereYouAreGoing);
#elif defined(REGION_US)
                            ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_HeyNickNameWhereAreYouGoing);
#endif
                            CloseTalkWindow();
                            return;
                        }
                        else
                        {
                            if (VarGet(VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                            {
                                OpenTalkWindow();
                                SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
                                SetTalkNameplateCharacter(ENTITY_KAPPA);
                                ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_KappaAsksWhereYouAreGoing);
                                CloseTalkWindow();
                                return;
                            }
                            else
                            {
                                if (VarGet(VAR_WON_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                {
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_WON);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                    ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_WonAsksWhereYouAreGoing);
#elif defined(REGION_US)
                                    ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_HeyNickNameWhereAreYouGoing);
#endif
                                    CloseTalkWindow();
                                    return;
                                }
                                else
                                {
                                    if (VarGet(VAR_GOURMET_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                    {
                                        OpenTalkWindow();
                                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                        SetTalkNameplateCharacter(ENTITY_GOURMET);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                        ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_GourmetAsksWhereYouAreGoing);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_HeyNickNameWhereAreYouGoing);
#endif
                                        CloseTalkWindow();
                                        return;
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                        {
                                            DisableScriptedNpcControl();
                                            VarSet(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                            VarSet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                                            VarSet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                                            RemoveEventIcon(EVENT_ICON_SLOT_0);
                                            RemoveEventIcon(EVENT_ICON_SLOT_1);
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                            {
                                                DisableScriptedNpcControl();
                                                VarSet(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                VarSet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                VarSet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                RemoveEventIcon(EVENT_ICON_SLOT_0);
                                                RemoveEventIcon(EVENT_ICON_SLOT_1);
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                {
                                                    DisableScriptedNpcControl();
                                                    VarSet(VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                    VarSet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                    VarSet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                    RemoveEventIcon(EVENT_ICON_SLOT_0);
                                                    RemoveEventIcon(EVENT_ICON_SLOT_1);
                                                }
                                                else
                                                {
                                                    if (VarGet(VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                    {
                                                        DisableScriptedNpcControl();
                                                        VarSet(VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                        VarSet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                        VarSet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                        RemoveEventIcon(EVENT_ICON_SLOT_0);
                                                        RemoveEventIcon(EVENT_ICON_SLOT_1);
                                                    }
                                                    else
                                                    {
                                                        if (VarGet(VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                        {
                                                            DisableScriptedNpcControl();
                                                            VarSet(VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                            VarSet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                            VarSet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                            RemoveEventIcon(EVENT_ICON_SLOT_0);
                                                            RemoveEventIcon(EVENT_ICON_SLOT_1);
                                                        }
                                                        else
                                                        {
                                                            if (VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                            {
                                                                DisableScriptedNpcControl();
                                                                VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                RemoveEventIcon(EVENT_ICON_SLOT_0);
                                                                RemoveEventIcon(EVENT_ICON_SLOT_1);
                                                            }
                                                            else
                                                            {
                                                                if (VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                {
                                                                    DisableScriptedNpcControl();
                                                                    VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                    VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                    VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                    RemoveEventIcon(EVENT_ICON_SLOT_0);
                                                                    RemoveEventIcon(EVENT_ICON_SLOT_1);
                                                                }
                                                                else
                                                                {
                                                                    if (VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                    {
                                                                        DisableScriptedNpcControl();
                                                                        VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                        VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                        VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                        RemoveEventIcon(EVENT_ICON_SLOT_0);
                                                                        RemoveEventIcon(EVENT_ICON_SLOT_1);
                                                                    }
                                                                    else
                                                                    {
                                                                        if (VarGet(VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                        {
                                                                            DisableScriptedNpcControl();
                                                                            ClearEntityEventScript(ENTITY_KAI);
                                                                            ClearEntityEventScript(ENTITY_CHILD);
                                                                            VarSet(VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                        }
                                                                        else
                                                                        {
                                                                            if (VarGet(VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                            {
                                                                                DisableScriptedNpcControl();
                                                                                ClearEntityEventScript(ENTITY_CLIFF);
                                                                                ClearEntityEventScript(ENTITY_CHILD);
                                                                                VarSet(VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                            }
                                                                            else
                                                                            {
                                                                                if (VarGet(VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                                {
                                                                                    DisableScriptedNpcControl();
                                                                                    ClearEntityEventScript(ENTITY_DOCTOR);
                                                                                    ClearEntityEventScript(ENTITY_CHILD);
                                                                                    VarSet(VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                                }
                                                                                else
                                                                                {
                                                                                    if (VarGet(VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                                    {
                                                                                        DisableScriptedNpcControl();
                                                                                        ClearEntityEventScript(ENTITY_RICK);
                                                                                        ClearEntityEventScript(ENTITY_CHILD);
                                                                                        VarSet(VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (VarGet(VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                                        {
                                                                                            DisableScriptedNpcControl();
                                                                                            ClearEntityEventScript(ENTITY_GRAY);
                                                                                            ClearEntityEventScript(ENTITY_CHILD);
                                                                                            VarSet(VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            if (VarGet(VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                                            {
                                                                                                DisableScriptedNpcControl();
                                                                                                ClearEntityEventScript(ENTITY_CHILD);
                                                                                                VarSet(VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                if (VarGet(VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                                                {
                                                                                                    DisableScriptedNpcControl();
                                                                                                    ClearEntityEventScript(ENTITY_WON);
                                                                                                    ClearEntityEventScript(ENTITY_CHILD);
                                                                                                    VarSet(VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                                                                                                }
                                                                                                else
                                                                                                {
                                                                                                    if (VarGet(VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
                                                                                                    {
                                                                                                        DisableScriptedNpcControl();
                                                                                                        ClearEntityEventScript(ENTITY_GOURMET);
                                                                                                        ClearEntityEventScript(ENTITY_CHILD);
                                                                                                        VarSet(VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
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
            }
        }
        if (VarGet(VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            OpenTalkWindow();
            switch (RandomIntInclusive(0, 4))
            {
                case 0:
                    SetTalkNameplateCharacter(ENTITY_POPURI);
                    SetTalkPortrait(TALK_PORTRAIT_POPURI_NORMAL);
                    break;
                case 1:
                    SetTalkNameplateCharacter(ENTITY_MARY);
                    SetTalkPortrait(TALK_PORTRAIT_MARY_NORMAL);
                    break;
                case 2:
                    SetTalkNameplateCharacter(ENTITY_KAREN);
                    SetTalkPortrait(TALK_PORTRAIT_KAREN_NORMAL);
                    break;
                case 3:
                    SetTalkNameplateCharacter(ENTITY_ELLI);
                    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                    break;
                case 4:
                    SetTalkNameplateCharacter(ENTITY_ANN);
                    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                    break;
            }
            ShowTalkMessage(gText_LocationTransition_EnterFarmWithDailyEventDispatch_WhatAreYouDoing);
            CloseTalkWindow();
            return;
        }
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_FARM, X(228), Y(120));
        SetEntityPosition(ENTITY_PLAYER, X(228), Y(120), FACING_DOWN);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_4 = VarGet(VAR_HOUR);
        var_3 = VarGet(VAR_DAY_OF_WEEK);
        var_5 = VarGet(VAR_WEATHER_TODAY);
        var_6 = VarGet(VAR_YEAR);
        if (VarGet(VAR_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE) == FESTIVAL_INVITATION_NOT_TRIGGERED && var_1 == SEASON_SPRING && var_2 == DAY_17 && (var_4 >= 6 && var_4 < 12))
        {
            VarSet(VAR_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_IN_PROGRESS);
            JumpToScript(EventScript_1159_FestivalEvent_HorseRace_EntryInvitation);
        }
        else
        {
            if (VarGet(VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE) == FESTIVAL_INVITATION_NOT_TRIGGERED && var_1 == SEASON_SPRING && var_2 == DAY_21 && (var_4 >= 6 && var_4 < 12))
            {
                VarSet(VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_IN_PROGRESS);
                JumpToScript(EventScript_1179_FestivalEvent_CookingFestival_Invitation);
            }
            else
            {
                if (VarGet(VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE) == FESTIVAL_INVITATION_NOT_TRIGGERED && var_1 == SEASON_SPRING && var_2 == DAY_30 && (var_4 >= 6 && var_4 < 12))
                {
                    VarSet(VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_IN_PROGRESS);
                    JumpToScript(EventScript_1210_FestivalEvent_FrisbeeTournament_DogEntryInvitation_Zack);
                }
                else
                {
                    if (VarGet(VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE) == FESTIVAL_INVITATION_NOT_TRIGGERED && var_1 == SEASON_SUMMER && var_2 == DAY_06 && (var_4 >= 6 && var_4 < 12))
                    {
                        VarSet(VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_IN_PROGRESS);
                        JumpToScript(EventScript_1226_FestivalEvent_ChickenFestival_EntryInvitation);
                    }
                    else
                    {
                        if (VarGet(VAR_COW_FESTIVAL_INVITATION_EVENT_STATE) == FESTIVAL_INVITATION_NOT_TRIGGERED && var_1 == SEASON_SUMMER && var_2 == DAY_19 && (var_4 >= 6 && var_4 < 12))
                        {
                            VarSet(VAR_COW_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_IN_PROGRESS);
                            JumpToScript(EventScript_1244_FestivalEvent_CowFestival_Invitation);
                        }
                        else
                        {
                            if (VarGet(VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE) == FESTIVAL_INVITATION_NOT_TRIGGERED && var_1 == SEASON_FALL && var_2 == DAY_02 && (var_4 >= 6 && var_4 < 12))
                            {
                                VarSet(VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_IN_PROGRESS);
                                JumpToScript(EventScript_1283_FestivalEvent_MusicFestival_Invitation_Carter);
                            }
                            else
                            {
                                if (VarGet(VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE) == FESTIVAL_INVITATION_NOT_TRIGGERED && var_1 == SEASON_FALL && var_2 == DAY_08 && (var_4 >= 6 && var_4 < 12))
                                {
                                    VarSet(VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_IN_PROGRESS);
                                    JumpToScript(EventScript_1296_FestivalEvent_HarvestFestival_Invitation);
                                }
                                else
                                {
                                    if (VarGet(VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE) == FESTIVAL_INVITATION_NOT_TRIGGERED && var_1 == SEASON_FALL && var_2 == DAY_17 && (var_4 >= 6 && var_4 < 12))
                                    {
                                        VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_IN_PROGRESS);
                                        JumpToScript(EventScript_1325_FestivalEvent_FallHorseRace_Invitation);
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE) == FESTIVAL_INVITATION_NOT_TRIGGERED && var_1 == SEASON_FALL && var_2 == DAY_20 && (var_4 >= 6 && var_4 < 12))
                                        {
                                            VarSet(VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_IN_PROGRESS);
                                            JumpToScript(EventScript_1345_FestivalEvent_SheepFestival_Invitation);
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_WINTER && var_2 == DAY_23 && (var_4 >= 6 && var_4 < 12))
                                            {
                                                if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                                                {
                                                    VarSet(VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                    JumpToScript(EventScript_1381_FestivalEvent_StarryNight_InvitationMailDelivery);
                                                }
                                            }
                                            else
                                            {
                                                if (var_6 == 1 && VarGet(VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_SPRING && var_2 == DAY_02 && (var_4 >= 6 && var_4 < 12))
                                                {
                                                    JumpToScript(EventScript_0746_FarmEvent_FarmIntroduction_ShippingTutorial);
                                                }
                                                else
                                                {
                                                    if (var_6 == 1 && VarGet(VAR_WON_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_SPRING && var_2 == DAY_03 && (var_4 >= 6 && var_4 < 12))
                                                    {
                                                        JumpToScript(EventScript_0819_NPCEvent_Won_Introduction);
                                                    }
                                                    else
                                                    {
                                                        if (var_6 >= 2 && VarGet(VAR_KAI_RETURN_GREETING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_SUMMER && var_2 == DAY_01 && HasMetNpc(ENTITY_KAI) == TRUE && (var_4 >= 6 && var_4 < 12) && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)
                                                        {
                                                            JumpToScript(EventScript_0806_NPCEvent_Kai_ReturnGreeting);
                                                        }
                                                        else
                                                        {
                                                            if (var_6 >= 2 && VarGet(VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_FALL && var_2 == DAY_01 && HasMetNpc(ENTITY_KAI) == TRUE && (var_4 >= 6 && var_4 < 12) && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                            {
                                                                JumpToScript(EventScript_0807_NPCEvent_Kai_LeavesAfterSummer);
                                                            }
                                                            else
                                                            {
                                                                if (var_6 == 1 && VarGet(VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_FALL && var_2 == DAY_14 && (var_4 >= 6 && var_4 < 12))
                                                                {
                                                                    JumpToScript(EventScript_0725_NPCEvent_Duke_GrapeHarvestInvitation);
                                                                }
                                                                else
                                                                {
                                                                    if (!(var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_14 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_FALL && var_2 == DAY_30 || var_1 == SEASON_WINTER && var_2 == DAY_14 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30) && VarGet(VAR_GOLDEN_LUMBER_WAS_ON_FARM_AT_DAY_START) == TRUE && HasGoldenLumberOnFarm() && (var_4 >= 6 && var_4 < 16))
                                                                    {
                                                                        if (VarGet(VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                                        {
                                                                            JumpToScript(EventScript_0828_NPCEvent_TownResidents_GoldenLumberAngerConfrontation);
                                                                        }
                                                                    }
                                                                    else
                                                                    {
                                                                        if (VarGet(VAR_GRAY_PURPLE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GRAY_BLUE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_3 == DAY_OF_WEEK_MONDAY && var_5 == WEATHER_SUNNY && (var_4 >= 6 && var_4 < 12) && GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_BLUE_MIN && IsPlayerHoldingNothing() == TRUE && (VarGet(VAR_PLAYER_RUCKSACK_UPGRADE_LEVEL) == RUCKSACK_UPGRADE_LARGE || VarGet(VAR_FARMHOUSE_HAS_SHELF) == TRUE) && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED && IsPlayerHoldingNothing() == TRUE)
                                                                        {
                                                                            VarSet(VAR_GRAY_BLUE_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                            JumpToScript(EventScript_0054_LoveEvent_Gray_03_BlueHeart_DiscussJewelryAndReceiveBrooch);
                                                                        }
                                                                        else
                                                                        {
                                                                            if (GetPendingTVShoppingItem() != TV_SHOPPING_ITEM_NONE)
                                                                            {
                                                                                if (IsTVShoppingDeliveryReady() == TRUE)
                                                                                {
                                                                                    if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                                                    {
                                                                                        switch (GetPendingTVShoppingItem())
                                                                                        {
                                                                                            case TV_SHOPPING_ITEM_CLOCK:
                                                                                                JumpToScript(EventScript_0597_TV_Shopping_DeliveryClock);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_MIRROR:
                                                                                                JumpToScript(EventScript_0596_TV_Shopping_DeliveryMirror);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_REFRIGERATOR:
                                                                                                JumpToScript(EventScript_0582_TV_Shopping_DeliveryRefrigerator);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_SHELF:
                                                                                                JumpToScript(EventScript_0583_TV_Shopping_DeliveryShelf);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_KITCHEN:
                                                                                                JumpToScript(EventScript_0584_TV_Shopping_DeliveryKitchen);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_CARPET:
                                                                                                JumpToScript(EventScript_0585_TV_Shopping_DeliveryCarpet);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_LARGE_BED:
                                                                                                JumpToScript(EventScript_0586_TV_Shopping_DeliveryLargeBed);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_KNIFE:
                                                                                                JumpToScript(EventScript_0587_TV_Shopping_DeliveryKnife);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_FRYING_PAN:
                                                                                                JumpToScript(EventScript_0588_TV_Shopping_DeliveryFryingPan);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_POT:
                                                                                                JumpToScript(EventScript_0589_TV_Shopping_DeliveryPot);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_MIXER:
                                                                                                JumpToScript(EventScript_0590_TV_Shopping_DeliveryMixer);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_WHISK:
                                                                                                JumpToScript(EventScript_0591_TV_Shopping_DeliveryWhisk);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_ROLLING_PIN:
                                                                                                JumpToScript(EventScript_0592_TV_Shopping_DeliveryRollingPin);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_OVEN:
                                                                                                JumpToScript(EventScript_0593_TV_Shopping_DeliveryOven);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_SEASONING_SET:
                                                                                                JumpToScript(EventScript_0594_TV_Shopping_DeliverySeasoningSet);
                                                                                                break;
                                                                                            case TV_SHOPPING_ITEM_POWER_BERRY:
                                                                                                if (IsPlayerHoldingNothing() == TRUE)
                                                                                                {
                                                                                                    JumpToScript(EventScript_0595_TV_Shopping_DeliveryPowerBerry);
                                                                                                }
                                                                                                break;
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                            else
                                                                            {
                                                                                if (VarGet(VAR_VAN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GAMECUBE_LINK_VAN_INTRODUCTION_AVAILABLE) == TRUE && var_3 == DAY_OF_WEEK_WEDNESDAY && var_5 == WEATHER_SUNNY && (var_4 >= 6 && var_4 < 12))
                                                                                {
                                                                                    JumpToScript(EventScript_0822_NPCEvent_Van_Introduction);
                                                                                }
                                                                                else
                                                                                {
                                                                                    if (VarGet(VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GAMECUBE_LINK_LOU_OR_RUBY_INTRODUCTION_AVAILABLE) == TRUE && var_3 == DAY_OF_WEEK_SUNDAY && var_5 == WEATHER_SUNNY && (var_4 >= 6 && var_4 < 12))
                                                                                    {
                                                                                        JumpToScript(EventScript_0823_NPCEvent_LouOrRuby_Introduction);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (VarGet(VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_WINTER && var_2 == DAY_02 && (var_4 >= 6 && var_4 < 12))
                                                                                        {
                                                                                            JumpToScript(EventScript_0747_NPCEvent_Thomas_RandomItemRequestChoice);
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            if (!(var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_14 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_FALL && var_2 == DAY_30 || var_1 == SEASON_WINTER && var_2 == DAY_14 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30) && VarGet(VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && var_5 == WEATHER_SUNNY && HasMetNpc(ENTITY_HARRIS) == TRUE && GetEntityMapId(ENTITY_THOMAS) != MAP_FARM && GetNpcFriendship(ENTITY_HARRIS) >= 200 && (var_4 >= 19 && var_4 < 21))
                                                                                            {
                                                                                                JumpToScript(EventScript_0749_NPCEvent_Harris_AjaLetterAdviceChoice);
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                if (!(var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_14 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_FALL && var_2 == DAY_30 || var_1 == SEASON_WINTER && var_2 == DAY_14 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30) && VarGet(VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE) == HARRIS_AJA_LETTER_ADVICE_TELL_HER_FEELINGS && VarGet(VAR_DAYS_SINCE_HARRIS_AJA_LETTER_ADVICE) == 20 && GetEntityMapId(ENTITY_THOMAS) != MAP_FARM && var_5 == WEATHER_SUNNY && (var_4 >= 19 && var_4 < 21))
                                                                                                {
                                                                                                    JumpToScript(EventScript_0750_NPCEvent_Harris_AjaLetterRejection_FollowupHarrisDialogue);
                                                                                                }
                                                                                                else
                                                                                                {
                                                                                                    if (VarGet(VAR_WON_APPLE_CHALLENGE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_2 == DAY_04 && (var_4 >= 6 && var_4 < 12) && WasNpcSpokenToToday(ENTITY_WON) == FALSE && IsPlayerHoldingNothing() == TRUE && GetMoney() >= 500)
                                                                                                    {
                                                                                                        JumpToScript(EventScript_0820_NPCEvent_Won_AppleChallenge);
                                                                                                    }
                                                                                                    else
                                                                                                    {
                                                                                                        if (VarGet(VAR_WON_VASE_PURCHASE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_2 == DAY_11 && (var_4 >= 6 && var_4 < 12) && WasNpcSpokenToToday(ENTITY_WON) == FALSE && VarGet(VAR_FARMHOUSE_HAS_VASE) == FALSE && GetMoney() >= 5000)
                                                                                                        {
                                                                                                            JumpToScript(EventScript_0821_NPCEvent_Won_VasePurchase);
                                                                                                        }
                                                                                                        else
                                                                                                        {
                                                                                                            if (VarGet(VAR_ENTERED_FARMHOUSE_TODAY) == FALSE)
                                                                                                            {
                                                                                                                if (!(var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_14 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_FALL && var_2 == DAY_30 || var_1 == SEASON_WINTER && var_2 == DAY_14 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30) && VarGet(VAR_BARLEY_FOAL_OFFER_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && HasMetNpc(ENTITY_BARLEY) == TRUE && var_1 == SEASON_SPRING && var_5 == WEATHER_SUNNY && (var_4 >= 6 && var_4 < 12))
                                                                                                                {
                                                                                                                    JumpToScript(EventScript_0005_FarmEvent_Foal_OfferToPlayer);
                                                                                                                }
                                                                                                                else
                                                                                                                {
                                                                                                                    if (!(var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_14 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_FALL && var_2 == DAY_30 || var_1 == SEASON_WINTER && var_2 == DAY_14 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30) && VarGet(VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_HORSE_GROWTH_STAGE) == ANIMAL_PET_GROWTH_STAGE_ADULT && var_5 == WEATHER_SUNNY && (var_4 >= 6 && var_4 < 12))
                                                                                                                    {
                                                                                                                        JumpToScript(EventScript_0006_FarmEvent_Horse_CareEvaluation);
                                                                                                                    }
                                                                                                                    else
                                                                                                                    {
                                                                                                                        if (!(var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_14 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_FALL && var_2 == DAY_30 || var_1 == SEASON_WINTER && var_2 == DAY_14 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30) && VarGet(VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DAYS_SINCE_FAILED_HORSE_YEAR_EVALUATION) == 120 && VarGet(VAR_HORSE_PRESENT) == FALSE && var_5 == WEATHER_SUNNY && (var_4 >= 6 && var_4 < 12))
                                                                                                                        {
                                                                                                                            JumpToScript(EventScript_0007_FarmEvent_Foal_MoveIntoStable);
                                                                                                                        }
                                                                                                                        else
                                                                                                                        {
                                                                                                                            if (!(var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_14 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_FALL && var_2 == DAY_30 || var_1 == SEASON_WINTER && var_2 == DAY_14 || var_1 == SEASON_WINTER && var_2 == DAY_24 || var_1 == SEASON_WINTER && var_2 == DAY_30) && VarGet(VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE) == ACHIEVEMENT_EVENT_COMPLETED && VarGet(VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_4 >= 6 && var_4 < 12))
                                                                                                                            {
                                                                                                                                JumpToScript(EventScript_0818_AchievementEvent_Fishing_CaughtEveryFishSpeciesZackCongratulations);
                                                                                                                            }
                                                                                                                            else
                                                                                                                            {
                                                                                                                                if (GetWaitingLetterCount() >= 10)
                                                                                                                                {
                                                                                                                                    JumpToScript(EventScript_0919_TutorialEvent_MailboxReminder);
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
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
}
