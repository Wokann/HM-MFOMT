#ifndef MAP_MARKER_INSERTION_HH
#define MAP_MARKER_INSERTION_HH

#include "map_markers.hh"
#include "allocation_failure.hh"
#include <algorithm>
// Keep <memory> out of the map lifetime units: agbcp emits its bad_alloc string.
#include <memory>

// Passing capacity keeps the farm map row cursors in their original registers.
template<class T>
static inline void FreeMapMarkerStorage(T * first, size_t capacity)
{
    if (first != nullptr)
        free(first);
}

inline void MapMarkers::Grow(MapMarker * old_end, u32 count, MapMarker const & marker)
{
    u32 old_size = old_end - first;
    u32 new_size = old_size + std::max(old_size, count);
    MapMarker * replacement = AllocateArrayStorage<MapMarker>(new_size);
    MapMarker * end = replacement;
    end = uninitialized_copy_ptrs(first, old_end, end);
    if (count == 1) {
        std::construct(end, marker);
        ++end;
    } else {
        end = std::uninitialized_fill_n(end, count, marker);
    }
    MapMarker * old_first = first;
    std::destroy(old_first, last);
    FreeMapMarkerStorage(first, allocation.end - first);
    SetArrayStorage(*this, replacement, end, replacement + new_size);
}

template<bool reload_end>
inline void MapMarkers::PushBack(MapMarker const & marker)
{
    if (last != allocation.end) {
        std::construct(last, marker);
        ++last;
    } else {
        // Indoor marker rows need a fresh end pointer after the capacity check.
        MapMarker * end = reload_end
            ? static_cast<volatile MapMarkers &>(*this).last : last;
        Grow(end, 1, marker);
    }
}

#endif // MAP_MARKER_INSERTION_HH
