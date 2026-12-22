#ifndef MAP_PATCH_FLAGS_HH
#define MAP_PATCH_FLAGS_HH

#include "constants/doors.h"
#include "prelude.h"
#include <stl_bitset.h>

// Saved open-door bits at +0x3514, indexed by DoorIndex.
struct MapPatchFlags
{
    enum { DOOR_COUNT = DOOR_HOT_SPRING_ENTRANCE + 1 };

    MapPatchFlags();
    bool IsClear(u32 index) const;
    void Set(u32 index);
    void Clear(u32 index);
    void ClearAll();

    std::bitset<DOOR_COUNT> value;
};



// Each door has a closed and open patch at the same tile position.
// The final two bytes of a row are natural four-byte alignment padding.
struct FieldRenderRectDescriptor;
struct FieldRenderPatchPlacement;
struct MapDoorPatch
{
    FieldRenderRectDescriptor const * closed_patch;
    FieldRenderRectDescriptor const * open_patch;
    u8 tile_x;
    u8 tile_y;
};


extern MapDoorPatch const gMapDoorPatches[MapPatchFlags::DOOR_COUNT];
extern "C" FieldRenderPatchPlacement SelectMapDoorPatch(MapPatchFlags const & flags, u32 index, bool winter);

#endif // MAP_PATCH_FLAGS_HH
