#include "world_ambient_construction.hh"
#include "calendar.hh"
#include "time_of_day_types.hh"

inline WorldAmbientSquirrel::WorldAmbientSquirrel(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0xA0A + state.direction, 1)
{
    motion.direction = state.direction;
    motion.x = state.x;
    motion.y = state.y;
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientBee::WorldAmbientBee(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0x10 + state.direction, 1)
{
    motion.direction = state.direction;
    motion.x = state.x;
    motion.y = state.y;
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientDragonfly::WorldAmbientDragonfly(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0x3FF + state.direction, 1)
{
    motion.direction = state.direction;
    motion.x = state.x;
    motion.y = state.y;
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientLadybug::WorldAmbientLadybug(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0x836 + state.direction, 1)
{
    motion.direction = state.direction;
    motion.x = state.x;
    motion.y = state.y;
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientWhiteButterfly::WorldAmbientWhiteButterfly(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0x202 + state.direction, 1)
{
    motion.direction = state.direction;
    motion.x = state.x;
    motion.y = state.y;
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
    height_q16 = 0;
}

inline WorldAmbientPerchingInsect::WorldAmbientPerchingInsect(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0x2BB + state.direction, 1)
{
    motion.direction = state.direction;
    next_perch_index = -1;
    // The native restore path reads only the current saved nibble.
    perch_index = SelectWorldAmbientSpawnPosition(this, &motion, state.perch_index);
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
    vertical_offset = -8;
}

inline WorldAmbientMonkey::WorldAmbientMonkey(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0x8B7 + state.direction, 1)
{
    motion.direction = state.direction;
    motion.x = state.x;
    motion.y = state.y;
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientFox::WorldAmbientFox(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0x680 + state.direction, 1)
{
    motion.direction = state.direction;
    motion.x = state.x;
    motion.y = state.y;
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientRabbit::WorldAmbientRabbit(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0x935 + state.direction, 1)
{
    motion.direction = state.direction;
    motion.x = state.x;
    motion.y = state.y;
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientSnake::WorldAmbientSnake(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0x9FD + state.direction, 1)
{
    motion.direction = state.direction;
    motion.x = state.x;
    motion.y = state.y;
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientBlueInsect::WorldAmbientBlueInsect(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0x939, 1)
{
    motion.direction = state.direction;
    motion.x = state.x;
    motion.y = state.y;
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

inline WorldAmbientBrownInsect::WorldAmbientBrownInsect(GameObject * world,
    WorldAmbientSavedState const & state)
    : WorldAmbientSprite(world, 0x15, 0)
{
    motion.direction = state.direction;
    motion.x = state.x;
    motion.y = state.y;
    motion.direction_ticks = 0;
    motion.state = 0;
    motion.x_q16 = motion.x * 0x10000;
    motion.y_q16 = motion.y * 0x10000;
}

WorldAmbientEntity::~WorldAmbientEntity()
{
    WorldAmbientSpriteController * controller = static_cast<WorldAmbientSpriteController *>(visual_controller.Get());
    if (controller != nullptr) {
        GameStateActorRecord * record = records->entries;
        u32 i = 0;
        u32 count = controller->sprites.count;
        for (; i < count; ++i) {
            WorldAmbientSpriteController::SpriteOwner & sprite = controller->sprites.Data()[i];
            if (sprite.Get() != nullptr)
                sprite->SaveState(record[i]);
        }
    }
}

void WorldAmbientEntity::ReleaseVisualController()
{
    AEntity::ReleaseVisualController();
    restore_saved_records = false;
}

inline WorldAmbientSpriteController::WorldAmbientSpriteController(
    WorldAmbientEntity * owner, WorldAmbientSavedRecords & saved)
    : EntityVisualController(owner), sprites()
{
    GameObject * world = GetGameWorld(*owner);
    for (u32 i = 0; i < WorldAmbientSpriteOwners::CAPACITY; ++i) {
        GameStateActorRecord & record = saved.entries[i];
        switch (record.kind) {
        case WorldAmbientSquirrel::KIND:
            sprites.Append(new WorldAmbientSquirrel(world, record.state));
            break;
        case WorldAmbientBee::KIND:
            sprites.Append(new WorldAmbientBee(world, record.state));
            break;
        case WorldAmbientDragonfly::KIND:
            sprites.Append(new WorldAmbientDragonfly(world, record.state));
            break;
        case WorldAmbientLadybug::KIND:
            sprites.Append(new WorldAmbientLadybug(world, record.state));
            break;
        case WorldAmbientWhiteButterfly::KIND:
            sprites.Append(new WorldAmbientWhiteButterfly(world, record.state));
            break;
        case WorldAmbientPerchingInsect::KIND:
            sprites.Append(new WorldAmbientPerchingInsect(world, record.state));
            break;
        case WorldAmbientMonkey::KIND:
            sprites.Append(new WorldAmbientMonkey(world, record.state));
            break;
        case WorldAmbientFox::KIND:
            sprites.Append(new WorldAmbientFox(world, record.state));
            break;
        case WorldAmbientRabbit::KIND:
            sprites.Append(new WorldAmbientRabbit(world, record.state));
            break;
        case WorldAmbientSnake::KIND:
            sprites.Append(new WorldAmbientSnake(world, record.state));
            break;
        case WorldAmbientBlueInsect::KIND:
            sprites.Append(new WorldAmbientBlueInsect(world, record.state));
            break;
        case WorldAmbientBrownInsect::KIND:
            sprites.Append(new WorldAmbientBrownInsect(world, record.state));
            break;
        }
        record.kind = 0;
    }
}

inline WorldAmbientSpriteController::WorldAmbientSpriteController(WorldAmbientEntity * owner)
    : EntityVisualController(owner), sprites()
{
    GameObject * world = GetGameWorld(*owner);
    u32 hour = world->GetClock()->calendar.time.clock_hour;
    u8 nighttime = hour - 6 > 11;
    PopulateWorldAmbientSprites(this, world,
        GetCalendarEffectiveSeason(world->GetClock()->calendar), nighttime);
}

EntityVisualController * WorldAmbientEntity::CreateVisualController()
{
    WorldAmbientSpriteController * result = nullptr;
    if (restore_saved_records)
        result = new WorldAmbientSpriteController(this, *records);
    else
        result = new WorldAmbientSpriteController(this);
    return result;
}
