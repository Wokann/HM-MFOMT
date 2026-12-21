#ifndef FRISBEE_CORE_HH
#define FRISBEE_CORE_HH

#include "prelude.h"

// Native throw results indexed by the gauge and the dog's saved values.
extern u8 const gFrisbeePracticeRefusalChance[5][6];
extern u8 const gFrisbeeThrowFailedRollOutcomes[12][11];
extern u8 const gFrisbeeThrowPassedRollOutcomes[12][11];
extern u16 const gFrisbeeContestantPaletteResourceIds[];
extern u8 const gAnimalFestivalRewardChanceWeights[];
extern u32 const gAnimalFestivalRewardArticleIds[];

extern char const gText_Frisbee_ExplanationQuestion[];
extern char const gText_Frisbee_Yes[];
extern char const gText_Frisbee_No[];
extern char const gText_Frisbee_ExplanationCursorTiming[];
extern char const gText_Frisbee_ExplanationGreenZone[];
extern char const gText_Frisbee_ExplanationRedZone[];
extern char const gText_Frisbee_ExplanationPractice[];
extern char const gText_Frisbee_ExplanationTournament[];
extern char const gText_Frisbee_ExplainAgain[];
extern char const gText_Frisbee_ThrowAgain[];
extern char const gText_Frisbee_TournamentFinished[];
extern char const gText_Frisbee_PlayAgain[];
extern char const gText_Frisbee_DogNoLongerWantsToPlay[];
extern char const gText_Frisbee_FoundItem[];
extern char const gText_Frisbee_FoundNothing[];

#endif // FRISBEE_CORE_HH
