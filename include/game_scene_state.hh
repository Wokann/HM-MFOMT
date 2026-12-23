#ifndef GAME_SCENE_STATE_HH
#define GAME_SCENE_STATE_HH

#include "game_scene.hh"
#include "utility/algorithm.hh"
#include "allocation_failure.hh"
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
extern char const gCppRuntimeError_LoadError[];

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

    template<bool SeparateCursor>
    inline HardwareMusicPlayerSlot ** CopySlots(HardwareMusicPlayerSlot ** first,
        HardwareMusicPlayerSlot ** last, HardwareMusicPlayerSlot ** result)
    {
        HardwareMusicPlayerSlot ** next;
        if (last != first) {
            u32 bytes = reinterpret_cast<u8 *>(last) - reinterpret_cast<u8 *>(first);
            // Advance by the copied byte span without rounding it through a slot count.
            next = reinterpret_cast<HardwareMusicPlayerSlot **>(
                static_cast<u8 *>(memmove(result, first, bytes)) + bytes);
            // The field loop consumes the copied span directly. The tutorial merges both paths.
            if (SeparateCursor)
                return next;
        } else {
            next = result;
        }
        return next;
    }

    template<bool SeparateCursor>
    void Grow(HardwareMusicPlayerSlot ** old_end,
        u32 count, HardwareMusicPlayerSlot * const & player)
    {
        u32 size = old_end - begin;
        u32 capacity = size + Max(size, count);
        HardwareMusicPlayerSlot ** slots = AllocateArrayStorage<HardwareMusicPlayerSlot *>(capacity);
        HardwareMusicPlayerSlot ** next = CopySlots<SeparateCursor>(begin, old_end, slots);
        // The narrowed shift is zero. It keeps the insertion cursor distinct from the copy result.
        if (SeparateCursor)
            next += static_cast<u16>(reinterpret_cast<uptr>(next)) >> 16;
        for (u32 left = count; left != 0; --left)
            *next++ = player;
        if (begin)
            free(begin);

        // Add the byte extent first to keep the original Thumb operand order.
        HardwareMusicPlayerSlot ** limit = reinterpret_cast<HardwareMusicPlayerSlot **>(
            capacity * sizeof(*slots) + reinterpret_cast<uptr>(slots));
        begin = slots;
        end = next;
        allocation.end = limit;
    }

    template<bool SeparateCursor>
    void Add(HardwareMusicPlayerSlot & slot)
    {
        // Bind the slot address by reference for the inlined growth path.
        HardwareMusicPlayerSlot * const & player = &slot;
        if (end != allocation.end) {
            new (end) HardwareMusicPlayerSlot *(player);
            ++end;
        } else {
            Grow<SeparateCursor>(end, 1, player);
        }
    }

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

enum GameScenePhase {
    SCENE_PHASE_FIELD = 0,
    SCENE_PHASE_PAUSE_MENU = 1,
    SCENE_PHASE_RUN_SCRIPT = 2,
    SCENE_PHASE_OPEN_FARM_STATUS = 3,
    SCENE_PHASE_OPEN_TOWN_MAP = 4,
    SCENE_PHASE_OPEN_FARM_MAP = 5,
    SCENE_PHASE_HELP_MENU = 6,
    SCENE_PHASE_WAIT_FOR_HUD_CLOSE = 7,
    SCENE_PHASE_CLOSE_PAUSE_MENU = 8,
    SCENE_PHASE_WAIT_FOR_MENU_FADE = 9,
    SCENE_PHASE_CLOSE_HELP_MENU = 10,
    SCENE_PHASE_WAIT_FOR_HELP_FADE = 11,
    SCENE_PHASE_WAIT_FOR_HELP_WINDOW = 12,
    SCENE_PHASE_OPEN_HELP_WINDOW = 13,
    SCENE_PHASE_WAIT_FOR_TALK_OPEN = 14,
    SCENE_PHASE_WAIT_FOR_TALK_CLOSE = 15,
    SCENE_PHASE_WAIT_FOR_MESSAGE = 16,
    SCENE_PHASE_WAIT_FOR_TELEVISION = 17,
    SCENE_PHASE_WAIT_FOR_FADE_OUT = 18,
    SCENE_PHASE_WAIT_FOR_FADE_IN = 19,
    SCENE_PHASE_WAIT_FOR_CHOICE = 20,
    SCENE_PHASE_WAIT_FOR_FRAMES = 21,
    SCENE_PHASE_WAIT_FOR_ENTITY = 22,
    SCENE_PHASE_WAIT_FOR_CAMERA = 23,
    SCENE_PHASE_TRANSITION = 24,
    SCENE_PHASE_WAIT_FOR_PLAYER_ACTION = 25,
    SCENE_PHASE_SCREEN_FLASH = 26,
    SCENE_PHASE_WAIT_FOR_STAR_SPARKLE = 27,
    SCENE_PHASE_WAIT_FOR_SUNRISE = 28,
    SCENE_PHASE_WAIT_FOR_BGM_INACTIVE = 29,
};

enum HelpMenuChoice {
    HELP_MENU_CROPS = 1,
    HELP_MENU_ANIMALS,
    HELP_MENU_USEFUL_TIPS,
    HELP_MENU_EXIT,
};

// The native constructor allocates 0xF8 bytes and places its vptr at +0xF4.
// The display shadow at +0x10 is constructed as HardwareDisplayState.
// Other fields are typed only where native construction or use proves them.
#pragma interface "game_scene_state.hh"
struct GameSceneState {
    enum {
        VISIBLE_DISPLAY_FLAGS = DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON
                              | DISPCNT_BG3_ON | DISPCNT_OBJ_ON,
    };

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

// Run the scene's frame loop and return the transition selected on exit.
SceneTransitionOwner RunGameSceneState(GameSceneState * state);

void HideSceneDialogueHeartIndicator(GameSceneState * state);
void ClearSceneDialoguePortrait(GameSceneState * state);
void ClearSceneDialogueNameplate(GameSceneState * state);

EXTERN_C_END

// Actor slots also update facing. Other entities only receive a location.
void RelocateEntityToMap(GameSceneState * current, i32 entity_id, u32 map,
    i32 x, i32 y, u32 facing);

#endif // GAME_SCENE_STATE_HH
