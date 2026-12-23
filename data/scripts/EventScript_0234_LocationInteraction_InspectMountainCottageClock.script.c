#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0234_LocationInteraction_InspectMountainCottageClock.h"

void EventScript_0234_LocationInteraction_InspectMountainCottageClock(void)
{
    OpenTalkWindow();
    SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_YEAR));
    switch (VarGet(VAR_SEASON))
    {
        case SEASON_SPRING:
            SetTextVariableToString(TEXT_VARIABLE_2, gText_LocationInteraction_InspectMountainCottageClock_Spring);
            break;
        case SEASON_SUMMER:
            SetTextVariableToString(TEXT_VARIABLE_2, gText_LocationInteraction_InspectMountainCottageClock_Summer);
            break;
        case SEASON_FALL:
            SetTextVariableToString(TEXT_VARIABLE_2, gText_LocationInteraction_InspectMountainCottageClock_Fall);
            break;
        case SEASON_WINTER:
            SetTextVariableToString(TEXT_VARIABLE_2, gText_LocationInteraction_InspectMountainCottageClock_Winter);
            break;
    }
    SetTextVariableToNumber(TEXT_VARIABLE_3, VarGet(VAR_DAY));
    switch (VarGet(VAR_DAY_OF_WEEK))
    {
        case DAY_OF_WEEK_SUNDAY:
            SetTextVariableToString(TEXT_VARIABLE_4, gText_LocationInteraction_InspectMountainCottageClock_Sunday);
            break;
        case DAY_OF_WEEK_MONDAY:
            SetTextVariableToString(TEXT_VARIABLE_4, gText_LocationInteraction_InspectMountainCottageClock_Monday);
            break;
        case DAY_OF_WEEK_TUESDAY:
            SetTextVariableToString(TEXT_VARIABLE_4, gText_LocationInteraction_InspectMountainCottageClock_Tuesday);
            break;
        case DAY_OF_WEEK_WEDNESDAY:
            SetTextVariableToString(TEXT_VARIABLE_4, gText_LocationInteraction_InspectMountainCottageClock_Wednesday);
            break;
        case DAY_OF_WEEK_THURSDAY:
            SetTextVariableToString(TEXT_VARIABLE_4, gText_LocationInteraction_InspectMountainCottageClock_Thursday);
            break;
        case DAY_OF_WEEK_FRIDAY:
            SetTextVariableToString(TEXT_VARIABLE_4, gText_LocationInteraction_InspectMountainCottageClock_Friday);
            break;
        case DAY_OF_WEEK_SATURDAY:
            SetTextVariableToString(TEXT_VARIABLE_4, gText_LocationInteraction_InspectMountainCottageClock_Saturday);
            break;
    }
    ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_CurrentDate);
    if (VarGet(VAR_HOUR) < 12)
    {
        SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_HOUR));
        SetTextVariableToNumber(TEXT_VARIABLE_2, VarGet(VAR_MINUTE));
        if (VarGet(VAR_HOUR) < 10)
        {
            if (VarGet(VAR_MINUTE) < 10)
            {
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_MorningTimeSpacedZeroPaddedMinutes);
            }
            else
            {
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_MorningTimeSpacedMinutes);
            }
        }
        else
        {
            if (VarGet(VAR_MINUTE) < 10)
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_MorningTimeZeroPaddedMinutes);
#elif defined(REGION_US)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_MorningTimeSpacedZeroPaddedMinutes);
#endif
            }
            else
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_MorningTimeMinutes);
#elif defined(REGION_US)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_MorningTimeSpacedMinutes);
#endif
            }
        }
    }
    else
    {
        SetTextVariableToNumber(TEXT_VARIABLE_1, VarGet(VAR_HOUR) - 12);
        SetTextVariableToNumber(TEXT_VARIABLE_2, VarGet(VAR_MINUTE));
        if (VarGet(VAR_HOUR) < 22)
        {
            if (VarGet(VAR_MINUTE) < 10)
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_AfternoonTimeSpacedZeroPaddedMinutes);
#elif defined(REGION_US)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_AfternoonTimeZeroPaddedMinutes);
#endif
            }
            else
            {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_AfternoonTimeSpacedMinutes);
#elif defined(REGION_US)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_AfternoonTimeMinutes);
#endif
            }
        }
        else
        {
            if (VarGet(VAR_MINUTE) < 10)
            {
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_AfternoonTimeZeroPaddedMinutes);
            }
            else
            {
                ShowInstantTalkMessage(gText_LocationInteraction_InspectMountainCottageClock_AfternoonTimeMinutes);
            }
        }
    }
    CloseTalkWindow();
}
