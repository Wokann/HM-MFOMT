#include "constants/animations.h"
#include "constants/calendar.h"
#include "constants/entities.h"
#include "world_ambient_construction.hh"
#include "game_object.hh"
#include "game_scene_actions.hh"
#include "game_scene_state.hh"
#include "actor_movement.hh"
#include "calendar.hh"
#include "random.hh"
#include <new>

WorldAmbientSprite::WorldAmbientSprite(GameObject * world, u32 animation,
    u32 draw_shadow)
    : world(world), animation(animation),
      sprite(world->GetActorAnimationArchive(), animation, world, 3, WORLD_PALETTE_DYNAMIC, false),
      shadow(draw_shadow == 1
          ? new GameSceneGroupSprite(world->GetActorAnimationArchive(), ANIMATION_SHADOW_SMALL_ANIMAL, world, 2, 15)
          : nullptr)
{
}

WorldAmbientSprite::~WorldAmbientSprite()
{
}

static inline u32 AmbientSpritePriorities(u32 flags)
{
    u32 priority = flags & 3;
    return priority | (priority << 2) | (priority << 4) | (priority << 6);
}

void DrawWorldAmbientSprite(WorldAmbientSprite * self, GameObject * world,
    WorldSpriteDrawBuffer * buffer, HardwareDmaQueue * queue,
    i32 x, i32 y, i32 vertical_offset, u32 flags)
{
    i32 projected_x = x - world->GetCameraX();
    i32 projected_y = y - world->GetCameraY();
    u32 sort_key = 0x8000 - y;
    GameSceneSpriteDrawContext context(queue, buffer);
    i32 signed_height = vertical_offset;
    if (signed_height < 0)
        vertical_offset = -signed_height;
    i32 sprite_y = projected_y - vertical_offset;
    GameSceneIndexedSprite & sprite = self->sprite;
    u32 priorities = AmbientSpritePriorities(flags);
    sprite.Draw(context, projected_x, sprite_y, priorities, sort_key);

    GameSceneGroupSprite * shadow_sprite = self->shadow.Get();
    if (shadow_sprite != nullptr && signed_height >= 0) {
        GameSceneGroupSprite & shadow = *shadow_sprite;
        GameSceneSpriteDrawContext const & draw_context = context;
        u32 shadow_priorities = AmbientSpritePriorities(flags);
        shadow.Draw(draw_context, projected_x, projected_y, shadow_priorities, sort_key);
    }
}

u32 SelectWorldAmbientSpawnPosition(WorldAmbientSprite * self,
    WorldAmbientMotion * motion, i8 position_index)
{
    if (position_index < 0)
        position_index = RandomBelow(3);
    motion->x = gWorldAmbientSpawnPositions[2 * position_index];
    motion->y = gWorldAmbientSpawnPositions[2 * position_index + 1];
    return position_index;
}


u32 UpdateWorldAmbientMotion(WorldAmbientSprite * self,
    WorldAmbientMotion * motion, i32 speed_q16)
{
    u32 changed = 0;
    MapTerrainView const & terrain = self->world->GetMapTerrain(0);
    ActorMovementBounds limits(terrain, Box(motion->x, motion->y, 16, 16), 32);
    switch (motion->state) {
    case WorldAmbientSprite::IDLE:
        break;
    case WorldAmbientSprite::MOVING:
        switch (static_cast<i32>(motion->direction)) {
        case FACING_DOWN:
            if (limits.GetDown() > 1)
                motion->y_q16 += speed_q16;
            else
                motion->direction_ticks = 0;
            break;
        case FACING_UP:
            if (limits.GetUp() < -1)
                motion->y_q16 -= speed_q16;
            else
                motion->direction_ticks = 0;
            break;
        case FACING_LEFT:
            if (limits.GetLeft() < -1)
                motion->x_q16 -= speed_q16;
            else
                motion->direction_ticks = 0;
            break;
        case FACING_RIGHT:
            if (limits.GetRight() > 1) {
                motion->x_q16 += speed_q16;
                if ((motion->x_q16 >> 16) > 580) {
                    motion->x_q16 = 580 * 0x10000;
                    motion->direction_ticks = 0;
                }
            } else
                motion->direction_ticks = 0;
            break;
        default:
            motion->direction_ticks = 0;
            break;
        }
        break;
    }
    motion->x = motion->x_q16 >> 16;
    motion->y = motion->y_q16 >> 16;
    self->sprite.UpdateAnimation();
    if (--motion->direction_ticks < 0) {
        i16 relative = RandomBelow(3);
        if (relative == RELATIVE_BACK)
            motion->state = WorldAmbientSprite::IDLE;
        else {
            motion->state = WorldAmbientSprite::MOVING;
            motion->direction = GetRelativeFacing(motion->direction, relative);
        }
        motion->direction_ticks = RandomBelow(31) + 16;
        changed = 1;
    }
    return changed;
}

i32 GetWorldAmbientSpriteSine(WorldAmbientSprite const * self, i16 phase)
{
    return gWorldAmbientSineTable[phase];
}

i32 GetWorldAmbientSpriteCosine(WorldAmbientSprite const * self, i16 phase)
{
    return gWorldAmbientSineTable[(phase + 64) & 0xFF];
}

void PlayWorldAmbientSpriteSound(WorldAmbientSprite * self, u32 song_id)
{
    GameSceneSongPlayerPool const & pool = self->world->GetSongPlayerPool();
    pool.FindAvailable()->Start(static_cast<u16>(song_id));
}

inline WorldAmbientSquirrel::WorldAmbientSquirrel(GameObject * world, i32 x, i32 y)
    : WorldAmbientSprite(world, ANIMATION_SQUIRREL_IDLE, 1)
{
    motion.direction = FACING_DOWN;
    motion.x = x;
    motion.y = y;
    motion.direction_ticks = 0;
    motion.state = IDLE;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientBee::WorldAmbientBee(GameObject * world, i32 x, i32 y)
    : WorldAmbientSprite(world, ANIMATION_BEE, 1)
{
    motion.direction = FACING_DOWN;
    motion.x = x;
    motion.y = y;
    motion.direction_ticks = 0;
    motion.state = IDLE;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientDragonfly::WorldAmbientDragonfly(GameObject * world, i32 x, i32 y)
    : WorldAmbientSprite(world, ANIMATION_DRAGONFLY, 1)
{
    motion.direction = FACING_DOWN;
    motion.x = x;
    motion.y = y;
    motion.direction_ticks = 0;
    motion.state = IDLE;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientLadybug::WorldAmbientLadybug(GameObject * world, i32 x, i32 y)
    : WorldAmbientSprite(world, ANIMATION_LADYBUG, 1)
{
    motion.direction = FACING_DOWN;
    motion.x = x;
    motion.y = y;
    motion.direction_ticks = 0;
    motion.state = IDLE;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientWhiteButterfly::WorldAmbientWhiteButterfly(GameObject * world, i32 x, i32 y)
    : WorldAmbientSprite(world, ANIMATION_WHITE_BUTTERFLY, 1)
{
    motion.direction = FACING_DOWN;
    motion.x = x;
    motion.y = y;
    motion.direction_ticks = 0;
    motion.state = CHOOSE_ACTION;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
    height_q16 = 0;
}

inline WorldAmbientPerchingInsect::WorldAmbientPerchingInsect(GameObject * world)
    : WorldAmbientSprite(world, ANIMATION_PERCHING_INSECT_REST_UP, 1)
{
    motion.direction = FACING_DOWN;
    perch_index = SelectWorldAmbientSpawnPosition(this, &motion, -1);
    next_perch_index = -1;
    motion.direction_ticks = 0;
    motion.state = BEGIN_PERCH;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
    vertical_offset = -8;
}

inline WorldAmbientMonkey::WorldAmbientMonkey(GameObject * world, i32 x, i32 y)
    : WorldAmbientSprite(world, ANIMATION_MONKEY_MOVE, 1)
{
    motion.direction = FACING_DOWN;
    motion.x = x;
    motion.y = y;
    motion.direction_ticks = 0;
    motion.state = IDLE;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientFox::WorldAmbientFox(GameObject * world, i32 x, i32 y)
    : WorldAmbientSprite(world, ANIMATION_FOX_MOVE, 1)
{
    motion.direction = FACING_DOWN;
    motion.x = x;
    motion.y = y;
    motion.direction_ticks = 0;
    motion.state = IDLE;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientRabbit::WorldAmbientRabbit(GameObject * world, i32 x, i32 y)
    : WorldAmbientSprite(world, ANIMATION_RABBIT_MOVE, 1)
{
    motion.direction = FACING_DOWN;
    motion.x = x;
    motion.y = y;
    motion.direction_ticks = 0;
    motion.state = IDLE;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientSnake::WorldAmbientSnake(GameObject * world, i32 x, i32 y)
    : WorldAmbientSprite(world, ANIMATION_SNAKE, 1)
{
    motion.direction = FACING_DOWN;
    motion.x = x;
    motion.y = y;
    motion.direction_ticks = 0;
    motion.state = IDLE;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientBlueInsect::WorldAmbientBlueInsect(GameObject * world, i32 x, i32 y)
    : WorldAmbientSprite(world, ANIMATION_BLUE_INSECT, 1)
{
    motion.direction = FACING_DOWN;
    motion.x = x;
    motion.y = y;
    motion.direction_ticks = 0;
    motion.state = TRY_CALL;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientBrownInsect::WorldAmbientBrownInsect(GameObject * world)
    : WorldAmbientSprite(world, ANIMATION_BROWN_INSECT, 0)
{
    motion.direction = FACING_DOWN;
    SelectWorldAmbientSpawnPosition(this, &motion, -1);
    motion.direction_ticks = 0;
    motion.state = IDLE;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

void PopulateWorldAmbientSprites(WorldAmbientSpriteController * controller,
    GameObject * world, u32 season, u8 nighttime)
{
    WorldAmbientSpawnWeights const * table = gWorldAmbientNightSpawnWeights;
    if (!nighttime)
        table = gWorldAmbientDaySpawnWeights;
    i32 table_count = 4;
    if (!nighttime)
        table_count = 10;
    i16 roll = RandomBelow(99);
    i32 kind = 0;
    i32 count = 0;
    i32 season_index = 0;
    switch (static_cast<i32>(season)) {
    case SEASON_SPRING: season_index = 0; break;
    case SEASON_SUMMER: season_index = 1; break;
    case SEASON_FALL: season_index = 2; break;
    case SEASON_WINTER: season_index = 3; break;
    }
    for (i32 i = 0; i < table_count; ++i) {
        if (roll < table[i].season_weight[season_index]) {
            kind = i;
            count = table[i].count_limit;
            break;
        }
        roll -= table[i].season_weight[season_index];
    }
    if (kind && nighttime)
        kind += 9;
    if (count > 1)
        count = RandomBelow(count - 1) + 1;
    for (; count > 0; --count) {
        i32 x = RandomBelow(392) + 184;
        i32 y;
        if (x <= 239)
            y = RandomBelow(56) + 496;
        else
            y = RandomBelow(48) + 552;
        switch (kind) {
        case WorldAmbientSquirrel::KIND:
            controller->sprites.Append(new WorldAmbientSquirrel(world, x, y));
            break;
        case WorldAmbientBee::KIND:
            controller->sprites.Append(new WorldAmbientBee(world, x, y));
            break;
        case WorldAmbientDragonfly::KIND:
            controller->sprites.Append(new WorldAmbientDragonfly(world, x, y));
            break;
        case WorldAmbientLadybug::KIND:
            controller->sprites.Append(new WorldAmbientLadybug(world, x, y));
            break;
        case WorldAmbientWhiteButterfly::KIND:
            controller->sprites.Append(new WorldAmbientWhiteButterfly(world, x, y));
            break;
        case WorldAmbientPerchingInsect::KIND:
            controller->sprites.Append(new WorldAmbientPerchingInsect(world));
            break;
        case WorldAmbientMonkey::KIND:
            controller->sprites.Append(new WorldAmbientMonkey(world, x, y));
            break;
        case WorldAmbientFox::KIND:
            controller->sprites.Append(new WorldAmbientFox(world, x, y));
            break;
        case WorldAmbientRabbit::KIND:
            controller->sprites.Append(new WorldAmbientRabbit(world, x, y));
            break;
        case WorldAmbientSnake::KIND:
            controller->sprites.Append(new WorldAmbientSnake(world, x, y));
            break;
        case WorldAmbientBlueInsect::KIND:
            controller->sprites.Append(new WorldAmbientBlueInsect(world, x, y));
            break;
        case WorldAmbientBrownInsect::KIND:
            controller->sprites.Append(new WorldAmbientBrownInsect(world));
            break;
        }
    }
}

// Interleaved X/Y halfwords, indexed as 2 * position and 2 * position + 1.
extern "C" i16 const gWorldAmbientSpawnPositions[] ALIGN(2) = {
    180, 428,
    164, 652,
    420, 668,
    252, 628,
};

// One signed Q8.8 sine cycle; the cosine lookup advances the index by 64.
extern "C" i16 const gWorldAmbientSineTable[] = {
    0   , 6   , 12  , 18  , 25  , 31  , 37  , 43  , 49  , 56  , 62  , 68  , 74  , 80  , 86  , 92,
    97  , 103 , 109 , 115 , 120 , 126 , 131 , 136 , 142 , 147 , 152 , 157 , 162 , 167 , 171 , 176,
    181 , 185 , 189 , 193 , 197 , 201 , 205 , 209 , 212 , 216 , 219 , 222 , 225 , 228 , 231 , 234,
    236 , 238 , 241 , 243 , 244 , 246 , 248 , 249 , 251 , 252 , 253 , 254 , 254 , 255 , 255 , 255,
    256 , 255 , 255 , 255 , 254 , 254 , 253 , 252 , 251 , 249 , 248 , 246 , 244 , 243 , 241 , 238,
    236 , 234 , 231 , 228 , 225 , 222 , 219 , 216 , 212 , 209 , 205 , 201 , 197 , 193 , 189 , 185,
    181 , 176 , 171 , 167 , 162 , 157 , 152 , 147 , 142 , 136 , 131 , 126 , 120 , 115 , 109 , 103,
    97  , 92  , 86  , 80  , 74  , 68  , 62  , 56  , 49  , 43  , 37  , 31  , 25  , 18  , 12  , 6,
    0   , -6  , -12 , -18 , -25 , -31 , -37 , -43 , -49 , -56 , -62 , -68 , -74 , -80 , -86 , -92,
    -97 , -103, -109, -115, -120, -126, -131, -136, -142, -147, -152, -157, -162, -167, -171, -176,
    -181, -185, -189, -193, -197, -201, -205, -209, -212, -216, -219, -222, -225, -228, -231, -234,
    -236, -238, -241, -243, -244, -246, -248, -249, -251, -252, -253, -254, -254, -255, -255, -255,
    -256, -255, -255, -255, -254, -254, -253, -252, -251, -249, -248, -246, -244, -243, -241, -238,
    -236, -234, -231, -228, -225, -222, -219, -216, -212, -209, -205, -201, -197, -193, -189, -185,
    -181, -176, -171, -167, -162, -157, -152, -147, -142, -136, -131, -126, -120, -115, -109, -103,
    -97 , -92 , -86 , -80 , -74 , -68 , -62 , -56 , -49 , -43 , -37 , -31 , -25 , -18 , -12 , -6,
};

// Native selection currently traverses 10 daytime records and 4 nighttime
// records. Their addresses relocate; changing these counts also requires
// updating the selector, whose implementation still retains those bounds.
extern "C" WorldAmbientSpawnWeights const gWorldAmbientDaySpawnWeights[] ALIGN(1) = {
    { { 40, 20, 30, 60 }, 0 },
    { { 10, 10, 20, 0 }, 1 },
    { { 0, 5, 0, 0 }, 1 },
    { { 0, 0, 30, 0 }, 3 },
    { { 5, 5, 0, 0 }, 3 },
    { { 30, 10, 0, 0 }, 3 },
    { { 0, 30, 0, 0 }, 3 },
    { { 5, 10, 5, 0 }, 1 },
    { { 0, 0, 10, 20 }, 1 },
    { { 10, 10, 5, 20 }, 1 },
};

extern "C" WorldAmbientSpawnWeights const gWorldAmbientNightSpawnWeights[] ALIGN(1) = {
    { { 90, 60, 30, 100 }, 0 },
    { { 10, 15, 0, 0 }, 1 },
    { { 0, 0, 70, 0 }, 3 },
    { { 0, 25, 0, 0 }, 3 },
};
