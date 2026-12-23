#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/upgrades.h"
#include "constants/weather.h"
#include "npc_schedule_gotz.hh"
#include "game_state.hh"

extern "C" u32 SelectGotzSchedule(GameStateSaveImage const * context)
{
    GameStateSaveImage const & save = *context;
    GameDayDate date(save.clock.calendar);
    u8 season = date.season;
    u8 day = date.day;
    u8 weekday = date.weekday;
    if (static_cast<u8>(IsNpcScheduleDateListed(season, day)))
        return 5;

    u32 weather = save.clock.weather_today;
    Gotz const & carpenter = save.npcs.gotz;
    if (carpenter.GetConstruction() != Gotz::CONSTRUCTION_NONE && !carpenter.IsConstructionComplete()
        && !carpenter.IsConstructionOrderedToday()
        && (weather < WEATHER_TYPHOON || weather > WEATHER_SNOWSTORM)) {
        switch (carpenter.GetConstruction()) {
        case Gotz::CONSTRUCTION_NONE: break;
        case Gotz::CONSTRUCTION_UPGRADE_FARMHOUSE:
            switch (save.farm.farm_house.GetUpgradeLevel()) {
            case FARMHOUSE_UPGRADE_ORIGINAL: return 6;
            case FARMHOUSE_UPGRADE_FIRST_EXTENSION: return 7;
            case FARMHOUSE_UPGRADE_SECOND_EXTENSION: return 13;
            }
            break;
        case Gotz::CONSTRUCTION_UPGRADE_COOP: return 8;
        case Gotz::CONSTRUCTION_UPGRADE_BARN: return 9;
        case Gotz::CONSTRUCTION_BUILD_TOWN_COTTAGE: return 14;
        case Gotz::CONSTRUCTION_WINDOW_WITH_SHUTTERS:
        case Gotz::CONSTRUCTION_WINDOW_WITHOUT_SHUTTERS:
        case Gotz::CONSTRUCTION_ROUND_WINDOW: return 10;
        case Gotz::CONSTRUCTION_RED_MAILBOX:
        case Gotz::CONSTRUCTION_BLUE_MAILBOX:
        case Gotz::CONSTRUCTION_STRANGE_MAILBOX: return 11;
        case Gotz::CONSTRUCTION_RED_DOGHOUSE:
        case Gotz::CONSTRUCTION_BLUE_DOGHOUSE:
        case Gotz::CONSTRUCTION_STRANGE_DOGHOUSE: return 12;
        }
    }
    switch (weekday) {
    default: return 1;
    case DAY_OF_WEEK_THURSDAY:
    case DAY_OF_WEEK_FRIDAY: return 2;
    case DAY_OF_WEEK_SATURDAY: return 3;
    case DAY_OF_WEEK_SUNDAY: return 4;
    }
}

#include "generated/npcs/gotz.inc"
