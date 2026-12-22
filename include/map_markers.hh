#ifndef MAP_MARKERS_HH
#define MAP_MARKERS_HH

#include "resource_handle.hh"
#include "utility/container_algorithms.hh"
#include <stdlib.h>

// Marker coordinates are map pixels. Each entry carries its own borrowed
// resource handle, while the list owns the 28-byte entry allocation.
struct MapMarker
{
    MapMarker(i32 x, i32 y, IndexedResourceHandle const & resource)
        : x(x), y(y), resource(resource) {}

    i32 x;
    i32 y;
    IndexedResourceHandle resource;
};

struct MapMarkers
{
    struct Allocator {
        Allocator() {}
        Allocator(Allocator const &) {}
    };
    struct Allocation {
        Allocator allocator;
        MapMarker * end;

        Allocation() : end(nullptr) {}
        Allocation(Allocator const & value) : allocator(value), end(nullptr) {}
    };

    MapMarkers() : first(nullptr), last(nullptr) {}
    explicit MapMarkers(Allocator const & value)
        : first(nullptr), last(nullptr), allocation(value) {}

    ~MapMarkers()
    {
        destroy_ptrs(first, last);
        if (first != nullptr)
            free(first);
    }

    template<bool reload_end>
    inline void PushBack(MapMarker const & marker);

    MapMarker * first;
    MapMarker * last;
    Allocation allocation;

private:
    inline void Grow(MapMarker * old_end, u32 count, MapMarker const & marker);
};

#endif // MAP_MARKERS_HH
