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
    u32 keys[128];
};

// Four source-priority buckets share one array of collected OAM records.
// WriteSprites sorts keys and preserves destination affine coefficients.
struct WorldSpriteDrawBuffer {
    WorldSpriteDrawBuffer() : count(0) {}
    void WriteSprites(HardwareSpriteBufferState & destination);

    u8 count;
    WorldSpritePriorityQueue priorities[4];
    HardwareSpriteOamRecord sprites[128];
};


#endif // WORLD_SPRITE_BUFFER_HH
