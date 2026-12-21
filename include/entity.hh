#ifndef ENTITY_HH
#define ENTITY_HH

#include "types.h"

struct GameObjectBase;
struct Location;
struct Box;
struct EntityUpdateContext;
struct EntityDrawContext;
struct EntityVisualController;

struct AEntity
{
    AEntity(GameObjectBase * game_object, Location const & location);

    /* vt+08 */ virtual ~AEntity();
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

    GameObjectBase * game_object;
    u16 location_map;
    bool normal_update_suspended;
    i32 x_q16;
    i32 y_q16;
    EntityVisualController * visual_controller;
};

#endif // ENTITY_HH
