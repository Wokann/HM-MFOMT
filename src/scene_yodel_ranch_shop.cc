#include "constants/articles.h"
#include "constants/calendar.h"
#include "constants/maps.h"
#include "constants/name_entry.h"
#include "constants/portraits.h"
#include "constants/tools.h"
#include "farm_status_graphics.h"
#include "config.h"
#include "game_state.hh"
#include "money_account.hh"
#include "rucksack.hh"
#include "scene_menu_transitions.hh"
#include "prelude.h"
#include "name_entry.hh"
#include "game_scene.hh"
#include "scene_yodel_ranch_shop.hh"
#include "font_decimal.hh"
#include "font_draw.hh"
#include "world_runtime.hh"
#include "horse_race.hh"
#include "hardware_dma_queue.hh"
#include "decimal_text.hh"
#include "shop_ui.hh"
#include "shop_catalog_rows.hh"
#include "hardware_blend_owner.hh"
#include <algorithm>

YodelRanchShopSceneCore::YodelRanchShopSceneCore(GameStateSaveImage * image, u32 resume_mode)
    : ShopScreenCore(image),
      phase(resume_mode == LIVESTOCK_ENTER_SHOP ? LIVESTOCK_BROWSE
          : resume_mode != LIVESTOCK_RETURN_FROM_COW_NAMING ? LIVESTOCK_NAMED_SHEEP : LIVESTOCK_NAMED_COW),
      has_purchased(false), animal_menu(), description(gText_LivestockShop_PageBreak)
{
}

YodelRanchShopSceneCore::~YodelRanchShopSceneCore()
{
}

u32 YodelRanchShopSceneCore::DrawCatalog()
{
    u32 tile_row = 4;
    // Keep the shop pointer in its original register across the catalog loop.
    do {
        ClearShopCatalogRows(*this);
    } while (0);

    u32 index = 0;
    if (index < catalog.Size()) {
        do {
            u32 item_index = catalog[index];
            LivestockShopCatalogEntry item = gLivestockShopCatalog[item_index];
            u32 tile_id = item_index * YodelRanchNameTiles::TileCount + SHOP_LABEL_FIRST_TILE;
            if (item.entry_kind == LIVESTOCK_ENTRY_ARTICLE || item.entry_kind == LIVESTOCK_ENTRY_TOOL) {
                ShopScreenRow row;
                row.x = 16;
                IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
                ShopScreenSprite icon(&archive);
                IndexedResourceGroupResult group;
                row.y = tile_row * 8;
                u16 icon_id;
                if (item.entry_kind == LIVESTOCK_ENTRY_ARTICLE) {
                    Article article(item.code);
                    icon_id = article.GetIconId();
                } else {
                    Tool tool(item.code);
                    icon_id = tool.GetIconId();
                }
                ResolveIndexedResourceHandle(&icon.handle, icon_id);
                group = icon.handle.GetGroupData();
                row.tiles = group.tiles.GetData();
                row.palette = group.palettes.GetData();
                rows.PushBack(row);
            }
            Fill2DGfxTilemapRect(&scroll->rows[tile_row][2], static_cast<u16>(tile_id),
                YodelRanchNameTiles::TileWidth, 2, 0, 32);
            if (catalog[index] <= LIVESTOCK_PRODUCT_BELL) {
                DrawMenuDecimal(item.price, &scroll->rows[tile_row][SHOP_PRICE_COLUMN],
                    SHOP_PRICE_FIRST_TILE, 0, 32);
                Fill2DGfxTilemapRect(&scroll->rows[tile_row][26], 32, 2, 2, 0, 32);
            }
            tile_row += 2;
        } while (++index < catalog.Size());
    }
    return tile_row;
}

u32 YodelRanchShopSceneCore::DrawAnimalSaleList(u32 sale_list)
{
    u32 row_index = 4;

    GameStateSaveImage * game;
    ClearAnimalSaleRows(*this, game);

    // Keep the layout values local so agbcp spills the loop counters before the DMA size.
    u32 const ROW_PIXELS = 8;
    u32 const LABEL_WIDTH = YodelRanchNameTiles::TileWidth;
    u32 const LABEL_HEIGHT = 2;
    u32 const HEART_PALETTE = 1;
    u32 const HEART_TILE = 0x328;
    u32 const HEART_COLUMN = 19;
    u32 const NAME_COLUMN = 6;
    u32 const ICON_X = 16;
    u32 const TROPHY_X = 32;
    u32 const HEART_TILES = 4;
    u32 const MAP_WIDTH = 32;
    u32 const HEART_ROW_OFFSET = 1;

    ShopScreenRow row;
    DmaTransferDescriptor upload;
    for (u32 index = 0; index < game->farm.barn.GetCapacity()
        && animals[index].animal_index != -1; ++index, game = save) {
        YodelRanchAnimalSaleEntry const * animal = animals;
        std::advance(animal, index);

        Cow * cow = nullptr;
        Sheep * sheep = nullptr;
        if (sale_list == LIVESTOCK_SALE_LIST_COW)
            cow = save->farm.barn.GetCow(animal->animal_index);
        else
            sheep = save->farm.barn.GetSheep(animal->animal_index);

        row.x = ICON_X;
        row.y = row_index * ROW_PIXELS;
        if (sale_list == LIVESTOCK_SALE_LIST_COW) {
            row.tiles = gAdultCowIconTiles;
            row.palette = gAdultCowIconPalette;
        } else {
            row.tiles = gAdultSheepIconTiles;
            row.palette = gAdultSheepIconPalette;
        }
        rows.PushBack(row);

        if (sale_list == LIVESTOCK_SALE_LIST_COW) {
            if (cow->IsFestivalWinner()) {
                row.x = TROPHY_X;
                row.tiles = gAnimalFestivalIcon01Tiles;
                row.palette = gAnimalFestivalIcon01Palette;
                rows.PushBack(row);
            }
        } else if (sheep->IsFestivalWinner()) {
            row.x = TROPHY_X;
            row.tiles = gAnimalFestivalIcon01Tiles;
            row.palette = gAnimalFestivalIcon01Palette;
            rows.PushBack(row);
        }

        name_tiles[index].Clear();
        if (sale_list == LIVESTOCK_SALE_LIST_COW)
            name_tiles[index].DrawStringExt(0, 0, cow->GetName(), 0, 1);
        else
            name_tiles[index].DrawStringExt(0, 0, sheep->GetName(), 0, 1);

        u32 first_tile = SHOP_LABEL_FIRST_TILE + (index + LIVESTOCK_PRODUCT_COW_SALE_ROW) * YodelRanchNameTiles::TileCount;
        // Resolve the name buffer before keeping the queue across growth.
        HardwareDmaQueue * dma = GetHardwareDmaQueue(&state);
        u32 const * data = name_tiles[index].TileData();
        HardwareDmaQueue * queue = dma;
        queue->Append<true>(MakeShopTransfer(upload, data, BG_VRAM_TILES[first_tile],
            name_tiles[index].TileBytes()));
        Fill2DGfxTilemapRect(&scroll->rows[row_index][NAME_COLUMN],
            static_cast<u16>(first_tile), LABEL_WIDTH, LABEL_HEIGHT, 0, MAP_WIDTH);

        // Keep the same tile index live for the transfer and both heart loops.
        u32 heart_tile = HEART_TILE;
        queue = GetHardwareDmaQueue(&state);
        queue->PushBack(MakeShopTransfer(upload, gAnimalAffectionHeartIconTiles,
            BG_VRAM_TILES[heart_tile], HEART_TILES * TILE_SIZE_4BPP));
        queue = GetHardwareDmaQueue(&state);
        queue->PushBack(MakeShopTransfer(upload, gAnimalAffectionHeartIconPalette,
            BG_PLTT_BANKS[HEART_PALETTE], PLTT_SIZE_4BPP));

        if (sale_list == LIVESTOCK_SALE_LIST_COW) {
            for (u32 heart = 0; heart < GetAffectionHearts(cow->GetAffection()); ++heart) {
                Fill2DGfxTilemapRect(&scroll->rows[row_index + HEART_ROW_OFFSET][HEART_COLUMN + heart],
                    static_cast<u16>(heart_tile), 1, 1, HEART_PALETTE, MAP_WIDTH);
            }
        } else {
            for (u32 heart = 0; heart < GetAffectionHearts(sheep->GetAffection()); ++heart) {
                Fill2DGfxTilemapRect(&scroll->rows[row_index + HEART_ROW_OFFSET][HEART_COLUMN + heart],
                    static_cast<u16>(heart_tile), 1, 1, HEART_PALETTE, MAP_WIDTH);
            }
        }
        row_index += LABEL_HEIGHT;
    }

    return row_index;
}

u32 YodelRanchShopSceneCore::GetAffectionHearts(u32 affection) const
{
    return std::min(10u, affection / 25);
}

u32 YodelRanchShopSceneCore::GetNamingSpecies() const
{
    if (naming_species <= LIVESTOCK_SHOP_SHEEP)
        return naming_species;
    return LIVESTOCK_SHOP_NO_SELECTION;
}

void YodelRanchShopSceneCore::UpdateDescription(u32 selection)
{
    LivestockShopCatalogEntry entry = gLivestockShopCatalog[selection];
    char number[20];
    switch (entry.entry_kind) {
    case LIVESTOCK_ENTRY_ARTICLE:
        SetShopDescriptionText(this, Article(entry.code).GetDesc());
        break;
    case LIVESTOCK_ENTRY_TOOL:
        SetShopDescriptionText(this, Tool(entry.code).GetDesc());
        break;
    case LIVESTOCK_ENTRY_BUY_ANIMAL:
    case LIVESTOCK_ENTRY_SELL_ANIMAL:
        SetShopDescriptionText(this, entry.secondary_text);
        break;
    case LIVESTOCK_ENTRY_SALE_ROW: {
        u32 index = animals[selected_row].animal_index;
        if (!animal_descriptions[index].ready) {
            animal_descriptions[index].text = gText_LivestockShop_Empty;
            if (animal_menu[selected_row] == LIVESTOCK_PRODUCT_COW_SALE_ROW) {
                Cow * animal = save->farm.barn.GetCow(animals[selected_row].animal_index);
                if (animal->IsSick())
                    animal_descriptions[index].text += gText_LivestockShop_StatusSick;
                else if (animal->IsUnhappy())
                    animal_descriptions[index].text += gText_LivestockShop_StatusUnhappy;
                else
                    animal_descriptions[index].text += gText_LivestockShop_StatusHealthy;
                i32 value = animal->GetAge() / 120;
                if (value < 10)
                    animal_descriptions[index].text += gText_LivestockShop_StatusSpacer;
                FormatMenuDecimal(value, number, 0);
#if defined(UNIFY_REGIONS) || (defined(BUGFIX) && !defined(REGION_JP))
                char const * const age_unit = (value == 1
                    ? gText_LivestockShop_AgeSingular : gText_LivestockShop_Age);
#else
                char const * const age_unit = gText_LivestockShop_Age;
#endif
                (animal_descriptions[index].text += number) += age_unit;
                GameDate birthday = save->clock.calendar.date - animal->GetAge();
                switch (birthday.GetSeason()) {
                case SEASON_SPRING: animal_descriptions[index].text += gText_LivestockShop_Spring; break;
                case SEASON_SUMMER: animal_descriptions[index].text += gText_LivestockShop_Summer; break;
                case SEASON_FALL: animal_descriptions[index].text += gText_LivestockShop_Autumn; break;
                case SEASON_WINTER: animal_descriptions[index].text += gText_LivestockShop_Winter; break;
                }
                value = birthday.GetDay() + 1;
                if (value < 10)
                    animal_descriptions[index].text += gText_LivestockShop_StatusSpacer;
                FormatMenuDecimal(birthday.GetDay() + 1, number, 0);
                ((animal_descriptions[index].text += gText_LivestockShop_StatusSpacer)
                    += number) += gText_LivestockShop_DailySellingPrice;
                value = animals[selected_row].price;
                FormatMenuDecimal(value, number, 0);
                (animal_descriptions[index].text += number) += gText_LivestockShop_Currency;
            }
            else {
                Sheep * animal = save->farm.barn.GetSheep(animals[selected_row].animal_index);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                char const * const sick_label = gText_LivestockShop_StatusSick;
#elif defined(REGION_US)
                char const * const sick_label = gText_LivestockShop_SecondaryStatusSick;
#endif
                if (animal->IsSick())
                    animal_descriptions[index].text += sick_label;
                else if (animal->IsUnhappy())
                    animal_descriptions[index].text += gText_LivestockShop_StatusUnhappy;
                else
                    animal_descriptions[index].text += gText_LivestockShop_StatusHealthy;
                i32 value = animal->GetAge() / 120;
                if (value < 10)
                    animal_descriptions[index].text += gText_LivestockShop_StatusSpacer;
                FormatMenuDecimal(value, number, 0);
#if defined(UNIFY_REGIONS) || (defined(BUGFIX) && !defined(REGION_JP))
                char const * const age_unit = (value == 1
                    ? gText_LivestockShop_AgeSingular : gText_LivestockShop_Age);
#elif defined(REGION_US)
                char const * const age_unit = gText_LivestockShop_SecondaryAge;
#elif defined(REGION_JP)
                char const * const age_unit = gText_LivestockShop_Age;
#endif
                (animal_descriptions[index].text += number) += age_unit;
                GameDate birthday = save->clock.calendar.date - animal->GetAge();
                switch (birthday.GetSeason()) {
                case SEASON_SPRING: animal_descriptions[index].text += gText_LivestockShop_Spring; break;
                case SEASON_SUMMER: animal_descriptions[index].text += gText_LivestockShop_Summer; break;
                case SEASON_FALL: animal_descriptions[index].text += gText_LivestockShop_Autumn; break;
                case SEASON_WINTER: animal_descriptions[index].text += gText_LivestockShop_Winter; break;
                }
                value = birthday.GetDay() + 1;
                if (value < 10)
                    animal_descriptions[index].text += gText_LivestockShop_StatusSpacer;
                FormatMenuDecimal(birthday.GetDay() + 1, number, 0);
                ((animal_descriptions[index].text += gText_LivestockShop_StatusSpacer)
                    += number) += gText_LivestockShop_SecondaryDailySellingPrice;
                value = animals[selected_row].price;
                FormatMenuDecimal(value, number, 0);
                (animal_descriptions[index].text += number) += gText_LivestockShop_Currency;
            }
            animal_descriptions[index].ready = true;
        }
        SetShopDescriptionText(this, animal_descriptions[index].text);
        break;
    }
    }
}

u32 YodelRanchShopSceneCore::GetAnimalSalePrice(u32 index, u32 species) const
{
    u32 price = 3000;
    if (species == LIVESTOCK_SHOP_COW)
    {
        switch (save->farm.barn.GetCow(index)->GetProductRank())
        {
        case Livestock::PRODUCT_RANK_S: price = 3000; break;
        case Livestock::PRODUCT_RANK_M: price = 4000; break;
        case Livestock::PRODUCT_RANK_L: price = 5000; break;
        case Livestock::PRODUCT_RANK_G: price = 6000; break;
        case Livestock::PRODUCT_RANK_P: price = 7000; break;
        }
    }
    else if (species == LIVESTOCK_SHOP_SHEEP)
    {
        switch (save->farm.barn.GetSheep(index)->GetProductRank())
        {
        case Livestock::PRODUCT_RANK_S: price = 2000; break;
        case Livestock::PRODUCT_RANK_M: price = 2500; break;
        case Livestock::PRODUCT_RANK_L: price = 3000; break;
        case Livestock::PRODUCT_RANK_G: price = 4000; break;
        case Livestock::PRODUCT_RANK_P: price = 5000; break;
        }
    }
    return price;
}

u32 YodelRanchShopSceneCore::CountPregnantAnimals() const
{
    u32 count = 0;
    for (u32 slot = 0; slot < save->farm.barn.GetCapacity(); ++slot) {
        if (save->farm.barn.GetCow(slot) != nullptr) {
            if (save->farm.barn.GetCow(slot)->IsPregnant())
                ++count;
        } else if (save->farm.barn.GetSheep(slot) != nullptr) {
            if (save->farm.barn.GetSheep(slot)->IsPregnant())
                ++count;
        }
    }
    return count;
}

template <size_t MaxLen>
static inline void AppendLivestockName(FixedStr<MaxLen> & buffer, char const * text)
{
    char * const destination = &buffer[0];
    u32 const used = strlen(destination);
    char * const end = destination + used;
    u32 const remaining = MaxLen - used;
    if (remaining) {
        u32 const length = Min<u32>(strlen(text), remaining);
        memcpy(end, text, length);
        end[length] = 0;
    }
}

static inline void AppendLivestockStock(FixedStr<99> & buffer, char const * text, char const * number)
{
    AppendLivestockName(buffer, text);
    buffer += gText_LivestockShop_BlankLinePair;
    AppendShopOwnedQuantity(buffer, number);
}

struct LivestockShopSelection {
    HardwareBlendOwner fade;
    LivestockShopCatalogEntry entry;

    LivestockShopSelection(HardwareBlendObject * command) : fade(command) {}
};

i32 YodelRanchShopSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);
    catalog.PushBack(LIVESTOCK_PRODUCT_FODDER);
    catalog.PushBack(LIVESTOCK_PRODUCT_BUY_COW);
    catalog.PushBack(LIVESTOCK_PRODUCT_BUY_SHEEP);
    catalog.PushBack(LIVESTOCK_PRODUCT_COW_POTION);
    catalog.PushBack(LIVESTOCK_PRODUCT_SHEEP_POTION);
    catalog.PushBack(LIVESTOCK_PRODUCT_MEDICINE);

    bool owns_bell = save->farmer.rucksack.GetFirstSlotWithTool(ITEM_TOOL_BELL) != RUCKSACK_SLOT_NOT_FOUND;
    if (!save->farmer.held_tool.IsEmpty()) {
        Tool tool = save->farmer.held_tool.GetTool();
        if (tool.GetId() == ITEM_TOOL_BELL)
            owns_bell = true;
    }
    if (save->farm.farm_house.tool_chest.GetFirstSlotWith(ITEM_TOOL_BELL) != u32(-1))
        owns_bell = true;
    if (!owns_bell)
        catalog.PushBack(LIVESTOCK_PRODUCT_BELL);
    catalog.PushBack(LIVESTOCK_PRODUCT_SELL_COW);
    catalog.PushBack(LIVESTOCK_PRODUCT_SELL_SHEEP);

    for (u32 i = 0; i < LIVESTOCK_PRODUCT_COW_SALE_ROW; ++i) {
        LivestockShopCatalogEntry item = gLivestockShopCatalog[i];
        name_tiles[i].Clear();
        if (item.entry_kind != LIVESTOCK_ENTRY_ARTICLE && item.entry_kind != LIVESTOCK_ENTRY_TOOL)
            name_tiles[i].DrawStringExt(0, 0, item.primary_text, 0, 1);
        u32 tile = i * YodelRanchNameTiles::TileCount + SHOP_LABEL_FIRST_TILE;
        HardwareDmaQueue * dma = GetHardwareDmaQueue(&state);
        u32 const * tiles = name_tiles[i].TileData();
        // Bind the queue after taking the address of the source tiles.
        HardwareDmaQueue * queue = dma;
        DmaTransferDescriptor transfer;
        queue->PushBack(MakeShopTransfer(transfer, tiles, BG_VRAM_TILES[tile],
            name_tiles[i].TileBytes()));
    }

    // Share one cleared flag across all sixteen cached descriptions.
    bool ready = false;
    for (i32 i = Barn::MAX_CAPACITY - 1; i >= 0; --i)
        animal_descriptions[i].ready = ready;
    i32 row = DrawCatalog();
    SetScrollPosition(scroll.Get(), scroll_y);
    SetScrollBottomLimit(scroll.Get(), (row + 8) * 8);
    UpdateDescription(catalog[selected_row]);

    {
        HardwareDisplayRegisterValue control;
        GetHardwareDisplayState(&state)->SetBlendControl(control = BLDCNT_TGT1_ALL);
    }
    LivestockShopSelection selection(new HardwareBlendObject(GetHardwareDisplayState(&state)));
    const i16 fade_step = BLEND_STEP_NORMAL;
    selection.fade.Begin(fade_step, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&state)->Append(selection.fade.object);

    bool leaving = false;
    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        if (!selection.fade.IsQueued()) {
            if (leaving)
                return -1;

            switch (phase) {
            case LIVESTOCK_BROWSE: {
                if (previous_selected_row != static_cast<i32>(selected_row))
                    UpdateDescription(catalog[selected_row]);
                previous_selected_row = selected_row;
                UpdateShopInputState(this, catalog.Size());
                if (confirm_ready) {
                    LivestockShopCatalogEntry & item = selection.entry;
                    u32 product = catalog[selected_row];
                    item = gLivestockShopCatalog[product];
                    u32 available;
                    GameStateSaveImage * game;

                    switch (item.entry_kind) {
                    case LIVESTOCK_ENTRY_ARTICLE: {
                        game = save;
                        u32 price_check = game->money_account.GetBalance();
                        price_check = (price_check < selection.entry.price);
                        bool const insufficient = price_check;

                        if (insufficient) {
                            SetShopMessageText(this, gText_LivestockShop_InsufficientGold);
                            dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                            phase = LIVESTOCK_MESSAGE;
                        } else if (game->farm.barn.GetStoredBushelCount() >= 999) {
                            SetShopMessageText(this, gText_LivestockShop_FeedBinFull);
                            phase = LIVESTOCK_MESSAGE;
                        } else {
                            available = 999 - save->farm.barn.GetStoredBushelCount();
                            char number[SHOP_QUANTITY_BUFFER_SIZE];
                            FormatMenuDecimal(save->farm.barn.GetStoredBushelCount(), number, SHOP_QUANTITY_DIGITS);
                            Article fodder(selection.entry.code);
                            purchase_description.Clear();
                            char const * const & name = fodder.GetName();
                            AppendLivestockStock(purchase_description, name, number);
                            SetShopDescriptionText(this, purchase_description);
                            quantity_selector.Configure(selection.entry.price, available,
                                SHOP_QUANTITY_SELECTOR_COLUMN);
                            phase = LIVESTOCK_QUANTITY;
                        }
                        break;
                    }
                    case LIVESTOCK_ENTRY_TOOL: {
                        u32 balance = save->money_account.GetBalance();
                        u32 insufficient = (balance < selection.entry.price);
                        if (insufficient) {
                            SetShopMessageText(this, gText_LivestockShop_InsufficientGold);
                            dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                            phase = LIVESTOCK_MESSAGE;
                        } else {
                            switch (product) {
                            case LIVESTOCK_PRODUCT_COW_POTION:
                            case LIVESTOCK_PRODUCT_SHEEP_POTION:
                            case LIVESTOCK_PRODUCT_MEDICINE: {
                                u32 hand_space = 0;
                                u32 bag_space = save->farmer.rucksack.GetAvailableSpaceForTool(ITEM_TOOL_ANIMAL_MEDICINE);
                                if (save->farmer.held_tool.IsEmpty()) {
                                    hand_space = 99;
                                } else {
                                    Tool held = save->farmer.held_tool.GetTool();
                                    bool matches = (held.GetId() == selection.entry.code);
                                    if (matches && save->farmer.held_tool.GetAmount() != 99)
                                        hand_space = 99 - save->farmer.held_tool.GetAmount();
                                }
                                available = bag_space + hand_space
                                    + save->farm.farm_house.tool_chest.GetAvailableSpaceFor(selection.entry.code);
                                if (available == 0) {
                                    SetShopMessageText(this, gText_LivestockShop_InventoryFull);
                                    dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                                    phase = LIVESTOCK_MESSAGE;
                                } else {
                                    u32 packed = save->farmer.rucksack.GetAmountOfTool(selection.entry.code);
                                    u32 in_hand = 0;
                                    u32 stored = save->farm.farm_house.tool_chest.GetAmountOf(selection.entry.code);
                                    if (!save->farmer.held_tool.IsEmpty()) {
                                        Tool held = save->farmer.held_tool.GetTool();
                                        bool matches = (held.GetId() == selection.entry.code);
                                        if (matches)
                                            in_hand = save->farmer.held_tool.GetAmount();
                                    }
                                    char number[SHOP_QUANTITY_BUFFER_SIZE];
                                    FormatMenuDecimal(packed + in_hand + stored, number, SHOP_QUANTITY_DIGITS);
                                    Tool tool(selection.entry.code);
                                    purchase_description.Clear();
                                    char const * const & name = tool.GetName();
                                    AppendLivestockStock(purchase_description, name, number);
                                    SetShopDescriptionText(this, purchase_description);
                                    quantity_selector.Configure(selection.entry.price, available,
                                        SHOP_QUANTITY_SELECTOR_COLUMN);
                                    phase = LIVESTOCK_QUANTITY;
                                }
                                break;
                            }
                            case LIVESTOCK_PRODUCT_BELL:
                                phase = LIVESTOCK_BUY_BELL;
                                break;
                            }
                        }
                        break;
                    }
                    case LIVESTOCK_PRODUCT_BUY_COW: {
                        // Keep the save pointer live across the balance and barn checks.
                        do {
                            game = save;
                        } while (0);
                        u32 price_check = game->money_account.GetBalance();
                        price_check = (price_check < selection.entry.price);
                        bool const insufficient = price_check;
                        if (insufficient) {
                            SetShopMessageText(this, gText_LivestockShop_InsufficientGold);
                            dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                            phase = LIVESTOCK_MESSAGE;
                        } else {
                            u32 capacity = game->farm.barn.GetCapacity();
                            u32 occupied = save->farm.barn.CountBarnAnimals();
                            u32 pregnant = CountPregnantAnimals();
                            if (capacity - occupied == pregnant) {
                                SetShopMessageText(this, gText_LivestockShop_BarnFull);
                                phase = LIVESTOCK_MESSAGE;
                            } else {
                                SetShopMessageText(this, gText_LivestockShop_NameAnimalPrompt);
                                dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_HAPPY);
                                phase = LIVESTOCK_BUY_ANIMAL;
                            }
                        }
                        break;
                    }
                    case LIVESTOCK_PRODUCT_COW_POTION: {
                        i32 sale_product = selection.entry.code;
                        i32 empty = -1;
                        u32 i;
                        i32 contest;
                        u32 slot;
                        for (i32 j = Barn::MAX_CAPACITY - 1; j >= 0; --j)
                            animals[j].animal_index = empty;
                        if (sale_product == LIVESTOCK_PRODUCT_SELL_COW) {
                            Cow * cow;
                            contest = save->farm.barn.GetContestAnimalIndex();
                            for (i = 0; i < save->farm.barn.GetCapacity(); ++i) {
                                if (contest == -1 || i != contest) {
                                    cow = save->farm.barn.GetCow(i);
                                    if (cow && !cow->IsPregnant() && cow->GetGrowthStage() == ANIMAL_COW_GROWTH_STAGE_ADULT)
                                        break;
                                }
                            }
                            if (i == save->farm.barn.GetCapacity()) {
                                SetShopMessageText(this, gText_LivestockShop_NoCowsToSell);
                                phase = LIVESTOCK_MESSAGE;
                            } else {
                                u32 * first = animal_menu.Begin();
                                // Take the iterator range before reloading the list size.
                                u32 * last = animal_menu.End();
                                animal_menu.count = static_cast<u32 volatile &>(animal_menu.count) - (last - first);
                                slot = 0;
                                for (i = 0; i < save->farm.barn.GetCapacity(); ++i) {
                                    if (contest == -1 || i != contest) {
                                        cow = save->farm.barn.GetCow(i);
                                        if (!cow || cow->IsPregnant())
                                            continue;
                                        if (cow->GetGrowthStage() == ANIMAL_COW_GROWTH_STAGE_ADULT) {
                                            animal_menu.PushBack(LIVESTOCK_PRODUCT_COW_SALE_ROW);
                                            animals[slot].animal_index = i;
                                            animals[slot].price = GetAnimalSalePrice(i, LIVESTOCK_SHOP_COW);
                                            ++slot;
                                        }
                                    }
                                }
                                ClearScrollBuffer(scroll.Get());
                                row = DrawAnimalSaleList(LIVESTOCK_SALE_LIST_COW);
                                scroll_y = 0;
                                cursor.y = SHOP_FIRST_ROW_Y;
                                ResetScrollPosition(scroll.Get(), scroll_y);
                                SetScrollBottomLimit(scroll.Get(), (row + 8) * 8);
                                selected_row = 0;
                                previous_selected_row = -1;
                                phase = LIVESTOCK_SELL;
                            }
                        } else {
                            Sheep * sheep;
                            contest = save->farm.barn.GetContestAnimalIndex();
                            for (i = 0; i < save->farm.barn.GetCapacity(); ++i) {
                                if (contest == -1 || i != contest) {
                                    sheep = save->farm.barn.GetSheep(i);
                                    if (sheep && !sheep->IsPregnant() && sheep->GetGrowthStage() == ANIMAL_SHEEP_GROWTH_STAGE_ADULT)
                                        break;
                                }
                            }
                            if (i == save->farm.barn.GetCapacity()) {
                                SetShopMessageText(this, gText_LivestockShop_NoSheepToSell);
                                phase = LIVESTOCK_MESSAGE;
                            } else {
                                u32 * first = animal_menu.Begin();
                                // Take the iterator range before reloading the list size.
                                u32 * last = animal_menu.End();
                                animal_menu.count = static_cast<u32 volatile &>(animal_menu.count) - (last - first);
                                slot = 0;
                                for (i = 0; i < save->farm.barn.GetCapacity(); ++i) {
                                    if (save->farm.barn.GetContestAnimalIndex() == -1
                                        || i != save->farm.barn.GetContestAnimalIndex()) {
                                        sheep = save->farm.barn.GetSheep(i);
                                        if (!sheep || sheep->IsPregnant())
                                            continue;
                                        if (sheep->GetGrowthStage() == ANIMAL_SHEEP_GROWTH_STAGE_ADULT) {
                                            animal_menu.PushBack(LIVESTOCK_PRODUCT_SHEEP_SALE_ROW);
                                            animals[slot].animal_index = i;
                                            animals[slot].price = GetAnimalSalePrice(i, LIVESTOCK_SHOP_SHEEP);
                                            ++slot;
                                        }
                                    }
                                }
                                ClearScrollBuffer(scroll.Get());
                                row = DrawAnimalSaleList(LIVESTOCK_SALE_LIST_SHEEP);
                                scroll_y = 0;
                                cursor.y = SHOP_FIRST_ROW_Y;
                                ResetScrollPosition(scroll.Get(), scroll_y);
                                SetScrollBottomLimit(scroll.Get(), (row + 8) * 8);
                                selected_row = 0;
                                previous_selected_row = -1;
                                phase = LIVESTOCK_SELL;
                            }
                        }
                        break;
                    }
                    }
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state) & B_BUTTON)) {
                    if (has_purchased)
                        SetShopMessageText(this, gText_LivestockShop_ComeAgain);
                    else
                        SetShopMessageText(this, gText_LivestockShop_PurchaseConfirmation);
                    dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                    phase = LIVESTOCK_CLOSE;
                }
                break;
            }
            case LIVESTOCK_SELL:
                if (previous_selected_row != static_cast<i32>(selected_row))
                    UpdateDescription(animal_menu[selected_row]);
                previous_selected_row = selected_row;
                UpdateShopInputState(this, animal_menu.Size());
                if (confirm_ready) {
                    char price[12];
                    description.Clear();
                    FormatMenuDecimal(animals[selected_row].price, price, 0);
                    FixedStr<127> & prompt = description;
#if defined(UNIFY_REGIONS) || defined(REGION_US)
                    prompt += gText_LivestockShop_PricePromptPrefix;
#endif
                    prompt += price;
                    prompt += gText_LivestockShop_PricePromptSuffix;
                    SetUiWindowPromptChoices(&dialog, description, gText_LivestockShop_Yes,
                        gText_LivestockShop_No, 0, 0, nullptr);
                    dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                    phase = LIVESTOCK_CONFIRM_SALE;
                } else if (cancel_ready) {
                    ClearScrollBuffer(scroll.Get());
                    row = DrawCatalog();
                    scroll_y = 0;
                    cursor.y = SHOP_FIRST_ROW_Y;
                    ResetScrollPosition(scroll.Get(), scroll_y);
                    SetScrollBottomLimit(scroll.Get(), (row + 8) * 8);
                    phase = LIVESTOCK_BROWSE;
                    selected_row = 0;
                    previous_selected_row = -1;
                }
                break;
            case LIVESTOCK_QUANTITY:
                if (GetHardwarePressedKeys(&state) & A_BUTTON) {
                    u32 amount = quantity_selector.GetQuantity();
                    quantity_selector.Hide();
                    LivestockShopCatalogEntry & item = selection.entry;
                    item = gLivestockShopCatalog[catalog[selected_row]];
                    SubtractMoneyFromAccount(&save->money_account, amount * item.price);
                    DrawShopMoney(this);
                    phase = LIVESTOCK_PURCHASED;

                    u32 product = catalog[selected_row];
                    if (product == LIVESTOCK_PRODUCT_FODDER) {
                        save->farm.barn.AddStoredBushels(amount);
                        SetShopMessageText(this, gText_LivestockShop_FeedPurchaseComplete);
                    } else {
                        switch (product) {
                        case LIVESTOCK_PRODUCT_COW_POTION:
                        case LIVESTOCK_PRODUCT_SHEEP_POTION:
                        case LIVESTOCK_PRODUCT_MEDICINE: {
                            bool received = false;
                            if (save->farmer.held_tool.IsEmpty()) {
                                if (amount > 99)
                                    amount = 99;
                                save->farmer.held_tool = ToolStack(Tool(selection.entry.code), amount);
                                amount = 0;
                                received = true;
                            } else {
                                Tool held = save->farmer.held_tool.GetTool();
                                bool matches = (held.GetId() == selection.entry.code);
                                if (matches && save->farmer.held_tool.GetAmount() != 99) {
                                    u32 count = 99 - save->farmer.held_tool.GetAmount();
                                    if (amount < count)
                                        count = amount;
                                    save->farmer.held_tool.AddAmount(count);
                                    amount -= count;
                                    received = true;
                                }
                            }
                            if (amount) {
                                u32 rest = save->farmer.rucksack.AddAmountOfTool(selection.entry.code, amount);
                                if (amount != rest)
                                    received = true;
                                amount = rest;
                            }
                            if (amount) {
                                save->farm.farm_house.tool_chest.AddAmountOf(selection.entry.code, amount);
                                if (received)
                                    SetShopMessageText(this, gText_LivestockShop_PurchaseDeliveryPartial);
                                else
                                    SetShopMessageText(this, gText_LivestockShop_PurchaseDeliveryAll);
                            } else {
                                SetShopMessageText(this, gText_LivestockShop_PurchaseComplete);
                            }
                            break;
                        }
                        }
                    }
                    has_purchased = true;
                    dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state) & B_BUTTON)) {
                    quantity_selector.Hide();
                    phase = LIVESTOCK_BROWSE;
                    previous_selected_row = -1;
                } else if (quantity_selector.IsActive()) {
                    quantity_selector.Update();
                }
                break;
            case LIVESTOCK_BUY_BELL: {
                LivestockShopCatalogEntry * bell = &selection.entry;
                *bell = gLivestockShopCatalog[catalog[selected_row]];
                if (save->farmer.held_tool.IsEmpty()) {
                    save->farmer.held_tool = ToolStack(Tool(ITEM_TOOL_BELL), 1);
                    SetShopMessageText(this, gText_LivestockShop_PurchaseComplete);
                } else {
                    // The narrowed price has a zero high half. This keeps the bell
                    // entry live through the held-tool check without moving the bag.
                    Rucksack * bag = &save->farmer.rucksack;
                    bag += static_cast<u16>(bell->price) >> 16;
                    if (bag->GetAvailableSpaceForTool(ITEM_TOOL_BELL)) {
                        save->farmer.rucksack.AddAmountOfTool(ITEM_TOOL_BELL, 1);
                        SetShopMessageText(this, gText_LivestockShop_PurchaseComplete);
                    } else if (!save->farm.farm_house.tool_chest.GetAvailableSpaceFor(ITEM_TOOL_BELL)) {
                        SetShopMessageText(this, gText_LivestockShop_InventoryFull);
                        dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                        phase = LIVESTOCK_MESSAGE;
                        break;
                    } else {
                        save->farm.farm_house.tool_chest.AddAmountOf(ITEM_TOOL_BELL, 1);
                        SetShopMessageText(this, gText_LivestockShop_PurchaseDeliveryAll);
                    }
                }
                SubtractMoneyFromAccount(&save->money_account, selection.entry.price);
                DrawShopMoney(this);
                has_purchased = true;
                dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                // Remove both sale rows and the purchased bell before restoring the sale options.
                if (catalog.Size())
                    --catalog.count;
                if (catalog.Size())
                    --catalog.count;
                if (catalog.Size())
                    --catalog.count;
                catalog.PushBack(LIVESTOCK_PRODUCT_SELL_COW);
                catalog.PushBack(LIVESTOCK_PRODUCT_SELL_SHEEP);
                ClearScrollBuffer(scroll.Get());
                row = DrawCatalog();
                scroll_y = 0;
                cursor.y = SHOP_FIRST_ROW_Y;
                ResetScrollPosition(scroll.Get(), scroll_y);
                SetScrollBottomLimit(scroll.Get(), (row + 8) * 8);
                // Take the phase address before clearing the selection.
                i32 * next = &phase;
                selected_row = 0;
                previous_selected_row = -1;
                *next = LIVESTOCK_PURCHASED;
                break;
            }
            case LIVESTOCK_BUY_ANIMAL:
                if (dialog_state == UI_WINDOW_READY) {
                    LivestockShopCatalogEntry & item = selection.entry;
                    item = gLivestockShopCatalog[catalog[selected_row]];
                    SubtractMoneyFromAccount(&save->money_account, item.price);
                    DrawShopMoney(this);
                    i32 slot;
                    if (item.code == LIVESTOCK_PRODUCT_BUY_COW) {
                        ActorLocation location(Location(MAP_BARN, 110, 110), 0);
                        Cow cow(gText_LivestockShop_Empty, location, 14, 14);
                        slot = save->farm.barn.InsertCow(cow);
                        if (slot == -1) {
                            phase = LIVESTOCK_PURCHASED;
                            break;
                        }
                        naming_species = LIVESTOCK_SHOP_COW;
                        HardwareBlendObject * fade = selection.fade.object;
                        // Load the blend object before the fade step.
                        u32 step = BLEND_STEP_NORMAL;
                        fade->blend.End(step, BLEND_MODE_LIGHTEN, 1);
                        GetHardwareCommandList(&state)->Append(selection.fade.object);
                        phase = LIVESTOCK_START_NAMING;
                        naming_animal_index = slot;
                    } else if (item.code == LIVESTOCK_PRODUCT_BUY_SHEEP) {
                        Sheep sheep(gText_LivestockShop_Empty, ActorLocation(Location(MAP_BARN, 130, 130), 0), 14, 14);
                        slot = save->farm.barn.InsertSheep(sheep);
                        if (slot == -1) {
                            phase = LIVESTOCK_PURCHASED;
                            break;
                        }
                        naming_species = LIVESTOCK_SHOP_SHEEP;
                        HardwareBlendObject * fade = selection.fade.object;
                        // Load the blend object before the fade step.
                        u32 step = BLEND_STEP_NORMAL;
                        fade->blend.End(step, BLEND_MODE_LIGHTEN, 1);
                        GetHardwareCommandList(&state)->Append(selection.fade.object);
                        phase = LIVESTOCK_START_NAMING;
                        naming_animal_index = slot;
                    }
                }
                break;
            case LIVESTOCK_NAMED_COW:
            case LIVESTOCK_NAMED_SHEEP:
                SetShopMessageText(this, gText_LivestockShop_AnimalPurchaseComplete);
                dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                has_purchased = true;
                phase = LIVESTOCK_PURCHASED;
                break;
            case LIVESTOCK_PURCHASED:
                if (dialog_state == UI_WINDOW_READY) {
                    SetShopMessageText(this, gText_LivestockShop_PurchaseMorePrompt);
                    dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                    phase = LIVESTOCK_MESSAGE;
                }
                break;
            case LIVESTOCK_MESSAGE:
                if (dialog_state == UI_WINDOW_READY) {
                    previous_selected_row = -1;
                    HideUiWindowPortrait(&dialog);
                    phase = LIVESTOCK_BROWSE;
                }
                break;
            case LIVESTOCK_SOLD:
                if (dialog_state == UI_WINDOW_READY) {
                    ClearScrollBuffer(scroll.Get());
                    row = DrawCatalog();
                    scroll_y = 0;
                    cursor.y = SHOP_FIRST_ROW_Y;
                    ResetScrollPosition(scroll.Get(), scroll_y);
                    SetScrollBottomLimit(scroll.Get(), (row + 8) * 8);
                    selected_row = 0;
                    previous_selected_row = -1;
                    SetShopMessageText(this, gText_LivestockShop_PurchaseMorePrompt);
                    dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
                    phase = LIVESTOCK_MESSAGE;
                }
                break;
            case LIVESTOCK_CONFIRM_SALE:
                if (dialog_state == UI_WINDOW_READY) {
                    switch (dialog.GetChoiceResult()) {
                    case CHOICE_OPTION_1: {
                        // Take a copy before crediting the account and removing the animal.
                        YodelRanchAnimalSaleEntry sale;
                        sale = animals[selected_row];
                        AddMoneyToAccount(&save->money_account, sale.price);
                        DrawShopMoney(this);
                        save->farm.barn.Remove(sale.animal_index);
                        description = gText_LivestockShop_Empty;
                        description += gText_LivestockShop_AnimalSalePrefix;
#if defined(BUGFIX) || defined(REGION_JP)
                        char const * const & name = save->farm.GetName();
                        FixedStr<127> & line = description;
                        AppendLivestockName(line, name);
                        description += gText_LivestockShop_AnimalDelivery;
#elif defined(REGION_US)
                        description += gText_LivestockShop_AnimalDelivery;
                        description += gText_LivestockShop_AnimalDelivery_2;
#endif
                        SetShopMessageText(this, description);
                        dialog.ShowPortrait(TALK_PORTRAIT_BARLEY_HAPPY);
                        phase = LIVESTOCK_SOLD;
                        has_purchased = true;
                        break;
                    }
                    case CHOICE_OPTION_2:
                        HideUiWindowPortrait(&dialog);
                        phase = LIVESTOCK_SELL;
                        previous_selected_row = -1;
                        break;
                    }
                }
                break;
            case LIVESTOCK_CLOSE:
                if (dialog_state == UI_WINDOW_READY && !selection.fade.IsQueued()) {
                    leaving = true;
                    selection.fade.End(fade_step, BLEND_MODE_LIGHTEN, 1);
                    GetHardwareCommandList(&state)->Append(selection.fade.object);
                }
                break;
            case LIVESTOCK_START_NAMING:
                if (!selection.fade.IsQueued())
                    return naming_animal_index;
                break;
            }
        }
        UpdateShopScreenDisplay(this);
    }
}

YodelRanchShopScene::YodelRanchShopScene(SceneTransitionOwner next, GameStateSaveImage * image, u32 resume_mode)
    : core(new YodelRanchShopSceneCore(image, resume_mode)), continuation(next), resume_mode(resume_mode), save(image)
{
}

YodelRanchShopScene::~YodelRanchShopScene()
{
}

SceneTransitionOwner YodelRanchShopScene::Run()
{
    i32 result = core->Run();
    if (result != -1) {
        u32 species = core->GetNamingSpecies();
        i32 kind = species != LIVESTOCK_SHOP_COW ? NAME_ENTRY_SHEEP : NAME_ENTRY_COW;
        SceneTransitionOwner next(new YodelRanchShopTransition(continuation, save,
            species != LIVESTOCK_SHOP_COW ? LIVESTOCK_RETURN_FROM_SHEEP_NAMING : LIVESTOCK_RETURN_FROM_COW_NAMING));
        return SceneTransitionOwner(new SavedNameEntryTransition(next, save, kind, result));
    }
    return continuation;
}

/*
 * The source order is the ROM order: menu text, catalog, status text, then
 * dialogue text.  Regional prose lives in text; these includes deliberately
 * make one physical source object so the catalog stays between its text groups.
 */
#include FOMT_TEXT_INCLUDE(scene_yodel_ranch_shop_1.cc)

LivestockShopCatalogEntry const gLivestockShopCatalog[LIVESTOCK_PRODUCT_COUNT] = {
    { ITEM_ARTICLE_ANIMAL_FODDER      , gText_LivestockShop_Empty    , 20  , gText_LivestockShop_Empty    , LIVESTOCK_ENTRY_ARTICLE },
    { LIVESTOCK_PRODUCT_BUY_COW       , gText_LivestockShop_BuyCow   , 5000, gText_LivestockShop_BuyCow   , LIVESTOCK_ENTRY_BUY_ANIMAL },
    { LIVESTOCK_PRODUCT_BUY_SHEEP     , gText_LivestockShop_BuySheep , 4000, gText_LivestockShop_BuySheep , LIVESTOCK_ENTRY_BUY_ANIMAL },
    { ITEM_TOOL_MIRACLE_POTION_COW    , gText_LivestockShop_Empty    , 3000, gText_LivestockShop_Empty    , LIVESTOCK_ENTRY_TOOL },
    { ITEM_TOOL_MIRACLE_POTION_SHEEP  , gText_LivestockShop_Empty    , 3000, gText_LivestockShop_Empty    , LIVESTOCK_ENTRY_TOOL },
    { ITEM_TOOL_ANIMAL_MEDICINE       , gText_LivestockShop_Empty    , 1000, gText_LivestockShop_Empty    , LIVESTOCK_ENTRY_TOOL },
    { ITEM_TOOL_BELL                  , gText_LivestockShop_Empty    , 500 , gText_LivestockShop_Empty    , LIVESTOCK_ENTRY_TOOL },
    { LIVESTOCK_PRODUCT_SELL_COW      , gText_LivestockShop_SellCow  , 0   , gText_LivestockShop_SellCow  , LIVESTOCK_ENTRY_SELL_ANIMAL },
    { LIVESTOCK_PRODUCT_SELL_SHEEP    , gText_LivestockShop_SellSheep, 0   , gText_LivestockShop_SellSheep, LIVESTOCK_ENTRY_SELL_ANIMAL },
    { LIVESTOCK_PRODUCT_COW_SALE_ROW  , gText_LivestockShop_Empty    , 0   , gText_LivestockShop_Empty    , LIVESTOCK_ENTRY_SALE_ROW },
    { LIVESTOCK_PRODUCT_SHEEP_SALE_ROW, gText_LivestockShop_Empty    , 0   , gText_LivestockShop_Empty    , LIVESTOCK_ENTRY_SALE_ROW },
};

#include FOMT_TEXT_INCLUDE(scene_yodel_ranch_shop_2.cc)
