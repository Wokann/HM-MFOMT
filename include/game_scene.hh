#ifndef GAME_SCENE_HH
#define GAME_SCENE_HH

#include "scene.hh"

// Memorial pieces are assembled by this scene and its save-image helper.
extern char const gText_AnimalMemorial_LineBreak[];
extern char const gText_AnimalMemorial_Continue[];
extern char const gText_AnimalMemorial_PageBreak[];
extern char const gText_AnimalMemorial_Header[];
extern char const gText_AnimalMemorial_FarmSuffix[];
extern char const gText_AnimalMemorial_PassedAway[];
#if defined(REGION_JP)
extern char const gText_AnimalMemorial_NamesIntro[];
#endif
extern char const gText_AnimalMemorial_PrayerIntro[];
#if defined(REGION_US)
extern char const gText_AnimalMemorial_PrayerSubject[];
#endif
extern char const gText_AnimalMemorial_PrayerEnding[];
#if defined(REGION_JP)
extern char const gText_AnimalMemorial_PassedNaturalLife[];
#elif defined(REGION_US)
extern char const gText_AnimalMemorial_Header_2[];
extern char const gText_AnimalMemorial_FarmSuffix_2[];
extern char const gText_AnimalMemorial_PrayerIntro_2[];
extern char const gText_AnimalMemorial_HappyLife[];
extern char const gText_AnimalMemorial_NaturalDeathBlessing[];
#endif

struct GameSceneState;
struct GameStateSaveImage;
// The town-map return packet stores a byte flag, a 16-bit map field and
// signed coordinates. Its natural padding remains untouched when unused.
struct GameSceneTownMapSelection {
    bool has_selection;
    u32 map : 16;
    i16 x;
    i16 y;
};

// The return transition and the native GameScene constructor copy this whole
// three-word record. Shop commands initialize only kind.
struct GameSceneResumeRequest {
    i32 kind;
    union {
        u8 unk_04[8];
        GameSceneTownMapSelection town_map_selection;
        i32 gamecube_link_result;
        bool harvest_sprite_minigame_succeeded;
        bool chicken_festival_won;
        i32 festival_animal_index;  // Original livestock slot, or -1 on cancellation.
    };

    // The returning scene writes the payload for its request kind.
    GameSceneResumeRequest() {}
    explicit GameSceneResumeRequest(i32 value) : kind(value) {}
    GameSceneResumeRequest(GameSceneResumeRequest const & other)
    {
        *this = other;
    }

};

struct GameSceneScriptRequest;
struct GameSceneBgmSettings;
struct GameSceneSongPlayerPool;
struct GameTime;
struct RucksackItem;
struct FishingCatchResult;
struct HardwareSpriteBufferState;

#pragma interface "game_scene.hh"

struct GameScene : AScene {
    GameScene(GameStateSaveImage * image, GameSceneResumeRequest const & request);
#if defined(REGION_US)
    explicit GameScene(GameStateSaveImage * image);
#endif
    virtual ~GameScene();
    virtual SceneTransitionOwner Run();

    GameSceneState * state;
};

EXTERN_C

void UpdateGameSceneHardwareFrame(GameSceneState * state, HardwareSpriteBufferState * buffer);

EXTERN_C_END

#endif // GAME_SCENE_HH
