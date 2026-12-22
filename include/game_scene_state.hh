#ifndef GAME_SCENE_STATE_HH
#define GAME_SCENE_STATE_HH

#include "game_scene.hh"
#include "hardware_manager.hh"
#include "hardware_display_state.hh"
#include "hardware_context.hh"

#include "hardware_blend.hh"
#include "hardware_sound.hh"
#include "constants/songs.h"
#include "smart_ptr.hh"
#include "ui_state.hh"
#include "utility/fixed_str.hh"
#include <stdlib.h>

#include "main_menu_widget.hh"
#include "scene_text_variables.hh"
#include "map_clock_status.hh"

#include "game_world.hh"
#include "player_actor.hh"
#include "animal_actor.hh"
struct AActorEntity;
struct GameStateSaveImage;

// Shared load-status strings and the four direct help-menu UI labels.
extern char const gText_LoadError[];
extern char const gText_LoadErrorFallbackNone[];

// These are passed as four direct pointers to the help-menu constructor.
extern char const gText_HelpMenu_Crops[];
extern char const gText_HelpMenu_Animals[];
extern char const gText_HelpMenu_UsefulTips[];
extern char const gText_HelpMenu_Exit[];

struct GameScene;

struct GameSceneBgmSettings {
    GameSceneBgmSettings()
        : tempo(0x100), volume(0x100), pitch(0), pan(0),
          modulation_depth(0), lfo_speed(0) {}

    u16 tempo;
    u16 volume;
    i16 pitch;
    i8 pan;
    u8 modulation_depth;
    u8 lfo_speed;
};

// Entries point to the scene's pointer slots, not directly to m4a players.
// The empty allocator occupies a word before the capacity pointer at +0x0C.
struct GameSceneSongPlayerPool {
    struct Allocator {
        Allocator() {}
        Allocator(Allocator const &) {}
    };
    struct Allocation {
        Allocator allocator;
        HardwareMusicPlayerSlot ** end;
        Allocation(Allocator const & input) : allocator(input), end(nullptr) {}
    };
    HardwareMusicPlayerSlot ** begin;
    HardwareMusicPlayerSlot ** end;
    Allocation allocation;

    ~GameSceneSongPlayerPool()
    {
        if (begin != nullptr)
            free(begin);
    }

    GameSceneSongPlayerPool(Allocator const & input = Allocator())
        : begin(nullptr), end(nullptr), allocation(input) {}

    HardwareMusicPlayerSlot * FindAvailable() const
    {
        HardwareMusicPlayerSlot ** current = begin;
        HardwareMusicPlayerSlot ** last = end;
        for (; current != last; ++current) {
            if (!(*current)->IsUnpaused())
                return *current;
        }
        // Scenes register players before playback. Reuse the last slot when all are busy.
        return *(last - 1);
    }
};

static inline void StartSceneSong(HardwareMusicPlayerSlot * player, i32 mode, u16 song_id)
{
    switch (mode) {
    case AUDIO_START:
        player->Start(song_id);
        break;
    case AUDIO_START_WEAK:
        player->StartIfChangedOrPaused(song_id);
        break;
    case AUDIO_START_OR_CONTINUE:
        player->StartOrContinue(song_id);
        break;
    }
}

struct GameSceneWorldOwner {
    GameObject * value;

    explicit GameSceneWorldOwner(GameObject * input = nullptr) : value(input) {}
    GameObject * operator->() const { return value; }
    ~GameSceneWorldOwner() { delete value; }

    GameSceneWorldOwner & operator=(GameObject * world)
    {
        if (world != value)
            delete value;
        value = world;
        return *this;
    }

    GameSceneWorldOwner & operator=(GameSceneWorldOwnerTransfer other)
    {
        return operator=(other.release());
    }
};

// The native constructor allocates 0xF8 bytes and places its vptr at +0xF4.
// The display shadow at +0x10 is constructed as HardwareDisplayState.
// Other fields are typed only where native construction or use proves them.
#pragma interface "game_scene_state.hh"
struct GameSceneState {
    GameStateSaveImage * GetSave() const { return save; }
    inline GameSceneState(GameScene * owner, GameStateSaveImage * image,
        GameSceneResumeRequest const & request);
    HardwareDmaQueue dma_queue;
    HardwareDisplayState display;
    HardwareManagerOwner manager;
    HardwareLinkedList links;
    GameScene * scene;
    GameStateSaveImage * save;
    GameSceneResumeRequest resume_request;
    u32 script_state;
    SmartPtr<HardwareBlendController> screen_blend;
    SceneTransitionOwner pending_transition;
    GameSceneWorldOwner game_object;
    GameSceneTalkWindowOwner talk_window;
    SmartPtr<GameSceneTextVariables> text_variables;
    SmartPtr<MapClockStatusHudWidget> time_window;
    SmartPtr<MainMenuWidget> pause_menu_selector;
    HardwareMusicPlayerSlot bgm_player;
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_2;
    HardwareMusicPlayerSlot music_player_3;
    HardwareMusicPlayerSlot music_player_4;
    GameSceneSongPlayerPool song_players;
    u16 wait_frames;
    u16 unk_E2;
    AActorEntity * waiting_entity;
    u8 world_display_hidden;
    u8 fade_uses_black;
    u8 screen_flash_active;
    u16 screen_flash_color;
    u8 screen_flash_strength;
    u8 screen_flash_frame;
    FixedStr<899> * memorial_text;
    virtual ~GameSceneState();
};

inline GameSceneState::GameSceneState(GameScene * owner, GameStateSaveImage * image,
    GameSceneResumeRequest const & request)
    : scene(owner), save(image), resume_request(request), screen_blend(nullptr),
      game_object(nullptr), text_variables(nullptr), bgm_player(0), music_player_1(1),
      music_player_2(2), music_player_3(3), music_player_4(4)
{
    world_display_hidden = 0;
    screen_flash_active = 0;
    memorial_text = nullptr;
}

EXTERN_C

void RefreshSceneNpcSchedules(GameSceneState * state);
// Pause the world while the controller runs its active event script.
void SuspendSceneWorldForScript(GameSceneState * state);

void HideSceneDialogueHeartIndicator(GameSceneState * state);
void ClearSceneDialoguePortrait(GameSceneState * state);
void ClearSceneDialogueNameplate(GameSceneState * state);

EXTERN_C_END

void RelocateEntityToMap(GameSceneState * current, i32 entity_id, u32 map,
    i32 x, i32 y, u32 facing);

#endif // GAME_SCENE_STATE_HH
