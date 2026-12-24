#ifndef WORLD_AMBIENT_SPRITES_HH
#define WORLD_AMBIENT_SPRITES_HH

#include "constants/animations.h"
#include "constants/entities.h"
#include "constants/songs.h"
#include "prelude.h"
#include "entity.hh"
#include "scene_sprite_indexed.hh"
#include "scene_sprite_group.hh"
#include "smart_ptr.hh"
#include "world_ambient_types.hh"
#include "random.hh"
#include "actor_movement.hh"
#include <stdlib.h>
#include "world_ambient_entity_factory.hh"
#include "world_ambient_animation.hh"

#pragma interface "world_ambient_sprites.hh"

struct GameObject;


struct WorldSpriteDrawBuffer;
struct HardwareDmaQueue;

struct WorldAmbientSpriteController : EntityVisualController {
    typedef WorldAmbientSpriteOwners::Owner SpriteOwner;

    inline WorldAmbientSpriteController(WorldAmbientEntity * owner);
    inline WorldAmbientSpriteController(WorldAmbientEntity * owner, WorldAmbientSavedRecords & saved);
    virtual ~WorldAmbientSpriteController();
    virtual void Update();
    virtual void Draw(EntityDrawContext const & context);

    /* +08 */ WorldAmbientSpriteOwners sprites;
};

// The base owns the indexed animation and an optional ground shadow.
// The three pure virtual slots are supplied by the concrete ambient kinds.
struct WorldAmbientSprite {
    enum MovementState { IDLE, MOVING };

    WorldAmbientSprite(GameObject * world, u32 animation, u32 draw_shadow);
    /* vt+08 */ virtual ~WorldAmbientSprite();
    /* vt+0C */ virtual void Update() = 0;
    /* vt+10 */ virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue) = 0;
    /* vt+14 */ virtual void SaveState(GameStateActorRecord & record) const = 0;

    /* +00 */ GameObject * world;
    /* +04 */ u16 animation;
    /* +08 */ GameSceneIndexedSprite sprite;
    /* +48 */ SmartPtr<GameSceneGroupSprite> shadow;
    /* +4C */ // vtable
};


EXTERN_C

void DrawWorldAmbientSprite(WorldAmbientSprite * self, GameObject * world,
    WorldSpriteDrawBuffer * buffer, HardwareDmaQueue * queue,
    i32 x, i32 y, i32 vertical_offset, u32 flags);
u32 SelectWorldAmbientSpawnPosition(WorldAmbientSprite * self,
    WorldAmbientMotion * motion, i8 position_index);
// Native callers test the complete r0 result, not a byte-sized bool.
u32 UpdateWorldAmbientMotion(WorldAmbientSprite * self,
    WorldAmbientMotion * motion, i32 speed_q16);
i32 GetWorldAmbientSpriteSine(WorldAmbientSprite const * self, i16 phase);
i32 GetWorldAmbientSpriteCosine(WorldAmbientSprite const * self, i16 phase);
void PlayWorldAmbientSpriteSound(WorldAmbientSprite * self, u32 song_id);
void PopulateWorldAmbientSprites(WorldAmbientSpriteController * controller,
    GameObject * world, u32 season, u8 nighttime);

EXTERN_C_END

// Shared by the standalone animation entry and the inlined kind updates.
static inline void ApplyWorldAmbientSpriteAnimation(WorldAmbientSprite * self, u32 index)
{
    if (self->animation != index) {
        self->sprite.SetAnimation(index);
        self->animation = index;
    }
}

// Keep the original saved kind numbers for the ambient species.
struct WorldAmbientSquirrel : WorldAmbientSprite {
    enum { KIND = 1 };
    WorldAmbientSquirrel(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientSquirrel(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x8000)) {
            if (motion.state == IDLE) {
                u32 index = ANIMATION_SQUIRREL_IDLE + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            } else {
                u32 index = ANIMATION_SQUIRREL_MOVE + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientBee : WorldAmbientSprite {
    enum { KIND = 2 };
    WorldAmbientBee(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientBee(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x8000)) {
            u32 index = ANIMATION_BEE + motion.direction;
            if (animation != index) {
                sprite.SetAnimation(index);
                animation = index;
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 8, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientDragonfly : WorldAmbientSprite {
    enum { KIND = 3 };
    WorldAmbientDragonfly(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientDragonfly(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x4000)) {
            u32 index = ANIMATION_DRAGONFLY + motion.direction;
            if (animation != index) {
                sprite.SetAnimation(index);
                animation = index;
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 8, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientLadybug : WorldAmbientSprite {
    enum { KIND = 4 };
    WorldAmbientLadybug(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientLadybug(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x2000)) {
            u32 index = ANIMATION_LADYBUG + motion.direction;
            if (animation != index) {
                sprite.SetAnimation(index);
                animation = index;
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientWhiteButterfly : WorldAmbientSprite {
    enum { KIND = 5 };
    enum Phase { CHOOSE_ACTION, FLY, LAND };

    WorldAmbientWhiteButterfly(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientWhiteButterfly(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        switch (motion.state) {
        case CHOOSE_ACTION:
            motion.state = ((rand() >> 8) & 1) + FLY;
            if (motion.state == FLY) {
                motion.direction_ticks = RandomBelow(4) * 256 + 256;
                phase = ((rand() >> 8) & 1) * 2048;
            } else {
                motion.direction_ticks = RandomBelow(2) * 60 + 180;
            }
            phase_step = RandomBelow(2) * 4 + 12;
            break;
        case FLY:
            {
                u32 index;
                u32 direction = phase & 0xFF0;
                if (direction == 0) {
                    index = ANIMATION_WHITE_BUTTERFLY_RIGHT;
                    if (animation != index) {
                        sprite.SetAnimation(index);
                        animation = index;
                    }
                } else if (direction == 0x800) {
                    index = ANIMATION_WHITE_BUTTERFLY_LEFT;
                    if (animation != index) {
                        sprite.SetAnimation(index);
                        animation = index;
                    }
                }
                i32 x_delta = static_cast<i16>(GetWorldAmbientSpriteSine(this, (phase >> 4) & 0xFF));
                i32 y_delta = static_cast<i16>(GetWorldAmbientSpriteCosine(this, ((phase >> 4) * 2) & 0xFF));
                phase += phase_step;
                motion.x_q16 += x_delta * 64;
                motion.y_q16 += y_delta * 64;
                motion.x = motion.x_q16 >> 16;
                motion.y = motion.y_q16 >> 16;
                if (height_q16 < 0x80000)
                    height_q16 += 0x2000;
            }
            break;
        case LAND:
            if (height_q16 > 0)
                height_q16 -= 0x2000;
            break;
        }
        if (--motion.direction_ticks < 0)
            motion.state = CHOOSE_ACTION;
        sprite.UpdateAnimation();
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, height_q16 >> 16, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
    /* +64 */ i16 phase;
    /* +66 */ i16 phase_step;
    /* +68 */ i32 height_q16;
};


struct WorldAmbientPerchingInsect : WorldAmbientSprite {
    enum { KIND = 6 };
    enum Phase { BEGIN_PERCH, PERCHED, CHOOSE_NEXT_PERCH, FLY_TO_PERCH };

    WorldAmbientPerchingInsect(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientPerchingInsect(GameObject * world);
    virtual void Update()
    {
        switch (motion.state) {
        case BEGIN_PERCH:
            motion.direction_ticks = (RandomBelow(2) + 30) * 60;
            sound_ticks = 0;
            motion.state = PERCHED;
            break;
        case PERCHED:
            if (--motion.direction_ticks < 0) {
                motion.state = CHOOSE_NEXT_PERCH;
            } else if (motion.direction_ticks > 360) {
                if (--sound_ticks <= 0) {
                    sound_ticks = 360;
                    if ((rand() >> 4) & 3)
                        PlayWorldAmbientSpriteSound(this, AUDIO_SFX_PERCHING_INSECT);
                }
            }
            break;
        case CHOOSE_NEXT_PERCH: {
            if (next_perch_index == -1)
                next_perch_index = (perch_index + 1) & 3;
            SelectWorldAmbientSpawnPosition(this, &target, next_perch_index);
            target.x_q16 = target.x * 65536;
            target.y_q16 = target.y * 65536;
            velocity_x_q16 = target.x_q16 - motion.x_q16;
            velocity_y_q16 = target.y_q16 - motion.y_q16;
            i32 x_velocity = velocity_x_q16;
            i32 y_velocity = velocity_y_q16;
            i32 x_steps = abs(x_velocity) >> 17;
            i32 y_steps = abs(y_velocity) >> 17;
            if (x_steps > y_steps) {
                if (x_velocity < 0)
                    motion.direction = FACING_LEFT;
                else
                    motion.direction = FACING_RIGHT;
                velocity_x_q16 /= x_steps;
                velocity_y_q16 /= x_steps;
                motion.direction_ticks = x_steps;
            } else {
                if (y_velocity < 0)
                    motion.direction = FACING_UP;
                else
                    motion.direction = FACING_DOWN;
                velocity_x_q16 /= y_steps;
                velocity_y_q16 /= y_steps;
                motion.direction_ticks = y_steps;
            }
            ApplyWorldAmbientSpriteAnimation(this, ANIMATION_PERCHING_INSECT_FLIGHT);
            motion.state = FLY_TO_PERCH;
            vertical_offset = 8;
        }
        case FLY_TO_PERCH:
            motion.x_q16 += velocity_x_q16;
            motion.y_q16 += velocity_y_q16;
            if (--motion.direction_ticks <= 0) {
                perch_index = next_perch_index;
                next_perch_index = -1;
                motion.x_q16 = target.x_q16;
                motion.y_q16 = target.y_q16;
                motion.state = BEGIN_PERCH;
                vertical_offset = -8;
                ApplyWorldAmbientSpriteAnimation(this, ANIMATION_PERCHING_INSECT_REST_UP);
            }
            break;
        }
        motion.x = motion.x_q16 >> 16;
        motion.y = motion.y_q16 >> 16;
        sprite.UpdateAnimation();
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, vertical_offset, 1);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
        record.state.perch_index = perch_index;
        record.state.next_perch_index = next_perch_index;
    }

    /* +50 */ WorldAmbientMotion motion;
    // Only target X/Y and their Q16 copies are used by this behavior.
    /* +64 */ WorldAmbientMotion target;
    /* +78 */ i8 perch_index;
    /* +79 */ i8 next_perch_index;
    /* +7C */ i32 velocity_x_q16;
    /* +80 */ i32 velocity_y_q16;
    /* +84 */ i8 vertical_offset;
    /* +86 */ i16 sound_ticks;
};


struct WorldAmbientMonkey : WorldAmbientSprite {
    enum { KIND = 7 };
    WorldAmbientMonkey(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientMonkey(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x8000)) {
            if (motion.state == IDLE) {
                u32 index = ANIMATION_MONKEY_IDLE + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            } else {
                u32 index = ANIMATION_MONKEY_MOVE + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientFox : WorldAmbientSprite {
    enum { KIND = 8 };
    WorldAmbientFox(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientFox(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x8000)) {
            if (motion.state == IDLE) {
                u32 index = ANIMATION_FOX_IDLE + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            } else {
                u32 index = ANIMATION_FOX_MOVE + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientRabbit : WorldAmbientSprite {
    enum { KIND = 9 };
    WorldAmbientRabbit(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientRabbit(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        GameObject * game = world;
        AEntity * player = game->GetEntity(0);
        if (player != nullptr) {
            i32 player_x = player->GetQ16X() >> 16;
            i32 player_y = player->GetQ16Y() >> 16;
            i32 dx = player_x - motion.x;
            if (dx < 0)
                dx = -dx;
            if (dx < 16) {
                i32 dy = player_y - motion.y;
                if (dy < 0)
                    dy = -dy;
                if (dy < 16) {
                    MapTerrainView terrain = game->GetMapTerrain(0);
                    Box box(motion.x, motion.y, 16, 16);
                    ActorMovementBounds bounds(terrain, box, 32);
                    u32 old_direction = motion.direction;
                    motion.direction = SelectRetreatFacing(motion.x, motion.y,
                        player_x, player_y, bounds, old_direction);
                    if (old_direction != motion.direction || motion.state == IDLE) {
                        u32 index = ANIMATION_RABBIT_MOVE + motion.direction;
                        if (animation != index) {
                            sprite.SetAnimation(index);
                            animation = index;
                        }
                    }
                    motion.state = MOVING;
                    motion.direction_ticks = 60;
                }
            }
        }
        if (UpdateWorldAmbientMotion(this, &motion, 0x8000)) {
            if (motion.state == IDLE) {
                u32 index = ANIMATION_RABBIT_IDLE + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            } else {
                u32 index = ANIMATION_RABBIT_MOVE + motion.direction;
                if (animation != index) {
                    sprite.SetAnimation(index);
                    animation = index;
                }
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientSnake : WorldAmbientSprite {
    enum { KIND = 10 };
    WorldAmbientSnake(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientSnake(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        if (UpdateWorldAmbientMotion(this, &motion, 0x10000)) {
            u32 index = ANIMATION_SNAKE + motion.direction;
            if (animation != index) {
                sprite.SetAnimation(index);
                animation = index;
            }
        }
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientBlueInsect : WorldAmbientSprite {
    enum { KIND = 11 };
    enum Phase { TRY_CALL, WAIT_FOR_CALL };

    WorldAmbientBlueInsect(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientBlueInsect(GameObject * world, i32 x, i32 y);
    virtual void Update()
    {
        switch (motion.state) {
        case TRY_CALL:
            if ((rand() >> 4) & 3)
                PlayWorldAmbientSpriteSound(this, AUDIO_SFX_BLUE_INSECT);
            motion.direction_ticks = (RandomBelow(2) + 6) * 60;
            motion.state = WAIT_FOR_CALL;
            break;
        case WAIT_FOR_CALL:
            if (--motion.direction_ticks < 0)
                motion.state = TRY_CALL;
            break;
        }
        sprite.UpdateAnimation();
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};


struct WorldAmbientBrownInsect : WorldAmbientSprite {
    enum { KIND = 12 };
    WorldAmbientBrownInsect(GameObject * world, WorldAmbientSavedState const & state);
    inline WorldAmbientBrownInsect(GameObject * world);
    virtual void Update()
    {
        sprite.UpdateAnimation();
    }
    virtual void Draw(GameObject * world, WorldSpriteDrawBuffer * buffer,
        HardwareDmaQueue * queue)
    {
        DrawWorldAmbientSprite(this, world, buffer, queue, motion.x, motion.y, 0, 2);
    }
    virtual void SaveState(GameStateActorRecord & record) const
    {
        record.kind = KIND;
        record.state.direction = motion.direction;
        record.state.x = motion.x;
        record.state.y = motion.y;
    }

    /* +50 */ WorldAmbientMotion motion;
};



// World slot 84 saves exactly three ambient records. The flag chooses between
// restoring those records and generating a fresh set after ReleaseVisualController.
struct WorldAmbientEntity : AEntity {
    inline WorldAmbientEntity(GameObject * world, WorldAmbientSavedRecords * records);

    virtual ~WorldAmbientEntity();
    virtual void ReleaseVisualController();
    virtual EntityVisualController * CreateVisualController();

    /* +18 */ WorldAmbientSavedRecords * records;
    /* +1C */ bool restore_saved_records;
};




extern "C" i16 const gWorldAmbientSpawnPositions[];
extern "C" i16 const gWorldAmbientSineTable[];
extern "C" WorldAmbientSpawnWeights const gWorldAmbientDaySpawnWeights[];
extern "C" WorldAmbientSpawnWeights const gWorldAmbientNightSpawnWeights[];


#endif // WORLD_AMBIENT_SPRITES_HH
