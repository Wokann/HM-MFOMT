#include "graphics/archives/intro_title_screen/layout.h"
#include "hardware_blend_owner.hh"
#include "new.hh"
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
    new (InPlace, &state->handle) IndexedResourceHandle(archive, index, 0x100);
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
    InitializeIntroSceneResourceState(&core->resources[0], actors, 0x160);
    InitializeIntroSceneResourceState(&core->resources[1], actors, 0x366);
    InitializeIntroSceneResourceState(&core->resources[2], actors, 0x7B8);
    InitializeIntroSceneResourceState(&core->resources[3], actors, 0x2CA);
    InitializeIntroSceneResourceState(&core->resources[4], actors, 0x96C);
    InitializeIntroSceneResourceState(&core->resources[5], actors, 0x760);
    InitializeIntroSceneResourceState(&core->resources[6], actors, 0x760);
    InitializeIntroSceneResourceState(&core->resources[7], actors, ANIMATION_SHADOW_SMALL_ANIMAL);
    InitializeIntroSceneResourceState(&core->resources[8], intro, TITLE_LOGO);
#if TITLE_HAS_SUBTITLE
    InitializeIntroSceneResourceState(&core->resources[9], intro, TITLE_SUBTITLE);
#else
    InitializeIntroSceneResourceState(&core->resources[9], intro, TITLE_LOGO);
#endif
    InitializeIntroSceneResourceState(&core->resources[10], intro, TITLE_NEW_GAME);
    InitializeIntroSceneResourceState(&core->resources[11], intro, TITLE_CONTINUE);
    InitializeIntroSceneResourceState(&core->resources[12], intro, TITLE_COPYRIGHT);
    InitializeIntroSceneResourceState(&core->resources[13], small, 0);
    InitializeIntroSceneHardwareStateReservation(&core->state_reservation, 0, 0x300);
    new (InPlace, &core->pool_reservation) ObjPalettePoolOwner();
    core->pool_reservation.Reserve(9, 7);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6C78, 4);
    InitializeIntroSceneHardwarePoolHandle(&core->pool_handle_6C80);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6C88, 4);
    InitializeIntroSceneHardwarePoolHandle(&core->pool_handle_6C90);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6C98, 4);
    InitializeIntroSceneHardwarePoolHandle(&core->pool_handle_6CA0);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6CA8, 4);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6CB0, 2);
    InitializeIntroSceneHardwarePoolHandle(&core->pool_handle_6CB8);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6CC0, 2);
    InitializeIntroSceneHardwarePoolHandle(&core->pool_handle_6CC8);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6CD0, 1);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6CD8, 1);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6CE0, 3);
    InitializeIntroSceneHardwarePoolHandle(&core->pool_handle_6CE8);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6CF0, 5);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6CF8, 5);
    InitializeIntroSceneHardwarePoolHandle(&core->pool_handle_6D00);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6D08, 6);
    InitializeIntroSceneHardwarePoolHandle(&core->pool_handle_6D10);
    InitializeIntroSceneHardwareStateHandle(&core->state_handle_6D18, 2);
    InitializeIntroSceneHardwarePoolHandle(&core->pool_handle_6D20);
    core->run_state = 0;
    core->startup_hold_frames = 0;
    core->unk_6C6D = 0;
    core->continuation = 0;
    return core;
}

SceneTransitionOwner RunIntroSceneCore(IntroSceneCore * core)
{
    bool finished = false;
    do
    {
        switch (core->run_state)
        {
        case 0:
            StartIntroSceneCore(core);
            core->run_state = 1;
            break;
        case 1:
            if (RunIntroSceneSequence(core) == 1)
                goto choose_continuation;
            core->run_state = 0;
            break;
        }
    } while (!finished);

choose_continuation:
    if (core->continuation == 0)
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
    BeginHardwareBlend(&owner.object->blend, 0x889, 1, 0);
    GetHardwareCommandList(&core->state)->Append(owner.object);
    core->startup_phase = 0;
    core->music_players[0].Start(AUDIO_UNUSED_SLOT_000);

    bool finished = false;
    do
    {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (core->startup_phase)
        {
        case 0:
            if (!owner.IsQueued())
            {
                core->startup_hold_frames = 120;
                core->startup_phase = 1;
            }
            break;
        case 1:
            --core->startup_hold_frames;
            // START skips the hold, but both fades still run to completion.
            if (static_cast<u16>(GetHardwarePressedKeys(&core->state) & START_BUTTON))
                core->startup_hold_frames = 0;
            if (core->startup_hold_frames <= 0)
            {
                EndHardwareBlend(&owner.object->blend, 0x889, 1, 0);
                GetHardwareCommandList(&core->state)->Append(owner.object);
                core->startup_phase = 2;
            }
            break;
        case 2:
            if (!owner.IsQueued())
                finished = true;
            break;
        }
    } while (!finished);
}

extern "C" {
extern u8 const gSharedSceneBackgroundTiles[];
extern u16 const gSharedSceneBackgroundPalette[];
extern u8 const gSharedSceneBackgroundLayer1Tilemap[];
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
    BeginHardwareBlend(&owner.object->blend, 0x889, 1, 0);
    GetHardwareCommandList(&core->state)->Append(owner.object);
    core->music_players[0].Start(AUDIO_BGM_TITLE_SCREEN);
    core->sprite_matrix.pa = 0x400;
    core->sprite_matrix.pb = 0;
    core->sprite_matrix.pc = 0;
    core->sprite_matrix.pd = 0x400;
    core->startup_phase = 3;
    core->unk_6D30 = 224;
    core->unk_6C6D = 0;
    core->unk_6C6C = 0;

    i8 countdown = 0;
    i16 left_state = 0;
    i16 right_state = 0;
    i16 sound_state = 0;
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
                core->startup_phase = 11;
        }

        switch (core->startup_phase)
        {
        case 3:
            if (!owner.IsQueued())
                core->startup_phase = 4;
            break;
        case 4:
            if (static_cast<i16>(--core->unk_6D30) < 0)
                core->unk_6D30 = 0;
            core->resources[0].x -= 0xB000;
            if (core->resources[0].x <= 0x6FFFFF)
                core->resources[0].x = 0x700000;
            if (static_cast<i16>(core->unk_6D30) == 0 && core->resources[0].x == 0x700000)
            {
                ResolveIndexedResourceHandle(&core->resources[0].handle, 0x194);
                core->startup_hold_frames = 90;
                core->startup_phase = 5;
            }
            break;
        case 5:
            --core->startup_hold_frames;
            switch (core->startup_hold_frames)
            {
            case 60:
                ResolveIndexedResourceHandle(&core->resources[0].handle, 0x192);
                break;
            case 30:
                ResolveIndexedResourceHandle(&core->resources[0].handle, 0x195);
                break;
            }
            if (core->startup_hold_frames <= 0)
            {
                ResolveIndexedResourceHandle(&core->resources[0].handle, 0x1FD);
                core->music_players[1].Start(AUDIO_SFX_PLAYER_WHISTLE);
                core->startup_phase = 6;
            }
            break;
        case 6:
            if (core->resources[0].flags.bits.wrapped < 0)
            {
                ResolveIndexedResourceHandle(&core->resources[0].handle, 0x195);
                right_state = left_state = 1;
                core->startup_phase = 7;
            }
            break;
        case 7:
            core->resources[1].x -= 0x14000;
            if (core->resources[1].x <= 0x800000)
            {
                core->startup_hold_frames = 60;
                ResolveIndexedResourceHandle(&core->resources[0].handle, 0x1C2);
                sound_state = 1;
                core->resources[1].x = 0x800000;
                core->startup_phase = 8;
            }
            break;
        case 8:
            if (--core->startup_hold_frames <= 0)
                core->startup_phase = 9;
            break;
        case 9:
            core->resources[8].y += 0x18000;
            if (core->resources[8].y >= 0)
            {
                core->resources[8].y = 0;
                core->unk_6C6C = 1;
                reset_pending = true;
                sound_state = 3;
                core->startup_phase = 10;
            }
            break;
        case 10:
            core->sprite_matrix.pa -= 16;
            core->sprite_matrix.pd -= 16;
            if (core->sprite_matrix.pa == 0x100)
            {
                skipped = true;
                core->startup_phase = 12;
            }
            break;
        case 11:
            core->unk_6D30 = 0;
            core->resources[0].x = 0x700000;
            ResolveIndexedResourceHandle(&core->resources[0].handle, 0x192);
            ResolveIndexedResourceHandle(&core->resources[1].handle, 0x35C);
            core->resources[1].x = 0x800000;
            reset_pending = false;
            sound_state = 0;
            right_state = left_state = 2;
            core->unk_6C6C = 9;
            core->resources[8].y = 0;
            core->sprite_matrix.pa = 0x100;
            core->sprite_matrix.pd = 0x100;
            skipped = true;
            core->startup_phase = 12;
            break;
        case 12:
        {
            SramAccess access;
            if (GetSramSaveSlotMask(&access) == 0)
            {
                core->unk_6C6D = 1;
                core->continuation = 0;
                core->resources[10].x = TITLE_SINGLE_ITEM_X * 65536;
                ResolveIndexedResourceHandle(&core->resources[10].handle, TITLE_NEW_GAME_SELECTED);
                core->resources[13].x = TITLE_SINGLE_ITEM_X * 65536;
            }
            else
            {
                core->unk_6C6D = 2;
                core->continuation = 1;
                core->resources[10].x = TITLE_NEW_GAME_X * 65536;
                core->resources[11].x = TITLE_CONTINUE_X * 65536;
                ResolveIndexedResourceHandle(&core->resources[11].handle, TITLE_CONTINUE_SELECTED);
                core->resources[13].x = TITLE_CONTINUE_X * 65536;
            }
            core->startup_hold_frames = 0x924;
            core->startup_phase = 13;
            break;
        }
        case 13:
        {
            if (core->unk_6C6D == 2)
            {
                bool moved = false;
                if (static_cast<u16>(GetHardwarePressedKeys(&core->state) & DPAD_LEFT)
                    || static_cast<u16>(GetHardwarePressedKeys(&core->state) & DPAD_RIGHT))
                    moved = true;
                if (moved)
                {
                    core->continuation ^= 1;
                    if (core->continuation == 0)
                    {
                        ResolveIndexedResourceHandle(&core->resources[10].handle, TITLE_NEW_GAME_SELECTED);
                        ResolveIndexedResourceHandle(&core->resources[11].handle, TITLE_CONTINUE);
                        core->resources[13].x = TITLE_NEW_GAME_X * 65536;
                    }
                    else
                    {
                        ResolveIndexedResourceHandle(&core->resources[10].handle, TITLE_NEW_GAME);
                        ResolveIndexedResourceHandle(&core->resources[11].handle, TITLE_CONTINUE_SELECTED);
                        core->resources[13].x = TITLE_CONTINUE_X * 65536;
                    }
                    core->startup_hold_frames = 0x708;
                    core->music_players[1].Start(AUDIO_SFX_MENU_CURSOR);
                }
            }

            bool pressed = false;
            if (static_cast<u16>(GetHardwarePressedKeys(&core->state) & A_BUTTON)
                || static_cast<u16>(GetHardwarePressedKeys(&core->state) & START_BUTTON))
                pressed = true;
            if (pressed)
            {
                if (core->continuation == 0)
                {
                    ResolveIndexedResourceHandle(&core->resources[10].handle, TITLE_NEW_GAME_PRESSED);
                }
                else
                {
                    ResolveIndexedResourceHandle(&core->resources[11].handle, TITLE_CONTINUE_PRESSED);
                }
                core->startup_hold_frames = 60;
                core->music_players[1].Start(AUDIO_SFX_MENU_CONFIRM);
                core->startup_phase = 14;
            }
            else if (--core->startup_hold_frames <= 0)
                core->startup_phase = 15;
            break;
        }
        case 14:
            if (--core->startup_hold_frames <= 0)
            {
                confirmed = true;
                core->startup_phase = 15;
            }
            break;
        case 15:
        {
            HardwareBlendObject * object = owner.object;
            i16 step = 0x889;
            EndHardwareBlend(&object->blend, step, 1, 0);
            GetHardwareCommandList(&core->state)->Append(owner.object);
            core->startup_phase = 16;
            break;
        }
        case 16:
            if (!owner.IsQueued())
                finished = true;
            break;
        }

        if (reset_pending && core->resources[0].flags.bits.wrapped < 0)
        {
            ResolveIndexedResourceHandle(&core->resources[0].handle, 0x192);
            reset_pending = false;
        }

        switch (sound_state)
        {
        case 1:
            ResolveIndexedResourceHandle(&core->resources[1].handle, 0x394);
            core->music_players[1].Start(AUDIO_SFX_DOG_BARK);
            sound_state = 2;
            break;
        case 2:
            if (core->resources[1].flags.bits.wrapped < 0)
                core->music_players[1].StartIfChangedOrPaused(AUDIO_SFX_DOG_BARK);
            break;
        case 3:
            if (core->resources[1].flags.bits.wrapped < 0)
            {
                ResolveIndexedResourceHandle(&core->resources[1].handle, 0x35C);
                sound_state = 0;
            }
            break;
        }

        switch (left_state)
        {
        case 1:
            if (core->resources[3].x > 0xBC0000)
            {
                core->resources[3].x -= 0x6000;
                break;
            }
            // Reaching the target enters the same finalization as state 2.
        case 2:
            ResolveIndexedResourceHandle(&core->resources[3].handle, 0x2CE);
            core->resources[3].x = 0xBC0000;
            left_state = 0;
            break;
        }

        switch (right_state)
        {
        case 1:
            if (core->resources[4].x <= 0x3FFFFF)
            {
                core->resources[4].x += 0x8000;
                break;
            }
            // Reaching the target enters the same finalization as state 2.
        case 2:
            ResolveIndexedResourceHandle(&core->resources[4].handle, 0x970);
            core->resources[4].x = 0x400000;
            right_state = 0;
            break;
        }

        switch (core->unk_6C6C)
        {
        case 1:
            core->resources[5].y += 0x10000;
            core->resources[6].y = core->resources[5].y;
            core->resources[5].x -= 0x10000;
            core->resources[6].x += 0x10000;
            if (core->resources[5].y > 0x5FFFFF)
                core->unk_6C6C = 2;
            break;
        case 2:
            core->resources[5].y += 0x10000;
            core->resources[6].y = core->resources[5].y;
            core->resources[5].x += 0x10000;
            core->resources[6].x -= 0x10000;
            if (core->resources[5].y <= 0x93FFFF)
                break;
            core->unk_6C6C = 3;
            // Start the hold immediately when this movement completes.
        case 3:
        case 9:
            core->resources[5].x = 0x1C0000;
            core->resources[6].x = 0xD40000;
            core->resources[6].y = core->resources[5].y = 0x940000;
            if (core->unk_6C6C == 3)
                countdown = 30;
            else
            {
                ResolveIndexedResourceHandle(&core->resources[5].handle, 0x74C);
                ResolveIndexedResourceHandle(&core->resources[6].handle, 0x74C);
                countdown = 0;
            }
            core->unk_6C6C = 4;
            // The first countdown tick belongs to the same frame.
        case 4:
            if (--countdown < 0)
            {
                ResolveIndexedResourceHandle(&core->resources[5].handle, 0x74C);
                ResolveIndexedResourceHandle(&core->resources[6].handle, 0x74C);
                core->unk_6C6C = 5;
            }
            break;
        }

        GetHardwareDisplayState(&core->state)->SetBackgroundX(0, core->unk_6D30);
        GetHardwareDisplayState(&core->state)->SetBackgroundX(1, core->unk_6D30);
        GetHardwareDisplayState(&core->state)->SetBackgroundX(2, core->unk_6D30);
        GetHardwareDisplayState(&core->state)->SetBackgroundX(3, core->unk_6D30);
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

#if defined(REGION_JP)
// The Japanese initializer keeps the tilemap scratch space and resource
// pointers in a different stack layout from the C++ implementation below.
asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global InitializeIntroSceneSequenceResources\n"
    "    .type InitializeIntroSceneSequenceResources, %function\n"
    "    .thumb_func\n"
    "InitializeIntroSceneSequenceResources:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    ldr r4, .LIntroWord245\n"
    "    add sp, r4\n"
    "    adds r7, r0, #0\n"
    "    ldr r1, .LIntroWord246\n"
    "    movs r0, #0\n"
    "    movs r2, #0x20\n"
    "    bl FillHardwareDma3\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    ldr r1, .LIntroWord247\n"
    "    movs r5, #0x80\n"
    "    lsls r5, r5, #5\n"
    "    adds r0, r4, #0\n"
    "    adds r2, r5, #0\n"
    "    bl FillHardwareDma3\n"
    "    ldr r1, .LIntroWord248\n"
    "    adds r0, r4, #0\n"
    "    adds r2, r5, #0\n"
    "    bl FillHardwareDma3\n"
    "    ldr r1, .LIntroWord249\n"
    "    adds r0, r4, #0\n"
    "    adds r2, r5, #0\n"
    "    bl FillHardwareDma3\n"
    "    ldr r1, .LIntroWord250\n"
    "    adds r0, r4, #0\n"
    "    adds r2, r5, #0\n"
    "    bl FillHardwareDma3\n"
    "    ldr r0, .LIntroWord251\n"
    "    movs r1, #0xc0\n"
    "    lsls r1, r1, #0x13\n"
    "    bl Unpack\n"
    "    ldr r0, .LIntroWord252\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #0x13\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #2\n"
    "    bl CopyHardwareDma3\n"
    "    movs r4, #0\n"
    "    add r0, sp, #8\n"
    "    mov sb, r0\n"
    "    add r1, sp, #0x10\n"
    "    mov sl, r1\n"
    "    mov r2, sp\n"
    "    adds r2, #0x18\n"
    "    ldr r3, .LIntroWord253\n"
    "    add r3, sp\n"
    "    str r2, [r3]\n"
    "    mov r5, sp\n"
    "    adds r5, #0x20\n"
    "    ldr r0, .LIntroWord254\n"
    "    add r0, sp\n"
    "    str r5, [r0]\n"
    "    ldr r1, .LIntroWord255\n"
    "    adds r1, r7, r1\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #5\n"
    "    add r2, sp\n"
    "    str r1, [r2]\n"
    "    ldr r3, .LIntroWord256\n"
    "    adds r3, r7, r3\n"
    "    ldr r5, .LIntroWord257\n"
    "    add r5, sp\n"
    "    str r3, [r5]\n"
    "    ldr r0, .LIntroWord258\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, .LIntroWord259\n"
    "    add r1, sp\n"
    "    str r0, [r1]\n"
    "    ldr r2, .LIntroWord260\n"
    "    adds r2, r7, r2\n"
    "    ldr r3, .LIntroWord261\n"
    "    add r3, sp\n"
    "    str r2, [r3]\n"
    "    ldr r5, .LIntroWord262\n"
    "    adds r5, r7, r5\n"
    "    ldr r0, .LIntroWord263\n"
    "    add r0, sp\n"
    "    str r5, [r0]\n"
    "    ldr r1, .LIntroWord264\n"
    "    adds r1, r7, r1\n"
    "    movs r2, #0x81\n"
    "    lsls r2, r2, #5\n"
    "    add r2, sp\n"
    "    str r1, [r2]\n"
    "    ldr r3, .LIntroWord265\n"
    "    adds r3, r7, r3\n"
    "    ldr r5, .LIntroWord266\n"
    "    add r5, sp\n"
    "    str r3, [r5]\n"
    "    ldr r0, .LIntroWord267\n"
    "    adds r0, r7, r0\n"
    "    ldr r1, .LIntroWord268\n"
    "    add r1, sp\n"
    "    str r0, [r1]\n"
    "    ldr r2, .LIntroWord269\n"
    "    adds r2, r7, r2\n"
    "    ldr r3, .LIntroWord270\n"
    "    add r3, sp\n"
    "    str r2, [r3]\n"
    "    ldr r5, .LIntroWord271\n"
    "    adds r5, r7, r5\n"
    "    ldr r0, .LIntroWord272\n"
    "    add r0, sp\n"
    "    str r5, [r0]\n"
    ".LIntroStep5:\n"
    "    ldr r1, .LIntroWord273\n"
    "    lsls r0, r4, #2\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov r1, sp\n"
    "    bl Unpack\n"
    "    lsls r0, r4, #0xc\n"
    "    movs r3, #0\n"
    "    adds r4, #1\n"
    "    mov r8, r4\n"
    "    ldr r1, .LIntroWord274\n"
    "    adds r1, r7, r1\n"
    "    ldr r2, .LIntroWord275\n"
    "    add r2, sp\n"
    "    str r1, [r2]\n"
    "    ldr r4, .LIntroWord276\n"
    "    adds r4, r7, r4\n"
    "    ldr r5, .LIntroWord277\n"
    "    add r5, sp\n"
    "    str r4, [r5]\n"
    "    movs r1, #0xc0\n"
    "    lsls r1, r1, #8\n"
    "    adds r1, r1, r0\n"
    "    mov ip, r1\n"
    ".LIntroStep4:\n"
    "    lsls r2, r3, #6\n"
    "    lsls r1, r3, #7\n"
    "    adds r6, r3, #1\n"
    "    add r0, sp, #0x40\n"
    "    adds r4, r1, r0\n"
    "    mov r5, sp\n"
    "    adds r3, r1, r5\n"
    "    add r2, ip\n"
    "    movs r5, #0x1f\n"
    ".LIntroStep3:\n"
    "    movs r0, #0xc0\n"
    "    lsls r0, r0, #0x13\n"
    "    adds r1, r2, r0\n"
    "    ldrh r0, [r3]\n"
    "    strh r0, [r1]\n"
    "    ldr r0, .LIntroWord278\n"
    "    adds r1, r2, r0\n"
    "    ldrh r0, [r4]\n"
    "    strh r0, [r1]\n"
    "    adds r4, #2\n"
    "    adds r3, #2\n"
    "    adds r2, #2\n"
    "    subs r5, #1\n"
    "    cmp r5, #0\n"
    "    bge .LIntroStep3\n"
    "    adds r3, r6, #0\n"
    "    cmp r3, #0x1f\n"
    "    ble .LIntroStep4\n"
    "    mov r4, r8\n"
    "    cmp r4, #3\n"
    "    ble .LIntroStep5\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    movs r3, #0xfa\n"
    "    lsls r3, r3, #5\n"
    "    adds r2, r3, #0\n"
    "    strh r2, [r1]\n"
    "    movs r4, #0\n"
    "    strh r2, [r0]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r2, sp\n"
    "    ldr r5, .LIntroWord279\n"
    "    adds r1, r5, #0\n"
    "    strh r1, [r2]\n"
    "    strh r1, [r0, #8]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r2, sp\n"
    "    ldr r3, .LIntroWord280\n"
    "    adds r1, r3, #0\n"
    "    strh r1, [r2]\n"
    "    strh r1, [r0, #0xa]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r2, sp\n"
    "    ldr r5, .LIntroWord281\n"
    "    adds r1, r5, #0\n"
    "    strh r1, [r2]\n"
    "    strh r1, [r0, #0xc]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r2, sp\n"
    "    ldr r3, .LIntroWord282\n"
    "    adds r1, r3, #0\n"
    "    strh r1, [r2]\n"
    "    strh r1, [r0, #0xe]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x10]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x12]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x14]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x16]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x18]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x1a]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x1c]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    mov r1, sp\n"
    "    strh r4, [r1]\n"
    "    strh r4, [r0, #0x1e]\n"
    "    mov r0, sp\n"
    "    str r4, [sp]\n"
    "    strh r4, [r0, #4]\n"
    "    str r4, [sp, #8]\n"
    "    mov r5, sb\n"
    "    strh r4, [r5, #4]\n"
    "    str r4, [sp, #0x10]\n"
    "    mov r0, sl\n"
    "    strh r4, [r0, #4]\n"
    "    str r4, [sp, #0x18]\n"
    "    ldr r1, .LIntroWord253\n"
    "    add r1, sp\n"
    "    ldr r1, [r1]\n"
    "    strh r4, [r1, #4]\n"
    "    ldr r2, .LIntroWord283\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    movs r4, #0x80\n"
    "    lsls r4, r4, #5\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x20\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    ldr r5, .LIntroWord254\n"
    "    add r5, sp\n"
    "    ldr r6, [r5]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r4, r5}\n"
    "    stm r1!, {r4, r5}\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r1, #0x90\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, .LIntroWord284\n"
    "    movs r2, #0xe0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep9\n"
    "    mov r3, sb\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep9:\n"
    "    ldr r1, .LIntroWord285\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r1, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep10\n"
    "    mov r4, sb\n"
    "    ldrh r1, [r4, #4]\n"
    ".LIntroStep10:\n"
    "    lsrs r0, r1, #5\n"
    "    ldr r5, .LIntroWord286\n"
    "    adds r4, r7, r5\n"
    "    strh r0, [r4]\n"
    "    ldr r1, .LIntroWord287\n"
    "    adds r0, r7, r1\n"
    "    movs r2, #0xf0\n"
    "    lsls r2, r2, #0xf\n"
    "    mov r8, r2\n"
    "    str r2, [r0]\n"
    "    ldr r3, .LIntroWord288\n"
    "    adds r1, r7, r3\n"
    "    ldr r0, .LIntroWord289\n"
    "    str r0, [r1]\n"
    "    subs r5, #0xa0\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0]\n"
    "    ldr r2, [r1]\n"
    "    mov ip, r2\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r3, .LIntroWord257\n"
    "    add r3, sp\n"
    "    ldr r3, [r3]\n"
    "    ldr r0, [r3]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    mov r5, ip\n"
    "    ldr r3, [r5, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    ldr r3, [sp, #8]\n"
    "    movs r5, #0\n"
    "    ldrsh r0, [r4, r5]\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord285\n"
    "    adds r1, r0, r2\n"
    "    movs r2, #0\n"
    "    cmp r3, #0\n"
    "    beq .LIntroStep11\n"
    "    mov r4, sb\n"
    "    ldrh r2, [r4, #4]\n"
    ".LIntroStep11:\n"
    "    adds r0, r3, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r5, .LIntroWord290\n"
    "    adds r0, r7, r5\n"
    "    mov r1, r8\n"
    "    str r1, [r0]\n"
    "    ldr r2, .LIntroWord291\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #0xb0\n"
    "    lsls r0, r0, #0xf\n"
    "    str r0, [r1]\n"
    "    ldr r3, .LIntroWord292\n"
    "    adds r4, r7, r3\n"
    "    movs r1, #0xb0\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, .LIntroWord259\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r4, r5}\n"
    "    stm r1!, {r2, r4, r5}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    ldr r4, [sp, #0x10]\n"
    "    movs r5, #0xdb\n"
    "    lsls r5, r5, #7\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord293\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep14\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep14:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, .LIntroWord294\n"
    "    adds r0, r7, r4\n"
    "    movs r5, #0x84\n"
    "    lsls r5, r5, #0x11\n"
    "    str r5, [r0]\n"
    "    ldr r1, .LIntroWord295\n"
    "    adds r0, r7, r1\n"
    "    movs r2, #0x94\n"
    "    lsls r2, r2, #0x10\n"
    "    mov r8, r2\n"
    "    str r2, [r0]\n"
    "    ldr r3, .LIntroWord296\n"
    "    adds r4, r7, r3\n"
    "    ldr r1, .LIntroWord297\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, .LIntroWord261\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    b .LIntroStep15\n"
    "    .align 2, 0\n"
    ".LIntroWord245: .word 0xffffefc8\n"
    ".LIntroWord246: .word 0x6007fe0\n"
    ".LIntroWord247: .word 0x600c000\n"
    ".LIntroWord248: .word 0x600d000\n"
    ".LIntroWord249: .word 0x600e000\n"
    ".LIntroWord250: .word 0x600f000\n"
    ".LIntroWord251: .word gIntroSceneStartupTiles\n"
    ".LIntroWord252: .word gIntroSceneStartupPaletteBanks\n"
    ".LIntroWord253: .word 0x102c\n"
    ".LIntroWord254: .word 0x1030\n"
    ".LIntroWord255: .word 0x6ca4\n"
    ".LIntroWord256: .word 0x6cc4\n"
    ".LIntroWord257: .word 0x1004\n"
    ".LIntroWord258: .word 0x6ba4\n"
    ".LIntroWord259: .word 0x1014\n"
    ".LIntroWord260: .word 0x6bc4\n"
    ".LIntroWord261: .word 0x1018\n"
    ".LIntroWord262: .word 0x6be4\n"
    ".LIntroWord263: .word 0x101c\n"
    ".LIntroWord264: .word 0x6c04\n"
    ".LIntroWord265: .word 0x6c24\n"
    ".LIntroWord266: .word 0x1024\n"
    ".LIntroWord267: .word 0x6c44\n"
    ".LIntroWord268: .word 0x1028\n"
    ".LIntroWord269: .word 0x6c84\n"
    ".LIntroWord270: .word 0x1034\n"
    ".LIntroWord271: .word 0x6ce4\n"
    ".LIntroWord272: .word 0x1008\n"
    ".LIntroWord273: .word gIntroSceneStartupBgTilemaps\n"
    ".LIntroWord274: .word 0x6d04\n"
    ".LIntroWord275: .word 0x100c\n"
    ".LIntroWord276: .word 0x6d24\n"
    ".LIntroWord277: .word 0x1010\n"
    ".LIntroWord278: .word 0x6000800\n"
    ".LIntroWord279: .word 0x5843\n"
    ".LIntroWord280: .word 0x5a42\n"
    ".LIntroWord281: .word 0x5c41\n"
    ".LIntroWord282: .word 0x5e40\n"
    ".LIntroWord283: .word 0x6ca0\n"
    ".LIntroWord284: .word 0x5000320\n"
    ".LIntroWord285: .word 0x6010000\n"
    ".LIntroWord286: .word 0x6d60\n"
    ".LIntroWord287: .word 0x6cb8\n"
    ".LIntroWord288: .word 0x6cbc\n"
    ".LIntroWord289: .word 0xffc80000\n"
    ".LIntroWord290: .word 0x6cd8\n"
    ".LIntroWord291: .word 0x6cdc\n"
    ".LIntroWord292: .word 0x6ba0\n"
    ".LIntroWord293: .word 0x5000200\n"
    ".LIntroWord294: .word 0x6bb8\n"
    ".LIntroWord295: .word 0x6bbc\n"
    ".LIntroWord296: .word 0x6bc0\n"
    ".LIntroWord297: .word 0x366\n"
    ".LIntroStep15:\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    ldr r4, [sp, #0x10]\n"
    "    ldr r1, .LIntroWord544\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord545\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep16\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep16:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, .LIntroWord546\n"
    "    adds r0, r7, r4\n"
    "    str r5, [r0]\n"
    "    ldr r5, .LIntroWord547\n"
    "    adds r0, r7, r5\n"
    "    mov r1, r8\n"
    "    str r1, [r0]\n"
    "    ldr r2, .LIntroWord548\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, .LIntroWord549\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r4, r5}\n"
    "    stm r1!, {r2, r4, r5}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    ldr r4, [sp, #0x10]\n"
    "    ldr r5, .LIntroWord550\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord545\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep17\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep17:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, .LIntroWord551\n"
    "    adds r0, r7, r4\n"
    "    movs r5, #0xa0\n"
    "    lsls r5, r5, #0xe\n"
    "    str r5, [r0]\n"
    "    ldr r0, .LIntroWord552\n"
    "    adds r1, r7, r0\n"
    "    movs r0, #0xa8\n"
    "    lsls r0, r0, #0xf\n"
    "    str r0, [r1]\n"
    "    movs r1, #0xd8\n"
    "    lsls r1, r1, #7\n"
    "    adds r4, r7, r1\n"
    "    ldr r1, .LIntroWord553\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    movs r4, #0x81\n"
    "    lsls r4, r4, #5\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r4, r5}\n"
    "    stm r1!, {r2, r4, r5}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    ldr r4, [sp, #0x10]\n"
    "    ldr r5, .LIntroWord554\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord545\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep18\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep18:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, .LIntroWord555\n"
    "    adds r1, r7, r4\n"
    "    movs r0, #0x88\n"
    "    lsls r0, r0, #0x11\n"
    "    str r0, [r1]\n"
    "    ldr r5, .LIntroWord556\n"
    "    adds r0, r7, r5\n"
    "    mov r1, r8\n"
    "    str r1, [r0]\n"
    "    ldr r2, .LIntroWord557\n"
    "    adds r4, r7, r2\n"
    "    ldr r1, .LIntroWord558\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, .LIntroWord559\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r4, r5}\n"
    "    stm r1!, {r2, r4, r5}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    ldr r5, .LIntroWord560\n"
    "    adds r1, r7, r5\n"
    "    ldr r0, .LIntroWord561\n"
    "    str r0, [r1]\n"
    "    ldr r1, .LIntroWord562\n"
    "    adds r0, r7, r1\n"
    "    mov r2, r8\n"
    "    str r2, [r0]\n"
    "    ldr r3, .LIntroWord563\n"
    "    adds r4, r7, r3\n"
    "    movs r5, #0xec\n"
    "    lsls r5, r5, #3\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r5, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, .LIntroWord564\n"
    "    adds r0, r7, r1\n"
    "    adds r1, r5, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, .LIntroWord565\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r4, r5}\n"
    "    stm r1!, {r2, r4, r5}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    ldr r4, [sp, #0x10]\n"
    "    ldr r5, .LIntroWord566\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord545\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep19\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep19:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, .LIntroWord567\n"
    "    adds r0, r7, r4\n"
    "    movs r5, #0xa0\n"
    "    lsls r5, r5, #0xe\n"
    "    str r5, [r0]\n"
    "    ldr r1, .LIntroWord568\n"
    "    adds r0, r7, r1\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #0xe\n"
    "    str r2, [r0]\n"
    "    ldr r3, .LIntroWord569\n"
    "    adds r1, r7, r3\n"
    "    movs r0, #0xc8\n"
    "    lsls r0, r0, #0x10\n"
    "    str r0, [r1]\n"
    "    adds r4, #0x24\n"
    "    adds r0, r7, r4\n"
    "    str r2, [r0]\n"
    "    movs r5, #0xd9\n"
    "    lsls r5, r5, #7\n"
    "    adds r4, r7, r5\n"
    "    ldr r1, .LIntroWord570\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    ldr r0, .LIntroWord571\n"
    "    add r0, sp\n"
    "    ldr r0, [r0]\n"
    "    mov r8, r0\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    ldr r5, [sp, #0x10]\n"
    "    ldr r1, .LIntroWord572\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord545\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep20\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep20:\n"
    "    adds r0, r5, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r5, [sp, #8]\n"
    "    ldr r1, .LIntroWord573\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord574\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep22\n"
    "    mov r3, sb\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep22:\n"
    "    adds r0, r5, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r1, .LIntroWord575\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    mov r5, r8\n"
    "    ldr r0, [r5]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    ldr r5, [sp, #8]\n"
    "    ldr r1, .LIntroWord576\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord574\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep23\n"
    "    mov r3, sb\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep23:\n"
    "    adds r0, r5, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r1, .LIntroWord577\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, .LIntroWord571\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r4, r5}\n"
    "    stm r1!, {r2, r4, r5}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    ldr r4, [sp, #8]\n"
    "    ldr r5, .LIntroWord578\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord574\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep24\n"
    "    mov r3, sb\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep24:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r5, .LIntroWord579\n"
    "    adds r4, r7, r5\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, .LIntroWord580\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r4, r5}\n"
    "    stm r1!, {r2, r4, r5}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    ldr r4, [sp, #0x10]\n"
    "    movs r5, #0xdc\n"
    "    lsls r5, r5, #7\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord545\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep25\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep25:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, [sp, #8]\n"
    "    ldr r5, .LIntroWord581\n"
    "    adds r0, r7, r5\n"
    "    b .LIntroStep26\n"
    "    .align 2, 0\n"
    ".LIntroWord544: .word 0x6db8\n"
    ".LIntroWord545: .word 0x5000200\n"
    ".LIntroWord546: .word 0x6bd8\n"
    ".LIntroWord547: .word 0x6bdc\n"
    ".LIntroWord548: .word 0x6be0\n"
    ".LIntroWord549: .word 0x101c\n"
    ".LIntroWord550: .word 0x6d90\n"
    ".LIntroWord551: .word 0x6bf8\n"
    ".LIntroWord552: .word 0x6bfc\n"
    ".LIntroWord553: .word 0x2ca\n"
    ".LIntroWord554: .word 0x6da0\n"
    ".LIntroWord555: .word 0x6c18\n"
    ".LIntroWord556: .word 0x6c1c\n"
    ".LIntroWord557: .word 0x6c20\n"
    ".LIntroWord558: .word 0x96c\n"
    ".LIntroWord559: .word 0x1024\n"
    ".LIntroWord560: .word 0x6c38\n"
    ".LIntroWord561: .word 0xfff00000\n"
    ".LIntroWord562: .word 0x6c3c\n"
    ".LIntroWord563: .word 0x6c40\n"
    ".LIntroWord564: .word 0x6c60\n"
    ".LIntroWord565: .word 0x1028\n"
    ".LIntroWord566: .word 0x6dc8\n"
    ".LIntroWord567: .word 0x6c58\n"
    ".LIntroWord568: .word 0x6c5c\n"
    ".LIntroWord569: .word 0x6c78\n"
    ".LIntroWord570: .word 0x962\n"
    ".LIntroWord571: .word 0x1034\n"
    ".LIntroWord572: .word 0x6de8\n"
    ".LIntroWord573: .word 0x6dd0\n"
    ".LIntroWord574: .word 0x6010000\n"
    ".LIntroWord575: .word 0x963\n"
    ".LIntroWord576: .word 0x6dd8\n"
    ".LIntroWord577: .word 0x964\n"
    ".LIntroWord578: .word 0x6de0\n"
    ".LIntroWord579: .word 0x6ce0\n"
    ".LIntroWord580: .word 0x1008\n"
    ".LIntroWord581: .word 0x6df0\n"
    ".LIntroStep26:\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord689\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep27\n"
    "    mov r3, sb\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep27:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, .LIntroWord690\n"
    "    adds r0, r7, r4\n"
    "    movs r5, #0x80\n"
    "    lsls r5, r5, #0x10\n"
    "    str r5, [r0]\n"
    "    movs r0, #0xda\n"
    "    lsls r0, r0, #7\n"
    "    adds r4, r7, r0\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #5\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, .LIntroWord691\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    ldr r4, [sp, #8]\n"
    "    ldr r1, .LIntroWord692\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord689\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep28\n"
    "    mov r3, sb\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep28:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, .LIntroWord693\n"
    "    adds r0, r7, r4\n"
    "    str r5, [r0]\n"
    "    ldr r5, .LIntroWord694\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, .LIntroWord695\n"
    "    add r4, sp\n"
    "    ldr r4, [r4]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    adds r0, r6, #0\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r4, r5}\n"
    "    stm r1!, {r2, r4, r5}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    ldr r4, [sp, #0x10]\n"
    "    ldr r5, .LIntroWord696\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord697\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep29\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep29:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, [sp, #8]\n"
    "    ldr r5, .LIntroWord698\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord689\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep30\n"
    "    mov r3, sb\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep30:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, .LIntroWord699\n"
    "    adds r1, r7, r4\n"
    "    movs r0, #0xf0\n"
    "    lsls r0, r0, #0xf\n"
    "    str r0, [r1]\n"
    "    ldr r5, .LIntroWord700\n"
    "    adds r1, r7, r5\n"
    "    movs r0, #0x90\n"
    "    lsls r0, r0, #0x10\n"
    "    str r0, [r1]\n"
    "    ldr r0, .LIntroWord701\n"
    "    adds r1, r7, r0\n"
    "    adds r0, r6, #0\n"
    "    movs r2, #0\n"
    "    bl GetGroupData__C22IndexedResourceArchiveUi\n"
    "    mov r1, sp\n"
    "    adds r0, r6, #0\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r4, r5}\n"
    "    stm r1!, {r4, r5}\n"
    "    ldr r4, [sp, #0x10]\n"
    "    ldr r1, .LIntroWord702\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord697\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #0x10]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep32\n"
    "    mov r3, sl\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep32:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, [sp, #8]\n"
    "    ldr r5, .LIntroWord703\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    lsls r0, r0, #5\n"
    "    ldr r2, .LIntroWord689\n"
    "    adds r1, r0, r2\n"
    "    ldr r0, [sp, #8]\n"
    "    movs r2, #0\n"
    "    cmp r0, #0\n"
    "    beq .LIntroStep33\n"
    "    mov r3, sb\n"
    "    ldrh r2, [r3, #4]\n"
    ".LIntroStep33:\n"
    "    adds r0, r4, #0\n"
    "    bl CopyHardwareDma3\n"
    "    ldr r4, .LIntroWord704\n"
    "    adds r1, r7, r4\n"
    "    movs r0, #0x88\n"
    "    lsls r0, r0, #0x10\n"
    "    str r0, [r1]\n"
    "    ldr r3, .LIntroWord705\n"
    "    add sp, r3\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    "    .align 2, 0\n"
    ".LIntroWord689: .word 0x6010000\n"
    ".LIntroWord690: .word 0x6cfc\n"
    ".LIntroWord691: .word 0x100c\n"
    ".LIntroWord692: .word 0x6df8\n"
    ".LIntroWord693: .word 0x6d1c\n"
    ".LIntroWord694: .word 0x6d20\n"
    ".LIntroWord695: .word 0x1010\n"
    ".LIntroWord696: .word 0x6e10\n"
    ".LIntroWord697: .word 0x5000200\n"
    ".LIntroWord698: .word 0x6e08\n"
    ".LIntroWord699: .word 0x6d38\n"
    ".LIntroWord700: .word 0x6d3c\n"
    ".LIntroWord701: .word 0x6b40\n"
    ".LIntroWord702: .word 0x6e20\n"
    ".LIntroWord703: .word 0x6e18\n"
    ".LIntroWord704: .word 0x6d5c\n"
    ".LIntroWord705: .word 0x1038\n"
    "    .size InitializeIntroSceneSequenceResources, .-InitializeIntroSceneSequenceResources\n"
);
#elif defined(REGION_US)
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
    group = core->resources[8].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData() + 9, OBJ_PLTT_BANKS[9], 7 * PLTT_SIZE_4BPP);
    CopyHardwareDma3(group.tiles.GetData(), OBJ_VRAM_TILES[0], group.tiles.GetByteCount());
    core->resource9_tile_index = group.tiles.GetByteCount() / TILE_SIZE_4BPP;
    core->resources[8].x = TITLE_CENTER_X * 65536;
    core->resources[8].y = TITLE_LOGO_START_Y * 65536;
    group = core->resources[9].handle.GetGroupData();
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[core->resource9_tile_index],
        group.tiles.GetByteCount());
    core->resources[9].x = TITLE_CENTER_X * 65536;
    core->resources[9].y = TITLE_SUBTITLE_Y * 65536;

    ResolveIndexedResourceHandle(&core->resources[0].handle, 0x160);
    group = core->resources[0].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->pool_handle_6C80)],
        group.palettes.GetByteCount());
    core->resources[0].x = 264 * 65536;
    core->resources[0].y = 148 * 65536;

    ResolveIndexedResourceHandle(&core->resources[1].handle, 0x366);
    group = core->resources[1].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->pool_handle_6CB8)],
        group.palettes.GetByteCount());
    core->resources[1].x = 264 * 65536;
    core->resources[1].y = 148 * 65536;

    group = core->resources[2].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->pool_handle_6C90)],
        group.palettes.GetByteCount());
    core->resources[2].x = 40 * 65536;
    core->resources[2].y = 84 * 65536;

    ResolveIndexedResourceHandle(&core->resources[3].handle, 0x2CA);
    group = core->resources[3].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->pool_handle_6CA0)],
        group.palettes.GetByteCount());
    core->resources[3].x = 272 * 65536;
    core->resources[3].y = 148 * 65536;

    ResolveIndexedResourceHandle(&core->resources[4].handle, 0x96C);
    group = core->resources[4].handle.GetGroupData();
    core->resources[4].x = -16 * 65536;
    core->resources[4].y = 148 * 65536;

    ResolveIndexedResourceHandle(&core->resources[5].handle, 0x760);
    ResolveIndexedResourceHandle(&core->resources[6].handle, 0x760);
    group = core->resources[5].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->pool_handle_6CC8)],
        group.palettes.GetByteCount());
    core->resources[5].x = 40 * 65536;
    core->resources[5].y = 32 * 65536;
    core->resources[6].x = 200 * 65536;
    core->resources[6].y = 32 * 65536;

    ResolveIndexedResourceHandle(&core->resources[7].handle, ANIMATION_SHADOW_SMALL_ANIMAL);
    group = core->resources[7].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->pool_handle_6CE8)],
        group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->state_handle_6CD0)],
        group.tiles.GetByteCount());
    ResolveIndexedResourceHandle(&core->resources[7].handle, ANIMATION_SHADOW_DEFAULT);
    group = core->resources[7].handle.GetGroupData();
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->state_handle_6CD8)],
        group.tiles.GetByteCount());
    ResolveIndexedResourceHandle(&core->resources[7].handle, ANIMATION_SHADOW_LIVESTOCK);
    group = core->resources[7].handle.GetGroupData();
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->state_handle_6CE0)],
        group.tiles.GetByteCount());

    ResolveIndexedResourceHandle(&core->resources[10].handle, TITLE_NEW_GAME);
    group = core->resources[10].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->pool_handle_6D00)],
        group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->state_handle_6CF0)],
        group.tiles.GetByteCount());
    core->resources[10].y = TITLE_MENU_Y * 65536;
    ResolveIndexedResourceHandle(&core->resources[11].handle, TITLE_CONTINUE);
    group = core->resources[11].handle.GetGroupData();
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->state_handle_6CF8)],
        group.tiles.GetByteCount());
    core->resources[11].y = TITLE_MENU_Y * 65536;

    group = core->resources[12].handle.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->pool_handle_6D10)],
        group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->state_handle_6D08)],
        group.tiles.GetByteCount());
    core->resources[12].x = TITLE_CENTER_X * 65536;
    core->resources[12].y = TITLE_COPYRIGHT_Y * 65536;

    group = core->small_archive.GetGroupData(0);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[GetIntroScenePaletteIndex(core->pool_handle_6D20)],
        group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[GetIntroSceneTileIndex(core->state_handle_6D18)],
        group.tiles.GetByteCount());
    core->resources[13].y = TITLE_CURSOR_Y * 65536;

    // These dead updates preserve the old compiler's allocation of the tilemap loop.
    ++remaining, ++remaining, ++remaining, ++remaining;
    ++remaining, ++remaining, ++remaining, ++remaining;
    ++remaining, ++remaining, ++remaining, ++remaining;
    ++remaining, ++remaining;
}
#endif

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
    core->resources[0].flags.raw = UpdateIndexedResourceHandle(&core->resources[0].handle).value;
    core->resources[1].flags.raw = UpdateIndexedResourceHandle(&core->resources[1].handle).value;
    core->resources[2].flags.raw = UpdateIndexedResourceHandle(&core->resources[2].handle).value;
    core->resources[3].flags.raw = UpdateIndexedResourceHandle(&core->resources[3].handle).value;
    core->resources[4].flags.raw = UpdateIndexedResourceHandle(&core->resources[4].handle).value;
    core->resources[5].flags.raw = UpdateIndexedResourceHandle(&core->resources[5].handle).value;

    if (core->unk_6C6D != 0)
    {
        group = core->resources[12].handle.GetGroupData();
        parameters.x = GetIntroScenePixelX(core->resources[12]);
        parameters.y = GetIntroScenePixelY(core->resources[12]);
        parameters.priority = 0;
        parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6D08);
        parameters.palette_offset = GetIntroScenePaletteIndex(core->pool_handle_6D10);
        parameters.mosaic = 1;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);

        core->resources[10].flags.raw = UpdateIndexedResourceHandle(&core->resources[10].handle).value;
        group = core->resources[10].handle.GetGroupData();
        parameters.x = GetIntroScenePixelX(core->resources[10]);
        parameters.y = GetIntroScenePixelY(core->resources[10]);
        parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6CF0);
        parameters.palette_offset = GetIntroScenePaletteIndex(core->pool_handle_6D00);
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);

        if (core->unk_6C6D == 2)
        {
            core->resources[11].flags.raw = UpdateIndexedResourceHandle(&core->resources[11].handle).value;
            group = core->resources[11].handle.GetGroupData();
            parameters.x = GetIntroScenePixelX(core->resources[11]);
            parameters.y = GetIntroScenePixelY(core->resources[11]);
            parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6CF8);
            parameters.palette_offset = GetIntroScenePaletteIndex(core->pool_handle_6D00);
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                group.sprites.Data(), group.sprites.Count(), &parameters);
        }

        UpdateIndexedResourceHandle(&core->resources[13].handle);
        group = core->resources[13].handle.GetGroupData();
        parameters.x = GetIntroScenePixelX(core->resources[13]);
        parameters.y = GetIntroScenePixelY(core->resources[13]);
        parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6D18);
        parameters.palette_offset = GetIntroScenePaletteIndex(core->pool_handle_6D20);
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
    }

    group = core->resources[8].handle.GetGroupData();
    parameters.x = GetIntroScenePixelX(core->resources[8]);
    parameters.y = GetIntroScenePixelY(core->resources[8]);
    parameters.priority = 0;
    parameters.tile_offset = 0;
    parameters.palette_offset = 0;
    parameters.mosaic = 1;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);

    if (core->startup_phase > 9)
    {
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
        IndexedResourceSpriteMatrix const & matrix = core->sprite_matrix;
        HardwareSpriteOamSlot * sprites = buffer->sprites;
        sprites[0].words.affine_coefficient = matrix.pa;
        sprites[1].words.affine_coefficient = matrix.pb;
        sprites[2].words.affine_coefficient = matrix.pc;
        sprites[3].words.affine_coefficient = matrix.pd;
        group = core->resources[9].handle.GetGroupData();
        parameters.x = GetIntroScenePixelX(core->resources[9]);
        parameters.y = GetIntroScenePixelY(core->resources[9]);
        parameters.priority = 0;
        parameters.tile_offset = core->resource9_tile_index;
        parameters.palette_offset = 0;
        parameters.affine_index = 0;
        if (core->sprite_matrix.pa == 0x100 && core->sprite_matrix.pd == 0x100)
            parameters.affine_mode = 0;
        else
            parameters.affine_mode = 1;
        parameters.mosaic = 1;
#if TITLE_HAS_SUBTITLE
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
#endif
    }

    group = core->resources[0].handle.GetGroupData();
    parameters.x = (GetIntroScenePixelX(core->resources[0]));
    parameters.y = GetIntroScenePixelY(core->resources[0]);
    parameters.priority = 0;
    parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6C78);
    parameters.palette_offset = GetIntroScenePaletteIndex(core->pool_handle_6C80);
    parameters.affine_mode = 0;
    parameters.mosaic = 1;
    if (core->resources[0].flags.bits.group_changed < 0)
    {
        QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), GetIntroSceneTileIndex(core->state_handle_6C78), 0,
            group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    SubmitIntroSceneSprite(core, parameters.x, parameters.y, 1);

    group = core->resources[1].handle.GetGroupData();
    parameters.x = (GetIntroScenePixelX(core->resources[1]));
    parameters.y = GetIntroScenePixelY(core->resources[1]);
    parameters.priority = 0;
    parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6CB0);
    parameters.palette_offset = GetIntroScenePaletteIndex(core->pool_handle_6CB8);
    parameters.mosaic = 1;
    if (core->resources[1].flags.bits.group_changed < 0)
    {
        QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), GetIntroSceneTileIndex(core->state_handle_6CB0), 0,
            group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    SubmitIntroSceneSprite(core, parameters.x, parameters.y, 0);

    if (core->unk_6C6C != 0)
    {

        group = core->resources[5].handle.GetGroupData();
        parameters.x = (GetIntroScenePixelX(core->resources[5]));
        parameters.y = GetIntroScenePixelY(core->resources[5]);
        parameters.priority = 0;
        parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6CC0);
        parameters.palette_offset = GetIntroScenePaletteIndex(core->pool_handle_6CC8);
        parameters.mosaic = 1;
        if (core->resources[5].flags.bits.group_changed < 0)
        {
            QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
                group.tiles.GetData(), GetIntroSceneTileIndex(core->state_handle_6CC0), 0,
                group.tiles.GetByteCount());
        }
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
        if (parameters.y == 148)
            SubmitIntroSceneSprite(core, parameters.x, 148, 0);

        parameters.x = GetIntroScenePixelX(core->resources[6]);
        parameters.y = GetIntroScenePixelY(core->resources[6]);
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
        if (parameters.y == 148)
            SubmitIntroSceneSprite(core, parameters.x, 148, 0);
    }

    group = core->resources[2].handle.GetGroupData();
    parameters.x = (GetIntroScenePixelX(core->resources[2])) - core->unk_6D30;
    parameters.y = GetIntroScenePixelY(core->resources[2]);
    parameters.priority = 0;
    parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6C88);
    parameters.palette_offset = GetIntroScenePaletteIndex(core->pool_handle_6C90);
    parameters.mosaic = 1;
    if (core->resources[2].flags.bits.group_changed < 0)
    {
        QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), GetIntroSceneTileIndex(core->state_handle_6C88), 0,
            group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    SubmitIntroSceneSprite(core, parameters.x, parameters.y, 2);

    group = core->resources[3].handle.GetGroupData();
    parameters.x = (GetIntroScenePixelX(core->resources[3]));
    parameters.y = GetIntroScenePixelY(core->resources[3]);
    parameters.priority = 0;
    parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6C98);
    parameters.palette_offset = GetIntroScenePaletteIndex(core->pool_handle_6CA0);
    parameters.mosaic = 1;
    if (core->resources[3].flags.bits.group_changed < 0)
    {
        QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), GetIntroSceneTileIndex(core->state_handle_6C98), 0,
            group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    SubmitIntroSceneSprite(core, parameters.x, parameters.y, 2);

    group = core->resources[4].handle.GetGroupData();
    parameters.x = (GetIntroScenePixelX(core->resources[4]));
    parameters.y = GetIntroScenePixelY(core->resources[4]);
    parameters.priority = 0;
    parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6CA8);
    parameters.palette_offset = GetIntroScenePaletteIndex(core->pool_handle_6CC8);
    parameters.mosaic = 1;
    if (core->resources[4].flags.bits.group_changed < 0)
    {
        QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), GetIntroSceneTileIndex(core->state_handle_6CA8), 0,
            group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    SubmitIntroSceneSprite(core, parameters.x, parameters.y, 2);
}

void SubmitIntroSceneSprite(IntroSceneCore * core, int x, int y, int type)
{
    IntroSceneSpriteParameters parameters;
    switch (type)
    {
    case 0:
        ResolveIndexedResourceHandle(&core->resources[7].handle, ANIMATION_SHADOW_SMALL_ANIMAL);
        parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6CD0);
        break;
    case 1:
        ResolveIndexedResourceHandle(&core->resources[7].handle, ANIMATION_SHADOW_DEFAULT);
        parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6CD8);
        break;
    case 2:
        ResolveIndexedResourceHandle(&core->resources[7].handle, ANIMATION_SHADOW_LIVESTOCK);
        parameters.tile_offset = GetIntroSceneTileIndex(core->state_handle_6CE0);
        break;
    }

    IndexedResourceGroupResult & group = parameters.group;
    IndexedResourceHandle const & handle = core->resources[7].handle;
    group = handle.GetGroupData();
    parameters.x = x;
    parameters.y = y;
    parameters.priority = 0;
    parameters.palette_offset = GetIntroScenePaletteIndex(core->pool_handle_6CE8);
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
