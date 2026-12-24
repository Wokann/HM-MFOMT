#include "constants/articles.h"
#include "constants/blacksmith.h"
#include "constants/entities.h"
#include "constants/maps.h"
#include "constants/portraits.h"
#include "constants/tools.h"
#include "constants/upgrades.h"
#include "font_decimal.hh"
#include "gbaio.h"
#include "hardware_blend_owner.hh"
#include "money_account.hh"
#include "rucksack.hh"
#include "prelude.h"
#include <new>
#include "scene_blacksmith_shop.hh"
#include "game_state_types.hh"
#include "farm.hh"
#include "shop_catalog_rows.hh"
#include "shop_ui.hh"
#include "item.hh"
#include "game_menu_panels.hh"
#include "hardware_dma_queue.hh"
#include "font_draw.hh"

inline BlacksmithShopResultTransition::BlacksmithShopResultTransition(
    SceneTransitionOwner next, GameStateSaveImage * image, u8 has_purchased)
    : continuation(next), save(image), has_purchased(has_purchased)
{
}

static inline bool ComputeBlacksmithHasPurchased(u8 input, u32 order_price)
{
    bool has = true;
    if (input == 0)
        has = (order_price != 0);
    return has;
}

BlacksmithShopSceneCore::BlacksmithShopSceneCore(
    GameStateSaveImage * image, u8 input,
    u32 tool_id, u32 ore_id, u32 order_price, u32 work_days)
    : ShopScreenCore(image),
      phase(order_price ? BLACKSMITH_PLACE_UPGRADE_ORDER : BLACKSMITH_BROWSE),
      has_purchased(ComputeBlacksmithHasPurchased(input, order_price)),
      label_tiles(), tool_id(tool_id), ore_id(ore_id),
      order_price(order_price), work_days(work_days)
{
}

BlacksmithShopSceneCore::~BlacksmithShopSceneCore()
{
}

void BlacksmithShopSceneCore::AppendResourceRow(u32 resource_id, i32 x, i32 y, void const * data)
{
    ShopScreenRow row;
    row.x = x;
    row.y = y;
    IndexedResourceArchive archive(data);
    ShopScreenSprite sprite(&archive);
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    ResolveIndexedResourceHandle(&sprite.handle, resource_id);
    group = sprite.handle.GetGroupData();
    row.tiles = group.tiles.GetData();
    row.palette = group.palettes.GetData();
    rows.PushBack(row);
}

void BlacksmithShopSceneCore::DrawToolIcon(u32 tool_id, u32 tile_x, u32 tile_y)
{
    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    ShopScreenSprite sprite(&archive);
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    IndexedResourceHandle & handle = sprite.handle;
    Tool tool(tool_id);
    ResolveIndexedResourceHandle(&handle, tool.GetIconId());
    group = handle.GetGroupData();
    u32 first_tile = 0x30C + tile_x * 2;
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&this->state),
        group.tiles.GetData(), BG_VRAM_TILES[first_tile],
        4 * TILE_SIZE_4BPP);
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&this->state),
        group.palettes.GetData(), BG_PLTT_BANKS[1 + (tile_x >> 1)], PLTT_SIZE_4BPP);
    Fill2DGfxTilemapRect(&scroll->rows[tile_y][tile_x],
        static_cast<u16>(first_tile), 2, 2, static_cast<u16>((tile_x >> 1) + 1), 32);
}

// Keep the label stride ahead of the member offset for the text draw.
static inline BlacksmithShopLabelTiles * GetCatalogLabel(BlacksmithShopSceneCore * shop, u32 slot, u32 offset)
{
    uptr address = slot * sizeof(BlacksmithShopLabelTiles) + reinterpret_cast<uptr>(shop);
    return reinterpret_cast<BlacksmithShopLabelTiles *>(address + offset);
}

void BlacksmithShopSceneCore::DrawCatalog()
{
    u32 row = 4;
    u32 const label_column = 4;
    u32 const upgrade_column = 2;
    u32 const label_width = BlacksmithShopLabelTiles::TileWidth;
    u32 const label_height = 2;
    u32 const map_stride = 32;
    u32 const price_column = SHOP_PRICE_COLUMN;
    u32 const icon_column = 26;
    u32 const price_tile = SHOP_PRICE_FIRST_TILE;
    u32 const icon_tile = 0x20;
    u32 offset = offsetof(BlacksmithShopSceneCore, label_tiles);

    ClearScrollBuffer(scroll.Get());

    ClearShopCatalogRows(*this);

    for (u32 index = 0; index < catalog.Size(); row += label_height, ++index) {
        u32 & selected = catalog[index];
        BlacksmithCatalogEntry entry = gBlacksmithCatalog[selected];
        u32 first_tile = SHOP_LABEL_FIRST_TILE + selected * BlacksmithShopLabelTiles::TileCount;
        if (entry.entry_kind == BLACKSMITH_ENTRY_TOOL) {
            DrawMenuDecimal(entry.price, &scroll->rows[row][price_column],
                price_tile, 0, map_stride);
            Fill2DGfxTilemapRect(&scroll->rows[row][icon_column], icon_tile, 2, 2, 0, map_stride);
        } else {
            label_tiles[selected].Clear();

            BlacksmithShopLabelTiles * label = GetCatalogLabel(this, selected, offset);
            char const * text = entry.menu_text;
            u32 foreground = 1;
            label->DrawStringExt(0, 0, text, 0, foreground);

            HardwareDmaQueue * dma = GetHardwareDmaQueue(&state);
            u32 const * data = label_tiles[selected].TileData();
            HardwareDmaQueue * queue = dma;
            DmaTransferDescriptor upload;
            // Keep the source live through setup and pass the stack descriptor to both queue paths.
            do {
                upload.SetCopy(data, BG_VRAM_TILES[first_tile],
                    label_tiles[selected].TileBytes());
            } while (0);
            DmaTransferDescriptor const * descriptor = &upload;
            queue->PushBack(*descriptor);

            if (entry.entry_kind == BLACKSMITH_ENTRY_UPGRADE)
                Fill2DGfxTilemapRect(&scroll->rows[row][upgrade_column],
                    static_cast<u16>(first_tile), label_width, label_height, 0, map_stride);
            else
                Fill2DGfxTilemapRect(&scroll->rows[row][label_column],
                    static_cast<u16>(first_tile), label_width, label_height, 0, map_stride);
        }

        switch (entry.entry_kind) {
        case BLACKSMITH_ENTRY_TOOL: {
            Tool tool(entry.selection_id);
            AppendResourceRow(tool.GetIconId(), 16, row * 8, &gCommonIndexedResourceArchive);
            break;
        }
        case BLACKSMITH_ENTRY_ARTICLE: {
            Article article(entry.selection_id);
            AppendResourceRow(article.GetIconId(), 16, row * 8, &gCommonIndexedResourceArchive);
            break;
        }
        case BLACKSMITH_ENTRY_MAKER:
            if (entry.selection_id == BLACKSMITH_SLOT_MAYONNAISE_MAKER)
                AppendResourceRow(0, 16, row * 8, &gBlacksmithMayonnaiseMakerArchive);
            if (entry.selection_id == BLACKSMITH_SLOT_CHEESE_MAKER)
                AppendResourceRow(0, 16, row * 8, &gBlacksmithCheeseMakerArchive);
            if (entry.selection_id == BLACKSMITH_SLOT_YARN_MAKER)
                AppendResourceRow(0, 16, row * 8, &gBlacksmithYarnMakerArchive);
            break;
        case BLACKSMITH_ENTRY_UPGRADE:
            DrawToolIcon(ITEM_TOOL_SICKLE_IRON, 2, row);
            DrawToolIcon(ITEM_TOOL_HOE_IRON, 4, row);
            DrawToolIcon(ITEM_TOOL_AXE_IRON, 6, row);
            DrawToolIcon(ITEM_TOOL_HAMMER_IRON, 8, row);
            DrawToolIcon(ITEM_TOOL_WATERING_CAN_IRON, 10, row);
            DrawToolIcon(ITEM_TOOL_FISHING_ROD_IRON, 12, row);
            break;
        }
    }
    scroll_y = 0;
    cursor.y = SHOP_FIRST_ROW_Y;
    ResetScrollPosition(scroll.Get(), static_cast<i16>(scroll_y));
    SetScrollBottomLimit(scroll.Get(), static_cast<i16>((row + 8) * 8));
}

void BlacksmithShopSceneCore::PrepareCraftOrder(u32 ore, u32 price)
{
    // The missing-ore branch skips the balance check.
    bool insufficient_funds;
    bool held_ore = false;
    if (save->farmer.rucksack.GetFirstSlotWithArticle(ore) == RUCKSACK_SLOT_NOT_FOUND) {
        if (!IsHeldItemEmpty(&save->farmer.held_item)
            && save->farmer.held_item.GetKind() == HELD_ITEM_KIND_ARTICLE
            && save->farmer.held_item.GetArticle().GetId() == ore)
            held_ore = true;
        if (!held_ore)
            goto missing_ore;
    }
    insufficient_funds = (price > save->money_account.GetBalance());
    if (insufficient_funds) {
        if (ore == ITEM_ARTICLE_ADAMANTITE)
            SetShopMessageText(this, gText_Blacksmith_InsufficientGoldAdamantite);
        else
            SetShopMessageText(this, gText_Blacksmith_InsufficientGoldOrichalc);
        dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
        phase = BLACKSMITH_PROMPT_MORE_KEEP_PORTRAIT;
    } else {
        ore_id = ore;
        if (ore == ITEM_ARTICLE_ADAMANTITE) {
            work_days = BLACKSMITH_MAKER_WORK_DAYS;
            order_price = price;
            SetShopMessageText(this, gText_Blacksmith_MakerFiveDays);
        } else {
            work_days = BLACKSMITH_ACCESSORY_WORK_DAYS;
            order_price = price;
            SetShopMessageText(this, gText_Blacksmith_MakerOneDay);
        }
        dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_HAPPY);
        phase = BLACKSMITH_OFFER_CRAFT_ORDER;
    }
    return;
missing_ore:
    if (ore == ITEM_ARTICLE_ADAMANTITE)
        SetShopMessageText(this, gText_Blacksmith_InsufficientOreAdamantite);
    else
        SetShopMessageText(this, gText_Blacksmith_InsufficientOreOrichalc);
    dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
    phase = BLACKSMITH_PROMPT_MORE_RESET_PORTRAIT;
}

void BlacksmithShopSceneCore::UpdateDescription(u32 selection)
{
    BlacksmithCatalogEntry entry = gBlacksmithCatalog[selection];
    switch (entry.entry_kind)
    {
    case BLACKSMITH_ENTRY_TOOL:
    {
        Tool tool(gBlacksmithCatalog[selection].selection_id);
        SetShopDescriptionText(this, tool.GetDesc());
        break;
    }
    case BLACKSMITH_ENTRY_UPGRADE:
    case BLACKSMITH_ENTRY_ARTICLE:
    case BLACKSMITH_ENTRY_MAKER:
        SetShopDescriptionText(this, entry.detail_text);
        break;
    }
}

bool BlacksmithShopSceneCore::IsToolUnowned(u32 tool_id) const
{
    bool unowned = true;

    if (save->farm.farm_house.tool_chest.GetFirstSlotWith(tool_id) != (u32)-1)
        unowned = false;
    else if (save->farmer.rucksack.GetFirstSlotWithTool(tool_id) != RUCKSACK_SLOT_NOT_FOUND)
        unowned = false;

    if (!save->farmer.held_tool.IsEmpty())
    {
        if (save->farmer.held_tool.GetTool().GetId() == tool_id)
            unowned = false;
    }

    return unowned;
}

u32 BlacksmithShopSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);

    catalog.PushBack(BLACKSMITH_SLOT_TOOL_UPGRADE);
    if (IsToolUnowned(ITEM_TOOL_BRUSH))
        catalog.PushBack(BLACKSMITH_SLOT_BRUSH);
    if (IsToolUnowned(ITEM_TOOL_MILKER))
        catalog.PushBack(BLACKSMITH_SLOT_MILKER);
    if (IsToolUnowned(ITEM_TOOL_CLIPPERS))
        catalog.PushBack(BLACKSMITH_SLOT_CLIPPERS);
    if (save->farm.coop.GetUpgradeLevel() != FARM_BUILDING_STANDARD && !save->farm.coop.HasMayonnaiseMaker())
        catalog.PushBack(BLACKSMITH_SLOT_MAYONNAISE_MAKER);
    if (save->farm.barn.GetUpgradeLevel() != FARM_BUILDING_STANDARD) {
        if (!save->farm.barn.HasCheeseMaker())
            catalog.PushBack(BLACKSMITH_SLOT_CHEESE_MAKER);
        if (!save->farm.barn.HasYarnMaker())
            catalog.PushBack(BLACKSMITH_SLOT_YARN_MAKER);
    }
    catalog.PushBack(BLACKSMITH_SLOT_NECKLACE);
    catalog.PushBack(BLACKSMITH_SLOT_EARRINGS);
    catalog.PushBack(BLACKSMITH_SLOT_BRACELET);
    catalog.PushBack(BLACKSMITH_SLOT_BROOCH);
    DrawCatalog();
    UpdateDescription(catalog[selected_row]);

    BlacksmithCatalogEntry entry;
    HardwareDisplayRegisterValue control;
    GetHardwareDisplayState(&state)->SetBlendControl(control = BLDCNT_TGT1_ALL);
    HardwareBlendOwner fade(new HardwareBlendObject(GetHardwareDisplayState(&state)));
    const i16 fade_step = BLEND_STEP_NORMAL;
    fade.Begin(fade_step, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&state)->Append(fade.object);

    bool leaving = false;
    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        if (!fade.object->IsLinked()) {
            if (leaving)
                return 0;
            switch (phase) {
            case BLACKSMITH_BROWSE:
                if (previous_selected_row != static_cast<i32>(selected_row))
                    UpdateDescription(catalog[selected_row]);
                if (confirm_ready) {
                    u32 selection = catalog[selected_row];
                    entry = gBlacksmithCatalog[selection];
                    switch (selection) {
                    case BLACKSMITH_SLOT_TOOL_UPGRADE:
                        SetShopMessageText(this, gText_Blacksmith_SelectToolAndOre);
                        dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                        phase = BLACKSMITH_CHECK_UPGRADE_ITEMS;
                        break;
                    case BLACKSMITH_SLOT_BRUSH:
                    case BLACKSMITH_SLOT_MILKER:
                    case BLACKSMITH_SLOT_CLIPPERS: {
                        bool const insufficient_funds = (entry.price > save->money_account.GetBalance());
                        if (insufficient_funds) {
                            SetShopMessageText(this, gText_Blacksmith_InsufficientGold);
                            dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                            phase = BLACKSMITH_RETURN_TO_CATALOG;
                        } else {
                            u32 bag_space = save->farmer.rucksack.GetAvailableSpaceForTool(entry.selection_id);
                            u32 hand_space = save->farmer.held_tool.IsEmpty() != 0;
                            u32 chest_space = save->farm.farm_house.tool_chest.GetAvailableSpaceFor(entry.selection_id);
                            if (bag_space + hand_space + chest_space == 0) {
                                dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                SetShopMessageText(this, gText_Blacksmith_EquipmentFull);
                                phase = BLACKSMITH_RETURN_TO_CATALOG;
                            } else {
                                phase = BLACKSMITH_BUY_TOOL;
                            }
                        }
                        break;
                    }
                    case BLACKSMITH_SLOT_MAYONNAISE_MAKER:
                    case BLACKSMITH_SLOT_CHEESE_MAKER:
                    case BLACKSMITH_SLOT_YARN_MAKER:
                        PrepareCraftOrder(ITEM_ARTICLE_ADAMANTITE, entry.price);
                        break;
                    case BLACKSMITH_SLOT_NECKLACE:
                    case BLACKSMITH_SLOT_EARRINGS:
                    case BLACKSMITH_SLOT_BRACELET:
                    case BLACKSMITH_SLOT_BROOCH:
                        PrepareCraftOrder(ITEM_ARTICLE_ORICHALC, entry.price);
                        break;
                    }
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state) & B_BUTTON)) {
                    if (has_purchased)
                        SetShopMessageText(this, gText_Blacksmith_NeedAnythingElse);
                    else
                        SetShopMessageText(this, gText_Blacksmith_NothingElse);
                    dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                    phase = BLACKSMITH_CLOSE_SHOP;
                }
                previous_selected_row = selected_row;
                UpdateShopInputState(this, catalog.Size());
                break;
            case BLACKSMITH_BUY_TOOL: {
                entry = gBlacksmithCatalog[catalog[selected_row]];
                save->npcs.AddBlacksmithPurchases(1);
                SubtractMoneyFromAccount(&save->money_account, entry.price);
                DrawShopMoney(this);
                if (save->farmer.held_tool.IsEmpty()) {
                    // The blend write is complete. Its halfword slot now holds the purchased tool.
                    ToolStack & hand = save->farmer.held_tool;
                    ToolStack * purchase = reinterpret_cast<ToolStack *>(&control);
                    new (purchase) ToolStack(Tool(entry.selection_id), 1);
                    hand = *purchase;
                    SetShopMessageText(this, gText_Blacksmith_PurchaseComplete);
                } else if (save->farmer.rucksack.GetAvailableSpaceForTool(entry.selection_id) != 0) {
                    save->farmer.rucksack.AddAmountOfTool(entry.selection_id, 1);
                    SetShopMessageText(this, gText_Blacksmith_PurchaseComplete);
                } else {
                    save->farm.farm_house.tool_chest.AddAmountOf(entry.selection_id, 1);
                    SetShopMessageText(this, gText_Blacksmith_Delivery);
                }
                dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_HAPPY);
                catalog.Erase(&catalog[selected_row]);
                DrawCatalog();
                has_purchased = true;
                selected_row = 0;
                previous_selected_row = -1;
                phase = BLACKSMITH_PROMPT_MORE_RESET_PORTRAIT;
                break;
            }
            case BLACKSMITH_PROMPT_MORE_RESET_PORTRAIT:
                if (dialog_state == UI_WINDOW_READY) {
                    SetShopMessageText(this, gText_Blacksmith_PurchaseMore);
                    dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                    phase = BLACKSMITH_RETURN_TO_CATALOG;
                }
                break;
            case BLACKSMITH_PROMPT_MORE_KEEP_PORTRAIT:
                if (dialog_state == UI_WINDOW_READY) {
                    SetShopMessageText(this, gText_Blacksmith_PurchaseMore);
                    phase = BLACKSMITH_RETURN_TO_CATALOG;
                }
                break;
            case BLACKSMITH_RETURN_TO_CATALOG:
                if (dialog_state == UI_WINDOW_READY) {
                    HideUiWindowPortrait(&dialog);
                    phase = BLACKSMITH_BROWSE;
                    previous_selected_row = -1;
                }
                break;
            case BLACKSMITH_OFFER_CRAFT_ORDER:
                if (dialog_state == UI_WINDOW_READY) {
                    SetUiWindowChoices(&dialog, gText_Blacksmith_MakeIt,
                        gText_Blacksmith_DontMakeIt, nullptr, nullptr, nullptr, nullptr, nullptr);
                    HideUiWindowPortrait(&dialog);
                    phase = BLACKSMITH_READ_CRAFT_CHOICE;
                }
                break;
            case BLACKSMITH_READ_CRAFT_CHOICE:
                if (dialog_state == UI_WINDOW_READY) {
                    switch (dialog.GetChoiceResult()) {
                    case CHOICE_OPTION_1:
                        SetShopMessageText(this, gText_Blacksmith_StartWork);
                        dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                        switch (catalog[selected_row]) {
                        case BLACKSMITH_SLOT_MAYONNAISE_MAKER:
                            save->npcs.saibara.PlaceOrder(BLACKSMITH_ORDER_MAYONNAISE_MAKER, work_days);
                            break;
                        case BLACKSMITH_SLOT_CHEESE_MAKER:
                            save->npcs.saibara.PlaceOrder(BLACKSMITH_ORDER_CHEESE_MAKER, work_days);
                            break;
                        case BLACKSMITH_SLOT_YARN_MAKER:
                            save->npcs.saibara.PlaceOrder(BLACKSMITH_ORDER_YARN_MAKER, work_days);
                            break;
                        case BLACKSMITH_SLOT_NECKLACE:
                            save->npcs.saibara.PlaceOrder(BLACKSMITH_ORDER_NECKLACE, work_days);
                            break;
                        case BLACKSMITH_SLOT_EARRINGS:
                            save->npcs.saibara.PlaceOrder(BLACKSMITH_ORDER_EARRINGS, work_days);
                            break;
                        case BLACKSMITH_SLOT_BRACELET:
                            save->npcs.saibara.PlaceOrder(BLACKSMITH_ORDER_BRACELET, work_days);
                            break;
                        case BLACKSMITH_SLOT_BROOCH:
                            save->npcs.saibara.PlaceOrder(BLACKSMITH_ORDER_BROOCH, work_days);
                            break;
                        }
                        phase = BLACKSMITH_FINISH_ORDER;
                        has_purchased = true;
                        break;
                    case CHOICE_OPTION_2:
                        SetShopMessageText(this, gText_Blacksmith_CannotChangeMind);
                        dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                        phase = BLACKSMITH_PROMPT_MORE_KEEP_PORTRAIT;
                        break;
                    }
                }
                break;
            case BLACKSMITH_UNUSED_PHASE:
                break;
            case BLACKSMITH_CHECK_UPGRADE_ITEMS: {
                if (dialog_state != UI_WINDOW_READY)
                    break;
                if (save->farmer.held_tool.IsEmpty()
                    || save->farmer.held_tool.GetTool().GetId() > ITEM_TOOL_FISHING_ROD_MYTHIC) {
                    u32 slot = 0;
                    for (; slot < save->farmer.rucksack.GetSize(); ++slot) {
                        if (!save->farmer.rucksack.GetToolAt(slot).IsEmpty()
                            && save->farmer.rucksack.GetToolAt(slot).GetTool().GetId() <= ITEM_TOOL_FISHING_ROD_MYTHIC)
                            break;
                    }
                    if (slot == save->farmer.rucksack.GetSize()) {
                        SetShopMessageText(this, gText_Blacksmith_NoToolToUpgrade);
                        dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                        phase = BLACKSMITH_RETURN_TO_CATALOG;
                        break;
                    }
                }
                if (!IsHeldItemEmpty(&save->farmer.held_item)
                    && save->farmer.held_item.GetKind() == HELD_ITEM_KIND_ARTICLE) {
                    bool const needs_ore = save->farmer.held_item.GetArticle().GetId() != ITEM_ARTICLE_COPPER
                        && save->farmer.held_item.GetArticle().GetId() != ITEM_ARTICLE_SILVER
                        && save->farmer.held_item.GetArticle().GetId() != ITEM_ARTICLE_GOLD
                        && save->farmer.held_item.GetArticle().GetId() != ITEM_ARTICLE_MYSTRILE
                        && save->farmer.held_item.GetArticle().GetId() != ITEM_ARTICLE_MYTHIC_STONE;
                    // Jump directly to the fade so the held-ore test needs no extra search flag.
                    if (!needs_ore)
                        goto open_upgrade_menu;
                }
                {
                    u32 slot = 0;
                    for (; slot < save->farmer.rucksack.GetSize(); ++slot) {
                        if (save->farmer.rucksack.GetItemAt(slot).GetArticle().GetId() == ITEM_ARTICLE_COPPER
                            || save->farmer.rucksack.GetItemAt(slot).GetArticle().GetId() == ITEM_ARTICLE_SILVER
                            || save->farmer.rucksack.GetItemAt(slot).GetArticle().GetId() == ITEM_ARTICLE_GOLD
                            || save->farmer.rucksack.GetItemAt(slot).GetArticle().GetId() == ITEM_ARTICLE_MYSTRILE
                            || save->farmer.rucksack.GetItemAt(slot).GetArticle().GetId() == ITEM_ARTICLE_MYTHIC_STONE)
                            break;
                    }
                    if (slot == save->farmer.rucksack.GetSize()) {
                        SetShopMessageText(this, gText_Blacksmith_NoOreToUpgrade);
                        dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                        phase = BLACKSMITH_RETURN_TO_CATALOG;
                        break;
                    }
                }

            open_upgrade_menu:
                HardwareBlendObject * blend = fade.object;
                i32 step = fade_step;
                blend->blend.End(step, BLEND_MODE_LIGHTEN, 1);
                GetHardwareCommandList(&state)->Append(fade.object);
                phase = BLACKSMITH_OPEN_UPGRADE_MENU;
                break;
            }
            case BLACKSMITH_PLACE_UPGRADE_ORDER: {
                u32 kind = tool_id >> Tool::KIND_SHIFT;
                BlacksmithUpgradeTier tier;
                switch (ore_id) {
                case ITEM_ARTICLE_COPPER:
                    tier = BLACKSMITH_TIER_COPPER;
                    break;
                case ITEM_ARTICLE_SILVER:
                    tier = BLACKSMITH_TIER_SILVER;
                    break;
                case ITEM_ARTICLE_GOLD:
                    tier = BLACKSMITH_TIER_GOLD;
                    break;
                case ITEM_ARTICLE_MYSTRILE:
                    tier = BLACKSMITH_TIER_MYSTRILE;
                    break;
                case ITEM_ARTICLE_MYTHIC_STONE:
                    tier = BLACKSMITH_TIER_MYTHIC;
                    break;
                default:
                    tier = BLACKSMITH_TIER_COPPER;
                    break;
                }
                u32 order = kind * BLACKSMITH_TIER_COUNT + tier + BLACKSMITH_ORDER_SICKLE_COPPER;
                save->npcs.saibara.PlaceOrder(order, work_days);
                u32 farmer_tool = Farmer::TOOL_SLOT_SICKLE;
                // Re-read the tool kind after placing the order.
                switch (tool_id >> Tool::KIND_SHIFT) {
                case ITEM_TOOL_KIND_SICKLE:
                    farmer_tool = Farmer::TOOL_SLOT_SICKLE;
                    break;
                case ITEM_TOOL_KIND_HOE:
                    farmer_tool = Farmer::TOOL_SLOT_HOE;
                    break;
                case ITEM_TOOL_KIND_AXE:
                    farmer_tool = Farmer::TOOL_SLOT_AXE;
                    break;
                case ITEM_TOOL_KIND_HAMMER:
                    farmer_tool = Farmer::TOOL_SLOT_HAMMER;
                    break;
                case ITEM_TOOL_KIND_WATERING_CAN:
                    farmer_tool = Farmer::TOOL_SLOT_WATERING_CAN;
                    break;
                case ITEM_TOOL_KIND_FISHING_ROD:
                    farmer_tool = Farmer::TOOL_SLOT_FISHING_ROD;
                    break;
                }
                if ((tool_id & Tool::LEVEL_MASK) == ITEM_TOOL_LEVEL_IRON)
                    SetPendingToolUpgradeLevel(GetMutableFarmerToolLevel(save->farmer, farmer_tool), tier + 1);
                phase = BLACKSMITH_FINISH_ORDER;
                break;
            }
            case BLACKSMITH_FINISH_ORDER: {
                bool use_held = false;
                if (!IsHeldItemEmpty(&save->farmer.held_item)
                    && save->farmer.held_item.GetKind() == HELD_ITEM_KIND_ARTICLE) {
                    if (save->farmer.held_item.GetArticle().GetId() == static_cast<i32>(ore_id))
                        use_held = true;
                }
                if (use_held) {
                    ClearHeldItem(&save->farmer.held_item);
                } else {
                    u32 slot = save->farmer.rucksack.GetFirstSlotWithArticle(ore_id);
                    save->farmer.rucksack.GetItemAt(slot) = RucksackItem();
                }
                save->npcs.AddBlacksmithPurchases(1);
                SubtractMoneyFromAccount(&save->money_account, order_price);
                DrawShopMoney(this);
                SetFarmerLocation(save->farmer,
                    ActorLocation(Location(MAP_SOUTH_SIDE_TOWN, 296, 120), FACING_DOWN));
                SetShopMessageText(this, gText_Blacksmith_StartWork);
                dialog.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                phase = BLACKSMITH_CLOSE_SHOP;
                break;
            }
            case BLACKSMITH_CLOSE_SHOP:
                if (dialog_state == UI_WINDOW_READY && !fade.object->IsLinked()) {
                    leaving = true;
                    fade.End(fade_step, BLEND_MODE_LIGHTEN, 1);
                    GetHardwareCommandList(&state)->Append(fade.object);
                }
                break;
            case BLACKSMITH_OPEN_UPGRADE_MENU:
                if (!fade.object->IsLinked()) {
                    if (has_purchased)
                        return 2;
                    return 1;
                }
                break;
            }
        }
        UpdateShopScreenDisplay(this);
    }
}

BlacksmithShopScene::BlacksmithShopScene(SceneTransitionOwner next,
    GameStateSaveImage * image, u8 input, u32 tool_id, u32 ore_id, u32 order_price, u32 work_days)
    : core(new BlacksmithShopSceneCore(image, input, tool_id, ore_id, order_price, work_days)),
      continuation(next), tool_id(tool_id), ore_id(ore_id),
      order_price(order_price), work_days(work_days), save(image)
{
}

BlacksmithShopScene::~BlacksmithShopScene()
{
}

SceneTransitionOwner BlacksmithShopScene::Run()
{
    u32 result = core->Run();
    if (result == 0)
        return continuation;
    if (result == 1)
        return SceneTransitionOwner(new BlacksmithShopResultTransition(continuation, save, 0));
    return SceneTransitionOwner(new BlacksmithShopResultTransition(continuation, save, 1));
}

// Menu labels precede the catalog in the original ROM.
#include FOMT_TEXT_INCLUDE(scene_blacksmith_shop_1.cc)

BlacksmithCatalogEntry const gBlacksmithCatalog[] = {
    { BLACKSMITH_SLOT_TOOL_UPGRADE, gText_Blacksmith_ToolUpgradeMenuLabel, 0,
        BLACKSMITH_ENTRY_UPGRADE, gText_Blacksmith_ToolUpgradeTitle },
    { ITEM_TOOL_BRUSH, gText_Blacksmith_Empty, 800,
        BLACKSMITH_ENTRY_TOOL, gText_Blacksmith_Empty },
    { ITEM_TOOL_MILKER, gText_Blacksmith_Empty, 2000,
        BLACKSMITH_ENTRY_TOOL, gText_Blacksmith_Empty },
    { ITEM_TOOL_CLIPPERS, gText_Blacksmith_Empty, 1800,
        BLACKSMITH_ENTRY_TOOL, gText_Blacksmith_Empty },
    { BLACKSMITH_SLOT_MAYONNAISE_MAKER, gText_Blacksmith_MakeMayonnaiseMaker, 20000,
        BLACKSMITH_ENTRY_MAKER, gText_Blacksmith_CostAdamantite },
    { BLACKSMITH_SLOT_CHEESE_MAKER, gText_Blacksmith_MakeCheeseMaker, 20000,
        BLACKSMITH_ENTRY_MAKER, gText_Blacksmith_CostAdamantite },
    { BLACKSMITH_SLOT_YARN_MAKER, gText_Blacksmith_MakeYarnMaker, 20000,
        BLACKSMITH_ENTRY_MAKER, gText_Blacksmith_CostAdamantite },
    { ITEM_ARTICLE_NECKLACE, gText_Blacksmith_MakeNecklace, 1000,
        BLACKSMITH_ENTRY_ARTICLE, gText_Blacksmith_CostOrichalc },
    { ITEM_ARTICLE_EARRINGS, gText_Blacksmith_MakeEarrings, 1000,
        BLACKSMITH_ENTRY_ARTICLE, gText_Blacksmith_CostOrichalc },
    { ITEM_ARTICLE_BRACELET, gText_Blacksmith_MakeBracelet, 1000,
        BLACKSMITH_ENTRY_ARTICLE, gText_Blacksmith_CostOrichalc },
    { ITEM_ARTICLE_BROOCH, gText_Blacksmith_MakeBroach, 1000,
        BLACKSMITH_ENTRY_ARTICLE, gText_Blacksmith_CostOrichalc },
};

#include FOMT_TEXT_INCLUDE(scene_blacksmith_shop_2.cc)
