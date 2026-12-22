#ifndef NPC_SCHEDULE_HH
#define NPC_SCHEDULE_HH

#include "prelude.h"

// Sorted zero-based annual dates that select special NPC schedules.
extern u8 const gNpcFestivalScheduleDates[];


struct PathPointA
{
    u16 instant;
    i16 coord;
    bool is_y_coord : 1;
};

struct PathPointB
{
    // Native movement reads this map-space coordinate with LDRSH.
    i16 coord;
    u16 speed;
    u16 wait_frames;
    u16 facing : 2;
    bool is_y_coord : 1;
};

struct PathInfo
{
    void const * points;
    u16 num_points;
    i16 x_start;
    i16 y_start;
    u32 location_start : 10;
    u32 facing_start : 2;
    bool uses_speed_points : 1;
};

struct ScheduleEntry
{
    u16 time;
    PathInfo const * path;
};

struct Schedule
{
    u16 num_time_entries;
    ScheduleEntry const * time_entries;
};

struct GameStateSaveImage;

struct ScheduleInfo
{
    u32 (*select_schedule)(GameStateSaveImage const * save);
    u32 num_schedules;
    Schedule const * const * schedules;
};

// Comparators used by the native five-argument STL upper-bound instances.
struct NpcScheduleTimeCompare
{
    bool operator()(u32 minute, ScheduleEntry const & entry)
    {
        return minute < entry.time;
    }
};

struct NpcPathTimeCompare
{
    bool operator()(u32 minute, PathPointA const & point)
    {
        return minute < point.instant;
    }
};

// Target ABI layout used by both the existing individual records and the
// contiguous NPC schedule storage blocks. Path kind is the thirteenth flag bit.

struct GameCalendar;

// Calendar date used by daily NPC schedules. The day is one-based, and
// times before 06:00 still belong to the preceding game day.
struct GameDayDate
{
    explicit GameDayDate(GameCalendar const & calendar);
    u8 year;
    u8 season;
    u8 day;
    u8 weekday;
};

extern "C" u32 IsNpcScheduleDateListed(u32 season, u32 day);


#endif // NPC_SCHEDULE_HH
