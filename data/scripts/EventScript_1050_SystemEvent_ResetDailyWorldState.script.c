#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_1050_SystemEvent_ResetDailyWorldState(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5;
    RebuildMapEntitiesForNewDay();
    var_0 = VarGet(VAR_YEAR);
    var_1 = VarGet(VAR_SEASON);
    var_2 = VarGet(VAR_DAY);
    var_3 = VarGet(VAR_DAY_OF_WEEK);
    var_4 = VarGet(VAR_WEATHER_TODAY);
    switch (GetVaseArticleId())
    {
        case ITEM_ARTICLE_FLOWER_MOON_DROP:
            ChangePlayerStaminaAndFatigue(10, 0);
            break;
        case ITEM_ARTICLE_FLOWER_PINK_CAT:
            ChangePlayerStaminaAndFatigue(0, NEG(5));
            break;
        case ITEM_ARTICLE_FLOWER_MAGIC_BLUE:
            ChangePlayerStaminaAndFatigue(3, 0);
            break;
        case ITEM_ARTICLE_FLOWER_MAGIC_RED:
            ChangePlayerStaminaAndFatigue(0, NEG(10));
            break;
        case ITEM_ARTICLE_FLOWER_TOY:
            ChangePlayerStaminaAndFatigue(0, NEG(7));
            break;
    }
    VarSet(VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY, FALSE);
    VarSet(VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY, FALSE);
    VarSet(VAR_CHURCH_CONFESSION_USED_TODAY, FALSE);
    VarSet(VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE, EVENT_LIFECYCLE_NOT_STARTED);
    if (VarGet(VAR_YEAR) == 1 && VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_03)
    {
        VarSet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX, 0);
        VarSet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX, 0);
        VarSet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX, 0);
        VarSet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX, 0);
        VarSet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX, 0);
        VarSet(VAR_TV_AARON_CHANGES_EPISODE_INDEX, 0);
        VarSet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX, 0);
        VarSet(VAR_TV_MECHABOT_GENESIS_REMINDER_INDEX, 0);
        VarSet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX, 0);
        VarSet(VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS, 0);
        VarSet(VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX, 0);
        VarSet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX, 0);
        VarSet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX, 0);
        VarSet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX, 0);
    }
    if (VarGet(VAR_SEASON) == SEASON_SPRING && (VarGet(VAR_DAY) == DAY_01 || VarGet(VAR_DAY) == DAY_02 || VarGet(VAR_DAY) == DAY_03 || VarGet(VAR_DAY) == DAY_04 || VarGet(VAR_DAY) == DAY_05) || VarGet(VAR_SEASON) == SEASON_WINTER && (VarGet(VAR_DAY) == DAY_29 || VarGet(VAR_DAY) == DAY_30))
    {
        VarSet(VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS, 0);
    }
    if (!(VarGet(VAR_YEAR) == 1 && VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_06) && VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_FRIDAY)
    {
        if (VarGet(VAR_SEASON) == SEASON_SPRING && (VarGet(VAR_DAY) == DAY_01 || VarGet(VAR_DAY) == DAY_02 || VarGet(VAR_DAY) == DAY_03 || VarGet(VAR_DAY) == DAY_04 || VarGet(VAR_DAY) == DAY_05) || VarGet(VAR_SEASON) == SEASON_WINTER && (VarGet(VAR_DAY) == DAY_29 || VarGet(VAR_DAY) == DAY_30))
        {
        }
        else
        {
            if (VarGet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX) == 11)
            {
                VarSet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX, VarGet(VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX) + 1);
            }
            if (VarGet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX) == 33)
            {
                VarSet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX, VarGet(VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX) + 1);
            }
            if (VarGet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX) == 11)
            {
                VarSet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX, VarGet(VAR_TV_DUELING_CHEFS_EPISODE_INDEX) + 1);
            }
            if (VarGet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX) == 37)
            {
                VarSet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX, 0);
                VarSet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX, VarGet(VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX) + 1);
                VarSet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX, VarGet(VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX) + 1);
            }
            if (VarGet(VAR_TV_AARON_CHANGES_EPISODE_INDEX) == 38)
            {
                VarSet(VAR_TV_AARON_CHANGES_EPISODE_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_AARON_CHANGES_EPISODE_INDEX, VarGet(VAR_TV_AARON_CHANGES_EPISODE_INDEX) + 1);
            }
            if (VarGet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX) == 47)
            {
                VarSet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX, VarGet(VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX) + 1);
            }
            if (VarGet(VAR_TV_MECHABOT_GENESIS_REMINDER_INDEX) == 19)
            {
                VarSet(VAR_TV_MECHABOT_GENESIS_REMINDER_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_MECHABOT_GENESIS_REMINDER_INDEX, VarGet(VAR_TV_MECHABOT_GENESIS_REMINDER_INDEX) + 1);
            }
            if (VarGet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX) == 39)
            {
                VarSet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX, VarGet(VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX) + 1);
            }
            if (VarGet(VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS) == 7)
            {
                VarSet(VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS, 0);
            }
            else
            {
                VarSet(VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS, VarGet(VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS) + 1);
            }
            if (VarGet(VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX) == 9)
            {
                VarSet(VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX, VarGet(VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX) + 1);
            }
            if (VarGet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX) == 24)
            {
                VarSet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX, VarGet(VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX) + 1);
            }
            if (VarGet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX) == 12)
            {
                VarSet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX, VarGet(VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX) + 1);
            }
            if (VarGet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX) == 3)
            {
                VarSet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX, 0);
            }
            else
            {
                VarSet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX, VarGet(VAR_TV_FISHING_HOUR_SEGMENT_INDEX) + 1);
            }
        }
    }
    if (VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_01)
    {
        if (HasMetNpc(ENTITY_CLIFF) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_CLIFF) >= 100)
            {
                if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_NEW_YEAR_CLIFF_AND_ANN);
                }
                else
                {
                    if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE && VarGet(VAR_YEAR) >= 2)
                    {
                        DeliverLetter(LETTER_NEW_YEAR_CLIFF_AT_INN);
                    }
                    else
                    {
                        if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == TRUE)
                        {
                            if (VarGet(VAR_CLIFF_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                            {
                                DeliverLetter(LETTER_NEW_YEAR_CLIFF_AT_WINERY);
                            }
                        }
                    }
                }
            }
        }
        if (HasMetNpc(ENTITY_DOCTOR) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_DOCTOR) >= 100)
            {
                if (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_NEW_YEAR_DOCTOR_WITH_ELLI);
                }
                else
                {
                    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                    {
                        DeliverLetter(LETTER_NEW_YEAR_DOCTOR_AND_ELLI);
                    }
                }
            }
        }
        if (HasMetNpc(ENTITY_RICK) == TRUE || HasMetNpc(ENTITY_POPURI) == TRUE || HasMetNpc(ENTITY_LILLIA) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_RICK) >= 100 || GetNpcFriendship(ENTITY_POPURI) >= 100 || GetNpcFriendship(ENTITY_LILLIA) >= 100)
            {
                if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED && VarGet(VAR_RICK_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED && VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_NEW_YEAR_POULTRY_FARM_FAMILY);
                }
                if (VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_NEW_YEAR_POULTRY_FARM_RICK_AND_KAREN);
                }
                else
                {
                    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                    {
                        if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            DeliverLetter(LETTER_NEW_YEAR_LILLIA_TO_RICK_AND_PLAYER);
                        }
                        else
                        {
                            DeliverLetter(LETTER_NEW_YEAR_POULTRY_FARM_TO_RICK);
                        }
                    }
                    else
                    {
                        if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            DeliverLetter(LETTER_NEW_YEAR_POULTRY_FARM_WITHOUT_POPURI);
                        }
                    }
                }
            }
        }
        if (HasMetNpc(ENTITY_GRAY) == TRUE)
        {
            if (VarGet(VAR_GRAY_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
            {
                if (GetNpcFriendship(ENTITY_GRAY) >= 100)
                {
                    DeliverLetter(LETTER_NEW_YEAR_GRAY_FRIENDLY);
                }
                else
                {
                    DeliverLetter(LETTER_NEW_YEAR_GRAY_FORMAL);
                }
            }
        }
        if (HasMetNpc(ENTITY_KAI) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_KAI) >= 100)
            {
                if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_NEW_YEAR_KAI_AND_POPURI);
                }
                else
                {
                    if (VarGet(VAR_KAI_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                    {
                        DeliverLetter(LETTER_NEW_YEAR_KAI);
                    }
                }
            }
        }
        if (HasMetNpc(ENTITY_JEFF) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_JEFF) >= 100)
            {
                DeliverLetter(LETTER_NEW_YEAR_JEFF);
            }
        }
        if (HasMetNpc(ENTITY_SAIBARA) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_SAIBARA) >= 100)
            {
                DeliverLetter(LETTER_NEW_YEAR_SAIBARA);
            }
        }
        if (HasMetNpc(ENTITY_DOUG) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_DOUG) >= 100)
            {
                DeliverLetter(LETTER_NEW_YEAR_DOUG_INN);
            }
        }
        if (HasMetNpc(ENTITY_CARTER) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_CARTER) >= 100)
            {
                DeliverLetter(LETTER_NEW_YEAR_CARTER);
            }
        }
        if (HasMetNpc(ENTITY_BASIL) == TRUE && HasMetNpc(ENTITY_ANNA) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_BASIL) >= 100 || GetNpcFriendship(ENTITY_ANNA) >= 100)
            {
                DeliverLetter(LETTER_NEW_YEAR_BASIL_AND_ANNA);
            }
        }
        if (HasMetNpc(ENTITY_MAY) == TRUE && HasMetNpc(ENTITY_BARLEY) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_MAY) >= 100 && GetNpcFriendship(ENTITY_BARLEY) >= 100)
            {
                DeliverLetter(LETTER_NEW_YEAR_MAY_AND_BARLEY);
            }
        }
        if (HasMetNpc(ENTITY_THOMAS) == TRUE && HasMetNpc(ENTITY_HARRIS) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_THOMAS) >= 100 && GetNpcFriendship(ENTITY_HARRIS) >= 100)
            {
                DeliverLetter(LETTER_NEW_YEAR_THOMAS_AND_HARRIS_TOWN);
            }
            else
            {
                DeliverLetter(LETTER_NEW_YEAR_THOMAS_AND_HARRIS_FARM);
            }
        }
        if (HasMetNpc(ENTITY_MANNA) == TRUE && HasMetNpc(ENTITY_DUKE) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_MANNA) >= 100 && GetNpcFriendship(ENTITY_DUKE) >= 100)
            {
                DeliverLetter(LETTER_NEW_YEAR_MANNA_AND_DUKE);
            }
        }
        if (HasMetNpc(ENTITY_ELLEN) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_ELLEN) >= 100)
            {
                DeliverLetter(LETTER_NEW_YEAR_ELLEN);
            }
        }
        if (HasMetNpc(ENTITY_STAID) == TRUE && HasMetNpc(ENTITY_NAPPY) == TRUE && HasMetNpc(ENTITY_CHEF) == TRUE && HasMetNpc(ENTITY_AQUA) == TRUE && HasMetNpc(ENTITY_HOGGY) == TRUE && HasMetNpc(ENTITY_TIMID) == TRUE && HasMetNpc(ENTITY_STAID) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_STAID) >= 100 && GetNpcFriendship(ENTITY_BOLD) >= 100 && GetNpcFriendship(ENTITY_CHEF) >= 100 && GetNpcFriendship(ENTITY_AQUA) >= 100 && GetNpcFriendship(ENTITY_HOGGY) >= 100 && GetNpcFriendship(ENTITY_TIMID) >= 100 && GetNpcFriendship(ENTITY_STAID) >= 100)
            {
                DeliverLetter(LETTER_NEW_YEAR_HARVEST_SPRITES);
            }
        }
        if (HasMetNpc(ENTITY_POPURI) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_POPURI) >= 100)
            {
                if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_NEW_YEAR_POPURI);
                }
            }
        }
        if (HasMetNpc(ENTITY_ANN) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_ANN) >= 100)
            {
                if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_NEW_YEAR_ANN);
                }
            }
        }
        if (HasMetNpc(ENTITY_KAREN) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_KAREN) >= 100)
            {
                if (VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_NEW_YEAR_KAREN);
                }
            }
        }
        if (HasMetNpc(ENTITY_ELLI) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_ELLI) >= 100)
            {
                if (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_NEW_YEAR_ELLI);
                }
            }
        }
        if (HasMetNpc(ENTITY_MARY) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_MARY) >= 100)
            {
                if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_NEW_YEAR_MARY);
                }
            }
        }
    }
    if (VarGet(VAR_SEASON) == VarGet(VAR_PLAYER_BIRTHDAY_SEASON) && VarGet(VAR_DAY) == VarGet(VAR_PLAYER_BIRTHDAY_DAY))
    {
        if (HasMetNpc(ENTITY_POPURI) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_POPURI) >= 200)
            {
                DeliverLetter(LETTER_BIRTHDAY_POPURI);
            }
        }
        if (HasMetNpc(ENTITY_ANN) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_ANN) >= 200)
            {
                DeliverLetter(LETTER_BIRTHDAY_ANN);
            }
        }
        if (HasMetNpc(ENTITY_KAREN) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_KAREN) >= 200)
            {
                DeliverLetter(LETTER_BIRTHDAY_KAREN);
            }
        }
        if (HasMetNpc(ENTITY_ELLI) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_ELLI) >= 200)
            {
                DeliverLetter(LETTER_BIRTHDAY_ELLI);
            }
        }
        if (HasMetNpc(ENTITY_MARY) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_MARY) >= 200)
            {
                DeliverLetter(LETTER_BIRTHDAY_MARY);
            }
        }
        if (HasMetNpc(ENTITY_KAI) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_KAI) >= 100)
            {
                if (VarGet(VAR_KAI_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_BIRTHDAY_KAI);
                }
            }
        }
        if (HasMetNpc(ENTITY_CLIFF) == TRUE)
        {
            if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE && VarGet(VAR_YEAR) >= 2)
            {
                if (VarGet(VAR_CLIFF_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
                    if (GetNpcFriendship(ENTITY_CLIFF) >= 100)
                    {
                        DeliverLetter(LETTER_BIRTHDAY_CLIFF);
                    }
                }
            }
        }
        if (HasMetNpc(ENTITY_DOCTOR) == TRUE)
        {
            if (GetNpcFriendship(ENTITY_DOCTOR) >= 100)
            {
                if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
                    DeliverLetter(LETTER_BIRTHDAY_DOCTOR);
                }
            }
        }
    }
    if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        if (HasMetNpc(ENTITY_KAI) == TRUE && HasMetNpc(ENTITY_POPURI) == TRUE)
        {
            if (VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
                if (IsLetterRead(LETTER_CHILD_BIRTH_KAI_AND_POPURI) == FALSE)
                {
                    if (VarGet(VAR_CHILD_AGE_DAYS) <= 5)
                    {
                        DeliverLetter(LETTER_CHILD_BIRTH_KAI_AND_POPURI);
                    }
                }
            }
        }
        if (HasMetNpc(ENTITY_CLIFF) == TRUE && HasMetNpc(ENTITY_ANN) == TRUE)
        {
            if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
                if (IsLetterRead(LETTER_CHILD_BIRTH_CLIFF_AND_ANN) == FALSE)
                {
                    if (VarGet(VAR_CHILD_AGE_DAYS) <= 5)
                    {
                        DeliverLetter(LETTER_CHILD_BIRTH_CLIFF_AND_ANN);
                    }
                }
            }
        }
        if (HasMetNpc(ENTITY_RICK) == TRUE && HasMetNpc(ENTITY_KAREN) == TRUE)
        {
            if (VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
                if (IsLetterRead(LETTER_CHILD_BIRTH_RICK_AND_KAREN) == FALSE)
                {
                    if (VarGet(VAR_CHILD_AGE_DAYS) <= 5)
                    {
                        DeliverLetter(LETTER_CHILD_BIRTH_RICK_AND_KAREN);
                    }
                }
            }
        }
        if (HasMetNpc(ENTITY_DOCTOR) == TRUE && HasMetNpc(ENTITY_ELLI) == TRUE)
        {
            if (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
                if (IsLetterRead(LETTER_CHILD_BIRTH_DOCTOR_AND_ELLI) == FALSE)
                {
                    if (VarGet(VAR_CHILD_AGE_DAYS) <= 5)
                    {
                        DeliverLetter(LETTER_CHILD_BIRTH_DOCTOR_AND_ELLI);
                    }
                }
            }
        }
        if (HasMetNpc(ENTITY_GRAY) == TRUE && HasMetNpc(ENTITY_MARY) == TRUE)
        {
            if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
                if (IsLetterRead(LETTER_CHILD_BIRTH_MARY_AND_GRAY) == FALSE)
                {
                    if (VarGet(VAR_CHILD_AGE_DAYS) <= 5)
                    {
                        DeliverLetter(LETTER_CHILD_BIRTH_MARY_AND_GRAY);
                    }
                }
            }
        }
        if (HasMetNpc(ENTITY_THOMAS) == TRUE && HasMetNpc(ENTITY_HARRIS) == TRUE)
        {
            if (IsLetterRead(LETTER_CHILD_BIRTH_THOMAS_AND_HARRIS) == FALSE)
            {
                DeliverLetter(LETTER_CHILD_BIRTH_THOMAS_AND_HARRIS);
            }
        }
    }
    if (GetProductShipmentCount(PRODUCT_TURNIP) >= 100 && GetProductShipmentCount(PRODUCT_POTATO) >= 100 && GetProductShipmentCount(PRODUCT_CUCUMBER) >= 100)
    {
        if (IsLetterRead(LETTER_SHOP_NEWS_STRAWBERRY_SEEDS) == FALSE)
        {
            DeliverLetter(LETTER_SHOP_NEWS_STRAWBERRY_SEEDS);
        }
    }
    if (GetProductShipmentCount(PRODUCT_TOMATO) >= 100 && GetProductShipmentCount(PRODUCT_CORN) >= 100 && GetProductShipmentCount(PRODUCT_ONION) >= 100)
    {
        if (IsLetterRead(LETTER_SHOP_NEWS_PUMPKIN_SEEDS) == FALSE)
        {
            DeliverLetter(LETTER_SHOP_NEWS_PUMPKIN_SEEDS);
        }
    }
    if (GetProductShipmentCount(PRODUCT_EGGPLANT) >= 100 && GetProductShipmentCount(PRODUCT_CARROT) >= 100 && GetProductShipmentCount(PRODUCT_SWEET_POTATO) >= 100)
    {
        if (IsLetterRead(LETTER_SHOP_NEWS_SPINACH_SEEDS) == FALSE)
        {
            DeliverLetter(LETTER_SHOP_NEWS_SPINACH_SEEDS);
        }
    }
    if (GetMarriageCandidateLove(ENTITY_RICK) >= LOVE_HEART_ORANGE_MIN || GetMarriageCandidateLove(ENTITY_KAI) >= LOVE_HEART_ORANGE_MIN || GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_ORANGE_MIN || GetMarriageCandidateLove(ENTITY_DOCTOR) >= LOVE_HEART_ORANGE_MIN || GetMarriageCandidateLove(ENTITY_CLIFF) >= LOVE_HEART_ORANGE_MIN || GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_ORANGE_MIN || GetMarriageCandidateLove(ENTITY_GOURMET) >= LOVE_HEART_ORANGE_MIN || GetMarriageCandidateLove(ENTITY_KAPPA) >= LOVE_HEART_ORANGE_MIN)
    {
        if (IsLetterRead(LETTER_SHOP_NEWS_BLUE_FEATHER) == FALSE)
        {
            DeliverLetter(LETTER_SHOP_NEWS_BLUE_FEATHER);
        }
    }
    if (GetProductShipmentCount(PRODUCT_BLUE_GRASS) >= 50)
    {
        if (IsLetterRead(LETTER_SHOP_NEWS_BODIGIZER_XL) == FALSE)
        {
            DeliverLetter(LETTER_SHOP_NEWS_BODIGIZER_XL);
        }
    }
    if (GetProductShipmentCount(PRODUCT_GREEN_GRASS) >= 50)
    {
        if (IsLetterRead(LETTER_SHOP_NEWS_TURBOJOLT_XL) == FALSE)
        {
            DeliverLetter(LETTER_SHOP_NEWS_TURBOJOLT_XL);
        }
    }
    if ((GetCowCount() >= 1 || GetSheepCount() >= 1 || VarGet(VAR_BARLEY_FOAL_OFFER_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_HORSE_PRESENT) == TRUE) && PlayerOwnsTool(ITEM_TOOL_BRUSH) == FALSE)
    {
        if (IsLetterRead(LETTER_SHOP_NEWS_BRUSH) == FALSE)
        {
            DeliverLetter(LETTER_SHOP_NEWS_BRUSH);
        }
    }
    if (GetCowCount() >= 1 && PlayerOwnsTool(ITEM_TOOL_MILKER) == FALSE)
    {
        if (IsLetterRead(LETTER_SHOP_NEWS_MILKER) == FALSE)
        {
            DeliverLetter(LETTER_SHOP_NEWS_MILKER);
        }
    }
    if (GetSheepCount() >= 1 && PlayerOwnsTool(ITEM_TOOL_CLIPPER_OR_CLIPPERS) == FALSE)
    {
        if (IsLetterRead(LETTER_SHOP_NEWS_CLIPPERS) == FALSE)
        {
            DeliverLetter(LETTER_SHOP_NEWS_CLIPPERS);
        }
    }
    if (HasMetNpc(ENTITY_GRAY) == TRUE && HasMetNpc(ENTITY_MARY) == TRUE)
    {
        if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            if (IsLetterRead(LETTER_LIBRARY_DAY_OFF_CHANGE) == FALSE)
            {
                DeliverLetter(LETTER_LIBRARY_DAY_OFF_CHANGE);
            }
        }
    }
    if (var_1 == SEASON_SUMMER && (var_2 == DAY_01 || var_2 == DAY_02))
    {
        VarSet(VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
    }
    if (!PlayerOwnsArticle(ITEM_ARTICLE_INVITATION) && VarGet(VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && var_1 == SEASON_SPRING && (var_2 == DAY_30 || RandomIntInclusive(0, 99) < 30) && GetNpcFriendship(ENTITY_STAID) >= 75 && GetNpcFriendship(ENTITY_NAPPY) >= 75 && GetNpcFriendship(ENTITY_BOLD) >= 75 && GetNpcFriendship(ENTITY_CHEF) >= 75 && GetNpcFriendship(ENTITY_AQUA) >= 75 && GetNpcFriendship(ENTITY_HOGGY) >= 75 && GetNpcFriendship(ENTITY_TIMID) >= 75)
    {
        DeliverLetter(LETTER_HARVEST_SPRITE_TEA_PARTY_INVITATION);
    }
    if (VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_14)
    {
        if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)
        {
            if (GetMarriageCandidateLove(ENTITY_KAI) >= LOVE_HEART_BLUE_MIN)
            {
                DeliverLetter(LETTER_GIFT_FROM_KAI);
            }
        }
    }
    if (VarGet(VAR_YEAR) >= 3 && (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED))
    {
        if (IsLetterRead(LETTER_HARVEST_GODDESS_CONTINUE_AFTER_WEDDING) == FALSE)
        {
            DeliverLetter(LETTER_HARVEST_GODDESS_CONTINUE_AFTER_WEDDING);
        }
    }
    if (VarGet(VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE) == ACHIEVEMENT_EVENT_COMPLETED)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_PEDOMETER_ONE_BILLION) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_PEDOMETER_ONE_BILLION);
        }
    }
    if (VarGet(VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE) == ACHIEVEMENT_EVENT_COMPLETED)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_SHIPPED_EVERY_PRODUCT) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_SHIPPED_EVERY_PRODUCT);
        }
    }
    if (VarGet(VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE) == ACHIEVEMENT_EVENT_COMPLETED)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_CAUGHT_EVERY_FISH) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_CAUGHT_EVERY_FISH);
        }
    }
    if (VarGet(VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE) == ACHIEVEMENT_EVENT_COMPLETED && VarGet(VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE) == ACHIEVEMENT_EVENT_COMPLETED)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_FOUND_EVERY_MINE_ITEM) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_FOUND_EVERY_MINE_ITEM);
        }
    }
    if (VarGet(VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE) == ACHIEVEMENT_EVENT_COMPLETED)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_REACHED_MINE_LEVEL_255) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_REACHED_MINE_LEVEL_255);
        }
    }
    if (VarGet(VAR_HARVEST_GODDESS_ROCK_PAPER_SCISSORS_100_WIN_ACHIEVEMENT_RECORDED) == TRUE)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_ROCK_PAPER_SCISSORS_MASTER) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_ROCK_PAPER_SCISSORS_MASTER);
        }
    }
    if (VarGet(VAR_HARVEST_GODDESS_NUMBER_GUESSING_100_WIN_ACHIEVEMENT_RECORDED) == TRUE)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_ONE_HUNDRED_NUMBER_GUESSES) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_ONE_HUNDRED_NUMBER_GUESSES);
        }
    }
    if (VarGet(VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE) == ACHIEVEMENT_EVENT_COMPLETED)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_SHIPPED_ONE_BILLION_ITEMS) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_SHIPPED_ONE_BILLION_ITEMS);
        }
    }
    if (VarGet(VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE) == ACHIEVEMENT_EVENT_COMPLETED)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_CAUGHT_ONE_BILLION_FISH) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_CAUGHT_ONE_BILLION_FISH);
        }
    }
    if (VarGet(VAR_SAVED_ONE_BILLION_G_ACHIEVEMENT_RECORDED) == TRUE)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_SAVED_ONE_BILLION_G) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_SAVED_ONE_BILLION_G);
        }
    }
    if (VarGet(VAR_YEAR) == 200)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_ENTERED_YEAR_200) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_ENTERED_YEAR_200);
        }
    }
    if (VarGet(VAR_COOKED_EVERY_RECIPE_ACHIEVEMENT_RECORDED) == TRUE)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_COOKED_EVERY_RECIPE) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_COOKED_EVERY_RECIPE);
        }
    }
    if (VarGet(VAR_FRISBEE_TOURNAMENT_WINS) == 100)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_FRISBEE_ONE_HUNDRED_WINS) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_FRISBEE_ONE_HUNDRED_WINS);
        }
    }
    if (VarGet(VAR_CHICKEN_FESTIVAL_WINS) == 100)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_CHICKEN_FESTIVAL_ONE_HUNDRED_WINS) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_CHICKEN_FESTIVAL_ONE_HUNDRED_WINS);
        }
    }
    if (VarGet(VAR_COW_FESTIVAL_WINS) == 100)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_COW_FESTIVAL_ONE_HUNDRED_WINS) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_COW_FESTIVAL_ONE_HUNDRED_WINS);
        }
    }
    if (VarGet(VAR_SHEEP_FESTIVAL_WINS) == 100)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_SHEEP_FESTIVAL_ONE_HUNDRED_WINS) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_SHEEP_FESTIVAL_ONE_HUNDRED_WINS);
        }
    }
    if (VarGet(VAR_FESTIVAL_HORSE_RACE_WINS) == 100)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_FESTIVAL_HORSE_RACE_ONE_HUNDRED_WINS) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_FESTIVAL_HORSE_RACE_ONE_HUNDRED_WINS);
        }
    }
    if (VarGet(VAR_COOKING_FESTIVAL_WINS) == 100)
    {
        if (IsLetterRead(LETTER_ACHIEVEMENT_COOKING_FESTIVAL_ONE_HUNDRED_WINS) == FALSE)
        {
            DeliverLetter(LETTER_ACHIEVEMENT_COOKING_FESTIVAL_ONE_HUNDRED_WINS);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 1)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_1_PAPER) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_1_PAPER);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 2)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_2_COTTON) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_2_COTTON);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 3)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_3_LEATHER) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_3_LEATHER);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 4)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_4_FLOWER) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_4_FLOWER);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 5)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_5_WOOD) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_5_WOOD);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 6)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_6_IRON) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_6_IRON);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 7)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_7_COPPER) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_7_COPPER);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 8)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_8_ELECTRONICS) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_8_ELECTRONICS);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 9)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_9_POTTERY) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_9_POTTERY);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 10)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_10_TIN) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_10_TIN);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 11)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_11_STEEL) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_11_STEEL);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 12)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_12_SILK) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_12_SILK);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 13)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_13_LACE) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_13_LACE);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 14)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_14_IVORY) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_14_IVORY);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 15)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_15_CRYSTAL) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_15_CRYSTAL);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 20)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_20_PORCELAIN) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_20_PORCELAIN);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 25)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_25_SILVER) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_25_SILVER);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 30)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_30_PEARL) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_30_PEARL);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 35)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_35_JADE) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_35_JADE);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 40)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_40_RUBY) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_40_RUBY);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 45)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_45_SAPPHIRE) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_45_SAPPHIRE);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 50)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_50_GOLD) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_50_GOLD);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 55)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_55_EMERALD) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_55_EMERALD);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 60)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_60_DIAMOND) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_60_DIAMOND);
        }
    }
    if (VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) == 75)
    {
        if (IsLetterRead(LETTER_ANNIVERSARY_75_DIAMOND) == FALSE)
        {
            DeliverLetter(LETTER_ANNIVERSARY_75_DIAMOND);
        }
    }
    if (VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) == 100 || VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) == 90 || VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) == 80 || VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) == 70 || VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) == 60 || VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) == 50 || VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) == 40 || VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) == 30 || VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) == 20 || VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) == 10)
    {
        if (VarGet(VAR_FARMHOUSE_HAS_SHELF) == TRUE)
        {
            DeliverLetter(LETTER_DRAWING_PRIZE);
            VarSet(VAR_SHOP_PURCHASE_COUNT_CYCLIC, 0);
        }
    }
    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        if (IsLetterRead(LETTER_STAFF_CREDITS) == FALSE)
        {
            DeliverLetter(LETTER_STAFF_CREDITS);
        }
    }
    if (VarGet(VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_STATE) == TRUE)
    {
        VarSet(VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_STATE, FALSE);
    }
    if (VarGet(VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        if (VarGet(VAR_CLIFF_COLLAPSE_FOLLOWUP_DELAY_DAY_COUNTER) <= 2)
        {
            VarSet(VAR_CLIFF_COLLAPSE_FOLLOWUP_DELAY_DAY_COUNTER, VarGet(VAR_CLIFF_COLLAPSE_FOLLOWUP_DELAY_DAY_COUNTER) + 1);
        }
        else
        {
            VarSet(VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
    }
    if (VarGet(VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        VarSet(VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
    }
    if (var_2 == DAY_30 || var_2 == DAY_01)
    {
        VarSet(VAR_WON_APPLE_CHALLENGE_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_WON_VASE_PURCHASE_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
    }
    if (var_1 == SEASON_WINTER && (var_2 == DAY_02 || var_2 == DAY_03 || var_2 == DAY_04))
    {
        VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_CHOICE, THOMAS_RANDOM_ITEM_REQUEST_ACCEPTED);
        VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
    }
    if (VarGet(VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE) == HARRIS_AJA_LETTER_ADVICE_TELL_HER_FEELINGS && VarGet(VAR_DAYS_SINCE_HARRIS_AJA_LETTER_ADVICE) < 20)
    {
        VarSet(VAR_DAYS_SINCE_HARRIS_AJA_LETTER_ADVICE, VarGet(VAR_DAYS_SINCE_HARRIS_AJA_LETTER_ADVICE) + 1);
    }
    if (VarGet(VAR_ANNA_COOKING_LESSON_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT) < 5)
    {
        VarSet(VAR_ANNA_COOKING_LESSON_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
    }
    if (VarGet(VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DAYS_SINCE_FAILED_HORSE_YEAR_EVALUATION) < 120 && VarGet(VAR_HORSE_PRESENT) == FALSE)
    {
        VarSet(VAR_DAYS_SINCE_FAILED_HORSE_YEAR_EVALUATION, VarGet(VAR_DAYS_SINCE_FAILED_HORSE_YEAR_EVALUATION) + 1);
    }
    if (var_0 == 1 && var_1 == SEASON_FALL && (var_2 == DAY_16 || var_2 == DAY_17) && VarGet(VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
    {
        VarSet(VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    }
    if (VarGet(VAR_ENTERED_FARMHOUSE_TODAY) == TRUE)
    {
        VarSet(VAR_ENTERED_FARMHOUSE_TODAY, FALSE);
    }
    if (VarGet(VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        VarSet(VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
    }
    if (var_1 == SEASON_SPRING && (var_2 == DAY_19 || var_2 == DAY_20))
    {
        ClearContestAnimal(ANIMAL_KIND_HORSE);
        VarSet(VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
        VarSet(VAR_SPRING_FESTIVAL_HORSE_RACE_RESULT, FESTIVAL_HORSE_RACE_RESULT_NOT_WON);
    }
    if (var_1 == SEASON_SUMMER && (var_2 == DAY_02 || var_2 == DAY_03))
    {
        ClearContestAnimal(ANIMAL_KIND_DOG);
        VarSet(VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED, FALSE);
        VarSet(VAR_FRISBEE_TOURNAMENT_RESULT, FESTIVAL_CONTEST_RESULT_NOT_WON);
    }
    if (var_1 == SEASON_SUMMER && (var_2 == DAY_08 || var_2 == DAY_09))
    {
        ClearContestAnimal(ANIMAL_KIND_CHICKEN);
        VarSet(VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
        VarSet(VAR_CHICKEN_FESTIVAL_RESULT, FESTIVAL_CONTEST_RESULT_NOT_WON);
    }
    if (var_1 == SEASON_SUMMER && (var_2 == DAY_21 || var_2 == DAY_22))
    {
        ClearContestAnimal(ANIMAL_KIND_COW);
        VarSet(VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
        VarSet(VAR_COW_FESTIVAL_PLAYER_RESULT, FESTIVAL_CONTEST_RESULT_NOT_WON);
    }
    if (var_1 == SEASON_FALL && (var_2 == DAY_19 || var_2 == DAY_20))
    {
        ClearContestAnimal(ANIMAL_KIND_HORSE);
        VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
        VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_RESULT, FESTIVAL_HORSE_RACE_RESULT_NOT_WON);
    }
    if (var_1 == SEASON_FALL && (var_2 == DAY_22 || var_2 == DAY_23))
    {
        ClearContestAnimal(ANIMAL_KIND_SHEEP);
        VarSet(VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED, FESTIVAL_PLAYER_ENTRY_NOT_SELECTED);
        VarSet(VAR_SHEEP_FESTIVAL_RESULT, FESTIVAL_CONTEST_RESULT_NOT_WON);
    }
    if (var_0 == 1 && var_1 == SEASON_WINTER && var_2 == DAY_30 || var_0 == 2 && var_1 == SEASON_SPRING && var_2 == DAY_01)
    {
        if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == FALSE && VarGet(VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
        {
            VarSet(VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
    }
    if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        if (VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2)
        {
            VarSet(VAR_WEDDING_ANNIVERSARIES_ELAPSED, VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) + 1);
        }
        if (VarGet(VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        if (VarGet(VAR_KAI_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            DisableScriptedNpcControl();
            RemoveEventIcon(EVENT_ICON_SLOT_0);
            RemoveEventIcon(EVENT_ICON_SLOT_1);
        }
        ClearEntityEventScript(ENTITY_KAI);
        ClearEntityEventScript(ENTITY_CHILD);
        VarSet(VAR_KAI_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        if (VarGet(VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        if (VarGet(VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
    }
    if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        if (VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2)
        {
            VarSet(VAR_WEDDING_ANNIVERSARIES_ELAPSED, VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) + 1);
        }
        if (VarGet(VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        if (VarGet(VAR_CLIFF_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            DisableScriptedNpcControl();
            RemoveEventIcon(EVENT_ICON_SLOT_0);
            RemoveEventIcon(EVENT_ICON_SLOT_1);
        }
        ClearEntityEventScript(ENTITY_CLIFF);
        ClearEntityEventScript(ENTITY_CHILD);
        VarSet(VAR_CLIFF_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
        if (VarGet(VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        if (VarGet(VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
    }
    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        if (VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2)
        {
            VarSet(VAR_WEDDING_ANNIVERSARIES_ELAPSED, VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) + 1);
        }
        if (VarGet(VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        if (VarGet(VAR_DOCTOR_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            DisableScriptedNpcControl();
            RemoveEventIcon(EVENT_ICON_SLOT_0);
            RemoveEventIcon(EVENT_ICON_SLOT_1);
        }
        ClearEntityEventScript(ENTITY_DOCTOR);
        ClearEntityEventScript(ENTITY_CHILD);
        VarSet(VAR_DOCTOR_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
        if (VarGet(VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        if (VarGet(VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
    }
    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        if (VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2)
        {
            VarSet(VAR_WEDDING_ANNIVERSARIES_ELAPSED, VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) + 1);
        }
        if (VarGet(VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        if (VarGet(VAR_RICK_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            DisableScriptedNpcControl();
            RemoveEventIcon(EVENT_ICON_SLOT_0);
            RemoveEventIcon(EVENT_ICON_SLOT_1);
        }
        ClearEntityEventScript(ENTITY_RICK);
        ClearEntityEventScript(ENTITY_CHILD);
        VarSet(VAR_RICK_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
        if (VarGet(VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        if (VarGet(VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
    }
    if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        if (VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2)
        {
            VarSet(VAR_WEDDING_ANNIVERSARIES_ELAPSED, VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) + 1);
        }
        if (VarGet(VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        if (VarGet(VAR_GRAY_ANNIVERSARY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            DisableScriptedNpcControl();
            RemoveEventIcon(EVENT_ICON_SLOT_0);
            RemoveEventIcon(EVENT_ICON_SLOT_1);
        }
        ClearEntityEventScript(ENTITY_GRAY);
        ClearEntityEventScript(ENTITY_CHILD);
        VarSet(VAR_GRAY_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
        if (VarGet(VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        if (VarGet(VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
    }
    if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        if (VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2)
        {
            VarSet(VAR_WEDDING_ANNIVERSARIES_ELAPSED, VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) + 1);
        }
        if (VarGet(VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            DisableScriptedNpcControl();
            RemoveEventIcon(EVENT_ICON_SLOT_0);
            RemoveEventIcon(EVENT_ICON_SLOT_1);
        }
        ClearEntityEventScript(ENTITY_KAPPA);
        ClearEntityEventScript(ENTITY_CHILD);
        VarSet(VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_COMPLETED);
        if (VarGet(VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
    }
    if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        if (VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2)
        {
            VarSet(VAR_WEDDING_ANNIVERSARIES_ELAPSED, VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) + 1);
        }
        if (VarGet(VAR_WON_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            DisableScriptedNpcControl();
            RemoveEventIcon(EVENT_ICON_SLOT_0);
            RemoveEventIcon(EVENT_ICON_SLOT_1);
        }
        ClearEntityEventScript(ENTITY_WON);
        ClearEntityEventScript(ENTITY_CHILD);
        VarSet(VAR_WON_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_COMPLETED);
        if (VarGet(VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
    }
    if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        if (VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2)
        {
            VarSet(VAR_WEDDING_ANNIVERSARIES_ELAPSED, VarGet(VAR_WEDDING_ANNIVERSARIES_ELAPSED) + 1);
        }
        if (VarGet(VAR_GOURMET_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            DisableScriptedNpcControl();
            RemoveEventIcon(EVENT_ICON_SLOT_0);
            RemoveEventIcon(EVENT_ICON_SLOT_1);
        }
        ClearEntityEventScript(ENTITY_GOURMET);
        ClearEntityEventScript(ENTITY_CHILD);
        VarSet(VAR_GOURMET_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_COMPLETED);
        VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_COMPLETED);
        if (VarGet(VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
        {
            VarSet(VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
    }
    if (var_1 == SEASON_WINTER && (var_2 == DAY_15 || var_2 == DAY_16))
    {
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_RICK, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_KAI, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_GRAY, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_DOCTOR, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_CLIFF, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_WON, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_GOURMET, EVENT_LIFECYCLE_NOT_STARTED);
    }
    if (var_1 == SEASON_FALL && (var_2 == DAY_10 || var_2 == DAY_11))
    {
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
    }
    if (var_1 == SEASON_FALL && (var_2 == DAY_14 || var_2 == DAY_15))
    {
        VarSet(VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        switch (VarGet(VAR_FESTIVAL_MOON_VIEWING_PARTNER_INDEX))
        {
            case FESTIVAL_MOON_VIEWING_PARTNER_RICK:
                var_5 = ENTITY_RICK;
                break;
            case FESTIVAL_MOON_VIEWING_PARTNER_CLIFF:
                var_5 = ENTITY_CLIFF;
                break;
            case FESTIVAL_MOON_VIEWING_PARTNER_KAI:
                var_5 = ENTITY_KAI;
                break;
            case FESTIVAL_MOON_VIEWING_PARTNER_GRAY:
                var_5 = ENTITY_GRAY;
                break;
            case FESTIVAL_MOON_VIEWING_PARTNER_DOCTOR:
                var_5 = ENTITY_DOCTOR;
                break;
        }
        ClearEntityEventScript(var_5);
    }
    if (VarGet(VAR_RICK_KAREN_WEDDING_MISSED))
    {
        VarSet(VAR_RICK_KAREN_WEDDING_MISSED, FALSE);
        VarSet(VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE, FALSE);
        ClearEntityEventScript(ENTITY_CARTER);
        ClearEntityEventScript(ENTITY_RICK);
        ClearEntityEventScript(ENTITY_LILLIA);
        ClearEntityEventScript(ENTITY_JEFF);
        ClearEntityEventScript(ENTITY_KAREN);
        ClearEntityEventScript(ENTITY_SASHA);
        AddNpcFriendship(ENTITY_KAREN, NEG(10));
        AddNpcFriendship(ENTITY_CARTER, NEG(10));
        AddNpcFriendship(ENTITY_LILLIA, NEG(10));
        AddNpcFriendship(ENTITY_JEFF, NEG(10));
        AddNpcFriendship(ENTITY_SASHA, NEG(10));
        SetNpcFriendship(ENTITY_RICK, 100);
        SetNpcFriendship(ENTITY_KAREN, 100);
        VarSet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
    }
    else
    {
        if (VarGet(VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE) == TRUE)
        {
            VarSet(VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE, FALSE);
            VarSet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
        }
        else
        {
            if (VarGet(VAR_POPURI_KAI_WEDDING_MISSED))
            {
                VarSet(VAR_POPURI_KAI_WEDDING_MISSED, FALSE);
                VarSet(VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                ClearEntityEventScript(ENTITY_RICK);
                ClearEntityEventScript(ENTITY_POPURI);
                ClearEntityEventScript(ENTITY_LILLIA);
                ClearEntityEventScript(ENTITY_KAREN);
                ClearEntityEventScript(ENTITY_CARTER);
                ClearEntityEventScript(ENTITY_KAI);
                AddNpcFriendship(ENTITY_CARTER, NEG(10));
                AddNpcFriendship(ENTITY_LILLIA, NEG(10));
                AddNpcFriendship(ENTITY_RICK, NEG(10));
                AddNpcFriendship(ENTITY_KAREN, NEG(10));
                SetNpcFriendship(ENTITY_POPURI, 100);
                SetNpcFriendship(ENTITY_KAI, 100);
                VarSet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
            }
            else
            {
                if (VarGet(VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE) == TRUE)
                {
                    VarSet(VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                    VarSet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
                }
                else
                {
                    if (VarGet(VAR_ANN_CLIFF_WEDDING_MISSED))
                    {
                        VarSet(VAR_ANN_CLIFF_WEDDING_MISSED, FALSE);
                        VarSet(VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                        ClearEntityEventScript(ENTITY_CLIFF);
                        ClearEntityEventScript(ENTITY_DOUG);
                        ClearEntityEventScript(ENTITY_ANN);
                        ClearEntityEventScript(ENTITY_DUKE);
                        ClearEntityEventScript(ENTITY_MANNA);
                        ClearEntityEventScript(ENTITY_CARTER);
                        AddNpcFriendship(ENTITY_CARTER, NEG(10));
                        AddNpcFriendship(ENTITY_MANNA, NEG(10));
                        AddNpcFriendship(ENTITY_DUKE, NEG(10));
                        AddNpcFriendship(ENTITY_DOUG, NEG(10));
                        SetNpcFriendship(ENTITY_ANN, 100);
                        SetNpcFriendship(ENTITY_CLIFF, 100);
                        VarSet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
                    }
                    else
                    {
                        if (VarGet(VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE) == TRUE)
                        {
                            VarSet(VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                            VarSet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
                        }
                        else
                        {
                            if (VarGet(VAR_MARY_GRAY_WEDDING_MISSED))
                            {
                                VarSet(VAR_MARY_GRAY_WEDDING_MISSED, FALSE);
                                VarSet(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                                ClearEntityEventScript(ENTITY_BASIL);
                                ClearEntityEventScript(ENTITY_MARY);
                                ClearEntityEventScript(ENTITY_ANNA);
                                ClearEntityEventScript(ENTITY_CARTER);
                                ClearEntityEventScript(ENTITY_GRAY);
                                ClearEntityEventScript(ENTITY_SAIBARA);
                                AddNpcFriendship(ENTITY_CARTER, NEG(10));
                                AddNpcFriendship(ENTITY_SAIBARA, NEG(10));
                                AddNpcFriendship(ENTITY_ANNA, NEG(10));
                                AddNpcFriendship(ENTITY_BASIL, NEG(10));
                                SetNpcFriendship(ENTITY_MARY, 100);
                                SetNpcFriendship(ENTITY_GRAY, 100);
                                VarSet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
                            }
                            else
                            {
                                if (VarGet(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE) == TRUE)
                                {
                                    VarSet(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                                    VarSet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
                                }
                                else
                                {
                                    if (VarGet(VAR_ELLI_DOCTOR_WEDDING_MISSED))
                                    {
                                        VarSet(VAR_ELLI_DOCTOR_WEDDING_MISSED, FALSE);
                                        VarSet(VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                                        ClearEntityEventScript(ENTITY_DOCTOR);
                                        ClearEntityEventScript(ENTITY_ELLEN);
                                        ClearEntityEventScript(ENTITY_ELLI);
                                        ClearEntityEventScript(ENTITY_STU);
                                        ClearEntityEventScript(ENTITY_HARRIS);
                                        ClearEntityEventScript(ENTITY_CARTER);
                                        AddNpcFriendship(ENTITY_CARTER, NEG(10));
                                        AddNpcFriendship(ENTITY_ELLEN, NEG(10));
                                        AddNpcFriendship(ENTITY_STU, NEG(10));
                                        AddNpcFriendship(ENTITY_HARRIS, NEG(10));
                                        SetNpcFriendship(ENTITY_ELLI, 100);
                                        SetNpcFriendship(ENTITY_DOCTOR, 100);
                                        VarSet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE) == TRUE)
                                        {
                                            VarSet(VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE, FALSE);
                                            VarSet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, MARRIAGE_STATE_MARRIED);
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
    if (var_1 == SEASON_WINTER && var_2 == DAY_25)
    {
        VarSet(VAR_THOMAS_STOCKING_GIFT_SELECTION, SelectThomasStockingGift());
    }
    if (var_1 == SEASON_SPRING && var_2 == DAY_22)
    {
        if (var_0 >= 6)
        {
            VarSet(VAR_COOKING_FESTIVAL_DISH_CATEGORY, RandomIntInclusive(0, 4));
        }
        else
        {
            VarSet(VAR_COOKING_FESTIVAL_DISH_CATEGORY, var_0 - 1);
        }
    }
    if (var_1 == SEASON_SPRING && var_2 == DAY_18 && VarGet(VAR_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE) == FESTIVAL_INVITATION_NOT_TRIGGERED)
    {
        PrepareHorseRaceEntries(FESTIVAL_HORSE_RACE_ENTRIES_NPC_ONLY);
    }
    if (var_1 == SEASON_FALL && var_2 == DAY_18 && VarGet(VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE) == FESTIVAL_INVITATION_NOT_TRIGGERED)
    {
        PrepareHorseRaceEntries(FESTIVAL_HORSE_RACE_ENTRIES_NPC_ONLY);
    }
    if (var_1 == SEASON_SUMMER && var_2 == DAY_01)
    {
        PrepareAnimalFestivalOpponents();
    }
    if (var_1 == SEASON_FALL && var_2 == DAY_13)
    {
        VarSet(VAR_FESTIVAL_MOON_VIEWING_PARTNER_INDEX, SelectMoonViewingPartner());
    }
    if (var_2 == DAY_30 || var_2 == DAY_01)
    {
        VarSet(VAR_GOURMET_LUNCH_VISIT_OCCURRED_THIS_MONTH, FALSE);
        VarSet(VAR_GOURMET_DINNER_VISIT_OCCURRED_THIS_MONTH, FALSE);
    }
    if (HasGoldenLumberOnFarm())
    {
        VarSet(VAR_GOLDEN_LUMBER_WAS_ON_FARM_AT_DAY_START, TRUE);
    }
    else
    {
        VarSet(VAR_GOLDEN_LUMBER_WAS_ON_FARM_AT_DAY_START, FALSE);
    }
    if (var_1 == SEASON_SPRING && var_2 == DAY_01 || var_1 == SEASON_SPRING && var_2 == DAY_02)
    {
        VarSet(VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_KAREN, FALSE);
        VarSet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_POPURI, FALSE);
        VarSet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_MARY, FALSE);
        VarSet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI, FALSE);
        VarSet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN, FALSE);
        VarSet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_RICK, FALSE);
        VarSet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_KAI, FALSE);
        VarSet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_GRAY, FALSE);
        VarSet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_DOCTOR, FALSE);
        VarSet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_CLIFF, FALSE);
        VarSet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_WON, FALSE);
        VarSet(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_GOURMET, FALSE);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_RICK, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_KAI, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_GRAY, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_DOCTOR, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_CLIFF, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_WON, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_GOURMET, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_NOT_TRIGGERED);
        VarSet(VAR_SPRING_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INACTIVE);
        VarSet(VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_NOT_TRIGGERED);
        VarSet(VAR_COOKING_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INACTIVE);
        VarSet(VAR_COOKING_FESTIVAL_COMPLETED, FESTIVAL_PHASE_INACTIVE);
        VarSet(VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_NOT_TRIGGERED);
        VarSet(VAR_BEACH_DAY_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INACTIVE);
        VarSet(VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_NOT_TRIGGERED);
        VarSet(VAR_CHICKEN_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INACTIVE);
        VarSet(VAR_COW_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_NOT_TRIGGERED);
        VarSet(VAR_COW_FESTIVAL_SESSION_STATE, FESTIVAL_PHASE_INACTIVE);
        VarSet(VAR_FIREWORKS_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INACTIVE);
        VarSet(VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_NOT_TRIGGERED);
        VarSet(VAR_MUSIC_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INACTIVE);
        VarSet(VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED, FALSE);
        VarSet(VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_NOT_TRIGGERED);
        VarSet(VAR_HARVEST_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INACTIVE);
        VarSet(VAR_HARVEST_FESTIVAL_SESSION_PHASE, HARVEST_FESTIVAL_SESSION_BEFORE_JUDGING);
        VarSet(VAR_DAILY_RESET_EVENT_FLAG, FALSE);
        VarSet(VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_NOT_TRIGGERED);
        VarSet(VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INACTIVE);
        VarSet(VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE, FESTIVAL_INVITATION_NOT_TRIGGERED);
        VarSet(VAR_SHEEP_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INACTIVE);
        VarSet(VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_NONE);
        VarSet(VAR_STARRY_NIGHT_POPURI_HOUSEHOLD_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_STARRY_NIGHT_ANN_HOUSEHOLD_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_STARRY_NIGHT_ELLI_HOUSEHOLD_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_STARRY_NIGHT_KAREN_HOUSEHOLD_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_STARRY_NIGHT_MARY_HOUSEHOLD_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_STARRY_NIGHT_POPURI_INVITATION_HANDLED, FALSE);
        VarSet(VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED, FALSE);
        VarSet(VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED, FALSE);
        VarSet(VAR_STARRY_NIGHT_KAREN_INVITATION_HANDLED, FALSE);
        VarSet(VAR_STARRY_NIGHT_MARY_INVITATION_HANDLED, FALSE);
        VarSet(VAR_STARRY_NIGHT_KAI_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_STARRY_NIGHT_CLIFF_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_STARRY_NIGHT_DOCTOR_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_STARRY_NIGHT_RICK_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_STARRY_NIGHT_GRAY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_STARRY_NIGHT_KAI_INVITATION_HANDLED, FALSE);
        VarSet(VAR_STARRY_NIGHT_CLIFF_INVITATION_HANDLED, FALSE);
        VarSet(VAR_STARRY_NIGHT_DOCTOR_INVITATION_HANDLED, FALSE);
        VarSet(VAR_STARRY_NIGHT_RICK_INVITATION_HANDLED, FALSE);
        VarSet(VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED, FALSE);
        VarSet(VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_NEW_YEAR_SUNRISE_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_KAI_RETURN_GREETING_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_KAI_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_CLIFF_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_DOCTOR_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_RICK_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_GRAY_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_WON_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_GOURMET_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_SHOOTING_STAR_WISH_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        VarSet(VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
    }
    if (var_1 == SEASON_SPRING && var_2 == DAY_15 || var_1 == SEASON_SPRING && var_2 == DAY_16)
    {
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_POPURI, FALSE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ANN, FALSE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ELLI, FALSE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAREN, FALSE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_MARY, FALSE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAI, FALSE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_CLIFF, FALSE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_DOCTOR, FALSE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_RICK, FALSE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GRAY, FALSE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_WON, FALSE);
        VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GOURMET, FALSE);
    }
    if (VarGet(VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        VarSet(VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        if (!(VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2 || VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2 || VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2 || VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2 || VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2 || VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2 || VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2 || VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WEDDING_SEASON) == var_1 && VarGet(VAR_WEDDING_DAY) == var_2))
        {
            JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
        }
    }
    JumpToScript(EventScript_1051_SystemEvent_ScheduleDailyEvents);
}
