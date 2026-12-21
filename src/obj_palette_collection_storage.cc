#include "obj_palette_collection_storage.hh"
#include "allocation_failure.hh"
#include "utility/container_algorithms.hh"
#include <memory>
#include <stdlib.h>

void ObjPaletteCollectionStorage::Reserve(u32 count)
{
    if (static_cast<u32>(allocation.end - first) < count) {
        u32 old_size = last - first;
        ObjPaletteCollectionEntry * replacement;
        if (first != 0) {
            // The allocation retry handler can run before the old range is copied.
            ObjPaletteCollectionEntry * old_first = first;
            ObjPaletteCollectionEntry * old_last = last;
            ObjPaletteCollectionEntry * result = AllocateArrayStorage<ObjPaletteCollectionEntry>(count);
            uninitialized_copy_ptrs(old_first, old_last, result);
            replacement = result;
            std::destroy(first, last);
            if (first != 0)
                free(first);
        } else {
            replacement = AllocateArrayStorage<ObjPaletteCollectionEntry>(count);
        }
        SetArrayStorage(*this, replacement, replacement + old_size, replacement + count);
    }
}
