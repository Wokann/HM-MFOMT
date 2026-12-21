#ifndef GAME_SCENE_HH
#define GAME_SCENE_HH

#include "scene.hh"

extern char const gText_AnimalMemorial_LineBreak[];
extern char const gText_AnimalMemorial_Continue[];
extern char const gText_AnimalMemorial_PageBreak[];
extern char const gText_AnimalMemorial_Header[];
extern char const gText_AnimalMemorial_FarmSuffix[];
extern char const gText_AnimalMemorial_PassedAway[];
extern char const gText_AnimalMemorial_NamesIntro[];
extern char const gText_AnimalMemorial_PrayerIntro[];
extern char const gText_AnimalMemorial_PrayerEnding[];
extern char const gText_AnimalMemorial_PassedNaturalLife[];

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
    virtual ~GameScene();
    virtual SceneTransitionOwner Run();

    GameSceneState * state;
};

#endif // GAME_SCENE_HH
