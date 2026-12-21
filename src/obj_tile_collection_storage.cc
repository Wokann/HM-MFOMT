#include "obj_tile_collection_storage.hh"

#include "utility/container_algorithms.hh"
#include <memory>
#include <stdlib.h>

void ObjTileCollectionGroup::Reserve(u32 count)
{
    if (static_cast<u32>(allocation.end - first) < count) {
        u32 old_size = last - first;
        ObjTileCollectionEntry * replacement;
        if (first != 0) {
            // The allocation retry handler can run before the old range is copied.
            ObjTileCollectionEntry * old_first = first;
            ObjTileCollectionEntry * old_last = last;
            ObjTileCollectionEntry * result = Allocate(count);
            uninitialized_copy_ptrs(old_first, old_last, result);
            replacement = result;
            std::destroy(first, last);
            if (first != 0)
                free(first);
        } else {
            replacement = Allocate(count);
        }
        SetArrayStorage(*this, replacement, replacement + old_size, replacement + count);
    }
}
