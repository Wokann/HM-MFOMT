#ifndef EVENT_STATE_HH
#define EVENT_STATE_HH

#include "prelude.h"

#include <string.h>

// Registration holds at most three variable IDs. Only [values, values +
// count) is live; the final two bytes are the list's natural alignment padding.
// Copying neither clears inactive entries nor copies that padding.
struct GameEventVariableList {
    GameEventVariableList() : count(0) {}
    GameEventVariableList(GameEventVariableList const & other) : count(0)
    {
        u32 const copied_count = other.count;
        if (copied_count != 0)
            memmove(values, other.values, copied_count * sizeof(values[0]));
        count = copied_count;
    }

    u32 count;
    u16 values[3];
};


// Saved at +0x2164.
struct GameEventState {
    GameEventState();
    GameEventState(GameEventState const & other);
    bool HasRegisteredEvents() const;
    void RegisterEventVariable(u16 value);
    void RemoveEventVariable(u16 value);
    bool IsActiveRomanceEvent(u16 value) const;
    void SetActiveRomanceEvent(u16 value);
    void ClearActiveRomanceEvent(u16 event_id);

    // Three deduplicated event VARIABLE IDs; these are not script IDs.
    GameEventVariableList registered_variables;
    // Separate from the three-entry registration list; FFFF means none.
    u16 active_romance_event;
    u8 unk_0E[0xA0 - 0x0E];
};

#endif // EVENT_STATE_HH
