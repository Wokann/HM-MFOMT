#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0382_LocationTransition_EnterMineralClinic1FWithEventDispatch.h"

void EventScript_0382_LocationTransition_EnterMineralClinic1FWithEventDispatch(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        var_0 = FALSE;
        var_1 = VarGet(VAR_SEASON);
        var_2 = VarGet(VAR_DAY);
        var_4 = VarGet(VAR_HOUR);
        var_3 = VarGet(VAR_DAY_OF_WEEK);
        var_5 = VarGet(VAR_WEATHER_TODAY);
        var_6 = VarGet(VAR_YEAR);
        if (var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_18 || var_1 == SEASON_SPRING && var_2 == DAY_22 || var_1 == SEASON_SUMMER && var_2 == DAY_01 || var_1 == SEASON_SUMMER && var_2 == DAY_07 || var_1 == SEASON_SUMMER && var_2 == DAY_24 || var_1 == SEASON_SUMMER && var_2 == DAY_20 || var_1 == SEASON_FALL && var_2 == DAY_03 || var_1 == SEASON_FALL && var_2 == DAY_09 || var_1 == SEASON_FALL && var_2 == DAY_13 || var_1 == SEASON_FALL && var_2 == DAY_18 || var_1 == SEASON_FALL && var_2 == DAY_21 || var_1 == SEASON_WINTER && var_2 == DAY_30)
        {
            var_0 = FALSE;
        }
        else
        {
            if (VarGet(VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE) == TRUE || VarGet(VAR_ELLI_DOCTOR_WEDDING_MISSED) == TRUE)
            {
                var_0 = FALSE;
            }
            else
            {
                if (var_1 == SEASON_WINTER && var_2 == DAY_24)
                {
                    if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_DOCTOR)
                    {
                        if (var_4 >= 18)
                        {
                            var_0 = TRUE;
                        }
                    }
                    else
                    {
                        var_0 = FALSE;
                    }
                }
                else
                {
                    if (GetEntityMapId(ENTITY_DOCTOR) == MAP_MINERAL_CLINIC_1F)
                    {
                        if (GetNpcFriendship(ENTITY_DOCTOR) <= 200)
                        {
                            if (var_4 >= 9 && var_4 < 16)
                            {
                                var_0 = TRUE;
                            }
                        }
                        else
                        {
                            if (var_4 >= 9 && var_4 < 22)
                            {
                                var_0 = TRUE;
                            }
                        }
                    }
                }
            }
        }
        if (var_0 == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ChangeMap(MAP_MINERAL_CLINIC_1F, X(184), Y(320));
            SetEntityPosition(ENTITY_PLAYER, X(184), Y(320), FACING_UP);
            if (var_1 == SEASON_WINTER && var_2 == DAY_24 && var_4 >= 18)
            {
                if (VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_DOCTOR)
                {
                    JumpToScript(EventScript_1386_FestivalEvent_StarryNight_WithDoctorClosing);
                }
            }
            if (VarGet(VAR_DOCTOR_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_3 == DAY_OF_WEEK_MONDAY || var_3 == DAY_OF_WEEK_THURSDAY || var_3 == DAY_OF_WEEK_SATURDAY) && (var_4 >= 9 && var_4 < 16) && IsPlayerHoldingNothing() == TRUE && GetEntityMapId(ENTITY_DOCTOR) == MAP_MINERAL_CLINIC_1F && GetEntityMapId(ENTITY_ELLI) == MAP_MINERAL_CLINIC_1F)
            {
                VarSet(VAR_DOCTOR_BLACK_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0060_LoveEvent_Doctor_01_BlackHeart_TestBitterMedicine);
            }
            if (VarGet(VAR_DOCTOR_BLACK_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_DOCTOR_PURPLE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_3 == DAY_OF_WEEK_SUNDAY || var_3 == DAY_OF_WEEK_TUESDAY || var_3 == DAY_OF_WEEK_FRIDAY || var_3 == DAY_OF_WEEK_SATURDAY) && (var_4 >= 9 && var_4 < 16) && IsPlayerHoldingNothing() == TRUE && GetEntityMapId(ENTITY_DOCTOR) == MAP_MINERAL_CLINIC_1F && GetEntityMapId(ENTITY_ELLI) == MAP_MINERAL_CLINIC_1F && GetMarriageCandidateLove(ENTITY_DOCTOR) >= LOVE_HEART_PURPLE_MIN)
            {
                VarSet(VAR_DOCTOR_PURPLE_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0063_LoveEvent_Doctor_02_PurpleHeart_TestStrongMedicine);
            }
            if (VarGet(VAR_DOCTOR_PURPLE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_DOCTOR_BLUE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_3 == DAY_OF_WEEK_SUNDAY || var_3 == DAY_OF_WEEK_TUESDAY || var_3 == DAY_OF_WEEK_THURSDAY || var_3 == DAY_OF_WEEK_SATURDAY) && (var_4 >= 9 && var_4 < 16) && GetEntityMapId(ENTITY_DOCTOR) == MAP_MINERAL_CLINIC_1F && GetEntityMapId(ENTITY_ELLI) == MAP_MINERAL_CLINIC_1F && GetMarriageCandidateLove(ENTITY_DOCTOR) >= LOVE_HEART_BLUE_MIN && (VarGet(VAR_PLAYER_RUCKSACK_UPGRADE_LEVEL) == RUCKSACK_UPGRADE_LARGE || VarGet(VAR_FARMHOUSE_HAS_SHELF) == TRUE) && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED && IsPlayerHoldingNothing() == TRUE)
            {
                VarSet(VAR_DOCTOR_BLUE_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0066_LoveEvent_Doctor_03_BlueHeart_ReceiveNegativeIonAccessory);
            }
            if (VarGet(VAR_DOCTOR_BLUE_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_DOCTOR_YELLOW_HEART_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (var_3 == DAY_OF_WEEK_MONDAY || var_3 == DAY_OF_WEEK_FRIDAY || var_3 == DAY_OF_WEEK_SATURDAY) && (var_4 >= 9 && var_4 < 16) && IsPlayerHoldingNothing() == TRUE && GetEntityMapId(ENTITY_DOCTOR) == MAP_MINERAL_CLINIC_1F && GetEntityMapId(ENTITY_ELLI) == MAP_MINERAL_CLINIC_1F && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_DOCTOR) >= LOVE_HEART_YELLOW_MIN)
            {
                VarSet(VAR_DOCTOR_YELLOW_HEART_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0069_LoveEvent_Doctor_04_YellowHeart_DiscussPatientCare);
            }
            else
            {
                if (VarGet(VAR_ELLI_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_3 == DAY_OF_WEEK_WEDNESDAY || var_3 == DAY_OF_WEEK_MONDAY) && (var_4 >= 9 && var_4 < 19) && VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && GetEntityMapId(ENTITY_ELLI) == MAP_MINERAL_CLINIC_1F && GetEntityMapId(ENTITY_DOCTOR) == MAP_MINERAL_CLINIC_1F && IsPlayerHoldingNothing() == TRUE)
                {
                    VarSet(VAR_ELLI_INTRODUCTION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0085_NPCEvent_Elli_IntroductionTreatStusInjury);
                }
            }
            if (VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_3 == DAY_OF_WEEK_TUESDAY || var_3 == DAY_OF_WEEK_WEDNESDAY) && (var_4 >= 9 && var_4 < 19) && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_DOCTOR) < LOVE_HEART_PURPLE_MIN && HasMetNpc(ENTITY_DOCTOR) == TRUE && HasMetNpc(ENTITY_ELLI) == TRUE)
            {
                VarSet(VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_1012_RivalEvent_ElliAndDoctor_01_BlackHeart_ClinicMisunderstanding);
            }
            else
            {
                if (VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_NOT_STARTED && !(var_3 == DAY_OF_WEEK_TUESDAY || var_3 == DAY_OF_WEEK_WEDNESDAY) && var_6 >= 2 && (var_4 >= 9 && var_4 < 19) && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_DOCTOR) < LOVE_HEART_YELLOW_MIN)
                {
                    VarSet(VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_1018_RivalEvent_ElliAndDoctor_03_GreenHeart_DoctorFallsIll);
                }
                else
                {
                    if (VarGet(VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_3 == DAY_OF_WEEK_TUESDAY && (var_4 >= 13 && var_4 < 16) && GetNpcFriendship(ENTITY_DOCTOR) >= 150 && HasMetNpc(ENTITY_DOCTOR) == TRUE && GetEntityMapId(ENTITY_JEFF) == MAP_MINERAL_CLINIC_1F && GetEntityMapId(ENTITY_DOCTOR) == MAP_MINERAL_CLINIC_1F)
                    {
                        VarSet(VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0778_NPCEvent_Jeff_BloodTypeCorrection);
                    }
                    else
                    {
                        if (VarGet(VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_3 != DAY_OF_WEEK_WEDNESDAY && (var_4 >= 12 && var_4 < 19) && (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED) && HasMetNpc(ENTITY_DOCTOR) == TRUE && HasMetNpc(ENTITY_ELLI) == TRUE)
                        {
                            VarSet(VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                            JumpToScript(EventScript_0782_NPCEvent_Elli_StudiesMedicineForEllensLegs);
                        }
                    }
                }
            }
            FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationTransition_EnterMineralClinic1FWithEventDispatch_DoorIsLocked);
            CloseTalkWindow();
        }
    }
}
