#ifndef WORLD_SPRITE_BUFFER_HH
#define WORLD_SPRITE_BUFFER_HH

#include "hardware_sprite_buffer.hh"
#include <memory>

// Each key uses seven low bits for the OAM-record index and 25 for sorting.
struct WorldSpritePriorityQueue {
    WorldSpritePriorityQueue() : count(0) {}
    u32 * Begin() { return keys; }
    u32 * End() { return keys + count; }
    ~WorldSpritePriorityQueue() { std::destroy(Begin(), End()); }

    u32 count;
    u32 keys[OAM_SPRITE_COUNT];
};

// Four source-priority buckets share one array of collected OAM records.
// WriteSprites sorts keys and preserves destination affine coefficients.
struct WorldSpriteDrawBuffer {
    WorldSpriteDrawBuffer() : count(0) {}
    void WriteSprites(HardwareSpriteBufferState & destination);

    u8 count;
    WorldSpritePriorityQueue priorities[OAM_PRIORITY_COUNT];
    HardwareSpriteOamRecord sprites[OAM_SPRITE_COUNT];
};


#endif // WORLD_SPRITE_BUFFER_HH
