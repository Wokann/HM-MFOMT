#ifndef GAME_WORLD_INTERFACE_HH
#define GAME_WORLD_INTERFACE_HH

#include "prelude.h"

struct GameScene;
struct GameSceneWorld;
struct GameSceneWorldInstanceOwner;
struct GameSceneWorldMap;
struct GameStateSaveImage;
struct IndexedResourceArchive;

EXTERN_C

// Construct the concrete world and its saved-map owner.
GameSceneWorldInstanceOwner CreateGameWorld(GameStateSaveImage * save, GameScene * scene, bool update_audio);

IndexedResourceArchive * GetWorldBeachHouseSpriteArchive(GameSceneWorld & world);
IndexedResourceArchive * GetWorldMapSpriteArchive(GameSceneWorld & world);
IndexedResourceArchive * GetWorldRainArchive(GameSceneWorld & world);
IndexedResourceArchive * GetWorldSnowArchive(GameSceneWorld & world);
GameSceneWorldMap * GetWorldMapPointer(GameSceneWorld & world);
GameSceneWorldMap * GetWorldMapPointer_2(GameSceneWorld & world);

void ClearWorldWeatherEffect(GameSceneWorld & world);

EXTERN_C_END

#endif // GAME_WORLD_INTERFACE_HH
