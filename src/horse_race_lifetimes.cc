#pragma implementation "horse_race_medal_exchange.hh"
#pragma implementation "horse_race.hh"
#include "horse_race.hh"
#include "decimal_text.hh"

UiTextSubstitution HorseRaceTextVariables::Lookup(u32 code)
{
    u32 name_id;
    switch (code) {
    case ROUND_NUMBER:
        char text[8];
        FormatMenuDecimal(round_number, text, 0);
        return UiTextSubstitution(true, FixedStr<31>(text));

    case CONTESTANT_NAME_1:
        name_id = contestant_name_ids[0];
        goto contestant_name;
    case CONTESTANT_NAME_2:
        name_id = contestant_name_ids[1];
        goto contestant_name;
    case CONTESTANT_NAME_3:
        name_id = contestant_name_ids[2];
        goto contestant_name;
    case CONTESTANT_NAME_4:
        name_id = contestant_name_ids[3];
    contestant_name:
        if (name_id != HORSE_RACE_PLAYER_NAME_ID)
            return UiTextSubstitution(true, FixedStr<31>(gText_AnimalFestival_LivestockContestantNames[name_id]));
        // Fall through when the slot belongs to the player's horse.
    case PLAYER_HORSE_NAME:
        break;

    default:
        return UiTextSubstitution(false, FixedStr<31>());
    }
    return UiTextSubstitution(true, FixedStr<31>(player_horse_name));
}
