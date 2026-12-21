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

    void SetEntityPosition(u32 id, i32 x, i32 y, u32 facing);
    void RelocateEntityToMap(i32 entity_id, u32 map, i32 x, i32 y, u32 facing);
    i32 GetEntityX(u32 id);
    i32 GetEntityY(u32 id);
    void SetEntityFacing(u32 id, u32 facing);
    u32 GetEntityFacing(u32 id);
    u32 GetEntityMapId(u32 id);
    void SetEntitySpritePriority(u32 id, u32 priority);
    void MoveEntityXTo(u32 id, u32 target, i32 speed_q16);
    void MoveEntityYTo(u32 id, u32 target, i32 speed_q16);
    void WaitForEntityMovement(u32 id);
    void SetEntityAnimation(u32 id, u32 animation);
    void IgnoreScriptArgument(i32 unused_value);
    void MoveEntityOffMap(u32 id);
    void ShowHarvestSpriteEffectAtOffset(u32 id, i32 delta_x, i32 delta_y);
    void ShowEntityEmote(u32 id, u32 effect, u32 persistent);
    void HideEntityEmote(u32 id);
    void SetEntityAuxRenderProfile(u32 id, u32 profile);
    void ChangeMap(u32 map, i32 x, i32 y);
    void PanCameraTo(i32 x, i32 y, u32 speed);
    void WaitForCameraMovement();
    void PlayBGM(i32 mode, u32 sequence, GameSceneBgmSettings const & settings);
    void StopBGM();
    void PlaySoundSequence(i32 mode, u32 sequence);
    void StopAllSoundSequences();
    void OpenTalkWindow();
    void OpenTalkWindowWithoutPortrait();
    void ClearTalkWindowAndHud();
    void CloseTalkWindow();
    void ShowTalkMessage(char const * text, u32 rate);
    void TalkTelevisionMessage(char const * text);
    void TalkSetNameplateCharacter(u32 id);
    void TalkSetNameplateText(char const * text);
    void TalkClearNameplate();
    void TalkSetPortrait(u32 id);
    void TalkClearPortrait();
    void TalkShowHeartIndicator(u32 id);
    void TalkHideHeartIndicator();
    void ShowTalkPromptChoices(char const * prompt, char const * first, char const * second,
        char const * third, char const * fourth);
    void ShowTalkChoices(char const * first, char const * second, char const * third,
        char const * fourth, char const * fifth, char const * sixth);
    void FadeScreen(u32 style, i32 speed, bool fade_out, bool call_scene_hook);
    void TextVariableSetNumber(u32 slot, i32 value);
    void TextVariableSetString(u32 slot, char const * text);
    void TextVariableSetNumberFieldWidth(u32 slot, i32 value, u32 width);
    void JumpToScript(i32 script_id, i32 context_value);
    void QueueScript(GameSceneScriptRequest const & request, i32 queue_kind);
    void WaitFrames(i32 frames);
};

EXTERN_C

void UpdateGameSceneHardwareFrame(GameSceneState * state, HardwareSpriteBufferState * buffer);

EXTERN_C_END

#endif // GAME_SCENE_HH
