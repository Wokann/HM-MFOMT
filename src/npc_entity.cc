
#include "constants/animations.h"
#include "constants/entities.h"
#include "constants/events.h"
#include "constants/family.h"
#include "constants/maps.h"
#include "npc_entity.hh"
extern "C" void RefreshChildNpcAnimations(ChildNpcActor & actor);

#include "npc.hh"
#include "game_state_types.hh"
#include "npc_schedule.hh"
#include "npc_schedule_rick.hh"
#include "npc_schedule_popuri.hh"
#include "npc_schedule_lillia.hh"
#include "npc_schedule_child.hh"
#include "npc_schedule_cliff.hh"
#include "npc_schedule_zack.hh"
#include "npc_schedule_doctor.hh"
#include "npc_schedule_ellen.hh"
#include "npc_schedule_jeff.hh"
#include "npc_schedule_karen.hh"
#include "npc_schedule_sasha.hh"
#include "npc_schedule_doug.hh"
#include "npc_schedule_ann.hh"
#include "npc_schedule_lou.hh"
#include "npc_schedule_basil.hh"
#include "npc_schedule_mary.hh"
#include "npc_schedule_anna.hh"
#include "npc_schedule_won.hh"
#include "npc_schedule_thomas.hh"
#include "npc_schedule_elli.hh"
#include "npc_schedule_stu.hh"
#include "npc_schedule_duke.hh"
#include "npc_schedule_manna.hh"
#include "npc_schedule_van.hh"
#include "npc_schedule_harris.hh"
#include "npc_schedule_carter.hh"
#include "npc_schedule_kai.hh"
#include "npc_schedule_gray.hh"
#include "npc_schedule_saibara.hh"
#include "npc_schedule_gotz.hh"
#include "npc_schedule_may.hh"
#include "npc_schedule_barley.hh"
#include <algorithm>

// The shared search instance is defined in npc_schedule_search.cc.
extern template ScheduleEntry const * std::__upper_bound<
    ScheduleEntry const *, u32, NpcScheduleTimeCompare, ptrdiff_t>(
    ScheduleEntry const *, ScheduleEntry const *, u32 const &,
    NpcScheduleTimeCompare, ptrdiff_t *);

#include "mfomt_scripts.h"

#include FOMT_TEXT_INCLUDE(npc_entity.cc)

EC bool IsChildScheduleOutsideFarmhouse(GameStateSaveImage const * context, GameTime const & time)
{
    ScheduleInfo const & info = gChildScheduleData.descriptor;
    Schedule const * schedule = info.schedules[info.select_schedule(context)];
    if (schedule != nullptr) {
        i32 hour = time.clock_hour - 6;
        if (hour < 0)
            hour += 24;
        u32 minute = hour * 60 + time.clock_minute;
        ScheduleEntry const * first = schedule->time_entries;
        u32 index = std::__upper_bound(first, first + schedule->num_time_entries,
            minute, NpcScheduleTimeCompare(), static_cast<ptrdiff_t *>(0)) - first - 1;
        if (index < schedule->num_time_entries) {
            PathInfo const * path = schedule->time_entries[index].path;
            if (path != nullptr)
                return path->location_start != MAP_FARMHOUSE;
        }
    }
    return false;
}

ANpcEntity::ANpcEntity(GameObject * game_object, Npc * npc, GameStateSaveImage const * context, ScheduleInfo const * schedule,
    u32 idle_animation, u32 walking_animation, u32 default_script)
    : AActorEntity(game_object, npc->GetLocation(), 2, npc->anim_id == NO_ANIM ? idle_animation : npc->anim_id),
      npc(npc),
      schedule_context(context),
      schedule_info(schedule),
      schedule_index(npc->schedule_index),
      schedule_entry_index(npc->schedule_entry_index),
      path_point_index(npc->path_point_index),
      movement_pause_frames(0),
      path_wait_frames(npc->path_wait_frames),
      default_script(default_script),
      unk_44(idle_animation),
      unk_46(walking_animation)
{
    if (this->npc->anim_id == NO_ANIM)
    {
        ANpcEntity::UpdateSchedule(true);
    }
    else
    {
        normal_update_suspended = true;
        u32 const next_animation = npc->anim_id;
        if (anim_id != next_animation)
            SetAnim(next_animation);
    }
}

ANpcEntity::~ANpcEntity()
{
    npc->SetLocation(GetLocation());

    if (normal_update_suspended)
    {
        npc->anim_id = GetAnim();
    }
    else
    {
        npc->anim_id = NO_ANIM;
    }

    if (schedule_info != nullptr)
    {
        npc->schedule_index = schedule_index;
        npc->schedule_entry_index = schedule_entry_index;
        npc->path_point_index = path_point_index;
        npc->path_wait_frames = path_wait_frames;
    }
}

void ANpcEntity::vfunc_14()
{
    AActorEntity::vfunc_14();
    npc->SetChangedLocation();
}

void ANpcEntity::ResumeNormalUpdates()
{
    normal_update_suspended = false;
    UpdateSchedule(1);
}

void ANpcEntity::Update(EntityUpdateContext const & context)
{
    AdvanceNpcPath(*this);

    if (animation_countdown != 0)
        animation_countdown--;
    else
        animation_countdown = animation_reload;

    if (unk_10.Get() != nullptr)
        unk_10->Update();
}

u32 ANpcEntity::vfunc_34()
{
    if (npc->unk_10 == 0)
        return default_script;

    return npc->unk_10;
}

void ANpcEntity::SetEventScript(i32 script_id)
{
    npc->unk_10 = script_id;
}

extern template PathPointA const * std::__upper_bound<
    PathPointA const *, u32, NpcPathTimeCompare, ptrdiff_t>(
    PathPointA const *, PathPointA const *, u32 const &,
    NpcPathTimeCompare, ptrdiff_t *);

void ANpcEntity::UpdateSchedule(i32 refresh_kind)
{
    u32 relative_minute;
    Schedule const * schedule;
    ScheduleEntry const * entry;
    PathInfo const * path;
    i32 moving;
    u32 point_count;
    void const * points;
    i32 x, y;
    u32 direction;
    u32 minute;
    PathPointA const * time_point;
    PathPointA const * first_time_point;
    u32 previous_minute;
    i32 distance;
    i32 horizontal;
    PathPointA const * previous_time_point;
    u8 * active_schedule;
    u8 * current_facing;
    u8 * active_entry;
    u8 * active_point;

    if (refresh_kind <= 0)
        return;
    {
        ScheduleInfo const * info = schedule_info;
        active_schedule = &schedule_index;
        active_entry = &schedule_entry_index;
        if (!info)
            goto clear_schedule;
    }
    if (refresh_kind > 2)
        schedule_index = schedule_info->select_schedule(schedule_context);
    schedule = schedule_info->schedules[*active_schedule];
    if (!schedule)
        goto clear_schedule;

    {
        GameTime const & clock = GetGameWorld(*this)->GetClock()->calendar.time;
        i32 hour = clock.clock_hour - 6;
        if (hour < 0)
            hour += 24;
        minute = hour * 60 + clock.clock_minute;
    }
    if (refresh_kind > 2) {
        u32 search_minute = minute;
        {
            ScheduleEntry const * first = schedule->time_entries;
            *active_entry = std::__upper_bound(first, first + schedule->num_time_entries,
                search_minute, NpcScheduleTimeCompare(), static_cast<ptrdiff_t *>(0)) - first - 1;
        }
        path_point_index = 0;
    }
    if (*active_entry >= schedule->num_time_entries)
        goto clear_schedule;
    entry = schedule->time_entries + *active_entry;
    path = entry->path;
    if (!path)
        goto clear_schedule;

    moving = 0;
    points = path->points;
    time_point = static_cast<PathPointA const *>(points);
    if (!time_point)
        goto stationary;
    point_count = path->num_points;
    if (!point_count)
        goto stationary;
    {
        u8 * index = &path_point_index;
        u32 current_index = *index;
        active_point = index;
        if (current_index >= point_count)
            goto clear_schedule;
    }
    x = path->x_start;
    y = path->y_start;
    direction = path->facing_start;
    if (!path->uses_speed_points) {
        i32 frames_per_minute = 25;
        first_time_point = time_point;
        {
            u32 elapsed;
            u32 start_minute = entry->time;
            elapsed = 0;
            if (minute >= start_minute)
                elapsed = minute - start_minute;
            relative_minute = elapsed;
        }
        if (refresh_kind > 2) {
            *active_point = std::__upper_bound(time_point, time_point + path->num_points,
                relative_minute, NpcPathTimeCompare(), static_cast<ptrdiff_t *>(0)) - time_point;
            if (*active_point >= path->num_points)
                *active_point = path->num_points - 1;
        }
        {
            u32 index = *active_point;
            time_point = first_time_point + index;
            previous_time_point = first_time_point;
        }
        previous_minute = 0;
        current_facing = &facing;
        while (previous_time_point != time_point) {
            i32 target;
            previous_minute = previous_time_point->instant;
            target = previous_time_point->coord;
            if (!previous_time_point->is_y_coord) {
                if (x != target) {
                    direction = FACING_RIGHT;
                    if (x > target)
                        direction = FACING_LEFT;
                    x = target;
                }
            } else if (y != target) {
                direction = FACING_DOWN;
                if (y > target)
                    direction = FACING_UP;
                y = target;
            }
            ++previous_time_point;
        }
        {
            u32 use_x = 0;
            if (!time_point->is_y_coord)
                use_x = 1;
            horizontal = use_x;
        }
        {
            i32 offset = time_point->coord - y;
            if (horizontal)
                offset = time_point->coord - x;
            distance = offset;
        }
        if (distance) {
            i32 velocity;
            i32 duration;
            // Keep the original stack layout when converting travel minutes to frames.
            do {
                duration = (time_point->instant - previous_minute) * frames_per_minute;
            } while (0);
            if (!movement_pause_frames)
                velocity = (distance * 0x10000) / duration;
            else
                velocity = 0;
            if (horizontal) {
                direction = FACING_RIGHT;
                if (distance < 0)
                    direction = FACING_LEFT;
                x_speed_q16 = velocity;
                velocity = 0;
            } else {
                direction = static_cast<u32>(distance) >> 31;
                x_speed_q16 = 0;
            }
            y_speed_q16 = velocity;
            moving = 0;
            if (!movement_pause_frames)
                moving = 1;
        } else {
            x_speed_q16 = distance;
            y_speed_q16 = distance;
        }

        if (refresh_kind > 2) {
            path_wait_frames = 0;
            if (horizontal) {
                if (relative_minute < time_point->instant) {
                    i32 velocity = x_speed_q16;
                    x += static_cast<i32>((relative_minute - previous_minute) * frames_per_minute * velocity) >> 16;
                } else {
                    x = time_point->coord;
                }
            } else {
                if (relative_minute < time_point->instant) {
                    i32 velocity = y_speed_q16;
                    y += static_cast<i32>((relative_minute - previous_minute) * frames_per_minute * velocity) >> 16;
                } else {
                    y = time_point->coord;
                }
            }
        } else if (refresh_kind > 1) {
            path_wait_frames = (relative_minute - previous_minute) * frames_per_minute;
        }
    } else {
        u16 * wait;
        i32 offset;
        PathPointB const * speed_point = static_cast<PathPointB const *>(points) + *active_point;
        PathPointB const * previous_speed_point = static_cast<PathPointB const *>(points);
        wait = &path_wait_frames;
        current_facing = &facing;
        while (previous_speed_point != speed_point) {
            i32 target = previous_speed_point->coord;
            if (!previous_speed_point->is_y_coord) {
                if (x != target)
                    x = target;
            } else if (y != target) {
                y = target;
            }
            // Keep the original read of the wait field while replaying a past point.
            u16 const previous_wait = static_cast<PathPointB const volatile *>(previous_speed_point)->wait_frames;
            (void)previous_wait;
            ++previous_speed_point;
        }
        if (refresh_kind > 1)
            *wait = 0;
        bool target_on_x = false;
        if (!speed_point->is_y_coord)
            target_on_x = true;

        // Copy the axis before computing the offset to preserve the original register transfer.
        bool const horizontal = target_on_x;
        offset = speed_point->coord - (target_on_x ? x : y);
        if (*wait == 0 && offset != 0) {
            i32 speed;
            if (!movement_pause_frames)
                speed = 0x8000;
            else
                speed = 0;
            if (speed_point->speed)
                speed *= speed_point->speed;
            if (horizontal) {
                if (offset < 0) {
                    direction = FACING_LEFT;
                    x_speed_q16 = -speed;
                } else {
                    direction = FACING_RIGHT;
                    x_speed_q16 = speed;
                }
                y_speed_q16 = 0;
            } else {
                if (offset < 0) {
                    direction = FACING_UP;
                    y_speed_q16 = -speed;
                } else {
                    direction = FACING_DOWN;
                    y_speed_q16 = speed;
                }
                x_speed_q16 = 0;
            }
            moving = 0;
            if (!movement_pause_frames)
                moving = 1;
        } else {
            if (horizontal)
                x = speed_point->coord;
            else
                y = speed_point->coord;
            x_speed_q16 = 0;
            y_speed_q16 = 0;
            direction = speed_point->facing;
        }
    }

    if (refresh_kind > 1)
        AEntity::SetLocation(path->location_start, x, y);
    if (*current_facing != direction)
        SetAnimFacing(direction);
    goto update_actor;

stationary:
    if (refresh_kind > 1)
        AEntity::SetLocation(path->location_start, path->x_start, path->y_start);
    {
        u32 stationary_facing = path->facing_start;
        if (facing != stationary_facing)
            SetAnimFacing(stationary_facing);
    }
    x_speed_q16 = 0;
    y_speed_q16 = 0;

update_actor:
    if (refresh_kind > 1) {
        Npc * saved_npc = npc;
        ActorLocation const & location = GetLocation();
        saved_npc->SetLocation(location);
    }
    {
        u16 * animation;
        if (!moving || IsNormalUpdateSuspended())
            animation = &unk_44;
        else
            animation = &unk_46;
        {
            u32 next_animation = *animation;
            if (anim_id != next_animation)
                SetAnim(next_animation);
        }
    }
    return;

clear_schedule:
    if (refresh_kind > 1) {
        PutOutOfTown();
        Npc * saved_npc = npc;
        ActorLocation const & location = GetLocation();
        saved_npc->SetLocation(location);
    }
    if (facing)
        SetAnimFacing(FACING_DOWN);
    x_speed_q16 = 0;
    y_speed_q16 = 0;
    {
        u32 idle_animation = unk_44;
        if (anim_id != idle_animation)
            SetAnim(idle_animation);
    }
    *active_schedule = 0;
    *active_entry = 0;
    path_point_index = 0;
    path_wait_frames = 0;
}

static inline i32 NpcPathOverlapMask(Box const & first, Box const & second)
{
    return (first.x1 - second.x2) & (second.x1 - first.x2)
        & (first.y1 - second.y2) & (second.y1 - first.y2);
}

extern "C" void AdvanceNpcPath(ANpcEntity & self)
{
    GameObject * world = GetGameWorld(self);
    if (!self.schedule_info)
        return;

    Schedule const * schedule = self.schedule_info->schedules[self.schedule_index];
    if (!schedule || self.schedule_entry_index >= schedule->num_time_entries)
        return;

    ScheduleEntry const * entry = schedule->time_entries + self.schedule_entry_index;
    PathInfo const * path = entry->path;
    if (!path)
        return;

    GameTime const & clock = world->GetClock()->calendar.time;
    i32 hour = clock.clock_hour - 6;
    if (hour < 0)
        hour += 24;
    u32 minute = hour * 60 + clock.clock_minute;
    i32 refresh_kind = 0;

    void const * const points = path->points;
    u16 point_count;
    if (points && (point_count = path->num_points) != 0) {
        if (self.path_point_index >= point_count)
            return;

        if (!path->uses_speed_points) {
            PathPointA const * point = static_cast<PathPointA const *>(points) + self.path_point_index;
            i32 use_x = 0;
            if (!point->is_y_coord)
                use_x = 1;
            // Keep the collision axis live while selecting the two movement addresses.
            i32 horizontal = use_x;

            i32 x_position = self.x_q16;
            i32 y_position = self.y_q16;
            i32 x_speed = self.x_speed_q16;
            i32 y_speed = self.y_speed_q16;
            i32 * position;
            i32 * speed;
            if (use_x) {
                position = &x_position;
                speed = &x_speed;
            } else {
                position = &y_position;
                speed = &y_speed;
            }

            i32 old_pixel = *position >> 16;
            i32 next_position = *position + *speed;
            i32 next_pixel = next_position >> 16;
            i32 pixel_step = next_pixel - old_pixel;
            i32 stuck = 0;
            {
                i32 wait_frames = self.path_wait_frames;
                i32 wait_limit = 750;
                if (wait_frames >= wait_limit)
                    stuck = 1;
            }
            i32 can_move = 1;
            if (self.movement_pause_frames) {
                can_move = 0;
                if (stuck)
                    self.movement_pause_frames = 0;
                else
                    --self.movement_pause_frames;
                if (!self.movement_pause_frames)
                    refresh_kind = 1;
            }
            if (!stuck && pixel_step) {
                AEntity * player = world->GetEntity(ENTITY_PLAYER);
                if (player && player->GetMap() == self.GetMap()) {
                    Box const & bounds = self.GetBox();
                    Box const & player_bounds = player->GetBox();
                    i32 dx, dy;
                    if (horizontal) {
                        dx = pixel_step;
                        dy = 0;
                    } else {
                        dx = 0;
                        dy = pixel_step;
                    }
                    if (NpcPathOverlapMask(bounds, player_bounds) >= 0) {
                        if (NpcPathOverlapMask(bounds.Moved(dx, dy), player_bounds) < 0)
                            can_move = 0;
                    }
                }
            }
            if (can_move) {
                i32 target = point->coord;
                i32 target_before_old;
                if (old_pixel == target || next_pixel == target
                    || (target_before_old = (target < old_pixel),
                        (target < next_pixel && !target_before_old)
                            || (target >= next_pixel && target_before_old))) {
                    *position = target * 0x10000;
                    *speed = 0;
                    if (++self.path_point_index < path->num_points) {
                        refresh_kind = 1;
                    } else {
                        if (self.schedule_entry_index + 1 >= schedule->num_time_entries)
                            return;
                        self.path_point_index = 0;
                        ++self.schedule_entry_index;
                        refresh_kind = 2;
                    }
                } else {
                    *position = next_position;
                }
                self.x_q16 = x_position;
                self.y_q16 = y_position;
                self.x_speed_q16 = x_speed;
                self.y_speed_q16 = y_speed;
            } else {
                ++self.path_wait_frames;
            }
        } else {
            PathPointB const * point = static_cast<PathPointB const *>(points) + self.path_point_index;
            i32 use_x = 0;
            if (!point->is_y_coord)
                use_x = 1;
            // Keep the collision axis live while selecting the two movement addresses.
            i32 horizontal = use_x;

            bool const next_entry_due = (self.schedule_entry_index + 1 < schedule->num_time_entries
                && minute >= entry[1].time);
            if (next_entry_due && self.GetMap() != world->vfunc_14()) {
                self.path_point_index = 0;
                ++self.schedule_entry_index;
                refresh_kind = 2;
                // Advance the schedule immediately when the NPC is off the current map.
                goto refresh_schedule;
            }

            if (!self.path_wait_frames) {
                i32 x_position = self.x_q16;
                i32 y_position = self.y_q16;
                i32 x_speed = self.x_speed_q16;
                i32 y_speed = self.y_speed_q16;
                i32 * position;
                i32 * speed;
                if (horizontal) {
                    position = &x_position;
                    speed = &x_speed;
                } else {
                    position = &y_position;
                    speed = &y_speed;
                }

                i32 old_pixel = *position >> 16;
                i32 next_position = *position + *speed;
                i32 next_pixel = next_position >> 16;
                i32 pixel_step = next_pixel - old_pixel;
                i32 can_move = 1;
                if (self.movement_pause_frames) {
                    can_move = 0;
                    if (next_entry_due)
                        self.movement_pause_frames = 0;
                    else
                        --self.movement_pause_frames;
                    if (!self.movement_pause_frames)
                        refresh_kind = 1;
                }
                if (!next_entry_due && pixel_step) {
                    AEntity * player = world->GetEntity(ENTITY_PLAYER);
                    if (player && player->GetMap() == self.GetMap()) {
                        Box const & bounds = self.GetBox();
                        Box const & player_bounds = player->GetBox();
                        i32 dx, dy;
                        if (horizontal) {
                            dx = pixel_step;
                            dy = 0;
                        } else {
                            dx = 0;
                            dy = pixel_step;
                        }
                        if (NpcPathOverlapMask(bounds, player_bounds) >= 0) {
                            if (NpcPathOverlapMask(bounds.Moved(dx, dy), player_bounds) < 0)
                                can_move = 0;
                        }
                    }
                }
                if (can_move) {
                    i32 target = point->coord;
                    if (next_pixel == target || ((target - old_pixel) ^ (target - next_pixel)) < 0) {
                        *position = target * 0x10000;
                        *speed = 0;
                        if (next_entry_due || !point->wait_frames) {
                            if (++self.path_point_index >= path->num_points) {
                                self.path_point_index = 0;
                                if (next_entry_due)
                                    ++self.schedule_entry_index;
                                refresh_kind = 2;
                            } else {
                                refresh_kind = 1;
                            }
                        } else {
                            self.path_wait_frames = 1;
                            refresh_kind = 1;
                        }
                    } else {
                        *position = next_position;
                    }
                    self.x_q16 = x_position;
                    self.y_q16 = y_position;
                    self.x_speed_q16 = x_speed;
                    self.y_speed_q16 = y_speed;
                }
            } else if (next_entry_due || ++self.path_wait_frames > point->wait_frames) {
                self.path_wait_frames = 0;
                if (++self.path_point_index >= path->num_points) {
                    self.path_point_index = 0;
                    if (next_entry_due)
                        ++self.schedule_entry_index;
                    refresh_kind = 2;
                } else {
                    refresh_kind = 1;
                }
                // Reaching the end of a wait takes the same refresh path as an off-map advance.
                goto refresh_schedule;
            }
        }
    } else if (self.schedule_entry_index + 1 < schedule->num_time_entries && minute >= entry[1].time) {
        self.path_point_index = 0;
        ++self.schedule_entry_index;
        refresh_kind = 2;
    }

    if (refresh_kind <= 0)
        return;

refresh_schedule:
    self.UpdateSchedule(refresh_kind);
}

EC void SetNpcIdleAnimation(ANpcEntity & self, u32 animation)
{
    u32 old_animation = self.unk_44;
    if (animation != old_animation) {
        self.unk_44 = animation;
        if (!self.IsNormalUpdateSuspended() && self.anim_id == old_animation) {
            if (self.anim_id != animation)
                self.SetAnim(animation);
        }
    }
}

EC void SetNpcWalkingAnimation(ANpcEntity & self, u32 animation)
{
    u32 old_animation = self.unk_46;
    if (animation != old_animation) {
        self.unk_46 = animation;
        if (!self.IsNormalUpdateSuspended() && self.anim_id == old_animation) {
            if (self.anim_id != animation)
                self.SetAnim(animation);
        }
    }
}

EC bool IsNpcScheduleTransitionDue(ANpcEntity & self)
{
    if (!self.IsNormalUpdateSuspended()) {
        ScheduleInfo const * info = self.schedule_info;
        if (info != nullptr) {
            Schedule const * schedule = info->schedules[self.schedule_index];
            if (schedule != nullptr) {
                if (self.schedule_entry_index < schedule->num_time_entries) {
                    ScheduleEntry const * entry = &schedule->time_entries[self.schedule_entry_index];
                    PathInfo const * path = entry->path;
                    if (path != nullptr) {
                        GameTime const & time = GetGameWorld(self)->GetClock()->calendar.time;
                        i32 hour = time.clock_hour - 6;
                        if (hour < 0)
                            hour += 24;
                        u32 minute = hour * 60 + time.clock_minute;
                        if (path->points != nullptr && path->num_points != 0) {
                            if (self.path_point_index < path->num_points) {
                                if (!path->uses_speed_points) {
                                    bool result = false;
                                    i32 elapsed = self.path_wait_frames;
                                    i32 minimum_wait = 750;
                                    if (elapsed >= minimum_wait)
                                        result = true;
                                    return result;
                                }
                            } else {
                                return false;
                            }
                        }
                        bool result = false;
                        if (self.schedule_entry_index + 1 < schedule->num_time_entries
                            && minute >= entry[1].time)
                            result = true;
                        return result;
                    }
                }
            }
        }
    }
    return false;
}



EC void PauseNpcNearLocation(ANpcEntity & self, Location const & other)
{
    u32 map = self.location_map;
    if (map != other.map)
        return;
    i32 x = self.x_q16 >> 16;
    i32 dx = other.x - x;
    if (dx < 0)
        dx = -dx;
    if (dx > 151)
        return;
    i32 y = self.y_q16 >> 16;
    i32 dy = other.y - y;
    if (dy < 0)
        dy = -dy;
    if (dy > 111)
        return;
    if (!IsNpcScheduleTransitionDue(self) && !self.IsNormalUpdateSuspended()) {
        StartActorSpriteEffect(self, ENTITY_EMOTE_EXCLAMATION, false);
        self.movement_pause_frames = 120;
        self.UpdateSchedule(1);
    }
}

EC bool IsNpcInUpperFarmhouseStrip(ANpcEntity & self)
{
    bool result = false;
    if (self.location_map == MAP_FARMHOUSE && (self.y_q16 >> 16) <= 55)
        result = true;
    return result;
}

// Initializer copied to the stack when the infant chooses an idle animation.
extern ChildIdleAnimationChoice const gChildIdleAnimationChoices[] = {
    { 50, ANIMATION_CHILD_INFANT_SLEEPING },
    { 20, ANIMATION_CHILD_NEWBORN },
    { 20, ANIMATION_CHILD_INFANT_IDLE_2 },
    { 10, ANIMATION_CHILD_INFANT_IDLE_1 },
};
