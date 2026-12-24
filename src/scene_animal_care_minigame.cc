#include "config.h"
#include <string.h>

#include "prelude.h"
#include "hardware_input.hh"
#include "scene_minigames.hh"
#include "obj_palette_collection.hh"
#include "constants/animations.h"
#include "constants/entities.h"
#include "constants/portraits.h"
#include "constants/songs.h"
#include "scene_animal_care_minigame.hh"
#include "harvest_sprite.hh"
#include "harvest_sprite_minigame_graphics.hh"
#include "hardware_display_state.hh"
#include "gbaio.h"
#include "compression.hh"
#include "decimal_text.hh"
#include "hardware_dma_queue.hh"
#include "hardware_dma.hh"

#ifdef UNIFY_REGIONS
#include FOMT_TEXT_INCLUDE(scene_animal_care_minigame_2.cc)
#endif

extern HarvestSpriteInstructionPortraitOrder const gAnimalCareInstructionPortraitOrder;

HarvestSpriteAnimalCareCore::HarvestSpriteAnimalCareCore(HarvestSpriteAnimalCareSetup const & setup)
    : HardwareContext(),
      ui_state(new UiStateOwner(0, 24, 0, 0, ObjTileCollection(), ObjPaletteCollection())),
      start_banner_archive(new IndexedResourceArchive(&gMinigameStartBannerArchive)),
      pause_banner_archive(new IndexedResourceArchive(&gMinigamePauseBannerArchive)),
      golden_swirl_archive(new IndexedResourceArchive(&gMinigameGoldenSwirlArchive)),
      actor_archive(new IndexedResourceArchive(&gActorIndexedResourceArchive)),
      feed_archive(new IndexedResourceArchive(&gAnimalCareFeedSpriteArchive)),
      emotion_bubble_archive(new IndexedResourceArchive(&gCharacterEmotionBubbleArchive)),
      clear_banner_archive(new IndexedResourceArchive(&gMinigameClearBannerArchive)),
      miss_banner_archive(new IndexedResourceArchive(&gMinigameMissBannerArchive)),
      blend(new HardwareBlendObject(GetHardwareDisplayState(&this->state))),
      feed_icon_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      mistake_icon_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      round_banner_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      golden_swirl_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      feed_cursor_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      feed_marker_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      unused_sprite_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      reaction_group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0),
      music_player_0(0),
      music_player_1(1),
      music_player_2(2),
      music_player_3(3),
      music_player_4(4),
      score(0),
      sprite_variant(setup.sprite_variant),
      experience(setup.experience)
{
}

bool HarvestSpriteAnimalCareCore::Succeeded()
{
    return succeeded;
}

extern "C" void DrawAnimalCareMinigameFrame(HarvestSpriteAnimalCareCore * core);
extern "C" void UpdateAnimalCareChickenStates(HarvestSpriteAnimalCareCore * core);
extern "C" void UpdateAnimalCareBubbles(HarvestSpriteAnimalCareCore * core);
extern "C" void InitializeAnimalCareMinigameDisplay(HarvestSpriteAnimalCareCore * core);
extern "C" void ShowAnimalCareMinigameTargetScore(HarvestSpriteAnimalCareCore * core);
extern "C" void RunAnimalCareMinigameRound(HarvestSpriteAnimalCareCore * core);
extern "C" void ShowAnimalCareMinigameResults(HarvestSpriteAnimalCareCore * core);
extern "C" void EnableAnimalCareForcedBlank(HardwareContext * context);

SceneTransitionOwner HarvestSpriteAnimalCareCore::Run()
{
    EnableAnimalCareForcedBlank(this);
    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    HardwareDisplayRegisterValue control(BLDCNT_TGT1_ALL);
    display->SetBlendControl(control);
    blend.object->Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&this->state)->Append(blend.object);
    ConfigureDifficulty();
    ResetState();
    LoadAnimalCareMinigameGraphics(this);
    InitializeAnimalCareMinigameDisplay(this);
    music_player_0.Start(AUDIO_BGM_HARVEST_SPRITE_MINIGAME);
    while (phase != SPRITE_GAME_EXIT) {
        UpdateHardwareFrame(this);
        switch (phase) {
        case SPRITE_GAME_INSTRUCTIONS:
            RunInstructions();
            break;
        case SPRITE_GAME_TARGET_SCORE:
            ShowAnimalCareMinigameTargetScore(this);
            break;
        case SPRITE_GAME_WAIT_FOR_START:
            WaitForStart();
            break;
        case SPRITE_GAME_PLAYING:
            RunAnimalCareMinigameRound(this);
            break;
        case SPRITE_GAME_RESULTS:
            ShowAnimalCareMinigameResults(this);
            break;
        }
    }
    if (!blend.object->IsLinked()) {
        {
            HardwareBlendObject & fade = *blend.object;
            i16 step = BLEND_STEP_NORMAL;
            fade.blend.End(step, BLEND_MODE_LIGHTEN, 1);
        }
        GetHardwareCommandList(&this->state)->Append(blend.object);
    }
    while (blend.IsQueued()) {
        GameSceneTalkWindowOwner const & window_owner = ui_state;
        HardwareMusicPlayerSlot & music = music_player_1;
        UpdateHardwareFrame(this);
        UiStateOwner * window = window_owner.Get();
        HardwareInputState * input = &GetHardwareCoreState(&this->state)->input;
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&this->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&this->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&this->state);
        window->Update(input, sprites, display, commands, interrupts, &music);
        DrawAnimalCareMinigameFrame(this);
    }
    return SceneTransitionOwner();
}

extern "C" void EnableAnimalCareForcedBlank(struct HardwareContext * context)
{
    EnableHardwareForcedBlank(context);
}

EC void ResetAnimalCareMinigameTiles(HarvestSpriteAnimalCareCore * core)
{
    core->tiles.timer.Reset(3);
    core->tiles.round_banner.Reset(6);
    core->tiles.golden_swirl.Reset(5);
    core->tiles.feed_marker.Reset(2);
    core->tiles.feed_cursor.Reset(4);
    core->tiles.feed.Reset(5);
    core->tiles.chicken.Reset(5);
    core->tiles.emotion_bubble.Reset(5);
    core->tiles.result_score.Reset(6);
    core->tiles.reaction.Reset(6);
}

extern "C" void LoadAnimalCareMinigameGraphics(HarvestSpriteAnimalCareCore * core)
{
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    Unpack(gUiResourcePageMap0, BG_SCREEN_BLOCKS[31]);
    Unpack(gUiResourcePageMap1, BG_SCREEN_BLOCKS[30]);
    Unpack(gUiResourcePageTiles, BG_CHAR_BLOCKS[0]);
    CopyHardwareDma3(gUiResourcePagePalette, BG_PLTT_BANKS[0], BG_PLTT_SIZE);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(31));
}

extern "C" void InitializeAnimalCareMinigameDisplay(HarvestSpriteAnimalCareCore * core)
{
    CopyHardwareDma3(gUiSharedPalette, OBJ_PLTT_BANKS[14], PLTT_SIZE_4BPP);
    ResetAnimalCareMinigameTiles(core);

    volatile u16 * timer_palette = &OBJ_PLTT_BANKS[2][5];
    *timer_palette++ = OBJ_PLTT_BANKS[14][1];
    *timer_palette++ = OBJ_PLTT_BANKS[14][2];
    *timer_palette++ = RGB(31, 0, 0);
    *timer_palette = RGB(30, 26, 25);
    FillHardwareDma3(0, &core->timer_sprite, sizeof(core->timer_sprite));

    char countdown_text[3 * MENU_DIGIT_WIDTH + 1];
    FormatMenuDecimal(core->seconds_remaining, countdown_text, 0);
    const u32 timer_x = 216 - 8 * MENU_DIGIT_WIDTH;
    timer_palette = OBJ_PLTT_BANKS[2];
    *timer_palette++ = RGB(0, 31, 0);
    *timer_palette++ = RGB(3, 24, 0);
    *timer_palette++ = RGB(21, 24, 19);
    *timer_palette++ = RGB(31, 31, 31);
    *timer_palette = RGB(24, 23, 20);

    core->timer_tiles.Clear();
    core->timer_tiles.DrawStringExt(0, 0, countdown_text, 0, 1);
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->timer_tiles.TileData(),
                         core->tiles.timer.GetTileIndex(), 0, core->timer_tiles.TileBytes());
    core->timer_sprite = InitializeMosaicSpriteOam(timer_x, 8, core->tiles.timer.GetTileIndex(), 2, 0,
                                                   ST_OAM_SIZE_2, ST_OAM_H_RECTANGLE);

    core->round_banner_handle = new IndexedResourceHandle(core->start_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->round_banner_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->round_banner_handle.Get(), 0);
    core->round_banner_parameters->x = 64;
    core->round_banner_parameters->y = 64;
    core->round_banner_parameters->tile_offset = core->tiles.round_banner.GetTileIndex();
    core->round_banner_parameters->palette_offset = 3;
    core->round_banner_group = core->round_banner_handle->GetGroupData();
    UPLOAD_MINIGAME_GROUP(&core->state, core->round_banner_group,
        core->tiles.round_banner, 3);

    core->golden_swirl_handle = new IndexedResourceHandle(core->golden_swirl_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->golden_swirl_parameters = new IndexedResourceSpriteParameters;
    ResolveIndexedResourceHandle(core->golden_swirl_handle.Get(), 0);
    core->golden_swirl_parameters->x = 192;
    core->golden_swirl_parameters->y = 0;
    IndexedResourceSpriteParameters * const swirl_parameters = core->golden_swirl_parameters.Get();
    swirl_parameters->tile_offset = core->tiles.golden_swirl.GetTileIndex();
    core->golden_swirl_parameters->palette_offset = 4;
    core->golden_swirl_parameters->priority = 1;
    core->golden_swirl_parameters->mosaic = 1;
    core->golden_swirl_group = core->golden_swirl_handle->GetGroupData();
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->golden_swirl_group.tiles.GetData(),
                         core->tiles.golden_swirl.GetTileIndex(), 0,
                         core->golden_swirl_group.tiles.GetByteCount());
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                             core->golden_swirl_group.palettes.GetData(), OBJ_PLTT_BANKS[4],
                             core->golden_swirl_group.palettes.GetByteCount());

    core->feed_cursor_handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->feed_cursor_parameters = new IndexedResourceSpriteParameters;
    core->feed_cursor_handle->SetPlaybackStep(ANIMATION_STEP_NORMAL);
    core->feed_cursor_parameters->x = core->feed_cursor_x;
    core->feed_cursor_parameters->y = 64;
    IndexedResourceSpriteParameters * const cursor_parameters = core->feed_cursor_parameters.Get();
    cursor_parameters->tile_offset = core->tiles.feed_cursor.GetTileIndex();
    core->feed_cursor_parameters->palette_offset = 5;
    core->feed_cursor_parameters->priority = 1;
    core->feed_cursor_parameters->mosaic = 1;

    IndexedResourceHandle * feed_graphic = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->feed_marker_handle = feed_graphic;
    ResolveIndexedResourceHandle(feed_graphic, ANIMATION_SHADOW_SMALL_ANIMAL);
    core->feed_marker_group = core->feed_marker_handle->GetGroupData();
    QueueObjTileTransfer(GetHardwareDmaQueue(&core->state), core->feed_marker_group.tiles.GetData(),
                         core->tiles.feed_marker.GetTileIndex(), 0,
                         core->feed_marker_group.tiles.GetByteCount());
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                             core->feed_marker_group.palettes.GetData(), OBJ_PLTT_BANKS[13],
                             core->feed_marker_group.palettes.GetByteCount());

    IndexedResourceSpriteParameters * feed_preview = new IndexedResourceSpriteParameters;
    core->feed_marker_parameters = feed_preview;
    feed_preview->tile_offset = core->tiles.feed_marker.GetTileIndex();
    core->feed_marker_parameters->palette_offset = 13;
    core->feed_marker_parameters->priority = 1;
    core->feed_marker_parameters->mosaic = 1;
    core->feed_marker_parameters->y = 64;

    u32 slot_positions[ANIMAL_CARE_SLOT_COUNT];
    memcpy(slot_positions, gAnimalCareInitialSpriteXPositions, sizeof(slot_positions));
    i32 i;
    for (i = 0; i < ANIMAL_CARE_SLOT_COUNT; ++i) {
        IndexedResourceSpriteParameters * marker = new IndexedResourceSpriteParameters;
        // Staging the mosaic halfword keeps the slot base ahead of the tile handle in Thumb code.
        u16 mosaic[1] = { 1 };
        SmartPtr<IndexedResourceSpriteParameters> * owner = &core->slot_marker_parameters[i];
        ObjTileCollectionEntry * tiles = &core->tiles.feed_marker;
        u32 * positions = slot_positions;
        *owner = marker;
        marker->tile_offset = tiles->GetTileIndex();
        core->slot_marker_parameters[i]->palette_offset = 13;
        core->slot_marker_parameters[i]->priority = 1;
        core->slot_marker_parameters[i]->mosaic = mosaic[0];
        core->slot_marker_parameters[i]->x = positions[i];
    }

    AnimalCareSpritePosition sprite_layout[ANIMAL_CARE_SLOT_COUNT];
    memcpy(sprite_layout, gAnimalCareInitialFeedPositions, sizeof(sprite_layout));
    for (i = 0; i < ANIMAL_CARE_SLOT_COUNT; ++i) {
        IndexedResourceHandle * handle = new IndexedResourceHandle(core->feed_archive.Get(), 0, ANIMATION_STEP_NORMAL);
        core->feed_handles[i] = handle;
        IndexedResourceSpriteParameters * replacement = new IndexedResourceSpriteParameters;
        core->feed_parameters[i] = replacement;
        core->feed_parameters[i]->x = sprite_layout[i].x;
        core->feed_parameters[i]->y = sprite_layout[i].y;
        IndexedResourceSpriteParameters * const sprite = core->feed_parameters[i].Get();
        sprite->tile_offset = core->tiles.feed.GetTileIndex() + i * 4;
        core->feed_parameters[i]->palette_offset = 9;
        core->feed_parameters[i]->priority = 1;
        core->feed_parameters[i]->mosaic = 1;
    }

    for (i = 0; i < ANIMAL_CARE_SLOT_COUNT; ++i) {
        IndexedResourceHandle * handle = new IndexedResourceHandle(core->actor_archive.Get(), 0, ANIMATION_STEP_NORMAL);
        core->chicken_handles[i] = handle;
        IndexedResourceSpriteParameters * replacement = new IndexedResourceSpriteParameters;
        core->chicken_parameters[i] = replacement;
        core->chicken_handles[i]->SetPlaybackStep(ANIMATION_STEP_NORMAL);
        core->chicken_parameters[i]->x = slot_positions[i];
        core->chicken_parameters[i]->y = core->chicken_y[i];
        IndexedResourceSpriteParameters * const chicken = core->chicken_parameters[i].Get();
        chicken->tile_offset = core->tiles.chicken.GetTileIndex() + i * 4;
        core->chicken_parameters[i]->palette_offset = 10;
        core->chicken_parameters[i]->priority = 1;
        core->chicken_parameters[i]->mosaic = 1;
    }

    for (i = 0; i < ANIMAL_CARE_SLOT_COUNT; ++i) {
        IndexedResourceHandle * handle =
            new IndexedResourceHandle(core->emotion_bubble_archive.Get(), ENTITY_EMOTE_ANGRY, ANIMATION_STEP_NORMAL);
        core->emotion_bubble_handles[i] = handle;
        IndexedResourceSpriteParameters * replacement = new IndexedResourceSpriteParameters;
        core->emotion_bubble_parameters[i] = replacement;
        core->emotion_bubble_parameters[i]->x = slot_positions[i] - 17;
        core->emotion_bubble_parameters[i]->y = core->chicken_y[i] - 24;
        IndexedResourceSpriteParameters * const emotion = core->emotion_bubble_parameters[i].Get();
        emotion->tile_offset = core->tiles.emotion_bubble.GetTileIndex() + i * 4;
        core->emotion_bubble_parameters[i]->palette_offset = 11;
        core->emotion_bubble_parameters[i]->priority = 1;
        core->emotion_bubble_parameters[i]->mosaic = 1;
    }
}

extern "C" u16 GetAnimalCareFeedResourceIndex(HarvestSpriteAnimalCareCore *, u32);
extern "C" u16 GetAnimalCareChickenResourceIndex(HarvestSpriteAnimalCareCore *, u32);
extern "C" u16 GetAnimalCareBubbleResourceIndex(HarvestSpriteAnimalCareCore *, u32);

extern "C" void DrawAnimalCareMinigameFrame(HarvestSpriteAnimalCareCore * core)
{
    // The passes reuse one slot counter on the stack.
    i32 i;
    if (core->show_score_summary) {
        HardwareSpriteOamEntry const * sprite = core->result_sprites;
        i = 0;
        do {
            GetHardwareSpriteBuffer(&core->state)->AppendSprite(*sprite);
            ++sprite;
            ++i;
        } while (i < 3);
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->feed_icon_group.sprites.Data(),
            core->feed_icon_group.sprites.Count(), core->feed_icon_parameters.Get());
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->mistake_icon_group.sprites.Data(),
            core->mistake_icon_group.sprites.Count(), core->mistake_icon_parameters.Get());
    }

    DrawMinigameTimer(core);

    if (core->animations_paused == SPRITE_GAME_PAUSED || core->phase == SPRITE_GAME_WAIT_FOR_START) {
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->round_banner_group.sprites.Data(),
            core->round_banner_group.sprites.Count(), core->round_banner_parameters.Get());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        core->golden_swirl_group.sprites.Data(),
        core->golden_swirl_group.sprites.Count(), core->golden_swirl_parameters.Get());

    core->feed_cursor_parameters->x = core->feed_cursor_x;
    if ((core->phase != SPRITE_GAME_PLAYING || !core->animations_paused) && core->animation_dirty) {
        ResolveIndexedResourceHandle(core->feed_cursor_handle.Get(),
                                     GetAnimalCareSpriteResourceIndex(core));
        core->animation_dirty = 0;
    }
    if (UpdateIndexedResourceHandle(core->feed_cursor_handle.Get()).flags.group_changed) {
        core->feed_cursor_group = core->feed_cursor_handle->GetGroupData();
        {
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
            IndexedResourceTileRange const & tiles = core->feed_cursor_group.tiles;
            IndexedResourceTileUnit const * data = tiles.data;
            u32 index = core->tiles.feed_cursor.GetTileIndex();
            UploadMinigameTiles(queue, data, index, tiles.GetByteCount());
        }
        UploadMinigamePalette(GetHardwareDmaQueue(&core->state),
            core->feed_cursor_group.palettes, OBJ_PLTT_BANKS[5]);
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        core->feed_cursor_group.sprites.Data(),
        core->feed_cursor_group.sprites.Count(), core->feed_cursor_parameters.Get());

    {
        SmartPtr<IndexedResourceSpriteParameters> * parameters = core->emotion_bubble_parameters;
        for (i = 0; i < ANIMAL_CARE_SLOT_COUNT; ++i) {

            parameters[i]->y = core->chicken_y[i] - 24;
            if (core->bubble_states[i]) {
                u8 * flags = core->bubble_graphics_dirty;
                u8 * dirty = flags + i;
                if (*dirty) {
                    ResolveIndexedResourceHandle(core->emotion_bubble_handles[i].Get(),
                                                 GetAnimalCareBubbleResourceIndex(core, i));
                    *dirty = 0;
                }
                SmartPtr<IndexedResourceHandle> & handle = *ANIMAL_CARE_SLOT(core, emotion_bubble_handles, i);
                if (UpdateIndexedResourceHandle(handle.Get()).flags.group_changed) {
                    IndexedResourceGroupResult * group = &core->emotion_bubble_groups[i];
                    *group = handle->GetGroupData();
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);

                    IndexedResourceTileUnit const * data = group->tiles.data;
                    u32 offset = i * 4 + core->tiles.emotion_bubble.GetTileIndex();
                    UploadMinigameTiles(queue, data, offset,
                        core->emotion_bubble_groups[i].tiles.GetByteCount());
                    {
                        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                        IndexedResourcePaletteBank const * source =
                            ANIMAL_CARE_GROUP_RANGE(core, emotion_bubble_groups, i, palettes)->data;
                        IndexedResourcePaletteRange const * range =
                            ANIMAL_CARE_GROUP_RANGE(core, emotion_bubble_groups, i, palettes);
                        u32 size = range->GetByteCount();
                        // Keep the queue live through palette descriptor construction.
                        HardwareDmaQueue * target = queue;
                        QueueHardwareDmaTransfer(target, source, OBJ_PLTT_BANKS[11], size);
                    }
                }
                {
                    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
                    HardwareSpriteOamRecord const * sprites =
                        ANIMAL_CARE_GROUP_RANGE(core, emotion_bubble_groups, i, sprites)->data;
                    IndexedResourceSpriteRange const * range =
                        ANIMAL_CARE_GROUP_RANGE(core, emotion_bubble_groups, i, sprites);
                    u16 count = range->Count();
                    DrawIndexedResourceSprites(buffer, sprites, count, parameters[i].Get());
                }
            }
        }
    }

    {
        SmartPtr<IndexedResourceSpriteParameters> * parameters = core->chicken_parameters;
        for (i = 0; i < ANIMAL_CARE_SLOT_COUNT; ++i) {

            parameters[i]->y = core->chicken_y[i];
            if (static_cast<u32>(core->chicken_phases[i]) - ANIMAL_CARE_CHICKEN_OUTSIDE > 1) {
                u8 * flags = core->chicken_graphics_dirty;
                u8 * dirty = flags + i;
                if (*dirty) {
                    ResolveIndexedResourceHandle(core->chicken_handles[i].Get(),
                                                 GetAnimalCareChickenResourceIndex(core, i));
                    *dirty = 0;
                }
                SmartPtr<IndexedResourceHandle> & handle = *ANIMAL_CARE_SLOT(core, chicken_handles, i);
                if (UpdateIndexedResourceHandle(handle.Get()).flags.group_changed) {
                    IndexedResourceGroupResult * group = &core->chicken_groups[i];
                    *group = handle->GetGroupData();
                    HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);

                    IndexedResourceTileUnit const * data = group->tiles.data;
                    u32 offset = i * 4 + core->tiles.chicken.GetTileIndex();
                    UploadMinigameTiles(queue, data, offset,
                        core->chicken_groups[i].tiles.GetByteCount());
                    {
                        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                        IndexedResourcePaletteBank const * source =
                            ANIMAL_CARE_GROUP_RANGE(core, chicken_groups, i, palettes)->data;
                        IndexedResourcePaletteRange const * range =
                            ANIMAL_CARE_GROUP_RANGE(core, chicken_groups, i, palettes);
                        u32 size = range->GetByteCount();
                        HardwareDmaQueue * target = queue;
                        QueueHardwareDmaTransfer(target, source, OBJ_PLTT_BANKS[10], size);
                    }
                }
                {
                    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
                    HardwareSpriteOamRecord const * sprites =
                        ANIMAL_CARE_GROUP_RANGE(core, chicken_groups, i, sprites)->data;
                    IndexedResourceSpriteRange const * range =
                        ANIMAL_CARE_GROUP_RANGE(core, chicken_groups, i, sprites);
                    u16 count = range->Count();
                    DrawIndexedResourceSprites(buffer, sprites, count, parameters[i].Get());
                }
            }
        }
    }

    core->feed_marker_parameters->x = core->feed_cursor_x;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        core->feed_marker_group.sprites.Data(),
        core->feed_marker_group.sprites.Count(), core->feed_marker_parameters.Get());
    for (i = 0; i < ANIMAL_CARE_SLOT_COUNT; ++i) {
        core->slot_marker_parameters[i]->y = core->chicken_y[i];
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->feed_marker_group.sprites.Data(),
            core->feed_marker_group.sprites.Count(), core->slot_marker_parameters[i].Get());
    }

    for (i = 0; i < ANIMAL_CARE_SLOT_COUNT; ++i) {
        if (core->feed_states[i] == ANIMAL_CARE_FEED_HIDDEN)
            continue;
        ResolveIndexedResourceHandle(core->feed_handles[i].Get(),
                                     GetAnimalCareFeedResourceIndex(core, i));
        if (UpdateIndexedResourceHandle(core->feed_handles[i].Get()).flags.group_changed) {
            // Apply the row stride before the group offset so both calls share the base.
            uptr const row = i * sizeof(core->feed_groups[0]) + reinterpret_cast<uptr>(core);
            IndexedResourceGroupResult * group = reinterpret_cast<IndexedResourceGroupResult *>(
                row + offsetof(HarvestSpriteAnimalCareCore, feed_groups));
            *group = core->feed_handles[i]->GetGroupData();
            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);

            IndexedResourceTileRange const & range = group->tiles;
            IndexedResourceTileUnit const * data = range.data;
            u32 offset = i * 4 + core->tiles.feed.GetTileIndex();
            UploadMinigameTiles(queue, data, offset, range.GetByteCount());
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                IndexedResourcePaletteBank const * source =
                    ANIMAL_CARE_GROUP_RANGE(core, feed_groups, i, palettes)->data;
                IndexedResourcePaletteRange const * range = ANIMAL_CARE_GROUP_RANGE(core, feed_groups, i, palettes);
                u32 size = range->GetByteCount();
                HardwareDmaQueue * target = queue;
                QueueHardwareDmaTransfer(target, source, OBJ_PLTT_BANKS[9], size);
            }
        }
        {
            // Preserve the output buffer across the count lookup.
            HardwareSpriteBufferState * buffer =
                GetHardwareSpriteBuffer(&core->state);
            HardwareSpriteOamRecord const * sprites = ANIMAL_CARE_GROUP_RANGE(core, feed_groups, i, sprites)->data;
            IndexedResourceSpriteRange const * const range =
                ANIMAL_CARE_GROUP_RANGE(core, feed_groups, i, sprites);
            u16 count = range->Count();
            DrawIndexedResourceSprites(buffer, sprites, count, core->feed_parameters[i].Get());
        }
    }

    if (core->show_result_sprite) {
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            core->reaction_group.sprites.Data(),
            core->reaction_group.sprites.Count(), core->reaction_parameters.Get());
    }
}

u32 const gAnimalCareInitialSpriteXPositions[ANIMAL_CARE_SLOT_COUNT] = {
    72, 96, 120, 144, 168,
};
AnimalCareSpritePosition const gAnimalCareInitialFeedPositions[ANIMAL_CARE_SLOT_COUNT] = {
    {  72, 94 },
    {  96, 94 },
    { 120, 94 },
    { 144, 94 },
    { 168, 94 },
};

extern "C" void UpdateAnimalCareCountdown(HarvestSpriteAnimalCareCore * core, i32 frame)
{
    if (frame == 60) {
        --core->seconds_remaining;
        if (core->seconds_remaining == 9)
            core->music_player_0.SetTempo(384);
        char text[3 * MENU_DIGIT_WIDTH + 1];
        FormatMenuDecimal(core->seconds_remaining, text, 0);
        if (core->seconds_remaining <= 9) {
#if MENU_DIGIT_WIDTH == 2
            char const zero[] = "０";
            text[2] = text[0];
            text[3] = text[1];
            text[0] = zero[0];
            text[1] = zero[1];
#elif MENU_DIGIT_WIDTH == 1
            char const zero[] = "0";
            text[1] = text[0];
            text[0] = zero[0];
#endif
        }
        core->timer_tiles.Clear();
        if (core->seconds_remaining > 9) {
            core->timer_tiles.DrawStringExt(0, 0, text, 0, 1);
        } else {
            core->timer_tiles.DrawStringExt(0, 0, text, 0, 3);
        }
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
            core->timer_tiles.tiles, OBJ_VRAM_TILES[core->tiles.timer.GetTileIndex()],
            core->timer_tiles.TileBytes());
        if (core->seconds_remaining == 0) {
            core->phase = SPRITE_GAME_RESULTS;
            core->music_player_0.SetTempo(256);
            core->music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
        }
    }
}

extern "C" void PauseAnimalCareAnimations(HarvestSpriteAnimalCareCore * core)
{
    core->feed_cursor_handle->SetPlaybackStep(0);
    for (i32 i = 0; i < ANIMAL_CARE_SLOT_COUNT; ++i) {
        core->chicken_handles[i]->SetPlaybackStep(0);
        core->emotion_bubble_handles[i]->SetPlaybackStep(0);
    }
}

extern "C" void ResumeAnimalCareAnimations(HarvestSpriteAnimalCareCore * core)
{
    core->feed_cursor_handle->SetPlaybackStep(ANIMATION_STEP_NORMAL);
    for (i32 i = 0; i < ANIMAL_CARE_SLOT_COUNT; ++i) {
        core->chicken_handles[i]->SetPlaybackStep(ANIMATION_STEP_NORMAL);
        core->emotion_bubble_handles[i]->SetPlaybackStep(ANIMATION_STEP_NORMAL);
    }
}

void HarvestSpriteAnimalCareCore::ConfigureDifficulty()
{
    HarvestSpriteInstructionPortraitOrder order = gAnimalCareInstructionPortraitOrder;
    instruction_portrait_index = order.by_sprite_variant[sprite_variant];
    if (experience < SPRITE_GAME_LEVEL_2_MIN_WINS)
        target_score = 10;
    else if (experience >= SPRITE_GAME_LEVEL_2_MIN_WINS && experience < SPRITE_GAME_LEVEL_3_MIN_WINS)
        target_score = 15;
    else if (experience >= SPRITE_GAME_LEVEL_3_MIN_WINS && experience < SPRITE_GAME_LEVEL_4_MIN_WINS)
        target_score = 20;
    else if (experience >= SPRITE_GAME_LEVEL_4_MIN_WINS && experience < SPRITE_GAME_LEVEL_5_MIN_WINS)
        target_score = 30;
    else if (experience >= SPRITE_GAME_LEVEL_5_MIN_WINS && experience < SPRITE_GAME_LEVEL_6_MIN_WINS)
        target_score = 35;
    else if (experience >= SPRITE_GAME_LEVEL_6_MIN_WINS && experience < SPRITE_GAME_LEVEL_7_MIN_WINS)
        target_score = 45;
    else if (experience >= SPRITE_GAME_LEVEL_7_MIN_WINS && experience < SPRITE_GAME_LEVEL_8_MIN_WINS)
        target_score = 55;
    else
        target_score = 60;
}

void HarvestSpriteAnimalCareCore::ResetState()
{
    sprite_motion = ANIMAL_CARE_SPRITE_IDLE;
    for (i32 i = 0; i < ANIMAL_CARE_SLOT_COUNT; ++i) {
        chicken_phases[i] = ANIMAL_CARE_CHICKEN_IDLE;
        feed_states[i] = ANIMAL_CARE_FEED_IDLE;
        bubble_states[i] = ANIMAL_CARE_BUBBLE_NONE;
        chicken_y[i] = 112;
        chicken_phase_frames[i] = 0;
        needs_wait_interval[i] = true;
        chicken_reentry_frames[i] = 0;
        bubble_frames[i] = 0;
        chicken_graphics_dirty[i] = 1;
        bubble_graphics_dirty[i] = 1;
        feed_count_pending[i] = 1;
    }
    feed_cursor_x = 120;
    seconds_remaining = 60;
    feed_action_frames = 0;
    feeds_counted = 0;
    feeding_mistakes = 0;
    feed_slot_index = 2;
    phase = SPRITE_GAME_INSTRUCTIONS;
    animations_paused = SPRITE_GAME_RUNNING;
    result_phase = SPRITE_GAME_BEFORE_SUMMARY;
    feed_action_ready = 1;
    animation_dirty = 1;
    show_score_summary = 0;
    show_result_sprite = 0;
    succeeded = 0;
}

extern "C" u16 GetAnimalCareInstructionPortrait(HarvestSpriteAnimalCareCore const *);
extern "C" void UpdateAnimalCareFeedSlotIndex(HarvestSpriteAnimalCareCore *);

extern i32 const gAnimalCareTutorialHungerDelays[ANIMAL_CARE_SLOT_COUNT];
extern i32 const gAnimalCareTutorialFeedingOrder[ANIMAL_CARE_SLOT_COUNT];

void HarvestSpriteAnimalCareCore::RunInstructions()
{
    i32 lesson = ANIMAL_CARE_LESSON_OFFER_EXPLANATION;
    i32 message_pauses = 0;
    i32 frame = 0;
    i32 wait_frames[ANIMAL_CARE_SLOT_COUNT];
    i32 lesson_frames[ANIMAL_CARE_SLOT_COUNT];
    u8 fed[ANIMAL_CARE_SLOT_COUNT];
    i32 hunger_delays[ANIMAL_CARE_SLOT_COUNT];
    i32 feeding_order[ANIMAL_CARE_SLOT_COUNT];
    i32 slot;

    for (slot = 0; slot < ANIMAL_CARE_SLOT_COUNT; ++slot) {
        lesson_frames[slot] = 0;
        fed[slot] = 0;
    }

    i32 all_outside = 0;
    i32 feeding_pause = 0;
    memcpy(hunger_delays, gAnimalCareTutorialHungerDelays, sizeof(hunger_delays));
    memcpy(feeding_order, gAnimalCareTutorialFeedingOrder, sizeof(feeding_order));
    i32 order_index = 0;
    i32 feeding_shown = 0;
    i32 show_missed_feeds = 0;
    i32 show_timed_feeds = 0;
    i32 first_finished = 0;
    i32 second_finished = 0;

    {
        // Stage DISPCNT through a halfword before publishing it to the display shadow.
        u16 * control = &GetHardwareDisplayState(&state)->registers.control.dispcnt;
        u16 display_flags;
        u16 * flags = &display_flags;
        *control = *flags =
            DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON;
    }
    {
        UiStateOwner * window = ui_state.Get();
        HardwareInputState * input = &GetHardwareCoreState(&state)->input;
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&state);
        HardwareDisplayState * display = GetHardwareDisplayState(&state);
        HardwareLinkedList * commands = GetHardwareCommandList(&state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&state);
        HardwareMusicPlayerSlot * music = &music_player_1;
        window->Update(input, sprites, display, commands, interrupts, music);
    }
    UiStateOwner * portrait_window = ui_state.Get();
    u16 portrait = GetAnimalCareInstructionPortrait(this);
    portrait_window->ShowPortrait(portrait);

    while (phase == SPRITE_GAME_INSTRUCTIONS) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        i32 previous_state = ui_state->GetState();
        u32 window_state;
        {
            UiStateOwner * window = ui_state.Get();
            HardwareInputState * input = &GetHardwareCoreState(&state)->input;
            HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&state);
            HardwareDisplayState * display = GetHardwareDisplayState(&state);
            HardwareLinkedList * commands = GetHardwareCommandList(&state);
            HardwareInterruptList * interrupts = GetHardwareInterruptList(&state);
            HardwareMusicPlayerSlot * music = &music_player_1;
            window_state = window->Update(input, sprites, display, commands, interrupts, music);
        }

        switch (window_state) {
        case UI_WINDOW_HIDDEN:
            if (lesson == ANIMAL_CARE_LESSON_START_MESSAGE)
                phase = SPRITE_GAME_TARGET_SCORE;
            else if (lesson == ANIMAL_CARE_LESSON_MISSED_FEEDS) {
                show_missed_feeds = 1;
                if (first_finished) {
                    OpenUiWindow(ui_state.Get());
                    lesson = ANIMAL_CARE_LESSON_TIMED_FEEDS;
                    frame = 0;
                    for (slot = 0; slot < ANIMAL_CARE_SLOT_COUNT; ++slot) {
                        chicken_phases[slot] = ANIMAL_CARE_CHICKEN_WAITING;
                        chicken_graphics_dirty[slot] = 1;
                    }
                }
            } else if (lesson == ANIMAL_CARE_LESSON_TIMED_FEEDS) {
                show_timed_feeds = 1;
                if (second_finished) {
                    ResetState();
                    OpenUiWindow(ui_state.Get());
                    lesson = ANIMAL_CARE_LESSON_ASK_TO_REPEAT;
                    frame = 0;
                    HardwareBlendObject * fade = blend.object;
                    if (!blend.IsQueued()) {
                        {
                            u32 step = BLEND_STEP_NORMAL;
                            HardwareBlendController * controller = &fade->blend;
                            controller->End(step, 1, true);
                        }
                        GetHardwareCommandList(&state)->Append(blend.object);
                    }
                    while (blend.IsQueued()) {
                        UpdateHardwareFrame(this);
                        DrawAnimalCareMinigameFrame(this);
                    }
                    {
                        HardwareBlendObject * fade = blend.object;
                        u32 step = BLEND_STEP_NORMAL;
                        fade->blend.Begin(step, 1, true);
                    }
                    GetHardwareCommandList(&state)->Append(blend.object);
                }
            } else {
                OpenUiWindow(ui_state.Get());
                if (lesson != ANIMAL_CARE_LESSON_OFFER_EXPLANATION && lesson != ANIMAL_CARE_LESSON_ASK_TO_REPEAT) {
                    ++lesson;
                    frame = 0;
                    if (lesson != ANIMAL_CARE_LESSON_INTRODUCTION && lesson != ANIMAL_CARE_LESSON_START_MESSAGE) {
                        for (slot = 0; slot < ANIMAL_CARE_SLOT_COUNT; ++slot) {
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_WAITING;
                            chicken_graphics_dirty[slot] = 1;
                        }
                    }
                }
                if (lesson == ANIMAL_CARE_LESSON_MISSED_FEEDS) {
                    {
                        u32 variation = 60;
                        for (slot = 0; slot < ANIMAL_CARE_SLOT_COUNT; ++slot)
                            wait_frames[slot] = ((variation * static_cast<u16>(rand())) >> 16) + 120;
                    }
                    for (slot = 0; slot < ANIMAL_CARE_SLOT_COUNT; ++slot)
                        feed_states[slot] = ANIMAL_CARE_FEED_IDLE;
                    sprite_motion = ANIMAL_CARE_SPRITE_IDLE;
                    animation_dirty = 1;
                    chicken_y[2] = 0x70;
                    bubble_states[2] = ANIMAL_CARE_BUBBLE_NONE;
                    feed_states[2] = ANIMAL_CARE_FEED_IDLE;
                }
            }
            break;
        case UI_WINDOW_READY:
            switch (previous_state) {
            default:
                CloseUiWindow(ui_state.Get());
                break;
            case UI_WINDOW_OPENING:
                switch (lesson) {
                case ANIMAL_CARE_LESSON_OFFER_EXPLANATION:
                    SetUiWindowPromptChoices(
                        ui_state.Get(), gText_HarvestSpriteMiniGame_AnimalHusbandry_ExplanationQuestion,
                        gText_HarvestSpriteMiniGame_AnimalHusbandry_Yes,
                        gText_HarvestSpriteMiniGame_AnimalHusbandry_No, 0, 0, 0);
                    break;
                case ANIMAL_CARE_LESSON_INTRODUCTION:
                    SetUiWindowText(ui_state.Get(),
                                    gText_HarvestSpriteMiniGame_AnimalHusbandry_Introduction);
                    break;
                case ANIMAL_CARE_LESSON_FEEDING_EXAMPLE:
                    SetUiWindowText(ui_state.Get(),
                                    gText_HarvestSpriteMiniGame_AnimalHusbandry_FeedingInstructions);
                    break;
                case ANIMAL_CARE_LESSON_MISSED_FEEDS:
                    SetUiWindowText(
                        ui_state.Get(),
                        gText_HarvestSpriteMiniGame_AnimalHusbandry_ChickenBehaviorInstructions);
                    break;
                case ANIMAL_CARE_LESSON_TIMED_FEEDS:
                    SetUiWindowText(ui_state.Get(),
                                    gText_HarvestSpriteMiniGame_AnimalHusbandry_WatchInstructions);
                    break;
                case ANIMAL_CARE_LESSON_ASK_TO_REPEAT:
                    SetUiWindowPromptChoices(
                        ui_state.Get(), gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandQuestion,
                        gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandYes,
                        gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandAgain, 0, 0, 0);
                    break;
                case ANIMAL_CARE_LESSON_START_MESSAGE:
                    SetUiWindowText(ui_state.Get(), gText_HarvestSpriteMiniGame_AnimalHusbandry_Start);
                    break;
                }
                break;
            case UI_WINDOW_CHOICES:
                switch (ui_state->GetChoiceResult()) {
                case CHOICE_OPTION_1:
                    if (lesson == ANIMAL_CARE_LESSON_OFFER_EXPLANATION)
                        lesson = ANIMAL_CARE_LESSON_OPEN_INTRODUCTION;
                    else if (lesson == ANIMAL_CARE_LESSON_ASK_TO_REPEAT)
                        lesson = ANIMAL_CARE_LESSON_OPEN_START_MESSAGE;
                    break;
                case CHOICE_OPTION_2:
                    if (lesson == ANIMAL_CARE_LESSON_OFFER_EXPLANATION)
                        lesson = ANIMAL_CARE_LESSON_OPEN_START_MESSAGE;
                    else if (lesson == ANIMAL_CARE_LESSON_ASK_TO_REPEAT) {
                        lesson = ANIMAL_CARE_LESSON_OPEN_INTRODUCTION;
                        message_pauses = 0;
                        frame = 0;
                        for (slot = 0; slot < ANIMAL_CARE_SLOT_COUNT; ++slot) {
                            lesson_frames[slot] = 0;
                            fed[slot] = 0;
                        }
                        all_outside = 0;
                        feeding_pause = 0;
                        order_index = 0;
                        show_missed_feeds = 0;
                        show_timed_feeds = 0;
                        first_finished = 0;
                        second_finished = 0;
                        feeding_shown = 0;
                    }
                    break;
                }
                break;
            case UI_WINDOW_PRINTING:
            case UI_WINDOW_WAITING:
                break;
            }
            break;
        case UI_WINDOW_PRINTING:
            if (lesson == ANIMAL_CARE_LESSON_FEEDING_EXAMPLE && previous_state == UI_WINDOW_WAITING) {
                ++message_pauses;
                if (!feeding_shown && message_pauses == 2)
                    ui_state->DisableResume();
            }
            break;
        case UI_WINDOW_WAITING:
        case UI_WINDOW_CHOICES:
            break;
        }

        // Advance the example in lockstep with the instruction window.
        switch (lesson) {
        case ANIMAL_CARE_LESSON_OFFER_EXPLANATION:
            break;
        case ANIMAL_CARE_LESSON_FEEDING_EXAMPLE: {
            // The scan finishes at slot five. Access the object bytes because the
            // tutorial writes bubble_graphics_dirty[0], just past chicken_graphics_dirty.
            u8 * const bytes = reinterpret_cast<u8 *>(this);
            size_t const dirty_offset = offsetof(HarvestSpriteAnimalCareCore, chicken_graphics_dirty);
            if (frame == 0) {
                sprite_motion = ANIMAL_CARE_SPRITE_FEED;
                animation_dirty = 1;
                chicken_phases[2] = ANIMAL_CARE_CHICKEN_WAITING;
                chicken_graphics_dirty[2] = 1;
                music_player_2.Start(AUDIO_SFX_THROW_ITEM);
            } else if (frame == 30) {
                bubble_states[2] = ANIMAL_CARE_BUBBLE_ANGRY;
                bubble_graphics_dirty[2] = 1;
                music_player_2.Start(AUDIO_SFX_ERROR);
            } else if (frame == 60) {
                bubble_states[2] = ANIMAL_CARE_BUBBLE_NONE;
                sprite_motion = ANIMAL_CARE_SPRITE_IDLE;
                animation_dirty = 1;
                chicken_phases[2] = ANIMAL_CARE_CHICKEN_WAITING;
                u8 * flags = bytes + dirty_offset;
                flags[slot] = 1;
            } else if (frame == 90) {
                feed_states[2] = ANIMAL_CARE_FEED_REQUESTED;
                sprite_motion = ANIMAL_CARE_SPRITE_FEED;
                animation_dirty = 1;
                chicken_phases[2] = ANIMAL_CARE_CHICKEN_HUNGRY;
                u8 * flags = bytes + dirty_offset;
                flags[slot] = 1;
                music_player_2.Start(AUDIO_SFX_THROW_ITEM);
            } else if (frame == 120) {
                feed_states[2] = ANIMAL_CARE_FEED_IDLE;
                bubble_states[2] = ANIMAL_CARE_BUBBLE_HAPPY;
                bubble_graphics_dirty[2] = 1;
                sprite_motion = ANIMAL_CARE_SPRITE_IDLE;
                animation_dirty = 1;
                chicken_phases[2] = ANIMAL_CARE_CHICKEN_WAITING;
                u8 * flags = bytes + dirty_offset;
                flags[slot] = 1;
                music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
            } else if (frame == 150) {
                bubble_states[2] = ANIMAL_CARE_BUBBLE_NONE;
            } else if (frame == 180) {
                chicken_phases[2] = ANIMAL_CARE_CHICKEN_HUNGRY;
                u8 * flags = bytes + dirty_offset;
                flags += slot;
                AnimalCareFeedState request = ANIMAL_CARE_FEED_REQUESTED;
                *flags = request;
                feed_states[2] = request;
            } else if (frame == 210) {
                feed_states[2] = ANIMAL_CARE_FEED_HIDDEN;
                chicken_phases[2] = ANIMAL_CARE_CHICKEN_LEAVING;
                chicken_graphics_dirty[2] = 1;
                music_player_2.Start(AUDIO_SFX_CHICKEN_SQUAWK);
            } else if (frame == 240) {
                sprite_motion = ANIMAL_CARE_SPRITE_FEED;
                animation_dirty = 1;
                feed_states[2] = ANIMAL_CARE_FEED_IDLE;
                chicken_phases[2] = ANIMAL_CARE_CHICKEN_ENTERING;
                chicken_graphics_dirty[2] = 1;
                music_player_2.Start(AUDIO_SFX_THROW_ITEM);
            } else if (frame == 270) {
                sprite_motion = ANIMAL_CARE_SPRITE_IDLE;
                animation_dirty = 1;
                chicken_phases[2] = ANIMAL_CARE_CHICKEN_WAITING;
                chicken_graphics_dirty[2] = 1;
                bubble_states[2] = ANIMAL_CARE_BUBBLE_HAPPY;
                bubble_graphics_dirty[2] = 1;
                music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
            } else if (frame == 300) {
                bubble_states[2] = ANIMAL_CARE_BUBBLE_NONE;
                ui_state->EnableResume();
                frame = -1;
                feeding_shown = 1;
            }
            if (chicken_phases[2] == ANIMAL_CARE_CHICKEN_LEAVING)
                ++chicken_y[2];
            else if (chicken_phases[2] == ANIMAL_CARE_CHICKEN_ENTERING)
                --chicken_y[2];
            ++frame;
        } break;

        // In the first example, wait for all five chickens before moving the cursor.
        case ANIMAL_CARE_LESSON_MISSED_FEEDS:
            if (show_missed_feeds) {
                for (slot = 0; slot < ANIMAL_CARE_SLOT_COUNT; ++slot) {
                    switch (chicken_phases[slot]) {
                    case ANIMAL_CARE_CHICKEN_WAITING:
                        if (++lesson_frames[slot] == (wait_frames[slot] >> 1)) {
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_HUNGRY;
                            chicken_graphics_dirty[slot] = 1;
                            lesson_frames[slot] = 0;
                            feed_states[slot] = ANIMAL_CARE_FEED_REQUESTED;
                        }
                        break;
                    case ANIMAL_CARE_CHICKEN_HUNGRY:
                        if (++lesson_frames[slot] == (wait_frames[slot] >> 1)) {
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_LEAVING;
                            chicken_graphics_dirty[slot] = 1;
                            lesson_frames[slot] = 0;
                            feed_states[slot] = ANIMAL_CARE_FEED_HIDDEN;
                            music_player_2.Start(AUDIO_SFX_CHICKEN_SQUAWK);
                        }
                        break;
                    case ANIMAL_CARE_CHICKEN_OUTSIDE:
                        if (fed[slot] && ++lesson_frames[slot] == 120) {
                            lesson_frames[slot] = 0;
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_ENTERING;
                            chicken_graphics_dirty[slot] = 1;
                        }
                        break;
                    case ANIMAL_CARE_CHICKEN_ENTERING:
                        if (--chicken_y[slot] == 0x70) {
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_IDLE;
                            chicken_graphics_dirty[slot] = 1;
                            bubble_states[slot] = ANIMAL_CARE_BUBBLE_HAPPY;
                            bubble_graphics_dirty[slot] = 1;
                            music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
                        }
                        break;
                    case ANIMAL_CARE_CHICKEN_LEAVING:
                        if (++chicken_y[slot] == 0xA8) {
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_OUTSIDE;
                            chicken_graphics_dirty[slot] = 1;
                            bubble_states[slot] = ANIMAL_CARE_BUBBLE_ANGRY;
                            bubble_graphics_dirty[slot] = 1;
                            music_player_2.Start(AUDIO_SFX_ERROR);
                        }
                        break;
                    }
                }
                if (!all_outside) {
                    for (slot = 0;
                         slot < 5
                         && static_cast<i32>(chicken_phases[slot]) == ANIMAL_CARE_CHICKEN_OUTSIDE;
                         ++slot) {
                    }
                    if (slot == 5) {
                        all_outside = 1;
                        sprite_motion = ANIMAL_CARE_SPRITE_MOVE_LEFT;
                        animation_dirty = 1;
                    }
                } else {
                    switch (sprite_motion) {
                    case ANIMAL_CARE_SPRITE_IDLE:
                        break;
                    case ANIMAL_CARE_SPRITE_MOVE_LEFT:
                        feed_cursor_x -= 2;
                        UpdateAnimalCareFeedSlotIndex(this);
                        if (feed_slot_index == 0) {
                            sprite_motion = ANIMAL_CARE_SPRITE_FEED;
                            animation_dirty = 1;
                            feed_states[0] = ANIMAL_CARE_FEED_IDLE;
                            fed[0] = 1;
                            music_player_2.Start(AUDIO_SFX_THROW_ITEM);
                        } else if (feed_slot_index == 2) {
                            sprite_motion = ANIMAL_CARE_SPRITE_IDLE;
                            animation_dirty = 1;
                        }
                        break;
                    case ANIMAL_CARE_SPRITE_MOVE_RIGHT:
                        feed_cursor_x += 2;
                        UpdateAnimalCareFeedSlotIndex(this);
                        if (feed_slot_index != 0 && feed_slot_index != 5) {
                            sprite_motion = ANIMAL_CARE_SPRITE_FEED;
                            animation_dirty = 1;
                            feed_states[feed_slot_index] = ANIMAL_CARE_FEED_IDLE;
                            fed[feed_slot_index] = 1;
                            music_player_2.Start(AUDIO_SFX_THROW_ITEM);
                        }
                        break;
                    case ANIMAL_CARE_SPRITE_FEED:
                        if (++feeding_pause > ANIMAL_CARE_TUTORIAL_FEED_PAUSE) {
                            if (feed_slot_index != 4)
                                sprite_motion = ANIMAL_CARE_SPRITE_MOVE_RIGHT;
                            else
                                sprite_motion = ANIMAL_CARE_SPRITE_MOVE_LEFT;
                            animation_dirty = 1;
                            feeding_pause = 0;
                        }
                        break;
                    }
                }
                first_finished = 1;
                for (slot = 0; slot < ANIMAL_CARE_SLOT_COUNT; ++slot) {
                    if (static_cast<i32>(chicken_phases[slot]) != ANIMAL_CARE_CHICKEN_IDLE) {
                        first_finished = 0;
                        break;
                    }
                }
            }
            break;

        // In the second example, feed each chicken in the scheduled order.
        case ANIMAL_CARE_LESSON_TIMED_FEEDS:
            if (show_timed_feeds) {
                if (frame == 0) {
                    frame = 1;
                    wait_frames[0] = 120;
                    wait_frames[1] = 210;
                    wait_frames[2] = 180;
                    wait_frames[3] = 210;
                    wait_frames[4] = 60;
                    feed_slot_index = 4;
                    feed_cursor_x = 168;
                    sprite_motion = ANIMAL_CARE_SPRITE_IDLE;
                    animation_dirty = 1;
                    feeding_pause = 0;

                    for (slot = 0; slot < ANIMAL_CARE_SLOT_COUNT; ++slot)
                        fed[slot] = 0;
                }
                for (slot = 0; slot < ANIMAL_CARE_SLOT_COUNT; ++slot) {
                    switch (chicken_phases[slot]) {
                    case ANIMAL_CARE_CHICKEN_WAITING:
                        if (++lesson_frames[slot] == wait_frames[slot]) {
                            lesson_frames[slot] = 0;
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_HUNGRY;
                            chicken_graphics_dirty[slot] = 1;
                            feed_states[slot] = ANIMAL_CARE_FEED_REQUESTED;
                        }
                        break;
                    case ANIMAL_CARE_CHICKEN_HUNGRY:
                        if (++lesson_frames[slot] == hunger_delays[slot]) {
                            lesson_frames[slot] = 0;
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_LEAVING;
                            chicken_graphics_dirty[slot] = 1;
                            feed_states[slot] = ANIMAL_CARE_FEED_HIDDEN;
                            music_player_2.Start(AUDIO_SFX_CHICKEN_SQUAWK);
                        }
                        if (fed[slot]) {
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_IDLE;
                            chicken_graphics_dirty[slot] = 1;
                            bubble_states[slot] = ANIMAL_CARE_BUBBLE_HAPPY;
                            bubble_graphics_dirty[slot] = 1;
                            music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
                        }
                        break;
                    case ANIMAL_CARE_CHICKEN_LEAVING:
                        if (++chicken_y[slot] == 0xA8) {
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_OUTSIDE;
                            chicken_graphics_dirty[slot] = 1;
                            bubble_states[slot] = ANIMAL_CARE_BUBBLE_ANGRY;
                            bubble_graphics_dirty[slot] = 1;
                            music_player_2.Start(AUDIO_SFX_ERROR);
                        }
                        if (fed[slot]) {
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_ENTERING;
                            chicken_graphics_dirty[slot] = 1;
                        }
                        break;
                    case ANIMAL_CARE_CHICKEN_ENTERING:
                        if (--chicken_y[slot] == 0x70) {
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_IDLE;
                            chicken_graphics_dirty[slot] = 1;
                            bubble_states[slot] = ANIMAL_CARE_BUBBLE_HAPPY;
                            bubble_graphics_dirty[slot] = 1;
                            music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
                        }
                        break;
                    case ANIMAL_CARE_CHICKEN_OUTSIDE:
                        if (fed[slot]) {
                            chicken_phases[slot] = ANIMAL_CARE_CHICKEN_ENTERING;
                            chicken_graphics_dirty[slot] = 1;
                        }
                        break;
                    }
                }

                switch (sprite_motion) {
                case ANIMAL_CARE_SPRITE_IDLE: {
                    i32 target = feeding_order[order_index];
                    if (static_cast<i32>(chicken_phases[target]) > ANIMAL_CARE_CHICKEN_WAITING) {
                        sprite_motion = ANIMAL_CARE_SPRITE_FEED;
                        animation_dirty = 1;
                        fed[target] = 1;
                        feed_states[feeding_order[order_index]] = ANIMAL_CARE_FEED_IDLE;
                        music_player_2.Start(AUDIO_SFX_THROW_ITEM);
                    }
                    break;
                }
                case ANIMAL_CARE_SPRITE_MOVE_LEFT:
                    feed_cursor_x -= 2;
                    UpdateAnimalCareFeedSlotIndex(this);
                    if (feed_slot_index == feeding_order[order_index]) {
                        sprite_motion = ANIMAL_CARE_SPRITE_IDLE;
                        animation_dirty = 1;
                    }
                    break;
                case ANIMAL_CARE_SPRITE_MOVE_RIGHT:
                    feed_cursor_x += 2;
                    UpdateAnimalCareFeedSlotIndex(this);
                    if (feed_slot_index == feeding_order[order_index]) {
                        sprite_motion = ANIMAL_CARE_SPRITE_IDLE;
                        animation_dirty = 1;
                    }
                    break;
                case ANIMAL_CARE_SPRITE_FEED:
                    if (++feeding_pause == ANIMAL_CARE_TUTORIAL_FEED_PAUSE) {
                        feeding_pause = 0;
                        if (order_index == 0 || order_index == 2)
                            sprite_motion = ANIMAL_CARE_SPRITE_MOVE_LEFT;
                        else if (order_index == 1 || order_index == 3)
                            sprite_motion = ANIMAL_CARE_SPRITE_MOVE_RIGHT;
                        animation_dirty = 1;
                        ++order_index;
                    }
                    break;
                }
                second_finished = 1;
                for (slot = 0; slot < ANIMAL_CARE_SLOT_COUNT; ++slot) {
                    if (static_cast<i32>(chicken_phases[slot]) != ANIMAL_CARE_CHICKEN_IDLE) {
                        second_finished = 0;
                        break;
                    }
                }
            }
            break;
        }
        UpdateAnimalCareBubbles(this);
        DrawAnimalCareMinigameFrame(this);
    }
}

extern "C" void ShowAnimalCareMinigameTargetScore(HarvestSpriteAnimalCareCore * core)
{
#ifdef UNIFY_REGIONS
    char digits[3 * MENU_DIGIT_WIDTH + 1];
    char score_message[sizeof(gText_HarvestSpriteMiniGame_AnimalHusbandry_ScorePrefix) - 1
        + 3 * MENU_DIGIT_WIDTH + sizeof(gText_HarvestSpriteMiniGame_AnimalHusbandry_ScoreResultSuffix)];

    FormatMenuDecimal(core->target_score, digits, 0);
    strcpy(score_message, gText_HarvestSpriteMiniGame_AnimalHusbandry_ScorePrefix);
    strcat(score_message, digits);
    strcat(score_message, gText_HarvestSpriteMiniGame_AnimalHusbandry_ScoreResultSuffix);
#else
    char digits[ANIMAL_CARE_TARGET_DIGIT_CAPACITY];
    char prefix_copy[ANIMAL_CARE_TARGET_PREFIX_CAPACITY];
    char suffix_copy[ANIMAL_CARE_TARGET_SUFFIX_CAPACITY];
    char score_message[36] ALIGN(4);

    FormatMenuDecimal(core->target_score, digits, 0);

    // Form each stack-buffer argument before loading its source symbol.
    char * const prefix_copy_buffer = prefix_copy;
    char const * const & prefix = gText_HarvestSpriteMiniGame_AnimalHusbandry_ScorePrefix;
    memcpy(prefix_copy_buffer, prefix, ANIMAL_CARE_TARGET_PREFIX_BYTES);
    char * const suffix_copy_buffer = suffix_copy;
    char const * suffix = gText_HarvestSpriteMiniGame_AnimalHusbandry_ScoreResultSuffix;
    memcpy(suffix_copy_buffer, suffix, ANIMAL_CARE_TARGET_SUFFIX_BYTES);

    // The command prefix is written twice before the score is appended.
    typedef char AlignedChar ALIGN(4);
    AlignedChar const * const control = prefix;
    memcpy(score_message, control, ANIMAL_CARE_TARGET_PREFIX_BYTES);
    memcpy(score_message, control, ANIMAL_CARE_TARGET_PREFIX_BYTES);
#if defined(REGION_JP)
    strcat(score_message, digits);
    strcat(score_message, suffix);
#elif defined(REGION_US)
    strcat(score_message, suffix);
    strcat(score_message, digits);
#endif
#endif
    bool score_pending = true;
    i32 elapsed_frames = 0;
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);

    {
        HideUiWindowPortrait(core->ui_state.Get());
        UiStateOwner * window = core->ui_state.Get();
        HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;
        window->Update(&hardware->input, sprites, display, commands, interrupts, music);
    }

    DrawAnimalCareMinigameFrame(core);
    while (core->phase == SPRITE_GAME_TARGET_SCORE)
    {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);

        i32 previous_state = core->ui_state.Get()->GetState();
        UiStateOwner * window = core->ui_state.Get();
        HardwareCoreState * hardware = GetHardwareCoreState(&core->state);
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;

        u32 next_state = window->Update(&hardware->input, sprites, display, commands, interrupts, music);

        switch (next_state) {
        case UI_WINDOW_HIDDEN:
            if (!score_pending)
                core->phase = SPRITE_GAME_WAIT_FOR_START;
            else
                OpenUiWindow(core->ui_state.Get());
            break;
        case UI_WINDOW_READY:
            if (previous_state == UI_WINDOW_OPENING) {
                SetUiWindowText(core->ui_state.Get(), score_message);
                core->ui_state->DisableResume();
                score_pending = false;
            }
            // Fall through to the timeout while the window is active.
        case UI_WINDOW_OPENING:
        case UI_WINDOW_CLOSING:
        case UI_WINDOW_PRINTING:
        case UI_WINDOW_WAITING:
        case UI_WINDOW_CHOICES:
            if (++elapsed_frames > 120) {
                core->ui_state->EnableResume();
                CloseUiWindow(core->ui_state.Get());
            }
            break;
        }

        DrawAnimalCareMinigameFrame(core);
    }
}

void HarvestSpriteAnimalCareCore::WaitForStart()
{
    i32 frames = 0;
    GetHardwareDisplayState(&this->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    DrawAnimalCareMinigameFrame(this);
    music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
    while (phase == SPRITE_GAME_WAIT_FOR_START) {
        UpdateHardwareFrame(this);
        DrawAnimalCareMinigameFrame(this);
        if (++frames > 120)
            phase = SPRITE_GAME_PLAYING;
    }
}

extern "C" void RunAnimalCareMinigameRound(HarvestSpriteAnimalCareCore * core)
{
    i32 frame = 0;
    for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(core->chicken_phases)); ++i) {
        core->chicken_phases[i] = ANIMAL_CARE_CHICKEN_WAITING;
        core->chicken_graphics_dirty[i] = 1;
    }
    IndexedResourceHandle * handle = new IndexedResourceHandle(
        core->pause_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->round_banner_handle = handle;
    ResolveIndexedResourceHandle(handle, 0);
    core->round_banner_group = core->round_banner_handle->GetGroupData();

    UPLOAD_MINIGAME_GROUP(&core->state, core->round_banner_group,
        core->tiles.round_banner, SPRITE_GAME_ROUND_PALETTE);

    DrawAnimalCareMinigameFrame(core);

    while (core->phase == SPRITE_GAME_PLAYING) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (core->animations_paused) {
        case SPRITE_GAME_RUNNING:
            UpdateAnimalCareInput(core);
            UpdateAnimalCareChickenStates(core);
            UpdateAnimalCareBubbles(core);
            ++frame;
            UpdateAnimalCareCountdown(core, frame);
            if (frame == SPRITE_GAME_FRAMES_PER_SECOND)
                frame = 0;
            break;
        case SPRITE_GAME_PAUSED:
            if (GetHardwarePressedKeys(&core->state) & START_BUTTON)
                ToggleAnimalCareAnimationPause(core);
            break;
        }
        DrawAnimalCareMinigameFrame(core);
    }
}

// Passing the byte count by reference preserves the score screen stack layout.
static inline void QueueResultTransfer(HardwareDmaQueue * queue, void const * source, void * destination,
    u32 const & bytes)
{
    DmaTransferDescriptor transfer;
    transfer.SetCopy(source, destination, bytes);
    queue->Append<true>(transfer);
}

// Keep both score snapshots as out-of-line copies.
namespace AnimalCareResults
{
extern "C" void * memcpy(void *, void const *, u32);
}

extern "C" void ShowAnimalCareMinigameResults(HarvestSpriteAnimalCareCore * core)
{
    i32 i = 0;
    core->sprite_motion = i;
    core->animation_dirty = 1;
    for (; i < static_cast<i32>(ARRAY_COUNT(core->chicken_phases)); ++i) {
        if (static_cast<i32>(core->chicken_phases[i]) != ANIMAL_CARE_CHICKEN_OUTSIDE) {
            core->chicken_phases[i] = ANIMAL_CARE_CHICKEN_IDLE;
            core->chicken_graphics_dirty[i] = 1;
        }
        core->bubble_states[i] = ANIMAL_CARE_BUBBLE_NONE;
        core->bubble_graphics_dirty[i] = 1;
    }

    core->feeds_counted -= ARRAY_COUNT(core->chicken_phases);
    core->score = core->feeds_counted - core->feeding_mistakes;
    if (core->score < 0)
        core->score = 0;
    if (core->feeds_counted > ANIMAL_CARE_MAX_DISPLAYED_SCORE)
        core->feeds_counted = ANIMAL_CARE_MAX_DISPLAYED_SCORE;
    if (core->feeding_mistakes > ANIMAL_CARE_MAX_DISPLAYED_SCORE)
        core->feeding_mistakes = ANIMAL_CARE_MAX_DISPLAYED_SCORE;
    if (core->score > ANIMAL_CARE_MAX_DISPLAYED_SCORE)
        core->score = ANIMAL_CARE_MAX_DISPLAYED_SCORE;

    i32 final_scores[ANIMAL_CARE_NUM_SCORE_ROWS];
    i32 snapshot[ANIMAL_CARE_NUM_SCORE_ROWS];
    {
        i32 values[ANIMAL_CARE_NUM_SCORE_ROWS];
        i32 * row = values;
        *row = core->feeds_counted;
        ++row;
        *row = core->feeding_mistakes;
        ++row;
        *row = core->score;
        AnimalCareResults::memcpy(snapshot, values, sizeof(snapshot));
    }
    AnimalCareResults::memcpy(final_scores, snapshot, sizeof(final_scores));
    i32 count_frame = 0;

    WriteHardwareDisplayFlags(GetHardwareDisplayState(&core->state)->registers.control.dispcnt,
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    {
        GameSceneTalkWindowOwner & window = core->ui_state;
        UiStateOwner * old = window.Get();
        UiStateOwner * empty = nullptr;
        // Bias both sides of the null test so agbcp keeps the owner check
        // separate from the null check emitted by delete.
        uptr const address = reinterpret_cast<uptr>(old);
        if (address + 1u != 1u)
            delete old;
        window.value = empty;
    }
    core->ui_state = new UiStateOwner(0, 24, 0, 0, ObjTileCollection(), ObjPaletteCollection());
    {
        UiStateOwner * window = core->ui_state.Get();
        HardwareInputState * input = &GetHardwareCoreState(&core->state)->input;
        HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
        HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
        HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
        HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
        HardwareMusicPlayerSlot * music = &core->music_player_1;
        window->Update(input, sprites, display, commands, interrupts, music);
    }

    // Start each score row at zero before counting up to its final value.
    char score_text[8];
    FormatMenuDecimal(0, score_text, 0);
    for (i = 0; i < ANIMAL_CARE_NUM_SCORE_ROWS; ++i) {
        core->result_tiles[i].Clear();
        if (i != 1) {
            i32 x = 32 - strlen(score_text) * 8;
            core->result_tiles[i].DrawStringExt(x, 0, score_text, 0, 5);
        } else {
            i32 x = 32 - strlen(score_text) * 8;
            core->result_tiles[1].DrawStringExt(x, 0, score_text, 0, 7);
        }
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        void const * buffer = core->result_tiles[i].TileData();
        u32 tile = i * ANIMAL_CARE_TILES_PER_SCORE_ROW + core->tiles.result_score.GetTileIndex();
        // Keep the queue live separately while constructing the transfer.
        HardwareDmaQueue * target = queue;
        QueueResultTransfer(target, buffer, OBJ_VRAM_TILES[tile],
            core->result_tiles[i].TileBytes());
        FillHardwareDma3(0, &core->result_sprites[i], sizeof(core->result_sprites[i]));
        if (i != 2) {
            core->result_sprites[i] = InitializeMosaicSpriteOam(
                120, i * 16 + 109, core->tiles.result_score.GetTileIndex() + i * ANIMAL_CARE_TILES_PER_SCORE_ROW, 2, 0,
                ST_OAM_SIZE_2, ST_OAM_H_RECTANGLE);
        } else {
            core->result_sprites[2] = InitializeMosaicSpriteOam(
                184, 141, core->tiles.result_score.GetTileIndex() + 2 * ANIMAL_CARE_TILES_PER_SCORE_ROW, 2, 0,
                ST_OAM_SIZE_2, ST_OAM_H_RECTANGLE);
        }
    }

    IndexedResourceHandle * feed_icon = new IndexedResourceHandle(core->feed_archive.Get(), 0, ANIMATION_STEP_NORMAL);
    core->feed_icon_handle = feed_icon;
    IndexedResourceSpriteParameters * feed_parameters = new IndexedResourceSpriteParameters;
    core->feed_icon_parameters = feed_parameters;
    ResolveIndexedResourceHandle(core->feed_icon_handle.Get(), 1);
    core->feed_icon_parameters->x = 112;
    core->feed_icon_parameters->y = 117;
    IndexedResourceSpriteParameters * feed_sprite = core->feed_icon_parameters.Get();
    feed_sprite->tile_offset = core->tiles.result_score.GetTileIndex() + ANIMAL_CARE_LEFT_SCORE_SPRITE_TILES;
    core->feed_icon_parameters->palette_offset = 9;
    core->feed_icon_parameters->mosaic = 1;
    core->feed_icon_group = core->feed_icon_handle->GetGroupData();
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourceTileRange const & tiles = core->feed_icon_group.tiles;
        IndexedResourceTileUnit const * source = tiles.data;
        u32 tile = core->tiles.result_score.GetTileIndex();
        u32 bytes = tiles.GetByteCount();
        QueueResultTransfer(queue, source, OBJ_VRAM_TILES[tile + ANIMAL_CARE_LEFT_SCORE_SPRITE_TILES], bytes);
    }
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourcePaletteRange const & palette = core->feed_icon_group.palettes;
        IndexedResourcePaletteBank const * data = palette.data;
        IndexedResourcePaletteBank const * source = data;
        u32 bytes = palette.GetByteCount();
        {
            HardwareDmaQueue * target = queue;
            QueueResultTransfer(target, source, OBJ_PLTT_BANKS[9], bytes);
        }
    }

    IndexedResourceHandle * mistake_icon =
        new IndexedResourceHandle(core->emotion_bubble_archive.Get(), ENTITY_EMOTE_ANGRY, ANIMATION_STEP_NORMAL);
    core->mistake_icon_handle = mistake_icon;
    IndexedResourceSpriteParameters * mistake_parameters = new IndexedResourceSpriteParameters;
    core->mistake_icon_parameters = mistake_parameters;
    ResolveIndexedResourceHandle(core->mistake_icon_handle.Get(), 0);
    core->mistake_icon_parameters->x = 104;
    core->mistake_icon_parameters->y = 125;
    IndexedResourceSpriteParameters * mistake_sprite = core->mistake_icon_parameters.Get();
    mistake_sprite->tile_offset = core->tiles.result_score.GetTileIndex() + ANIMAL_CARE_RIGHT_SCORE_SPRITE_TILES;
    core->mistake_icon_parameters->palette_offset = 11;
    core->mistake_icon_parameters->mosaic = 1;
    core->mistake_icon_group = core->mistake_icon_handle->GetGroupData();
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourceTileRange const & tiles = core->mistake_icon_group.tiles;
        IndexedResourceTileUnit const * source = tiles.data;
        u32 tile = core->tiles.result_score.GetTileIndex();
        u32 bytes = tiles.GetByteCount();
        QueueResultTransfer(queue, source, OBJ_VRAM_TILES[tile + ANIMAL_CARE_RIGHT_SCORE_SPRITE_TILES], bytes);
    }
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourcePaletteRange const & palette = core->mistake_icon_group.palettes;
        IndexedResourcePaletteBank const * data = palette.data;
        IndexedResourcePaletteBank const * source = data;
        u32 bytes = palette.GetByteCount();
        {
            HardwareDmaQueue * target = queue;
            QueueResultTransfer(target, source, OBJ_PLTT_BANKS[11], bytes);
        }
    }

    if (core->score < core->target_score) {
        IndexedResourceHandle * reaction =
            new IndexedResourceHandle(core->miss_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
        core->reaction_handle = reaction;
    } else {
        IndexedResourceHandle * reaction =
            new IndexedResourceHandle(core->clear_banner_archive.Get(), 0, ANIMATION_STEP_NORMAL);
        core->reaction_handle = reaction;
        core->succeeded = true;
    }
    IndexedResourceSpriteParameters * reaction_parameters = new IndexedResourceSpriteParameters;
    core->reaction_parameters = reaction_parameters;
    ResolveIndexedResourceHandle(core->reaction_handle.Get(), 0);
    core->reaction_parameters->x = 64;
    core->reaction_parameters->y = 64;
    IndexedResourceSpriteParameters * reaction_sprite = core->reaction_parameters.Get();
    reaction_sprite->tile_offset = core->tiles.reaction.GetTileIndex();
    core->reaction_parameters->palette_offset = 12;
    core->reaction_parameters->mosaic = 1;
    core->reaction_group = core->reaction_handle->GetGroupData();
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourceTileRange const & tiles = core->reaction_group.tiles;
        IndexedResourceTileUnit const * source = tiles.data;
        u32 tile = core->tiles.reaction.GetTileIndex();
        u32 bytes = tiles.GetByteCount();
        QueueResultTransfer(queue, source, OBJ_VRAM_TILES[tile], bytes);
    }
    {
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
        IndexedResourcePaletteRange const & palette = core->reaction_group.palettes;
        IndexedResourcePaletteBank const * data = palette.data;
        IndexedResourcePaletteBank const * source = data;
        u32 bytes = palette.GetByteCount();
        {
            HardwareDmaQueue * target = queue;
            QueueResultTransfer(target, source, OBJ_PLTT_BANKS[12], bytes);
        }
    }

    PauseAnimalCareAnimations(core);
    core->music_player_0.SetVolume(205, 0xFFFF);
    DrawAnimalCareMinigameFrame(core);

    i32 intro_frame = 0;
    i32 reaction_frame = 0;
    i32 displayed_scores[ANIMAL_CARE_NUM_SCORE_ROWS];
    for (i32 j = 0; j < ANIMAL_CARE_NUM_SCORE_ROWS; ++j)
        displayed_scores[j] = 0;
    i32 score_row = 0;
    while (core->phase == SPRITE_GAME_RESULTS) {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        if (core->result_phase == SPRITE_GAME_BEFORE_SUMMARY) {
            if (++intro_frame == 120) {
                intro_frame = 0;
                core->result_phase = SPRITE_GAME_COUNT_SCORES;
            }
        } else {
            u32 keys = GetHardwareRepeatedKeys(&core->state);
            i32 previous_window_state = core->ui_state->GetState();
            u32 state;
            {
                UiStateOwner * window = core->ui_state.Get();
                HardwareInputState * input = &GetHardwareCoreState(&core->state)->input;
                HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
                HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
                HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
                HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
                HardwareMusicPlayerSlot * music = &core->music_player_1;
                state = window->Update(input, sprites, display, commands, interrupts, music);
            }
            switch (state) {
            case UI_WINDOW_HIDDEN:
                OpenUiWindow(core->ui_state.Get());
                break;
            case UI_WINDOW_OPENING:
            case UI_WINDOW_CLOSING:
            case UI_WINDOW_PRINTING:
            case UI_WINDOW_WAITING:
            case UI_WINDOW_CHOICES:
                break;
            case UI_WINDOW_READY:
                if (previous_window_state == UI_WINDOW_OPENING) {
                    SetUiWindowText(core->ui_state.Get(),
                                    gText_HarvestSpriteMiniGame_AnimalHusbandry_ScoreSummary);
                    core->ui_state->DisableResume();
                    core->show_score_summary = previous_window_state;
                }
                break;
            }

            switch (static_cast<i32>(core->result_phase)) {
            case SPRITE_GAME_COUNT_SCORES:
                if (core->show_score_summary != 0) {
                    if (++count_frame == 20) {
                        count_frame = 0;
                        ++displayed_scores[score_row];
                        core->music_player_2.Start(AUDIO_SFX_CHICKEN_SQUAWK);
                        FormatMenuDecimal(displayed_scores[score_row], score_text, 0);
                        core->result_tiles[score_row].Clear();
                        if (score_row != 1) {
                            i32 x = 32 - strlen(score_text) * 8;
                            core->result_tiles[score_row].DrawStringExt(x, 0, score_text, 0, 5);
                        } else {
                            i32 x = 32 - strlen(score_text) * 8;
                            core->result_tiles[1].DrawStringExt(x, 0, score_text, 0, 7);
                        }
                        HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                        void const * buffer = core->result_tiles[score_row].TileData();
                        u32 tile = score_row * ANIMAL_CARE_TILES_PER_SCORE_ROW
                            + core->tiles.result_score.GetTileIndex();
                        // Keep the queue live separately while constructing the transfer.
                        HardwareDmaQueue * target = queue;
                        QueueResultTransfer(target, buffer, OBJ_VRAM_TILES[tile],
                            core->result_tiles[score_row].TileBytes());
                    }
                    if (displayed_scores[score_row] == final_scores[score_row])
                        ++score_row;
                    if (keys & SPRITE_GAME_RESULT_KEYS) {
                        for (i = 0; i < ANIMAL_CARE_NUM_SCORE_ROWS; ++i) {
                            displayed_scores[i] = final_scores[i];
                            FormatMenuDecimal(displayed_scores[i], score_text, 0);
                            core->result_tiles[i].Clear();
                            if (i != 1) {
                                i32 x = 32 - strlen(score_text) * 8;
                                core->result_tiles[i].DrawStringExt(x, 0, score_text, 0, 5);
                            } else {
                                i32 x = 32 - strlen(score_text) * 8;
                                core->result_tiles[1].DrawStringExt(x, 0, score_text, 0, 7);
                            }
                            HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                            void const * buffer = core->result_tiles[i].TileData();
                            u32 tile = i * ANIMAL_CARE_TILES_PER_SCORE_ROW + core->tiles.result_score.GetTileIndex();
                            // Keep the queue live separately while constructing the transfer.
                            HardwareDmaQueue * target = queue;
                            QueueResultTransfer(target, buffer, OBJ_VRAM_TILES[tile],
                                core->result_tiles[i].TileBytes());
                        }
                    }
                    if (displayed_scores[0] == final_scores[0] && displayed_scores[1] == final_scores[1]
                        && displayed_scores[2] == final_scores[2])
                        core->result_phase = SPRITE_GAME_SHOW_BANNER;
                }
                break;
            case SPRITE_GAME_SHOW_BANNER:
                ++reaction_frame;
                if (reaction_frame == 60) {
                    core->show_result_sprite = 1;
                    if (!core->succeeded)
                        core->music_player_2.Start(AUDIO_SFX_MINIGAME_FAILURE);
                    else
                        core->music_player_2.Start(AUDIO_SFX_ITEM_OBTAINED);
                }
                if (reaction_frame == 240) {
                    reaction_frame = 0;
                    core->result_phase = SPRITE_GAME_WAIT_FOR_EXIT;
                }
                break;
            case SPRITE_GAME_WAIT_FOR_EXIT:
                ++reaction_frame;
                if ((keys & SPRITE_GAME_RESULT_KEYS) || reaction_frame == 600)
                    core->phase = SPRITE_GAME_EXIT;
                break;
            }
        }
        DrawAnimalCareMinigameFrame(core);
    }
}

extern "C" void UpdateAnimalCareFeedSlotIndex(HarvestSpriteAnimalCareCore * self)
{
    for (i32 i = 0; i <= 4; i++)
    {
        if (self->feed_cursor_x
            == gAnimalCareFeedSlotXPositions[i])
        {
            self->feed_slot_index = i;
            return;
        }
    }

    self->feed_slot_index = 5;
}

extern "C" void UpdateAnimalCareInput(HarvestSpriteAnimalCareCore * core)
{
    GetHardwareRepeatedKeys(&core->state);
    u32 held = GetHardwareHeldKeys(&core->state);
    u32 pressed = GetHardwarePressedKeys(&core->state);
    switch (core->sprite_motion) {
    case ANIMAL_CARE_SPRITE_MOVE_LEFT:
    case ANIMAL_CARE_SPRITE_MOVE_RIGHT:
        {
            u32 horizontal = held & (DPAD_LEFT | DPAD_RIGHT);
            if (horizontal == 0) {
                UpdateAnimalCareFeedSlotIndex(core);
                if (core->feed_slot_index != 5) {
                    core->sprite_motion = ANIMAL_CARE_SPRITE_IDLE;
                    core->animation_dirty = 1;
                }
            } else if ((held & DPAD_LEFT) && core->sprite_motion != ANIMAL_CARE_SPRITE_MOVE_LEFT) {
                core->sprite_motion = ANIMAL_CARE_SPRITE_MOVE_LEFT;
                core->animation_dirty = 1;
            } else if ((held & DPAD_RIGHT) && core->sprite_motion != ANIMAL_CARE_SPRITE_MOVE_RIGHT) {
                core->sprite_motion = ANIMAL_CARE_SPRITE_MOVE_RIGHT;
                core->animation_dirty = 1;
            }
        }
        break;
    case ANIMAL_CARE_SPRITE_IDLE:
        if ((held & A_BUTTON) && core->feed_action_ready)
            ApplyAnimalCareFeedAction(core);
        if (core->sprite_motion == ANIMAL_CARE_SPRITE_IDLE) {
            if (held & DPAD_LEFT) {
                core->sprite_motion = ANIMAL_CARE_SPRITE_MOVE_LEFT;
                core->animation_dirty = 1;
            } else if (held & DPAD_RIGHT) {
                core->sprite_motion = ANIMAL_CARE_SPRITE_MOVE_RIGHT;
                core->animation_dirty = 1;
            }
        }
        break;
    case ANIMAL_CARE_SPRITE_FEED:
        if (++core->feed_action_frames > 30) {
            core->sprite_motion = ANIMAL_CARE_SPRITE_IDLE;
            core->animation_dirty = 1;
            core->feed_action_frames = 0;
            if (held & A_BUTTON)
                core->feed_action_ready = 0;
        }
        break;
    }
    if (core->feed_action_ready == 0 && (held & A_BUTTON) == 0)
        core->feed_action_ready = 1;
    if (core->sprite_motion == ANIMAL_CARE_SPRITE_MOVE_LEFT && core->feed_cursor_x > 73)
        core->feed_cursor_x -= 2;
    else if (core->sprite_motion == ANIMAL_CARE_SPRITE_MOVE_RIGHT && core->feed_cursor_x <= 166)
        core->feed_cursor_x += 2;
    if (pressed & START_BUTTON)
        ToggleAnimalCareAnimationPause(core);
}

extern "C" void UpdateAnimalCareChickenStates(HarvestSpriteAnimalCareCore * core)
{
    for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(core->wait_intervals)); ++index) {
        if (core->needs_wait_interval[index]) {
            i32 const minimum_wait = 180;
            i32 interval_range = 180;
            u16 sample = rand();
            i32 scaled_wait = (sample * interval_range) >> 16;
            // Computing the stride first keeps the index shift ahead of the array load.
            i32 const byte_offset = index * sizeof(core->wait_intervals[0]);
            u16 * intervals = core->wait_intervals;
            u16 & timer = intervals[index];
            bool request_pending = false;
            timer = scaled_wait + minimum_wait;
            core->needs_wait_interval[index] = request_pending;
        }
        switch (core->chicken_phases[index]) {
        case ANIMAL_CARE_CHICKEN_ENTERING:
            if (core->chicken_y[index] > 112)
                --core->chicken_y[index];
            if (core->chicken_y[index] == 112) {
                core->chicken_phases[index] = ANIMAL_CARE_CHICKEN_WAITING;
                core->bubble_states[index] = ANIMAL_CARE_BUBBLE_HAPPY;
                core->needs_wait_interval[index] = true;
                core->chicken_phase_frames[index] = 0;
                core->chicken_graphics_dirty[index] = 1;
                core->bubble_graphics_dirty[index] = 1;
            }
            break;
        case ANIMAL_CARE_CHICKEN_LEAVING:
            ++core->chicken_y[index];
            if (core->chicken_y[index] == 168) {
                core->chicken_phases[index] = ANIMAL_CARE_CHICKEN_OUTSIDE;
                core->bubble_states[index] = ANIMAL_CARE_BUBBLE_ANGRY;
                ++core->feeding_mistakes;
                core->chicken_graphics_dirty[index] = 1;
                core->bubble_graphics_dirty[index] = 1;
                core->music_player_2.Start(AUDIO_SFX_ERROR);
            }
            break;
        case ANIMAL_CARE_CHICKEN_REENTRY_DELAY:
            ++core->chicken_reentry_frames[index];
            if (core->chicken_reentry_frames[index] == 300) {
                core->chicken_reentry_frames[index] = 0;
                core->chicken_phases[index] = ANIMAL_CARE_CHICKEN_ENTERING;
                core->chicken_graphics_dirty[index] = 1;
            }
            break;
        case ANIMAL_CARE_CHICKEN_WAITING:
            ++core->chicken_phase_frames[index];
            if (core->chicken_phase_frames[index] == (core->wait_intervals[index] >> 1)) {
                core->chicken_phase_frames[index] = 0;
                core->chicken_phases[index] = ANIMAL_CARE_CHICKEN_HUNGRY;
                core->feed_states[index] = ANIMAL_CARE_FEED_REQUESTED;
                core->chicken_graphics_dirty[index] = 1;
            }
            if (core->feed_count_pending[index]) {
                ++core->feeds_counted;
                core->feed_count_pending[index] = 0;
                if (core->feeds_counted > 5)
                    core->music_player_4.Start(AUDIO_SFX_STAR_SPARKLE);
            }
            break;
        case ANIMAL_CARE_CHICKEN_HUNGRY:
            ++core->chicken_phase_frames[index];
            if (core->chicken_phase_frames[index] == (core->wait_intervals[index] >> 1)) {
                core->chicken_phase_frames[index] = 0;
                core->chicken_phases[index] = ANIMAL_CARE_CHICKEN_LEAVING;
                core->feed_states[index] = ANIMAL_CARE_FEED_HIDDEN;
                core->chicken_graphics_dirty[index] = 1;
                core->music_player_2.Start(AUDIO_SFX_CHICKEN_SQUAWK);
            }
            break;
        }
    }
}

extern "C" void UpdateAnimalCareBubbles(HarvestSpriteAnimalCareCore * core)
{
    for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(core->bubble_states)); ++index)
    {
        switch (core->bubble_states[index])
        {
        case ANIMAL_CARE_BUBBLE_ANGRY:
        case ANIMAL_CARE_BUBBLE_HAPPY:
            ++core->bubble_frames[index];
            if (core->bubble_frames[index] == ANIMAL_CARE_BUBBLE_FRAMES)
            {
                core->bubble_frames[index] = 0;
                core->bubble_states[index] = ANIMAL_CARE_BUBBLE_NONE;
                core->bubble_graphics_dirty[index] = 1;
            }
            break;
        }
    }
}

u16 GetAnimalCareSpriteResourceIndex(HarvestSpriteAnimalCareCore * self)
{
    return gAnimalCareSpriteAnimations[self->sprite_motion] + self->sprite_variant * SPRITE_GAME_ANIMATION_STRIDE;
}

extern "C" u16 GetAnimalCareFeedResourceIndex(HarvestSpriteAnimalCareCore * core, u32 index)
{
    u16 const * table = gAnimalCareFeedResourceIndices;
    return table[core->feed_states[index]];
}

extern "C" u16 GetAnimalCareChickenResourceIndex(HarvestSpriteAnimalCareCore * core, u32 index)
{
    u16 const * table = gAnimalCareChickenResourceIndices;
    return table[core->chicken_phases[index]];
}

extern "C" u16 GetAnimalCareBubbleResourceIndex(HarvestSpriteAnimalCareCore * core, u32 index)
{
    u16 const * table = gAnimalCareBubbleResourceIndices;
    return table[core->bubble_states[index]];
}

extern "C" u16 GetAnimalCareInstructionPortrait(HarvestSpriteAnimalCareCore const * core)
{
    u16 const * table = gAnimalCareInstructionPortraits;
    return table[core->instruction_portrait_index];
}

extern "C" void ApplyAnimalCareFeedAction(HarvestSpriteAnimalCareCore * core)
{
    UpdateAnimalCareFeedSlotIndex(core);
    core->sprite_motion = ANIMAL_CARE_SPRITE_FEED;
    core->animation_dirty = 1;
    if (core->feed_states[core->feed_slot_index] == ANIMAL_CARE_FEED_IDLE) {
        if (core->chicken_phases[core->feed_slot_index] == ANIMAL_CARE_CHICKEN_WAITING) {
            core->chicken_phase_frames[core->feed_slot_index] = 0;
            core->bubble_states[core->feed_slot_index] = ANIMAL_CARE_BUBBLE_ANGRY;
            ++core->feeding_mistakes;
            core->bubble_graphics_dirty[core->feed_slot_index] = 1;
            core->bubble_frames[core->feed_slot_index] = 0;
            core->music_player_2.Start(AUDIO_SFX_ERROR);
        }
    } else if (core->feed_states[core->feed_slot_index] == ANIMAL_CARE_FEED_REQUESTED) {
        u32 feed_slot = core->feed_slot_index;
        core->feed_states[feed_slot] = ANIMAL_CARE_FEED_IDLE;
        core->chicken_phase_frames[feed_slot] = 0;
        core->needs_wait_interval[core->feed_slot_index] = true;
        u32 animation_slot = core->feed_slot_index;
        core->chicken_phases[animation_slot] = ANIMAL_CARE_CHICKEN_WAITING;
        core->bubble_states[animation_slot] = ANIMAL_CARE_BUBBLE_HAPPY;
        core->chicken_graphics_dirty[animation_slot] = 1;
        core->feed_count_pending[core->feed_slot_index] = 1;
        core->bubble_graphics_dirty[core->feed_slot_index] = 1;
        core->music_player_2.Start(AUDIO_SFX_THROW_ITEM);
    } else {
        core->music_player_2.Start(AUDIO_SFX_THROW_ITEM);
        u32 feed_slot = core->feed_slot_index;
        core->feed_states[feed_slot] = ANIMAL_CARE_FEED_IDLE;
        core->feed_count_pending[feed_slot] = 1;
        u32 animation_slot = core->feed_slot_index;
        if (core->chicken_phases[animation_slot] == ANIMAL_CARE_CHICKEN_LEAVING) {
            core->chicken_phases[animation_slot] = ANIMAL_CARE_CHICKEN_ENTERING;
            core->chicken_graphics_dirty[animation_slot] = 1;
        } else if (core->chicken_phases[animation_slot] == ANIMAL_CARE_CHICKEN_OUTSIDE) {
            core->chicken_phases[animation_slot] = ANIMAL_CARE_CHICKEN_REENTRY_DELAY;
            core->chicken_graphics_dirty[animation_slot] = 1;
        }
    }
}

extern "C" void ToggleAnimalCareAnimationPause(HarvestSpriteAnimalCareCore * core)
{
    core->music_player_3.Start(AUDIO_SFX_ATTENTION_CHIME);
    if (core->animations_paused == SPRITE_GAME_RUNNING)
    {
        core->animations_paused = SPRITE_GAME_PAUSED;
        PauseAnimalCareAnimations(core);
    }
    else
    {
        core->animations_paused = SPRITE_GAME_RUNNING;
        ResumeAnimalCareAnimations(core);
    }
}

HarvestSpriteAnimalCareUiScene::HarvestSpriteAnimalCareUiScene(HarvestSpriteAnimalCareSetup const & setup)
{
    core = new HarvestSpriteAnimalCareCore(setup);
}

HarvestSpriteAnimalCareUiScene::~HarvestSpriteAnimalCareUiScene()
{
    delete core;
}

SceneTransitionOwner HarvestSpriteAnimalCareUiScene::Run()
{
    return core->Run();
}

bool HarvestSpriteAnimalCareUiScene::Succeeded()
{
    return core->Succeeded();
}

u32 HarvestSpriteAnimalCareUiScene::GetScore()
{
    return core->score;
}

HarvestSpriteInstructionPortraitOrder const gAnimalCareInstructionPortraitOrder = {
    { 4, 0, 1, 6, 3, 2, 5 },
};

i32 const gAnimalCareTutorialHungerDelays[ANIMAL_CARE_SLOT_COUNT] = {
    60, 30, 60, 30, 60,
};

i32 const gAnimalCareTutorialFeedingOrder[ANIMAL_CARE_SLOT_COUNT] = {
    4, 0, 2, 1, 3,
};

#ifndef UNIFY_REGIONS
#include FOMT_TEXT_INCLUDE(scene_animal_care_minigame_2.cc)
#endif

// Horizontal positions of the five feeding slots.
u8 const gAnimalCareFeedSlotXPositions[ANIMAL_CARE_SLOT_COUNT] = {
    72, 96, 120, 144, 168,
};

u16 const gAnimalCareSpriteAnimations[ANIMAL_CARE_SPRITE_MOTION_COUNT] = {
    ANIMATION_STAID_FEED_IDLE,
    ANIMATION_STAID_FEED_WALK_LEFT,
    ANIMATION_STAID_FEED_WALK_RIGHT,
    ANIMATION_STAID_FEED_THROW,
};
u16 const gAnimalCareFeedResourceIndices[ANIMAL_CARE_FEED_STATE_COUNT] = {
    1, 0, 0,
};
// The draw loop skips the outside and reentry-delay phases.
u16 const gAnimalCareChickenResourceIndices[ANIMAL_CARE_VISIBLE_PHASE_COUNT] = {
    ANIMATION_CHICKEN_IDLE_UP,
    ANIMATION_CHICKEN_WAITING_UP,
    ANIMATION_CHICKEN_HUNGRY_UP,
    ANIMATION_CHICKEN_WALK_UP,
    ANIMATION_CHICKEN_WALK,
};
u16 const gAnimalCareBubbleResourceIndices[ANIMAL_CARE_BUBBLE_COUNT] = {
    0, ENTITY_EMOTE_ANGRY, ENTITY_EMOTE_HAPPY,
};
u16 const gAnimalCareInstructionPortraits[SPRITE_GAME_VARIANT_COUNT] = {
    TALK_PORTRAIT_STAID_NORMAL,
    TALK_PORTRAIT_TIMID_NORMAL,
    TALK_PORTRAIT_NAPPY_NORMAL,
    TALK_PORTRAIT_BOLD_NORMAL,
    TALK_PORTRAIT_CHEF_NORMAL,
    TALK_PORTRAIT_AQUA_NORMAL,
    TALK_PORTRAIT_HOGGY_NORMAL,
};
