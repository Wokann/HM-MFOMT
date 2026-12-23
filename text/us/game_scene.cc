#include "config.h"
#include "game_scene.hh"

char const gText_AnimalMemorial_LineBreak[] =
    "\r\n";

char const gText_AnimalMemorial_Continue[] =
    "{Press}";

char const gText_AnimalMemorial_PageBreak[] =
    "\p";

char const gText_AnimalMemorial_Header[] =
    "Today ";

char const gText_AnimalMemorial_FarmSuffix[] =
    " Farm lost";

char const gText_AnimalMemorial_PassedAway[] =
#ifdef BUGFIX
    "their animal(s) to illness.";
#else
    "their animal(s).";
#endif

char const gText_AnimalMemorial_NamesIntro[] =
#ifdef UNIFY_REGIONS
    "We pray for:";
#else
    "We pray for";
#endif

char const gText_AnimalMemorial_PrayerIntro[] =
    "May the soul rest in";

char const gText_AnimalMemorial_PrayerEnding[] =
    "peace...";

#ifdef BUGFIX
char const gText_AnimalMemorial_PassedNaturalLife[] =
    "their animal(s) to old age.";
#endif

#ifndef UNIFY_REGIONS
char const gText_AnimalMemorial_Header_2[] =
    "Today,";

char const gText_AnimalMemorial_FarmSuffix_2[] =
    "Farm lost";

char const gText_AnimalMemorial_NamesIntro_2[] =
    "We pray for:";

char const gText_AnimalMemorial_HappyLife[] =
    "It was a happy ending.";

char const gText_AnimalMemorial_NaturalDeathBlessing[] =
    "May the soul rest in peace.";
#endif
