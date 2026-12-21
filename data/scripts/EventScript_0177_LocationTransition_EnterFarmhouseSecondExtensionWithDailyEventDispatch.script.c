#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0177_LocationTransition_EnterFarmhouseSecondExtensionWithDailyEventDispatch.h"

void EventScript_0177_LocationTransition_EnterFarmhouseSecondExtensionWithDailyEventDispatch(void)
{
    int var_0, var_1, var_2;
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        if (IsPlayerRidingHorse() == TRUE)
        {
            OpenTalkWindow();
            ShowInstantTalkMessage(gText_LocationTransition_EnterFarmhouseSecondExtensionWithDailyEventDispatch);
            CloseTalkWindow();
            return;
        }
        if (IsFireplaceLitOnMap(MAP_FARMHOUSE))
        {
            switch (VarGet(VAR_SEASON))
            {
                case SEASON_SPRING:
                    ChangePlayerStaminaAndFatigue(0, 1);
                    break;
                case SEASON_SUMMER:
                    ChangePlayerStaminaAndFatigue(0, 2);
                    break;
                case SEASON_FALL:
                    ChangePlayerStaminaAndFatigue(0, 1);
                    break;
                case SEASON_WINTER:
                    ChangePlayerStaminaAndFatigue(0, NEG(1));
                    break;
            }
        }
        VarSet(VAR_ENTERED_FARMHOUSE_TODAY, TRUE);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_FARMHOUSE, X(304), Y(208));
        SetEntityPosition(ENTITY_PLAYER, X(304), Y(208), FACING_UP);
        var_0 = VarGet(VAR_SEASON);
        var_1 = VarGet(VAR_DAY);
        var_2 = VarGet(VAR_HOUR);
        if (VarGet(VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_0 == SEASON_FALL && var_1 == DAY_30)
        {
            if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                if (var_2 >= 12 && var_2 < 18)
                {
                    VarSet(VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_1373_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration);
                }
            }
        }
        else
        {
            if (VarGet(VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_0 == SEASON_WINTER && var_1 == DAY_24)
            {
                if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                {
                    if (var_2 >= 12 && var_2 < 18)
                    {
                        VarSet(VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_1392_FestivalEvent_StarryNight_SpouseAndChildCelebration);
                    }
                }
            }
        }
        if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            if (VarGet(VAR_CHILD_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_CHILD_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0627_FamilyEvent_Rick_BabyBirthday);
            }
            else
            {
                if (IsCharacterBirthdayToday(ENTITY_RICK) == TRUE && (VarGet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                {
                    VarSet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0642_FamilyEvent_Rick_SpouseBirthdayDinner);
                }
                else
                {
                    if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                    {
                        VarSet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0657_FamilyEvent_Rick_PlayerBirthdayDinner);
                    }
                    else
                    {
                        if (var_2 >= 0 && var_2 < 6)
                        {
                            RemoveEventIcon(EVENT_ICON_SLOT_0);
                            RemoveEventIcon(EVENT_ICON_SLOT_1);
                            ClearEntityEventScript(ENTITY_RICK);
                            ClearEntityEventScript(ENTITY_CHILD);
                            VarSet(VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                            VarSet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                            VarSet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                        }
                    }
                }
            }
        }
        if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            if (VarGet(VAR_CHILD_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_CHILD_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0618_FamilyEvent_Kai_BabyBirthday);
            }
            else
            {
                if (IsCharacterBirthdayToday(ENTITY_KAI) == TRUE && (VarGet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                {
                    VarSet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0633_FamilyEvent_Kai_SpouseBirthdayDinner);
                }
                else
                {
                    if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                    {
                        VarSet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0648_FamilyEvent_Kai_PlayerBirthdayDinner);
                    }
                    else
                    {
                        if (var_2 >= 0 && var_2 < 6)
                        {
                            RemoveEventIcon(EVENT_ICON_SLOT_0);
                            RemoveEventIcon(EVENT_ICON_SLOT_1);
                            ClearEntityEventScript(ENTITY_KAI);
                            ClearEntityEventScript(ENTITY_CHILD);
                            VarSet(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                            VarSet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                            VarSet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                        }
                    }
                }
            }
        }
        if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            if (VarGet(VAR_CHILD_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_CHILD_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0621_FamilyEvent_Cliff_BabyBirthday);
            }
            else
            {
                if (IsCharacterBirthdayToday(ENTITY_CLIFF) == TRUE && (VarGet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                {
                    VarSet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0636_FamilyEvent_Cliff_SpouseBirthdayDinner);
                }
                else
                {
                    if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                    {
                        VarSet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0651_FamilyEvent_Cliff_PlayerBirthdayDinner);
                    }
                    else
                    {
                        if (var_2 >= 0 && var_2 < 6)
                        {
                            RemoveEventIcon(EVENT_ICON_SLOT_0);
                            RemoveEventIcon(EVENT_ICON_SLOT_1);
                            ClearEntityEventScript(ENTITY_CLIFF);
                            ClearEntityEventScript(ENTITY_CHILD);
                            VarSet(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                            VarSet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                            VarSet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                        }
                    }
                }
            }
        }
        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            if (VarGet(VAR_CHILD_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_CHILD_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0630_FamilyEvent_Gray_BabyBirthday);
            }
            else
            {
                if (IsCharacterBirthdayToday(ENTITY_GRAY) == TRUE && (VarGet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                {
                    VarSet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0645_FamilyEvent_Gray_SpouseBirthdayDinner);
                }
            }
            if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0660_FamilyEvent_Gray_PlayerBirthdayDinner);
            }
            else
            {
                if (var_2 >= 0 && var_2 < 6)
                {
                    RemoveEventIcon(EVENT_ICON_SLOT_0);
                    RemoveEventIcon(EVENT_ICON_SLOT_1);
                    ClearEntityEventScript(ENTITY_GRAY);
                    ClearEntityEventScript(ENTITY_CHILD);
                    VarSet(VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                    VarSet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                    VarSet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                }
            }
        }
        if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            if (VarGet(VAR_CHILD_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_CHILD_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0624_FamilyEvent_Doctor_BabyBirthday);
            }
            else
            {
                if (IsCharacterBirthdayToday(ENTITY_DOCTOR) == TRUE && (VarGet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                {
                    VarSet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0639_FamilyEvent_Doctor_SpouseBirthdayDinner);
                }
                else
                {
                    if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                    {
                        VarSet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                        JumpToScript(EventScript_0654_FamilyEvent_Doctor_PlayerBirthdayDinner);
                    }
                    else
                    {
                        if (var_2 >= 0 && var_2 < 6)
                        {
                            RemoveEventIcon(EVENT_ICON_SLOT_0);
                            RemoveEventIcon(EVENT_ICON_SLOT_1);
                            ClearEntityEventScript(ENTITY_ELLI);
                            ClearEntityEventScript(ENTITY_CHILD);
                            VarSet(VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                            VarSet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                            VarSet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                        }
                    }
                }
            }
        }
        if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            if (VarGet(VAR_CHILD_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_CHILD_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0877_FamilyEvent_Kappa_BabyBirthday);
            }
            else
            {
                if (IsCharacterBirthdayToday(ENTITY_KAPPA) == TRUE && (VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                {
                    VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0886_FamilyEvent_Kappa_SpouseBirthdayDinner);
                }
            }
            if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0895_FamilyEvent_Kappa_PlayerBirthdayDinner);
            }
            else
            {
                if (var_2 >= 0 && var_2 < 6)
                {
                    RemoveEventIcon(EVENT_ICON_SLOT_0);
                    RemoveEventIcon(EVENT_ICON_SLOT_1);
                    ClearEntityEventScript(ENTITY_KAPPA);
                    ClearEntityEventScript(ENTITY_CHILD);
                    VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                    VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                    VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_COMPLETED);
                }
            }
        }
        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            if (VarGet(VAR_CHILD_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_CHILD_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0880_FamilyEvent_Won_BabyBirthday);
            }
            else
            {
                if (IsCharacterBirthdayToday(ENTITY_WON) == TRUE && (VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                {
                    VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0889_FamilyEvent_Won_SpouseBirthdayDinner);
                }
            }
            if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0898_FamilyEvent_Won_PlayerBirthdayDinner);
            }
            else
            {
                if (var_2 >= 0 && var_2 < 6)
                {
                    RemoveEventIcon(EVENT_ICON_SLOT_0);
                    RemoveEventIcon(EVENT_ICON_SLOT_1);
                    ClearEntityEventScript(ENTITY_WON);
                    ClearEntityEventScript(ENTITY_CHILD);
                    VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                    VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                    VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_COMPLETED);
                }
            }
        }
        if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            if (VarGet(VAR_CHILD_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_CHILD_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0874_FamilyEvent_Gourmet_BabyBirthday);
            }
            else
            {
                if (IsCharacterBirthdayToday(ENTITY_GOURMET) == TRUE && (VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
                {
                    VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                    JumpToScript(EventScript_0883_FamilyEvent_Gourmet_SpouseBirthdayDinner);
                }
            }
            if (VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1 && (VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_NOT_STARTED || VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_COMPLETED) && (var_2 >= 18 && var_2 <= 23))
            {
                VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                JumpToScript(EventScript_0892_FamilyEvent_Gourmet_PlayerBirthdayDinner);
            }
            else
            {
                if (var_2 >= 0 && var_2 < 6)
                {
                    RemoveEventIcon(EVENT_ICON_SLOT_0);
                    RemoveEventIcon(EVENT_ICON_SLOT_1);
                    ClearEntityEventScript(ENTITY_GOURMET);
                    ClearEntityEventScript(ENTITY_CHILD);
                    VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
                    VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
                    VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_COMPLETED);
                }
            }
            if (GetEntityMapId(ENTITY_GOURMET) == MAP_FARMHOUSE && (X(GetEntityX(ENTITY_GOURMET)) != X(440) && Y(GetEntityY(ENTITY_GOURMET)) != Y(NEG(48))))
            {
                if (VarGet(VAR_HOUR) >= 11 && VarGet(VAR_HOUR) < 13)
                {
                    if (VarGet(VAR_GOURMET_LUNCH_VISIT_OCCURRED_THIS_MONTH) == FALSE)
                    {
                        if (RandomIntInclusive(0, 3) == 0)
                        {
                            if (GetMarriageCandidateLove(ENTITY_GOURMET) >= LOVE_HEART_RED_MIN)
                            {
                                JumpToScript(EventScript_0921_FamilyEvent_Gourmet_MonthlyLunchVisit);
                            }
                        }
                    }
                }
                else
                {
                    if (VarGet(VAR_HOUR) >= 20 && VarGet(VAR_HOUR) < 22)
                    {
                        if (VarGet(VAR_GOURMET_DINNER_VISIT_OCCURRED_THIS_MONTH) == FALSE)
                        {
                            if (RandomIntInclusive(0, 3) == 0)
                            {
                                if (GetMarriageCandidateLove(ENTITY_GOURMET) >= LOVE_HEART_RED_MIN)
                                {
                                    JumpToScript(EventScript_0922_FamilyEvent_Gourmet_MonthlyDinnerVisit);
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
