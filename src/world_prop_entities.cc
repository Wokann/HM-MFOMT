#include "constants/animations.h"
#include "constants/entities.h"
#include "constants/events.h"
#include "constants/maps.h"
#include "constants/object_icons.h"
#include "world_prop_entities.hh"

#include "entity_auxiliary_sprites.hh"
#include "animal_actor.hh"
#include "event_state.hh"
#include <stdlib.h>

#include <new>

extern "C" char const gCppRuntimeError_EntityUiThird[] =
    "Error";

extern "C" EntityEventSparklePosition const gEntityEventSparklePositions[EntityStarSparkles::CAPACITY] ALIGN(2) = {
    { 232, 104 }, // UPPER_CENTER
    { 168, 168 }, // LOWER_LEFT
    { 288, 128 }, // MIDDLE_RIGHT
    { 304, 160 }, // LOWER_RIGHT
    { 152,  96 }, // UPPER_LEFT
};

// Three byte-sized Y coordinates; alignment before the following word
// array supplies the remaining three zero bytes in the original ROM.
extern "C" u8 const gEntityEventScrollingHeights[] ALIGN(2) = {
    160, 180, 200,
};

extern "C" u32 const gEntityEventScrollingSpeeds[] = {
    0x00001999, 0x00003333, 0x00004CCC,
};

extern "C" EntityEventScrollingSpriteType const gEntityEventScrollingSpriteTypes[] = {
    { 0, 3, 168, 0, 0 },
    { 1, 4, 200, 0, 0 },
    { 2, 5, 240, 0, 0 },
};

CoopEggEntity::CoopEggEntity(GameObjectBase * world, Location const & location)
    : AEntity(world, location)
{
}

Box CoopEggEntity::GetBox() const
{
    return Box(0, 1, 0, 1, x_q16 >> 16, y_q16 >> 16);
}

EntityVisualController * CoopEggEntity::CreateVisualController()
{
    return new CoopEggVisualController(this);
}

CoopEggVisualController::CoopEggVisualController(CoopEggEntity * entity)
    : EntityVisualController(entity),
      sprite(entity->GetGameObject()->GetObjectIconArchive(), ICON_FOOD_REGULAR_QUALITY_EGG,
          entity->GetGameObject(), 2, WORLD_PALETTE_EGG)
{
}


void CoopEggVisualController::Update()
{
}


void CoopEggVisualController::Draw(EntityDrawContext const & context)
{
    i32 x = (entity->GetQ16X() >> 16) - context.camera_x;
    i32 pixel_y = entity->GetQ16Y() >> 16;
    i32 y = pixel_y - context.camera_y;
    GameSceneSpriteDrawContext sprites(context.queue, context.buffer);
    u32 sort_key = 0x8000 - pixel_y;
    // Preserve agbcp's allocation order for the sort key and draw buffer.
    sort_key += (sort_key % 2u) / 2u;
    sprite.Draw(sprites, x, y, 0xAA, sort_key);
}


ShippingBasketEntity::ShippingBasketEntity(GameObject * world, ShippingBasketContents * contents)
    : AEntity(world, contents->GetLocation()), contents(contents)
{
}

ShippingBasketEntity::~ShippingBasketEntity()
{
    contents->SetLocation(GetLocation());
}

EntityVisualController * ShippingBasketEntity::CreateVisualController()
{
    return new ShippingBasketVisualController(this);
}


#include "item.hh"
void ShippingBasketEntity::AppendItem(Product const & product)
{
    contents->PushBack(product.id);
    ShippingBasketVisualController * visual =
        static_cast<ShippingBasketVisualController *>(visual_controller.Get());
    if (visual != 0)
        visual->StartItemBounce();
}

Box ShippingBasketEntity::GetBox() const
{
    return Box(-7, -4, 7, 5, x_q16 >> 16, y_q16 >> 16);
}

ShippingBasketVisualController::ShippingBasketVisualController(ShippingBasketEntity * entity)
    : EntityVisualController(entity),
      sprite(entity->GetGameObject()->GetObjectIconArchive(), ICON_BASKET,
          entity->GetGameObject(), 2, WORLD_PALETTE_SHIPPING_BASKET),
      bounce_countdown(0)
{
}


void ShippingBasketVisualController::Update()
{
    if (bounce_countdown != 0)
        --bounce_countdown;
}

void ShippingBasketVisualController::StartItemBounce()
{
    bounce_countdown = 10;
}


void ShippingBasketVisualController::Draw(EntityDrawContext const & context)
{
    i32 x = (entity->GetQ16X() >> 16) - context.camera_x;
    i32 pixel_y = entity->GetQ16Y() >> 16;
    i32 y = pixel_y - context.camera_y;
    GameSceneSpriteDrawContext sprites(context.queue, context.buffer);
    if (bounce_countdown != 0)
        y -= 2;
    u32 sort_key = 0x8000 - pixel_y;
    sprite.Draw(sprites, x, y, 0xAA, sort_key);
}


DogBallEntity::DogBallEntity(GameObject * world, Location * saved_location)
    : AEntity(world, *saved_location), saved_location(saved_location), height_q16(0),
      in_flight(false), carried(false), animation(ICON_ARTICLE_BALL)
{
    DogActor * dog = static_cast<DogActor *>(world->GetEntity(ENTITY_FARM_DOG));
    if (dog != 0 && dog->GetMap() == GetMap() && IsDogActorCarryingBall(dog))
        SetCarriedPosition(dog->GetQ16X(), dog->GetQ16Y(), dog->GetAnim(), dog->GetFacing());
}


DogBallEntity::~DogBallEntity()
{
    *saved_location = GetLocation();
}


void DogBallEntity::Throw(u32 direction)
{
    throw_direction = direction;
    height_q16 = THROW_HEIGHT_Q16;
    vertical_velocity_q16 = THROW_VELOCITY_Q16;
    in_flight = true;
}

bool DogBallEntity::IsInFlight() const
{
    return in_flight;
}

namespace
{

static inline FieldRenderTileAttributes const * GetDogBallLandingTile(
    MapTerrainView const * terrain, u32 tile_x, u32 tile_y)
{
    FieldRenderTileAttributes const * attributes = terrain->attributes;
    u32 width = terrain->width;
    if (attributes && tile_x <= width && tile_y <= terrain->height)
    {
        u8 const * indices = terrain->indices;
        u32 index = width * tile_y + tile_x;
        if (indices)
            return attributes + indices[index];
        return attributes + index;
    }
    return nullptr;
}

} // namespace

void DogBallEntity::UpdateFlight()
{
    if (!in_flight)
        return;
    GameObject * world = GetGameWorld(*this);
    u16 map = location_map;
    MapTerrainView terrain = world->GetMapTerrain(map);
    MapTerrainView const * landing_terrain = &terrain;
    vertical_velocity_q16 -= GRAVITY_Q16;
    height_q16 += vertical_velocity_q16;
    if (height_q16 > 0)
    {
        Box const & collision_box = GetBox();
        TerrainMovementBounds bounds(terrain, collision_box, PROBE_DISTANCE_PIXELS);
        i32 next_x = x_q16;
        i32 next_y = y_q16;
        switch (throw_direction)
        {
            case FACING_UP: {
                i32 step_q16 = bounds.GetUp() * 0x10000;
                if (step_q16 > -GROUND_STEP_Q16)
                    next_y += step_q16;
                else
                    next_y -= GROUND_STEP_Q16;
                break;
            }
            case FACING_DOWN: {
                i32 step_q16 = bounds.GetDown() * 0x10000;
                if (step_q16 < GROUND_STEP_Q16)
                    next_y += step_q16;
                else
                    next_y += GROUND_STEP_Q16;
                break;
            }
            case FACING_RIGHT: {
                i32 step_q16 = bounds.GetRight() * 0x10000;
                if (step_q16 < GROUND_STEP_Q16)
                    next_x += step_q16;
                else
                    next_x += GROUND_STEP_Q16;
                break;
            }
            case FACING_LEFT: {
                i32 step_q16 = bounds.GetLeft() * 0x10000;
                if (step_q16 > -GROUND_STEP_Q16)
                    next_x += step_q16;
                else
                    next_x -= GROUND_STEP_Q16;
                break;
            }
        }
        x_q16 = next_x;
        y_q16 = next_y;
    }
    else
    {
        height_q16 = 0;
        in_flight = false;
        Location const & landing = GetLocation();
        *saved_location = landing;
        i32 landing_x = x_q16;
        i32 landing_y = y_q16;
        FieldRenderTileAttributes const * tile = GetDogBallLandingTile(
            landing_terrain, landing_x >> TERRAIN_TILE_SHIFT, landing_y >> TERRAIN_TILE_SHIFT);
        if (tile == nullptr)
        {
            world->QueueDogBallRemoval(true);
        }
        else if (tile->fields.water)
        {
            world->QueueDogBallRemoval(false);
        }
        else
        {
            DogActor * dog = static_cast<DogActor *>(GetGameWorld(*this)->GetEntity(ENTITY_FARM_DOG));
            if (dog != nullptr)
                NotifyDogActorBallLanded(dog, landing);
        }
    }
}

void DogBallEntity::Update(EntityUpdateContext const & context)
{
    if (visual_controller.Get())
        visual_controller->Update();
    UpdateFlight();
}

void DogBallEntity::UpdateWhileSuspended(EntityUpdateContext const & context)
{
    AEntity::UpdateWhileSuspended(context);
    UpdateFlight();
}

EntityVisualController * DogBallEntity::CreateVisualController()
{
    return new DogBallVisualController(this);
}


Box DogBallEntity::GetBox() const
{
    return Box(-4, -4, 4, 4, x_q16 >> 16, y_q16 >> 16);
}

i32 DogBallEntity::GetHeight() const
{
    return height_q16 >> 16;
}

void DogBallEntity::SetCarriedPosition(i32 x_q16, i32 y_q16, u32 dog_animation, u32 direction)
{
    carried = true;
    this->x_q16 = x_q16;
    this->y_q16 = y_q16;
    UpdateCarriedAnimation(dog_animation, direction);
}

static inline u32 GetDogBallCarriedAnimationIndex(u32 dog_animation, u32 direction)
{
    u32 base = ICON_DOG_BALL_IDLE;
    switch (dog_animation) {
    case ANIMATION_FARM_DOG_IDLE:
        break;
    case ANIMATION_FARM_DOG_WALK:
        base = ICON_DOG_BALL_WALK;
        break;
    case ANIMATION_FARM_DOG_RUN:
        base = ICON_DOG_BALL_RUN;
        break;
    case ANIMATION_FARM_DOG_PICK_UP_BALL:
        base = ICON_DOG_BALL_PICK_UP_BALL;
        break;
    case ANIMATION_FARM_DOG_STATIONARY_4:
        base = ICON_DOG_BALL_STATIONARY_4;
        break;
    case ANIMATION_FARM_DOG_STATIONARY_5:
        base = ICON_DOG_BALL_STATIONARY_5;
        break;
    case ANIMATION_FARM_DOG_JUMP:
        base = ICON_DOG_BALL_JUMP;
        break;
    }
    return base + direction;
}

void DogBallEntity::UpdateCarriedAnimation(u32 dog_animation, u32 direction)
{
    u32 next = GetDogBallCarriedAnimationIndex(dog_animation, direction);
    if (next != animation) {
        DogBallVisualController * visual = static_cast<DogBallVisualController *>(visual_controller.Get());
        if (visual != nullptr)
            visual->sprite.SetAnimation(next);
        animation = next;
    }
}

void DogBallEntity::StopBeingCarried()
{
    if (animation != ICON_ARTICLE_BALL)
    {
        DogBallVisualController * visual =
            static_cast<DogBallVisualController *>(visual_controller.Get());
        if (visual != 0)
            visual->sprite.SetAnimation(ICON_ARTICLE_BALL);
        animation = ICON_ARTICLE_BALL;
    }
    carried = false;
}

DogBallVisualController::DogBallVisualController(DogBallEntity * entity)
    : EntityVisualController(entity),
      sprite(entity->GetGameObject()->GetObjectIconArchive(), entity->animation,
          entity->GetGameObject(), 2, WORLD_PALETTE_DOG_BALL, false)
{
}


void DogBallVisualController::Update()
{
    sprite.UpdateAnimation();
}

void DogBallVisualController::Draw(EntityDrawContext const & context)
{
    DogBallEntity * ball = static_cast<DogBallEntity *>(entity);
    i32 pixel_x = ball->GetQ16X() >> 16;
    i32 x = pixel_x - context.camera_x;
    i32 pixel_y = ball->GetQ16Y() >> 16;
    i32 y = pixel_y - context.camera_y;
    bool carried = ball->carried;
    u32 sort_key = 0x8000 - pixel_y;
    if (carried)
        --sort_key;
    GameSceneSpriteDrawContext sprites(context.queue, context.buffer);
    i32 draw_y = y;
    u32 priority = ENTITY_SPRITE_PRIORITY_LOW;
    if (!carried) {
        i32 height = ball->GetHeight();
        draw_y -= height;
        if (height > 15) {
            i32 map = static_cast<i32>(ball->GetMap());
            if (map > static_cast<i32>(MAP_MOTHERS_HILL_SUMMIT))
                priority = ENTITY_SPRITE_PRIORITY_HIGH;
            else if (map == MAP_FARM) {
                i32 const min_x = 0x110;
                i32 const max_x = 0x3BF;
                i32 const min_y = 0xB0;
                i32 const max_y = 0x24F;
                if (static_cast<u32>(pixel_x - min_x) <= max_x - min_x && pixel_y >= min_y && pixel_y <= max_y)
                    priority = ENTITY_SPRITE_PRIORITY_HIGH;
            }
        }
    }
    GameSceneIndexedSprite & indexed = sprite;
    GameSceneSpriteDrawContext const & draw_context = sprites;
    u8 const layer = priority;
    u32 priorities = (layer << 2) | layer | (layer << 4) | (layer << 6);
    indexed.Draw(draw_context, x, draw_y, priorities, sort_key);
    if (!carried)
        ball->GetGameObject()->GetEntityAuxiliarySprites()->Draw(context.buffer, x, y, 0);
}

inline NewYearSunriseEffectState::NewYearSunriseEffectState(GameObject * world)
    : sprite(world->GetNewYearSunriseArchive(), 0, world, 6, WORLD_PALETTE_DYNAMIC),
      y_q16(288 << 16), active(0), x_tile_offset(0)
{
}

EntityEventEffectHost::EntityEventEffectHost(GameObject * world,
    GameEventState * event_state)
    : AEntity(world, Location(MAP_MOTHERS_HILL_SUMMIT, 0, 0)),
      event_state(event_state)
{
}

EntityVisualController * EntityEventEffectHost::CreateVisualController()
{
    return new EntityEventEffectController(this);
}

extern "C" void CreateEntityNewYearSunriseEffect(AEntity * entity)
{
    EntityVisualController * controller = entity->visual_controller.Get();
    if (controller != nullptr)
        CreateControllerNewYearSunriseEffect(static_cast<EntityEventEffectController &>(*controller));
}

extern "C" void PlayEntityNewYearSunriseEffect(AEntity * entity)
{
    EntityVisualController * controller = entity->visual_controller.Get();
    if (controller != nullptr)
        PlayControllerNewYearSunriseEffect(static_cast<EntityEventEffectController &>(*controller));
}

extern "C" bool IsEntityNewYearSunriseEffectComplete(AEntity * entity)
{
    EntityVisualController * controller = entity->visual_controller.Get();
    if (controller != nullptr)
        return IsControllerNewYearSunriseEffectComplete(static_cast<EntityEventEffectController &>(*controller));
    return true;
}

extern "C" void DestroyEntityNewYearSunriseEffect(AEntity * entity)
{
    EntityVisualController * controller = entity->visual_controller.Get();
    if (controller != nullptr)
        DestroyControllerNewYearSunriseEffect(static_cast<EntityEventEffectController &>(*controller));
}

extern "C" void PlayEntityStarSparkleEffect(AEntity * entity)
{
    EntityVisualController * controller = entity->visual_controller.Get();
    if (controller != nullptr)
        PlayControllerStarSparkleEffect(static_cast<EntityEventEffectController *>(controller));
}

extern "C" bool HasEntityStarSparkleEffect(AEntity * entity)
{
    EntityVisualController * controller = entity->visual_controller.Get();
    if (controller != nullptr)
        return HasControllerStarSparkleEffect(static_cast<EntityEventEffectController *>(controller));
    return false;
}


EntityEventEffectController::EntityEventEffectController(EntityEventEffectHost * host)
    : EntityVisualController(host),
      moon(static_cast<i32>(host->event_state->moon_viewing_festival_event_state)
          == EVENT_LIFECYCLE_IN_PROGRESS
          ? new MoonViewingEffectState(GetGameWorld(*host)) : nullptr),
      sunrise(), sparkles(), scrolling_sprites()
{
    scrolling_sprites = new EventScrollingSprites(GetGameWorld(*entity),
        static_cast<i32>(host->event_state->new_year_sunrise_event_state)
            == EVENT_LIFECYCLE_IN_PROGRESS);
}

static inline bool UpdateEntityStarSparkles(EntityStarSparkles & effect)
{
    // Count sprites that finished before this update.
    u32 complete_count = 0;
    for (u32 index = 0; index < EntityStarSparkles::CAPACITY; ++index) {
        if (!effect.complete[index]) {
            IndexedResourceUpdateResult result = effect.Data()[index].UpdateAnimation();
            if (result.flags.wrapped)
                effect.complete[index] = true;
        } else {
            ++complete_count;
        }
    }
    return complete_count == EntityStarSparkles::CAPACITY;
}

void EntityEventEffectController::Update()
{
    if (scrolling_sprites.Get() != nullptr) {
        EventScrollingSprites & effect = *scrolling_sprites;
        for (u32 index = 0; index < effect.count; ++index) {
            EventScrollingSprite & item = effect.Data()[index];
            item.sprite.UpdateAnimation();
            item.x_q16 -= item.speed_q16;
            if (item.x_q16 < -(item.width << 16))
                item.x_q16 = 480 << 16;
        }
    }
    if (sunrise.Get() != nullptr && sunrise->active) {
        sunrise->y_q16 -= 0x8000;
        if (sunrise->y_q16 <= (168 << 16)) {
            sunrise->y_q16 = 168 << 16;
            sunrise->active = 0;
        }
    }
    if (sparkles.Get() != nullptr && UpdateEntityStarSparkles(*sparkles))
        sparkles = nullptr;
}

static inline u32 SubmitEffectGroup(GameSceneSpriteBase * sprite, GameSceneSpriteDrawContext * context,
    i32 x, i32 y, u32 sort_key, IndexedResourceGroupResult const * group)
{
    WorldSpriteDrawBuffer * buffer;
    GameObjectBase * world;

    // Keep the draw buffer live while the Thumb load advances from world to tiles.
    do {
        buffer = context->buffer;
        world = sprite->world;
    } while (0);
    if (sprite->tiles.HasHandle()) {
        u32 tile = sprite->tile_index;
        GameScenePaletteIndices const & palettes = sprite->palettes;
        return SubmitWorldSpriteRecords(buffer, x, y, 0xFF, sort_key, group->sprites,
            world, tile, palettes);
    }
    return 0;
}

static inline u32 SubmitIndexedEffect(GameSceneSpriteBase const * sprite, GameSceneSpriteDrawContext const * context,
    i32 x, i32 y, u32 sort_key, IndexedResourceGroupResult const * group)
{
    WorldSpriteDrawBuffer * buffer = context->buffer;
    GameObjectBase * world = sprite->world;
    // Keep the handle test here to preserve the sparkle loop's stack layout.
    bool const has_handle = (sprite->tiles.handle != 0);
    if (has_handle) {
        u32 tile = sprite->tile_index;
        GameScenePaletteIndices const & palettes = sprite->palettes;
        return SubmitWorldSpriteRecords(buffer, x, y, 0xFF, sort_key, group->sprites,
            world, tile, palettes);
    }
    return 0;
}

static inline void DrawEventSparkle(GameSceneIndexedSprite * sprite, i32 x, i32 y,
    u32 sort_key, GameSceneSpriteDrawContext * context)
{
    IndexedResourceGroupResult const & group = sprite->handle.GetGroupData();
    if (SubmitIndexedEffect(sprite, context, x, y, sort_key, &group) && sprite->tiles_pending_upload) {
        sprite->QueueTileUpload(*context->queue, group.tiles);
        if (sprite->upload_palettes_each_group)
            sprite->UploadPalettes(group.palettes, 1);
        else if (!sprite->palette_uploaded) {
            sprite->UploadPalettes(group.palettes, 1);
            sprite->palette_uploaded = 1;
        }
        sprite->tiles_pending_upload = 0;
    }
}

static inline void DrawEventGroup(GameSceneGroupSprite * sprite, GameSceneSpriteDrawContext * context,
    i32 x, i32 y, u8 tint)
{
    IndexedResourceGroupResult * group;
    // Keep the group address live across both upload calls in Thumb code.
    do {
        group = &sprite->group;
    } while (0);

    if (SubmitEffectGroup(sprite, context, x, y, 0x8000, group) && sprite->upload_pending) {
        sprite->QueueTileUpload(*context->queue, group->tiles);
        sprite->UploadPalettes(group->palettes, tint);
        sprite->upload_pending = 0;
    }
}

void EntityEventEffectController::Draw(EntityDrawContext const & input)
{
    i32 camera_x = input.camera_x;
    i32 camera_y = input.camera_y;
    GameSceneSpriteDrawContext context(input.queue, input.buffer);

    if (scrolling_sprites.Get() != nullptr) {
        EventScrollingSprites * scrolling = scrolling_sprites.Get();
        GameSceneSpriteDrawContext scroll_context = context;

        // Materialize this copy before agbcp allocates the loop counter.
        (void)&scroll_context;
        // Index the backing words so the record and palette advance independently.
        for (u32 index = 0; index < scrolling->count; ++index) {
            EventScrollingSprite * record = reinterpret_cast<EventScrollingSprite *>(
                &scrolling->storage[index * (sizeof(EventScrollingSprite) / sizeof(u32))]);
            GameSceneSpriteDrawContext draw_context = scroll_context;
            EventScrollingSprite & item = *record;
            if (item.draw_on_next_call) {
                i32 x = (item.x_q16 >> 16) - camera_x;
                i32 y = item.y - camera_y;
                u32 sort_key = 0x7FFF;
                item.sprite.Draw(draw_context, x, y, 0xFF, sort_key);
                item.draw_on_next_call = false;
            } else {
                item.draw_on_next_call = true;
            }
        }
    }

    if (moon.Get() != nullptr) {
        MoonViewingEffectState * effect = moon.Get();
        GameSceneSpriteDrawContext moon_context = context;
        DrawEventGroup(&effect->sprite, &moon_context, 300 - camera_x, 100 - camera_y, 1);
    }

    if (sunrise.Get() != nullptr) {
        NewYearSunriseEffectState * effect = sunrise.Get();
        GameSceneSpriteDrawContext sunrise_context = context;
        i32 tile_x = effect->x_tile_offset * 8;
        i32 left = camera_x - 240;
        DrawEventGroup(&effect->sprite, &sunrise_context,
            tile_x - left, (effect->y_q16 >> 16) - camera_y, 0);
    }

    if (sparkles.Get() != nullptr) {
        EntityStarSparkles * stars = sparkles.Get();
        GameSceneSpriteDrawContext star_context = context;
        EntityEventSparklePosition const * positions = gEntityEventSparklePositions;
        GameSceneIndexedSprite * const sprites = stars->Data();
        for (u32 index = 0; index < EntityStarSparkles::CAPACITY; ++index) {
            if (!stars->complete[index]) {
                GameSceneIndexedSprite * const & sprite = &sprites[index];
                DrawEventSparkle(sprite,
                    positions[index].x - camera_x,
                    positions[index].y - camera_y,
                    0x8000, &star_context);
            }
        }
    }
}

extern "C" void CreateControllerNewYearSunriseEffect(EntityEventEffectController & controller)
{
    controller.sunrise = new NewYearSunriseEffectState(GetGameWorld(*controller.entity));
}

extern "C" void PlayControllerNewYearSunriseEffect(EntityEventEffectController & controller)
{
    NewYearSunriseEffectState * effect = controller.sunrise.Get();
    effect->y_q16 = 288 << 16;
    effect->active = 1;
}

extern "C" bool IsControllerNewYearSunriseEffectComplete(EntityEventEffectController & controller)
{
    NewYearSunriseEffectState * effect = controller.sunrise.Get();
    return effect->active == 0;
}

extern "C" void DestroyControllerNewYearSunriseEffect(EntityEventEffectController & controller)
{
    controller.sunrise = nullptr;
}

inline void EntityStarSparkles::Push(GameSceneIndexedSprite const & sprite)
{
    if (count < CAPACITY) {
        new (End()) GameSceneIndexedSprite(sprite);
        ++count;
    }
}

inline EntityStarSparkles::EntityStarSparkles(GameObject * world) : count(0)
{
    for (u32 index = 0; index < EntityStarSparkles::CAPACITY; ++index) {
        switch (index) {
        case UPPER_CENTER:
            Push(GameSceneIndexedSprite(world->GetEventStarSparkleArchive(), 2,
                world, 4, WORLD_PALETTE_STAR_SPARKLE, false));
            break;
        case LOWER_LEFT:
        case MIDDLE_RIGHT:
            Push(GameSceneIndexedSprite(world->GetEventStarSparkleArchive(), 1,
                world, 4, WORLD_PALETTE_STAR_SPARKLE, false));
            break;
        case LOWER_RIGHT:
        case UPPER_LEFT:
            Push(GameSceneIndexedSprite(world->GetEventStarSparkleArchive(), 0,
                world, 4, WORLD_PALETTE_STAR_SPARKLE, false));
            break;
        }
        complete[index] = false;
    }
}

extern "C" void PlayControllerStarSparkleEffect(EntityEventEffectController * controller)
{
    controller->sparkles = new EntityStarSparkles(GetGameWorld(*controller->entity));
}


extern "C" bool HasControllerStarSparkleEffect(EntityEventEffectController * controller)
{
    return controller->sparkles.Get() != nullptr;
}

void DogBallVisualController::SetAnimation(u32 index)
{
    sprite.SetAnimation(index);
}

bool DogBallEntity::IsCarried() const
{
    return carried;
}

Box ShippingBasketEntity::GetBoxAt(i32 x, i32 y)
{
    return Box(x, y, 14, 9);
}

bool ShippingBasketEntity::IsFull() const
{
    bool full;
    if (contents->GetSize() == ARRAY_COUNT(contents->product_ids))
        full = true;
    else
        full = false;
    return full;
}
