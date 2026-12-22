#ifndef ENTITY_ACTOR_HH
#define ENTITY_ACTOR_HH

#include "prelude.h"

#include "entity.hh"
#include "actor_movement.hh"

struct ActorLocation;

// One axis command at a time. Only speed is initialized by the native constructor.
struct ActorAxisMotion
{
    ActorAxisMotion();

    u32 speed_q16;
    i16 target_pixel;
    u8 axis; // Zero selects X; every nonzero value selects Y.
};


struct AActorEntity : public AEntity
{
    AActorEntity(GameObjectBase * game_object, ActorLocation const & location, u32 priority, u32 anim_id);
    virtual ~AActorEntity() {}

    virtual Box GetBox() const;
    // Tick the countdown, then update the owned visual controller.
    virtual void Update(EntityUpdateContext const & context);
    virtual void UpdateWhileSuspended(EntityUpdateContext const & context);

    /* vt+34 */ virtual u32 vfunc_34();
    /* vt+38 */ virtual void SetEventScript(i32 script_id);

    void SetLocation(ActorLocation const & location);
    void SetAnimFacing(u32 facing);
    void SetAnim(u32 anim);
    void SetObjPriority(u32 priority);

    /* +18 */ u32 x_speed_q16;
    /* +1C */ u32 y_speed_q16;
    /* +20 */ u8 facing;
    /* +21 */ u8 obj_priority; // Low two bits select the default OBJ priority.
    /* +22 */ u16 anim_id;
    /* +24 */ u16 animation_countdown; // Remaining animation-entry metric sum.
    /* +26 */ u16 animation_reload; // Reload value, truncated to the native halfword.
    /* +28 */ ActorAxisMotion motion;
};

struct EntitySpriteEffectOffset
{
    i16 x;
    i16 y;
};

extern "C" EntitySpriteEffectOffset const gEntitySpriteEffectOffsets[][4];

EXTERN_C

// Native movement commands replace the previous command on their axis.
void StartActorXMotion(AActorEntity & self, u32 target, i32 speed_q16);
void StartActorYMotion(AActorEntity & self, u32 target, i32 speed_q16);
// The command is complete exactly when its speed is zero.
bool IsActorAxisMotionComplete(AActorEntity & self);
void StartActorSpriteEffect(AActorEntity & self, u32 effect, bool persistent);
void StopActorSpriteEffect(AActorEntity & self);
void SetActorAuxRenderProfile(AActorEntity & self, u32 profile);
EXTERN_C_END

inline void AActorEntity::SetObjPriority(u32 priority) { obj_priority = priority; }

#endif // ENTITY_ACTOR_HH
