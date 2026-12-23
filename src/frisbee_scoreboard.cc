#include "config.h"
#include "constants/songs.h"
#include "frisbee_scoreboard.hh"
#include "game_state.hh"
#include "ui_text_rows.hh"

FrisbeeScoreboardCore::FrisbeeScoreboardCore(GameStateSaveImage * image)
    : HardwareContext(HardwareInputRepeatParameters(30, 1)),
      save(image), music_player(2), arrow_archive(&gUiNavigationArrowArchive),
      up_arrow(&arrow_archive, NAVIGATION_ARROW_UP),
      down_arrow(&arrow_archive, NAVIGATION_ARROW_DOWN),
      sprite_tiles(4), scroll_y(0)
{
}

#include "hardware_blend.hh"
#include "hardware_blend_owner.hh"
#include "gbaio.h"
#include "hardware_dma_queue.hh"

SceneTransitionOwner FrisbeeScoreboardCore::Run()
{
    HardwareDisplayRegisterValue display_value;
    EnableHardwareForcedBlank(this);
    GetHardwareDisplayState(&this->state)->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&this->state)));
    InitializeDisplay();
    {
        HardwareBlendObject & fade = *blend.object;
        i16 step = BLEND_STEP_NORMAL;
        fade.blend.Begin(step, BLEND_MODE_LIGHTEN, 1);
    }
    GetHardwareCommandList(&this->state)->Append(blend.object);
    phase = FRISBEE_SCOREBOARD_WAIT_FOR_FADE_IN;
    bool finished = false;
    do {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        switch (phase) {
        case FRISBEE_SCOREBOARD_WAIT_FOR_FADE_IN:
            if (!blend.IsQueued())
                phase = FRISBEE_SCOREBOARD_SCROLL;
            break;
        case FRISBEE_SCOREBOARD_SCROLL: {
            u8 down = GetHardwareHeldKeys(&this->state) & DPAD_DOWN;
            if (down) {
                scroll_y += FRISBEE_SCOREBOARD_SCROLL_STEP;
                if (scroll_y > FRISBEE_SCOREBOARD_MAX_SCROLL)
                    scroll_y = FRISBEE_SCOREBOARD_MAX_SCROLL;
            } else if (static_cast<u8>(GetHardwareHeldKeys(&this->state) & DPAD_UP)) {
                scroll_y -= FRISBEE_SCOREBOARD_SCROLL_STEP;
                if (scroll_y < 0)
                    scroll_y = 0;
            }
            bool exit_requested = static_cast<u8>(GetHardwarePressedKeys(&this->state) & B_BUTTON)
                || static_cast<u8>(GetHardwarePressedKeys(&this->state) & START_BUTTON);
            if (exit_requested) {
                music_player.Start(AUDIO_SFX_MENU_CANCEL);
                phase = FRISBEE_SCOREBOARD_START_FADE_OUT;
            }
            HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
            display->registers.background_scroll[1][1] = display_value.value = scroll_y;
            break;
        }
        case FRISBEE_SCOREBOARD_START_FADE_OUT:
            {
                HardwareBlendObject & fade = *blend.object;
                i16 step = BLEND_STEP_NORMAL;
                fade.blend.End(step, BLEND_MODE_LIGHTEN, 1);
            }
            GetHardwareCommandList(&this->state)->Append(blend.object);
            phase = FRISBEE_SCOREBOARD_WAIT_FOR_FADE_OUT;
            break;
        case FRISBEE_SCOREBOARD_WAIT_FOR_FADE_OUT:
            if (!blend.IsQueued())
                finished = true;
            break;
        }
        UpdateArrows();
    } while (!finished);
    return SceneTransitionOwner();
}

#include "hardware_dma.hh"
#include "ui_state.hh"
#include "ui_text_window_border.hh"

namespace {

typedef UiTextTileBuffer<12> ScoreboardNameTiles;

struct ScoreboardDisplayBuffers {
    u16 register_value;
    UiSpriteGlyphBuffer rank_glyph;
    ScoreboardNameTiles name;
};

inline u32 WriteTileDimensions(UiTextTileDimensions & size, u16 width, u16 height)
{
    size.width = width;
    size.height = height;
    // Read both halfwords in place to keep each name call's size in its own slot.
    return reinterpret_cast<u32 const &>(size);
}

} // namespace

void FrisbeeScoreboardCore::InitializeDisplay()
{
    {
        ScoreboardDisplayBuffers work;
        UiTextTileBuffer<FRISBEE_HEADING_WIDTH> heading;
        AnimalFestivalRankingEntry entry;
        UiTextTileDimensions clear_name_size, player_name_size, npc_name_size;

        i32 place, previous_score, blank, contestant;

        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_scroll[0][0], 0);
        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_scroll[0][1], 4);
        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_scroll[1][0], 0);
        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_scroll[1][1], 0);
        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_scroll[2][0], 0);
        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_scroll[2][1], 0);
        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_scroll[3][0], 0);
        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_scroll[3][1], 0);

        FillHardwareDma3(0, BG_VRAM_TILES[0x3FF], 32);
        FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[28], BG_SCREEN_SIZE);
        FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[29], BG_SCREEN_SIZE);
        FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
        FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);

        {
            u16 & control = GetHardwareDisplayState(&state)->registers.control.dispcnt;
            u16 & value = work.register_value;
            value = DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON | DISPCNT_BG1_ON |
                DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON;
            blank = 0;
            control = value;
        }
        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_control[3],
            BGCNT_PRIORITY(3) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(28) | BGCNT_MOSAIC);
        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_control[2],
            BGCNT_PRIORITY(1) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(29) | BGCNT_MOSAIC);
        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_control[1],
            BGCNT_PRIORITY(2) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(30) | BGCNT_MOSAIC);
        STAGE_DISPLAY_REGISTER(&state, work.register_value, background_control[0],
            BGCNT_PRIORITY(0) | BGCNT_CHARBASE(0) | BGCNT_SCREENBASE(31) | BGCNT_MOSAIC);

        CopyHardwareDma3(gUiSharedTiles, BG_CHAR_BLOCKS[0], gUiSharedTileByteCount);
        FillHardwareDma3(0x00030003, BG_SCREEN_BLOCKS[28], BG_SCREEN_SIZE);
        DrawUiTextWindowBorder(BG_SCREEN_BLOCKS[29], 0, 0, 32, 3, blank, blank);
        CopyHardwareDma3(gUiSharedPalette, BG_PLTT_BANKS[0], 32);
        BG_PLTT_BANKS[2][0] = RGB(0, 31, 0);
        BG_PLTT_BANKS[2][1] = blank;
        BG_PLTT_BANKS[2][2] = RGB(24, 16, 16);
        {
            i32 glyph = 0;
            {
                // Keep the renderer's address separate from the DMA source across the glyph loop.
                u32 glyph_offset = offsetof(ScoreboardDisplayBuffers, rank_glyph.tiles);
                for (; glyph <= FRISBEE_GLYPH_RANK_MARK; glyph++) {
#ifdef UNIFY_REGIONS
                    work.rank_glyph.Clear();
#endif
                    u32 character = gFrisbeeScoreboardCharacterCodes[glyph];
                    u32 glyph_foreground = 1;
                    UiTextTileDimensions size(FRISBEE_RANK_GLYPH_WIDTH, 2);
                    DrawCharacterGlyphTo2DGfxBufferExt(reinterpret_cast<u32 const &>(size),
                        reinterpret_cast<u8 *>(&work) + glyph_offset, 0, 0, character, 0, glyph_foreground);
                    CopyHardwareDma3(work.rank_glyph.tiles,
                        BG_VRAM_TILES[FRISBEE_GLYPH_FIRST_TILE + glyph * UiSpriteGlyphBuffer::TileCount],
                        sizeof(work.rank_glyph.tiles));
                }
            }
        }
        FillHardwareDma3(0x03FF03FF, tilemap, sizeof(tilemap));
        {
            AnimalFestivalRankingEntry * output = &entry;
            entry.animal_index = 0;
            output->score = 0;
        }

        place = 0;
        previous_score = 1000;
        contestant = 0;
        {
            i32 foreground = 1;
            // The two name branches keep independent address expressions for the same tile buffer.
            u32 player_name_offset = offsetof(ScoreboardDisplayBuffers, name.tiles);
            u32 npc_name_offset = player_name_offset;
            u32 clear_name_offset = player_name_offset;
            do {
                CopyAnimalFestivalRankingEntry(save->animal_festival_opponents.entries, &entry, contestant);
                Clear2DGfxBuffer(WriteTileDimensions(clear_name_size, ScoreboardNameTiles::TileWidth, 2),
                    reinterpret_cast<u8 *>(&work) + clear_name_offset, 0);
                {
                    // A value copy keeps the player check independent of the NPC name lookup.
                    AnimalFestivalRankingEntry const snapshot = entry;
                    u8 animal_index = snapshot.animal_index;
                    if (animal_index == FRISBEE_PLAYER_DOG) {
                        char const * name = save->dog.GetName();
                        DrawStringTo2DGfxBufferExt(
                            WriteTileDimensions(player_name_size, ScoreboardNameTiles::TileWidth, 2),
                            reinterpret_cast<u8 *>(&work) + player_name_offset, 0, 0, name,
                            animal_index, foreground);
                    } else {
                        char const * name =
                            gText_FrisbeeScoreboard_ContestantNames[entry.animal_index - 1];
                        DrawStringTo2DGfxBufferExt(
                            WriteTileDimensions(npc_name_size, ScoreboardNameTiles::TileWidth, 2),
                            reinterpret_cast<u8 *>(&work) + npc_name_offset, 0, 0, name, 0, foreground);
                    }
                }
                CopyHardwareDma3(work.name.tiles,
                    BG_VRAM_TILES[0x140 + contestant * ScoreboardNameTiles::TileCount],
                    sizeof(work.name.tiles));
                u16 const tile = 0x2140 + contestant * ScoreboardNameTiles::TileCount;
                for (i32 column = 0; column < ScoreboardNameTiles::TileWidth; ++column) {
                    tilemap[contestant * 2 + 4][7 + column] = tile + column;
                    tilemap[contestant * 2 + 5][7 + column] = tile + column + ScoreboardNameTiles::TileWidth;
                }
                if (contestant == 0 || static_cast<i16>(entry.score) != previous_score) {
                    place = contestant;
                    previous_score = static_cast<i16>(entry.score);
                }
                if (place == FRISBEE_RANKING_COUNT - 1)
                    WriteFrisbeeScoreboardGlyphTiles(this, FRISBEE_RANK_TENS_COLUMN, contestant * 2 + 4, 1);
                i32 row = contestant * 2 + 4;
                WriteFrisbeeScoreboardGlyphTiles(this, FRISBEE_RANK_ONES_COLUMN, row, (place + 1) % 10);
                WriteFrisbeeScoreboardGlyphTiles(this, FRISBEE_RANK_MARK_COLUMN, row, FRISBEE_GLYPH_RANK_MARK);

                // Narrow each quotient again after drawing to keep the signed remainder in a halfword.
                i16 score = static_cast<i16>(entry.score);
                i32 const hundreds = score / 100;
                if (static_cast<i16>(hundreds))
                    WriteFrisbeeScoreboardGlyphTiles(this, 20, row, static_cast<i16>(hundreds));
                i16 digit = hundreds;
                score -= digit * 100;

                i32 const tens = score / 10;
                WriteFrisbeeScoreboardGlyphTiles(this, 22, row, static_cast<i16>(tens));
                WriteFrisbeeScoreboardGlyphTiles(this, 24, row, FRISBEE_GLYPH_DECIMAL_POINT);
                digit = tens;
                score -= digit * 10;
                WriteFrisbeeScoreboardGlyphTiles(this, 25, row, score);
                WriteFrisbeeScoreboardGlyphTiles(this, 27, row, FRISBEE_GLYPH_METERS);
                contestant++;
            } while (contestant < FRISBEE_RANKING_COUNT);
        }
        CopyHardwareDma3(tilemap, BG_SCREEN_BLOCKS[30], sizeof(tilemap));
        FillHardwareDma3(0x03FF03FF, tilemap, sizeof(tilemap));
        heading.Clear();
        {
            char const * title = gText_Frisbee_TournamentScoreboard;
            i32 foreground = 1;
            heading.DrawStringExt(0, 0, title, 0, foreground);
        }
        CopyHardwareDma3(heading.tiles, BG_VRAM_TILES[0x100], sizeof(heading.tiles));
        {
            u16 first_tile = 0x2100;
            i32 heading_column = 0;
            i32 next_lower_tile = first_tile + FRISBEE_HEADING_WIDTH;
            u16 * lower = &tilemap[2][FRISBEE_HEADING_COLUMN];
            u16 * upper = &tilemap[1][0];
            // The upper half of a 16-bit tile is zero. Keep the row reload
            // separate from the column adjustment in agbcp.
            upper += FRISBEE_HEADING_COLUMN + (*upper >> 16);

            for (; heading_column < FRISBEE_HEADING_WIDTH; ++heading_column) {
                *upper = first_tile + heading_column;
                *lower++ = next_lower_tile++;
                // Keep the two row cursors in their original registers.
                do {
                    ++upper;
                } while (0);
            }
        }
        CopyHardwareDma3(tilemap, BG_SCREEN_BLOCKS[31], sizeof(tilemap));
    }
    // Use the frame's group index directly to avoid an extra halfword conversion.
    IndexedResourceHandle const & handle = up_arrow.resource;
    IndexedResourceGroupResult arrows =
        handle.resource->GetGroupData(handle.resolved_resource[handle.current_entry_index].group_index);
    {
        IndexedResourcePaletteBank const * colors = arrows.palettes.data;
        CopyHardwareDma3(colors, OBJ_PLTT_BANKS[obj_palette_collection.GetIndex()], arrows.palettes.GetByteCount());
    }
}


extern "C" void WriteFrisbeeScoreboardGlyphTiles(FrisbeeScoreboardCore * core,
    unsigned x, unsigned y, unsigned glyph)
{
    u32 tile_offset = glyph * UiSpriteGlyphBuffer::TileCount;
    u32 upper_tile = FRISBEE_GLYPH_TILE_BASE + tile_offset;
    i32 column = 0;

    size_t const tilemap_offset = offsetof(FrisbeeScoreboardCore, tilemap);
    size_t const row_bytes = sizeof(core->tilemap[0]);
    size_t lower_offset = (y + 1) * row_bytes;
    u32 lower_tile = FRISBEE_GLYPH_TILE_BASE + UiSpriteGlyphBuffer::TileWidth + tile_offset;
    size_t column_offset = x * sizeof(u16);
    lower_offset += tilemap_offset;
    uptr storage = reinterpret_cast<uptr>(core);
    u16 * lower = reinterpret_cast<u16 *>((column_offset + lower_offset) + storage);
    size_t upper_offset = y * row_bytes + tilemap_offset;
    u16 * upper = reinterpret_cast<u16 *>((column_offset + upper_offset) + storage);

    do {
        *upper = upper_tile + column;
        *lower = lower_tile;
        ++lower_tile;
        ++lower;
        ++upper;
        ++column;
    } while (column < UiSpriteGlyphBuffer::TileWidth);
}

void FrisbeeScoreboardCore::UpdateArrows()
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    if (scroll_y > 0) {
        UpdateIndexedResourceHandle(&up_arrow.resource);
        group = up_arrow.resource.GetGroupData();
        parameters = up_arrow.parameters;
        parameters.x = 232;
        parameters.y = 26;
        parameters.tile_offset = sprite_tiles.GetTileIndex();
        parameters.palette_offset = obj_palette_collection.GetIndex();
        parameters.priority = 1;
        parameters.mosaic = 1;
        QueueObjTileTransfer(GetHardwareDmaQueue(&this->state),
            group.tiles.GetData(), sprite_tiles.GetTileIndex(), 0, group.tiles.GetByteCount());
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&this->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
    }
    if (scroll_y < FRISBEE_SCOREBOARD_MAX_SCROLL) {
        UpdateIndexedResourceHandle(&down_arrow.resource);
        group = down_arrow.resource.GetGroupData();
        parameters = down_arrow.parameters;
        parameters.x = 232;
        parameters.y = 152;
        parameters.tile_offset = sprite_tiles.GetTileIndex() + 4;
        parameters.palette_offset = obj_palette_collection.GetIndex();
        parameters.priority = 1;
        parameters.mosaic = 1;
        QueueObjTileTransfer(GetHardwareDmaQueue(&this->state),
            group.tiles.GetData(), sprite_tiles.GetTileIndex(), 4, group.tiles.GetByteCount());
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&this->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
    }
}

FrisbeeScoreboardScene::FrisbeeScoreboardScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new FrisbeeScoreboardCore(image)), continuation(next)
{
}

FrisbeeScoreboardScene::~FrisbeeScoreboardScene()
{
}

SceneTransitionOwner FrisbeeScoreboardScene::Run()
{
    core->Run();
    return continuation;
}

#include FOMT_TEXT_INCLUDE(frisbee_scoreboard.cc)
