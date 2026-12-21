#ifndef MAP_PATCH_FLAGS_HH
#define MAP_PATCH_FLAGS_HH

#include "constants/doors.h"
#include "prelude.h"

struct MapPatchFlags
{
    enum { DOOR_COUNT = DOOR_SLOT_13 + 1 };
};

struct FieldRenderRectDescriptor;
struct MapDoorPatch
{
    FieldRenderRectDescriptor const * closed_patch;
    FieldRenderRectDescriptor const * open_patch;
    u8 tile_x;
    u8 tile_y;
};


extern MapDoorPatch const gMapDoorPatches[MapPatchFlags::DOOR_COUNT];

#endif // MAP_PATCH_FLAGS_HH
