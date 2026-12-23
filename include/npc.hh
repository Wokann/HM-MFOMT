#ifndef NPC_HH
#define NPC_HH

#include "prelude.h"

#include "actor.hh"

struct GameStateSaveImage;

enum {
    NPC_ANIMATION_NONE = 0xFFFF,
    NPC_MAX_DAYS_SINCE_CONTACT = 31,
    NPC_MISSED_CONTACT_DECAY_PERCENT = 10,
};

struct ScheduleInfo;

struct Npc
{
    Npc(ActorLocation const & location);

    ActorLocation GetLocation() const;
    // Native callers consume a full-width result; storage remains eight bits.
    u32 GetFriendship() const;
    u32 GetDaysSinceLastContact() const;
    bool HasBeenGiftedToday() const;
    bool HasBeenSpokenToToday() const;
    bool HasBeenSpokenToJustNow() const;
    bool HasBeenMet() const;
    void SetLocation(ActorLocation const & location);
    void AddFriendship(int amount);
    void SubtractFriendship(int amount);
    void SetFriendship(int amount);
    void SetSpokenTo();
    void SetGifted();
    void SetChangedLocation();
    void DayUpdate(u32 decay_roll);
    void InitializeSchedule(ScheduleInfo const & info, GameStateSaveImage const * context);

    /* +00 */ ActorLocation location;
    /* +08 */ u32 friendship : 8;
    /* +09 */ u32 days_since_last_contact : 5;
    /* +09 */ bool spoken_today : 1;
    /* +09 */ bool spoken_just_now : 1;
    /* +09 */ bool gifted_today : 1;
    /* +0A */ bool met : 1;
    /* +0A */ u32 : 0;
    /* +0C */ u32 schedule_index : 5;
    /* +0C */ u32 schedule_entry_index : 5;
    /* +0D */ u32 path_point_index : 5;
    /* +0D */ u32 path_wait_frames : 10;
    /* +10 */ u16 event_script_override;
    /* +12 */ u16 anim_id;
};

#endif // NPC_HH
