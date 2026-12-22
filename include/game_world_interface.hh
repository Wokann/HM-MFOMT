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

EXTERN_C_END

#endif // GAME_WORLD_INTERFACE_HH
