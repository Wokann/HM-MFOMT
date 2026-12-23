#ifndef SCENE_MINIGAMES_HH
#define SCENE_MINIGAMES_HH

#include "scene.hh"
#include "gbaio.h"

enum HarvestSpriteMinigameVariant {
    SPRITE_GAME_STAID,
    SPRITE_GAME_TIMID,
    SPRITE_GAME_NAPPY,
    SPRITE_GAME_BOLD,
    SPRITE_GAME_CHEF,
    SPRITE_GAME_AQUA,
    SPRITE_GAME_HOGGY,
    SPRITE_GAME_VARIANT_COUNT,
};

enum HarvestSpriteMinigamePhase {
    SPRITE_GAME_INSTRUCTIONS = 0,
    SPRITE_GAME_TARGET_SCORE = 1,
    SPRITE_GAME_WAIT_FOR_START = 2,
    SPRITE_GAME_PLAYING = 3,
    SPRITE_GAME_RESULTS = 4,
    SPRITE_GAME_EXIT = 5,
};

enum HarvestSpriteResultPhase {
    SPRITE_GAME_BEFORE_SUMMARY = 0,
    SPRITE_GAME_COUNT_SCORES = 1,
    SPRITE_GAME_SHOW_BANNER = 2,
    SPRITE_GAME_WAIT_FOR_EXIT = 3,
};

enum HarvestSpritePauseState {
    SPRITE_GAME_RUNNING = 0,
    SPRITE_GAME_PAUSED = 1,
};

enum {
    SPRITE_GAME_FRAMES_PER_SECOND = 60,
    SPRITE_GAME_ROUND_PALETTE = 3,
    SPRITE_GAME_ANIMATION_STRIDE = 84,
    SPRITE_GAME_PLAYBACK_DELTA = 256,
    SPRITE_GAME_BLEND_STEP = 0x889,
    SPRITE_GAME_RESULT_KEYS = A_BUTTON | START_BUTTON,
};

struct HarvestSpriteInstructionPortraitOrder {
    u32 by_sprite_variant[SPRITE_GAME_VARIANT_COUNT];
};

struct GameStateSaveImage;
#pragma interface "scene_minigames_lifetimes.cc"

// This scene runs the entered chicken through the contest and resumes the
// original world scene.
struct ChickenFestivalContestScene : AScene {
    inline ChickenFestivalContestScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneTransitionOwner Run();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct HarvestSpriteAnimalCareScene : AScene {
    inline HarvestSpriteAnimalCareScene(SceneTransitionOwner next, GameStateSaveImage * image, i32 id);
    virtual ~HarvestSpriteAnimalCareScene();
    virtual SceneTransitionOwner Run();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 sprite_id;
};

struct HarvestSpriteHarvestingScene : AScene {
    inline HarvestSpriteHarvestingScene(SceneTransitionOwner next, GameStateSaveImage * image, i32 id);
    virtual ~HarvestSpriteHarvestingScene();
    virtual SceneTransitionOwner Run();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 sprite_id;
};

struct HarvestSpriteWateringScene : AScene {
    inline HarvestSpriteWateringScene(SceneTransitionOwner next, GameStateSaveImage * image, i32 id);
    virtual ~HarvestSpriteWateringScene();
    virtual SceneTransitionOwner Run();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 sprite_id;
};

#pragma interface "scene_minigames.cc"

// These inline entries belong to the earlier scene implementation.

inline ChickenFestivalContestScene::ChickenFestivalContestScene(
    SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline HarvestSpriteAnimalCareScene::HarvestSpriteAnimalCareScene(
    SceneTransitionOwner next, GameStateSaveImage * image, i32 id)
    : continuation(next), save(image), sprite_id(id) {}

inline HarvestSpriteAnimalCareScene::~HarvestSpriteAnimalCareScene() {}

inline HarvestSpriteHarvestingScene::HarvestSpriteHarvestingScene(
    SceneTransitionOwner next, GameStateSaveImage * image, i32 id)
    : continuation(next), save(image), sprite_id(id) {}

inline HarvestSpriteHarvestingScene::~HarvestSpriteHarvestingScene() {}

inline HarvestSpriteWateringScene::HarvestSpriteWateringScene(
    SceneTransitionOwner next, GameStateSaveImage * image, i32 id)
    : continuation(next), save(image), sprite_id(id) {}

inline HarvestSpriteWateringScene::~HarvestSpriteWateringScene() {}

#endif // SCENE_MINIGAMES_HH
