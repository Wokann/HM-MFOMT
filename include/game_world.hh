#ifndef GAME_WORLD_HH
#define GAME_WORLD_HH

#include "game_world_interface.hh"
#include "game_object.hh"

#pragma interface "game_world.hh"

struct GameSceneWorld : GameObject {
    virtual ~GameSceneWorld();
    virtual void Update(GameObjectUpdateContext const & input);
    virtual void Draw(GameObjectDrawContext const & context);
    virtual u32 vfunc_14();
    virtual i32 GetCameraX();
    virtual i32 GetCameraY();
    virtual void SetCameraPosition(i32 x, i32 y);
    virtual void PanCameraTo(i32 x, i32 y, u32 speed);
    virtual bool IsCameraMovementComplete();
    virtual i32 GetMapPixelWidth(u32 map_id);
    virtual i32 GetMapPixelHeight(u32 map_id);
    virtual MapTerrainView GetMapTerrain(u32 map_id);
    virtual void vfunc_38(u32 entity_id);
    virtual void RemoveEntity(u32 index);
    virtual AEntity * GetEntity(u32 id);
    virtual AEntity * GetEntity(u32 id) const;
    virtual u32 ClaimSpritePaletteResource(i32 kind);
    // Resource byte +0x81 is cleared; its complete role remains unknown.
    virtual void ClearSpritePaletteResourceFlag(u32 index);
    virtual i32 GetSpritePaletteBank(u32 index);
    // The final byte is retained by the resource; its role remains unknown.
    virtual void SetSpritePaletteColors(u16 const * colors, u32 palette_resource, u8 apply_environment_tint);
    virtual EntityAuxiliarySprites * GetEntityAuxiliarySprites();
    virtual IndexedResourceArchive * GetTelevisionProgramArchive();
    virtual IndexedResourceArchive * GetFireplaceSpriteArchive();
    virtual IndexedResourceArchive * GetObjectIconArchive();
    virtual IndexedResourceArchive * GetActorAnimationArchive();
    virtual IndexedResourceArchive * GetEmotionBubbleArchive();
    virtual IndexedResourceArchive * GetNewYearSunriseArchive();
    virtual IndexedResourceArchive * GetMoonViewingArchive();
    virtual IndexedResourceArchive * GetEventStarSparkleArchive();
    virtual IndexedResourceArchive * GetEventScrollingSpriteArchive();
    virtual void StartShipmentBoxDepositAnimation();
    virtual void PrepareClockMenuTransition();
    virtual void RestoreAfterClockMenu();
    virtual void PrepareCookingMenuTransition();
    virtual void RestoreAfterCookingMenu();
    virtual void PrepareRecipeMenuTransition();
    virtual void RestoreAfterRecipeMenu();
    virtual void RefreshBarnFeedTrough(i32 trough);
    virtual void RefreshChickenFeedTrough(i32 trough);
    virtual i32 RemoveRecordPlayerAlbum();
    virtual i32 SwapRecordPlayerAlbum(i32 article);
    virtual void RefreshChickenCoopIncubator(i32 incubator);
    virtual bool IsTimePaused() const;
    virtual void ChangeMap(Location const & location, bool update_audio);
    virtual void RefreshMapTimeOfDayPalette();
    virtual void AdvanceClockTo(GameTime const & time);
    virtual u32 DigFarmSoil(Location const & location);
    virtual bool UseHammerAtLocation(Location const & location, u32 level);
    virtual bool DigMineSoil(Location const & location, u32 & item_code);
    virtual bool BreakMineRock(Location const & location, u32 & item_code);
    virtual bool UseAxeAtLocation(Location const & location, u32 level);
    virtual bool UseSickleAtLocation(Location const & location);
    virtual u32 vfunc_D8(Location const & location);
    virtual void vfunc_DC(Location const & location, i32 id);
    virtual void vfunc_E0(Location const & location, RucksackItem & output);
    virtual void PlaceFarmPlotArticle(Location const & location, Article const & article);
    virtual FarmPlotArticlePlacement CheckFarmPlotArticlePlacement(Location const & location, Article const & article);
    virtual bool vfunc_EC(u32 map_id, u32 level);
    virtual bool vfunc_F0(u32 map_id, u32 level);
    virtual void vfunc_F4();
    virtual void SpawnPendingFarmMoles();
    virtual void RedrawRucksackShelfAfterPurchase();
    virtual void RedrawBlueFeatherShelfAfterPurchase();
    virtual void vfunc_104();
    virtual bool GrazeNearestMatureGrass(Vec2 const & position);
    virtual void OpenDoor(i32 door_index);
    virtual void CloseDoor(i32 door_index);
    virtual void vfunc_114();
    virtual void SetTelevisionProgram(i32 program);
    virtual void EndTelevisionProgram();
    virtual bool CanLeaveFootprints(Location const & location);
    virtual void SuspendUpdates();
    virtual void ResumeUpdates();
    // Separate native bridges dispatch to the non-const and const GetEntity slots.
    virtual AEntity * vfunc_12C(u32 id);
    virtual AEntity * vfunc_130(u32 id);
    virtual u32 FindNearestOverlappingEntitySlot(Location const & location, Box const & bounds);
    virtual void RecoverWorldEntitiesForNewDay();
    virtual void QueueDogBallRemoval(u8 missing_terrain);
    virtual void QueueScript(GameSceneScriptRequest const & request, i32 queue_kind);
    virtual GameStateClock const * GetClock();
    virtual u32 GetDefaultAudioSequence();
    virtual GameSceneSongPlayerPool & GetSongPlayerPool();
    virtual void LightFireplaceAtLocation(i32 map);
    virtual void SetVaseArticleId(i32 article);
    virtual u32 ShowItemLanding(Location const & location, RucksackItem const & item);
    virtual void ShipProduct(Product const & product);
    virtual void CreateEventIcon(i32 slot, i32 x, i32 y, i32 layer, u16 icon_id);
    virtual void RemoveEventIcon(i32 slot);
};

struct FieldPlot;
struct Farm;
struct FieldItemState;
struct GameSceneFieldItemToolResult {
    enum Kind {
        KIND_BRANCHES = 4,
        KIND_LARGE_STONE = 6,
        KIND_STUMP = 7,
        KIND_HUGE_STONE = 9,
    };

    GameSceneFieldItemToolResult() : removed(false), rejected(true) {}

    bool removed;
    i32 kind;
    i32 x;
    i32 y;
    bool rejected;
};

EXTERN_C
i32 GetLargeFieldPlotQuadrant(FieldPlot const & plot);
u32 GetLargeFieldPlotObstacleKind(FieldPlot const & plot);
bool ApplyToolHitToFieldItem(Farm & farm, FieldItemState & items, u32 index, i32 season,
    i32 power, bool hammer, GameSceneFieldItemToolResult & result);
EXTERN_C_END

// Transfer from the factory's concrete world slot to the base-world owner.
struct GameSceneWorldOwnerTransfer {
    GameSceneWorld *& source;
    GameObject * value;

    GameSceneWorldOwnerTransfer(GameSceneWorld *& input, GameObject * world)
        : source(input), value(world)
    {
        // Cache the base pointer before releasing the concrete source slot.
        input = nullptr;
    }

    GameObject * release() const
    {
        return value;
    }
};

// Own the complete native world. Return adoption clears the source slot
// through its eight-byte transfer record; assignment to the base owner uses
// the separate transfer contract above.
struct GameSceneWorldInstanceTransfer {
    GameSceneWorld *& source;
    GameSceneWorld * value;

    GameSceneWorldInstanceTransfer(GameSceneWorld *& input, GameSceneWorld * world)
        : source(input), value(world) {}

    GameSceneWorld * release() const
    {
        GameSceneWorld * world = value;
        source = nullptr;
        return world;
    }
};

struct GameSceneWorldInstanceOwner {
    GameSceneWorld * value;

    explicit GameSceneWorldInstanceOwner(GameSceneWorld * input = nullptr) : value(input) {}
    GameSceneWorldInstanceOwner(GameSceneWorldInstanceOwner & other) : value(other.value)
    {
        other.value = nullptr;
    }

    GameSceneWorldInstanceOwner(GameSceneWorldInstanceTransfer input) : value(input.release()) {}
    operator GameSceneWorldInstanceTransfer()
    {
        return GameSceneWorldInstanceTransfer(value, value);
    }

    ~GameSceneWorldInstanceOwner() { delete value; }

    operator GameSceneWorldOwnerTransfer()
    {
        GameSceneWorld * world = value;
        return GameSceneWorldOwnerTransfer(value, world);
    }
};

#endif // GAME_WORLD_HH
