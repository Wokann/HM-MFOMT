#include "npc_schedule.hh"
#include <stl_binary_search.h>

template PathPointA const * std::__upper_bound<PathPointA const *, u32, NpcPathTimeCompare, ptrdiff_t>(
    PathPointA const * first, PathPointA const * last, u32 const & minute,
    NpcPathTimeCompare compare, ptrdiff_t *);
