#include "constants/articles.h"
#include "constants/calendar.h"
#include "constants/field.h"
#include "constants/maps.h"
#include "farm_map_screen.hh"
#include "map_marker_insertion.hh"
#include <memory>
#include "calendar.hh"
#include "game_state.hh"
#include "hardware_blend.hh"
#include "hardware_dma.hh"
#include "farm_map_styles.h"
#include "compression.hh"
#include "allocation_failure.hh"
#include "utility/algorithm.hh"
#include "utility/container_algorithms.hh"
#include "hardware_display_state.hh"

#include "gbaio.h"

static inline volatile u16 * GetFarmMapTilemapEntry(u32 first_screen, u32 x, u32 y)
{
    u32 screen = (y >> 5) * 2 + (x >> 5) + first_screen;
    return &BG_VRAM_DATA->screen_rows[screen][y & 31][x & 31];
}

void FarmMapScreenCore::FadeIn()
{
    GetHardwareDisplayState(&this->state)->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendObject blend(GetHardwareDisplayState(&this->state));
    blend.blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&this->state)->Append(&blend);
    while (blend.IsLinked()) {
        RenderMarkers();
        UpdateHardwareFrame(this);
    }
}

void FarmMapScreenCore::FadeOut()
{
    GetHardwareDisplayState(&this->state)->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendObject blend(GetHardwareDisplayState(&this->state));
    blend.blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&this->state)->Append(&blend);
    while (blend.IsLinked()) {
        RenderMarkers();
        UpdateHardwareFrame(this);
    }
}

struct FarmMapTilemapAllocator {
    FarmMapTilemapAllocator() {}
    FarmMapTilemapAllocator(FarmMapTilemapAllocator const &) {}
    void Deallocate(u16 * storage) const { free(storage); }
};

struct FarmMapTilemapAllocation : FarmMapTilemapAllocator {
    explicit FarmMapTilemapAllocation(FarmMapTilemapAllocator const & value)
        : FarmMapTilemapAllocator(value), end(nullptr) {}
    u16 * end;
};

struct FarmMapTilemapStorage {
    FarmMapTilemapStorage(u32 count, FarmMapTilemapAllocator const & allocator)
        : first(nullptr), last(nullptr), allocation(allocator)
    {
        first = AllocateArrayStorage<u16>(count);
        last = first;
        allocation.end = count != 0 ? first + count : first;
    }
    ~FarmMapTilemapStorage()
    {
        if (first != nullptr)
            allocation.Deallocate(first);
    }
    u16 * first;
    u16 * last;
    FarmMapTilemapAllocation allocation;
};

struct FarmMapTilemapBuffer : FarmMapTilemapStorage {
    explicit inline FarmMapTilemapBuffer(u32 count);
    ~FarmMapTilemapBuffer() { destroy_ptrs(first, last); }
private:
    inline void Initialize(u32 count, u16 const & value = u16());
};

inline void FarmMapTilemapBuffer::Initialize(u32 count, u16 const & value)
{
    last = FillN(first, count, value);
}

inline FarmMapTilemapBuffer::FarmMapTilemapBuffer(u32 count)
    : FarmMapTilemapStorage(count, FarmMapTilemapAllocator())
{
    Initialize(count);
}

void FarmMapScreenCore::LoadTilemap(u32 screen_block, u8 const * compressed_tilemap)
{
    if (compressed_tilemap != nullptr) {
        FarmMapTilemapBuffer tilemap(64 * 44);
        Unpack(compressed_tilemap, tilemap.first);
        u16 const * source = tilemap.first;
        for (u32 y = 0; y < 44; ++y) {
            for (u32 x = 0; x < 64; ++x)
                *GetFarmMapTilemapEntry(screen_block, x, y) = *source++;
        }
    }
}

void FarmMapScreenCore::CopyTilemapRect(u32 screen_block, u32 x, u32 y,
    u32 width, u32 height, u16 const * tilemap)
{
    u32 max_x = x + width;
    u32 max_y = y + height;
    for (; y < max_y; ++y) {
        for (u32 column = x; column < max_x; ++column) {
            volatile u16 * destination = GetFarmMapTilemapEntry(screen_block, column, y);
            *destination = *tilemap++;
        }
    }
}

extern u8 const gFarmMapScreenDoghouseStylePalettes[3];
extern u8 const gFarmMapScreenMailboxStylePalettes[9];

extern "C" {
extern u16 const gFarmMapBackgroundPalette[];
extern u8 const gFarmMapBackgroundTilesLz[];
extern u8 const gFarmMapBg1TilemapLz[];
extern u8 const gFarmMapBg2TilemapLz[];
extern u8 const gFarmMapBg3TilemapLz[];
extern u16 const gFarmMapWinterBackgroundPalette[];
extern u8 const gFarmMapWinterBackgroundTilesLz[];
extern u8 const gFarmMapWinterBg1TilemapLz[];
extern u8 const gFarmMapWinterBg2TilemapLz[];
extern u8 const gFarmMapWinterBg3TilemapLz[];
}

// Separate the soil address from the row shared by the other tile writes.
// The halfword conversion contributes zero for the valid map coordinates.
static inline u32 KeepFarmMapSoilAddressSeparate(u32 coordinate)
{
    return static_cast<u32>(static_cast<u16>(coordinate)) >> 16;
}

static inline volatile u16 * GetFarmMapSoilTile(u32 first_screen, u32 x, u32 screen_row, u32 y, u32 row_bias)
{
    u32 screen = screen_row + (x >> 5) + first_screen;
    return &BG_VRAM_DATA->screen_rows[screen][(y + row_bias) & 31][x & 31];
}

void FarmMapScreenCore::LoadGraphics()
{
    u32 row;
    i32 winter;
    {
        i32 season = GetCalendarEffectiveSeason(save->clock.calendar);
        i32 winter_index = 0;
        if (season == SEASON_WINTER)
            winter_index = 1;
        winter = winter_index;
    }
    Unpack(winter ? gFarmMapWinterBackgroundTilesLz : gFarmMapBackgroundTilesLz, BG_VRAM_TILES[0]);
    CopyHardwareDma3(winter ? gFarmMapWinterBackgroundPalette : gFarmMapBackgroundPalette, BG_PLTT_BANKS, BG_PLTT_SIZE);
    LoadTilemap(FARM_MAP_SOIL_BLOCK, winter ? gFarmMapWinterBg3TilemapLz : gFarmMapBg3TilemapLz);
    LoadTilemap(FARM_MAP_CROP_BLOCK, winter ? gFarmMapWinterBg2TilemapLz : gFarmMapBg2TilemapLz);
    LoadTilemap(FARM_MAP_SCENERY_BLOCK, winter ? gFarmMapWinterBg1TilemapLz : gFarmMapBg1TilemapLz);

    for (row = 0; row < Farm::FIELD_HEIGHT; ++row)
    {
        u32 column = 0;
        FieldPlot const * plots = save->farm.field.plots;
        u32 map_y = row + FARM_MAP_PLOT_ORIGIN_Y;
        u32 soil_block_bias = KeepFarmMapSoilAddressSeparate(row);
        for (; column < Farm::FIELD_WIDTH; ++column)
        {
            u32 map_x = column + FARM_MAP_PLOT_ORIGIN_X;
            FieldPlot const & plot = plots[row * Farm::FIELD_WIDTH + column];
            switch (plot.GetSoilState())
            {
                case FIELD_SOIL_UNTILLED:
                    break;
                case FIELD_SOIL_TILLED:
                    *GetFarmMapSoilTile(FARM_MAP_SOIL_BLOCK, map_x, (map_y >> 5) * 2 + soil_block_bias,
                        map_y, KeepFarmMapSoilAddressSeparate(map_x)) = FARM_MAP_TILLED_ENTRY;
                    break;
                case FIELD_SOIL_WATERED:
                    *GetFarmMapTilemapEntry(FARM_MAP_SOIL_BLOCK, map_x, map_y) = FARM_MAP_WATERED_ENTRY;
                    break;
            }
            switch (plot.GetContentsStage())
            {
                case FIELD_STAGE_SEEDED ... FIELD_STAGE_OBJECT:
                {
                    u32 plot_type = plot.GetContentsType();
                    if (plot_type <= FARM_MAP_LAST_PLOT_TYPE)
                        *GetFarmMapTilemapEntry(FARM_MAP_CROP_BLOCK, map_x, map_y) =
                            gFarmMapScreenTileLookup[plot_type];
                }
            }
        }
    }

    {
        FarmMapScreenBuildingPreview const & preview = gFarmMapScreenFarmHousePreviews[save->farm.farm_house.GetUpgradeLevel()];
        CopyTilemapRect(FARM_MAP_CROP_BLOCK, preview.x, preview.y, preview.width, preview.height,
            preview.tilemaps[winter]);
    }
    {
        FarmMapScreenBuildingPreview const & preview = gFarmMapScreenCoopPreviews[save->farm.coop.GetUpgradeLevel()];
        CopyTilemapRect(FARM_MAP_CROP_BLOCK, preview.x, preview.y, preview.width, preview.height,
            preview.tilemaps[winter]);
    }
    {
        FarmMapScreenBuildingPreview const & preview = gFarmMapScreenBarnPreviews[save->farm.barn.GetUpgradeLevel()];
        CopyTilemapRect(FARM_MAP_CROP_BLOCK, preview.x, preview.y, preview.width, preview.height,
            preview.tilemaps[winter]);
    }

    i32 style = save->farm.farm_house.GetDoghouseStyle();
    {
        FarmMapDoghouseStyleTiles const * bank = winter
            ? &gFarmMapWinterDoghouseStyleTiles : &gFarmMapDoghouseStyleTiles;
        u8 const * tiles = bank->tiles;
        CopyHardwareDma3(tiles + bank->header.tiles_per_frame * style * TILE_SIZE_4BPP,
            BG_VRAM_TILES[FARM_MAP_DOGHOUSE_TILE], bank->header.tiles_per_frame * TILE_SIZE_4BPP);
    }
    SetTilemapPalette(FARM_MAP_SCENERY_BLOCK, 24, 3, 2, 2, gFarmMapScreenDoghouseStylePalettes[style]);
    style = save->farm.farm_house.GetMailboxStyle();
    {
        FarmMapMailboxStyleTiles const * bank = winter
            ? &gFarmMapWinterMailboxStyleTiles : &gFarmMapMailboxStyleTiles;
        u8 const * tiles = bank->tiles;
        CopyHardwareDma3(tiles + bank->header.tiles_per_frame * style * TILE_SIZE_4BPP,
            BG_VRAM_TILES[FARM_MAP_MAILBOX_TILE], bank->header.tiles_per_frame * TILE_SIZE_4BPP);
    }
    SetTilemapPalette(FARM_MAP_SCENERY_BLOCK, 17, 3, 1, 2,
        gFarmMapScreenMailboxStylePalettes[style + winter * 3]);

    FarmMapWindowStyleTiles const * bank = winter
        ? &gFarmMapWinterWindowStyleTiles : &gFarmMapWindowStyleTiles;
    i32 window_style = save->farm.farm_house.GetWindowStyle();
    u8 const * tiles = bank->tiles;
    CopyHardwareDma3(tiles + window_style * bank->header.tiles_per_frame * TILE_SIZE_4BPP,
        BG_VRAM_TILES[FARM_MAP_WINDOW_TILE], bank->header.tiles_per_frame * TILE_SIZE_4BPP);
}

void FarmMapScreenCore::ScrollAndDrawArrows(i32 dx, i32 dy)
{
    i32 y = scroll_y + dy;
    if (y < 0)
        y = 0;
    else if (y > 192 * 256)
        y = 192 * 256;
    i32 x = scroll_x + dx;
    if (x < 0)
        x = 0;
    else if (x > 272 * 256)
        x = 272 * 256;

    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    u16 vertical_offset = y / 256;
    u16 horizontal_offset = x / 256;
    display->SetVerticalOffset(3, vertical_offset);
    display->SetVerticalOffset(2, vertical_offset);
    display->SetVerticalOffset(1, vertical_offset);
    display->SetHorizontalOffset(3, horizontal_offset);
    display->SetHorizontalOffset(2, horizontal_offset);
    display->SetHorizontalOffset(1, horizontal_offset);
    UpdateIndexedResourceHandle(&up_arrow);
    UpdateIndexedResourceHandle(&down_arrow);
    UpdateIndexedResourceHandle(&right_arrow);
    UpdateIndexedResourceHandle(&left_arrow);
    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
    if (y > 0)
        DrawResourceSprite(&renderer, buffer, up_arrow.GetGroupData(), 116, 0);
    if (y < 192 * 256)
        DrawResourceSprite(&renderer, buffer, down_arrow.GetGroupData(), 116, 152);
    if (x < 272 * 256)
        DrawResourceSprite(&renderer, buffer, right_arrow.GetGroupData(), 232, 76);
    if (x > 0)
        DrawResourceSprite(&renderer, buffer, left_arrow.GetGroupData(), 0, 76);
    scroll_y = y;
    scroll_x = x;
}

// Copy the byte range directly so the end pointer needs no conversion to a word count.
static inline void * CopyIndoorMarkers(void const * first, void const * last, void * output)
{
    return copy_ptrs_inl(static_cast<u8 const *>(first), static_cast<u8 const *>(last),
        static_cast<u8 *>(output), __true_type());
}

template<bool first_row>
static inline void AppendIndoorMapMarker(FarmMapScreenIndoorMarkerRow & row, u32 const & resource_entry)
{
    // Load both ends in one scope to keep the building address across row growth.
    u32 * last;
    u32 * limit;
    do {
        last = row.last;
        limit = row.allocation.end;
    } while (0);

    u32 * slot = last;
    // The narrowed capacity has a zero high half. This keeps a distinct
    // first-row cursor for the capacity check and insertion.
    if (first_row)
        slot += static_cast<u16>(limit - last) >> 16;
    if (slot != limit) {
        std::construct(slot, resource_entry);
        row.last = (first_row ? slot : row.last) + 1;
        return;
    }

    // Save the old range before sizing the replacement for one more marker.
    u32 * old_end = last;
    u32 insert_count = 1;
    u32 old_size = old_end - row.first;
    u32 new_size = old_size + std::max(old_size, insert_count);
    u32 * replacement = AllocateArrayStorage<u32>(new_size);
    u32 * end = static_cast<u32 *>(CopyIndoorMarkers(row.first, old_end, replacement));
    end = FillN(end, insert_count, resource_entry);
    FreeMapMarkerStorage(row.first, limit - row.first);
    SetArrayStorage(row, replacement, end, replacement + new_size);
}

static inline void AddFarmMapIndoorMarker(FarmMapScreenIndoorMarkers & building, u32 resource_entry)
{
    switch (resource_entry) {
    case FARM_MAP_MARKER_PLAYER:
    case FARM_MAP_MARKER_DOG:
    case FARM_MAP_MARKER_BALL:
    case FARM_MAP_MARKER_SHIPPING_BASKET:
    case FARM_MAP_MARKER_HORSE:
    case FARM_MAP_MARKER_CHEF:
    case FARM_MAP_MARKER_NAPPY:
    case FARM_MAP_MARKER_TIMID:
    case FARM_MAP_MARKER_HOGGY:
    case FARM_MAP_MARKER_STAID:
    case FARM_MAP_MARKER_BOLD:
    case FARM_MAP_MARKER_AQUA:
        AppendIndoorMapMarker<true>(building.general, resource_entry);
        break;
    case FARM_MAP_MARKER_COW:
    case FARM_MAP_MARKER_SHEEP:
        AppendIndoorMapMarker<false>(building.livestock, resource_entry);
        break;
    case FARM_MAP_MARKER_CHICKEN:
    case FARM_MAP_MARKER_CHICK:
    case FARM_MAP_MARKER_EGG:
        AppendIndoorMapMarker<false>(building.poultry, resource_entry);
        break;
    }
}

void FarmMapScreenCore::AddLocationMarker(u32 map, i32 x, i32 y, u32 resource_entry)
{
    if (resource_entry >= marker_archive.GetEntryDescriptorCount())
        return;

    switch (map) {
    case MAP_FARM: {
        i32 marker_x = x / 2;
        i32 marker_y = y / 2;
        if (marker_x < 0)
            marker_x = 0;
        else if (static_cast<u32>(marker_x) > 512)
            marker_x = 512;
        if (marker_y < 0)
            marker_y = 0;
        else if (static_cast<u32>(marker_y) > 352)
            marker_y = 352;

        markers.PushBack<false>(MapMarker(marker_x, marker_y,
            IndexedResourceHandle(&marker_archive, resource_entry, ANIMATION_STEP_NORMAL)));
        break;
    }
    case MAP_FARMHOUSE:
        AddFarmMapIndoorMarker(indoor_markers[FARM_MAP_INDOOR_FARMHOUSE], resource_entry);
        break;
    case MAP_CHICKEN_COOP:
        AddFarmMapIndoorMarker(indoor_markers[FARM_MAP_INDOOR_CHICKEN_COOP], resource_entry);
        break;
    case MAP_BARN:
        AddFarmMapIndoorMarker(indoor_markers[FARM_MAP_INDOOR_BARN], resource_entry);
        break;
    case MAP_HORSE_STABLE:
        AddFarmMapIndoorMarker(indoor_markers[FARM_MAP_INDOOR_HORSE_STABLE], resource_entry);
        break;
    }
}

struct FarmMapMarkerStorage
{
    // Indoor rows reuse the same aligned storage for each marker and its resource.
    u8 entry[sizeof(MapMarker)] ALIGN(__alignof__(MapMarker));
    u8 handle[sizeof(IndexedResourceHandle)] ALIGN(__alignof__(IndexedResourceHandle));

    IndexedResourceHandle * Resource()
    {
        return reinterpret_cast<IndexedResourceHandle *>(handle);
    }

    MapMarker * Marker()
    {
        return reinterpret_cast<MapMarker *>(entry);
    }
};

static inline void ConstructIndoorMarker(FarmMapScreenCore & core, FarmMapMarkerStorage & storage,
    i32 x, i32 y, u32 const * current)
{
    // Initializing the entry index separately preserves the spill order across rows.
    u32 id = 0;
    id = *current;
    IndexedResourceProvider * archive = &core.marker_archive;
    i32 step = 256;
    new (storage.Resource()) IndexedResourceHandle(archive, id, step);
    new (storage.Marker()) MapMarker(x, y, *storage.Resource());
}

void FarmMapScreenCore::AddIndoorMarkers(u32 index)
{
    // Only nonempty rows advance y. All rows reuse the same marker and handle.
    FarmMapMarkerStorage storage;
    FarmMapScreenIndoorMarkerOrigin const & origin = gFarmMapScreenIndoorMarkerOrigins[index];
    i32 y = origin.y;

    FarmMapScreenIndoorMarkers const & rows = indoor_markers[index];
    FarmMapScreenIndoorMarkerRow const & first = rows.general;
    u32 const * current;
    u32 const * end;

    if (!first.Empty()) {
        i32 x = 0; // Retain the row cursor initialization for register allocation.
        x = origin.x;
        current = first.Begin();
        end = first.End();
        do {
            i32 horizontal_spacing = 4;
            ConstructIndoorMarker(*this, storage, x, y, current);
            markers.PushBack<true>(*storage.Marker());
            x += horizontal_spacing;
            ++current;
        } while (current != end);
        y += 12;
    }

    if (!rows.livestock.Empty()) {
        i32 x = 0; // Retain the row cursor initialization for register allocation.
        x = origin.x;
        current = rows.livestock.Begin();
        end = rows.livestock.End();
        do {
            i32 horizontal_spacing = 4;
            ConstructIndoorMarker(*this, storage, x, y, current);
            markers.PushBack<true>(*storage.Marker());
            x += horizontal_spacing;
            ++current;
        } while (current != end);
        y += 12;
    }

    if (!rows.poultry.Empty()) {
        i32 x = 0; // Retain the row cursor initialization for register allocation.
        x = origin.x;
        current = rows.poultry.Begin();
        end = rows.poultry.End();
        do {
            i32 horizontal_spacing = 4;
            ConstructIndoorMarker(*this, storage, x, y, current);
            markers.PushBack<true>(*storage.Marker());
            x += horizontal_spacing;
            ++current;
        } while (current != end);
        y += 12; // Keep the same cursor update on the last row for register allocation.
    }
}

void FarmMapScreenCore::SetTilemapPalette(u32 first_screen, u32 left, u32 row,
    u32 width, u32 height, u32 palette)
{
    // Keep the palette mask as a halfword object for the original agbcp codegen.
    u16 palette_field[1];
    *palette_field = 0xf000u;
    u32 row_mask = 31;
    u32 const right = left + width;
    u32 const bottom = height + row;
    if (row < bottom) {
        do {
            u32 palette_bits = static_cast<u16>(palette << 12) & *palette_field;
            u32 column = left;
            u32 const following_row = row + 1;
            if (column < right) {
                u32 const row_block = (row >> 5) * 2;
                row &= row_mask;
                uptr const row_address = BG_VRAM + row * 32 * sizeof(u16);
                u32 tile_flags = 0xfff;
                do {
                    u32 const screen = first_screen + (row_block + (column >> 5));
                    u16 * entry = reinterpret_cast<u16 *>(
                        screen * BG_SCREEN_SIZE + row_address
                        + (column & 31) * sizeof(u16));
                    u32 const entry_bits = *entry;
                    *entry = (entry_bits & tile_flags) | palette_bits;
                    ++column;
                } while (column < right);
            }
            row = following_row;
        } while (row < bottom);
    }
}

void FarmMapScreenCore::RenderMarkers()
{
    MapMarkers const & entries = markers;
    MapMarker * marker = entries.first;
    MapMarker * end = entries.last;
    for (; marker != end; ++marker) {
        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&this->state);
        DrawResourceSprite(&renderer, buffer, marker->resource.GetGroupData(),
            marker->x - scroll_x / 256, marker->y - scroll_y / 256);
    }
}

static inline void AddFarmMapLocation(FarmMapScreenCore * map, Location location, u32 entry)
{
    map->AddLocationMarker(location.GetMap(), location.GetX(), location.GetY(), entry);
}

inline FarmMapScreenCore::FarmMapScreenCore(GameStateSaveImage * image, SceneTransitionOwner next)
    : save(image), continuation(next), scroll_y(0), scroll_x(0),
      arrow_archive(&gUiNavigationArrowArchive),
      up_arrow(&arrow_archive, NAVIGATION_ARROW_UP, 0x100),
      down_arrow(&arrow_archive, NAVIGATION_ARROW_DOWN, 0x100),
      right_arrow(&arrow_archive, NAVIGATION_ARROW_RIGHT, 0x100),
      left_arrow(&arrow_archive, NAVIGATION_ARROW_LEFT, 0x100),
      marker_archive(&gFarmStatusMapIndexedResourceArchive),
      markers(MapMarkers::Allocator())
{
    u32 index = 0;
    IndexedResourceArchive * source = &arrow_archive;
    u32 count = source->group_descriptor_count;
    // Keep both archive addresses available across the two sprite loading loops.
    IndexedResourceArchive * arrows = source;
    IndexedResourceArchive * icons = &marker_archive;

    for (; index < count; ++index) {
        IndexedResourceGroupResult group = arrows->IndexedResourceArchive::GetGroupData(index);
        LoadResourceSprite(&renderer, &group);
    }

    index = 0;
    count = icons->group_descriptor_count;
    for (; index < count; ++index) {
        IndexedResourceGroupResult group = icons->IndexedResourceArchive::GetGroupData(index);
        LoadResourceSprite(&renderer, &group);
    }

    Farmer & player = save->farmer;
    AddFarmMapLocation(this, player.GetLocation(), FARM_MAP_MARKER_PLAYER);
    if (!save->event_state.frisbee_tournament_player_dog_entry_selected)
        AddFarmMapLocation(this, save->dog.GetLocation(), FARM_MAP_MARKER_DOG);

    Horse * horse = save->farm.GetHorse();
    if (horse != nullptr
        && !save->event_state.spring_horse_race_player_entry_selected
        && !save->event_state.fall_horse_race_player_entry_selected)
        AddFarmMapLocation(this, horse->GetLocation(), FARM_MAP_MARKER_HORSE);

    // Explicit skips keep the carried-item paths out of the location lookups.
    if (player.HasShippingBasket()) {
        HeldItem const & held = player.held_item;
        if (!IsHeldItemEmpty(&held) && held.GetKind() == HELD_ITEM_KIND_BASKET)
            goto basket_done;
        AddFarmMapLocation(this, save->shipping_basket.GetLocation(), FARM_MAP_MARKER_SHIPPING_BASKET);
    }

basket_done:
    if (player.HasDogBall()) {
        HeldItem const & held = player.held_item;
        if (!IsHeldItemEmpty(&held)
            && held.GetKind() == HELD_ITEM_KIND_ARTICLE
            && held.GetArticle().GetId() == ITEM_ARTICLE_BALL)
            goto ball_done;
        if (static_cast<i32>(player.rucksack.GetFirstSlotWithArticle(ITEM_ARTICLE_BALL)) >= 0)
            goto ball_done;
        Shelf * shelf = save->farm.farm_house.GetShelf();
        if (shelf == nullptr || static_cast<i32>(shelf->GetFirstSlotWith(ITEM_ARTICLE_BALL)) < 0)
            AddFarmMapLocation(this, save->ball_location, FARM_MAP_MARKER_BALL);
        else
            AddLocationMarker(MAP_FARMHOUSE, 0, 0, FARM_MAP_MARKER_BALL);
    }

ball_done:
    AddFarmMapLocation(this, save->npcs.staid.GetLocation(), FARM_MAP_MARKER_STAID);
    AddFarmMapLocation(this, save->npcs.nappy.GetLocation(), FARM_MAP_MARKER_NAPPY);
    AddFarmMapLocation(this, save->npcs.bold.GetLocation(), FARM_MAP_MARKER_BOLD);
    AddFarmMapLocation(this, save->npcs.chef.GetLocation(), FARM_MAP_MARKER_CHEF);
    AddFarmMapLocation(this, save->npcs.aqua.GetLocation(), FARM_MAP_MARKER_AQUA);
    AddFarmMapLocation(this, save->npcs.hoggy.GetLocation(), FARM_MAP_MARKER_HOGGY);
    AddFarmMapLocation(this, save->npcs.timid.GetLocation(), FARM_MAP_MARKER_TIMID);

    Barn const & barn = save->farm.barn;
    u32 const capacity = barn.GetCapacity();
    i32 const selected = barn.GetContestAnimalIndex();
    for (u32 index = 0; index < capacity; ++index) {
        if (selected >= 0 && index == static_cast<u32>(selected))
            continue;
        u32 entry = FARM_MAP_MARKER_COW;
        Animal const * animal = barn.GetCow(index);
        if (animal == nullptr) {
            entry = FARM_MAP_MARKER_SHEEP;
            animal = barn.GetSheep(index);
        }
        if (animal != nullptr)
            AddFarmMapLocation(this, animal->GetLocation(), entry);
    }

    Coop const & coop = save->farm.coop;
    u32 const coop_capacity = coop.GetCapacity();
    i32 const contest_chicken = coop.GetContestAnimalIndex();
    for (u32 index = 0; index < coop_capacity; ++index) {
        if (contest_chicken < 0 || index != static_cast<u32>(contest_chicken)) {
            Chicken const * chicken = coop.GetChicken(index);
            if (chicken != nullptr) {
                u32 entry = chicken->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_ADULT
                    ? FARM_MAP_MARKER_CHICKEN : FARM_MAP_MARKER_CHICK;
                AddFarmMapLocation(this, chicken->GetLocation(), entry);
            }
        }
        Coop::Egg const * egg = coop.GetEgg(index);
        if (egg != nullptr)
            AddFarmMapLocation(this, egg->location, FARM_MAP_MARKER_EGG);
    }

    AddFarmMapLocation(this, save->wild_dog.GetLocation(), FARM_MAP_MARKER_WILD_DOG);
    if (GetCalendarEffectiveSeason(save->clock.calendar) == SEASON_FALL) {
        FieldItemState const & items = save->field_items;
        for (u32 index = FIELD_ITEM_RECORD_FALL_APPLES_BEGIN;
            index < FIELD_ITEM_RECORD_FALL_APPLES_END; ++index) {
            if (items.IsAvailable(index, SEASON_FALL)) {
                FieldItemInstance item = items.GetRecord(index);
                AddLocationMarker(item.map, item.x + 8, item.y + 8, FARM_MAP_MARKER_APPLE);
            }
        }
    }
    if (save->farm.HasBeehiveHoney())
        AddLocationMarker(MAP_FARM, 0x88, 0x168, FARM_MAP_MARKER_HONEY);
    for (u32 building = 0; building < ARRAY_COUNT(indoor_markers); ++building)
        AddIndoorMarkers(building);
}

FarmMapScreenScene::FarmMapScreenScene(GameStateSaveImage * image, SceneTransitionOwner next)
    : core(new FarmMapScreenCore(image, next))
{
}

FarmMapScreenScene::~FarmMapScreenScene()
{
    delete core;
}

static inline SceneTransitionOwner RunFarmMapSession(FarmMapScreenCore * map)
{
    HardwareDisplayState * display = GetHardwareDisplayState(&map->state);
    display->SetDisplayFlags(DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON
        | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    display->SetBackgroundFlags(3, BGCNT_SIZE(3) | BGCNT_SCREENBASE(FARM_MAP_SOIL_BLOCK) | BGCNT_MOSAIC);
    display->SetBackgroundFlags(2, BGCNT_SIZE(3) | BGCNT_SCREENBASE(FARM_MAP_CROP_BLOCK) | BGCNT_MOSAIC);
    display->SetBackgroundFlags(1, BGCNT_SIZE(3) | BGCNT_SCREENBASE(FARM_MAP_SCENERY_BLOCK) | BGCNT_MOSAIC);
    map->LoadGraphics();
    map->FadeIn();

    while (true) {
        UpdateHardwareInput(&map->state);
        if (static_cast<u8>(GetHardwarePressedKeys(&map->state)) & B_BUTTON)
            break;

        HardwareKeySnapshot held;
        u32 bits = GetHardwareHeldKeys(&map->state);
        held.value = bits;
        i32 dx = 0;
        i32 dy = 0;
        u32 diagonal = 0;
        u32 down = bits << 24;
        u32 up = bits << 25;
        if ((down >> 31) != (up >> 31)) {
            u32 left = bits << 26;
            u32 right = bits << 27;
            diagonal = (left >> 31) ^ (right >> 31);
        }
        i32 speed = diagonal ? 724 : 1024;
        u8 const * buttons = held.bytes;
        u8 const & shoulder = buttons[1];
        if (shoulder & (R_BUTTON >> 8))
            speed *= 2;
        if (shoulder & (L_BUTTON >> 8))
            speed /= 2;
        if (buttons[0] & DPAD_DOWN)
            dy = speed;
        if (buttons[0] & DPAD_UP)
            dy -= speed;
        if (buttons[0] & DPAD_LEFT)
            dx = -speed;
        if (buttons[0] & DPAD_RIGHT)
            dx += speed;
        map->ScrollAndDrawArrows(dx, dy);

        MapMarkers const & markers = map->markers;
        MapMarker * first = markers.first;
        MapMarker * last = markers.last;
        for (; first != last; ++first)
            UpdateIndexedResourceHandle(&first->resource);
        if (!held.buttons.a)
            map->RenderMarkers();
        UpdateHardwareFrame(map);
    }

    map->FadeOut();
    return map->continuation;
}

SceneTransitionOwner FarmMapScreenScene::Run()
{
    return RunFarmMapSession(core);
}

FarmMapScreenIndoorMarkerOrigin const gFarmMapScreenIndoorMarkerOrigins[] = {
#include "generated/maps/farm_markers.inc"
};

u16 const gFarmMapScreenTileLookup[] = {
    0xF1E0, 0xF1E1, 0xE1E2, 0xC1E3, 0xE1E4, 0xC200, 0xF201,
    0xD204, 0xC202, 0xF203, 0xE220, 0xD223, 0xD221, 0xE224,
    0xE222, 0xF1E5, 0xE205, 0xC225, 0xC226, 0xF1E6, 0xB188,
    0xB185, 0xA180, 0xA184, 0xA181, 0xA182, 0xA183, 0xA1A4,
    0xA1A5, 0xA1C4, 0xA1C5, 0xA1A0, 0xA1A1, 0xA1C0, 0xA1C1,
    0xA1A2, 0xA1A3, 0xA1C2, 0xA1C3, 0x0000,
};

#include "generated/maps/farm_buildings.inc"

u8 const gFarmMapScreenDoghouseStylePalettes[] ALIGN(1) = {
    0x05, 0x06, 0x05,
};

u8 const gFarmMapScreenMailboxStylePalettes[] ALIGN(1) = {
    0x05, 0x06, 0x08,
    0x05, 0x01, 0x01,
    0x00, 0x00, 0x00,
};
