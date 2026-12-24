#include "config.h"
#include "constants/articles.h"
#include "constants/calendar.h"
#include "constants/portraits.h"
#include "constants/tools.h"
#include "money_account.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "game_scene.hh"
#include "scene_won_shop.hh"
#include "item.hh"
#include "shop_ui.hh"
#include "font_decimal.hh"
#include "game_state_types.hh"
#include "time_of_day.hh"
#include "hardware_blend_owner.hh"
#include "gbaio.h"
#include "decimal_text.hh"

WonShopSceneCore::WonShopSceneCore(GameStateSaveImage * image)
    : ShopScreenCore(image)
{
    phase = WON_SHOP_PHASE_BROWSE;
    has_purchased = false;
}

WonShopSceneCore::~WonShopSceneCore()
{
}

void WonShopSceneCore::UpdateDescription(u32 selection)
{
    i32 index = catalog[selection];
    char const * text;
    bool is_article = index <= WON_SHOP_SLOT_JEWEL_OF_TRUTH;
    if (!is_article) {
        Tool tool(gWonShopCatalog[index].item_id);
        text = tool.GetDesc();
    } else {
        Article article(gWonShopCatalog[index].item_id);
        text = article.GetDesc();
    }
    SetShopDescriptionText(this, text);
}

// Pass the entry index by reference so the Thumb load uses the resolved handle.
static inline IndexedResourceGroupResult ReadShopIcon(IndexedResourceHandle const & handle, u16 const & index)
{
    return handle.resource->GetGroupData(handle.resolved_resource[index].group_index);
}

i32 WonShopSceneCore::DrawCatalog()
{
    ShopScreenRow row;
    row.x = 16;
    i32 tile_row = 4;
    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    ShopScreenSprite icon(&archive);
    IndexedResourceGroupResult group;

    ShopScreenList<ShopScreenRow, SHOP_LIST_CAPACITY> * list = &rows;
    ShopScreenRow * const first = rows.Begin();
    ShopScreenRow * const end = rows.End();
    ShopScreenRow * finish = end;
    ShopScreenRow * current = first;
    // The high half of a narrowed count is zero. This folded range swap keeps
    // the list base, original end and destruction cursor distinct in agbcp.
    u32 const offset = static_cast<u16>(rows.count) >> 16;
    if (offset) {
        current += finish - current;
        finish = first;
        list += offset;
    }
    ShopScreenRow * cursor = current;
    u32 const count = list->Size();
    ScrollState * scroll_buffer = scroll.Get();
    do {
        ShopScreenRow * const entry = cursor;
        if (entry == finish)
            break;
        entry->~ShopScreenRow();
    } while (++cursor != finish);
    current = first;
    list->count = count - (end - current);
    ClearScrollBuffer(scroll_buffer);

    u32 index = 0;
    u32 const * limit = &catalog.count;
    if (index < *limit) {
        // Rebind the count inside the loop so agbcp keeps the group return slot local to the lookup.
        limit = nullptr;
        u32 const * catalog_count = &catalog.count;
        u8 tool_storage[sizeof(Tool)];
        u8 article_storage[sizeof(Article)];
        // Take both addresses before the catalog copy to place the byte-sized previews first on the stack.
        void * preview = tool_storage;
        preview = article_storage;
        preview = nullptr;
        WonShopCatalogEntry entry_storage;
        // Keep one address for the catalog copy, icon preview and price load.
        WonShopCatalogEntry & entry = entry_storage;
        u32 const * item_index = catalog.Begin();
        IndexedResourceHandle * handle = &icon.handle;

        do {
            limit = &catalog.count;
            row.y = tile_row * 8;
            i32 kind = *item_index;
            entry = gWonShopCatalog[kind];
            bool const is_article = (kind <= WON_SHOP_SLOT_JEWEL_OF_TRUTH);
            u16 icon_id;
            if (!is_article) {
                preview = tool_storage;
                new (preview) Tool(entry.item_id);
                icon_id = static_cast<Tool *>(preview)->GetIconId();
            } else {
                preview = article_storage;
                new (preview) Article(entry.item_id);
                icon_id = static_cast<Article *>(preview)->GetIconId();
            }
            // The identity test folds away after preventing early hoisting of the icon lookup address.
            if (limit == &catalog.count) {
                ResolveIndexedResourceHandle(handle, icon_id);
                group = ReadShopIcon(icon.handle, handle->current_entry_index);
                row.tiles = group.tiles.GetData();
                row.palette = group.palettes.GetData();
                rows.PushBack(row);
            }

            DrawMenuDecimal(entry.price, &scroll->rows[tile_row][SHOP_PRICE_COLUMN], SHOP_PRICE_FIRST_TILE, 0, 32);
            Fill2DGfxTilemapRect(&scroll->rows[tile_row][26], 32, 2, 2, 0, 32);
            tile_row += 2;
            ++item_index;
            ++index;
        } while (index < *catalog_count);
    }
    return tile_row;
}

void WonShopSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);

    bool sell_ball = true;
    if (save->clock.calendar.GetYear(200) == 1) {
        i32 const season = save->clock.calendar.date.GetSeason();
        if (season <= SEASON_SUMMER)
            sell_ball = false;
    }
    if (save->farmer.HasDogBall())
        sell_ball = false;
    if (sell_ball)
        catalog.PushBack(WON_SHOP_SLOT_BALL);

    bool sell_frisbee = true;
    if (save->clock.calendar.GetYear(200) == 1) {
        i32 const season = save->clock.calendar.date.GetSeason();
        if (season <= SEASON_SUMMER)
            sell_frisbee = false;
    }
    if (!IsHeldItemEmpty(&save->farmer.held_item)
        && save->farmer.held_item.GetKind() == HELD_ITEM_KIND_ARTICLE
        && save->farmer.held_item.GetArticle().GetId() == ITEM_ARTICLE_FRISBEE)
        sell_frisbee = false;
    if (save->farmer.rucksack.GetFirstSlotWithArticle(ITEM_ARTICLE_FRISBEE) != RUCKSACK_SLOT_NOT_FOUND)
        sell_frisbee = false;
    if (save->farm.farm_house.GetShelf() != nullptr
        && save->farm.farm_house.GetShelf()->GetFirstSlotWith(ITEM_ARTICLE_FRISBEE) != -1)
        sell_frisbee = false;
    if (sell_frisbee)
        catalog.PushBack(WON_SHOP_SLOT_FRISBEE);

    bool sell_jewel = save->farm.farm_house.GetShelf() != nullptr;
    if (save->event_state.jewel_of_truth_purchased_from_won)
        sell_jewel = false;
    if (sell_jewel)
        catalog.PushBack(WON_SHOP_SLOT_JEWEL_OF_TRUTH);
    catalog.PushBack(WON_SHOP_SLOT_CABBAGE_SEEDS);
    catalog.PushBack(WON_SHOP_SLOT_PINEAPPLE_SEEDS);
    catalog.PushBack(WON_SHOP_SLOT_GREEN_PEPPER_SEEDS);
    catalog.PushBack(WON_SHOP_SLOT_MOON_DROP_SEEDS);
    catalog.PushBack(WON_SHOP_SLOT_PINK_CAT_SEEDS);
    catalog.PushBack(WON_SHOP_SLOT_MAGIC_SEEDS);
    catalog.PushBack(WON_SHOP_SLOT_TOY_FLOWER_SEEDS);

    i32 rows_end = DrawCatalog();
    SetScrollPosition(scroll.Get(), scroll_y);
    SetScrollBottomLimit(scroll.Get(), (rows_end + 8) * 8);
    UpdateDescription(selected_row);

    {
        HardwareDisplayRegisterValue control;
        GetHardwareDisplayState(&state)->SetBlendControl(control = BLDCNT_TGT1_ALL);
    }
    HardwareBlendOwner fade(new HardwareBlendObject(
        GetHardwareDisplayState(&state)));
    const i16 fade_step = BLEND_STEP_NORMAL;
    fade.Begin(fade_step, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&state)->Append(fade.object);

    bool leaving = false;
    WonShopCatalogEntry entry;
    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        if (!fade.IsQueued()) {
            if (leaving)
                return;
            switch (phase) {
            case WON_SHOP_PHASE_BROWSE: {
                if (previous_selected_row != static_cast<i32>(selected_row))
                    UpdateDescription(selected_row);
                if (confirm_ready) {
                    i32 index = catalog[selected_row];
                    entry = gWonShopCatalog[index];
                    u32 price = entry.price;
                    u32 available;
                    u32 hand_tool_available = 0;
                    u32 hand_article_available = 0;
                    u32 shelf_available = 0;
                    u32 hand_amount = 0;
                    char owned[SHOP_QUANTITY_BUFFER_SIZE];
                    Rucksack * const bag = &save->farmer.rucksack;
                    bool const article_selected = (index <= WON_SHOP_SLOT_JEWEL_OF_TRUTH);
                    if (!article_selected) {
                        u32 bag_available = bag->GetAvailableSpaceForTool(entry.item_id);
                        available = save->farm.farm_house.tool_chest.GetAvailableSpaceFor(entry.item_id);
                        if (save->farmer.held_tool.IsEmpty())
                            hand_tool_available = ToolStack::MAX_AMOUNT;
                        else {
                            Tool tool = save->farmer.held_tool.GetTool();
                            bool const same_tool = (tool.GetId() == static_cast<i32>(entry.item_id));
                            if (same_tool)
                                hand_tool_available = ToolStack::MAX_AMOUNT - save->farmer.held_tool.GetAmount();
                        }
                        available = bag_available + available + hand_tool_available;
                        if (available == 0) {
                            SetShopMessageText(this, gText_WonShop_ToolCapacityFull);
                            dialog.ShowPortrait(TALK_PORTRAIT_WON_ANGRY);
                            phase = WON_SHOP_PHASE_RETURN_AFTER_MESSAGE;
                        }
                        u32 bag_amount = save->farmer.rucksack.GetAmountOfTool(entry.item_id);
                        u32 chest_amount = save->farm.farm_house.tool_chest.GetAmountOf(entry.item_id);
                        if (!save->farmer.held_tool.IsEmpty()
                            && save->farmer.held_tool.GetTool().GetId() == static_cast<i32>(entry.item_id))
                            hand_amount = save->farmer.held_tool.GetAmount();
                        FormatMenuDecimal(bag_amount + hand_amount + chest_amount, owned, SHOP_QUANTITY_DIGITS);
                    } else {
                        u32 bag_available = bag->GetEmptyItemSlotCount();
                        if (save->farm.farm_house.GetShelf() != nullptr)
                            shelf_available = save->farm.farm_house.GetShelf()->GetAvailableSpaceFor(entry.item_id);
                        if (IsHeldItemEmpty(&save->farmer.held_item))
                            hand_article_available = 1;
                        available = bag_available + shelf_available + hand_article_available;
                        if (available == 0) {
                            SetShopMessageText(this, gText_WonShop_ItemCapacityFull);
                            dialog.ShowPortrait(TALK_PORTRAIT_WON_ANGRY);
                            phase = WON_SHOP_PHASE_RETURN_AFTER_MESSAGE;
                        }
                    }
                    MoneyAccount * account = &save->money_account;
                    u32 const balance = account->GetBalance();
                    bool const can_afford = (balance >= entry.price);
                    if (can_afford) {
                        if (available != 0) {
                            i32 current_index = catalog[selected_row];
                            bool const is_article = (current_index <= WON_SHOP_SLOT_JEWEL_OF_TRUTH);
                            if (!is_article) {
                                quantity_selector.Configure(price, available, SHOP_QUANTITY_SELECTOR_COLUMN);
                                phase = WON_SHOP_PHASE_CHOOSE_QUANTITY;
                                Tool tool(entry.item_id);
                                description.Clear();
                                char const * const & name = tool.GetName();
                                FixedStr<99> & text = (description += name);
                                text += gText_WonShop_BlankLinePair;
                                AppendShopOwnedQuantity(text, owned);
                                SetShopDescriptionText(this, description);
                            } else {
                                u32 quantity = 1;
                                bool all_delivered = true;
                                SubtractMoneyFromAccount(account, entry.price);
                                DrawShopMoney(this);
                                if (entry.item_id == ITEM_ARTICLE_BALL)
                                    save->farmer.MarkDogBallOwned();
                                if (IsHeldItemEmpty(&save->farmer.held_item)) {
                                    quantity = 0;
                                    SetHeldArticle(&save->farmer.held_item, Article(entry.item_id));
                                    all_delivered = false;
                                }
                                if (quantity != 0) {
                                    u32 unplaced = save->farmer.rucksack.AddAmountOfArticle(entry.item_id, quantity);
                                    if (quantity > unplaced)
                                        all_delivered = false;
                                    quantity = unplaced;
                                }
                                if (quantity != 0) {
                                    save->farm.farm_house.GetShelf()->AddAmountOf(entry.item_id, quantity);
                                    if (all_delivered)
                                        SetShopMessageText(this, gText_WonShop_Delivery);
                                    else
                                        SetShopMessageText(this, gText_WonShop_DeliveryMultiple);

                                } else {
                                    SetShopMessageText(this, gText_WonShop_PurchaseComplete);
                                }
                                dialog.ShowPortrait(TALK_PORTRAIT_WON_HAPPY);
                                phase = WON_SHOP_PHASE_AFTER_PURCHASE;
                                if (catalog[selected_row] == WON_SHOP_SLOT_JEWEL_OF_TRUTH) {
                                    ++save->event_state.jewels_of_truth_found_count;
                                    save->event_state.jewel_of_truth_purchased_from_won = 1;
                                }
                                if (catalog[selected_row] <= WON_SHOP_SLOT_JEWEL_OF_TRUTH) {
                                    catalog.Erase(&catalog[selected_row]);
                                    rows_end = DrawCatalog();
                                    SetScrollBottomLimit(scroll.Get(), (rows_end + 8) * 8);
                                    i16 position = scroll->position;
                                    UploadScrollBufferRows(scroll.Get(), position / 8, (position + 256) / 8);
                                }
                                has_purchased = true;
                            }
                        }
                    } else {
                        SetShopMessageText(this, gText_WonShop_InsufficientGold);
                        dialog.ShowPortrait(TALK_PORTRAIT_WON_ANGRY);
                        phase = WON_SHOP_PHASE_RETURN_AFTER_MESSAGE;
                    }
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    if (has_purchased) {
                        SetShopMessageText(this, gText_WonShop_PurchaseMorePrompt);
                        dialog.ShowPortrait(TALK_PORTRAIT_WON_HAPPY);
                    } else {
                        SetShopMessageText(this, gText_WonShop_NoPurchase);
                        dialog.ShowPortrait(TALK_PORTRAIT_WON_ANGRY);
                    }
                    phase = WON_SHOP_PHASE_LEAVE_AFTER_MESSAGE;
                }
                previous_selected_row = selected_row;
                UpdateShopInputState(this, catalog.Size());
                break;
            }
            case WON_SHOP_PHASE_AFTER_PURCHASE:
                if (dialog_state == UI_WINDOW_READY) {
                    SetShopMessageText(this, gText_WonShop_NoAdditionalPurchase);
                    dialog.ShowPortrait(TALK_PORTRAIT_WON_NORMAL);
                    phase = WON_SHOP_PHASE_RETURN_AFTER_MESSAGE;
                }
                break;
            case WON_SHOP_PHASE_RETURN_AFTER_MESSAGE:
                if (dialog_state == UI_WINDOW_READY) {
                    HideUiWindowPortrait(&dialog);
                    phase = WON_SHOP_PHASE_BROWSE;
                    previous_selected_row = -1;
                }
                break;
            case WON_SHOP_PHASE_CHOOSE_QUANTITY: {
                if (GetHardwarePressedKeys(&state) & A_BUTTON) {
                    u32 quantity = quantity_selector.GetQuantity();
                    bool all_delivered = true;
                    quantity_selector.Hide();
                    UpdateDescription(selected_row);
                    entry = gWonShopCatalog[catalog[selected_row]];
                    MoneyAccount * const account = &save->money_account;
                    SubtractMoneyFromAccount(account, entry.price * quantity);
                    DrawShopMoney(this);
                    if (save->farmer.held_tool.IsEmpty()) {
                        save->farmer.held_tool = ToolStack(Tool(entry.item_id), quantity);
                        quantity = 0;
                    } else if (save->farmer.held_tool.GetTool().GetId() == static_cast<i32>(entry.item_id)) {
                        u32 available = ToolStack::MAX_AMOUNT - save->farmer.held_tool.GetAmount();
                        if (quantity > available) {
                            save->farmer.held_tool.AddAmount(available);
                            quantity -= available;
                            if (available != 0)
                                all_delivered = false;
                        } else {
                            save->farmer.held_tool.AddAmount(quantity);
                            quantity = 0;
                        }
                    }
                    if (quantity != 0) {
                        u32 unplaced = save->farmer.rucksack.AddAmountOfTool(entry.item_id, quantity);
                        if (quantity > unplaced)
                            all_delivered = false;
                        quantity = unplaced;
                    }
                    if (quantity != 0) {
                        save->farm.farm_house.tool_chest.AddAmountOf(entry.item_id, quantity);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        char const * const full_delivery = gText_WonShop_Delivery_2;
                        char const * const partial_delivery = gText_WonShop_DeliveryMultiple_2;
#elif defined(REGION_US)
                        char const * const full_delivery = gText_WonShop_Delivery;
                        char const * const partial_delivery = gText_WonShop_DeliveryMultiple;
#endif
                        if (all_delivered)
                            SetShopMessageText(this, full_delivery);
                        else
                            SetShopMessageText(this, partial_delivery);
                    } else {
                        SetShopMessageText(this, gText_WonShop_PurchaseComplete);
                    }
                    dialog.ShowPortrait(TALK_PORTRAIT_WON_HAPPY);
                    phase = WON_SHOP_PHASE_AFTER_PURCHASE;
                    has_purchased = true;
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    quantity_selector.Hide();
                    phase = WON_SHOP_PHASE_BROWSE;
                    UpdateDescription(selected_row);
                } else if (quantity_selector.IsActive()) {
                    quantity_selector.Update();
                }
                break;
            }
            case WON_SHOP_PHASE_LEAVE_AFTER_MESSAGE:
                if (dialog_state == UI_WINDOW_READY && !fade.IsQueued()) {
                    phase = WON_SHOP_PHASE_BROWSE;
                    leaving = true;
                    fade.End(fade_step, BLEND_MODE_LIGHTEN, 1);
                    GetHardwareCommandList(&state)->Append(fade.object);
                }
                break;
            }
        }
        UpdateShopScreenDisplay(this);
    }
}

WonShopScene::WonShopScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new WonShopSceneCore(image)), continuation(next)
{
}

WonShopScene::~WonShopScene()
{
}

SceneTransitionOwner WonShopScene::Run()
{
    core->Run();
    return continuation;
}

bool WonShopSceneCore::IsArticle(i32 index) const
{
    return index <= WON_SHOP_SLOT_JEWEL_OF_TRUTH;
}

WonShopCatalogEntry const gWonShopCatalog[WON_SHOP_SLOT_COUNT] = {
    { ITEM_ARTICLE_BALL           , 100   },
    { ITEM_ARTICLE_FRISBEE        , 5000  },
    { ITEM_ARTICLE_JEWEL_OF_TRUTH , 50000 },
    { ITEM_TOOL_SEEDS_CABBAGE     , 500   },
    { ITEM_TOOL_SEEDS_PINEAPPLE   , 1000  },
    { ITEM_TOOL_SEEDS_GREEN_PEPPER, 150   },
    { ITEM_TOOL_SEEDS_MOON_DROP   , 500   },
    { ITEM_TOOL_SEEDS_PINK_CAT    , 300   },
    { ITEM_TOOL_SEEDS_MAGIC       , 600   },
    { ITEM_TOOL_SEEDS_TOY_FLOWER  , 400   },
};

#include FOMT_TEXT_INCLUDE(scene_won_shop.cc)
