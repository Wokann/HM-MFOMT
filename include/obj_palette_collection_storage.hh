#ifndef OBJ_PALETTE_COLLECTION_STORAGE_HH
#define OBJ_PALETTE_COLLECTION_STORAGE_HH

#include "obj_palette_pool.hh"
#include "allocation_failure.hh"
#include "utility/container_algorithms.hh"

#include <memory>
#include <algorithm>
#include <new>
#include <stdlib.h>


// Neither native default nor copy construction writes these bytes.
// Keep their meaning unknown rather than inventing allocator state.
struct ObjPaletteCollectionStoragePrefix {
    u8 prefix_bytes[4];
    ObjPaletteCollectionStoragePrefix() {}
    ObjPaletteCollectionStoragePrefix(ObjPaletteCollectionStoragePrefix const &) {}
};

struct ObjPaletteCollectionStorageBounds {
    ObjPaletteCollectionStoragePrefix prefix;
    ObjPaletteCollectionEntry * end;
    ObjPaletteCollectionStorageBounds(ObjPaletteCollectionStoragePrefix const & prefix)
        : prefix(prefix), end(0) {}
};

struct ObjPaletteCollectionStorage {
    explicit ObjPaletteCollectionStorage(u8 const & count, ObjPaletteCollectionStoragePrefix const & prefix = ObjPaletteCollectionStoragePrefix());
    ~ObjPaletteCollectionStorage();
    struct ObjPaletteCollectionEntry * first;
    struct ObjPaletteCollectionEntry * last;
    ObjPaletteCollectionStorageBounds allocation;
    struct ObjPaletteCollectionEntry * cursor;

    // Reserve is used before population; it does not retarget an existing cursor.
    void Reserve(u32 count);

private:
    void Grow(ObjPaletteCollectionEntry * old_end, u32 count, ObjPaletteCollectionEntry const & value);
    void PushBack(ObjPaletteCollectionEntry const & value);
};

inline void ObjPaletteCollectionStorage::Grow(ObjPaletteCollectionEntry * old_end,
    u32 count, ObjPaletteCollectionEntry const & value)
{
    u32 old_size = old_end - first;
    u32 new_size = old_size + std::max(old_size, count);
    ObjPaletteCollectionEntry * replacement = AllocateArrayStorage<ObjPaletteCollectionEntry>(new_size);
    ObjPaletteCollectionEntry * current = replacement;
    current = uninitialized_copy_ptrs(first, old_end, current);
    if (count == 1) {
        std::construct(current, value);
        ++current;
    } else {
        current = uninitialized_fill_n_ptrs(current, count, value);
    }
    std::destroy(first, last);
    if (first != nullptr)
        free(first);
    SetArrayStorage(*this, replacement, current, replacement + new_size);
}

inline void ObjPaletteCollectionStorage::PushBack(ObjPaletteCollectionEntry const & value)
{
    if (last != allocation.end) {
        std::construct(last, value);
        ++last;
    } else {
        Grow(last, 1, value);
    }
}

inline ObjPaletteCollectionStorage::ObjPaletteCollectionStorage(u8 const & count, ObjPaletteCollectionStoragePrefix const & prefix)
    : first(0), last(0), allocation(prefix)
{
    u8 remaining = count;
    Reserve(remaining);
    while (remaining-- != 0)
        PushBack(ObjPaletteCollectionEntry());
    cursor = first;
}

inline ObjPaletteCollectionStorage::~ObjPaletteCollectionStorage()
{
    destroy_ptrs(first, last);
    if (first != 0)
        free(first);
}

#endif // OBJ_PALETTE_COLLECTION_STORAGE_HH
