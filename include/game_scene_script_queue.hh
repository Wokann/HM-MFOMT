#ifndef GAME_SCENE_SCRIPT_QUEUE_HH
#define GAME_SCENE_SCRIPT_QUEUE_HH

#include "prelude.h"
#include "utility/container_algorithms.hh"

enum GameSceneScriptPriority {
    SCRIPT_PRIORITY_HIGH,
    SCRIPT_PRIORITY_NORMAL,
    SCRIPT_PRIORITY_LOW,
};

// Each pending request is passed unchanged to LoadById(id, context).
struct GameSceneScriptRequest {
    GameSceneScriptRequest const & Assign(i32 script, i32 context)
    {
        script_id = script;
        context_value = context;
        return *this;
    }

    i32 script_id;
    i32 context_value;
};

template <u32 Capacity>
struct GameSceneScriptQueue {
    GameSceneScriptQueue() : count(0) {}

    ~GameSceneScriptQueue()
    {
        destroy_ptrs(Data(), End());
    }

    u32 count;
    // Native construction resets the count and leaves unused requests untouched.
    GameSceneScriptRequest storage[Capacity];

    GameSceneScriptRequest * Data()
    {
        return storage;
    }
    GameSceneScriptRequest * End()
    {
        return storage + count;
    }

    // Native insertion drops a full queue; it does not grow or overwrite it.
    inline void Push(GameSceneScriptRequest const & request);
};

// Member destruction visits the active ranges in reverse queue order.
struct GameSceneScriptQueues {
    ~GameSceneScriptQueues();

    GameSceneScriptQueue<2> high_priority;
    GameSceneScriptQueue<40> normal_priority;
    GameSceneScriptQueue<1> low_priority;
};

#endif // GAME_SCENE_SCRIPT_QUEUE_HH
