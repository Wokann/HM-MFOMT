#include "field_render_resource_data.hh"

// These are terrain lookup objects, not anonymous zero padding. The 2x3
// blocked patch and twelve 3x5 clear patches address them through their
// descriptors. The following object's alignment supplies each index tail.
#include "generated/maps/supermarket/scenes/displays/empty_item_display.terrain.inc"

FieldRenderTileAttributes const gFieldRenderClearTileAttributes[] = {
    { { false, false, 0, 0 } },
};

u8 const gFieldRenderClearPatchIndices[][3] = {
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
    { 0, 0, 0 },
};
