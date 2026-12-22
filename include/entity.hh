#ifndef ENTITY_HH
#define ENTITY_HH

#include "constants/maps.h"
#include "prelude.h"

#include "actor.hh" // TODO: move Location
#include "smart_ptr.hh"
#include "unknown_types.hh"

struct GameObjectBase;
struct Location;
// The scene supplies the input object; the world adds a zero-or-one minute tick.
// Native world/entity callers copy this pointer word and read the flag at +4.
struct HardwareInputState;
struct EntityUpdateContext {
    HardwareInputState * input;
    bool minute_advanced;

    EntityUpdateContext(HardwareInputState * state, bool advanced)
        : input(state), minute_advanced(advanced) {}
};

struct EntityDrawContext;
struct AEntity;

#include "entity_visual_controller.hh"

struct AEntity
{
    AEntity(GameObjectBase * game_object, Location const & location);

    /* vt+08 */ virtual ~AEntity() {}
    /* vt+0C */ virtual Box GetBox() const;
    /* vt+10 */ virtual void vfunc_10();
    /* vt+14 */ virtual void vfunc_14();
    /* vt+18 */ virtual void Update(EntityUpdateContext const & context);
    /* vt+1C */ virtual void Draw(EntityDrawContext const & context);
    /* vt+20 */ virtual void SuspendNormalUpdates();
    /* vt+24 */ virtual void ResumeNormalUpdates();
    /* vt+28 */ virtual bool IsNormalUpdateSuspended() const;
    /* vt+2C */ virtual void UpdateWhileSuspended(EntityUpdateContext const & context);
    /* vt+30 */ virtual EntityVisualController * CreateVisualController() = 0;

    void SetLocation(u32 map, i32 x, i32 y);
    Location GetLocation() const;
    void SetMap(u32 map);

    i32 GetQ16X() const { return x_q16; }
    void SetQ16X(i32 x_q16) { this->x_q16 = x_q16; }
    i32 GetQ16Y() const { return y_q16; }
    void SetQ16Y(i32 y_q16) { this->y_q16 = y_q16; }
    void SetLocation(Location const & location) { SetLocation(location.map, location.x, location.y); }
    u32 GetMap() const { return location_map; }
    void PutOutOfTown() { SetMap(MAP_NONE); }
    GameObjectBase * GetGameObject() const { return game_object; }

    /* +00 */ GameObjectBase * game_object;
    /* +04 */ u16 location_map;
    /* +06 */ bool normal_update_suspended;
    /* +08 */ i32 x_q16;
    /* +0C */ i32 y_q16;
    /* +10 */ SmartPtr<EntityVisualController> unk_10;
    /* +14 */ // vtable
};

#endif // ENTITY_HH
