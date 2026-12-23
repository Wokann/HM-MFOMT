#include "npc.hh"
#include "npc_schedule.hh"

Npc::Npc(ActorLocation const & a_location)
{
    location = a_location;
    friendship = 50;
    days_since_last_contact = 0;
    spoken_today = false;
    spoken_just_now = false;
    gifted_today = false;
    met = false;
    event_script_override = 0;
    anim_id = NPC_ANIMATION_NONE;
    schedule_index = 0;
    schedule_entry_index = 0;
    path_point_index = 0;
    path_wait_frames = 0;
}

ActorLocation Npc::GetLocation() const
{
    return location;
}

u32 Npc::GetFriendship() const
{
    return friendship;
}

u32 Npc::GetDaysSinceLastContact() const
{
    return days_since_last_contact;
}

bool Npc::HasBeenGiftedToday() const
{
    return gifted_today;
}

bool Npc::HasBeenSpokenToToday() const
{
    return spoken_today;
}

bool Npc::HasBeenSpokenToJustNow() const
{
    return spoken_just_now;
}

bool Npc::HasBeenMet() const
{
    return met;
}

void Npc::SetLocation(ActorLocation const & a_location)
{
    location = a_location;
}

void Npc::AddFriendship(int amount)
{
    u32 total = friendship + amount;

    if ((int)total < 0)
        total = 0;
    else if (total > 255)
        total = 255;

    friendship = total;
}

void Npc::SubtractFriendship(int amount)
{
    AddFriendship(-amount);
}

void Npc::SetFriendship(int amount)
{
    friendship = amount;
}

void Npc::SetSpokenTo()
{
    if (met)
    {
        spoken_today = true;
        spoken_just_now = true;
    }
    else
    {
        met = true;
    }

    days_since_last_contact = 0;
}

void Npc::SetGifted()
{
    gifted_today = true;
    days_since_last_contact = 0;
}

void Npc::SetChangedLocation()
{
    spoken_just_now = false;
}

void Npc::DayUpdate(u32 decay_roll)
{
    if (!spoken_today && !gifted_today)
    {
        if (days_since_last_contact < NPC_MAX_DAYS_SINCE_CONTACT)
        {
            days_since_last_contact++;
        }

        if (decay_roll < NPC_MISSED_CONTACT_DECAY_PERCENT)
        {
            SubtractFriendship(1);
        }
    }
    else
    {
        days_since_last_contact = 0;
    }

    if (spoken_today)
    {
        AddFriendship(1);
    }

    spoken_today = false;
    spoken_just_now = false;
    gifted_today = false;
}
