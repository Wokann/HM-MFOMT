#include "config.h"
#include "constants/articles.h"
#include "constants/calendar.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/name_entry.h"
#include "constants/portraits.h"
#include "constants/tools.h"
#include "farm_status_graphics.h"
#include "hardware_blend_owner.hh"
#include "game_scene.hh"
#include "money_account.hh"
#include "hardware_dma_queue.hh"
#include "rucksack.hh"
#include "scene_menu_transitions.hh"
#include "prelude.h"
#include "name_entry.hh"
#include "scene_poultry_farm_shop.hh"
#include "item.hh"
#include "shop_ui.hh"
#include "shop_catalog_rows.hh"
#include "decimal_text.hh"
#include "font_decimal.hh"

#include "game_state.hh"
#include <algorithm>

PoultryFarmShopSceneCore::PoultryFarmShopSceneCore(GameStateSaveImage * image, u32 resume_mode)
    : ShopScreenCore(image),
      phase(resume_mode == POULTRY_ENTER_SHOP ? POULTRY_BROWSE : POULTRY_NAMED_CHICKEN),
      has_purchased(0),
      description(gText_PoultryShop_PageBreak)
{
}

PoultryFarmShopSceneCore::~PoultryFarmShopSceneCore()
{
}

u32 PoultryFarmShopSceneCore::DrawCatalog()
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
            PoultryShopCatalogEntry item = gPoultryShopCatalog[item_index];
            u32 tile_id = item_index * PoultryShopNameTiles::TileCount + SHOP_LABEL_FIRST_TILE;
            if (item.product <= POULTRY_PRODUCT_MEDICINE) {
                ShopScreenRow row;
                row.x = 16;
                IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
                ShopScreenSprite icon(&archive);
                IndexedResourceGroupResult group;
                row.y = tile_row * 8;
                u16 icon_id;
                if (item.product == POULTRY_PRODUCT_FEED) {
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
            Fill2DGfxTilemapRect(&scroll->rows[tile_row][2], static_cast<u16>(tile_id), 12, 2, 0, 32);
            if (catalog[index] <= POULTRY_PRODUCT_BUY) {
                DrawMenuDecimal(item.price, &scroll->rows[tile_row][SHOP_PRICE_COLUMN],
                    SHOP_PRICE_FIRST_TILE, 0, 32);
                Fill2DGfxTilemapRect(&scroll->rows[tile_row][26], 32, 2, 2, 0, 32);
            }
            tile_row += 2;
        } while (++index < catalog.Size());
    }
    return tile_row;
}

u32 PoultryFarmShopSceneCore::DrawChickenSaleList()
{
    i32 const FIRST_SALE_TILE_ROW = 4;
    i32 tile_row = FIRST_SALE_TILE_ROW;

    u32 const AFFECTION_HEART_TILE = 0x1F0;
    u32 const AFFECTION_HEART_PALETTE_BANK = 1;
    u32 const ICON_X = 16;
    u32 const TROPHY_X = 32;
    i32 const ROW_PIXELS = 8;
    u32 const NAME_WIDTH = PoultryShopNameTiles::TileWidth;
    u32 const ROW_HEIGHT = 2;
    u32 const NAME_COLUMN = 6;
    u32 const HEART_ROW_OFFSET = 1;
    u32 const HEART_ICON_TILES = 4;
    u32 const HEART_COLUMN = 19;

    GameStateSaveImage * image;
    ClearAnimalSaleRows(*this, image);

    ShopScreenRow row;
    DmaTransferDescriptor transfer;
    // Keep the chicken pointer in its own spill slot before the sale index.
    Chicken * chicken;
    for (u32 index = 0; index < image->farm.coop.GetCapacity()
        && chickens[index].chicken_index != -1; ++index, image = save) {
        chicken = save->farm.coop.GetChicken(chickens[index].chicken_index);
        row.x = ICON_X;
        row.y = tile_row * ROW_PIXELS;
        row.tiles = gAdultChickenIconTiles;
        row.palette = gAdultChickenIconPalette;
        rows.PushBack(row);
        if (chicken->IsFestivalWinner()) {
            row.x = TROPHY_X;
            row.tiles = gAnimalFestivalIcon01Tiles;
            row.palette = gAnimalFestivalIcon01Palette;
            rows.PushBack(row);
        }

        name_tiles[index].Clear();
        name_tiles[index].DrawStringExt(0, 0, chicken->GetName(), 0, 1);
        u32 const label_tile = (index + POULTRY_PRODUCT_SALE_ROW) * PoultryShopNameTiles::TileCount + SHOP_LABEL_FIRST_TILE;
        // Take the queue address before resolving the name tiles.
        HardwareDmaQueue * available = GetHardwareDmaQueue(&state);
        u32 const * tiles = name_tiles[index].TileData();
        HardwareDmaQueue * queue = available;
        // The name transfer retains the old queue base across descriptor destruction.
        queue->Append<true>(MakeShopTransfer(transfer, tiles, BG_VRAM_TILES[label_tile],
            name_tiles[index].TileBytes()));

        Fill2DGfxTilemapRect(&scroll->rows.first[tile_row].tiles[NAME_COLUMN],
            static_cast<u16>(label_tile), NAME_WIDTH, ROW_HEIGHT, 0, 32);

        u32 icon = AFFECTION_HEART_TILE;
        queue = GetHardwareDmaQueue(&state);
        queue->PushBack(MakeShopTransfer(transfer, gAnimalAffectionHeartIconTiles,
            BG_VRAM_TILES[icon], HEART_ICON_TILES * TILE_SIZE_4BPP));

        queue = GetHardwareDmaQueue(&state);
        queue->PushBack(MakeShopTransfer(transfer, gAnimalAffectionHeartIconPalette,
            BG_PLTT_BANKS[AFFECTION_HEART_PALETTE_BANK], sizeof(BG_PLTT_BANKS[AFFECTION_HEART_PALETTE_BANK])));

        for (u32 heart = 0; heart < GetChickenAffectionHearts(chicken); ++heart) {
            i32 heart_row = tile_row + HEART_ROW_OFFSET;
            Fill2DGfxTilemapRect(&scroll->rows.first[heart_row].tiles[HEART_COLUMN + heart],
                static_cast<u16>(icon), 1, 1, AFFECTION_HEART_PALETTE_BANK, 32);
        }
        tile_row += ROW_HEIGHT;
    }
    return tile_row;
}

u32 PoultryFarmShopSceneCore::GetChickenAffectionHearts(Animal const * chicken) const
{
    return std::min(10u, chicken->GetAffection() / 25);
}

void PoultryFarmShopSceneCore::UpdateDescription(u32 selection)
{
    PoultryShopCatalogEntry entry = gPoultryShopCatalog[selection];
    char number[20];
    description = gText_PoultryShop_Empty;
    switch (entry.product) {
    case POULTRY_PRODUCT_FEED:
        SetShopDescriptionText(this, Article(entry.code).GetDesc());
        break;
    case POULTRY_PRODUCT_MEDICINE:
        SetShopDescriptionText(this, Tool(entry.code).GetDesc());
        break;
    case POULTRY_PRODUCT_BUY:
    case POULTRY_PRODUCT_SELL:
        SetShopDescriptionText(this, entry.secondary_text);
        break;
    case POULTRY_PRODUCT_SALE_ROW: {
        Chicken * chicken = save->farm.coop.GetChicken(chickens[selected_row].chicken_index);
        if (chicken->IsSick())
            description += gText_PoultryShop_StatusSick;
        else if (chicken->IsUnhappy())
            description += gText_PoultryShop_StatusUnhappy;
        else
            description += gText_PoultryShop_StatusHealthy;
        i32 value = chicken->GetAge() / 120;
        if (value < 10)
            description += gText_PoultryShop_StatusSpacer;
        FormatMenuDecimal(value, number, 0);
#if defined(UNIFY_REGIONS) || (defined(BUGFIX) && !defined(REGION_JP))
        char const * const age_unit = (value == 1
            ? gText_PoultryShop_AgeSingular : gText_PoultryShop_Age);
#else
        char const * const age_unit = gText_PoultryShop_Age;
#endif
        (description += number) += age_unit;
        GameDate birthday = save->clock.calendar.date - chicken->GetAge();
        switch (birthday.GetSeason()) {
        case SEASON_SPRING: description += gText_PoultryShop_Spring; break;
        case SEASON_SUMMER: description += gText_PoultryShop_Summer; break;
        case SEASON_FALL: description += gText_PoultryShop_Autumn; break;
        case SEASON_WINTER: description += gText_PoultryShop_Winter; break;
        }
        value = birthday.GetDay() + 1;
        if (value < 10)
            description += gText_PoultryShop_StatusSpacer;
        FormatMenuDecimal(birthday.GetDay() + 1, number, 0);
        ((description += gText_PoultryShop_StatusSpacer) += number)
            += gText_PoultryShop_DailySellingPrice;
        value = chickens[selected_row].price;
        if (value < 1000)
            description += gText_PoultryShop_StatusSpacer;
        FormatMenuDecimal(value, number, 0);
        (description += number) += gText_PoultryShop_Currency;
        SetShopDescriptionText(this, description);
        break;
    }
    }
}

u32 PoultryFarmShopSceneCore::GetChickenSalePrice(u32 chicken_index) const
{
    Chicken * chicken = save->farm.coop.GetChicken(chicken_index);
    u32 price = 500;
    switch (chicken->GetProductRank()) {
    case Livestock::PRODUCT_RANK_S:
        price = 500;
        break;
    case Livestock::PRODUCT_RANK_M:
        price = 500;
        break;
    case Livestock::PRODUCT_RANK_L:
        price = 500;
        break;
    case Livestock::PRODUCT_RANK_G:
        price = 1000;
        break;
    case Livestock::PRODUCT_RANK_P:
        price = 2000;
        break;
    }
    return price;
}

struct PoultryShopOrder {
    HardwareBlendOwner blend;
    PoultryShopCatalogEntry entry;
    PoultryShopOrder(HardwareBlendObject * command) : blend(command) {}
};

static inline bool CannotAffordPoultryItem(u32 const & money, PoultryShopCatalogEntry const & item)
{
    return money < item.price;
}

static inline void AppendPoultryStock(FixedStr<99> & buffer, char const * const & name,
    char const * number)
{
    buffer += name;
    buffer += gText_PoultryShop_BlankLinePair;
    AppendShopOwnedQuantity(buffer, number);
}

// Passing the balance and message arguments by reference keeps the JP name tile
// dimensions ahead of the DMA descriptor in the stack frame.
static inline void ShowPoultryMessage(PoultryFarmShopSceneCore * const & shop,
    char const * const & text, u32 const & portrait = TALK_PORTRAIT_LILLIA_NORMAL)
{
    SetShopMessageText(shop, text);
    shop->dialog.ShowPortrait(portrait);
    shop->phase = POULTRY_MESSAGE;
}

i32 PoultryFarmShopSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);
    catalog.PushBack(POULTRY_PRODUCT_FEED);
    catalog.PushBack(POULTRY_PRODUCT_MEDICINE);
    catalog.PushBack(POULTRY_PRODUCT_BUY);
    catalog.PushBack(POULTRY_PRODUCT_SELL);

    for (u32 i = 0; i < POULTRY_PRODUCT_COUNT; ++i) {
        PoultryShopCatalogEntry entry = gPoultryShopCatalog[i];
        name_tiles[i].Clear();
        if (i > POULTRY_PRODUCT_MEDICINE)
            name_tiles[i].DrawStringExt(0, 0, entry.primary_text, 0, 1);
        u32 const tile = SHOP_LABEL_FIRST_TILE + i * PoultryShopNameTiles::TileCount;
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&state), name_tiles[i].TileData(),
            BG_VRAM_TILES[tile], name_tiles[i].TileBytes());
    }

    u32 row_count = DrawCatalog();
    SetScrollPosition(scroll.Get(), scroll_y);
    SetScrollBottomLimit(scroll.Get(), (row_count + 8) * 8);
    UpdateDescription(catalog[selected_row]);
    {
        HardwareDisplayRegisterValue display_value;
        GetHardwareDisplayState(&state)->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    }
    PoultryShopOrder order(new HardwareBlendObject(GetHardwareDisplayState(&state)));

    order.blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&state)->Append(order.blend.object);
    bool closing = false;
    u32 available;

    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        if (!order.blend.IsQueued()) {
            if (closing)
                return -1;

            switch (phase) {
            case POULTRY_BROWSE:
                if (previous_selected_row != static_cast<i32>(selected_row))
                    UpdateDescription(catalog[selected_row]);
                previous_selected_row = selected_row;
                UpdateShopInputState(this, catalog.Size());
                if (confirm_ready) {
                    PoultryShopCatalogEntry & product = order.entry;
                    u32 const selection = catalog[selected_row];
                    product = gPoultryShopCatalog[selection];
                    switch (selection) {
                    case POULTRY_PRODUCT_FEED: {
                        if (CannotAffordPoultryItem(save->money_account.GetBalance(), product)) {
                            ShowPoultryMessage(this, gText_PoultryShop_InsufficientGold);
                            break;
                        }
                        if (save->farm.coop.GetStoredBushelCount() >= Coop::MAX_STORED_BUSHELS) {
                            SetShopMessageText(this, gText_PoultryShop_FeedBinFull);
                            phase = POULTRY_MESSAGE;
                            break;
                        }
                        available = Coop::MAX_STORED_BUSHELS - save->farm.coop.GetStoredBushelCount();
                        quantity_selector.Configure(product.price, available, SHOP_QUANTITY_SELECTOR_COLUMN);
                        char number[SHOP_QUANTITY_BUFFER_SIZE];
                        FormatMenuDecimal(save->farm.coop.GetStoredBushelCount(), number, SHOP_QUANTITY_DIGITS);
                        Article article(order.entry.code);
                        purchase_description.Clear();
                        AppendPoultryStock(purchase_description, article.GetName(), number);
                        SetShopDescriptionText(this, purchase_description);
                        phase = POULTRY_QUANTITY;
                        break;
                    }
                    case POULTRY_PRODUCT_MEDICINE: {
                        if (CannotAffordPoultryItem(save->money_account.GetBalance(), product)) {
                            ShowPoultryMessage(this, gText_PoultryShop_InsufficientGold);
                            break;
                        }
                        u32 held_space = 0;
                        u32 rucksack_space = save->farmer.rucksack.GetAvailableSpaceForTool(ITEM_TOOL_ANIMAL_MEDICINE);
                        if (save->farmer.held_tool.IsEmpty()) {
                            held_space = ToolStack::MAX_AMOUNT;
                        } else {
                            Tool held = save->farmer.held_tool.GetTool();
                            if (held.GetId() == ITEM_TOOL_ANIMAL_MEDICINE
                                && save->farmer.held_tool.GetAmount() != ToolStack::MAX_AMOUNT) {
                                held_space = ToolStack::MAX_AMOUNT - save->farmer.held_tool.GetAmount();
                            }
                        }
                        available = rucksack_space + held_space
                            + save->farm.farm_house.tool_chest.GetAvailableSpaceFor(ITEM_TOOL_ANIMAL_MEDICINE);
                        if (available == 0) {
                            ShowPoultryMessage(this, gText_PoultryShop_InventoryFull);
                            break;
                        }
                        u32 rucksack_amount = save->farmer.rucksack.GetAmountOfTool(order.entry.code);
                        u32 held_amount = 0;
                        u32 chest_amount = save->farm.farm_house.tool_chest.GetAmountOf(order.entry.code);
                        if (!save->farmer.held_tool.IsEmpty()) {
                            Tool held = save->farmer.held_tool.GetTool();
                            bool same_tool = (held.GetId() == order.entry.code);
                            if (same_tool)
                                held_amount = save->farmer.held_tool.GetAmount();
                        }
                        char number[SHOP_QUANTITY_BUFFER_SIZE];
                        FormatMenuDecimal(rucksack_amount + held_amount + chest_amount, number, SHOP_QUANTITY_DIGITS);
                        Tool tool(order.entry.code);
                        purchase_description.Clear();
                        AppendPoultryStock(purchase_description, tool.GetName(), number);
                        SetShopDescriptionText(this, purchase_description);
                        quantity_selector.Configure(order.entry.price, available, SHOP_QUANTITY_SELECTOR_COLUMN);
                        phase = POULTRY_QUANTITY;
                        break;
                    }
                    case POULTRY_PRODUCT_BUY: {
                        if (CannotAffordPoultryItem(save->money_account.GetBalance(), product)) {
                            ShowPoultryMessage(this, gText_PoultryShop_InsufficientGold);
                            break;
                        }
                        u32 capacity = save->farm.coop.GetCapacity();
                        u32 count = save->farm.coop.CountChickens();
                        u32 eggs = 0;
                        for (u32 i = 0; i < save->farm.coop.GetIncubatorCapacity(); ++i) {
                            if (save->farm.coop.IsIncubatorOccupied(i))
                                ++eggs;
                        }
                        if (capacity - count == eggs) {
                            SetShopMessageText(this, gText_PoultryShop_CoopFull);
                            phase = POULTRY_MESSAGE;
                        } else {
                            SetShopMessageText(this, gText_PoultryShop_NameChickenPrompt);
                            dialog.ShowPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
                            phase = POULTRY_BUY_CHICKEN;
                        }
                        break;
                    }
                    case POULTRY_PRODUCT_SELL: {
                        i32 reserved = save->farm.coop.GetContestAnimalIndex();
                        i32 empty = -1;
                        for (i32 i = Coop::MAX_CAPACITY - 1; i >= 0; --i)
                            chickens[i].chicken_index = empty;
                        u32 i = 0;
                        for (; i < save->farm.coop.GetCapacity(); ++i) {
                            if (reserved != -1 && i == static_cast<u32>(reserved))
                                continue;
                            Chicken * chicken = save->farm.coop.GetChicken(i);
                            if (chicken != nullptr && chicken->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_ADULT)
                                break;
                        }
                        if (i == save->farm.coop.GetCapacity()) {
                            SetShopMessageText(this, gText_PoultryShop_NoChickensToSell);
                            phase = POULTRY_MESSAGE;
                            break;
                        }
                        u32 * first = chicken_menu.Begin();
                        u32 * last = chicken_menu.End();
                        // Reload the count after computing the original iterator range.
                        chicken_menu.count = static_cast<u32 volatile &>(chicken_menu.count) - (last - first);
                        u32 count = 0;
                        for (i = 0; i < save->farm.coop.GetCapacity(); ++i) {
                            if (reserved != -1 && i == static_cast<u32>(reserved))
                                continue;
                            Chicken * chicken = save->farm.coop.GetChicken(i);
                            if (chicken != nullptr && chicken->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_ADULT) {
                                chicken_menu.PushBack(POULTRY_PRODUCT_SALE_ROW);
                                chickens[count].chicken_index = i;
                                chickens[count].price = GetChickenSalePrice(i);
                                ++count;
                            }
                        }
                        ClearScrollBuffer(scroll.Get());
                        row_count = DrawChickenSaleList();
                        scroll_y = 0;
                        cursor.y = SHOP_FIRST_ROW_Y;
                        ResetScrollPosition(scroll.Get(), scroll_y);
                        SetScrollBottomLimit(scroll.Get(), (row_count + 8) * 8);
                        selected_row = 0;
                        previous_selected_row = -1;
                        phase = POULTRY_SELL;
                        break;
                    }
                    }
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state) & B_BUTTON)) {
                    if (has_purchased) {
                        SetShopMessageText(this, gText_PoultryShop_NotInterested);
                        dialog.ShowPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
                    } else {
                        SetShopMessageText(this, gText_PoultryShop_PurchaseDeclined);
                        dialog.ShowPortrait(TALK_PORTRAIT_LILLIA_AFRAID);
                    }
                    phase = POULTRY_CLOSE;
                }
                break;

            case POULTRY_SELL:
                if (previous_selected_row != static_cast<i32>(selected_row))
                    UpdateDescription(chicken_menu[selected_row]);
                previous_selected_row = selected_row;
                UpdateShopInputState(this, chicken_menu.Size());
                if (confirm_ready) {
                    description.Clear();
                    char number[12];
                    FormatMenuDecimal(chickens[selected_row].price, number, 0);
                    FixedStr<127> & prompt = description;
#if defined(UNIFY_REGIONS) || defined(REGION_US)
                    prompt += gText_PoultryShop_PricePromptPrefix;
#endif
                    prompt += number;
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    prompt += gText_PoultryShop_PricePromptSuffix;
#elif defined(REGION_US)
                    prompt += gText_PoultryShop_Currency;
#endif
                    SetUiWindowPromptChoices(&dialog, description, gText_PoultryShop_Yes, gText_PoultryShop_No, 0, 0, 0);
                    dialog.ShowPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
                    phase = POULTRY_CONFIRM_SALE;
                } else if (cancel_ready) {
                    ClearScrollBuffer(scroll.Get());
                    row_count = DrawCatalog();
                    scroll_y = 0;
                    cursor.y = SHOP_FIRST_ROW_Y;
                    ResetScrollPosition(scroll.Get(), scroll_y);
                    SetScrollBottomLimit(scroll.Get(), (row_count + 8) * 8);
                    phase = POULTRY_BROWSE;
                    selected_row = 0;
                    previous_selected_row = -1;
                }
                break;

            case POULTRY_QUANTITY:
                if (static_cast<u16>(GetHardwarePressedKeys(&state) & A_BUTTON)) {
                    u32 amount = quantity_selector.GetQuantity();
                    quantity_selector.Hide();
                    PoultryShopCatalogEntry & entry = order.entry;
                    entry = gPoultryShopCatalog[catalog[selected_row]];
                    SubtractMoneyFromAccount(&save->money_account, entry.price * amount);
                    DrawShopMoney(this);
                    switch (catalog[selected_row]) {
                    case POULTRY_PRODUCT_FEED:
                        save->farm.coop.AddStoredBushels(amount);
                        SetShopMessageText(this, gText_PoultryShop_FeedPurchaseComplete);
                        dialog.ShowPortrait(TALK_PORTRAIT_LILLIA_NORMAL);
                        break;
                    case POULTRY_PRODUCT_MEDICINE: {
                        bool carried = false;
                        if (save->farmer.held_tool.IsEmpty()) {
                            save->farmer.held_tool = ToolStack(Tool(ITEM_TOOL_ANIMAL_MEDICINE), amount);
                            amount = 0;
                            carried = true;
                        } else {
                            Tool held = save->farmer.held_tool.GetTool();
                            if (held.GetId() == ITEM_TOOL_ANIMAL_MEDICINE
                                && save->farmer.held_tool.GetAmount() != ToolStack::MAX_AMOUNT) {
                                u32 added = ToolStack::MAX_AMOUNT - save->farmer.held_tool.GetAmount();
                                if (amount < added)
                                    added = amount;
                                save->farmer.held_tool.AddAmount(added);
                                amount -= added;
                                carried = true;
                            }
                        }
                        if (amount != 0) {
                            u32 remaining = save->farmer.rucksack.AddAmountOfTool(ITEM_TOOL_ANIMAL_MEDICINE, amount);
                            if (amount != remaining)
                                carried = true;
                            if (remaining != 0) {
                                save->farm.farm_house.tool_chest.AddAmountOf(ITEM_TOOL_ANIMAL_MEDICINE, remaining);
                                if (carried)
                                    SetShopMessageText(this, gText_PoultryShop_PurchaseDeliveryPartial);
                                else
                                    SetShopMessageText(this, gText_PoultryShop_MedicinePurchaseComplete);
                            } else {
                                // Both carried-only paths share one completion call before the portrait.
                                goto carried_all;
                            }
                        } else {
                    carried_all:
                            SetShopMessageText(this, gText_PoultryShop_PurchaseComplete);
                        }
                        dialog.ShowPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
                        break;
                    }
                    }
                    has_purchased = 1;
                    phase = POULTRY_MESSAGE;
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state) & B_BUTTON)) {
                    quantity_selector.Hide();
                    phase = POULTRY_BROWSE;
                    previous_selected_row = -1;
                } else if (quantity_selector.IsActive()) {
                    quantity_selector.Update();
                }
                break;

            case POULTRY_BUY_CHICKEN:
                if (dialog_state == UI_WINDOW_READY) {
                    PoultryShopCatalogEntry & entry = order.entry;
                    entry = gPoultryShopCatalog[catalog[selected_row]];
                    SubtractMoneyFromAccount(&save->money_account, entry.price);
                    DrawShopMoney(this);
                    ActorLocation location(Location(MAP_CHICKEN_COOP, 100, 100), FACING_DOWN);
                    Chicken chicken(gText_PoultryShop_Empty, location, 7, 7);
                    i32 result = save->farm.coop.InsertChicken(chicken);
                    HardwareBlendObject * fade = order.blend.object;
                    // Keep the fade receiver ahead of the step literal in the naming path.
                    u32 step = BLEND_STEP_NORMAL;
                    fade->blend.End(step, BLEND_MODE_LIGHTEN, 1);
                    GetHardwareCommandList(&state)->Append(order.blend.object);
                    phase = POULTRY_START_NAMING;
                    naming_chicken_index = result;
                }
                break;

            case POULTRY_NAMED_CHICKEN:
                SetShopMessageText(this, gText_PoultryShop_ChickenPurchaseComplete);
                dialog.ShowPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
                has_purchased = 1;
                phase = POULTRY_PURCHASED;
                break;

            case POULTRY_PURCHASED:
                if (dialog_state == UI_WINDOW_READY) {
                    ShowPoultryMessage(this, gText_PoultryShop_PurchaseMorePrompt);
                }
                break;

            case POULTRY_MESSAGE:
                if (dialog_state == UI_WINDOW_READY) {
                    previous_selected_row = -1;
                    HideUiWindowPortrait(&dialog);
                    phase = POULTRY_BROWSE;
                }
                break;

            case POULTRY_SOLD:
                if (dialog_state == UI_WINDOW_READY) {
                    ClearScrollBuffer(scroll.Get());
                    row_count = DrawCatalog();
                    scroll_y = 0;
                    cursor.y = SHOP_FIRST_ROW_Y;
                    ResetScrollPosition(scroll.Get(), scroll_y);
                    SetScrollBottomLimit(scroll.Get(), (row_count + 8) * 8);
                    selected_row = 0;
                    previous_selected_row = -1;
                    ShowPoultryMessage(this, gText_PoultryShop_PurchaseMorePrompt);
                }
                break;

            case POULTRY_CONFIRM_SALE:
                if (dialog_state == UI_WINDOW_READY) {
                    u32 choice = dialog.GetChoiceResult();
                    switch (choice) {
                    case CHOICE_OPTION_1: {
                        // Snapshot both sale fields before the money and coop updates.
                        PoultryShopChickenSaleEntry entry;
                        PoultryShopChickenSaleEntry * sale = &entry;
                        *sale = chickens[selected_row];
                        AddMoneyToAccount(&save->money_account, sale->price);
                        DrawShopMoney(this);
                        save->farm.coop.Remove(sale->chicken_index);
                        SetShopMessageText(this, gText_PoultryShop_ChickenSold);
                        dialog.ShowPortrait(TALK_PORTRAIT_LILLIA_HAPPY);
                        phase = POULTRY_SOLD;
                        has_purchased = choice;
                        break;
                    }
                    case CHOICE_OPTION_2:
                        HideUiWindowPortrait(&dialog);
                        phase = POULTRY_SELL;
                        previous_selected_row = -1;
                        break;
                    }
                }
                break;

            case POULTRY_CLOSE:
                if (dialog_state == UI_WINDOW_READY && !order.blend.IsQueued()) {
                    closing = true;
                    order.blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                    GetHardwareCommandList(&state)->Append(order.blend.object);
                }
                break;

            case POULTRY_START_NAMING:
                if (!order.blend.IsQueued())
                    return naming_chicken_index;
                break;
            }
        }
        UpdateShopScreenDisplay(this);
    }
}

PoultryFarmShopScene::PoultryFarmShopScene(SceneTransitionOwner next, GameStateSaveImage * image, u32 resume_mode)
    : core(new PoultryFarmShopSceneCore(image, resume_mode)), continuation(next), resume_mode(resume_mode), save(image)
{
}

PoultryFarmShopScene::~PoultryFarmShopScene()
{
}

SceneTransitionOwner PoultryFarmShopScene::Run()
{
    i32 result = core->Run();
    if (result != -1) {
        SceneTransitionOwner next(new PoultryFarmShopTransition(continuation, save, POULTRY_RETURN_FROM_NAMING));
        return SceneTransitionOwner(new SavedNameEntryTransition(next, save, NAME_ENTRY_CHICKEN, result));
    }
    return continuation;
}

#include FOMT_TEXT_INCLUDE(scene_poultry_farm_shop_1.cc)

PoultryShopCatalogEntry const gPoultryShopCatalog[POULTRY_PRODUCT_COUNT] = {
    { ITEM_ARTICLE_CHICKEN_FEED       , gText_PoultryShop_Empty      , 10  , gText_PoultryShop_Empty      , POULTRY_PRODUCT_FEED },
    { ITEM_TOOL_ANIMAL_MEDICINE       , gText_PoultryShop_Empty      , 1000, gText_PoultryShop_Empty      , POULTRY_PRODUCT_MEDICINE },
    { POULTRY_PRODUCT_BUY             , gText_PoultryShop_BuyChicken , 1500, gText_PoultryShop_BuyChicken , POULTRY_PRODUCT_BUY },
    { POULTRY_PRODUCT_SELL            , gText_PoultryShop_SellChicken, 0   , gText_PoultryShop_SellChicken, POULTRY_PRODUCT_SELL },
    { POULTRY_PRODUCT_SALE_ROW        , gText_PoultryShop_Empty      , 0   , gText_PoultryShop_Empty      , POULTRY_PRODUCT_SALE_ROW },
};

#include FOMT_TEXT_INCLUDE(scene_poultry_farm_shop_2.cc)
