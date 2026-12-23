#include "constants/animations.h"
#include "constants/articles.h"
#include "constants/fishing.h"
#include "constants/food.h"
#include "constants/products.h"
#include "constants/tools.h"
#include "farm_degree.hh"
#include "farm_status_graphics.h"
#include "records_screen.hh"
#include "scroll_menu_rows.hh"
#include "config.h"
#include "game_state.hh"
#include "scroll_state.hh"
#include "font_draw.hh"
#include "font_decimal.hh"
#include "decimal_text.hh"
#include "item.hh"

#include <new>

EC void AppendRecordsScreenSpriteRow(RecordsScreenPage * page, i32 x, i32 y,
    u8 const * tiles, u16 const * palette);

inline void RecordsScreenPageList::Push(RecordsScreenPageEntry const & entry)
{
    if (count < CAPACITY) {
        new (End()) RecordsScreenPageEntry(entry);
        ++count;
    }
}

RecordsScreenCore::RecordsScreenCore(GameStateSaveImage * image)
    : ScrollMenu(0), save(image), pages()
{
    RecordsScreenPageEntry entry;
    entry.Clear();
    entry.page = PAGE_FARM_DEGREE;
    pages.Push(entry);
    entry.page = PAGE_SHIPPING;
    pages.Push(entry);
    entry.page = PAGE_FISHING;
    pages.Push(entry);
    entry.page = PAGE_OTHER;
    pages.Push(entry);
    selected_page = 0;
    SelectPage(pages[0].page);
}

RecordsScreenPage::RecordsScreenPage(ScrollMenu * menu, GameStateSaveImage * image,
    u32 rows, char const * title)
    : ScrollMenuPage(menu, image, rows, title)
{
}

RecordsScreenPage::~RecordsScreenPage()
{
}

u32 RecordsScreenPage::Draw()
{
    u32 index = 0;
    while (text_rows[index].y >= 0 && text_rows[index].y + 48 < scroll_position + 24) {
        text_rows[index].rendered = false;
        ++index;
    }
    for (; text_rows[index].y >= 0; ++index) {
        if (text_rows[index].y <= scroll_position + 160) {
            if (!text_rows[index].rendered) {
                u32 buffer = text_rows[index].buffer_index;
                text_buffers[buffer].Clear();
                text_buffers[buffer].DrawString(0, 0, text_rows[index].text);
                text_rows[index].rendered = true;
            }
        } else {
            text_rows[index].rendered = false;
        }
    }
    ScrollMenuPage::Draw();
    return 1;
}

// Keep the row counters ahead of the cached object addresses in agbcp's spill order.
template<int N>
static inline void KeepDegreeTemporaries()
{
    KeepDegreeTemporaries<N / 2>();
    KeepDegreeTemporaries<N - N / 2>();
}

template<>
inline void KeepDegreeTemporaries<1>()
{
    i32 slot;
}

FarmDegreeRecordsPage::FarmDegreeRecordsPage(ScrollMenu * menu, GameStateSaveImage * image)
    : RecordsScreenPage(menu, image, 37, gText_Records_FarmDegree)
{
    degree_suffix.DrawLabel(gText_Records_DegreeSuffix);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), degree_suffix.TileData(),
        BG_VRAM_TILES[LABEL_TILE], degree_suffix.TileBytes());

    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    ScrollState * state = scroll.Get();
    SmartPtr<FarmDegree> degree(new FarmDegree(save_image));
    KeepDegreeTemporaries<640>();
    i32 y = 4;
    u32 text_index = 0;
    u32 total = 0;
    for (i32 i = 0; i <= FARM_DEGREE_TOTAL; ++i) {
        i32 const category = i;
        ScrollMenuSpriteRow sprite;
        sprite.y = y * 8;
        sprite.x = 16;

        u16 icon;
        switch (i) {
        case FARM_DEGREE_SHIPMENT: {
            icon = Product(PRODUCT_TURNIP).GetIconId();
            IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, icon);
            sprite.tiles = group.tiles.GetData()->bytes;
            sprite.palette = group.palettes.GetData()->colors;
            sprites.PushBack(sprite);
            break;
        }
        case FARM_DEGREE_FISHING: {
            icon = Product(PRODUCT_LARGE_FISH).GetIconId();
            IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, icon);
            sprite.tiles = group.tiles.GetData()->bytes;
            sprite.palette = group.palettes.GetData()->colors;
            sprites.PushBack(sprite);
            break;
        }
        case FARM_DEGREE_ANIMALS: {
            sprite.tiles = gAdultCowIconTiles;
            sprite.palette = gAdultCowIconPalette;
            sprites.PushBack(sprite);
            break;
        }
        case FARM_DEGREE_PEOPLE: {
            sprite.tiles = gFarmStatusHarvestGoddessPortraitTiles;
            sprite.palette = gFarmStatusHarvestGoddessPortraitPalette;
            sprites.PushBack(sprite);
            break;
        }
        case FARM_DEGREE_COOKING: {
            icon = Food(ITEM_FOOD_CURRY_RICE).GetIconId();
            IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, icon);
            sprite.tiles = group.tiles.GetData()->bytes;
            sprite.palette = group.palettes.GetData()->colors;
            sprites.PushBack(sprite);
            break;
        }
        case FARM_DEGREE_BUILDING: {
            icon = Article(ITEM_ARTICLE_LUMBER).GetIconId();
            IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, icon);
            sprite.tiles = group.tiles.GetData()->bytes;
            sprite.palette = group.palettes.GetData()->colors;
            sprites.PushBack(sprite);
            break;
        }
        case FARM_DEGREE_TOOLS: {
            icon = Tool(ITEM_TOOL_SICKLE_IRON).GetIconId();
            IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, icon);
            sprite.tiles = group.tiles.GetData()->bytes;
            sprite.palette = group.palettes.GetData()->colors;
            sprites.PushBack(sprite);
            break;
        }
        case FARM_DEGREE_LETTERS: {
            icon = Article(ITEM_ARTICLE_INVITATION).GetIconId();
            IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, icon);
            sprite.tiles = group.tiles.GetData()->bytes;
            sprite.palette = group.palettes.GetData()->colors;
            sprites.PushBack(sprite);
            break;
        }
        case FARM_DEGREE_EVENTS: {
            sprite.tiles = gFarmStatusRedRingIconTiles;
            sprite.palette = gFarmStatusRedRingIconPalette;
            sprites.PushBack(sprite);
            break;
        }
        case FARM_DEGREE_HEROINE: {
            sprite.tiles = gFarmStatusFarmerPortraitTiles;
            sprite.palette = gFarmStatusFarmerPortraitPalette;
            sprites.PushBack(sprite);
            break;
        }
        }

        RecordsScreenTextRow row;
        row.y = y * 8;
        row.text = GetFarmDegreeLabel(degree.Get(), category);
        u32 const buffer_index = text_index & 7;
        row.buffer_index = buffer_index;
        text_rows[text_index] = row;

        ScrollMenuTransferRow transfer;
        transfer.y = y * 8;
        transfer.source = text_buffers[buffer_index].TileData();
        u32 const tile = TEXT_TILE + buffer_index * RecordsScreenTextTileBuffer::TileCount;
        Fill2DGfxTilemapRect(&state->rows[y][4],
            tile, RecordsScreenTextTileBuffer::TileWidth, 2, 0, 32);
        transfer.destination = BG_VRAM_TILES[tile];
        transfer.size = text_buffers[buffer_index].TileBytes();
        transfers.PushBack(transfer);

        if (category != FARM_DEGREE_TOTAL) {
            u32 const score = GetFarmDegreeScore(degree.Get(), category);
            DrawMenuDecimal(score, &state->rows[y][23], NUMBER_TILE, 0, 32);
            total += score;
        } else {
            DrawMenuDecimal(total, &state->rows[y][23], NUMBER_TILE, 0, 32);
        }
        Fill2DGfxTilemapRect(&state->rows[y][24], LABEL_TILE, degree_suffix.TileWidth, 2, 0, 32);
        y += 3;
        ++text_index;
    }

    SetScrollBottomLimit(scroll.Get(), static_cast<i16>(y * 8));
}

u32 FarmDegreeRecordsPage::Draw()
{
    RecordsScreenPage::Draw();
    return 1;
}

ShippingRecordsPage::ShippingRecordsPage(ScrollMenu * menu, GameStateSaveImage * image)
    : RecordsScreenPage(menu, image, 416, gText_Records_NumberShipped)
{
    shipped_count_suffix.DrawLabel(gText_Records_ShippedCountSuffix);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), shipped_count_suffix.TileData(),
        BG_VRAM_TILES[LABEL_TILE], shipped_count_suffix.TileBytes());

    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    ScrollState * state = scroll.Get();
    i32 y = 4;
    u32 text_index = 0;
    for (i32 i = 0; i < NUM_PRODUCTS; ++i) {
        // Keep the product ID live across the icon lookup and row insertion.
        i32 const product_id = i;
        if (!save_image->farm.shipping_bin.IsDisplayEnabled(product_id))
            continue;

        ScrollMenuSpriteRow sprite;
        sprite.y = y * 8;
        sprite.x = 8;
        u16 const icon = Product(i).GetIconId();
        IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, icon);
        sprite.tiles = group.tiles.GetData()->bytes;
        sprite.palette = group.palettes.GetData()->colors;
        sprites.PushBack(sprite);

        RecordsScreenTextRow row;
        row.y = y * 8;
        row.text = Product(product_id).GetName();
        u32 const buffer_index = text_index & 7;
        row.buffer_index = buffer_index;
        text_rows[text_index] = row;

        ScrollMenuTransferRow transfer;
        transfer.y = y * 8;
        transfer.source = text_buffers[buffer_index].TileData();
        u32 const tile = TEXT_TILE + buffer_index * RecordsScreenTextTileBuffer::TileCount;
        Fill2DGfxTilemapRect(&state->rows[y][4],
            tile, RecordsScreenTextTileBuffer::TileWidth, 2, 0, 32);
        transfer.destination = BG_VRAM_TILES[tile];
        transfer.size = text_buffers[buffer_index].TileBytes();
        transfers.PushBack(transfer);

        u32 shipped = 0;
        if (save_image->farm.shipping_bin.IsDisplayEnabled(product_id))
            shipped = save_image->farm.shipping_bin.GetAmountShipped(product_id);
        DrawMenuDecimal(shipped, &state->rows[y + 2][25], NUMBER_TILE, 0, 32);
        Fill2DGfxTilemapRect(&state->rows[y + 2][26],
            LABEL_TILE, shipped_count_suffix.TileWidth, 2, 0, 32);
        y += 4;
        ++text_index;
    }

    SetScrollBottomLimit(scroll.Get(), static_cast<i16>(y * 8));
}

u32 ShippingRecordsPage::Draw()
{
    RecordsScreenPage::Draw();
    return 1;
}

FishingRecordsPage::FishingRecordsPage(ScrollMenu * menu, GameStateSaveImage * image)
    : RecordsScreenPage(menu, image, 417, gText_Records_Fishing)
{
    name_heading.DrawLabel(gText_Records_Name);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), name_heading.TileData(),
        BG_VRAM_TILES[LABEL_TILE], name_heading.TileBytes());

    maximum_size_heading.DrawLabel(gText_Records_MaximumSize);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), maximum_size_heading.TileData(),
        BG_VRAM_TILES[MAXIMUM_SIZE_TILE], maximum_size_heading.TileBytes());

    results_heading.DrawLabel(gText_Records_Results);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), results_heading.TileData(),
        BG_VRAM_TILES[RESULTS_TILE], results_heading.TileBytes());

    fish_unit.DrawLabel(gText_Records_FishUnit);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), fish_unit.TileData(),
        BG_VRAM_TILES[FISH_UNIT_TILE], fish_unit.TileBytes());

    meter_unit.DrawLabel(gText_Records_MeterUnit);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), meter_unit.TileData(),
        BG_VRAM_TILES[METER_UNIT_TILE], meter_unit.TileBytes());

    centimeter_unit.DrawLabel(gText_Records_CentimeterUnit);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), centimeter_unit.TileData(),
        BG_VRAM_TILES[CENTIMETER_UNIT_TILE], centimeter_unit.TileBytes());

    count_suffix.DrawLabel(gText_Records_ShippedCountSuffix);
    InsertHardwareDmaTransfer(GetHardwareDmaQueue(&this->menu->state), count_suffix.TileData(),
        BG_VRAM_TILES[COUNT_SUFFIX_TILE], count_suffix.TileBytes());

    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    i32 y = 4;
    u32 text_index = 0;
    for (i32 i = 0; i < FISHING_RECORD_COUNT; ++i) {
        ScrollState * state = scroll.Get();
        // Keep the record ID live across the sprite and text queue updates.
        i32 const fish = i;
        if (save_image->fishing_records.GetCatchCount(fish) == 0)
            continue;

        if (i >= FISHING_RECORD_JAPANESE_HUCHEN) {
            ScrollMenuSpriteRow sprite;
            sprite.y = y * 8;
            sprite.x = 16;
            u16 const icon = save_image->fishing_records.GetKingFishIconId(fish);
            IndexedResourceGroupResult group = ResolveIndexedResourceGroup(&archive, icon);
            sprite.tiles = group.tiles.GetData()->bytes;
            sprite.palette = group.palettes.GetData()->colors;
            AppendReportRow(&sprites, sprite);
        } else {
            Fill2DGfxTilemapRect(&state->rows[y][2], LABEL_TILE, name_heading.TileWidth, 2, 0, 32);
        }

        RecordsScreenTextRow label;
        label.y = y * 8;
#ifdef UNIFY_REGIONS
        FixedStr<NAME_COLUMN_WIDTH> const name(save_image->fishing_records.GetName(fish));
        for (u32 column = strlen(name); column < NAME_COLUMN_WIDTH; ++column)
            label.text += gText_Records_Separator;
#else
        FixedStr<20> const name(save_image->fishing_records.GetName(fish));
        // A separate pointer lets agbcp address the name directly in the padding loop.
        char const * text = name;
        for (u32 pad = 0; pad < NAME_COLUMN_WIDTH - strlen(text); ++pad)
            label.text += gText_Records_Separator;
#endif
        label.text += name;
        u32 const buffer_index = text_index & 7;
        label.buffer_index = buffer_index;
        text_rows[text_index] = label;

        ScrollMenuTransferRow transfer;
        transfer.y = y * 8;
        transfer.source = text_buffers[buffer_index].TileData();
        u32 const tile = TEXT_TILE + buffer_index * RecordsScreenTextTileBuffer::TileCount;
        Fill2DGfxTilemapRect(&state->rows[y][11],
            tile, RecordsScreenTextTileBuffer::TileWidth, 2, 0, 32);
        transfer.destination = BG_VRAM_TILES[tile];
        transfer.size = text_buffers[buffer_index].TileBytes();
        AppendReportRow(&transfers, transfer);

        i32 const middle = y + 2;
        Fill2DGfxTilemapRect(&state->rows[middle][2],
            MAXIMUM_SIZE_TILE, maximum_size_heading.TileWidth, 2, 0, 32);
        u32 length = save_image->fishing_records.GetMaximumSize(fish);
        if (length != 0) {
            i32 column = 24;
            u32 const centimeters = length % 100;
            if (centimeters != 0) {
                DrawMenuDecimal(centimeters, &state->rows[middle][column - 1], NUMBER_TILE, 0, 32);
                Fill2DGfxTilemapRect(&state->rows[middle][column],
                    CENTIMETER_UNIT_TILE, centimeter_unit.TileWidth, 2, 0, 32);
                column = 18;
            }
            u32 const meters = length / 100;
            if (meters != 0) {
                DrawMenuDecimal(meters, &state->rows[middle][column - 1], NUMBER_TILE, 0, 32);
                Fill2DGfxTilemapRect(&state->rows[middle][column],
                    METER_UNIT_TILE, meter_unit.TileWidth, 2, 0, 32);
            }
        }

        i32 const bottom = y + 4;
        Fill2DGfxTilemapRect(&state->rows[bottom][2],
            RESULTS_TILE, results_heading.TileWidth, 2, 0, 32);
        u32 const count = save_image->fishing_records.GetCatchCount(fish);
        DrawMenuDecimal(count, &state->rows[bottom][FISH_UNIT_COLUMN - 1], NUMBER_TILE, 0, 32);
        if (i < FISHING_RECORD_ROCK_TROUT)
            Fill2DGfxTilemapRect(&state->rows[bottom][26],
                COUNT_SUFFIX_TILE, count_suffix.TileWidth, 2, 0, 32);
        else
            Fill2DGfxTilemapRect(&state->rows[bottom][FISH_UNIT_COLUMN],
                FISH_UNIT_TILE, fish_unit.TileWidth, 2, 0, 32);

        y += 7;
        ++text_index;
    }

    SetScrollBottomLimit(scroll.Get(), static_cast<i16>(y * 8));
}

u32 FishingRecordsPage::Draw()
{
    RecordsScreenPage::Draw();
    return 1;
}

static inline void AddMoleIcon(RecordsScreenPage * page, i32 y, IndexedResourceGroupResult const & mole)
{
    AppendRecordsScreenSpriteRow(page, 16, y,
        mole.tiles.GetData()->bytes, mole.palettes.GetData()->colors);
}

static inline void AppendBestSprite(RecordsScreenPage * page, i32 y, u32 index)
{
    RecordsScreenTaskResourcePair const & pair = gRecordsScreenMinigameTaskResources[index];
    AppendRecordsScreenSpriteRow(page, 16, y, pair.tiles, pair.palette);
}

OtherRecordsPage::OtherRecordsPage(ScrollMenu * menu, GameStateSaveImage * image)
    : RecordsScreenPage(menu, image, 120, gText_Records_Other)
{
    ScrollState * state = scroll.Get();
    i32 row = 4;
    DmaTransferDescriptor transfer;

    mini_game_heading.DrawLabel(gText_Records_MiniGameRecords);
    QUEUE_RECORD_LABEL(this->menu, transfer, mini_game_heading, TEXT_TILE);

    harvest_label.DrawLabel(gText_Records_Harvest);
    QUEUE_RECORD_LABEL(this->menu, transfer, harvest_label, HARVEST_TILE);

    animal_care_label.DrawLabel(gText_Records_AnimalHusbandry);
    QUEUE_RECORD_LABEL(this->menu, transfer, animal_care_label, ANIMAL_CARE_TILE);

    watering_label.DrawLabel(gText_Records_Watering);
    QUEUE_RECORD_LABEL(this->menu, transfer, watering_label, WATERING_TILE);

    frisbee_label.DrawLabel(gText_Records_Frisbee);
    QUEUE_RECORD_LABEL(this->menu, transfer, frisbee_label, FRISBEE_TILE);

#if defined(UNIFY_REGIONS) || defined(LANGUAGE_JP)
    count_suffix.DrawLabel(gText_Records_MiniGameSuffix);
#elif defined(LANGUAGE_US)
    count_suffix.DrawLabel(gText_Records_ShippedCountSuffix);
#endif
    QUEUE_RECORD_LABEL(this->menu, transfer, count_suffix, COUNT_SUFFIX_TILE);

    meter_unit.DrawLabel(gText_Records_MeterUnit);
    QUEUE_RECORD_LABEL(this->menu, transfer, meter_unit, METER_UNIT_TILE);

    centimeter_unit.DrawLabel(gText_Records_CentimeterUnit);
    QUEUE_RECORD_LABEL(this->menu, transfer, centimeter_unit, CENTIMETER_UNIT_TILE);

    seconds_unit.DrawLabel(gText_Records_SecondsUnit);
    QUEUE_RECORD_LABEL(this->menu, transfer, seconds_unit, SECONDS_UNIT_TILE);

    IndexedResourceArchive actors(&gActorIndexedResourceArchive);
    IndexedResourceArchive common(&gCommonIndexedResourceArchive);

    Fill2DGfxTilemapRect(&state->rows[row][2], TEXT_TILE, mini_game_heading.TileWidth, 2, 0, 32);
    row += 2;

    AppendBestSprite(this, row * 8, GetBestMinigameSprite(HarvestSprite::TASK_HARVEST));
    Fill2DGfxTilemapRect(&state->rows[row][4], HARVEST_TILE, harvest_label.TileWidth, 2, 0, 32);
    DrawMenuDecimal(save_image->GetHarvestingMinigameRecord(),
        &state->rows[row][25], NUMBER_TILE, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], COUNT_SUFFIX_TILE, count_suffix.TileWidth, 2, 0, 32);
    row += 2;

    AppendBestSprite(this, row * 8, GetBestMinigameSprite(HarvestSprite::TASK_ANIMALS));
    Fill2DGfxTilemapRect(&state->rows[row][4], ANIMAL_CARE_TILE, animal_care_label.TileWidth, 2, 0, 32);
    DrawMenuDecimal(save_image->GetAnimalCareMinigameRecord(),
        &state->rows[row][25], NUMBER_TILE, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], COUNT_SUFFIX_TILE, count_suffix.TileWidth, 2, 0, 32);
    row += 2;

    AppendBestSprite(this, row * 8, GetBestMinigameSprite(HarvestSprite::TASK_WATER));
    Fill2DGfxTilemapRect(&state->rows[row][4], WATERING_TILE, watering_label.TileWidth, 2, 0, 32);
    DrawMenuDecimal(save_image->GetWateringMinigameRecord(),
        &state->rows[row][25], NUMBER_TILE, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], COUNT_SUFFIX_TILE, count_suffix.TileWidth, 2, 0, 32);
    row += 2;

    AppendRecordsScreenSpriteRow(this, 16, row * 8,
        gAnimalFestivalIcon09Tiles, gAnimalFestivalIcon09Palette);
    Fill2DGfxTilemapRect(&state->rows[row][4], FRISBEE_TILE, frisbee_label.TileWidth, 2, 0, 32);
    // The page draws the full distance first, then overlays the split units.
    u32 distance = save_image->dog.frisbee_record * 10;
    Fill2DGfxTilemapRect(&state->rows[row][25],
        CENTIMETER_UNIT_TILE, centimeter_unit.TileWidth, 2, 0, 32);
    DrawMenuDecimal(distance, &state->rows[row][24], NUMBER_TILE, 0, 32);
    i32 column = 25;
    u32 const centimeters = distance % 100;
    if (centimeters != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][25],
            CENTIMETER_UNIT_TILE, centimeter_unit.TileWidth, 2, 0, 32);
        DrawMenuDecimal(centimeters, &state->rows[row][24], NUMBER_TILE, 0, 32);
        column = 19;
    }
    u32 const meters = distance / 100;
    if (meters != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][column], METER_UNIT_TILE, meter_unit.TileWidth, 2, 0, 32);
        DrawMenuDecimal(meters, &state->rows[row][column - 1], NUMBER_TILE, 0, 32);
    }
    row += 3;

    income_expenses_heading.DrawLabel(gText_Records_IncomeExpenses);
    QUEUE_RECORD_LABEL(this->menu, transfer, income_expenses_heading, INCOME_EXPENSES_TILE);

    highest_amount_label.DrawLabel(gText_Records_HighestAmount);
    QUEUE_RECORD_LABEL(this->menu, transfer, highest_amount_label, HIGHEST_AMOUNT_TILE);

    income_label.DrawLabel(gText_Records_Earned);
    QUEUE_RECORD_LABEL(this->menu, transfer, income_label, INCOME_TILE);

    expense_label.DrawLabel(gText_Records_Used);
    QUEUE_RECORD_LABEL(this->menu, transfer, expense_label, EXPENSE_TILE);

    gold_unit.DrawLabel(gText_Records_GoldUnit);
    QUEUE_RECORD_LABEL(this->menu, transfer, gold_unit, GOLD_UNIT_TILE);

    Fill2DGfxTilemapRect(&state->rows[row][2],
        INCOME_EXPENSES_TILE, income_expenses_heading.TileWidth, 2, 0, 32);
    row += 2;

    DrawMenuDecimal(1, &state->rows[row][3], NUMBER_TILE, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][4], DAY_UNIT_TILE, day_unit.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][DAILY_LABEL_COLUMN],
        INCOME_TILE, income_label.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][DAILY_AMOUNT_COLUMN],
        HIGHEST_AMOUNT_TILE, highest_amount_label.TileWidth, 2, 0, 32);
    row += 2;
    // Bind the four record amounts by reference to preserve the label buffer spill order.
    u32 const & daily_income = GetMoneyAccountMaximumDailyIncome(&save_image->money_account);
    DrawMenuDecimal(daily_income,
        &state->rows[row][25], NUMBER_TILE, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], GOLD_UNIT_TILE, gold_unit.TileWidth, 2, 0, 32);
    row += 2;

    DrawMenuDecimal(1, &state->rows[row][3], NUMBER_TILE, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][4], DAY_UNIT_TILE, day_unit.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][DAILY_LABEL_COLUMN],
        EXPENSE_TILE, expense_label.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][DAILY_AMOUNT_COLUMN],
        HIGHEST_AMOUNT_TILE, highest_amount_label.TileWidth, 2, 0, 32);
    row += 2;
    u32 const & daily_expense = GetMoneyAccountMaximumDailyExpense(&save_image->money_account);
    DrawMenuDecimal(daily_expense,
        &state->rows[row][25], NUMBER_TILE, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], GOLD_UNIT_TILE, gold_unit.TileWidth, 2, 0, 32);
    row += 2;

    DrawMenuDecimal(1, &state->rows[row][3], NUMBER_TILE, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][4], MONTH_UNIT_TILE, month_unit.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][SEASONAL_LABEL_COLUMN],
        INCOME_TILE, income_label.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][SEASONAL_AMOUNT_COLUMN],
        HIGHEST_AMOUNT_TILE, highest_amount_label.TileWidth, 2, 0, 32);
    row += 2;
    u32 const & seasonal_income = GetMoneyAccountMaximumSeasonalIncome(&save_image->money_account);
    DrawMenuDecimal(seasonal_income,
        &state->rows[row][25], NUMBER_TILE, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], GOLD_UNIT_TILE, gold_unit.TileWidth, 2, 0, 32);
    row += 2;

    DrawMenuDecimal(1, &state->rows[row][3], NUMBER_TILE, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][4], MONTH_UNIT_TILE, month_unit.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][SEASONAL_LABEL_COLUMN],
        EXPENSE_TILE, expense_label.TileWidth, 2, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][SEASONAL_AMOUNT_COLUMN],
        HIGHEST_AMOUNT_TILE, highest_amount_label.TileWidth, 2, 0, 32);
    row += 2;
    u32 const & seasonal_expense = GetMoneyAccountMaximumSeasonalExpense(&save_image->money_account);
    DrawMenuDecimal(seasonal_expense,
        &state->rows[row][25], NUMBER_TILE, 0, 32);
    Fill2DGfxTilemapRect(&state->rows[row][26], GOLD_UNIT_TILE, gold_unit.TileWidth, 2, 0, 32);
    row += 3;

    longest_lived_animal_heading.DrawLabel(gText_Records_LongestLivingAnimal);
    QUEUE_RECORD_LABEL(this->menu, transfer, longest_lived_animal_heading, LONGEST_LIVED_ANIMAL_TILE);

    chicken_label.DrawLabel(gText_Records_Chicken);
    QUEUE_RECORD_LABEL(this->menu, transfer, chicken_label, CHICKEN_TILE);

    cow_label.DrawLabel(gText_Records_Cow);
    QUEUE_RECORD_LABEL(this->menu, transfer, cow_label, COW_TILE);

    sheep_label.DrawLabel(gText_Records_Sheep);
    QUEUE_RECORD_LABEL(this->menu, transfer, sheep_label, SHEEP_TILE);

    year_unit.DrawLabel(gText_Records_YearsUnit);
    QUEUE_RECORD_LABEL(this->menu, transfer, year_unit, YEAR_UNIT_TILE);

    month_unit.DrawLabel(gText_Records_MonthsUnit);
    QUEUE_RECORD_LABEL(this->menu, transfer, month_unit, MONTH_UNIT_TILE);

    day_unit.DrawLabel(gText_Records_DaysUnit);
    QUEUE_RECORD_LABEL(this->menu, transfer, day_unit, DAY_UNIT_TILE);

    if (save_image->farm.coop.GetLongestLivedChickenAge() != 0
        || save_image->farm.barn.GetLongestLivedCowAge() != 0
        || save_image->farm.barn.GetLongestLivedSheepAge() != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][2],
            LONGEST_LIVED_ANIMAL_TILE, longest_lived_animal_heading.TileWidth, 2, 0, 32);
        row += 2;
    }

    if (save_image->farm.coop.GetLongestLivedChickenAge() != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][4], CHICKEN_TILE, chicken_label.TileWidth, 2, 0, 32);
        AppendRecordsScreenSpriteRow(this, 16, row * 8,
            gAdultChickenIconTiles, gAdultChickenIconPalette);
        chicken_name.Clear();
        chicken_name.DrawString(0, 0, save_image->farm.coop.GetLongestLivedChickenName());
        QUEUE_RECORD_LABEL(this->menu, transfer, chicken_name, CHICKEN_NAME_TILE);

        Fill2DGfxTilemapRect(&state->rows[row][CHICKEN_NAME_COLUMN],
            CHICKEN_NAME_TILE, chicken_name.TileWidth, 2, 0, 32);
        row += 2;
        DrawAnimalLifetime(save_image->farm.coop.GetLongestLivedChickenAge(), row);
        row += 2;
    }

    if (save_image->farm.barn.GetLongestLivedCowAge() != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][4], COW_TILE, cow_label.TileWidth, 2, 0, 32);
        AppendRecordsScreenSpriteRow(this, 16, row * 8, gAdultCowIconTiles, gAdultCowIconPalette);
        cow_name.Clear();
        cow_name.DrawString(0, 0, save_image->farm.barn.GetLongestLivedCowName());
        QUEUE_RECORD_LABEL(this->menu, transfer, cow_name, COW_NAME_TILE);

        Fill2DGfxTilemapRect(&state->rows[row][COW_NAME_COLUMN],
            COW_NAME_TILE, cow_name.TileWidth, 2, 0, 32);
        row += 2;
        DrawAnimalLifetime(save_image->farm.barn.GetLongestLivedCowAge(), row);
        row += 2;
    }

    if (save_image->farm.barn.GetLongestLivedSheepAge() != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][4], SHEEP_TILE, sheep_label.TileWidth, 2, 0, 32);
        AppendRecordsScreenSpriteRow(this, 16, row * 8, gAdultSheepIconTiles, gAdultSheepIconPalette);
        sheep_name.Clear();
        sheep_name.DrawString(0, 0, save_image->farm.barn.GetLongestLivedSheepName());
        QUEUE_RECORD_LABEL(this->menu, transfer, sheep_name, SHEEP_NAME_TILE);

        Fill2DGfxTilemapRect(&state->rows[row][SHEEP_NAME_COLUMN],
            SHEEP_NAME_TILE, sheep_name.TileWidth, 2, 0, 32);
        row += 2;
        DrawAnimalLifetime(save_image->farm.barn.GetLongestLivedSheepAge(), row);
        row += 3;
    }

    mine_depth_heading.DrawLabel(gText_Records_MineDepth);
    QUEUE_RECORD_LABEL(this->menu, transfer, mine_depth_heading, MINE_DEPTH_TILE);

#if defined(UNIFY_REGIONS) || defined(REGION_JP)
    below_ground_label.DrawLabel(gText_Records_BelowGround);
    QUEUE_RECORD_LABEL(this->menu, transfer, below_ground_label, BELOW_GROUND_TILE);

    floor_unit.DrawLabel(gText_Records_FloorUnit);
    QUEUE_RECORD_LABEL(this->menu, transfer, floor_unit, FLOOR_UNIT_TILE);
#elif defined(REGION_US)
    mine_depth_padding.DrawLabel(gText_Records_BelowGround);
    QUEUE_RECORD_LABEL(this->menu, transfer, mine_depth_padding, MINE_DEPTH_PADDING_TILE);

    below_ground_label.DrawLabel(gText_Records_FloorUnit);
    QUEUE_RECORD_LABEL(this->menu, transfer, below_ground_label, BELOW_GROUND_TILE);
#endif
    if (GetDeepestMineFloor(save_image->farmer) != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][2],
            MINE_DEPTH_TILE, mine_depth_heading.TileWidth, 2, 0, 32);
        row += 2;
#ifdef UNIFY_REGIONS
        u32 width = strlen(gText_Records_FloorUnit);
        if (width > floor_unit.TileWidth)
            width = floor_unit.TileWidth;

        // A three-digit floor must fit even when the translation omits the prefix.
        u32 last_digit = 2 + 3 * MENU_DIGIT_WIDTH - 1;
        if (*gText_Records_BelowGround) {
            last_digit = width > 18 ? 9 : 27 - width;
            Fill2DGfxTilemapRect(&state->rows[row][last_digit - 9], BELOW_GROUND_TILE,
                below_ground_label.TileWidth, 2, 0, 32);
        }
        DrawMenuDecimal(GetDeepestMineFloor(save_image->farmer),
            &state->rows[row][last_digit], NUMBER_TILE, 0, 32);
        // Short units still use the full buffer stride between the two tile rows.
        for (u32 y = 0; y < 2; ++y) {
            Fill2DGfxTilemapRect(&state->rows[row + y][last_digit + 1],
                FLOOR_UNIT_TILE + y * floor_unit.TileWidth, width, 1, 0, 32);
        }
#elif defined(REGION_JP)
        Fill2DGfxTilemapRect(&state->rows[row][16],
            BELOW_GROUND_TILE, below_ground_label.TileWidth, 2, 0, 32);
        DrawMenuDecimal(GetDeepestMineFloor(save_image->farmer),
            &state->rows[row][25], NUMBER_TILE, 0, 32);
        Fill2DGfxTilemapRect(&state->rows[row][26], FLOOR_UNIT_TILE, floor_unit.TileWidth, 2, 0, 32);
#elif defined(REGION_US)
        DrawMenuDecimal(GetDeepestMineFloor(save_image->farmer),
            &state->rows[row][4], NUMBER_TILE, 0, 32);
        Fill2DGfxTilemapRect(&state->rows[row][5],
            BELOW_GROUND_TILE, below_ground_label.TileWidth, 2, 0, 32);
#endif
        row += 3;
    }

    moles_heading.DrawLabel(gText_Records_MolesWhacked);
    QUEUE_RECORD_LABEL(this->menu, transfer, moles_heading, MOLES_TILE);

#ifdef UNIFY_REGIONS
    mole_count_suffix.DrawLabel(gText_Records_MoleCountSuffix);
    QUEUE_RECORD_LABEL(this->menu, transfer, mole_count_suffix, MOLE_COUNT_SUFFIX_TILE);
#elif defined(REGION_JP)
    mole_count_suffix.DrawLabel(gText_Records_FishUnit);
    QUEUE_RECORD_LABEL(this->menu, transfer, mole_count_suffix, MOLE_COUNT_SUFFIX_TILE);
#elif defined(REGION_US)
    mole_count_suffix.DrawLabel(gText_Records_ShippedCountSuffix);
    QUEUE_RECORD_LABEL(this->menu, transfer, mole_count_suffix, MOLE_COUNT_SUFFIX_TILE);
#endif

    if (GetFarmerMoleHitCount(save_image->farmer) != 0) {
        Fill2DGfxTilemapRect(&state->rows[row][4], MOLES_TILE, moles_heading.TileWidth, 2, 0, 32);
        AddMoleIcon(this, row * 8, ResolveIndexedResourceGroup(&actors, ANIMATION_FARM_MOLE_WAIT));
        row += 2;
        DrawMenuDecimal(GetFarmerMoleHitCount(save_image->farmer), &state->rows[row][25], NUMBER_TILE, 0, 32);
        Fill2DGfxTilemapRect(&state->rows[row][26],
            MOLE_COUNT_SUFFIX_TILE, mole_count_suffix.TileWidth, 2, 0, 32);
        row += 3;
    }

    SetScrollBottomLimit(scroll.Get(), static_cast<i16>(row * 8));
}

#if defined(LANGUAGE_JP)
void OtherRecordsPage::DrawAnimalLifetime(u32 days, u32 row)
{
    u32 column = 26;
    ScrollState & state = *scroll;
    if (days != 0) {
        u32 days_part = days % 30;
        if (days_part != 0) {
            Fill2DGfxTilemapRect(&state.rows[row][26], 104, 2, 2, 0, 32);
            DrawMenuDecimal(days_part, &state.rows[row][25], NUMBER_TILE, 0, 32);
            column = 22;
        }
        u32 seasons = (days / 30) & 3;
        if (seasons != 0) {
            column -= 4;
            Fill2DGfxTilemapRect(&state.rows[row][column], 96, 4, 2, 0, 32);
            DrawMenuDecimal(seasons, &state.rows[row][column - 1], NUMBER_TILE, 0, 32);
            column -= 2;
        }
        u32 years = days / 120;
        if (years != 0) {
            column -= 2;
            Fill2DGfxTilemapRect(&state.rows[row][column], 92, 2, 2, 0, 32);
            DrawMenuDecimal(years, &state.rows[row][column - 1], NUMBER_TILE, 0, 32);
        }
    }
}
#elif defined(LANGUAGE_US)
void OtherRecordsPage::DrawAnimalLifetime(u32 days, u32 row)
{
    u32 column = 26;
    ScrollState & state = *scroll;
    if (days != 0) {
        u32 days_part = days % 30;
        if (days_part != 0) {
            Fill2DGfxTilemapRect(&state.rows[row][26], 136, 2, 2, 0, 32);
            DrawMenuDecimal(days_part, &state.rows[row][25], NUMBER_TILE, 0, 32);
            column = 22;
        }
        u32 seasons = (days / 30) & 3;
        if (seasons != 0) {
            column -= 4;
            Fill2DGfxTilemapRect(&state.rows[row][column], 132, 2, 2, 0, 32);
            DrawMenuDecimal(seasons, &state.rows[row][column - 1], NUMBER_TILE, 0, 32);
            column -= 6;
        }
        // The overseas year field displays the season count again.
        u32 years = days / 120;
        if (years != 0) {
            column -= 6;
            Fill2DGfxTilemapRect(&state.rows[row][column], 120, 6, 2, 0, 32);
            DrawMenuDecimal(seasons, &state.rows[row][column - 1], NUMBER_TILE, 0, 32);
        }
    }
}
#endif

u32 OtherRecordsPage::Draw()
{
    RecordsScreenPage::Draw();
    return 1;
}

EC void AppendRecordsScreenSpriteRow(RecordsScreenPage * page, i32 x, i32 y,
    u8 const * tiles, u16 const * palette)
{
    ScrollMenuSpriteRow row;
    row.x = x;
    row.y = y;
    row.tiles = tiles;
    row.palette = palette;
    page->sprites.PushBack(row);
}

u32 RecordsScreenPage::GetBestMinigameSprite(HarvestSprite::Task task) const
{
    u32 experience = 0;
    u32 best = HARVEST_SPRITE_STAID;
    for (i32 i = 0; i < HARVEST_SPRITE_COUNT; ++i) {
        HarvestSprite const * sprite = save_image->npcs.GetHarvestSpriteByIndex(i);
        if (sprite != nullptr) {
            u32 current = sprite->GetMinigameExp(task);
            if (experience < current) {
                best = i;
                experience = current;
            }
        }
    }
    return best;
}

void RecordsScreenCore::SelectPage(u32 page)
{
    ScrollMenuPageOwner selected;

    switch (static_cast<i32>(page))
    {
    case PAGE_FARM_DEGREE:
        selected = new FarmDegreeRecordsPage(this, this->save);
        break;

    case PAGE_SHIPPING:
        selected = new ShippingRecordsPage(this, this->save);
        break;

    case PAGE_FISHING:
        selected = new FishingRecordsPage(this, this->save);
        break;

    case PAGE_OTHER:
        selected = new OtherRecordsPage(this, this->save);
        break;
    }

    SetScrollMenuPage(this, selected);
}

void RecordsScreenCore::ChangePage(i32 direction)
{
    pages[selected_page].scroll_position = GetScrollMenuPosition(this);
    ClearScrollMenuPage(this);
    switch (direction) {
    case 0:
        ++selected_page;
        if (selected_page == pages.count)
            selected_page = 0;
        break;
    case 1:
    {
        u32 previous = selected_page;
        if (previous == 0)
            previous = pages.count;
        selected_page = previous - 1;
        break;
    }
    }
    SelectPage(pages[selected_page].page);
    SetScrollMenuPosition(this, pages[selected_page].scroll_position);
}

RecordsScreenScene::RecordsScreenScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new RecordsScreenCore(image)), continuation(next)
{
}

RecordsScreenScene::~RecordsScreenScene()
{
}

SceneTransitionOwner RecordsScreenScene::Run()
{
    RunScrollMenu(core.Get());
    return continuation;
}

extern "C" void AppendRecordsScreenGroupSpriteRow(RecordsScreenPage * page, i32 x, i32 y, IndexedResourceGroupResult const * group)
{
    IndexedResourceTileUnit const * tiles = group->tiles.GetData();
    IndexedResourcePaletteBank const * palette = group->palettes.GetData();
    AppendRecordsScreenSpriteRow(page, x, y,
        tiles ? tiles->bytes : nullptr, palette ? palette->colors : nullptr);
}

extern "C" void AppendRecordsScreenMinigameSpriteRow(RecordsScreenPage * page, i32 x, i32 y, u32 index, u32 extra)
{
    RecordsScreenTaskResourcePair const * pair =
        &gRecordsScreenMinigameTaskResources[index];
    AppendRecordsScreenSpriteRow(page, x, y, pair->tiles, pair->palette);
}

#include FOMT_TEXT_INCLUDE(records_screen.cc)

// Records-screen callers select entries from this two-word resource table.
// Every row points to a raw 16x16 4bpp icon and its immediately associated
// sixteen-colour BGR555 palette.  The physical resource order remains in ROM
// order; this table is the runtime presentation order.
RecordsScreenTaskResourcePair const gRecordsScreenMinigameTaskResources[] = {
    { gRecordsMinigameTask00Tiles, gRecordsMinigameTask00Palette },
    { gRecordsMinigameTask02Tiles, gRecordsMinigameTask02Palette },
    { gRecordsMinigameTask03Tiles, gRecordsMinigameTask03Palette },
    { gRecordsMinigameTask04Tiles, gRecordsMinigameTask04Palette },
    { gRecordsMinigameTask05Tiles, gRecordsMinigameTask05Palette },
    { gRecordsMinigameTask06Tiles, gRecordsMinigameTask06Palette },
    { gRecordsMinigameTask01Tiles, gRecordsMinigameTask01Palette },
};
