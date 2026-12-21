#ifndef WORLD_AMBIENT_TYPES_HH
#define WORLD_AMBIENT_TYPES_HH

#include "prelude.h"

struct WorldAmbientSpawnWeights {
    u8 season_weight[4];
    u8 count_limit;
} PACKED;

#endif // WORLD_AMBIENT_TYPES_HH
