#ifndef FRISBEE_SCOREBOARD_HH
#define FRISBEE_SCOREBOARD_HH

#include "prelude.h"

enum {
    FRISBEE_SCOREBOARD_CONTESTANT_COUNT = 30,
#if defined(REGION_JP)
    FRISBEE_SCOREBOARD_CONTESTANT_NAME_WIDTH = 13,
#elif defined(REGION_US)
    FRISBEE_SCOREBOARD_CONTESTANT_NAME_WIDTH = 14,
#endif
};
extern char const gText_FrisbeeScoreboard_ContestantNames[FRISBEE_SCOREBOARD_CONTESTANT_COUNT][FRISBEE_SCOREBOARD_CONTESTANT_NAME_WIDTH];

extern char const gText_Frisbee_TournamentScoreboard[];

#endif // FRISBEE_SCOREBOARD_HH
