#include "graphics/intro_title_screen_layout.h"
#include "hardware_blend_owner.hh"
#include "new.hh"
#include "intro_graphics.h"
#include "intro_scene.hh"

// Define the startup table before the implementation dependencies below.
// Their library literals follow this table in the original ordinary rodata.
EXTERN_C

// BG0 through BG3 each use one 64-by-32 tilemap, stored as 64 entries
// per row. The native loader sends each row's left/right halves to
// the paired 32-by-32 screen blocks; table order is BG register order.
u8 const * const gIntroSceneStartupBgTilemaps[4] = {
    gIntroSceneStartupBg0Tilemap,
    gIntroSceneStartupBg1Tilemap,
    gIntroSceneStartupBg2Tilemap,
    gIntroSceneStartupBg3Tilemap,
};

EXTERN_C_END

#include "constants/animations.h"
#include "constants/songs.h"
#include "gbaio.h"
#include "compression.hh"
#include "random.hh"
#include "new_game_name_entry.hh"
#include "new_game_menu.hh"
#include "obj_palette_pool.hh"
#include "hardware_context.hh"
#include "hardware_dma_queue.hh"
#include "hardware_blend.hh"
#include "hardware_display_state.hh"
#include "hardware_sprite_buffer.hh"
#include "sram_image.hh"
#include "sram_access.hh"

#include <new>

char const gCppRuntimeError_IntroSceneStartup[] ALIGN(4) =
    "Error";

inline void IntroSceneUnpackedResources::Initialize(u8 const * source)
{
    Unpack(source, bytes);
}

static inline void InitializeIntroSceneResourceState(
    IntroSceneResourceState * state, IndexedResourceArchive * archive, u32 index)
{
    new (InPlace, &state->handle) IndexedResourceHandle(archive, index, ANIMATION_STEP_NORMAL);
    state->x = 0;
    state->y = 0;
}

static inline void InitializeIntroSceneHardwareStateHandle(
    IntroSceneHardwareStateHandle * owner, u32 group_index)
{
    new (InPlace, owner) IntroSceneHardwareStateHandle;
    owner->handle = AllocateObjTileHandle(owner, group_index);
}

static inline void InitializeIntroSceneHardwarePoolHandle(IntroSceneHardwarePoolHandle * owner)
{
    new (InPlace, owner) IntroSceneHardwarePoolHandle;
    owner->handle = AllocateObjPaletteHandle(owner);
}

static inline void InitializeIntroSceneHardwareStateReservation(
    ObjTilePoolOwner * owner, u32 first, u32 count)
{
    new (InPlace, owner) ObjTilePoolOwner();
    owner->Reserve(first, count);
}

IntroSceneCore * ConstructIntroSceneCore(void * object)
{
    IntroSceneCore * core = static_cast<IntroSceneCore *>(object);
    new (InPlace, core) HardwareContext();
    InstallHardwareContextNativeVTable(core, __vt_14IntroSceneCore);
    new (InPlace, &core->music_players[0]) HardwareMusicPlayerSlot(0);
    new (InPlace, &core->music_players[1]) HardwareMusicPlayerSlot(1);
    core->unpacked_resources.Initialize(gIntroSceneIndexedArchiveCompressed);
    IndexedResourceArchive * intro = &core->intro_archive;
    new (InPlace, intro) IndexedResourceArchive(core->unpacked_resources.bytes);
    IndexedResourceArchive * small = &core->small_archive;
    new (InPlace, small) IndexedResourceArchive(&gIntroSceneSmallIndexedArchive);
    IndexedResourceArchive * actors = &core->actor_archive;
    new (InPlace, actors) IndexedResourceArchive(&gActorIndexedResourceArchive);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_PLAYER], actors,
        ANIMATION_PLAYER_RUN_EMPTY_HANDED_LEFT);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_DOG], actors,
        ANIMATION_FARM_DOG_RUN_LEFT);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_HORSE], actors,
        ANIMATION_FARM_HORSE_STATIONARY_3_LEFT);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_COW], actors,
        ANIMATION_COW_WALK_LEFT);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_SHEEP], actors,
        ANIMATION_SHEEP_WALK_RIGHT);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_LEFT_CHICKEN], actors,
        ANIMATION_CHICKEN_HUNGRY);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_RIGHT_CHICKEN], actors,
        ANIMATION_CHICKEN_HUNGRY);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_SHADOW], actors,
        ANIMATION_SHADOW_SMALL_ANIMAL);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_LOGO], intro, TITLE_LOGO);
#if TITLE_HAS_SUBTITLE
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_SUBTITLE], intro, TITLE_SUBTITLE);
#else
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_SUBTITLE], intro, TITLE_LOGO);
#endif
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_NEW_GAME], intro, TITLE_NEW_GAME);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_CONTINUE], intro, TITLE_CONTINUE);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_COPYRIGHT], intro, TITLE_COPYRIGHT);
    InitializeIntroSceneResourceState(&core->resources[INTRO_RESOURCE_CURSOR], small, 0);
    InitializeIntroSceneHardwareStateReservation(&core->state_reservation, 0, 0x300);
    new (InPlace, &core->pool_reservation) ObjPalettePoolOwner();
    core->pool_reservation.Reserve(9, 7);
    InitializeIntroSceneHardwareStateHandle(&core->player_tiles, 4);
    InitializeIntroSceneHardwarePoolHandle(&core->player_palette);
    InitializeIntroSceneHardwareStateHandle(&core->horse_tiles, 4);
    InitializeIntroSceneHardwarePoolHandle(&core->horse_palette);
    InitializeIntroSceneHardwareStateHandle(&core->cow_tiles, 4);
    InitializeIntroSceneHardwarePoolHandle(&core->cow_palette);
    InitializeIntroSceneHardwareStateHandle(&core->sheep_tiles, 4);
    InitializeIntroSceneHardwareStateHandle(&core->dog_tiles, 2);
    InitializeIntroSceneHardwarePoolHandle(&core->dog_palette);
    InitializeIntroSceneHardwareStateHandle(&core->chicken_tiles, 2);
    InitializeIntroSceneHardwarePoolHandle(&core->sheep_chicken_palette);
    InitializeIntroSceneHardwareStateHandle(&core->small_animal_shadow_tiles, 1);
    InitializeIntroSceneHardwareStateHandle(&core->default_shadow_tiles, 1);
    InitializeIntroSceneHardwareStateHandle(&core->livestock_shadow_tiles, 3);
    InitializeIntroSceneHardwarePoolHandle(&core->shadow_palette);
    InitializeIntroSceneHardwareStateHandle(&core->new_game_tiles, 5);
    InitializeIntroSceneHardwareStateHandle(&core->continue_tiles, 5);
    InitializeIntroSceneHardwarePoolHandle(&core->menu_palette);
    InitializeIntroSceneHardwareStateHandle(&core->copyright_tiles, 6);
    InitializeIntroSceneHardwarePoolHandle(&core->copyright_palette);
    InitializeIntroSceneHardwareStateHandle(&core->cursor_tiles, 2);
    InitializeIntroSceneHardwarePoolHandle(&core->cursor_palette);
    core->run_state = INTRO_RUN_SPLASH;
    core->startup_hold_frames = 0;
    core->title_option_count = 0;
    core->menu_choice = INTRO_MENU_NEW_GAME;
    return core;
}

SceneTransitionOwner RunIntroSceneCore(IntroSceneCore * core)
{
    bool finished = false;
    do
    {
        switch (core->run_state)
        {
        case INTRO_RUN_SPLASH:
            StartIntroSceneCore(core);
            core->run_state = INTRO_RUN_TITLE;
            break;
        case INTRO_RUN_TITLE:
            if (RunIntroSceneSequence(core) == 1)
                goto choose_continuation;
            core->run_state = INTRO_RUN_SPLASH;
            break;
        }
    } while (!finished);

choose_continuation:
    if (core->menu_choice == INTRO_MENU_NEW_GAME)
        return SceneTransitionOwner(new IntroNameEntryTransition);
    else
        return SceneTransitionOwner(new IntroMenuTransition);
}

void StartIntroSceneCore(IntroSceneCore * core)
{
    EnableHardwareForcedBlank(core);
    InitializeIntroSceneBackground(core);
    GetHardwareDisplayState(&core->state)->SetBlendControl(BLDCNT_TGT1_ALL);

    HardwareBlendOwner owner(new HardwareBlendObject(
        GetHardwareDisplayState(&core->state)));
    BeginHardwareBlend(&owner.object->blend, BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 0);
    GetHardwareCommandList(&core->state)->Append(owner.object);
    core->startup_phase = INTRO_PHASE_SPLASH_FADE_IN;
    core->music_players[0].Start(AUDIO_UNUSED_SLOT_000);

    bool finished = false;
    do
    {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (core->startup_phase)
        {
        case INTRO_PHASE_SPLASH_FADE_IN:
            if (!owner.IsQueued())
            {
                core->startup_hold_frames = INTRO_SPLASH_HOLD_FRAMES;
                core->startup_phase = INTRO_PHASE_SPLASH_HOLD;
            }
            break;
        case INTRO_PHASE_SPLASH_HOLD:
            --core->startup_hold_frames;
            // START skips the hold, but both fades still run to completion.
            if (static_cast<u16>(GetHardwarePressedKeys(&core->state) & START_BUTTON))
                core->startup_hold_frames = 0;
            if (core->startup_hold_frames <= 0)
            {
                EndHardwareBlend(&owner.object->blend, BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 0);
                GetHardwareCommandList(&core->state)->Append(owner.object);
                core->startup_phase = INTRO_PHASE_SPLASH_FADE_OUT;
            }
            break;
        case INTRO_PHASE_SPLASH_FADE_OUT:
            if (!owner.IsQueued())
                finished = true;
            break;
        }
    } while (!finished);
}

void InitializeIntroSceneBackground(IntroSceneCore * core)
{
    FillHardwareDma3(0, BG_VRAM_TILES[1023], TILE_SIZE_4BPP);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    Unpack(gSharedSceneBackgroundTiles, BG_CHAR_BLOCKS[0]);
    CopyHardwareDma3(gSharedSceneBackgroundPalette, BG_PLTT_BANKS[0], PLTT_SIZE_4BPP);
    Unpack(gSharedSceneBackgroundLayer1Tilemap, BG_SCREEN_BLOCKS[31]);

    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG3_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(3,
        BGCNT_PRIORITY(3) | BGCNT_MOSAIC | BGCNT_SCREENBASE(31));
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(3, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(3, 0);
}

int RunIntroSceneSequence(IntroSceneCore * core)
{
    EnableHardwareForcedBlank(core);
    InitializeIntroSceneSequenceResources(core);
    GetHardwareDisplayState(&core->state)->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendOwner owner(new HardwareBlendObject(
        GetHardwareDisplayState(&core->state)));
    BeginHardwareBlend(&owner.object->blend, BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 0);
    GetHardwareCommandList(&core->state)->Append(owner.object);
    core->music_players[0].Start(AUDIO_BGM_TITLE_SCREEN);
    core->sprite_matrix.pa = 0x400;
    core->sprite_matrix.pb = 0;
    core->sprite_matrix.pc = 0;
    core->sprite_matrix.pd = 0x400;
    core->startup_phase = INTRO_PHASE_TITLE_FADE_IN;
    core->background_scroll_x = 224;
    core->title_option_count = 0;
    core->chicken_motion = INTRO_CHICKENS_HIDDEN;

    i8 chicken_idle_countdown = 0;
    i16 cow_motion = INTRO_LIVESTOCK_IDLE;
    i16 sheep_motion = INTRO_LIVESTOCK_IDLE;
    i16 dog_bark = INTRO_BARK_IDLE;
    bool skipped = false, reset_pending = false, confirmed = false, finished = false;
    do
    {
        rand();
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        if (!skipped)
        {
            bool pressed = false;
            if (static_cast<u16>(GetHardwarePressedKeys(&core->state) & A_BUTTON)
                || static_cast<u16>(GetHardwarePressedKeys(&core->state) & B_BUTTON)
                || static_cast<u16>(GetHardwarePressedKeys(&core->state) & START_BUTTON))
                pressed = true;
            if (pressed)
                core->startup_phase = INTRO_PHASE_SKIP_ANIMATION;
        }

        switch (core->startup_phase)
        {
        case INTRO_PHASE_TITLE_FADE_IN:
            if (!owner.IsQueued())
                core->startup_phase = INTRO_PHASE_PLAYER_ENTRANCE;
            break;
        case INTRO_PHASE_PLAYER_ENTRANCE:
            if (static_cast<i16>(--core->background_scroll_x) < 0)
                core->background_scroll_x = 0;
            core->resources[INTRO_RESOURCE_PLAYER].x -= 0xB000;
            if (core->resources[INTRO_RESOURCE_PLAYER].x <= 0x6FFFFF)
                core->resources[INTRO_RESOURCE_PLAYER].x = 0x700000;
            if (static_cast<i16>(core->background_scroll_x) == 0 && core->resources[INTRO_RESOURCE_PLAYER].x == 0x700000)
            {
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_PLAYER].handle,
                    ANIMATION_PLAYER_IDLE_EMPTY_HANDED_LEFT);
                core->startup_hold_frames = INTRO_LOOK_AROUND_FRAMES;
                core->startup_phase = INTRO_PHASE_LOOK_AROUND;
            }
            break;
        case INTRO_PHASE_LOOK_AROUND:
            --core->startup_hold_frames;
            switch (core->startup_hold_frames)
            {
            case INTRO_FACE_DOWN_FRAMES_LEFT:
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_PLAYER].handle,
                    ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                break;
            case INTRO_FACE_RIGHT_FRAMES_LEFT:
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_PLAYER].handle,
                    ANIMATION_PLAYER_IDLE_EMPTY_HANDED_RIGHT);
                break;
            }
            if (core->startup_hold_frames <= 0)
            {
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_PLAYER].handle,
                    ANIMATION_PLAYER_WHISTLE_RIGHT);
                core->music_players[1].Start(AUDIO_SFX_PLAYER_WHISTLE);
                core->startup_phase = INTRO_PHASE_WHISTLE;
            }
            break;
        case INTRO_PHASE_WHISTLE:
            if (core->resources[INTRO_RESOURCE_PLAYER].flags.bits.wrapped < 0)
            {
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_PLAYER].handle,
                    ANIMATION_PLAYER_IDLE_EMPTY_HANDED_RIGHT);
                sheep_motion = cow_motion = INTRO_LIVESTOCK_APPROACH;
                core->startup_phase = INTRO_PHASE_DOG_ENTRANCE;
            }
            break;
        case INTRO_PHASE_DOG_ENTRANCE:
            core->resources[INTRO_RESOURCE_DOG].x -= 0x14000;
            if (core->resources[INTRO_RESOURCE_DOG].x <= 0x800000)
            {
                core->startup_hold_frames = INTRO_CELEBRATION_FRAMES;
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_PLAYER].handle,
                    ANIMATION_PLAYER_CHICKEN_FESTIVAL_WIN);
                dog_bark = INTRO_BARK_START;
                core->resources[INTRO_RESOURCE_DOG].x = 0x800000;
                core->startup_phase = INTRO_PHASE_CELEBRATE;
            }
            break;
        case INTRO_PHASE_CELEBRATE:
            if (--core->startup_hold_frames <= 0)
                core->startup_phase = INTRO_PHASE_DROP_LOGO;
            break;
        case INTRO_PHASE_DROP_LOGO:
            core->resources[INTRO_RESOURCE_LOGO].y += 0x18000;
            if (core->resources[INTRO_RESOURCE_LOGO].y >= 0)
            {
                core->resources[INTRO_RESOURCE_LOGO].y = 0;
                core->chicken_motion = INTRO_CHICKENS_SPREAD;
                reset_pending = true;
                dog_bark = INTRO_BARK_FINISH;
                core->startup_phase = INTRO_PHASE_ZOOM_LOGO;
            }
            break;
        case INTRO_PHASE_ZOOM_LOGO:
            core->sprite_matrix.pa -= 16;
            core->sprite_matrix.pd -= 16;
            if (core->sprite_matrix.pa == 0x100)
            {
                skipped = true;
                core->startup_phase = INTRO_PHASE_PREPARE_MENU;
            }
            break;
        case INTRO_PHASE_SKIP_ANIMATION:
            core->background_scroll_x = 0;
            core->resources[INTRO_RESOURCE_PLAYER].x = 0x700000;
            ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_PLAYER].handle,
                ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_DOG].handle,
                ANIMATION_FARM_DOG_IDLE);
            core->resources[INTRO_RESOURCE_DOG].x = 0x800000;
            reset_pending = false;
            dog_bark = INTRO_BARK_IDLE;
            sheep_motion = cow_motion = INTRO_LIVESTOCK_SETTLE;
            core->chicken_motion = INTRO_CHICKENS_SKIP_TO_LANDING;
            core->resources[INTRO_RESOURCE_LOGO].y = 0;
            core->sprite_matrix.pa = 0x100;
            core->sprite_matrix.pd = 0x100;
            skipped = true;
            core->startup_phase = INTRO_PHASE_PREPARE_MENU;
            break;
        case INTRO_PHASE_PREPARE_MENU:
        {
            SramAccess access;
            if (GetSramSaveSlotMask(&access) == 0)
            {
                core->title_option_count = 1;
                core->menu_choice = INTRO_MENU_NEW_GAME;
                core->resources[INTRO_RESOURCE_NEW_GAME].x = TITLE_SINGLE_ITEM_X * 65536;
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_NEW_GAME].handle,
                    TITLE_NEW_GAME_SELECTED);
                core->resources[INTRO_RESOURCE_CURSOR].x = TITLE_SINGLE_ITEM_X * 65536;
            }
            else
            {
                core->title_option_count = 2;
                core->menu_choice = INTRO_MENU_CONTINUE;
                core->resources[INTRO_RESOURCE_NEW_GAME].x = TITLE_NEW_GAME_X * 65536;
                core->resources[INTRO_RESOURCE_CONTINUE].x = TITLE_CONTINUE_X * 65536;
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_CONTINUE].handle,
                    TITLE_CONTINUE_SELECTED);
                core->resources[INTRO_RESOURCE_CURSOR].x = TITLE_CONTINUE_X * 65536;
            }
            core->startup_hold_frames = INTRO_MENU_INITIAL_TIMEOUT;
            core->startup_phase = INTRO_PHASE_SELECT_OPTION;
            break;
        }
        case INTRO_PHASE_SELECT_OPTION:
        {
            if (core->title_option_count == 2)
            {
                bool moved = false;
                if (static_cast<u16>(GetHardwarePressedKeys(&core->state) & DPAD_LEFT)
                    || static_cast<u16>(GetHardwarePressedKeys(&core->state) & DPAD_RIGHT))
                    moved = true;
                if (moved)
                {
                    core->menu_choice ^= 1;
                    if (core->menu_choice == INTRO_MENU_NEW_GAME)
                    {
                        ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_NEW_GAME].handle,
                            TITLE_NEW_GAME_SELECTED);
                        ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_CONTINUE].handle,
                            TITLE_CONTINUE);
                        core->resources[INTRO_RESOURCE_CURSOR].x = TITLE_NEW_GAME_X * 65536;
                    }
                    else
                    {
                        ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_NEW_GAME].handle,
                            TITLE_NEW_GAME);
                        ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_CONTINUE].handle,
                            TITLE_CONTINUE_SELECTED);
                        core->resources[INTRO_RESOURCE_CURSOR].x = TITLE_CONTINUE_X * 65536;
                    }
                    core->startup_hold_frames = INTRO_MENU_MOVE_TIMEOUT;
                    core->music_players[1].Start(AUDIO_SFX_MENU_CURSOR);
                }
            }

            bool pressed = false;
            if (static_cast<u16>(GetHardwarePressedKeys(&core->state) & A_BUTTON)
                || static_cast<u16>(GetHardwarePressedKeys(&core->state) & START_BUTTON))
                pressed = true;
            if (pressed)
            {
                if (core->menu_choice == INTRO_MENU_NEW_GAME)
                {
                    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_NEW_GAME].handle,
                        TITLE_NEW_GAME_PRESSED);
                }
                else
                {
                    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_CONTINUE].handle,
                        TITLE_CONTINUE_PRESSED);
                }
                core->startup_hold_frames = INTRO_MENU_CONFIRM_FRAMES;
                core->music_players[1].Start(AUDIO_SFX_MENU_CONFIRM);
                core->startup_phase = INTRO_PHASE_CONFIRM_OPTION;
            }
            else if (--core->startup_hold_frames <= 0)
                core->startup_phase = INTRO_PHASE_START_FADE_OUT;
            break;
        }
        case INTRO_PHASE_CONFIRM_OPTION:
            if (--core->startup_hold_frames <= 0)
            {
                confirmed = true;
                core->startup_phase = INTRO_PHASE_START_FADE_OUT;
            }
            break;
        case INTRO_PHASE_START_FADE_OUT:
        {
            HardwareBlendObject * object = owner.object;
            i16 step = BLEND_STEP_NORMAL;
            EndHardwareBlend(&object->blend, step, BLEND_MODE_LIGHTEN, 0);
            GetHardwareCommandList(&core->state)->Append(owner.object);
            core->startup_phase = INTRO_PHASE_WAIT_FADE_OUT;
            break;
        }
        case INTRO_PHASE_WAIT_FADE_OUT:
            if (!owner.IsQueued())
                finished = true;
            break;
        }

        if (reset_pending && core->resources[INTRO_RESOURCE_PLAYER].flags.bits.wrapped < 0)
        {
            ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_PLAYER].handle,
                ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            reset_pending = false;
        }

        switch (dog_bark)
        {
        case INTRO_BARK_START:
            ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_DOG].handle,
                ANIMATION_FARM_DOG_ATTACK);
            core->music_players[1].Start(AUDIO_SFX_DOG_BARK);
            dog_bark = INTRO_BARK_REPEAT;
            break;
        case INTRO_BARK_REPEAT:
            if (core->resources[INTRO_RESOURCE_DOG].flags.bits.wrapped < 0)
                core->music_players[1].StartIfChangedOrPaused(AUDIO_SFX_DOG_BARK);
            break;
        case INTRO_BARK_FINISH:
            if (core->resources[INTRO_RESOURCE_DOG].flags.bits.wrapped < 0)
            {
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_DOG].handle,
                    ANIMATION_FARM_DOG_IDLE);
                dog_bark = INTRO_BARK_IDLE;
            }
            break;
        }

        switch (cow_motion)
        {
        case INTRO_LIVESTOCK_APPROACH:
            if (core->resources[INTRO_RESOURCE_COW].x > 0xBC0000)
            {
                core->resources[INTRO_RESOURCE_COW].x -= 0x6000;
                break;
            }
            // Fall through to the stationary pose.
        case INTRO_LIVESTOCK_SETTLE:
            ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_COW].handle,
                ANIMATION_COW_STATIONARY_2_LEFT);
            core->resources[INTRO_RESOURCE_COW].x = 0xBC0000;
            cow_motion = INTRO_LIVESTOCK_IDLE;
            break;
        }

        switch (sheep_motion)
        {
        case INTRO_LIVESTOCK_APPROACH:
            if (core->resources[INTRO_RESOURCE_SHEEP].x <= 0x3FFFFF)
            {
                core->resources[INTRO_RESOURCE_SHEEP].x += 0x8000;
                break;
            }
            // Fall through to the stationary pose.
        case INTRO_LIVESTOCK_SETTLE:
            ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_SHEEP].handle,
                ANIMATION_SHEEP_STATIONARY_2_RIGHT);
            core->resources[INTRO_RESOURCE_SHEEP].x = 0x400000;
            sheep_motion = INTRO_LIVESTOCK_IDLE;
            break;
        }

        switch (core->chicken_motion)
        {
        case INTRO_CHICKENS_SPREAD:
            core->resources[INTRO_RESOURCE_LEFT_CHICKEN].y += 0x10000;
            core->resources[INTRO_RESOURCE_RIGHT_CHICKEN].y = core->resources[INTRO_RESOURCE_LEFT_CHICKEN].y;
            core->resources[INTRO_RESOURCE_LEFT_CHICKEN].x -= 0x10000;
            core->resources[INTRO_RESOURCE_RIGHT_CHICKEN].x += 0x10000;
            if (core->resources[INTRO_RESOURCE_LEFT_CHICKEN].y > 0x5FFFFF)
                core->chicken_motion = INTRO_CHICKENS_CONVERGE;
            break;
        case INTRO_CHICKENS_CONVERGE:
            core->resources[INTRO_RESOURCE_LEFT_CHICKEN].y += 0x10000;
            core->resources[INTRO_RESOURCE_RIGHT_CHICKEN].y = core->resources[INTRO_RESOURCE_LEFT_CHICKEN].y;
            core->resources[INTRO_RESOURCE_LEFT_CHICKEN].x += 0x10000;
            core->resources[INTRO_RESOURCE_RIGHT_CHICKEN].x -= 0x10000;
            if (core->resources[INTRO_RESOURCE_LEFT_CHICKEN].y <= 0x93FFFF)
                break;
            core->chicken_motion = INTRO_CHICKENS_LAND;
            // Start the hold immediately when this movement completes.
        case INTRO_CHICKENS_LAND:
        case INTRO_CHICKENS_SKIP_TO_LANDING:
            core->resources[INTRO_RESOURCE_LEFT_CHICKEN].x = 0x1C0000;
            core->resources[INTRO_RESOURCE_RIGHT_CHICKEN].x = 0xD40000;
            core->resources[INTRO_RESOURCE_RIGHT_CHICKEN].y = core->resources[INTRO_RESOURCE_LEFT_CHICKEN].y = 0x940000;
            if (core->chicken_motion == INTRO_CHICKENS_LAND)
                chicken_idle_countdown = 30;
            else
            {
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_LEFT_CHICKEN].handle,
                    ANIMATION_CHICKEN_IDLE);
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_RIGHT_CHICKEN].handle,
                    ANIMATION_CHICKEN_IDLE);
                chicken_idle_countdown = 0;
            }
            core->chicken_motion = INTRO_CHICKENS_WAIT;
            // The first countdown tick belongs to the same frame.
        case INTRO_CHICKENS_WAIT:
            if (--chicken_idle_countdown < 0)
            {
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_LEFT_CHICKEN].handle,
                    ANIMATION_CHICKEN_IDLE);
                ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_RIGHT_CHICKEN].handle,
                    ANIMATION_CHICKEN_IDLE);
                core->chicken_motion = INTRO_CHICKENS_IDLE;
            }
            break;
        }

        GetHardwareDisplayState(&core->state)->SetBackgroundX(0, core->background_scroll_x);
        GetHardwareDisplayState(&core->state)->SetBackgroundX(1, core->background_scroll_x);
        GetHardwareDisplayState(&core->state)->SetBackgroundX(2, core->background_scroll_x);
        GetHardwareDisplayState(&core->state)->SetBackgroundX(3, core->background_scroll_x);
        RenderIntroSceneFrame(core);
    } while (!finished);
    return confirmed;
}

static inline u32 GetIntroSceneTileIndex(IntroSceneHardwareStateHandle & state)
{
    return GetObjTileIndex(&state, state.handle);
}

static inline u32 GetIntroScenePaletteIndex(IntroSceneHardwarePoolHandle & state)
{
    return GetObjPaletteBank(&state, state.handle);
}
void InitializeIntroSceneSequenceResources(IntroSceneCore * core)
{
    FillHardwareDma3(0, BG_VRAM_TILES[1023], TILE_SIZE_4BPP);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[24], 2 * BG_SCREEN_SIZE);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[26], 2 * BG_SCREEN_SIZE);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[28], 2 * BG_SCREEN_SIZE);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[30], 2 * BG_SCREEN_SIZE);
    Unpack(gIntroSceneStartupTiles, BG_VRAM_DATA->bytes);
    CopyHardwareDma3(gIntroSceneStartupPaletteBanks, BG_PLTT_BANKS[0], BG_PLTT_SIZE);

    int remaining;
    {
        u16 tilemap[32 * 64];
        for (int layer = 0; layer < 4; ++layer) {
            Unpack(gIntroSceneStartupBgTilemaps[layer], tilemap);
            u32 const layer_offset = layer * 2 * BG_SCREEN_SIZE;
            int next_row;
            for (int row = 0; row < 32; row = next_row) {
                u16 const * left;
                u16 const * right;
                u32 screen_offset;
                {
                    screen_offset = row * 32 * sizeof(u16);
                    // The zero high half keeps the next-row update in the original address expression.
                    right = reinterpret_cast<u16 const *>((row << 7) + reinterpret_cast<uptr>(
                        tilemap + 32 + (static_cast<u32>(static_cast<u16>(next_row = row + 1)) >> 16)));
                    left = reinterpret_cast<u16 const *>((row << 7) + reinterpret_cast<uptr>(tilemap));
                    u32 const layer_start = layer_offset + 24 * BG_SCREEN_SIZE;
                    screen_offset += layer_start;
                }

                // The backward goto keeps agbcp from hoisting the two VRAM
                // bases out of the loop and lets both halfword stores stay in C++.
                remaining = 31;
            copy_screen_entry:
                *reinterpret_cast<u16 *>(VRAM + screen_offset) = *left;
                *reinterpret_cast<u16 *>(VRAM + BG_SCREEN_SIZE + screen_offset) = *right;
                ++right;
                ++left;
                screen_offset += sizeof(u16);
                if (--remaining >= 0)
                    goto copy_screen_entry;
            }
        }
    }

    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(0,
        BGCNT_PRIORITY(3) | BGCNT_MOSAIC | BGCNT_SIZE(1) | BGCNT_SCREENBASE(24));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SIZE(1) | BGCNT_SCREENBASE(26));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SIZE(1) | BGCNT_SCREENBASE(28));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(3,
        BGCNT_PRIORITY(0) | BGCNT_MOSAIC | BGCNT_SIZE(1) | BGCNT_SCREENBASE(30));
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(0, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(0, 0);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(1, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(1, 0);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(2, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(2, 0);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(3, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(3, 0);

    IndexedResourceGroupResult group(0, 0, 0, 0, 0, 0, 0, 0);
    group = core->resources[INTRO_RESOURCE_LOGO].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData() + 9, OBJ_PLTT_BANKS[9], 7 * PLTT_SIZE_4BPP);
    CopyHardwareDma3(group.tiles.GetData(), OBJ_VRAM_TILES[0], group.tiles.GetByteCount());
    core->resource9_tile_index = group.tiles.GetByteCount() / TILE_SIZE_4BPP;
    core->resources[INTRO_RESOURCE_LOGO].x = TITLE_CENTER_X * 65536;
    core->resources[INTRO_RESOURCE_LOGO].y = TITLE_LOGO_START_Y * 65536;
    group = core->resources[INTRO_RESOURCE_SUBTITLE].handle.GetGroupData();
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[core->resource9_tile_index],
        group.tiles.GetByteCount());
    core->resources[INTRO_RESOURCE_SUBTITLE].x = TITLE_CENTER_X * 65536;
    core->resources[INTRO_RESOURCE_SUBTITLE].y = TITLE_SUBTITLE_Y * 65536;

    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_PLAYER].handle,
        ANIMATION_PLAYER_RUN_EMPTY_HANDED_LEFT);
    group = core->resources[INTRO_RESOURCE_PLAYER].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->player_palette)],
        group.palettes.GetByteCount());
    core->resources[INTRO_RESOURCE_PLAYER].x = 264 * 65536;
    core->resources[INTRO_RESOURCE_PLAYER].y = 148 * 65536;

    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_DOG].handle,
        ANIMATION_FARM_DOG_RUN_LEFT);
    group = core->resources[INTRO_RESOURCE_DOG].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->dog_palette)],
        group.palettes.GetByteCount());
    core->resources[INTRO_RESOURCE_DOG].x = 264 * 65536;
    core->resources[INTRO_RESOURCE_DOG].y = 148 * 65536;

    group = core->resources[INTRO_RESOURCE_HORSE].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->horse_palette)],
        group.palettes.GetByteCount());
    core->resources[INTRO_RESOURCE_HORSE].x = 40 * 65536;
    core->resources[INTRO_RESOURCE_HORSE].y = 84 * 65536;

    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_COW].handle, ANIMATION_COW_WALK_LEFT);
    group = core->resources[INTRO_RESOURCE_COW].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->cow_palette)],
        group.palettes.GetByteCount());
    core->resources[INTRO_RESOURCE_COW].x = 272 * 65536;
    core->resources[INTRO_RESOURCE_COW].y = 148 * 65536;

    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_SHEEP].handle,
        ANIMATION_SHEEP_WALK_RIGHT);
    group = core->resources[INTRO_RESOURCE_SHEEP].handle.GetGroupData();
    core->resources[INTRO_RESOURCE_SHEEP].x = -16 * 65536;
    core->resources[INTRO_RESOURCE_SHEEP].y = 148 * 65536;

    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_LEFT_CHICKEN].handle,
        ANIMATION_CHICKEN_HUNGRY);
    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_RIGHT_CHICKEN].handle,
        ANIMATION_CHICKEN_HUNGRY);
    group = core->resources[INTRO_RESOURCE_LEFT_CHICKEN].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->sheep_chicken_palette)],
        group.palettes.GetByteCount());
    core->resources[INTRO_RESOURCE_LEFT_CHICKEN].x = 40 * 65536;
    core->resources[INTRO_RESOURCE_LEFT_CHICKEN].y = 32 * 65536;
    core->resources[INTRO_RESOURCE_RIGHT_CHICKEN].x = 200 * 65536;
    core->resources[INTRO_RESOURCE_RIGHT_CHICKEN].y = 32 * 65536;

    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_SHADOW].handle,
        ANIMATION_SHADOW_SMALL_ANIMAL);
    group = core->resources[INTRO_RESOURCE_SHADOW].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->shadow_palette)],
        group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->small_animal_shadow_tiles)],
        group.tiles.GetByteCount());
    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_SHADOW].handle,
        ANIMATION_SHADOW_DEFAULT);
    group = core->resources[INTRO_RESOURCE_SHADOW].handle.GetGroupData();
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->default_shadow_tiles)],
        group.tiles.GetByteCount());
    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_SHADOW].handle,
        ANIMATION_SHADOW_LIVESTOCK);
    group = core->resources[INTRO_RESOURCE_SHADOW].handle.GetGroupData();
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->livestock_shadow_tiles)],
        group.tiles.GetByteCount());

    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_NEW_GAME].handle, TITLE_NEW_GAME);
    group = core->resources[INTRO_RESOURCE_NEW_GAME].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->menu_palette)],
        group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->new_game_tiles)],
        group.tiles.GetByteCount());
    core->resources[INTRO_RESOURCE_NEW_GAME].y = TITLE_MENU_Y * 65536;
    ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_CONTINUE].handle, TITLE_CONTINUE);
    group = core->resources[INTRO_RESOURCE_CONTINUE].handle.GetGroupData();
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->continue_tiles)],
        group.tiles.GetByteCount());
    core->resources[INTRO_RESOURCE_CONTINUE].y = TITLE_MENU_Y * 65536;

    group = core->resources[INTRO_RESOURCE_COPYRIGHT].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->copyright_palette)],
        group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->copyright_tiles)],
        group.tiles.GetByteCount());
    core->resources[INTRO_RESOURCE_COPYRIGHT].x = TITLE_CENTER_X * 65536;
    core->resources[INTRO_RESOURCE_COPYRIGHT].y = TITLE_COPYRIGHT_Y * 65536;

    group = core->small_archive.GetGroupData(0);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->cursor_palette)],
        group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->cursor_tiles)],
        group.tiles.GetByteCount());
    core->resources[INTRO_RESOURCE_CURSOR].y = TITLE_CURSOR_Y * 65536;

    // agbcp sizes its GCSE table before deleting these counter updates.
    // The larger JP title buffer shifts the resource handles by 0x100.
    // The extra 320 updates keep their spill slots in the original order.
#if defined(LANGUAGE_JP)
    INTRO_SCENE_REPEAT_8(INTRO_SCENE_REPEAT_8(++remaining; ++remaining; ++remaining; ++remaining; ++remaining;))
#endif
    ++remaining, ++remaining, ++remaining, ++remaining;
    ++remaining, ++remaining, ++remaining, ++remaining;
    ++remaining, ++remaining, ++remaining, ++remaining;
    ++remaining, ++remaining;
}

static inline int GetIntroScenePixelX(IntroSceneResourceState const & resource)
{
    return resource.x >> 16;
}

static inline int GetIntroScenePixelY(IntroSceneResourceState const & resource)
{
    return resource.y >> 16;
}

void RenderIntroSceneFrame(IntroSceneCore * core)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group(0, 0, 0, 0, 0, 0, 0, 0);
    core->resources[INTRO_RESOURCE_PLAYER].flags.raw =
        UpdateIndexedResourceHandle(&core->resources[INTRO_RESOURCE_PLAYER].handle).value;
    core->resources[INTRO_RESOURCE_DOG].flags.raw =
        UpdateIndexedResourceHandle(&core->resources[INTRO_RESOURCE_DOG].handle).value;
    core->resources[INTRO_RESOURCE_HORSE].flags.raw =
        UpdateIndexedResourceHandle(&core->resources[INTRO_RESOURCE_HORSE].handle).value;
    core->resources[INTRO_RESOURCE_COW].flags.raw =
        UpdateIndexedResourceHandle(&core->resources[INTRO_RESOURCE_COW].handle).value;
    core->resources[INTRO_RESOURCE_SHEEP].flags.raw =
        UpdateIndexedResourceHandle(&core->resources[INTRO_RESOURCE_SHEEP].handle).value;
    core->resources[INTRO_RESOURCE_LEFT_CHICKEN].flags.raw =
        UpdateIndexedResourceHandle(&core->resources[INTRO_RESOURCE_LEFT_CHICKEN].handle).value;

    if (core->title_option_count != 0)
    {
        group = core->resources[INTRO_RESOURCE_COPYRIGHT].handle.GetGroupData();
        parameters.x = GetIntroScenePixelX(core->resources[INTRO_RESOURCE_COPYRIGHT]);
        parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_COPYRIGHT]);
        parameters.priority = 0;
        parameters.tile_offset = GetIntroSceneTileIndex(core->copyright_tiles);
        parameters.palette_offset = GetIntroScenePaletteIndex(core->copyright_palette);
        parameters.mosaic = 1;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);

        core->resources[INTRO_RESOURCE_NEW_GAME].flags.raw =
            UpdateIndexedResourceHandle(&core->resources[INTRO_RESOURCE_NEW_GAME].handle).value;
        group = core->resources[INTRO_RESOURCE_NEW_GAME].handle.GetGroupData();
        parameters.x = GetIntroScenePixelX(core->resources[INTRO_RESOURCE_NEW_GAME]);
        parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_NEW_GAME]);
        parameters.tile_offset = GetIntroSceneTileIndex(core->new_game_tiles);
        parameters.palette_offset = GetIntroScenePaletteIndex(core->menu_palette);
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);

        if (core->title_option_count == 2)
        {
            core->resources[INTRO_RESOURCE_CONTINUE].flags.raw =
                UpdateIndexedResourceHandle(&core->resources[INTRO_RESOURCE_CONTINUE].handle).value;
            group = core->resources[INTRO_RESOURCE_CONTINUE].handle.GetGroupData();
            parameters.x = GetIntroScenePixelX(core->resources[INTRO_RESOURCE_CONTINUE]);
            parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_CONTINUE]);
            parameters.tile_offset = GetIntroSceneTileIndex(core->continue_tiles);
            parameters.palette_offset = GetIntroScenePaletteIndex(core->menu_palette);
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                group.sprites.Data(), group.sprites.Count(), &parameters);
        }

        UpdateIndexedResourceHandle(&core->resources[INTRO_RESOURCE_CURSOR].handle);
        group = core->resources[INTRO_RESOURCE_CURSOR].handle.GetGroupData();
        parameters.x = GetIntroScenePixelX(core->resources[INTRO_RESOURCE_CURSOR]);
        parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_CURSOR]);
        parameters.tile_offset = GetIntroSceneTileIndex(core->cursor_tiles);
        parameters.palette_offset = GetIntroScenePaletteIndex(core->cursor_palette);
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
    }

    group = core->resources[INTRO_RESOURCE_LOGO].handle.GetGroupData();
    parameters.x = GetIntroScenePixelX(core->resources[INTRO_RESOURCE_LOGO]);
    parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_LOGO]);
    parameters.priority = 0;
    parameters.tile_offset = 0;
    parameters.palette_offset = 0;
    parameters.mosaic = 1;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);

    if (core->startup_phase > INTRO_PHASE_DROP_LOGO)
    {
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        IndexedResourceSpriteMatrix const & matrix = core->sprite_matrix;
        HardwareSpriteOamSlot * sprites = buffer->sprites;
        sprites[0].words.affine_coefficient = matrix.pa;
        sprites[1].words.affine_coefficient = matrix.pb;
        sprites[2].words.affine_coefficient = matrix.pc;
        sprites[3].words.affine_coefficient = matrix.pd;
        group = core->resources[INTRO_RESOURCE_SUBTITLE].handle.GetGroupData();
        parameters.x = GetIntroScenePixelX(core->resources[INTRO_RESOURCE_SUBTITLE]);
        parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_SUBTITLE]);
        parameters.priority = 0;
        parameters.tile_offset = core->resource9_tile_index;
        parameters.palette_offset = 0;
        parameters.affine_index = 0;
        if (core->sprite_matrix.pa == 0x100 && core->sprite_matrix.pd == 0x100)
            parameters.affine_mode = ST_OAM_AFFINE_NONE;
        else
            parameters.affine_mode = ST_OAM_AFFINE_NORMAL;
        parameters.mosaic = 1;
#if TITLE_HAS_SUBTITLE
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
#endif
    }

    group = core->resources[INTRO_RESOURCE_PLAYER].handle.GetGroupData();
    parameters.x = (GetIntroScenePixelX(core->resources[INTRO_RESOURCE_PLAYER]));
    parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_PLAYER]);
    parameters.priority = 0;
    parameters.tile_offset = GetIntroSceneTileIndex(core->player_tiles);
    parameters.palette_offset = GetIntroScenePaletteIndex(core->player_palette);
    parameters.affine_mode = ST_OAM_AFFINE_NONE;
    parameters.mosaic = 1;
    if (core->resources[INTRO_RESOURCE_PLAYER].flags.bits.group_changed < 0)
    {
        QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), GetIntroSceneTileIndex(core->player_tiles), 0,
            group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    SubmitIntroSceneShadow(core, parameters.x, parameters.y, INTRO_SHADOW_DEFAULT);

    group = core->resources[INTRO_RESOURCE_DOG].handle.GetGroupData();
    parameters.x = (GetIntroScenePixelX(core->resources[INTRO_RESOURCE_DOG]));
    parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_DOG]);
    parameters.priority = 0;
    parameters.tile_offset = GetIntroSceneTileIndex(core->dog_tiles);
    parameters.palette_offset = GetIntroScenePaletteIndex(core->dog_palette);
    parameters.mosaic = 1;
    if (core->resources[INTRO_RESOURCE_DOG].flags.bits.group_changed < 0)
    {
        QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), GetIntroSceneTileIndex(core->dog_tiles), 0,
            group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    SubmitIntroSceneShadow(core, parameters.x, parameters.y, INTRO_SHADOW_SMALL_ANIMAL);

    if (core->chicken_motion != INTRO_CHICKENS_HIDDEN)
    {

        group = core->resources[INTRO_RESOURCE_LEFT_CHICKEN].handle.GetGroupData();
        parameters.x = (GetIntroScenePixelX(core->resources[INTRO_RESOURCE_LEFT_CHICKEN]));
        parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_LEFT_CHICKEN]);
        parameters.priority = 0;
        parameters.tile_offset = GetIntroSceneTileIndex(core->chicken_tiles);
        parameters.palette_offset = GetIntroScenePaletteIndex(core->sheep_chicken_palette);
        parameters.mosaic = 1;
        if (core->resources[INTRO_RESOURCE_LEFT_CHICKEN].flags.bits.group_changed < 0)
        {
            QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
                group.tiles.GetData(), GetIntroSceneTileIndex(core->chicken_tiles), 0,
                group.tiles.GetByteCount());
        }
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
        if (parameters.y == 148)
            SubmitIntroSceneShadow(core, parameters.x, 148, INTRO_SHADOW_SMALL_ANIMAL);

        parameters.x = GetIntroScenePixelX(core->resources[INTRO_RESOURCE_RIGHT_CHICKEN]);
        parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_RIGHT_CHICKEN]);
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
        if (parameters.y == 148)
            SubmitIntroSceneShadow(core, parameters.x, 148, INTRO_SHADOW_SMALL_ANIMAL);
    }

    group = core->resources[INTRO_RESOURCE_HORSE].handle.GetGroupData();
    parameters.x = (GetIntroScenePixelX(core->resources[INTRO_RESOURCE_HORSE])) - core->background_scroll_x;
    parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_HORSE]);
    parameters.priority = 0;
    parameters.tile_offset = GetIntroSceneTileIndex(core->horse_tiles);
    parameters.palette_offset = GetIntroScenePaletteIndex(core->horse_palette);
    parameters.mosaic = 1;
    if (core->resources[INTRO_RESOURCE_HORSE].flags.bits.group_changed < 0)
    {
        QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), GetIntroSceneTileIndex(core->horse_tiles), 0,
            group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    SubmitIntroSceneShadow(core, parameters.x, parameters.y, INTRO_SHADOW_LIVESTOCK);

    group = core->resources[INTRO_RESOURCE_COW].handle.GetGroupData();
    parameters.x = (GetIntroScenePixelX(core->resources[INTRO_RESOURCE_COW]));
    parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_COW]);
    parameters.priority = 0;
    parameters.tile_offset = GetIntroSceneTileIndex(core->cow_tiles);
    parameters.palette_offset = GetIntroScenePaletteIndex(core->cow_palette);
    parameters.mosaic = 1;
    if (core->resources[INTRO_RESOURCE_COW].flags.bits.group_changed < 0)
    {
        QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), GetIntroSceneTileIndex(core->cow_tiles), 0,
            group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    SubmitIntroSceneShadow(core, parameters.x, parameters.y, INTRO_SHADOW_LIVESTOCK);

    group = core->resources[INTRO_RESOURCE_SHEEP].handle.GetGroupData();
    parameters.x = (GetIntroScenePixelX(core->resources[INTRO_RESOURCE_SHEEP]));
    parameters.y = GetIntroScenePixelY(core->resources[INTRO_RESOURCE_SHEEP]);
    parameters.priority = 0;
    parameters.tile_offset = GetIntroSceneTileIndex(core->sheep_tiles);
    parameters.palette_offset = GetIntroScenePaletteIndex(core->sheep_chicken_palette);
    parameters.mosaic = 1;
    if (core->resources[INTRO_RESOURCE_SHEEP].flags.bits.group_changed < 0)
    {
        QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), GetIntroSceneTileIndex(core->sheep_tiles), 0,
            group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    SubmitIntroSceneShadow(core, parameters.x, parameters.y, INTRO_SHADOW_LIVESTOCK);
}

void SubmitIntroSceneShadow(IntroSceneCore * core, int x, int y, int shadow_type)
{
    IntroSceneSpriteParameters parameters;
    switch (shadow_type)
    {
    case INTRO_SHADOW_SMALL_ANIMAL:
        ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_SHADOW].handle,
            ANIMATION_SHADOW_SMALL_ANIMAL);
        parameters.tile_offset = GetIntroSceneTileIndex(core->small_animal_shadow_tiles);
        break;
    case INTRO_SHADOW_DEFAULT:
        ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_SHADOW].handle,
            ANIMATION_SHADOW_DEFAULT);
        parameters.tile_offset = GetIntroSceneTileIndex(core->default_shadow_tiles);
        break;
    case INTRO_SHADOW_LIVESTOCK:
        ResolveIndexedResourceHandle(&core->resources[INTRO_RESOURCE_SHADOW].handle,
            ANIMATION_SHADOW_LIVESTOCK);
        parameters.tile_offset = GetIntroSceneTileIndex(core->livestock_shadow_tiles);
        break;
    }

    IndexedResourceGroupResult & group = parameters.group;
    IndexedResourceHandle const & handle = core->resources[INTRO_RESOURCE_SHADOW].handle;
    group = handle.GetGroupData();
    parameters.x = x;
    parameters.y = y;
    parameters.priority = 0;
    parameters.palette_offset = GetIntroScenePaletteIndex(core->shadow_palette);
    parameters.mosaic = 1;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
}

GameIntroScene::GameIntroScene()
{
    core = ConstructIntroSceneCore(::operator new(sizeof(IntroSceneCore)));
}

GameIntroScene::~GameIntroScene()
{
    delete core;
}

SceneTransitionOwner GameIntroScene::Run()
{
    return RunIntroSceneCore(core);
}
