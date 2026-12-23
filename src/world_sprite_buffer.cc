#include "world_sprite_buffer.hh"

#include "iwram_sort.hh"

void WorldSpriteDrawBuffer::WriteSprites(HardwareSpriteBufferState & destination)
{
    HardwareSpriteOamRecord const * collected = sprites;
    for (u32 priority = 0; priority < ARRAY_COUNT(priorities); ++priority) {
        WorldSpritePriorityQueue & queue = priorities[priority];
        u32 * first = queue.Begin();
        u32 * last = queue.End();
        SortUnsignedWords(first, last);

        for (u32 * key = first; key != last; ++key) {
            u32 sprite_index = *key & OAM_SPRITE_INDEX_MASK;
            destination.AppendSprite(collected[sprite_index]);
        }
    }
    count = 0;
}
