#pragma implementation "obj_tile_pool_storage.hh"
#include "obj_tile_pool.hh"
#include <algorithm>

ObjTilePoolState * gObjTilePool;

EXTERN_C
void __builtin_delete(void *);
EXTERN_C_END

ObjTilePoolOwner::ObjTilePoolOwner()
{
    if (gObjTilePool == nullptr)
        gObjTilePool = new ObjTilePoolState;
    ++gObjTilePool->reference_count;
}

ObjTilePoolOwner::ObjTilePoolOwner(ObjTilePoolOwner const &)
{
    // The adjacent release routine frees the shared state at zero owners.
    ++gObjTilePool->reference_count;
}

ObjTilePoolOwner::~ObjTilePoolOwner()
{
    ObjTilePoolState * state = gObjTilePool;
    u32 * refcount = &state->reference_count;
    u32 remaining = *refcount - 1;
    *refcount = remaining;
    if (remaining == 0) {
        if (state != 0)
            __builtin_delete(state);
        gObjTilePool = (ObjTilePoolState *)remaining;
    }
}

void ObjTilePoolOwner::Reserve(u32 first, u32 count)
{
    ObjTilePoolState & state = *gObjTilePool;
    if (state.reserved_count != 0) {
        state.tile_tree.Unreserve(state.reserved_first, state.reserved_count);
        state.reserved_count = 0;
    }
    if (count != 0) {
        u32 end = first + count;
        ObjTileTree1024 * tree;
        u16 * reserved_first;
        u16 * reserved_count;
        u32 index = 0;
        u16 initial_allocations = state.allocation_count;
        reserved_count = &state.reserved_count;
        tree = &state.tile_tree;
        reserved_first = &state.reserved_first;
        u16 & allocations = state.allocation_count;
        if (initial_allocations != 0) {
            for (;;) {
                if (state.IsAllocated(index)) {
                    ObjTilePoolEntry & entry = state.pool.entries[index];
                    u32 start = entry.data.params.tile_index;
                    if (first < start + (1u << entry.data.params.size_shift) && start < end) {
                        tree->Free(entry.data.params.tile_index, entry.data.params.size_shift);
                        entry.generation = 0;
                        entry.data.next_free = state.pool.first_free;
                        state.pool.first_free = &entry;
                        if (index < ARRAY_COUNT(state.pool.entries))
                            state.occupied.Word(index / OBJ_TILE_SLOT_WORD_BITS) &= ~(1u << (index % OBJ_TILE_SLOT_WORD_BITS));
                        --allocations;
                    }
                }
                ++index;
                if (allocations == 0 || index >= ARRAY_COUNT(state.pool.entries))
                    break;
            }
        }
        tree->Reserve(first, count);
        *reserved_first = first;
        *reserved_count = count;
    }
}

u32 AllocateObjTileHandle(void *, u32 size_shift)
{
    ObjTilePoolState * state = gObjTilePool;
    u32 value;
    u32 const first = state->tile_tree.Allocate(size_shift);
    bool valid = first < TOTAL_OBJ_TILE_COUNT;
    if (valid) {
        ObjTileHandlePool & pool = state->pool;
        ObjTilePoolEntry * current = pool.first_free;
        ObjTilePoolEntry * entry = pool.AllocEntry(current);
        if (entry != 0) {
            u32 index = entry - pool.entries;
            if (index < ARRAY_COUNT(pool.entries))
                state->occupied.Word(index / OBJ_TILE_SLOT_WORD_BITS) |= 1u << (index % OBJ_TILE_SLOT_WORD_BITS);
            ++state->allocation_count;
            entry->data.params.tile_index = first;
            entry->data.params.size_shift = size_shift;
            entry->data.params.reference_count = 1;
            u32 generation = state->next_generation + 1;
            if (generation > 0xFFFF)
                generation = 1;
            current->generation = generation;
            state->next_generation = generation;
            ObjTileHandle result;
            result.value = 0;
            result.fields.index = index;
            result.fields.generation = current->generation;
            value = result.value;
            goto done;
        }
        state->tile_tree.Free(first, size_shift);
    }
    value = 0;
done:
    return value;
}

void ReleaseObjTileHandle(void *, u32 value)
{
    ObjTilePoolState * state = gObjTilePool;
    if (value != 0) {
        ObjTileHandle handle;
        handle.value = value;
        u32 const index = handle.Index();
        if (state->IsAllocated(index)) {
            ObjTilePoolEntry & entry = state->pool.GetEntry(index);
            bool valid = handle.fields.generation == entry.generation;
            if (valid) {
                u16 remaining = --entry.data.params.reference_count;
                if (remaining == 0) {
                    state->tile_tree.Free(entry.data.params.tile_index, entry.data.params.size_shift);
                    entry.generation = remaining;
                    entry.data.next_free = state->pool.first_free;
                    state->pool.first_free = &entry;
                    if (index < ARRAY_COUNT(state->pool.entries))
                        state->occupied.Word(index / OBJ_TILE_SLOT_WORD_BITS) &= ~(1u << (index % OBJ_TILE_SLOT_WORD_BITS));
                    --state->allocation_count;
                }
            }
        }
    }
}

u32 RetainObjTileHandle(void *, u32 value)
{
    ObjTilePoolState * state = gObjTilePool;
    if (value != 0) {
        ObjTileHandle handle;
        handle.value = value;
        if (state->IsAllocated(handle.Index())) {
            ObjTilePoolEntry & entry = state->pool.GetEntry(handle.Index());
            bool valid = handle.fields.generation == entry.generation;
            if (valid) {
                u16 previous = entry.data.params.reference_count;
                if (++entry.data.params.reference_count != 0)
                    return value;
                entry.data.params.reference_count = previous;
            }
        }
    }
    return 0;
}

u32 GetObjTileIndex(void const *, u32 value)
{
    ObjTilePoolState * state = gObjTilePool;
    if (value != 0) {
        ObjTileHandle handle;
        handle.value = value;
        if (state->IsAllocated(handle.Index())) {
            ObjTilePoolEntry const & entry = state->pool.GetEntry(handle.Index());
            bool valid = handle.fields.generation == entry.generation;
            if (valid)
                return entry.data.params.tile_index;
        }
    }
    return 0xFFFFFFFFu;
}

u32 GetObjTileSizeShift(void *, u32 value)
{
    ObjTilePoolState * state = gObjTilePool;
    if (value != 0) {
        ObjTileHandle handle;
        handle.value = value;
        if (state->IsAllocated(handle.Index())) {
            ObjTilePoolEntry const & entry = state->pool.GetEntry(handle.Index());
            bool valid = handle.fields.generation == entry.generation;
            if (valid)
                return entry.data.params.size_shift;
        }
    }
    // Eleven is the original invalid-handle sentinel, not an allocation size.
    return 11;
}

u32 GetObjTileHandleReferenceCount(void *, u32 value)
{
    ObjTilePoolState * state = gObjTilePool;
    if (value != 0) {
        ObjTileHandle handle;
        handle.value = value;
        if (state->IsAllocated(handle.Index())) {
            ObjTilePoolEntry const & entry = state->pool.GetEntry(handle.Index());
            bool valid = handle.fields.generation == entry.generation;
            if (valid)
                return entry.data.params.reference_count;
        }
    }
    return 0;
}

u16 GetAllocatedObjTileHandleCount(void)
{
    return gObjTilePool->allocation_count;
}

u32 GetObjTileHandleCapacity(void)
{
    return ARRAY_COUNT(gObjTilePool->pool.entries);
}

void ObjTileTree1024::Fill()
{
    FillObjTileTree512(&children[0]);
    FillObjTileTree512(&children[1]);
    full = true;
    empty = false;
}

void ObjTileTree1024::Clear()
{
    ClearObjTileTree512(&children[1]);
    ClearObjTileTree512(&children[0]);
    full = false;
    empty = true;
}

void ObjTileTree1024::Reserve(u32 offset, u32 length)
{
    if (offset > TOTAL_OBJ_TILE_COUNT - 1 || length == 0)
        return;
    if (offset == 0 && length > TOTAL_OBJ_TILE_COUNT - 1) {
        Fill();
        return;
    }
    if (offset <= 511) {
        u32 first_capacity = 512 - offset;
        u32 count = std::min(length, first_capacity);
        children[0].Reserve(offset, count);
    }
    if (offset + length > 512) {
        u32 second_offset = offset > 511 ? offset - 512 : 0;
        u32 second_length = offset + length;
        second_length -= 512;
        second_length -= second_offset;
        children[1].Reserve(second_offset, second_length);
    }
    u32 active = 0;
    if (children[0].full != 0)
        active = (0u - children[1].full) >> 31;
    full = active;
    empty = false;
}

void ObjTileTree1024::Unreserve(u32 offset, u32 length)
{
    if (offset > TOTAL_OBJ_TILE_COUNT - 1 || length == 0)
        return;
    if (offset == 0 && length > TOTAL_OBJ_TILE_COUNT - 1) {
        Clear();
        return;
    }
    u32 first_limit = 511;
    ObjTileTree512 * first = &children[0];
    if (offset <= first_limit) {
        u32 first_capacity = 512 - offset;
        u32 count = std::min(length, first_capacity);
        first->Unreserve(offset, count);
    }
    if (offset + length > 512) {
        u32 second_offset = offset > 511 ? offset - 512 : 0;
        u32 second_length = offset + length;
        second_length -= 512;
        second_length -= second_offset;
        children[1].Unreserve(second_offset, second_length);
    }
    full = false;
    u32 active = 0;
    if (first->empty != 0) {
        ObjTileTree512 * second = &children[1];
        active = (0u - second->empty) >> 31;
    }
    empty = active;
}

u32 ObjTileTree1024::Allocate(u32 size_shift)
{
    u32 index;
    ObjTileTree512 * child;

    if (size_shift <= 9) {
        for (index = 0, child = children; (int)index <= 1; ++child, ++index) {
            u32 offset;
            u32 active;
            u32 valid;
            // Snapshot the flag before the child allocator changes its state.
            u8 const child_full = child->full;
            if (child_full == 0) {
                offset = child->Allocate(size_shift);
                valid = 0;
                if (offset <= 0x1FF)
                    valid = 1;
                if (valid != 0) {
                    empty = child_full;
                    active = 0;
                    if (children[0].full != 0)
                        active = (0u - children[1].full) >> 31;
                    full = active;
                    return (index << 9) | offset;
                }
            }
        }
    } else if (size_shift == 10 && empty != 0) {
        Fill();
        return 0;
    }
    return TOTAL_OBJ_TILE_COUNT;
}

void ObjTileTree1024::Free(u32 offset, u32 size_shift)
{
    if (size_shift <= 9) {
        u32 use_second = offset & 512;
        ObjTileTree512 * first = &children[0];
        ObjTileTree512 * child = first;
        if (use_second)
            child = &children[1];
        child->Free(offset, size_shift);
        full = false;
        u32 active = 0;
        if (first->empty != 0) {
            ObjTileTree512 * second = &children[1];
            active = (0u - second->empty) >> 31;
        }
        empty = active;
    } else if (size_shift == 10) {
        Clear();
    }
}

bool ObjTileTree1024::IsEmpty() const
{
    return empty;
}

bool ObjTileTree1024::IsFull() const
{
    return full;
}
