#ifndef INTRO_GRAPHICS_H
#define INTRO_GRAPHICS_H

#include "prelude.h"

EXTERN_C

extern u8 const gIntroSceneIndexedArchiveCompressed[];
extern u8 const gIntroSceneStartupBg0Tilemap[];
extern u8 const gIntroSceneStartupBg1Tilemap[];
extern u8 const gIntroSceneStartupBg2Tilemap[];
extern u8 const gIntroSceneStartupBg3Tilemap[];
extern u8 const gIntroSceneStartupTiles[];
extern u16 const gIntroSceneStartupPaletteBanks[];

extern u8 const gSharedSceneBackgroundTiles[];
extern u16 const gSharedSceneBackgroundPalette[];
extern u8 const gSharedSceneBackgroundLayer1Tilemap[];
#if !defined(LANGUAGE_JP)
extern u8 const gSharedSceneBackgroundLayer0Tilemap[];
#endif

EXTERN_C_END

#endif // INTRO_GRAPHICS_H
