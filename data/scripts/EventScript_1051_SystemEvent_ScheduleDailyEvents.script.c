#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1051_SystemEvent_ScheduleDailyEvents(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6;
    var_0 = VarGet(VAR_SEASON);
    var_1 = VarGet(VAR_DAY);
    var_3 = VarGet(VAR_HOUR);
    var_2 = VarGet(VAR_DAY_OF_WEEK);
    var_4 = VarGet(VAR_WEATHER_TODAY);
    if (!(var_0 == SEASON_SPRING && var_1 == DAY_01 || var_0 == SEASON_SPRING && var_1 == DAY_14 || var_0 == SEASON_SPRING && var_1 == DAY_18 || var_0 == SEASON_SPRING && var_1 == DAY_22 || var_0 == SEASON_SUMMER && var_1 == DAY_01 || var_0 == SEASON_SUMMER && var_1 == DAY_07 || var_0 == SEASON_SUMMER && var_1 == DAY_24 || var_0 == SEASON_SUMMER && var_1 == DAY_20 || var_0 == SEASON_FALL && var_1 == DAY_03 || var_0 == SEASON_FALL && var_1 == DAY_09 || var_0 == SEASON_FALL && var_1 == DAY_13 || var_0 == SEASON_FALL && var_1 == DAY_18 || var_0 == SEASON_FALL && var_1 == DAY_21 || var_0 == SEASON_FALL && var_1 == DAY_30 || var_0 == SEASON_WINTER && var_1 == DAY_14 || var_0 == SEASON_WINTER && var_1 == DAY_30))
    {
        if (VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
        {
            VarSet(VAR_RICK_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
            JumpToScript(EventScript_0030_LoveEvent_Rick_Wedding);
        }
        else
        {
            if (VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
            {
                VarSet(VAR_KAI_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
                JumpToScript(EventScript_0039_LoveEvent_Kai_Wedding);
            }
            else
            {
                if (VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                {
                    VarSet(VAR_CLIFF_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
                    JumpToScript(EventScript_0047_LoveEvent_Cliff_Wedding);
                }
                else
                {
                    if (VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                    {
                        VarSet(VAR_GRAY_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
                        JumpToScript(EventScript_0058_LoveEvent_Gray_Wedding);
                    }
                    else
                    {
                        if (VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                        {
                            VarSet(VAR_DOCTOR_MARRIAGE_STATE, MARRIAGE_STATE_WEDDING_IN_PROGRESS);
                            JumpToScript(EventScript_0073_LoveEvent_Doctor_Wedding);
                        }
                        else
                        {
                            if (VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                            {
                                VarSet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                JumpToScript(EventScript_0860_WeddingEvent_Kappa_Ceremony);
                            }
                            else
                            {
                                if (VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                                {
                                    VarSet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                    JumpToScript(EventScript_0861_WeddingEvent_Won_CeremonyAndNicknameSelection);
                                }
                                else
                                {
                                    if (VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                                    {
                                        VarSet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                        JumpToScript(EventScript_0859_WeddingEvent_Gourmet_CeremonyAndNicknameSelection);
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_RICK_KAREN_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DAYS_SINCE_RICK_FINAL_RIVAL_EVENT) >= 7)
                                        {
                                            if (GetNpcFriendship(ENTITY_KAREN) < 200 || (GetEntityMapId(ENTITY_PLAYER) == MAP_MOUNTAIN_COTTAGE || GetEntityMapId(ENTITY_PLAYER) == MAP_BEACH_HOUSE || GetEntityMapId(ENTITY_PLAYER) == MAP_TOWN_COTTAGE))
                                            {
                                                VarSet(VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE, TRUE);
                                            }
                                            else
                                            {
                                                if (GetNpcFriendship(ENTITY_KAREN) >= 200)
                                                {
                                                    VarSet(VAR_RICK_KAREN_WEDDING_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                    JumpToScript(EventScript_0945_RivalMarriageEvent_RickAndKaren_05_Wedding_Ceremony);
                                                }
                                            }
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_POPURI_KAI_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DAYS_SINCE_KAI_FINAL_RIVAL_EVENT) >= 7)
                                            {
                                                if (GetNpcFriendship(ENTITY_POPURI) < 200 || (GetEntityMapId(ENTITY_PLAYER) == MAP_MOUNTAIN_COTTAGE || GetEntityMapId(ENTITY_PLAYER) == MAP_BEACH_HOUSE || GetEntityMapId(ENTITY_PLAYER) == MAP_TOWN_COTTAGE))
                                                {
                                                    VarSet(VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE, TRUE);
                                                }
                                                else
                                                {
                                                    if (GetNpcFriendship(ENTITY_POPURI) >= 200)
                                                    {
                                                        VarSet(VAR_POPURI_KAI_WEDDING_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                        JumpToScript(EventScript_0966_RivalMarriageEvent_PopuriAndKai_05_Wedding_Ceremony);
                                                    }
                                                }
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DAYS_SINCE_CLIFF_FINAL_RIVAL_EVENT) >= 7)
                                                {
                                                    if (GetNpcFriendship(ENTITY_ANN) < 200 || (GetEntityMapId(ENTITY_PLAYER) == MAP_MOUNTAIN_COTTAGE || GetEntityMapId(ENTITY_PLAYER) == MAP_BEACH_HOUSE || GetEntityMapId(ENTITY_PLAYER) == MAP_TOWN_COTTAGE))
                                                    {
                                                        VarSet(VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE, TRUE);
                                                    }
                                                    else
                                                    {
                                                        if (GetNpcFriendship(ENTITY_ANN) >= 200)
                                                        {
                                                            VarSet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                            JumpToScript(EventScript_0986_RivalMarriageEvent_AnnAndCliff_05_Wedding_Ceremony);
                                                        }
                                                    }
                                                }
                                                else
                                                {
                                                    if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DAYS_SINCE_GRAY_FINAL_RIVAL_EVENT) >= 7)
                                                    {
                                                        if (GetNpcFriendship(ENTITY_MARY) < 200 || (GetEntityMapId(ENTITY_PLAYER) == MAP_MOUNTAIN_COTTAGE || GetEntityMapId(ENTITY_PLAYER) == MAP_BEACH_HOUSE || GetEntityMapId(ENTITY_PLAYER) == MAP_TOWN_COTTAGE))
                                                        {
                                                            VarSet(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE, TRUE);
                                                        }
                                                        else
                                                        {
                                                            if (GetNpcFriendship(ENTITY_MARY) >= 200)
                                                            {
                                                                VarSet(VAR_MARY_GRAY_WEDDING_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                JumpToScript(EventScript_1004_RivalMarriageEvent_MaryAndGray_05_Wedding_Ceremony);
                                                            }
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DAYS_SINCE_DOCTOR_FINAL_RIVAL_EVENT) >= 7)
                                                        {
                                                            if (GetNpcFriendship(ENTITY_ELLI) < 200 || (GetEntityMapId(ENTITY_PLAYER) == MAP_MOUNTAIN_COTTAGE || GetEntityMapId(ENTITY_PLAYER) == MAP_BEACH_HOUSE || GetEntityMapId(ENTITY_PLAYER) == MAP_TOWN_COTTAGE))
                                                            {
                                                                VarSet(VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE, TRUE);
                                                            }
                                                            else
                                                            {
                                                                if (GetNpcFriendship(ENTITY_ELLI) >= 200)
                                                                {
                                                                    VarSet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                    JumpToScript(EventScript_1024_RivalMarriageEvent_ElliAndDoctor_05_Wedding_Ceremony);
                                                                }
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED && GetEntityMapId(ENTITY_PLAYER) == MAP_FARMHOUSE)
                                                            {
                                                                var_5 = VarGet(VAR_SEASON) * 30 + VarGet(VAR_DAY);
                                                                var_6 = VarGet(VAR_WEDDING_SEASON) * 30 + VarGet(VAR_WEDDING_DAY);
                                                                if (var_5 < var_6)
                                                                {
                                                                    var_5 += 120;
                                                                }
                                                                if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 50 && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1 && VarGet(VAR_RICK_ANNIVERSARY_MORNING_REMINDER_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                                {
                                                                    VarSet(VAR_RICK_ANNIVERSARY_MORNING_REMINDER_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                    JumpToScript(EventScript_0613_FamilyEvent_Rick_FiftiethAnniversaryMountainCottageGift);
                                                                }
                                                                else
                                                                {
                                                                    if (VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                                                                    {
                                                                        VarSet(VAR_RICK_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                        JumpToScript(EventScript_0610_FamilyEvent_Rick_AnniversaryDateDialogueChoice);
                                                                    }
                                                                    else
                                                                    {
                                                                        if (VarGet(VAR_RICK_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_RICK) >= 65000 && var_5 >= var_6 + 30)
                                                                        {
                                                                            VarSet(VAR_RICK_PREGNANCY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                            JumpToScript(EventScript_0666_FamilyEvent_Rick_PregnancyDiscovery);
                                                                        }
                                                                        else
                                                                        {
                                                                            if (VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_CHILDBIRTH_EVENT_START && !(var_0 == SEASON_FALL && var_1 == DAY_15) && !(var_0 == SEASON_FALL && var_1 == DAY_23) && !(VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1))
                                                                            {
                                                                                VarSet(VAR_RICK_CHILDBIRTH_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                JumpToScript(EventScript_0671_FamilyEvent_Rick_Childbirth);
                                                                            }
                                                                            else
                                                                            {
                                                                                if (VarGet(VAR_RICK_CHILD_INJURY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
                                                                                {
                                                                                    VarSet(VAR_RICK_CHILD_INJURY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                    JumpToScript(EventScript_0696_FamilyEvent_Rick_ChildInjury);
                                                                                }
                                                                                else
                                                                                {
                                                                                    if (VarGet(VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START)
                                                                                    {
                                                                                        VarSet(VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                        JumpToScript(EventScript_0682_FamilyEvent_Rick_ChildFirstSteps);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (VarGet(VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetDaysSinceLastSpokenToNpc(ENTITY_RICK) >= 10 && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) == 0 && VarGet(VAR_CHILD_AGE_DAYS) == 0)
                                                                                        {
                                                                                            VarSet(VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                            JumpToScript(EventScript_0691_FamilyEvent_Rick_SpouseCollapseRecovery);
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                            }
                                                            else
                                                            {
                                                                if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED && GetEntityMapId(ENTITY_PLAYER) == MAP_FARMHOUSE)
                                                                {
                                                                    var_5 = VarGet(VAR_SEASON) * 30 + VarGet(VAR_DAY);
                                                                    var_6 = VarGet(VAR_WEDDING_SEASON) * 30 + VarGet(VAR_WEDDING_DAY);
                                                                    if (var_5 < var_6)
                                                                    {
                                                                        var_5 += 120;
                                                                    }
                                                                    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 50 && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1 && VarGet(VAR_KAI_ANNIVERSARY_MORNING_REMINDER_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                                    {
                                                                        VarSet(VAR_KAI_ANNIVERSARY_MORNING_REMINDER_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                        JumpToScript(EventScript_0601_FamilyEvent_Kai_FiftiethAnniversaryMountainCottageGift);
                                                                    }
                                                                    else
                                                                    {
                                                                        if (VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                                                                        {
                                                                            VarSet(VAR_KAI_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                            JumpToScript(EventScript_0598_FamilyEvent_Kai_AnniversaryDateDialogueChoice);
                                                                        }
                                                                        else
                                                                        {
                                                                            if (VarGet(VAR_KAI_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_KAI) >= 65000 && var_5 >= var_6 + 30)
                                                                            {
                                                                                VarSet(VAR_KAI_PREGNANCY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                JumpToScript(EventScript_0663_FamilyEvent_Kai_PregnancyDiscovery);
                                                                            }
                                                                            else
                                                                            {
                                                                                if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_CHILDBIRTH_EVENT_START && !(var_0 == SEASON_SUMMER && var_1 == DAY_03) && !(var_0 == SEASON_SUMMER && var_1 == DAY_10) && !(VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1))
                                                                                {
                                                                                    VarSet(VAR_KAI_CHILDBIRTH_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                    JumpToScript(EventScript_0668_FamilyEvent_Kai_Childbirth);
                                                                                }
                                                                                else
                                                                                {
                                                                                    if (VarGet(VAR_KAI_CHILD_INJURY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
                                                                                    {
                                                                                        VarSet(VAR_KAI_CHILD_INJURY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                        JumpToScript(EventScript_0693_FamilyEvent_Kai_ChildInjury);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (VarGet(VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START)
                                                                                        {
                                                                                            VarSet(VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                            JumpToScript(EventScript_0673_FamilyEvent_Kai_ChildFirstSteps);
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            if (VarGet(VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetDaysSinceLastSpokenToNpc(ENTITY_KAI) >= 10 && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) == 0 && VarGet(VAR_CHILD_AGE_DAYS) == 0)
                                                                                            {
                                                                                                VarSet(VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                JumpToScript(EventScript_0688_FamilyEvent_Kai_SpouseCollapse);
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED && GetEntityMapId(ENTITY_PLAYER) == MAP_FARMHOUSE)
                                                                    {
                                                                        var_5 = VarGet(VAR_SEASON) * 30 + VarGet(VAR_DAY);
                                                                        var_6 = VarGet(VAR_WEDDING_SEASON) * 30 + VarGet(VAR_WEDDING_DAY);
                                                                        if (var_5 < var_6)
                                                                        {
                                                                            var_5 += 120;
                                                                        }
                                                                        if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 50 && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1 && VarGet(VAR_CLIFF_ANNIVERSARY_MORNING_REMINDER_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                                        {
                                                                            VarSet(VAR_CLIFF_ANNIVERSARY_MORNING_REMINDER_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                            JumpToScript(EventScript_0605_FamilyEvent_Cliff_FiftiethAnniversaryMountainCottageGift);
                                                                        }
                                                                        else
                                                                        {
                                                                            if (VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                                                                            {
                                                                                VarSet(VAR_CLIFF_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                JumpToScript(EventScript_0602_FamilyEvent_Cliff_AnniversaryDateDialogueChoice);
                                                                            }
                                                                            else
                                                                            {
                                                                                if (VarGet(VAR_CLIFF_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_CLIFF) >= 65000 && var_5 >= var_6 + 30)
                                                                                {
                                                                                    VarSet(VAR_CLIFF_PREGNANCY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                    JumpToScript(EventScript_0664_FamilyEvent_Cliff_PregnancyDiscovery);
                                                                                }
                                                                                else
                                                                                {
                                                                                    if (VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_CHILDBIRTH_EVENT_START && !(var_0 == SEASON_SUMMER && var_1 == DAY_17) && !(var_0 == SEASON_SUMMER && var_1 == DAY_22) && !(VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1))
                                                                                    {
                                                                                        VarSet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                        JumpToScript(EventScript_0669_FamilyEvent_Cliff_Childbirth);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (VarGet(VAR_CLIFF_CHILD_INJURY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
                                                                                        {
                                                                                            VarSet(VAR_CLIFF_CHILD_INJURY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                            JumpToScript(EventScript_0694_FamilyEvent_Cliff_ChildInjury);
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            if (VarGet(VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START)
                                                                                            {
                                                                                                VarSet(VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                JumpToScript(EventScript_0676_FamilyEvent_Cliff_ChildFirstSteps);
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                if (VarGet(VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetDaysSinceLastSpokenToNpc(ENTITY_CLIFF) >= 10 && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) == 0 && VarGet(VAR_CHILD_AGE_DAYS) == 0)
                                                                                                {
                                                                                                    VarSet(VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                    JumpToScript(EventScript_0689_FamilyEvent_Cliff_SpouseCollapse);
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                    }
                                                                    else
                                                                    {
                                                                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED && GetEntityMapId(ENTITY_PLAYER) == MAP_FARMHOUSE)
                                                                        {
                                                                            var_5 = VarGet(VAR_SEASON) * 30 + VarGet(VAR_DAY);
                                                                            var_6 = VarGet(VAR_WEDDING_SEASON) * 30 + VarGet(VAR_WEDDING_DAY);
                                                                            if (var_5 < var_6)
                                                                            {
                                                                                var_5 += 120;
                                                                            }
                                                                            if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 50 && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1 && VarGet(VAR_GRAY_ANNIVERSARY_MORNING_REMINDER_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                                            {
                                                                                VarSet(VAR_GRAY_ANNIVERSARY_MORNING_REMINDER_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                JumpToScript(EventScript_0617_FamilyEvent_Gray_FiftiethAnniversaryMountainCottageGift);
                                                                            }
                                                                            else
                                                                            {
                                                                                if (VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                                                                                {
                                                                                    VarSet(VAR_GRAY_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                    JumpToScript(EventScript_0614_FamilyEvent_Gray_AnniversaryDateDialogueChoice);
                                                                                }
                                                                                else
                                                                                {
                                                                                    if (VarGet(VAR_GRAY_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_GRAY) >= 65000 && var_5 >= var_6 + 30)
                                                                                    {
                                                                                        VarSet(VAR_GRAY_PREGNANCY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                        JumpToScript(EventScript_0667_FamilyEvent_Gray_PregnancyDiscovery);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_CHILDBIRTH_EVENT_START && !(var_0 == SEASON_WINTER && var_1 == DAY_20) && !(var_0 == SEASON_WINTER && var_1 == DAY_23) && !(VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1))
                                                                                        {
                                                                                            VarSet(VAR_GRAY_CHILDBIRTH_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                            JumpToScript(EventScript_0672_FamilyEvent_Gray_Childbirth);
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            if (VarGet(VAR_GRAY_CHILD_INJURY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
                                                                                            {
                                                                                                VarSet(VAR_GRAY_CHILD_INJURY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                JumpToScript(EventScript_0697_FamilyEvent_Gray_ChildInjury);
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                if (VarGet(VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START)
                                                                                                {
                                                                                                    VarSet(VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                    JumpToScript(EventScript_0685_FamilyEvent_Gray_ChildFirstSteps);
                                                                                                }
                                                                                                else
                                                                                                {
                                                                                                    if (VarGet(VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetDaysSinceLastSpokenToNpc(ENTITY_GRAY) >= 10 && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) == 0 && VarGet(VAR_CHILD_AGE_DAYS) == 0)
                                                                                                    {
                                                                                                        VarSet(VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                        JumpToScript(EventScript_0692_FamilyEvent_Gray_SpouseCollapse);
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                        }
                                                                        else
                                                                        {
                                                                            if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED && GetEntityMapId(ENTITY_PLAYER) == MAP_FARMHOUSE)
                                                                            {
                                                                                var_5 = VarGet(VAR_SEASON) * 30 + VarGet(VAR_DAY);
                                                                                var_6 = VarGet(VAR_WEDDING_SEASON) * 30 + VarGet(VAR_WEDDING_DAY);
                                                                                if (var_5 < var_6)
                                                                                {
                                                                                    var_5 += 120;
                                                                                }
                                                                                if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 50 && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1 && VarGet(VAR_DOCTOR_ANNIVERSARY_MORNING_REMINDER_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                                                {
                                                                                    VarSet(VAR_DOCTOR_ANNIVERSARY_MORNING_REMINDER_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                    JumpToScript(EventScript_0609_FamilyEvent_Doctor_FiftiethAnniversaryMountainCottageGift);
                                                                                }
                                                                                else
                                                                                {
                                                                                    if (VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                                                                                    {
                                                                                        VarSet(VAR_DOCTOR_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                        JumpToScript(EventScript_0606_FamilyEvent_Doctor_AnniversaryDateDialogueChoice);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (VarGet(VAR_DOCTOR_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_DOCTOR) >= 65000 && var_5 >= var_6 + 30)
                                                                                        {
                                                                                            VarSet(VAR_DOCTOR_PREGNANCY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                            JumpToScript(EventScript_0665_FamilyEvent_Doctor_PregnancyDiscovery);
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            if (VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_CHILDBIRTH_EVENT_START && !(var_0 == SEASON_SPRING && var_1 == DAY_16) && !(var_0 == SEASON_SPRING && var_1 == DAY_20) && !(VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1))
                                                                                            {
                                                                                                VarSet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                JumpToScript(EventScript_0670_FamilyEvent_Doctor_Childbirth);
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                if (VarGet(VAR_DOCTOR_CHILD_INJURY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
                                                                                                {
                                                                                                    VarSet(VAR_DOCTOR_CHILD_INJURY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                    JumpToScript(EventScript_0695_FamilyEvent_Doctor_ChildInjury);
                                                                                                }
                                                                                                else
                                                                                                {
                                                                                                    if (VarGet(VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START)
                                                                                                    {
                                                                                                        VarSet(VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                        JumpToScript(EventScript_0679_FamilyEvent_Doctor_ChildFirstSteps);
                                                                                                    }
                                                                                                    else
                                                                                                    {
                                                                                                        if (VarGet(VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetDaysSinceLastSpokenToNpc(ENTITY_DOCTOR) >= 10 && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) == 0 && VarGet(VAR_CHILD_AGE_DAYS) == 0)
                                                                                                        {
                                                                                                            VarSet(VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                            JumpToScript(EventScript_0690_FamilyEvent_Doctor_SpouseCollapse);
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                            }
                                                                            else
                                                                            {
                                                                                if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && GetEntityMapId(ENTITY_PLAYER) == MAP_FARMHOUSE)
                                                                                {
                                                                                    var_5 = VarGet(VAR_SEASON) * 30 + VarGet(VAR_DAY);
                                                                                    var_6 = VarGet(VAR_WEDDING_SEASON) * 30 + VarGet(VAR_WEDDING_DAY);
                                                                                    if (var_5 < var_6)
                                                                                    {
                                                                                        var_5 += 120;
                                                                                    }
                                                                                    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 50 && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1 && VarGet(VAR_KAPPA_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                                                    {
                                                                                        VarSet(VAR_KAPPA_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                        JumpToScript(EventScript_0872_FamilyEvent_Kappa_FiftiethAnniversaryMountainCottageGift);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                                                                                        {
                                                                                            VarSet(VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                            JumpToScript(EventScript_0865_FamilyEvent_Kappa_AnniversaryAndBirthday);
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            if (VarGet(VAR_KAPPA_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_KAPPA) >= 65000 && var_5 >= var_6 + 30)
                                                                                            {
                                                                                                VarSet(VAR_KAPPA_PREGNANCY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                JumpToScript(EventScript_0902_FamilyEvent_Kappa_PregnancyDiscovery);
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                if (VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_CHILDBIRTH_EVENT_START && !(var_0 == SEASON_SPRING && var_1 == DAY_08) && !(var_0 == SEASON_SPRING && var_1 == DAY_09) && !(VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1))
                                                                                                {
                                                                                                    VarSet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                    JumpToScript(EventScript_0905_FamilyEvent_Kappa_Childbirth);
                                                                                                }
                                                                                                else
                                                                                                {
                                                                                                    if (VarGet(VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START)
                                                                                                    {
                                                                                                        VarSet(VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                        JumpToScript(EventScript_0910_FamilyEvent_Kappa_ChildFirstSteps);
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                }
                                                                                else
                                                                                {
                                                                                    if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && GetEntityMapId(ENTITY_PLAYER) == MAP_FARMHOUSE)
                                                                                    {
                                                                                        var_5 = VarGet(VAR_SEASON) * 30 + VarGet(VAR_DAY);
                                                                                        var_6 = VarGet(VAR_WEDDING_SEASON) * 30 + VarGet(VAR_WEDDING_DAY);
                                                                                        if (var_5 < var_6)
                                                                                        {
                                                                                            var_5 += 120;
                                                                                        }
                                                                                        if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 50 && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1 && VarGet(VAR_WON_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                                                        {
                                                                                            VarSet(VAR_WON_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                            JumpToScript(EventScript_0873_FamilyEvent_Won_FiftiethAnniversaryMountainCottageGift);
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            if (VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                                                                                            {
                                                                                                VarSet(VAR_WON_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                JumpToScript(EventScript_0868_FamilyEvent_Won_AnniversaryDateDialogueChoice);
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                if (VarGet(VAR_WON_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_WON) >= 65000 && var_5 >= var_6 + 30)
                                                                                                {
                                                                                                    VarSet(VAR_WON_PREGNANCY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                    JumpToScript(EventScript_0903_FamilyEvent_Won_PregnancyDiagnosis);
                                                                                                }
                                                                                                else
                                                                                                {
                                                                                                    if (VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_CHILDBIRTH_EVENT_START && !(var_0 == SEASON_SPRING && var_1 == DAY_08) && !(var_0 == SEASON_SPRING && var_1 == DAY_09) && !(VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1))
                                                                                                    {
                                                                                                        VarSet(VAR_WON_CHILDBIRTH_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                        JumpToScript(EventScript_0906_FamilyEvent_Won_Childbirth);
                                                                                                    }
                                                                                                    else
                                                                                                    {
                                                                                                        if (VarGet(VAR_WON_CHILD_INJURY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
                                                                                                        {
                                                                                                            VarSet(VAR_WON_CHILD_INJURY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                            JumpToScript(EventScript_0917_FamilyEvent_Won_ChildInjury);
                                                                                                        }
                                                                                                        else
                                                                                                        {
                                                                                                            if (VarGet(VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START)
                                                                                                            {
                                                                                                                VarSet(VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                                JumpToScript(EventScript_0912_FamilyEvent_Won_ChildFirstSteps);
                                                                                                            }
                                                                                                        }
                                                                                                    }
                                                                                                }
                                                                                            }
                                                                                        }
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && GetEntityMapId(ENTITY_PLAYER) == MAP_FARMHOUSE)
                                                                                        {
                                                                                            var_5 = VarGet(VAR_SEASON) * 30 + VarGet(VAR_DAY);
                                                                                            var_6 = VarGet(VAR_WEDDING_SEASON) * 30 + VarGet(VAR_WEDDING_DAY);
                                                                                            if (var_5 < var_6)
                                                                                            {
                                                                                                var_5 += 120;
                                                                                            }
                                                                                            if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 50 && VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1 && VarGet(VAR_GOURMET_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                                                            {
                                                                                                VarSet(VAR_GOURMET_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                JumpToScript(EventScript_0871_FamilyEvent_Gourmet_FiftiethAnniversaryMountainCottageGift);
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                if (VarGet(VAR_WEDDING_SEASON) == var_0 && VarGet(VAR_WEDDING_DAY) == var_1)
                                                                                                {
                                                                                                    VarSet(VAR_GOURMET_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                    JumpToScript(EventScript_0862_FamilyEvent_Gourmet_AnniversaryAndBirthday);
                                                                                                }
                                                                                                else
                                                                                                {
                                                                                                    if (VarGet(VAR_GOURMET_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && GetMarriageCandidateLove(ENTITY_GOURMET) >= 65000 && var_5 >= var_6 + 30)
                                                                                                    {
                                                                                                        VarSet(VAR_GOURMET_PREGNANCY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                        JumpToScript(EventScript_0901_FamilyEvent_Gourmet_PregnancyDiscovery);
                                                                                                    }
                                                                                                    else
                                                                                                    {
                                                                                                        if (VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_CHILDBIRTH_EVENT_START && !(var_0 == SEASON_SPRING && var_1 == DAY_08) && !(var_0 == SEASON_SPRING && var_1 == DAY_09) && !(VarGet(VAR_PLAYER_BIRTHDAY_SEASON) == var_0 && VarGet(VAR_PLAYER_BIRTHDAY_DAY) == var_1))
                                                                                                        {
                                                                                                            VarSet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                            JumpToScript(EventScript_0904_FamilyEvent_Gourmet_Childbirth);
                                                                                                        }
                                                                                                        else
                                                                                                        {
                                                                                                            if (VarGet(VAR_GOURMET_CHILD_INJURY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
                                                                                                            {
                                                                                                                VarSet(VAR_GOURMET_CHILD_INJURY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                                JumpToScript(EventScript_0915_FamilyEvent_Gourmet_ChildInjury);
                                                                                                            }
                                                                                                            else
                                                                                                            {
                                                                                                                if (VarGet(VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START)
                                                                                                                {
                                                                                                                    VarSet(VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                                                                                                                    JumpToScript(EventScript_0907_FamilyEvent_Gourmet_ChildFirstSteps);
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
        if (VarGet(VAR_DOG_GROWTH_STAGE) == ANIMAL_PET_GROWTH_STAGE_ADULT && VarGet(VAR_DOG_AFFECTION) == 0 && (GetEntityMapId(ENTITY_FARM_DOG) == MAP_FARM || GetEntityMapId(ENTITY_FARM_DOG) == MAP_CHICKEN_COOP || GetEntityMapId(ENTITY_FARM_DOG) == MAP_HORSE_STABLE || GetEntityMapId(ENTITY_FARM_DOG) == MAP_BARN || GetEntityMapId(ENTITY_FARM_DOG) == MAP_FARMHOUSE) && GetEntityMapId(ENTITY_PLAYER) == MAP_FARMHOUSE && GetPlayerHeldItemKind() != HELD_ITEM_KIND_DOG)
        {
            JumpToScript(EventScript_0923_FarmEvent_Dog_SicknessFromNeglect);
        }
        if (var_4 != WEATHER_TYPHOON && var_4 != WEATHER_SNOWSTORM)
        {
            JumpToScript(EventScript_1052_FarmEvent_Livestock_NewBirthAndNaming);
        }
    }
    JumpToScript(EventScript_1054_SystemEvent_SleepRecoveryAndCursedHammerSickleBlessing);
}
