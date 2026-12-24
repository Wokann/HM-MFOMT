#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0110_LocationInteraction_InspectPlantsAndSnowman.h"

void EventScript_0110_LocationInteraction_InspectPlantsAndSnowman(void)
{
    OpenTalkWindow();
    if (VarGet(VAR_SEASON) == SEASON_WINTER)
    {
        if (VarGet(VAR_DAY) == DAY_01 && VarGet(VAR_HOUR) < 6)
        {
            ShowInstantTalkMessage(gText_LocationInteraction_InspectPlantsAndSnowman_Plants);
        }
        else
        {
            ShowInstantTalkMessage(gText_LocationInteraction_InspectPlantsAndSnowman_Snowman);
        }
    }
    else
    {
        if (VarGet(VAR_SEASON) == SEASON_SPRING)
        {
            if (VarGet(VAR_DAY) == DAY_01 && VarGet(VAR_HOUR) < 6)
            {
#if defined(BUGFIX) || defined(LANGUAGE_JP)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectPlantsAndSnowman_Snowman);
#elif defined(LANGUAGE_US)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectPlantsAndSnowman_JapaneseSnowmanLabelBeforeSpringTransition);
#endif
            }
            else
            {
#if defined(BUGFIX) || defined(LANGUAGE_JP)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectPlantsAndSnowman_Plants);
#elif defined(LANGUAGE_US)
                ShowInstantTalkMessage(gText_LocationInteraction_InspectPlantsAndSnowman_JapanesePlantsLabelAfterSpringTransition);
#endif
            }
        }
        else
        {
            ShowInstantTalkMessage(gText_LocationInteraction_InspectPlantsAndSnowman_Plants);
        }
    }
    CloseTalkWindow();
}
