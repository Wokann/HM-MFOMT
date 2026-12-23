#ifndef GAME_SCENE_RECORDS_HH
#define GAME_SCENE_RECORDS_HH

#include "actor.hh"

// The four reusable records back entity slots 70-73, not particular NPCs.
// Actors write their location and animation back here when destroyed; the
// independently stored event-script halfword is read by their script hook.
struct GameSceneControllerActorRecord {
    GameSceneControllerActorRecord();

    ActorLocation location;
    u16 animation;
    u16 event_script;
};

// Six event-local icon slots, in map-local pixels rather than screen pixels.
// Native creation stores layer & 3 and a u16 icon ID; neither entry checks slots.
// Construction initializes only state and location, preserving all other bits.
enum EventIconState {
    EVENT_ICON_INACTIVE = 0,
    EVENT_ICON_ACTIVE = 1,
};

struct GameSceneEventIconRecord {
    u32 State() const { return state; }
    GameSceneEventIconRecord();

    u8 state : 2;
    u8 priority : 2;
    u8 : 4;
    Location location;
    u16 icon_id;
};


#endif // GAME_SCENE_RECORDS_HH
