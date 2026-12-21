#include "intro_scene.hh"

// Define the startup table before the implementation dependencies below.
// Their library literals follow this table in the original ordinary rodata.
EXTERN_C

// BG0 through BG3 each use one 64-by-32 tilemap, stored as 64 entries
// per row. The native loader sends each row's left/right halves to
// the paired 32-by-32 screen blocks; table order is BG register order.
u8 const * const gIntroSceneStartupBgTilemaps[4] = {
    gIntroSceneStartupBg0Tilemap,
    gIntroSceneStartupBg1Tilemap,
    gIntroSceneStartupBg2Tilemap,
    gIntroSceneStartupBg3Tilemap,
};

EXTERN_C_END

#include <new>

char const gCppRuntimeError_IntroSceneStartup[] ALIGN(4) =
    "Error";
