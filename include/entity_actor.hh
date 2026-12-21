#ifndef ENTITY_ACTOR_HH
#define ENTITY_ACTOR_HH

#include "prelude.h"

#include "entity.hh"
#include "actor_movement.hh"

struct ActorLocation;

struct ActorAxisMotion
{
    u32 speed_q16;
    i16 target_pixel;
    u8 axis;
};

struct AActorEntity : AEntity
{
    AActorEntity(GameObjectBase * game_object, ActorLocation const & location, u32 priority, u32 anim_id);
    virtual ~AActorEntity();
    virtual Box GetBox() const;
    virtual void Update(EntityUpdateContext const & context);
    virtual void UpdateWhileSuspended(EntityUpdateContext const & context);

    /* vt+34 */ virtual u32 vfunc_34();
    /* vt+38 */ virtual void SetEventScript(i32 script_id);

    u32 x_speed_q16;
    i32 y_speed_q16;
    u8 facing;
    u8 obj_priority;
    u16 anim_id;
    u16 animation_countdown;
    u16 animation_reload;
    ActorAxisMotion motion;
};

struct EntitySpriteEffectOffset
{
    i16 x;
    i16 y;
};

extern "C" EntitySpriteEffectOffset const gEntitySpriteEffectOffsets[][4];

#endif // ENTITY_ACTOR_HH
