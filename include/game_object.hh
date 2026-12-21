#ifndef GAME_OBJECT_HH
#define GAME_OBJECT_HH

#include "prelude.h"
#include "map_terrain.hh"
#include "resource_archive.hh"

#pragma interface "game_object.hh"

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

struct MapTerrainView;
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

struct GameObjectBase
{
    virtual ~GameObjectBase() {}
    virtual void Update(GameObjectUpdateContext const & input) = 0;
    virtual void Draw(GameObjectDrawContext const & context) = 0;
    virtual u32 vfunc_14() = 0; // ok, get current map
    virtual i32 GetCameraX() = 0;
    virtual i32 GetCameraY() = 0;
    virtual void SetCameraPosition(i32 x, i32 y) = 0;
    virtual void PanCameraTo(i32 x, i32 y, u32 speed) = 0;
    virtual bool IsCameraMovementComplete() = 0;
    virtual i32 GetMapPixelWidth(u32 map_id) = 0;
    virtual i32 GetMapPixelHeight(u32 map_id) = 0;
    virtual MapTerrainView GetMapTerrain(u32 map_id) = 0;
    virtual void vfunc_38(u32 entity_id) = 0;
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
    virtual void PrepareClockMenuTransition() = 0;
    virtual void RestoreAfterClockMenu() = 0;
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

struct GameObject : GameObjectBase
{
    virtual ~GameObject() {}
    virtual bool IsTimePaused() const = 0;
    virtual void ChangeMap(Location const & location, bool unk) = 0;
    virtual void RefreshMapTimeOfDayPalette() = 0;
};

#endif // GAME_OBJECT_HH
