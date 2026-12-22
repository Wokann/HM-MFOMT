#include "npc_schedule.hh"
#include <stl_binary_search.h>

template ScheduleEntry const * std::__upper_bound<ScheduleEntry const *, u32, NpcScheduleTimeCompare, ptrdiff_t>(
    ScheduleEntry const * first, ScheduleEntry const * last, u32 const & minute,
    NpcScheduleTimeCompare compare, ptrdiff_t *);
