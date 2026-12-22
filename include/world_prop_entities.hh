#ifndef WORLD_PROP_ENTITIES_HH
#define WORLD_PROP_ENTITIES_HH

#include "entity.hh"

struct EntityEventSparklePosition {
    u16 x ALIGN(2);
    u16 y ALIGN(2);
} PACKED;

extern "C" EntityEventSparklePosition const gEntityEventSparklePositions[];
extern "C" u8 const gEntityEventScrollingHeights[];
extern "C" u32 const gEntityEventScrollingSpeeds[];
// Each record selects one normal/sunrise animation pair and a byte width.
// The remaining bytes are not read by the recovered construction path.
struct EntityEventScrollingSpriteType {
    u16 normal_animation;
    u16 sunrise_animation;
    u8 width;
    u8 unknown_05;
    u16 unknown_06;
};

extern "C" EntityEventScrollingSpriteType const gEntityEventScrollingSpriteTypes[];


extern "C" void CreateEntityNewYearSunriseEffect(AEntity * entity);
extern "C" void PlayEntityNewYearSunriseEffect(AEntity * entity);
extern "C" void DestroyEntityNewYearSunriseEffect(AEntity * entity);
extern "C" void PlayEntityStarSparkleEffect(AEntity * entity);

extern "C" char const gCppRuntimeError_EntityUiThird[];

#endif // WORLD_PROP_ENTITIES_HH
