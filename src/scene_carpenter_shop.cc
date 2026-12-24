#include "config.h"
#include "constants/articles.h"
#include "constants/portraits.h"
#include "constants/upgrades.h"
#include "decimal_text.hh"
#include "utility/algorithm.hh"
#include "font_decimal.hh"
#include "game_state.hh"
#include "hardware_blend_owner.hh"
#include "hardware_dma_queue.hh"
#include "world_runtime.hh"
#include "thumb_register_scope.h"
#include "shop_catalog_rows.hh"
#include "shop_ui.hh"
#include "money_account.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "game_scene.hh"
#include "scene_carpenter_shop.hh"

CarpenterShopSceneCore::CarpenterShopSceneCore(GameStateSaveImage * image)
    : ShopScreenCore(image), quantity_description(), phase(CARPENTER_SELECT_PRODUCT),
      has_purchased(false), remodel_catalog(),
      label_tiles(),
      remodel_description(gText_Carpenter_InitialPageBreak),
      lumber_bin_was_full(false)
{
}

CarpenterShopSceneCore::~CarpenterShopSceneCore()
{
}

i32 CarpenterShopSceneCore::DrawCatalog()
{
    u32 * limit;
    // Preserve the count reload after computing the range to erase.
    u32 * catalog_begin = catalog.Begin();
    u32 * catalog_end = catalog.End();
    catalog.count = static_cast<u32 volatile &>(catalog.count) - (catalog_end - catalog_begin);
    ShopScreenList<u32, SHOP_LIST_CAPACITY> * stock = &catalog;
    // The narrowed count has a zero high half. Keep the insertion base
    // separate from the capacity check until agbcp folds the offset.
    stock += static_cast<u16>(stock->count) >> 16;
    if (catalog.count < SHOP_LIST_CAPACITY) {
        u32 * destination = &stock->entries[catalog.count];
        if (destination)
            *destination = CARPENTER_BUY_LUMBER;
        ++catalog.count;
    }
    if (save->farm.GetStoredLumberCount() == Farm::MAX_STORED_LUMBER)
        catalog.PushBack(CARPENTER_BUY_GOLDEN_LUMBER);
    if (save->farm.farm_house.GetUpgradeLevel() == FARMHOUSE_UPGRADE_ORIGINAL)
        catalog.PushBack(CARPENTER_FIRST_HOUSE_EXTENSION);
    else if (save->farm.farm_house.GetUpgradeLevel() == FARMHOUSE_UPGRADE_FIRST_EXTENSION)
        catalog.PushBack(CARPENTER_SECOND_HOUSE_EXTENSION);
    else if (!save->farm.farm_house.HasBathroom())
        catalog.PushBack(CARPENTER_ADD_BATHTUB);
    if (save->farm.coop.GetUpgradeLevel() == FARM_BUILDING_STANDARD)
        catalog.PushBack(CARPENTER_EXPAND_COOP);
    if (save->farm.barn.GetUpgradeLevel() == FARM_BUILDING_STANDARD)
        catalog.PushBack(CARPENTER_EXPAND_BARN);
    if (!save->HasTownCottage())
        catalog.PushBack(CARPENTER_BUILD_TOWN_COTTAGE);
    if (save->farm.farm_house.GetUpgradeLevel() == FARMHOUSE_UPGRADE_SECOND_EXTENSION) {
        catalog.PushBack(CARPENTER_REMODEL_WINDOW);
        catalog.PushBack(CARPENTER_REMODEL_DOGHOUSE);
        catalog.PushBack(CARPENTER_REMODEL_MAILBOX);
    }

    ShopScreenRow row;
    row.x = 16;
    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    ShopScreenSprite sprite(&archive);
    IndexedResourceGroupResult group;
    i32 tile_row = 4;

    ShopScreenList<ShopScreenRow, SHOP_LIST_CAPACITY> * list = &rows;
    ShopScreenRow * const first = rows.Begin();
    ShopScreenRow * last = rows.End();
    ShopScreenRow * const stop = last;

    ShopScreenList<ShopScreenRow, SHOP_LIST_CAPACITY> * output = list;
    ShopScreenRow * current = first;
    // The same folded offset separates the row count from the traversal cursor.
    u32 const offset = static_cast<u16>(rows.count) >> 16;
    if (offset)
        list += offset;
    ShopScreenRow * it = current;
    u32 const old_count = list->Size();
    do {
        ShopScreenRow * const entry = it;
        if (entry == stop)
            break;
        entry->~ShopScreenRow();
    } while (++it != stop);
    current = first;
    list->count = old_count - (last - current);

    CarpenterCatalogEntry entry;
    u32 i = 0;
    if (i < catalog.Size()) {
        CarpenterCatalogEntry * item = &entry;
        do {
            limit = &catalog.count;
            u32 index = catalog[i];
            *item = gCarpenterCatalog[index];
            if (index <= CARPENTER_BUY_GOLDEN_LUMBER) {
                DrawMenuDecimal(item->gold_cost, &scroll->rows[tile_row][SHOP_PRICE_COLUMN],
                    SHOP_PRICE_FIRST_TILE, 0, 32);
                Fill2DGfxTilemapRect(&scroll->rows[tile_row][26], 32, 2, 2, 0, 32);
                u16 icon;
                if (catalog[i] == CARPENTER_BUY_LUMBER)
                    icon = Article(ITEM_ARTICLE_LUMBER).GetIconId();
                else
                    icon = Article(ITEM_ARTICLE_GOLDEN_LUMBER).GetIconId();

                ResolveIndexedResourceHandle(&sprite.handle, icon);
                group = sprite.handle.GetGroupData();
                row.y = tile_row * 8;
                row.tiles = group.tiles.GetData();
                row.palette = group.palettes.GetData();
                if (rows.count < SHOP_LIST_CAPACITY) {
                    ShopScreenRow * dst = &output->entries[rows.count];
                    if (dst)
                        *dst = row;
                    ++rows.count;
                }
            } else {
                u16 tile = index * CarpenterShopLabelTiles::TileCount;
                Fill2DGfxTilemapRect(&scroll->rows[tile_row][2], static_cast<u16>(tile + SHOP_LABEL_FIRST_TILE),
                    CarpenterShopLabelTiles::TileWidth, 2, 0, 32);
            }
            tile_row += 2;
            ++i;
        } while (i < *limit);
    }
    return tile_row;
}

i32 CarpenterShopSceneCore::DrawRemodelChoices(i32 category)
{
    i32 label = CARPENTER_WINDOW_WITH_SHUTTERS;
    i32 tile_row = 4;

    ClearShopCatalogRows(*this);

    switch (category) {
    case CARPENTER_REMODEL_WINDOW:
        label = CARPENTER_WINDOW_WITH_SHUTTERS;
        break;
    case CARPENTER_REMODEL_DOGHOUSE:
        label = CARPENTER_RED_DOGHOUSE;
        break;
    case CARPENTER_REMODEL_MAILBOX:
        label = CARPENTER_RED_MAILBOX;
        break;
    }
    // Keep the first tile in the same register as the list count address after clearing the rows.
    u32 tile;
    do {
        tile = label * CarpenterShopLabelTiles::TileCount + SHOP_LABEL_FIRST_TILE;
    } while (0);
    for (i32 i = 0; i < CARPENTER_REMODEL_CHOICE_COUNT; ++i) {
        Fill2DGfxTilemapRect(&scroll->rows[tile_row][2], static_cast<u16>(tile),
            CarpenterShopLabelTiles::TileWidth, 2, 0, 32);
        tile_row += 2;
        tile += CarpenterShopLabelTiles::TileCount;
    }
    return tile_row;
}

void CarpenterShopSceneCore::UpdateDescription(u32 selection)
{
    remodel_description = gText_Carpenter_RebuildRequirements;
    CarpenterCatalogEntry entry = gCarpenterCatalog[selection];
    char const * detail = entry.detail_text;
    switch (selection) {
    case CARPENTER_BUY_LUMBER: {
        Article lumber(ITEM_ARTICLE_LUMBER);
        detail = lumber.GetDesc();
        SetShopDescriptionText(this, detail);
        break;
    }
    case CARPENTER_BUY_GOLDEN_LUMBER: {
        Article golden_lumber(ITEM_ARTICLE_GOLDEN_LUMBER);
        detail = golden_lumber.GetDesc();
        SetShopDescriptionText(this, detail);
        break;
    }
    case CARPENTER_FIRST_HOUSE_EXTENSION:
    case CARPENTER_SECOND_HOUSE_EXTENSION:
    case CARPENTER_ADD_BATHTUB:
    case CARPENTER_EXPAND_COOP:
    case CARPENTER_EXPAND_BARN:
    case CARPENTER_BUILD_TOWN_COTTAGE:
    case CARPENTER_REMODEL_WINDOW:
    case CARPENTER_REMODEL_DOGHOUSE:
    case CARPENTER_REMODEL_MAILBOX:
        SetShopDescriptionText(this, detail);
        break;
    case CARPENTER_WINDOW_WITH_SHUTTERS:
    case CARPENTER_WINDOW_WITHOUT_SHUTTERS:
    case CARPENTER_ROUND_WINDOW:
    case CARPENTER_RED_DOGHOUSE:
    case CARPENTER_BLUE_DOGHOUSE:
    case CARPENTER_STRANGE_DOGHOUSE:
    case CARPENTER_RED_MAILBOX:
    case CARPENTER_BLUE_MAILBOX:
    case CARPENTER_STRANGE_MAILBOX: {
        char * const prefix = &remodel_description[0];
        // The byte-sized quotient is zero and keeps the length and copy operands separate in agbcp.
        char const * detail_for_length = detail
            + (static_cast<u8>(reinterpret_cast<unsigned long>(detail)) / 256u);
        u32 const used = strlen(prefix);
        char * const destination = prefix + used;
        u32 const remaining = FixedStr<127>::MAX_LENGTH - used;
        if (remaining != 0) {
            u32 const length = Min<u32>(strlen(detail_for_length), remaining);
            memcpy(destination, detail, length);
            destination[length] = '\0';
        }
        SetShopDescriptionText(this, remodel_description);
        break;
    }
    }
}

struct CarpenterShopSelection {
    HardwareBlendOwner fade;
    CarpenterCatalogEntry entry;

    CarpenterShopSelection(HardwareBlendObject * command) : fade(command) {}
};

static inline void RepositionCarpenterCatalog(CarpenterShopSceneCore * shop, i32 row_count)
{
    shop->scroll_y = 0;
    shop->cursor.y = SHOP_FIRST_ROW_Y;
    ResetScrollPosition(shop->scroll.Get(), shop->scroll_y);
    SetScrollBottomLimit(shop->scroll.Get(), (row_count + 8) * 8);
}

static inline void ResetRemodelRange(ShopScreenList<u32, 3> * list, u32 * first, u32 * last)
{
    u32 * end = list->End();
    if (last != end)
        copy_ptrs_inl(last, end, first, __true_type());
    // Reload the count after the range calculation, even when the entire menu is cleared.
    list->count = static_cast<u32 volatile &>(list->count) - (last - first);
}

void CarpenterShopSceneCore::Run()
{
#if defined(I18N) || defined(LANGUAGE_JP)
    char const * const cancel_prompt = gText_Carpenter_AreYouSureNow;
#elif defined(LANGUAGE_US)
    char const * const cancel_prompt = gText_Carpenter_AreYouSureNow_2;
#endif
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);

    for (u32 index = 0; index < ARRAY_COUNT(label_tiles); ++index) {
        CarpenterCatalogEntry entry = gCarpenterCatalog[index];
        DmaTransferDescriptor upload;
        label_tiles[index].Clear();
        label_tiles[index].DrawStringExt(0, 0, entry.menu_text, 0, 1);

        u32 tile = SHOP_LABEL_FIRST_TILE + index * CarpenterShopLabelTiles::TileCount;
        HardwareDmaQueue * dma = GetHardwareDmaQueue(&state);
        u32 const * data = label_tiles[index].TileData();
        // Keep the queue live separately while building the transfer.
        HardwareDmaQueue * queue = dma;
        queue->PushBack(MakeShopTransfer(upload, data, BG_VRAM_TILES[tile],
            label_tiles[index].TileBytes()));
    }

    i32 row_count = DrawCatalog();
    SetScrollPosition(scroll.Get(), scroll_y);
    SetScrollBottomLimit(scroll.Get(), (row_count + 8) * 8);
    UpdateDescription(catalog[selected_row]);

    {
        HardwareDisplayRegisterValue blend_control;
        GetHardwareDisplayState(&state)->SetBlendControl(blend_control = BLDCNT_TGT1_ALL);
    }

    CarpenterShopSelection selection(new HardwareBlendObject(GetHardwareDisplayState(&state)));
    i16 const fade_step = BLEND_STEP_NORMAL;
    selection.fade.Begin(fade_step, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&state)->Append(selection.fade.object);

    // Reuse the balance across the purchase and construction checks.
    u32 balance;
    bool finished = false;
    if (save->farm.GetStoredLumberCount() == Farm::MAX_STORED_LUMBER)
        lumber_bin_was_full = true;

    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        if (selection.fade.IsQueued()) {
            UpdateShopScreenDisplay(this);
            continue;
        }
        if (finished)
            return;

        switch (phase) {
        case CARPENTER_SELECT_PRODUCT:
            if (previous_selected_row != static_cast<i32>(selected_row))
                UpdateDescription(catalog[selected_row]);
            previous_selected_row = selected_row;
            UpdateShopInputState(this, catalog.Size());
            if (confirm_ready) {
                CarpenterCatalogEntry * current = &selection.entry;
                u32 index = catalog[selected_row];
                *current = gCarpenterCatalog[index];
                CarpenterCatalogEntry * entry = current;
                char quantity_text[SHOP_QUANTITY_BUFFER_SIZE];
                u32 space;
                GameStateSaveImage * game;

                switch (index) {
                case CARPENTER_BUY_LUMBER: {
                    game = save;
                    balance = game->money_account.GetBalance();
                    bool const insufficient = (balance < entry->gold_cost);
                    // On success, reuse the zero result for both string terminators.
                    char const terminator = insufficient ? 1 : 0;
                    if (insufficient) {
                        SetShopMessageText(this, gText_Carpenter_InsufficientGold);
                        dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                        phase = CARPENTER_CLOSE_MAIN_MESSAGE;
                    } else if (game->farm.GetStoredLumberCount() >= Farm::MAX_STORED_LUMBER) {
                        SetShopMessageText(this, gText_Carpenter_LumberBinFull);
                        phase = CARPENTER_CLOSE_MAIN_MESSAGE;
                    } else {
                        space = Farm::MAX_STORED_LUMBER - save->farm.GetStoredLumberCount();
                        quantity_selector.Configure(entry->gold_cost, space, SHOP_QUANTITY_SELECTOR_COLUMN);
                        phase = CARPENTER_CHOOSE_QUANTITY;
                        FormatMenuDecimal(save->farm.GetStoredLumberCount(), quantity_text, SHOP_QUANTITY_DIGITS);

                        quantity_description[0] = terminator;
                        FixedStr<99> & description = quantity_description;
                        char const * header = gText_Carpenter_LumberHeader;
                        u32 used = strlen(description);
                        char * end = &description[used];
                        u32 remaining = FixedStr<99>::MAX_LENGTH - used;
                        if (remaining) {
                            u32 length = Min<u32>(strlen(header), remaining);
                            memcpy(end, header, length);
                            end[length] = terminator;
                        }
                        AppendShopOwnedQuantity(description, quantity_text);
                        SetShopDescriptionText(this, quantity_description);
                    }
                    break;
                }

                case CARPENTER_BUY_GOLDEN_LUMBER: {
                    game = save;
                    balance = game->money_account.GetBalance();
                    bool const insufficient = (balance < entry->gold_cost);
                    if (insufficient) {
                        SetShopMessageText(this, gText_Carpenter_InsufficientGold);
                        dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                        phase = CARPENTER_CLOSE_MAIN_MESSAGE;
                    } else {
                        u32 shelf_space = 0;
                        u32 empty_slots = game->farmer.rucksack.GetEmptyItemSlotCount();
                        u32 held_empty = static_cast<u8>(IsHeldItemEmpty(&save->farmer.held_item)) != 0;
                        if (save->farm.farm_house.GetShelf() != nullptr)
                            shelf_space = save->farm.farm_house.GetShelf()->GetAvailableSpaceFor(
                                ITEM_ARTICLE_GOLDEN_LUMBER);
                        space = empty_slots + held_empty + shelf_space;
                        if (space == 0) {
                            SetShopMessageText(this, gText_Carpenter_EquipmentFull);
                            dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                            phase = CARPENTER_CLOSE_MAIN_MESSAGE;
                        } else {
                            quantity_selector.Configure(entry->gold_cost, space, SHOP_QUANTITY_SELECTOR_COLUMN);
                            phase = CARPENTER_CHOOSE_QUANTITY;
                            u32 held_one = 0;
                            u32 owned_shelf = 0;

                            u32 owned_pack = save->farmer.rucksack.GetAmountOfArticles(ITEM_ARTICLE_GOLDEN_LUMBER);
                            if (!IsHeldItemEmpty(&save->farmer.held_item)
                                && save->farmer.held_item.GetKind() == HELD_ITEM_KIND_ARTICLE
                                && save->farmer.held_item.GetArticle().GetId() == ITEM_ARTICLE_GOLDEN_LUMBER)
                                held_one = 1;
                            if (save->farm.farm_house.GetShelf() != nullptr)
                                owned_shelf = save->farm.farm_house.GetShelf()->GetAmountOf(ITEM_ARTICLE_GOLDEN_LUMBER);
                            FormatMenuDecimal(owned_pack + held_one + owned_shelf, quantity_text, SHOP_QUANTITY_DIGITS);

                            quantity_description.Clear();
                            FixedStr<99> & description = quantity_description;
                            description += gText_Carpenter_GoldenLumberHeader;
                            AppendShopOwnedQuantity(description, quantity_text);
                            SetShopDescriptionText(this, quantity_description);
                        }
                    }
                    break;
                }

                case CARPENTER_FIRST_HOUSE_EXTENSION:
                case CARPENTER_SECOND_HOUSE_EXTENSION:
                case CARPENTER_ADD_BATHTUB:
                case CARPENTER_EXPAND_COOP:
                case CARPENTER_EXPAND_BARN:
                case CARPENTER_BUILD_TOWN_COTTAGE:
                    if (save->npcs.gotz.GetConstruction() != Gotz::CONSTRUCTION_NONE) {
                        SetShopMessageText(this, gText_Carpenter_CannotAcceptAnotherJob);
                        dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                        phase = CARPENTER_CLOSE_MAIN_MESSAGE;
                    } else {
                        game = save;
                        balance = game->money_account.GetBalance();
                        bool const insufficient = (balance < entry->gold_cost);
                        if (insufficient) {
                            SetShopMessageText(this, gText_Carpenter_InsufficientGold);
                            dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                            phase = CARPENTER_CLOSE_MAIN_MESSAGE;
                        } else if (game->farm.GetStoredLumberCount() < entry->lumber_cost) {
                            SetShopMessageText(this, gText_Carpenter_InsufficientLumber);
                            dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                            phase = CARPENTER_CLOSE_MAIN_MESSAGE;
                        } else {
                            SetShopMessageText(this, gText_Carpenter_ThreeDayConfirmation);
                            dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                            phase = CARPENTER_OFFER_CONSTRUCTION;
                        }
                    }
                    break;

                case CARPENTER_REMODEL_WINDOW:
                    if (save->npcs.gotz.GetConstruction() != Gotz::CONSTRUCTION_NONE) {
                        SetShopMessageText(this, gText_Carpenter_CannotAcceptAnotherJob);
                        dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                        phase = CARPENTER_CLOSE_MAIN_MESSAGE;
                    } else {
                        ClearScrollBuffer(scroll.Get());
                        row_count = DrawRemodelChoices(CARPENTER_REMODEL_WINDOW);
                        RepositionCarpenterCatalog(this, row_count);
                        ResetRemodelRange(&remodel_catalog,
                            remodel_catalog.Begin(), remodel_catalog.End());
                        remodel_catalog.PushBack(CARPENTER_WINDOW_WITH_SHUTTERS);
                        remodel_catalog.PushBack(CARPENTER_WINDOW_WITHOUT_SHUTTERS);
                        remodel_catalog.PushBack(CARPENTER_ROUND_WINDOW);
                        selected_row = 0;
                        previous_selected_row = -1;
                        phase = CARPENTER_SELECT_REMODEL;
                    }
                    break;

                case CARPENTER_REMODEL_DOGHOUSE:
                    if (save->npcs.gotz.GetConstruction() != Gotz::CONSTRUCTION_NONE) {
                        SetShopMessageText(this, gText_Carpenter_CannotAcceptAnotherJob);
                        dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                        phase = CARPENTER_CLOSE_MAIN_MESSAGE;
                    } else {
                        ClearScrollBuffer(scroll.Get());
                        row_count = DrawRemodelChoices(CARPENTER_REMODEL_DOGHOUSE);
                        RepositionCarpenterCatalog(this, row_count);
                        ResetRemodelRange(&remodel_catalog,
                            remodel_catalog.Begin(), remodel_catalog.End());
                        remodel_catalog.PushBack(CARPENTER_RED_DOGHOUSE);
                        remodel_catalog.PushBack(CARPENTER_BLUE_DOGHOUSE);
                        remodel_catalog.PushBack(CARPENTER_STRANGE_DOGHOUSE);
                        selected_row = 0;
                        previous_selected_row = -1;
                        phase = CARPENTER_SELECT_REMODEL;
                    }
                    break;

                case CARPENTER_REMODEL_MAILBOX:
                    if (save->npcs.gotz.GetConstruction() != Gotz::CONSTRUCTION_NONE) {
                        SetShopMessageText(this, gText_Carpenter_CannotAcceptAnotherJob);
                        dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                        phase = CARPENTER_CLOSE_MAIN_MESSAGE;
                    } else {
                        ClearScrollBuffer(scroll.Get());
                        row_count = DrawRemodelChoices(CARPENTER_REMODEL_MAILBOX);
                        RepositionCarpenterCatalog(this, row_count);
                        ResetRemodelRange(&remodel_catalog,
                            remodel_catalog.Begin(), remodel_catalog.End());
                        remodel_catalog.PushBack(CARPENTER_RED_MAILBOX);
                        remodel_catalog.PushBack(CARPENTER_BLUE_MAILBOX);
                        remodel_catalog.PushBack(CARPENTER_STRANGE_MAILBOX);
                        selected_row = 0;
                        previous_selected_row = -1;
                        phase = CARPENTER_SELECT_REMODEL;
                    }
                    break;
                }
            } else if (static_cast<u16>(GetHardwarePressedKeys(&state) & B_BUTTON)) {
                if (has_purchased)
                    SetShopMessageText(this, gText_Carpenter_NeedAnythingElse);
                else
                    SetShopMessageText(this, gText_Carpenter_AreYouSureNow);
                dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                phase = CARPENTER_LEAVE_SHOP;
            }
            break;

        case CARPENTER_SELECT_REMODEL:
            if (previous_selected_row != static_cast<i32>(selected_row))
                UpdateDescription(remodel_catalog[selected_row]);
            previous_selected_row = selected_row;
            UpdateShopInputState(this, remodel_catalog.Size());
            if (confirm_ready) {
                bool same_style = false;

                switch (remodel_catalog[selected_row]) {
                case CARPENTER_WINDOW_WITH_SHUTTERS:
                    if (save->farm.farm_house.GetWindowStyle() == FARMHOUSE_WINDOW_STYLE_WITH_SHUTTERS)
                        same_style = true;
                    break;

                case CARPENTER_WINDOW_WITHOUT_SHUTTERS:
                    if (save->farm.farm_house.GetWindowStyle() == FARMHOUSE_WINDOW_STYLE_WITHOUT_SHUTTERS)
                        same_style = true;
                    break;

                case CARPENTER_ROUND_WINDOW:
                    if (save->farm.farm_house.GetWindowStyle() == FARMHOUSE_WINDOW_STYLE_ROUND)
                        same_style = true;
                    break;

                case CARPENTER_RED_DOGHOUSE:
                    if (save->farm.farm_house.GetDoghouseStyle() == FARMHOUSE_DOGHOUSE_STYLE_RED)
                        same_style = true;
                    break;

                case CARPENTER_BLUE_DOGHOUSE:
                    if (save->farm.farm_house.GetDoghouseStyle() == FARMHOUSE_DOGHOUSE_STYLE_BLUE)
                        same_style = true;
                    break;

                case CARPENTER_STRANGE_DOGHOUSE:
                    if (save->farm.farm_house.GetDoghouseStyle() == FARMHOUSE_DOGHOUSE_STYLE_STRANGE)
                        same_style = true;
                    break;

                case CARPENTER_RED_MAILBOX:
                    if (save->farm.farm_house.GetMailboxStyle() == FARMHOUSE_MAILBOX_STYLE_RED)
                        same_style = true;
                    break;

                case CARPENTER_BLUE_MAILBOX:
                    if (save->farm.farm_house.GetMailboxStyle() == FARMHOUSE_MAILBOX_STYLE_BLUE)
                        same_style = true;
                    break;

                case CARPENTER_STRANGE_MAILBOX:
                    if (save->farm.farm_house.GetMailboxStyle() == FARMHOUSE_MAILBOX_STYLE_STRANGE)
                        same_style = true;
                    break;
                }
                if (same_style) {
                    SetShopMessageText(this, gText_Carpenter_SameCurrentShape);
                    dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                    phase = CARPENTER_CLOSE_REMODEL_MESSAGE;
                } else {
                    CarpenterCatalogEntry * entry = &selection.entry;
                    *entry = gCarpenterCatalog[remodel_catalog[selected_row]];
                    GameStateSaveImage * game;
                    // Weight the save pointer load to keep it live through the price check.
                    THUMB_REGISTER_SCOPE(10, game = save);
                    balance = game->money_account.GetBalance();
                    bool const insufficient = (balance < entry->gold_cost);
                    if (insufficient) {
                        SetShopMessageText(this, gText_Carpenter_InsufficientGold);
                        dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                        phase = CARPENTER_CLOSE_REMODEL_MESSAGE;
                    } else if (game->farm.GetStoredLumberCount() < entry->lumber_cost) {
                        SetShopMessageText(this, gText_Carpenter_InsufficientLumber);
                        dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                        phase = CARPENTER_CLOSE_REMODEL_MESSAGE;
                    } else {
                        SetShopMessageText(this, gText_Carpenter_ThreeDayConfirmation);
                        dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                        phase = CARPENTER_OFFER_REMODEL;
                    }
                }
            } else if (static_cast<u16>(GetHardwarePressedKeys(&state) & B_BUTTON)) {
                ClearScrollBuffer(scroll.Get());
                row_count = DrawCatalog();
                RepositionCarpenterCatalog(this, row_count);
                phase = CARPENTER_SELECT_PRODUCT;
                selected_row = 0;
                previous_selected_row = -1;
            }
            break;

        case CARPENTER_CHOOSE_QUANTITY:
            if (GetHardwarePressedKeys(&state) & A_BUTTON) {
                u32 quantity = quantity_selector.GetQuantity();
                bool all_to_shelf = true;
                quantity_selector.Hide();
                CarpenterCatalogEntry * entry = &selection.entry;
                *entry = gCarpenterCatalog[catalog[selected_row]];
                SubtractMoneyFromAccount(&save->money_account, quantity * entry->gold_cost);
                DrawShopMoney(this);

                switch (catalog[selected_row]) {
                case CARPENTER_BUY_LUMBER: {
                    save->farm.AddStoredLumber(quantity);
                    SetShopMessageText(this, gText_Carpenter_StoreLumber);
                    break;
                }

                case CARPENTER_BUY_GOLDEN_LUMBER: {
                    if (IsHeldItemEmpty(&save->farmer.held_item)) {
                        SetHeldArticle(&save->farmer.held_item, Article(ITEM_ARTICLE_GOLDEN_LUMBER));
                        --quantity;
                        all_to_shelf = false;
                    }
                    u32 remaining;
                    if (quantity != 0) {
                        remaining = save->farmer.rucksack.AddAmountOfArticle(ITEM_ARTICLE_GOLDEN_LUMBER, quantity);
                        if (quantity > remaining)
                            all_to_shelf = false;
                        if (remaining != 0) {
                            save->farm.farm_house.GetShelf()->AddAmountOf(ITEM_ARTICLE_GOLDEN_LUMBER, remaining);
                            if (all_to_shelf)
                                SetShopMessageText(this, gText_Carpenter_DeliveryAll);
                            else
                                SetShopMessageText(this, gText_Carpenter_DeliverySome);
                            break;
                        }
                    }
                    SetShopMessageText(this, gText_Carpenter_PurchaseComplete);
                    break;
                }
                }
                has_purchased = true;
                dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                phase = CARPENTER_OFFER_MORE;
                if (save->farm.GetStoredLumberCount() == Farm::MAX_STORED_LUMBER && !lumber_bin_was_full) {
                    lumber_bin_was_full = true;
                    phase = CARPENTER_REBUILD_MAIN_CATALOG;
                }
            } else if (static_cast<u16>(GetHardwarePressedKeys(&state) & B_BUTTON)) {
                quantity_selector.Hide();
                phase = CARPENTER_SELECT_PRODUCT;
                UpdateDescription(catalog[selected_row]);
            } else if (quantity_selector.IsActive()) {
                quantity_selector.Update();
            }
            break;

        case CARPENTER_CLOSE_REMODEL_MESSAGE:
            if (dialog_state == UI_WINDOW_READY) {
                HideUiWindowPortrait(&dialog);
                phase = CARPENTER_SELECT_REMODEL;
                previous_selected_row = -1;
            }
            break;

        case CARPENTER_CLOSE_MAIN_MESSAGE:
            if (dialog_state == UI_WINDOW_READY) {
                HideUiWindowPortrait(&dialog);
                phase = CARPENTER_SELECT_PRODUCT;
                previous_selected_row = -1;
            }
            break;

        case CARPENTER_REBUILD_MAIN_CATALOG:
            if (dialog_state == UI_WINDOW_READY) {
                HideUiWindowPortrait(&dialog);
                phase = CARPENTER_SELECT_PRODUCT;

                ClearScrollBuffer(scroll.Get());
                row_count = DrawCatalog();
                RepositionCarpenterCatalog(this, row_count);
                selected_row = 0;
                previous_selected_row = -1;
            }
            break;

        case CARPENTER_OFFER_CONSTRUCTION:
            if (dialog_state == UI_WINDOW_READY) {
                HideUiWindowPortrait(&dialog);
                if (catalog[selected_row] == CARPENTER_BUILD_TOWN_COTTAGE)
                    SetUiWindowChoices(&dialog, gText_Carpenter_Build, gText_Carpenter_DontBuild,
                    nullptr, nullptr, nullptr, nullptr, nullptr);
                else
                    SetUiWindowChoices(&dialog, gText_Carpenter_Upgrade, gText_Carpenter_DontUpgrade,
                    nullptr, nullptr, nullptr, nullptr, nullptr);
                phase = CARPENTER_CONFIRM_CONSTRUCTION;
            }
            break;

        case CARPENTER_CONFIRM_CONSTRUCTION:
            if (dialog_state == UI_WINDOW_READY) {
                switch (dialog.GetChoiceResult()) {
                case CHOICE_OPTION_1: {
                    CarpenterCatalogEntry * entry = &selection.entry;
                    *entry = gCarpenterCatalog[catalog[selected_row]];
                    save->npcs.gotz.OrderConstruction(entry->construction);
                    SubtractMoneyFromAccount(&save->money_account, entry->gold_cost);
                    DrawShopMoney(this);
                    save->farm.SubtractStoredLumber(entry->lumber_cost);
                    if (lumber_bin_was_full) {
                        ClearScrollBuffer(scroll.Get());
                        row_count = DrawCatalog();
                        RepositionCarpenterCatalog(this, row_count);
                        selected_row = 0;
                        previous_selected_row = -1;
                        lumber_bin_was_full = false;
                    }
                    SetShopMessageText(this, gText_Carpenter_StartUpgradeTomorrow);
                    dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_HAPPY);
                    phase = CARPENTER_OFFER_MORE;
                    has_purchased = true;
                    break;
                }

                case CHOICE_OPTION_2:
                    SetShopMessageText(this, cancel_prompt);
                    dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                    phase = CARPENTER_OFFER_MORE;
                    break;
                }
            }
            break;

        case CARPENTER_OFFER_REMODEL:
            if (dialog_state == UI_WINDOW_READY) {
                HideUiWindowPortrait(&dialog);
                SetUiWindowChoices(&dialog, gText_Carpenter_Upgrade, gText_Carpenter_DontUpgrade,
                    nullptr, nullptr, nullptr, nullptr, nullptr);
                phase = CARPENTER_CONFIRM_REMODEL;
            }
            break;

        case CARPENTER_CONFIRM_REMODEL:
            if (dialog_state == UI_WINDOW_READY) {
                switch (dialog.GetChoiceResult()) {
                case CHOICE_OPTION_1: {
                    CarpenterCatalogEntry * entry = &selection.entry;
                    *entry = gCarpenterCatalog[remodel_catalog[selected_row]];
                    save->npcs.gotz.OrderConstruction(entry->construction);
                    SubtractMoneyFromAccount(&save->money_account, entry->gold_cost);
                    DrawShopMoney(this);
                    save->farm.SubtractStoredLumber(entry->lumber_cost);
                    if (lumber_bin_was_full)
                        lumber_bin_was_full = false;
                    SetShopMessageText(this, gText_Carpenter_StartUpgradeTomorrow);
                    dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_HAPPY);
                    phase = CARPENTER_REBUILD_MAIN_CATALOG;
                    has_purchased = true;
                    break;
                }

                case CHOICE_OPTION_2:
                    SetShopMessageText(this, cancel_prompt);
                    dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                    phase = CARPENTER_REBUILD_MAIN_CATALOG;
                    break;
                }
            }
            break;

        case CARPENTER_OFFER_MORE:
            if (dialog_state == UI_WINDOW_READY) {
                SetShopMessageText(this, gText_Carpenter_NeedAnythingMore);
                dialog.ShowPortrait(TALK_PORTRAIT_GOTZ_NORMAL);
                phase = CARPENTER_CLOSE_MAIN_MESSAGE;
            }
            break;

        case CARPENTER_LEAVE_SHOP:
            if (dialog_state == UI_WINDOW_READY && !selection.fade.IsQueued()) {
                phase = CARPENTER_SELECT_PRODUCT;
                finished = true;
                selection.fade.End(fade_step, BLEND_MODE_LIGHTEN, 1);
                GetHardwareCommandList(&state)->Append(selection.fade.object);
            }
            break;
        }
        UpdateShopScreenDisplay(this);
    }
}

CarpenterShopScene::CarpenterShopScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new CarpenterShopSceneCore(image)), continuation(next)
{
}

CarpenterShopScene::~CarpenterShopScene()
{
}

SceneTransitionOwner CarpenterShopScene::Run()
{
    core->Run();
    return continuation;
}

#include FOMT_TEXT_INCLUDE(scene_carpenter_shop_1.cc)

CarpenterCatalogEntry const gCarpenterCatalog[CARPENTER_PRODUCT_COUNT] = {
    { gText_Carpenter_Lumber                     , 50       , 0  , Gotz::CONSTRUCTION_NONE                   , nullptr },
    { gText_Carpenter_GoldenLumber               , 100000   , 0  , Gotz::CONSTRUCTION_NONE                   , nullptr },
    { gText_Carpenter_HouseExtension             , 3000     , 200, Gotz::CONSTRUCTION_UPGRADE_FARMHOUSE      , gText_Carpenter_HouseExtensionFirstCost },
    { gText_Carpenter_HouseExtension             , 10000    , 700, Gotz::CONSTRUCTION_UPGRADE_FARMHOUSE      , gText_Carpenter_HouseExtensionSecondCost },
    { gText_Carpenter_AddBathtub                 , 30000    , 580, Gotz::CONSTRUCTION_UPGRADE_FARMHOUSE      , gText_Carpenter_BathtubCost },
    { gText_Carpenter_ExpandChickenCoop          , 5000     , 420, Gotz::CONSTRUCTION_UPGRADE_COOP           , gText_Carpenter_ChickenCoopCost },
    { gText_Carpenter_ExpandBarn                 , 6800     , 500, Gotz::CONSTRUCTION_UPGRADE_BARN           , gText_Carpenter_BarnCost },
#if defined(BUGFIX) || defined(ROM_REGION_JP)
    { gText_Carpenter_BuildVacationHouse         , 10000000 , 999, Gotz::CONSTRUCTION_BUILD_TOWN_COTTAGE     , gText_Carpenter_VacationHouseCost },
#elif defined(ROM_REGION_US)
    { gText_Carpenter_BuildVacationHouse         , 100000000, 999, Gotz::CONSTRUCTION_BUILD_TOWN_COTTAGE     , gText_Carpenter_VacationHouseCost },
#endif
    { gText_Carpenter_RemodelWindow              , 0        , 0  , Gotz::CONSTRUCTION_NONE                   , gText_Carpenter_Rebuild },
    { gText_Carpenter_RemodelDoghouse            , 0        , 0  , Gotz::CONSTRUCTION_NONE                   , gText_Carpenter_Rebuild },
    { gText_Carpenter_RemodelMailbox             , 0        , 0  , Gotz::CONSTRUCTION_NONE                   , gText_Carpenter_Rebuild },
    { gText_Carpenter_SquareWindowWithShutters   , 25000    , 300, Gotz::CONSTRUCTION_WINDOW_WITH_SHUTTERS   , gText_Carpenter_WindowCost },
    { gText_Carpenter_SquareWindowWithoutShutters, 25000    , 300, Gotz::CONSTRUCTION_WINDOW_WITHOUT_SHUTTERS, gText_Carpenter_WindowCost },
    { gText_Carpenter_RoundWindow                , 25000    , 300, Gotz::CONSTRUCTION_ROUND_WINDOW           , gText_Carpenter_WindowCost },
    { gText_Carpenter_RedDoghouse                , 20000    , 500, Gotz::CONSTRUCTION_RED_DOGHOUSE           , gText_Carpenter_DoghouseCost },
    { gText_Carpenter_BlueDoghouse               , 20000    , 500, Gotz::CONSTRUCTION_BLUE_DOGHOUSE          , gText_Carpenter_DoghouseCost },
    { gText_Carpenter_StrangeDoghouse            , 20000    , 500, Gotz::CONSTRUCTION_STRANGE_DOGHOUSE       , gText_Carpenter_DoghouseCost },
    { gText_Carpenter_RedMailbox                 , 10000    , 200, Gotz::CONSTRUCTION_RED_MAILBOX            , gText_Carpenter_MailboxCost },
    { gText_Carpenter_BlueMailbox                , 10000    , 200, Gotz::CONSTRUCTION_BLUE_MAILBOX           , gText_Carpenter_MailboxCost },
    { gText_Carpenter_StrangeMailbox             , 10000    , 200, Gotz::CONSTRUCTION_STRANGE_MAILBOX        , gText_Carpenter_MailboxCost },
};

#include FOMT_TEXT_INCLUDE(scene_carpenter_shop_2.cc)
