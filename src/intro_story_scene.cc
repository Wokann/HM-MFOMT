#include "intro_story_scene.hh"

extern char const gIntroStorySceneBadAlloc[] = "bad_alloc";

EXTERN_C

// Ten pairs of compressed 32x20 BG tilemaps, in the loader's exact order.
// They are map entries, not 4bpp pixels or OAM descriptors.
u8 const * const gIntroStoryTilemapSources[20] = {
    gIntroStoryFrame00Bg3Tilemap, gIntroStoryFrame00Bg2Tilemap,
    gIntroStoryFrame01Bg3Tilemap, gIntroStoryFrame01Bg2Tilemap,
    gIntroStoryFrame02Bg3Tilemap, gIntroStoryFrame02Bg2Tilemap,
    gIntroStoryFrame03Bg3Tilemap, gIntroStoryFrame03Bg2Tilemap,
    gIntroStoryFrame04Bg3Tilemap, gIntroStoryFrame04Bg2Tilemap,
    gIntroStoryFrame05Bg3Tilemap, gIntroStoryFrame05Bg2Tilemap,
    gIntroStoryFrame06Bg3Tilemap, gIntroStoryFrame06Bg2Tilemap,
    gIntroStoryFrame07Bg3Tilemap, gIntroStoryFrame07Bg2Tilemap,
    gIntroStoryFrame08Bg3Tilemap, gIntroStoryFrame08Bg2Tilemap,
    gIntroStoryFrame09Bg3Tilemap, gIntroStoryFrame09Bg2Tilemap,
};

EXTERN_C_END

#include FOMT_TEXT_INCLUDE(intro_story_scene.cc)
