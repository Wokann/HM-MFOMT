#ifndef INTRO_SCENE_HH
#define INTRO_SCENE_HH

#include "intro_scene_resource_size.hh"

#if defined(LANGUAGE_JP)
#define INTRO_SCENE_RESOURCE_MINIMUM 0x6B00
#define INTRO_SCENE_REPEAT_8(step) step step step step step step step step
#elif defined(LANGUAGE_US)
#define INTRO_SCENE_RESOURCE_MINIMUM 0x6A00
#endif

// Keep the original storage unless a larger archive needs more space.
#if INTRO_SCENE_RESOURCE_BYTES > INTRO_SCENE_RESOURCE_MINIMUM
#define INTRO_SCENE_RESOURCE_CAPACITY ((INTRO_SCENE_RESOURCE_BYTES + 3) & ~3)
#else
#define INTRO_SCENE_RESOURCE_CAPACITY INTRO_SCENE_RESOURCE_MINIMUM
#endif

#include "prelude.h"
#include "scene.hh"
#include "hardware_sound.hh"
#include "hardware_context.hh"
#include "obj_tile_pool.hh"
#include "obj_palette_pool.hh"
#include "resource_handle.hh"

struct HardwareCoreState;

struct IntroSceneUnpackedResources
{
    u8 bytes[INTRO_SCENE_RESOURCE_CAPACITY];
    void Initialize(u8 const * source);
};

union IntroSceneResourceFlags
{
    // Native frame updates store the complete returned word. Consumers test
    // its low-byte fields; signed group/wrap flags read as zero or minus one.
    u32 raw;
    struct {
        u8 entry_advanced : 1;
        i8 group_changed : 1;
        i8 wrapped : 1;
        u8 : 5;
    } bits;
};


enum IntroResourceIndex {
    INTRO_RESOURCE_PLAYER = 0,
    INTRO_RESOURCE_DOG = 1,
    INTRO_RESOURCE_HORSE = 2,
    INTRO_RESOURCE_COW = 3,
    INTRO_RESOURCE_SHEEP = 4,
    INTRO_RESOURCE_LEFT_CHICKEN = 5,
    INTRO_RESOURCE_RIGHT_CHICKEN = 6,
    INTRO_RESOURCE_SHADOW = 7,
    INTRO_RESOURCE_LOGO = 8,
    INTRO_RESOURCE_SUBTITLE = 9,
    INTRO_RESOURCE_NEW_GAME = 10,
    INTRO_RESOURCE_CONTINUE = 11,
    INTRO_RESOURCE_COPYRIGHT = 12,
    INTRO_RESOURCE_CURSOR = 13,
    INTRO_RESOURCE_COUNT,
};

enum IntroRunState {
    INTRO_RUN_SPLASH = 0,
    INTRO_RUN_TITLE = 1,
};

enum IntroTiming {
    INTRO_SPLASH_HOLD_FRAMES = 120,
    INTRO_LOOK_AROUND_FRAMES = 90,
    INTRO_FACE_DOWN_FRAMES_LEFT = 60,
    INTRO_FACE_RIGHT_FRAMES_LEFT = 30,
    INTRO_CELEBRATION_FRAMES = 60,
    INTRO_MENU_INITIAL_TIMEOUT = 2340,
    INTRO_MENU_MOVE_TIMEOUT = 1800,
    INTRO_MENU_CONFIRM_FRAMES = 60,
};

enum IntroPhase {
    INTRO_PHASE_SPLASH_FADE_IN = 0,
    INTRO_PHASE_SPLASH_HOLD = 1,
    INTRO_PHASE_SPLASH_FADE_OUT = 2,
    INTRO_PHASE_TITLE_FADE_IN = 3,
    INTRO_PHASE_PLAYER_ENTRANCE = 4,
    INTRO_PHASE_LOOK_AROUND = 5,
    INTRO_PHASE_WHISTLE = 6,
    INTRO_PHASE_DOG_ENTRANCE = 7,
    INTRO_PHASE_CELEBRATE = 8,
    INTRO_PHASE_DROP_LOGO = 9,
    INTRO_PHASE_ZOOM_LOGO = 10,
    INTRO_PHASE_SKIP_ANIMATION = 11,
    INTRO_PHASE_PREPARE_MENU = 12,
    INTRO_PHASE_SELECT_OPTION = 13,
    INTRO_PHASE_CONFIRM_OPTION = 14,
    INTRO_PHASE_START_FADE_OUT = 15,
    INTRO_PHASE_WAIT_FADE_OUT = 16,
};

enum IntroDogBarkState {
    INTRO_BARK_IDLE = 0,
    INTRO_BARK_START = 1,
    INTRO_BARK_REPEAT = 2,
    INTRO_BARK_FINISH = 3,
};

enum IntroLivestockMotion {
    INTRO_LIVESTOCK_IDLE = 0,
    INTRO_LIVESTOCK_APPROACH = 1,
    INTRO_LIVESTOCK_SETTLE = 2,
};

enum IntroChickenMotion {
    INTRO_CHICKENS_HIDDEN = 0,
    INTRO_CHICKENS_SPREAD = 1,
    INTRO_CHICKENS_CONVERGE = 2,
    INTRO_CHICKENS_LAND = 3,
    INTRO_CHICKENS_WAIT = 4,
    INTRO_CHICKENS_IDLE = 5,
    INTRO_CHICKENS_SKIP_TO_LANDING = 9,
};

enum IntroShadowType {
    INTRO_SHADOW_SMALL_ANIMAL = 0,
    INTRO_SHADOW_DEFAULT = 1,
    INTRO_SHADOW_LIVESTOCK = 2,
};

enum IntroMenuChoice {
    INTRO_MENU_NEW_GAME = 0,
    INTRO_MENU_CONTINUE = 1,
};

struct IntroSceneResourceState
{
    IndexedResourceHandle handle;
    IntroSceneResourceFlags flags;
    // Signed 16.16 pixel coordinates; drawing reads the signed upper half.
    i32 x;
    i32 y;
};

struct IntroSceneHardwareStateHandle : ObjTilePoolOwner
{
    u32 handle;

    ~IntroSceneHardwareStateHandle()
    {
        ReleaseObjTileHandle(this, handle);
    }
};

struct IntroSceneHardwarePoolHandle : ObjPalettePoolOwner
{
    u32 handle;

    ~IntroSceneHardwarePoolHandle()
    {
        ReleaseObjPaletteHandle(this, handle);
    }
};


// The intro keeps its current group after the common 28-byte draw prefix.
// The sprite renderer only receives that prefix, not these group ranges.
struct IntroSceneSpriteParameters : IndexedResourceSpriteParameters
{
    IndexedResourceGroupResult group;

    IntroSceneSpriteParameters()
        : IndexedResourceSpriteParameters(),
          group(0, 0, 0, 0, 0, 0, 0, 0) {}
};


#pragma interface "intro_scene.hh"

struct IntroSceneCore;

struct GameIntroScene : AScene
{
    IntroSceneCore * core;
    GameIntroScene();
    virtual ~GameIntroScene();
    virtual SceneTransitionOwner Run();
};

// Unknown animation state and lifetime-owner bytes are not given meanings
// merely because their initialization or their physical extent is known.
struct IntroSceneCore : HardwareContext
{
    // Destruction releases the owned members in reverse order, then the
    // hardware context. Resource handles borrow data.
    HardwareMusicPlayerSlot music_players[2];
    IntroSceneUnpackedResources unpacked_resources;
    IndexedResourceArchive intro_archive;
    IndexedResourceArchive small_archive;
    IndexedResourceArchive actor_archive;
    IntroSceneResourceState resources[INTRO_RESOURCE_COUNT];
    // Resource 9 follows resource 8's OBJ tiles: initialization stores the
    // first upload's byte count / 32, and drawing uses it as the tile index.
    // Preserve the following untouched bytes; the native store is a halfword.
    i16 resource9_tile_index;
    u8 intro_unknown_before_sprite_matrix[2];
    // The frame renderer writes these four signed coefficients to OAM
    // matrix 0. The sequence changes its diagonal from 0x400 to 0x100.
    IndexedResourceSpriteMatrix sprite_matrix;
    i8 chicken_motion;
    i8 title_option_count;
    i8 menu_choice;
    ObjTilePoolOwner state_reservation;
    ObjPalettePoolOwner pool_reservation;
    IntroSceneHardwareStateHandle player_tiles;
    IntroSceneHardwarePoolHandle player_palette;
    IntroSceneHardwareStateHandle horse_tiles;
    IntroSceneHardwarePoolHandle horse_palette;
    IntroSceneHardwareStateHandle cow_tiles;
    IntroSceneHardwarePoolHandle cow_palette;
    IntroSceneHardwareStateHandle sheep_tiles;
    IntroSceneHardwareStateHandle dog_tiles;
    IntroSceneHardwarePoolHandle dog_palette;
    IntroSceneHardwareStateHandle chicken_tiles;
    IntroSceneHardwarePoolHandle sheep_chicken_palette;
    IntroSceneHardwareStateHandle small_animal_shadow_tiles;
    IntroSceneHardwareStateHandle default_shadow_tiles;
    IntroSceneHardwareStateHandle livestock_shadow_tiles;
    IntroSceneHardwarePoolHandle shadow_palette;
    IntroSceneHardwareStateHandle new_game_tiles;
    IntroSceneHardwareStateHandle continue_tiles;
    IntroSceneHardwarePoolHandle menu_palette;
    IntroSceneHardwareStateHandle copyright_tiles;
    IntroSceneHardwarePoolHandle copyright_palette;
    IntroSceneHardwareStateHandle cursor_tiles;
    IntroSceneHardwarePoolHandle cursor_palette;
    u32 run_state;
    i32 startup_hold_frames;
    u16 background_scroll_x;
    i16 startup_phase;
};



struct IntroNameEntryTransition : SceneTransition
{
    virtual SceneOwner CreateScene();
};

struct IntroMenuTransition : SceneTransition
{
    virtual SceneOwner CreateScene();
};

EXTERN_C

extern u8 const * const gIntroSceneStartupBgTilemaps[4];
extern char const gCppRuntimeError_IntroSceneStartup[];

IntroSceneCore * ConstructIntroSceneCore(void * core);
void StartIntroSceneCore(IntroSceneCore * core);
void InitializeIntroSceneBackground(IntroSceneCore * core);
int RunIntroSceneSequence(IntroSceneCore * core);
// Upload the opening sequence's tilemaps, tiles, and palettes.
void InitializeIntroSceneSequenceResources(IntroSceneCore * core);
// Update resource playback, refresh changed OBJ data through the DMA queue,
// and submit the opening scene's sprites. JP also submits resource 9.
void RenderIntroSceneFrame(IntroSceneCore * core);
void SubmitIntroSceneShadow(IntroSceneCore * core, int x, int y, int shadow_type);
SceneTransitionOwner RunIntroSceneCore(IntroSceneCore * core);

EXTERN_C_END

#endif // INTRO_SCENE_HH
