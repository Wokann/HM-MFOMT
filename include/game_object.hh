#ifndef GAME_OBJECT_HH
#define GAME_OBJECT_HH

#include "prelude.h"
#include "map_terrain.hh"
#include "resource_archive.hh"

#pragma interface "game_object.hh"

// Resource requests are mapped to shared slots or allocated from the scene cache.
// Kind 4 shares the icon slot, but no caller identifies a more specific use.
enum WorldSpritePaletteKind {
    WORLD_PALETTE_PLAYER = 0,
    WORLD_PALETTE_HELD_ITEM = 1,
    WORLD_PALETTE_TOOL_ICON = 2,
    WORLD_PALETTE_WORLD_EFFECT = 3,
    WORLD_PALETTE_SHARED_ICON_4 = 4,
    WORLD_PALETTE_PLAYER_EFFECT = 5,
    WORLD_PALETTE_DOG = 6,
    WORLD_PALETTE_DOG_BALL = 7,
    WORLD_PALETTE_SHIPPING_BASKET = 8,
    WORLD_PALETTE_CHICKEN = 9,
    WORLD_PALETTE_EGG = 10,
    WORLD_PALETTE_SHEEP = 11,
    WORLD_PALETTE_COW = 12,
    WORLD_PALETTE_HORSE = 13,
    WORLD_PALETTE_EMOTION_BUBBLE = 14,
    WORLD_PALETTE_ACTOR_AUXILIARY = 15,
    WORLD_PALETTE_SNOW = 16,
    WORLD_PALETTE_RAIN = 17,
    WORLD_PALETTE_FOOTPRINT = 18,
    WORLD_PALETTE_STAID = 19,
    WORLD_PALETTE_NAPPY = 20,
    WORLD_PALETTE_BOLD = 21,
    WORLD_PALETTE_CHEF = 22,
    WORLD_PALETTE_AQUA = 23,
    WORLD_PALETTE_HOGGY = 24,
    WORLD_PALETTE_TIMID = 25,
    WORLD_PALETTE_MOLE = 26,
    WORLD_PALETTE_DYNAMIC = 27,
    WORLD_PALETTE_STAR_SPARKLE = 28,
    WORLD_PALETTE_EVENT_SCROLL = 29,
    WORLD_PALETTE_HILL_SEASONAL = 30,
    WORLD_PALETTE_WINTER_AND_FIREPLACE = 31,
    WORLD_PALETTE_DEFAULT_ACTOR = 32,
};

// The scene passes one borrowed input-state pointer to its world update.
struct HardwareInputState;
struct GameObjectUpdateContext {
    HardwareInputState * input;
};

// Borrowed hardware state for one native world draw, at offsets 0/4/8/C.
struct HardwareDmaQueue;
struct HardwareDisplayState;
struct HardwareSpriteBufferState;
struct HardwareLinkedList;
struct GameObjectDrawContext {
    HardwareDmaQueue * queue;
    HardwareDisplayState * display;
    HardwareSpriteBufferState * sprites;
    HardwareLinkedList * commands;
};

struct AEntity;
struct AActorEntity;
struct Location;
struct GameStateClock;
struct GameSceneScriptRequest;
struct EntityAuxiliarySprites;
struct GameSceneSongPlayerPool;
struct Product;
struct GameTime;
struct RucksackItem;
struct Article;
struct Vec2;
struct Box;

// Native common interface: 44 table words, including the two metadata slots.
// The world interface extends it to 90 words without adding instance storage.
struct GameObjectBase
{
    virtual ~GameObjectBase() {}
    virtual void Update(GameObjectUpdateContext const & input) = 0;
    virtual void Draw(GameObjectDrawContext const & context) = 0;
    virtual u32 GetCurrentMapId() = 0;
    virtual i32 GetCameraX() = 0;
    virtual i32 GetCameraY() = 0;
    virtual void SetCameraPosition(i32 x, i32 y) = 0;
    virtual void PanCameraTo(i32 x, i32 y, u32 speed) = 0;
    virtual bool IsCameraMovementComplete() = 0;
    virtual i32 GetMapPixelWidth(u32 map_id) = 0;
    virtual i32 GetMapPixelHeight(u32 map_id) = 0;
    virtual MapTerrainView GetMapTerrain(u32 map_id) = 0;
    virtual void RebuildEntity(u32 entity_id) = 0;
    virtual void RemoveEntity(u32 index) = 0;
    virtual AEntity * GetEntity(u32 id) = 0;
    virtual AEntity * GetEntity(u32 id) const = 0;
    virtual u32 ClaimSpritePaletteResource(i32 kind) = 0;
    virtual void ClearSpritePaletteResourceFlag(u32 index) = 0;
    virtual i32 GetSpritePaletteBank(u32 index) = 0;
    virtual void SetSpritePaletteColors(u16 const * colors, u32 palette_resource, u8 apply_environment_tint) = 0;
    virtual EntityAuxiliarySprites * GetEntityAuxiliarySprites() = 0;
    virtual IndexedResourceArchive * GetTelevisionProgramArchive() = 0;
    virtual IndexedResourceArchive * GetFireplaceSpriteArchive() = 0;
    virtual IndexedResourceArchive * GetObjectIconArchive() = 0;
    virtual IndexedResourceArchive * GetActorAnimationArchive() = 0; // actor-animation archive
    virtual IndexedResourceArchive * GetEmotionBubbleArchive() = 0;
    virtual IndexedResourceArchive * GetNewYearSunriseArchive() = 0;
    virtual IndexedResourceArchive * GetMoonViewingArchive() = 0;
    virtual IndexedResourceArchive * GetEventStarSparkleArchive() = 0;
    virtual IndexedResourceArchive * GetEventScrollingSpriteArchive() = 0;
    virtual void StartShipmentBoxDepositAnimation() = 0;
    virtual void PrepareToolChestMenuTransition() = 0;
    virtual void RestoreAfterToolChestMenu() = 0;
    virtual void PrepareCookingMenuTransition() = 0;
    virtual void RestoreAfterCookingMenu() = 0;
    virtual void PrepareRecipeMenuTransition() = 0;
    virtual void RestoreAfterRecipeMenu() = 0;
    virtual void RefreshBarnFeedTrough(i32 trough) = 0;
    virtual void RefreshChickenFeedTrough(i32 trough) = 0;
    virtual i32 RemoveRecordPlayerAlbum() = 0;
    virtual i32 SwapRecordPlayerAlbum(i32 article) = 0;
    virtual void RefreshChickenCoopIncubator(i32 incubator) = 0;
};

enum FarmPlotArticlePlacement
{
    FARM_PLOT_ARTICLE_CAN_PLACE,
    FARM_PLOT_ARTICLE_BLOCKED,
    FARM_PLOT_ARTICLE_OUTSIDE_PLOT
};

struct GameObject : GameObjectBase
{
    virtual ~GameObject() {}
    virtual bool IsTimePaused() const = 0;
    virtual void ChangeMap(Location const & location, bool update_audio) = 0;
    virtual void RefreshMapTimeOfDayPalette() = 0;
    // Script SetGameTime forwards a borrowed packed time at this slot.
    virtual void AdvanceClockTo(GameTime const & time) = 0;
    virtual u32 DigFarmSoil(Location const & location) = 0;
    virtual bool UseHammerAtLocation(Location const & location, u32 level) = 0;
    virtual bool DigMineSoil(Location const & location, u32 & item_code) = 0;
    virtual bool BreakMineRock(Location const & location, u32 & item_code) = 0;
    virtual bool UseAxeAtLocation(Location const & location, u32 level) = 0;
    virtual bool UseSickleAtLocation(Location const & location) = 0;
    virtual u32 WaterFarmSoil(Location const & location) = 0;
    virtual void SowSeedsAt(Location const & location, i32 crop) = 0;
    virtual void PickUpItemAtLocation(Location const & location, RucksackItem & output) = 0;
    virtual void PlaceFarmPlotArticle(Location const & location, Article const & article) = 0;
    virtual FarmPlotArticlePlacement CheckFarmPlotArticlePlacement(Location const & location, Article const & article) = 0;
    virtual bool UseHammerAcrossMap(u32 map_id, u32 level) = 0;
    virtual bool UseAxeAcrossMap(u32 map_id, u32 level) = 0;
    virtual void OnHoeSwingStart() = 0;
    virtual void SpawnPendingFarmMoles() = 0;
    virtual void RedrawRucksackShelfAfterPurchase() = 0;
    virtual void RedrawBlueFeatherShelfAfterPurchase() = 0;
    virtual void RefreshFarmhouseStocking() = 0;
    virtual bool GrazeNearestMatureGrass(Vec2 const & position) = 0;
    virtual void OpenDoor(i32 door_index) = 0;
    virtual void CloseDoor(i32 door_index) = 0;
    virtual void ProcessDailyShippingPickup() = 0;
    virtual void SetTelevisionProgram(i32 program) = 0;
    virtual void EndTelevisionProgram() = 0;
    virtual bool CanLeaveFootprints(Location const & location) = 0;
    virtual void SuspendUpdates() = 0;
    virtual void ResumeUpdates() = 0;
    virtual AEntity * GetInteractionTarget(u32 id) = 0;
    virtual AEntity * ForwardEntityLookup(u32 id) = 0;
    virtual u32 FindNearestOverlappingEntitySlot(Location const & location, Box const & bounds) = 0;
    virtual void RecoverWorldEntitiesForNewDay() = 0;
    // Remove the dog ball on the next world update. Missing terrain skips the water effects.
    virtual void QueueDogBallRemoval(u8 missing_terrain) = 0;
    virtual void QueueScript(GameSceneScriptRequest const & request, i32 queue_kind) = 0;
    virtual GameStateClock const * GetClock() = 0;

    virtual u32 GetDefaultAudioSequence() = 0;
    virtual GameSceneSongPlayerPool & GetSongPlayerPool() = 0;
    virtual void LightFireplaceAtLocation(i32 map) = 0;
    virtual void SetVaseArticleId(i32 article) = 0;
    virtual u32 ShowItemLanding(Location const & location, RucksackItem const & item) = 0;
    virtual void ShipProduct(Product const & product) = 0;
    virtual void CreateEventIcon(i32 slot, i32 x, i32 y, i32 priority, u16 icon_id) = 0;
    virtual void RemoveEventIcon(i32 slot) = 0;

    /* +00 */ // vtable
};



#endif // GAME_OBJECT_HH
