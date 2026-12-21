#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0412_SystemMenu_FestivalCalendar.h"

void EventScript_0412_SystemMenu_FestivalCalendar(void)
{
    OpenTalkWindow();
    if (HasGoldenLumberOnFarm())
    {
        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_GoldenLumberWarning);
    }
    else
    {
        switch (VarGet(VAR_SEASON))
        {
            case SEASON_SPRING:
                switch (VarGet(VAR_DAY))
                {
                    case DAY_01:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_NewYearFestivalListing);
                        break;
                    case DAY_02:
                    case DAY_03:
                    case DAY_04:
                    case DAY_05:
                    case DAY_06:
                    case DAY_07:
                    case DAY_08:
                    case DAY_09:
                    case DAY_10:
                    case DAY_11:
                    case DAY_12:
                    case DAY_13:
                    case DAY_14:
                    case DAY_15:
                    case DAY_16:
                    case DAY_17:
                    case DAY_18:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_SpringHorseRaceListing);
                        break;
                    case DAY_19:
                    case DAY_20:
                    case DAY_21:
                    case DAY_22:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_CookingFestivalListing);
                        break;
                    case DAY_23:
                    case DAY_24:
                    case DAY_25:
                    case DAY_26:
                    case DAY_27:
                    case DAY_28:
                    case DAY_29:
                    case DAY_30:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_BeachDayListing);
                        break;
                }
                break;
            case SEASON_SUMMER:
                switch (VarGet(VAR_DAY))
                {
                    case DAY_01:
                    case DAY_02:
                    case DAY_03:
                    case DAY_04:
                    case DAY_05:
                    case DAY_06:
                    case DAY_07:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_ChickenFestivalListing);
                        break;
                    case DAY_08:
                    case DAY_09:
                    case DAY_10:
                    case DAY_11:
                    case DAY_12:
                    case DAY_13:
                    case DAY_14:
                    case DAY_15:
                    case DAY_16:
                    case DAY_17:
                    case DAY_18:
                    case DAY_19:
                    case DAY_20:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_CowFestivalListing);
                        break;
                    case DAY_21:
                    case DAY_22:
                    case DAY_23:
                    case DAY_24:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_FireworksFestivalListing);
                        break;
                    case DAY_25:
                    case DAY_26:
                    case DAY_27:
                    case DAY_28:
                    case DAY_29:
                    case DAY_30:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_MusicFestivalListing);
                        break;
                }
                break;
            case SEASON_FALL:
                switch (VarGet(VAR_DAY))
                {
                    case DAY_01:
                    case DAY_02:
                    case DAY_03:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_MusicFestivalListing);
                        break;
                    case DAY_04:
                    case DAY_05:
                    case DAY_06:
                    case DAY_07:
                    case DAY_08:
                    case DAY_09:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_HarvestFestivalListing);
                        break;
                    case DAY_10:
                    case DAY_11:
                    case DAY_12:
                    case DAY_13:
                    case DAY_14:
                    case DAY_15:
                    case DAY_16:
                    case DAY_17:
                    case DAY_18:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_FallHorseRaceListing);
                        break;
                    case DAY_19:
                    case DAY_20:
                    case DAY_21:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_SheepFestivalListing);
                        break;
                    case DAY_22:
                    case DAY_23:
                    case DAY_24:
                    case DAY_25:
                    case DAY_26:
                    case DAY_27:
                    case DAY_28:
                    case DAY_29:
                    case DAY_30:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_YearEndEventsFallPreview);
                        break;
                }
                break;
            case SEASON_WINTER:
                script_switch_compact (VarGet(VAR_DAY))
                {
                    case DAY_01:
                    case DAY_02:
                    case DAY_03:
                    case DAY_04:
                    case DAY_05:
                    case DAY_06:
                    case DAY_07:
                    case DAY_08:
                    case DAY_09:
                    case DAY_10:
                    case DAY_11:
                    case DAY_12:
                    case DAY_13:
                    case DAY_14:
                    case DAY_15:
                    case DAY_16:
                    case DAY_17:
                    case DAY_18:
                    case DAY_19:
                    case DAY_20:
                    case DAY_21:
                    case DAY_22:
                    case DAY_23:
                    case DAY_24:
                    case DAY_25:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_YearEndEventsEarlyWinter);
                        break;
                    case DAY_26:
                    case DAY_27:
                    case DAY_28:
                    case DAY_29:
                    case DAY_30:
                        ShowInstantTalkMessage(gText_SystemMenu_FestivalCalendar_YearEndAndNewYearEventsLateWinter);
                        break;
                }
                break;
        }
    }
    CloseTalkWindow();
}
