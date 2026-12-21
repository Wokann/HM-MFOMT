#ifndef INTRO_STORY_SCENE_HH
#define INTRO_STORY_SCENE_HH

#include "prelude.h"

EXTERN_C

extern u8 const gIntroStoryFrame00Bg3Tilemap[];
extern u8 const gIntroStoryFrame00Bg2Tilemap[];
extern u8 const gIntroStoryFrame01Bg3Tilemap[];
extern u8 const gIntroStoryFrame01Bg2Tilemap[];
extern u8 const gIntroStoryFrame02Bg3Tilemap[];
extern u8 const gIntroStoryFrame02Bg2Tilemap[];
extern u8 const gIntroStoryFrame03Bg3Tilemap[];
extern u8 const gIntroStoryFrame03Bg2Tilemap[];
extern u8 const gIntroStoryFrame04Bg3Tilemap[];
extern u8 const gIntroStoryFrame04Bg2Tilemap[];
extern u8 const gIntroStoryFrame05Bg3Tilemap[];
extern u8 const gIntroStoryFrame05Bg2Tilemap[];
extern u8 const gIntroStoryFrame06Bg3Tilemap[];
extern u8 const gIntroStoryFrame06Bg2Tilemap[];
extern u8 const gIntroStoryFrame07Bg3Tilemap[];
extern u8 const gIntroStoryFrame07Bg2Tilemap[];
extern u8 const gIntroStoryFrame08Bg3Tilemap[];
extern u8 const gIntroStoryFrame08Bg2Tilemap[];
extern u8 const gIntroStoryFrame09Bg3Tilemap[];
extern u8 const gIntroStoryFrame09Bg2Tilemap[];

// Physical order is BG3 then BG2 for each of the ten background frames.
extern u8 const * const gIntroStoryTilemapSources[20];

EXTERN_C_END

extern char const gText_IntroScene_MotherName[];
extern char const gText_IntroScene_MotherTravelGreeting[];
extern char const gText_IntroScene_FatherName[];
extern char const gText_IntroScene_FatherFishingInvitation[];
extern char const gText_IntroScene_MotherCannotFindPlayer[];
extern char const gText_IntroScene_PlayerResponseWhat[];
extern char const gText_IntroScene_OldManName[];
extern char const gText_IntroScene_OldManFindsPlayer[];
extern char const gText_IntroScene_MotherThanksOldMan[];
extern char const gText_IntroScene_FatherExplainsVacation[];
extern char const gText_IntroScene_OldManOffersStay[];
extern char const gText_IntroScene_FatherAsksAboutStay[];
extern char const gText_IntroScene_OldManWelcomesFamily[];
extern char const gText_IntroScene_MotherTellsPlayerToPlay[];
extern char const gText_IntroScene_UnknownName[];
extern char const gText_IntroScene_UnknownCallsPlayer[];
extern char const gText_IntroScene_UnknownFindsPlayer[];
extern char const gText_IntroScene_GirlName[];
extern char const gText_IntroScene_GirlThinksPlayerDead[];
extern char const gText_IntroScene_GirlInvitesPlayerToPlay[];
extern char const gText_IntroScene_GirlAsksPlayerStory[];
extern char const gText_IntroScene_OldManFarewell[];
extern char const gText_IntroScene_OldManRequestsLetter[];
extern char const gText_IntroScene_OldManGivesAddress[];
extern char const gText_IntroScene_GirlSaysGoodbye[];
extern char const gText_IntroScene_GirlAsksPlayerToReturn[];
extern char const gText_IntroScene_OldManNotesFriend[];
extern char const gText_IntroScene_OldManWaitsForLetter[];

#endif // INTRO_STORY_SCENE_HH
