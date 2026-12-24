#ifndef GAME_SCENE_CONTROLLER_HH
#define GAME_SCENE_CONTROLLER_HH

#include "constants/event_icons.h"
#include "constants/maps.h"
#include "prelude.h"
#include "game_state_owner.hh"
#include "calendar_types.hh"
#include "scene.hh"
#include "script_engine.hh"
#include "entity_actor.hh"
#include "game_scene_records.hh"
#include "game_scene_script_queue.hh"


// The native clock slot has four-byte storage, unlike the packed GameTime.
// Construction preserves its unknown bits; saving copies only the low halfword.
union GameScenePreservedClock {
    struct Fields {
        u16 clock_hour : 5;
        u16 clock_minute : 6;
        u16 : 5;
    } fields;
    u16 encoded;
    GameScenePreservedClock()
    {
        fields.clock_hour = 6;
        fields.clock_minute = 0;
    }
    unsigned int GetHour() const
    {
        return (static_cast<u32>(encoded) << (32 - 5)) >> (32 - 5);
    }
};

// This native overnight record saves the map and clock, not coordinates.
struct GameScenePreservedPlayerLocation {
    u8 active;
    i32 map;
    GameScenePreservedClock time;

    GameScenePreservedPlayerLocation()
        : active(0), map(MAP_FARMHOUSE) {}
};

// Startup controller, distinct from the eight-byte GameScene wrapper. Both
// constructors, Run and destruction are recovered. The first word is AScene's
// actual inherited vptr, not manually written payload.
#pragma interface "game_scene_controller.hh"
struct GameSceneScriptController : AScene {
    GameSceneScriptController(GameStateSaveImageOwner save);
    GameSceneScriptController(char const * farm_name, char const * player_name,
        GameDate birthday, char const * dog_name);
    virtual ~GameSceneScriptController();
    virtual SceneTransitionOwner Run();

    GameStateSaveImageOwner save;
    ScriptEngine script_engine;
    u8 is_new_game;
    u32 cooking_festival_player_food_id;
    GameScenePreservedPlayerLocation preserved_player_location;
    GameSceneScriptQueues queues;
    GameSceneEventIconRecord event_icon_records[EVENT_ICON_SLOT_COUNT];
    GameSceneControllerActorRecord actor_records[4];
};


EXTERN_C

extern GameSceneScriptController * gCurrentGameSceneScriptController;

GameSceneControllerActorRecord * GetSceneActorRecords(void);
GameSceneEventIconRecord * GetSceneEventIconRecords(void);
GameSceneScriptQueue<2> * GetHighPrioritySceneScriptQueue(void);
GameScenePreservedPlayerLocation * GetScenePreservedPlayerLocation(void);
u32 * GetCookingFestivalPlayerFoodIdAddress(void);
u32 GetSceneControllerConstant25(void);
ScriptEngine * GetSceneScriptEngine(void);

EXTERN_C_END


#endif // GAME_SCENE_CONTROLLER_HH
