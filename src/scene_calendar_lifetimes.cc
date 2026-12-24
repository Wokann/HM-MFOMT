#pragma implementation "scene_calendar.hh"
#include "constants/calendar.h"
#include "scene_calendar.hh"
#include "scene_calendar_core.hh"
#include "decimal_text.hh"

UiTextSubstitution CalendarTextVariables::Lookup(u32 code)
{
    switch (static_cast<i32>(code)) {
    case CALENDAR_TEXT_SEASON:
        switch (season) {
        case SEASON_SPRING:
            return UiTextSubstitution(true, FixedStr<31>(gText_Calendar_Spring));
        case SEASON_SUMMER:
            return UiTextSubstitution(true, FixedStr<31>(gText_Calendar_Summer));
        case SEASON_FALL:
            return UiTextSubstitution(true, FixedStr<31>(gText_Calendar_Autumn));
        case SEASON_WINTER:
            return UiTextSubstitution(true, FixedStr<31>(gText_Calendar_Winter));
        }
        break;
    case CALENDAR_TEXT_DAY:
        // The date uses at most two full-width glyphs and a terminator.
        char number[8];
        if (day < 10) {
            number[0] = 0x81;
            number[1] = 0x40;
            FormatMenuDecimal(day, number + 2, 0);
        } else {
            FormatMenuDecimal(day, number, 0);
        }
        return UiTextSubstitution(true, FixedStr<31>(number));

    case CALENDAR_TEXT_PARTNER_NAME:
        return UiTextSubstitution(true, FixedStr<31>(partner_name));
    }
    return UiTextSubstitution(false, FixedStr<31>());
}
