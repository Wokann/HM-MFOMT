#ifndef WORLD_PROP_ENTITIES_HH
#define WORLD_PROP_ENTITIES_HH

#include "entity.hh"
#include "scene_sprite_indexed.hh"
#include "scene_sprite_group.hh"
#include "shipping_basket_contents.hh"
#include "utility/container_algorithms.hh"

struct GameEventState;

// The moon and sunrise objects embed group sprites. Their destruction calls
// the contained sprite directly, rather than a second derived virtual table.
struct MoonViewingEffectState {
    GameSceneGroupSprite sprite;

    MoonViewingEffectState(GameObject * world)
        : sprite(world->GetMoonViewingArchive(), 0, world, 6, 27) {}
};

struct NewYearSunriseEffectState {
    GameSceneGroupSprite sprite;
    i32 y_q16;
    u8 active;
    u8 x_tile_offset;

    NewYearSunriseEffectState(GameObject * world);
};

// The copy constructor copies a complete 0x50-byte record's members, not just
// its first 0x40-byte sprite. Padding between members is not copied.
struct EventScrollingSprite {
    EventScrollingSprite(EventScrollingSprite const & other);
    EventScrollingSprite(IndexedResourceProvider * archive, GameObject * world,
        u32 kind, bool new_year_sunrise, u32 x, i16 y, i32 speed);
    EventScrollingSprite(GameObject * world, bool new_year_sunrise);

    GameSceneIndexedSprite sprite;
    i32 x_q16;
    i16 y;
    i32 speed_q16;
    u8 width;
    bool draw_on_next_call;

    EventScrollingSprite(GameObject * world, u32 animation, i32 x_q16,
        i16 y, i32 speed_q16, u8 width)
        : sprite(world->GetEventScrollingSpriteArchive(), animation, world, 6, 29, false),
          x_q16(x_q16), y(y), speed_q16(speed_q16), width(width),
          draw_on_next_call(true) {}
};

// Only count records are live; unused capacity owns no graphics resources.
struct EventScrollingSprites {
    enum { CAPACITY = 5 };
    u32 count;
    u32 storage[CAPACITY * sizeof(EventScrollingSprite) / sizeof(u32)];

    EventScrollingSprites(GameObject * world, bool new_year_sunrise);
    EventScrollingSprite * Data() { return reinterpret_cast<EventScrollingSprite *>(storage); }
    EventScrollingSprite * End()
    {
        return reinterpret_cast<EventScrollingSprite *>(storage) + count;
    }
    void Push(EventScrollingSprite const & sprite);
    ~EventScrollingSprites()
    {
        EventScrollingSprite * last = End();
        EventScrollingSprite * first = Data();
        while (first != last) {
            first->~EventScrollingSprite();
            ++first;
        }
    }
};

struct EntityStarSparkles {
    enum { CAPACITY = 5 };
    u32 count;
    u32 storage[CAPACITY * sizeof(GameSceneIndexedSprite) / sizeof(u32)];
    bool complete[CAPACITY];

    GameSceneIndexedSprite * Data() { return reinterpret_cast<GameSceneIndexedSprite *>(storage); }
    GameSceneIndexedSprite * End()
    {
        return reinterpret_cast<GameSceneIndexedSprite *>(storage) + count;
    }
    inline EntityStarSparkles(GameObject * world);
    inline void Push(GameSceneIndexedSprite const & sprite);
    ~EntityStarSparkles()
    {
        destroy_ptrs(Data(), End());
    }
};

#pragma interface "world_prop_entities.hh"

enum CoopEggEntitySlot
{
    COOP_EGG_ENTITY_SLOT_1 = 76,
    COOP_EGG_ENTITY_SLOT_2,
    COOP_EGG_ENTITY_SLOT_3,
    COOP_EGG_ENTITY_SLOT_4,
    COOP_EGG_ENTITY_SLOT_5,
    COOP_EGG_ENTITY_SLOT_6,
    COOP_EGG_ENTITY_SLOT_7,
    COOP_EGG_ENTITY_SLOT_8,
};

struct CoopEggEntity;

struct CoopEggVisualController : EntityVisualController {
    CoopEggVisualController(CoopEggEntity * entity);
    virtual void Update();
    virtual void Draw(EntityDrawContext const & context);

    GameSceneGroupSprite sprite;
};

struct CoopEggEntity : AEntity {
    // The world passes the Location at the beginning of Coop::Egg.
    CoopEggEntity(GameObjectBase * world, Location const & location);
    virtual Box GetBox() const;
    virtual EntityVisualController * CreateVisualController();
};


// Retained world factories allocate 0x18 bytes; growing the type requires
// updating those actual allocation sites, not just relocating its methods.

struct Product;

struct ShippingBasketEntity;

struct ShippingBasketVisualController : EntityVisualController {
    ShippingBasketVisualController(ShippingBasketEntity * entity);
    virtual void Update();
    virtual void Draw(EntityDrawContext const & context);

    void StartItemBounce();

    GameSceneGroupSprite sprite;
    u8 bounce_countdown;
};

struct ShippingBasketEntity : AEntity {
    ShippingBasketEntity(GameObject * world, ShippingBasketContents * contents);
    virtual ~ShippingBasketEntity();
    virtual Box GetBox() const;
    virtual EntityVisualController * CreateVisualController();

    void AppendItem(Product const & product);
    bool IsFull() const;
    static Box GetBoxAt(i32 x, i32 y);
    ShippingBasketContents * contents;
};


// The retained world factory allocates 0x1C bytes. Native drawing and item
// insertion still access the verified fields directly.

struct DogBallEntity;

struct DogBallVisualController : EntityVisualController {
    DogBallVisualController(DogBallEntity * entity);
    virtual void Update();
    virtual void Draw(EntityDrawContext const & context);

    void SetAnimation(u32 index);

    GameSceneIndexedSprite sprite;
};

struct DogBallEntity : AEntity {
    enum {
        THROW_HEIGHT_Q16 = 21 << 16,
        THROW_VELOCITY_Q16 = 3 << 16,
        GRAVITY_Q16 = 18339,
        TRAVEL_Q16 = 116508,
        PROBE_DISTANCE_PIXELS = 32,
        TERRAIN_TILE_SHIFT = 16 + 3,
    };

    // Each carried animation has four facing directions.
    enum {
        CARRIED_IDLE = 21,
        CARRIED_WALK = 25,
        CARRIED_RUN = 29,
        CARRIED_GROUP_3 = 33,
        CARRIED_GROUP_4 = 37,
        CARRIED_GROUP_5 = 41,
        CARRIED_JUMP = 45,
        NOT_CARRIED = 49,
    };

    DogBallEntity(GameObject * world, Location * saved_location);
    virtual ~DogBallEntity();
    virtual Box GetBox() const;
    virtual void Update(EntityUpdateContext const & context);
    virtual void UpdateWhileSuspended(EntityUpdateContext const & context);
    virtual EntityVisualController * CreateVisualController();

    void Throw(u32 direction);
    bool IsInFlight() const;
    bool IsCarried() const;
    void UpdateFlight();
    i32 GetHeight() const;
    void SetCarriedPosition(i32 x_q16, i32 y_q16, u32 dog_animation, u32 direction);
    void UpdateCarriedAnimation(u32 dog_animation, u32 direction);
    void StopBeingCarried();

    /* +18 */ Location * saved_location;
    /* +1C */ i32 height_q16;
    /* +20 */ i32 vertical_velocity_q16;
    /* +24 */ u8 throw_direction;
    /* +25 */ bool in_flight;
    /* +26 */ bool carried;
    /* +28 */ u16 animation;
};


// The retained world factory allocates 0x2C bytes. The native constructor
// leaves velocity/direction untouched until Throw initializes them.

struct EntityEventEffectHost : AEntity {
    EntityEventEffectHost(GameObject * world, GameEventState * event_state);
    virtual EntityVisualController * CreateVisualController();

    GameEventState * event_state;
};

struct EntityEventEffectController : EntityVisualController {
    EntityEventEffectController(EntityEventEffectHost * host);
    virtual void Update();
    virtual void Draw(EntityDrawContext const & context);

    SmartPtr<MoonViewingEffectState> moon;
    SmartPtr<NewYearSunriseEffectState> sunrise;
    SmartPtr<EntityStarSparkles> sparkles;
    SmartPtr<EventScrollingSprites> scrolling_sprites;
};


extern "C" void CreateEntityNewYearSunriseEffect(AEntity * entity);
extern "C" void PlayEntityNewYearSunriseEffect(AEntity * entity);
extern "C" bool IsEntityNewYearSunriseEffectComplete(AEntity * entity);
extern "C" void DestroyEntityNewYearSunriseEffect(AEntity * entity);
extern "C" void PlayEntityStarSparkleEffect(AEntity * entity);
extern "C" bool HasEntityStarSparkleEffect(AEntity * entity);

extern "C" void CreateControllerNewYearSunriseEffect(EntityEventEffectController & controller);
extern "C" void PlayControllerNewYearSunriseEffect(EntityEventEffectController & controller);
extern "C" bool IsControllerNewYearSunriseEffectComplete(EntityEventEffectController & controller);
extern "C" void DestroyControllerNewYearSunriseEffect(EntityEventEffectController & controller);
extern "C" void PlayControllerStarSparkleEffect(EntityEventEffectController * controller);
extern "C" bool HasControllerStarSparkleEffect(EntityEventEffectController * controller);

// Retained native factories still use the verified 0x1C/0x18/0x14C sizes;
// changing these object layouts also requires updating their allocation sites.

// These retained member implementations follow the ordinary entity methods.
// The old frontend emits implemented inline members in reverse definition order.





// The native coordinate records are only halfword-aligned.
struct EntityEventSparklePosition {
    u16 x ALIGN(2);
    u16 y ALIGN(2);
} PACKED;

extern "C" EntityEventSparklePosition const gEntityEventSparklePositions[];
extern "C" u8 const gEntityEventScrollingHeights[];
extern "C" u32 const gEntityEventScrollingSpeeds[];
// Each record selects one normal/sunrise animation pair and a byte width.
// The remaining bytes are not read by the recovered construction path.
struct EntityEventScrollingSpriteType {
    u16 normal_animation;
    u16 sunrise_animation;
    u8 width;
    u8 scrolling_sprite_unknown_4;
    u16 scrolling_sprite_unknown_5;
};

extern "C" EntityEventScrollingSpriteType const gEntityEventScrollingSpriteTypes[];


extern "C" char const gCppRuntimeError_EntityUiThird[];

#endif // WORLD_PROP_ENTITIES_HH
