#include "decimal_text.hh"
#include "constants/calendar.h"
#include "constants/food.h"
#include "constants/portraits.h"
#include "constants/tools.h"
#include <new>
#include "font_decimal.hh"
#include "font_draw.hh"
#include "game_state_types.hh"
#include "hardware_blend.hh"
#include "shop_ui.hh"

#include "money_account.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "game_scene.hh"
#include "scene_supermarket.hh"
#include "item.hh"

SupermarketSceneCore::SupermarketSceneCore(GameStateSaveImage * image)
    : ShopScreenCore(image)
{
    description[0] = '\0';
    phase = 0;
    has_purchased = false;
}

SupermarketSceneCore::~SupermarketSceneCore()
{
}

void SupermarketSceneCore::UpdateDescription(u32 selection)
{
    Tool tool(gSupermarketCropSeedCatalog[catalog[selection]].item_id);

    SetShopDescriptionText(this, tool.GetDesc());
}


namespace {

enum SupermarketSeedSlot {
    SeedTurnip,
    SeedPotato,
    SeedCucumber,
    SeedStrawberry,
    SeedTomato,
    SeedCorn,
    SeedOnion,
    SeedPumpkin,
    SeedEggplant,
    SeedCarrot,
    SeedSweetPotato,
    SeedSpinach,
    SeedGrass,
};

enum SupermarketSeedPhase {
    BrowseSeeds,
    OfferMoreSeeds,
    DismissSeedNotice,
    ChooseSeedQuantity,
    ConfirmSeedShopExit,
};

enum {
    SeedShippingRequirement = 100,
    SeedPriceFirstTile = 160,
    QuantitySelectorColumn = 5,
    SeedShopFadeStep = 0x889,
    SeedShopNoticeComplete = 3,
};

inline void ShowSeedShopMessage(ShopScreenCore * shop, char const * text, u32 portrait)
{
    SetShopMessageText(shop, text);
    shop->dialog.ShowPortrait(portrait);
}

} // namespace

void SupermarketSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);
    ShippingBin const * shipping = &save->farm.shipping_bin;
    switch (save->clock.calendar.date.GetSeason()) {
    case SEASON_SPRING: {
        catalog.PushBack(SeedTurnip);
        catalog.PushBack(SeedPotato);
        catalog.PushBack(SeedCucumber);

        u32 crops = 0;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_TURNIP)
            && shipping->GetAmountShipped(ITEM_FOOD_TURNIP) >= SeedShippingRequirement)
            crops = 1;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_POTATO)
            && shipping->GetAmountShipped(ITEM_FOOD_POTATO) >= SeedShippingRequirement)
            ++crops;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_CUCUMBER)
            && shipping->GetAmountShipped(ITEM_FOOD_CUCUMBER) >= SeedShippingRequirement)
            ++crops;
        if (crops == 3)
            catalog.PushBack(SeedStrawberry);
        catalog.PushBack(SeedGrass);
        break;
    }
    case SEASON_SUMMER: {
        catalog.PushBack(SeedTomato);
        catalog.PushBack(SeedCorn);
        catalog.PushBack(SeedOnion);

        u32 crops = 0;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_TOMATO)
            && shipping->GetAmountShipped(ITEM_FOOD_TOMATO) >= SeedShippingRequirement)
            crops = 1;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_CORN)
            && shipping->GetAmountShipped(ITEM_FOOD_CORN) >= SeedShippingRequirement)
            ++crops;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_ONION)
            && shipping->GetAmountShipped(ITEM_FOOD_ONION) >= SeedShippingRequirement)
            ++crops;
        if (crops == 3)
            catalog.PushBack(SeedPumpkin);
        catalog.PushBack(SeedGrass);
        break;
    }
    case SEASON_FALL: {
        catalog.PushBack(SeedEggplant);
        catalog.PushBack(SeedCarrot);
        catalog.PushBack(SeedSweetPotato);

        u32 crops = 0;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_EGGPLANT)
            && shipping->GetAmountShipped(ITEM_FOOD_EGGPLANT) >= SeedShippingRequirement)
            crops = 1;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_CARROT)
            && shipping->GetAmountShipped(ITEM_FOOD_CARROT) >= SeedShippingRequirement)
            ++crops;
        if (shipping->IsDisplayEnabled(ITEM_FOOD_SWEET_POTATO)
            && shipping->GetAmountShipped(ITEM_FOOD_SWEET_POTATO) >= SeedShippingRequirement)
            ++crops;
        if (crops == 3)
            catalog.PushBack(SeedSpinach);
        catalog.PushBack(SeedGrass);
        break;
    }
    }

    ShopScreenRow icon;
    SupermarketCatalogEntry offer;
    icon.x = 16;
    i32 tile_row = 4;
    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    ShopScreenSprite preview(&archive);
    IndexedResourceGroupResult group;

    for (u32 i = 0; i < catalog.Size(); ++i) {
        icon.y = tile_row * 8;
        offer = gSupermarketCropSeedCatalog[catalog[i]];
        ShopScreenList<ShopScreenRow, 40> & entries = rows;
        Tool seed(offer.item_id);
        u16 icon_id = seed.GetIconId();
        ResolveIndexedResourceHandle(&preview.handle, icon_id);
        group = preview.handle.GetGroupData();
        icon.tiles = group.tiles.GetData();
        icon.palette = group.palettes.GetData();
        entries.PushBack(icon);
        {
            u16 * tilemap = &scroll->rows[tile_row][25];
#if defined(REGION_JP)
            DrawDecimalTo2x2Tilemap(offer.price, tilemap, SeedPriceFirstTile, 0, 32);
#elif defined(REGION_US)
            DrawDecimalTo1x2Tilemap(offer.price, tilemap, SeedPriceFirstTile, 0, 32);
#endif
        }
        u16 * tilemap = &scroll->rows[tile_row][26];
        Fill2DGfxTilemapRect(tilemap, 32, 2, 2, 0, 32);
        tile_row += 2;
    }

    SetScrollPosition(scroll.Get(), scroll_y);
    SetScrollBottomLimit(scroll.Get(), static_cast<i16>((tile_row + 8) * 8));
    UpdateDescription(selected_row);
    GetHardwareDisplayState(&state)->SetBlendControl(BLDCNT_TGT1_ALL);

    SmartPtr<HardwareBlendObject> fade(new HardwareBlendObject(GetHardwareDisplayState(&state)));
    fade->Begin(SeedShopFadeStep, 1, 1);
    GetHardwareCommandList(&state)->Append(fade.Get());
    bool closing = false;

    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        if (fade->IsLinked()) {
            UpdateShopScreenDisplay(this);
            continue;
        }
        if (closing)
            return;

        switch (phase) {
        case BrowseSeeds: {
            if (previous_selected_row != static_cast<i32>(selected_row))
                UpdateDescription(selected_row);

            if (confirm_ready) {
                offer = gSupermarketCropSeedCatalog[catalog[selected_row]];
                u32 price = offer.price;
                u32 capacity = save->farmer.rucksack.GetAvailableSpaceForTool(offer.item_id);
                capacity += save->farm.farm_house.tool_chest.GetAvailableSpaceFor(offer.item_id);
                if (save->farmer.held_tool.IsEmpty()) {
                    capacity += ToolStack::MAX_AMOUNT;
                } else {
                    Tool held = save->farmer.held_tool.GetTool();
                    bool const same_tool = (held.GetId() == offer.item_id);
                    if (same_tool)
                        capacity += ToolStack::MAX_AMOUNT - save->farmer.held_tool.GetAmount();
                }

                u32 in_rucksack = save->farmer.rucksack.GetAmountOfTool(offer.item_id);
                u32 held_count = 0;
                u32 in_chest = save->farm.farm_house.tool_chest.GetAmountOf(offer.item_id);
                if (!save->farmer.held_tool.IsEmpty()) {
                    Tool held = save->farmer.held_tool.GetTool();
                    bool const same_tool = (held.GetId() == offer.item_id);
                    if (same_tool)
                        held_count = save->farmer.held_tool.GetAmount();
                }

                char number[SHOP_QUANTITY_BUFFER_SIZE];
                FormatMenuDecimal(in_rucksack + held_count + in_chest, number, SHOP_QUANTITY_DIGITS);
                bool const can_afford = (save->money_account.GetBalance() >= offer.price);
                if (can_afford) {
                    if (capacity == 0) {
                        SetShopMessageText(this, gText_Supermarket_EquipmentCapacityFull);
                        phase = DismissSeedNotice;
                    } else {
                        quantity_selector.Configure(price, capacity, QuantitySelectorColumn);
                        phase = ChooseSeedQuantity;
                        Tool seed(offer.item_id);
                        description.Clear();
                        char const * const & name = seed.GetName();
                        FixedStr<99> & text = (description += name);
                        text += gText_Supermarket_BlankLinePair;
                        AppendShopOwnedQuantity(text, number);
                        SetShopDescriptionText(this, description);
                    }
                } else {
                    ShowSeedShopMessage(this, gText_Supermarket_InsufficientGold, TALK_PORTRAIT_JEFF_AFRAID);
                    phase = DismissSeedNotice;
                }
            } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                if (has_purchased)
                    ShowSeedShopMessage(this, gText_Supermarket_ThankYou, TALK_PORTRAIT_JEFF_NORMAL);
                else
                    ShowSeedShopMessage(this, gText_Supermarket_PurchaseConfirmation, TALK_PORTRAIT_JEFF_AFRAID);
                phase = ConfirmSeedShopExit;
            }

            previous_selected_row = selected_row;
            UpdateShopInputState(this, catalog.count);
            break;
        }

        case OfferMoreSeeds:
            if (dialog_state == SeedShopNoticeComplete) {
                ShowSeedShopMessage(this, gText_Supermarket_PurchaseMorePrompt, TALK_PORTRAIT_JEFF_NORMAL);
                phase = DismissSeedNotice;
            }
            break;

        case DismissSeedNotice:
            if (dialog_state == SeedShopNoticeComplete) {
                HideUiWindowPortrait(&dialog);
                phase = BrowseSeeds;
                previous_selected_row = -1;
            }
            break;

        case ChooseSeedQuantity:
            if (GetHardwarePressedKeys(&state) & A_BUTTON) {
                u32 amount = quantity_selector.GetQuantity();
                bool all_in_chest = true;
                quantity_selector.Hide();
                UpdateDescription(selected_row);
                offer = gSupermarketCropSeedCatalog[catalog[selected_row]];
                SubtractMoneyFromAccount(&save->money_account, offer.price * amount);
                DrawShopMoney(this);

                bool empty_hand = save->farmer.held_tool.IsEmpty();
                if (empty_hand) {
                    ToolStack * held = &save->farmer.held_tool;
                    *held = ToolStack(Tool(offer.item_id), amount);
                    // Direct handover and a fully delivered remainder share this receipt.
                    goto purchase_thanks;
                } else {
                    {
                        Tool held = save->farmer.held_tool.GetTool();
                        bool const same_tool = (held.GetId() == offer.item_id);
                        if (same_tool) {
                            u32 room = ToolStack::MAX_AMOUNT - save->farmer.held_tool.GetAmount();
                            if (amount > room) {
                                save->farmer.held_tool.AddAmount(room);
                                amount -= room;
                                if (room != 0)
                                    all_in_chest = false;
                            } else {
                                save->farmer.held_tool.AddAmount(amount);
                                amount = 0;
                            }
                        }
                    }

                    if (amount != 0) {
                        u32 remainder = save->farmer.rucksack.AddAmountOfTool(offer.item_id, amount);
                        if (amount > remainder)
                            all_in_chest = false;
                        if (remainder != 0) {
                            save->farm.farm_house.tool_chest.AddAmountOf(offer.item_id, remainder);
                            if (all_in_chest)
                                SetShopMessageText(this, gText_Supermarket_EquipmentDelivery);
                            else
                                SetShopMessageText(this, gText_Supermarket_DeliveryPartial);
                        } else {
                            goto purchase_thanks;
                        }
                    } else {
                    purchase_thanks:
                        SetShopMessageText(this, gText_Supermarket_ThankYou);
                    }
                }
                dialog.ShowPortrait(TALK_PORTRAIT_JEFF_HAPPY);
                phase = OfferMoreSeeds;
                has_purchased = true;
            } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                quantity_selector.Hide();
                phase = BrowseSeeds;
                UpdateDescription(selected_row);
            } else if (quantity_selector.IsActive()) {
                quantity_selector.Update();
            }
            break;

        case ConfirmSeedShopExit:
            if (dialog_state == SeedShopNoticeComplete && !fade->IsLinked()) {
                closing = true;
                i16 step = SeedShopFadeStep;
                fade->blend.End(step, 1, 1);
                GetHardwareCommandList(&state)->Append(fade.Get());
            }
            break;
        }
        UpdateShopScreenDisplay(this);
    }
}


SupermarketScene::SupermarketScene(SceneTransitionOwner next,
    GameStateSaveImage * image)
    : core(new SupermarketSceneCore(image)), continuation(next)
{
}

SupermarketScene::~SupermarketScene()
{
}

SceneTransitionOwner SupermarketScene::Run()
{
    core->Run();
    return continuation;
}

SupermarketPurchaseSceneCore::SupermarketPurchaseSceneCore(
    GameStateSaveImage * image, i32 item)
    : ShopScreenCore(image), item_id(item), phase(0)
{
}

SupermarketPurchaseSceneCore::~SupermarketPurchaseSceneCore()
{
}

void SupermarketPurchaseSceneCore::UpdateDescription(u32 index)
{
    Food food(gSupermarketFoodCatalog[index].item_id);
    SetShopDescriptionText(this, food.GetDesc());
}

namespace {

enum FoodPurchasePhase {
    ChooseFoodQuantity,
    ShowFoodPurchaseReceipt,
    FadeOutFoodPurchase,
};

} // namespace

void SupermarketPurchaseSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);

    ShopScreenRow row;
    row.x = 16;
    i32 tile_row = 4;
    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    ShopScreenSprite preview(&archive);
    IndexedResourceGroupResult group;
    row.y = tile_row * 8;

    SupermarketCatalogEntry offer = gSupermarketFoodCatalog[item_id];
    {
        u32 const & code = offer.item_id;
        Food food(code);
        u16 food_icon = food.GetIconId();
        ResolveIndexedResourceHandle(&preview.handle, food_icon);
    }
    group = preview.handle.GetGroupData();
    row.tiles = group.tiles.GetData();
    row.palette = group.palettes.GetData();

    rows.PushBack(row);

    {
        u16 * price_tile = &scroll->rows[tile_row][25];
#if defined(REGION_JP)
        DrawDecimalTo2x2Tilemap(offer.price, price_tile, SeedPriceFirstTile, 0, 32);
#elif defined(REGION_US)
        DrawDecimalTo1x2Tilemap(offer.price, price_tile, SeedPriceFirstTile, 0, 32);
#endif
    }
    Fill2DGfxTilemapRect(&scroll->rows[tile_row][26], 32, 2, 2, 0, 32);
    GetHardwareDisplayState(&state)->SetBlendControl(BLDCNT_TGT1_ALL);

    struct BlendCommand {
        HardwareBlendObject * object;
        // Keep the command in the completed icon return slot, as in the seed shop.
        u8 aggregate_storage[0];
    } command;
    command.object = new HardwareBlendObject(GetHardwareDisplayState(&state));
    command.object->blend.Begin(SeedShopFadeStep, 1, 1);
    GetHardwareCommandList(&state)->Append(command.object);
    bool closing = false;

    offer = gSupermarketFoodCatalog[item_id];
    u32 price = offer.price;
    u32 empty_hand = 0;
    u32 fridge_space = 0;
    u32 bag_space = save->farmer.rucksack.GetEmptyItemSlotCount();
    if (save->farm.farm_house.GetFridge() != nullptr)
        fridge_space = save->farm.farm_house.GetFridge()->GetAvailableSpaceFor(offer.item_id);
    if (IsHeldItemEmpty(&save->farmer.held_item))
        empty_hand = 1;
    u32 capacity = bag_space + empty_hand + fridge_space;
    quantity_selector.Configure(price, capacity, QuantitySelectorColumn);

    u32 held_count = 0;
    u32 fridge_count = 0;
    u32 bag_count = save->farmer.rucksack.GetAmountOfFood(offer.item_id);
    if (save->farm.farm_house.GetFridge() != nullptr)
        fridge_count = save->farm.farm_house.GetFridge()->GetAmountOf(offer.item_id);
    if (!IsHeldItemEmpty(&save->farmer.held_item)
        && save->farmer.held_item.GetKind() == HELD_ITEM_KIND_FOOD) {
        Food held = GetHeldFood(&save->farmer.held_item);
        bool same_food = (held.GetId() == offer.item_id);
        if (same_food)
            held_count = 1;
    }

    char owned_quantity[SHOP_QUANTITY_BUFFER_SIZE];
    FormatMenuDecimal(bag_count + held_count + fridge_count, owned_quantity, SHOP_QUANTITY_DIGITS);

    Food described_food(offer.item_id);
    description.Clear();
    char const * const & name = described_food.GetName();
    FixedStr<99> & text = (description += name);
    text += gText_Supermarket_BlankLinePair;
    AppendShopOwnedQuantity(text, owned_quantity);
    SetShopDescriptionText(this, description);

    HardwareBlendObject * const & fade = command.object;
    i32 receipt_phase = ShowFoodPurchaseReceipt;

    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        if (!fade->IsLinked()) {
            if (closing) {
                delete fade;
                return;
            }

            i32 * current_phase = &phase;
            switch (*current_phase) {
            case ChooseFoodQuantity:
                if (static_cast<u8>(GetHardwarePressedKeys(&state)) & A_BUTTON) {
                    u32 remaining = quantity_selector.GetQuantity();
                    bool all_delivered = true;
                    SubtractMoneyFromAccount(&save->money_account, offer.price * remaining);
                    DrawShopMoney(this);

                    if (empty_hand != 0) {
                        remaining -= empty_hand;
                        SetHeldFood(&save->farmer.held_item, Food(offer.item_id));
                        all_delivered = false;
                    }

                    u32 unplaced;
                    if (remaining != 0) {
                        // This folded-out constraint keeps the receipt registers live during
                        // allocation without adding a phase write or a runtime branch.
                        if ((static_cast<u16>(remaining) >> 16) != 0)
                            asm("" : : "l"(current_phase), "l"(receipt_phase));
                        unplaced = save->farmer.rucksack.AddAmountOfFood(offer.item_id, remaining);
                        if (remaining > unplaced)
                            all_delivered = false;
                        // Branch past the common receipt only for a refrigerator delivery.
                        if (unplaced != 0)
                            goto deliver_food;
                    }

                    SetShopMessageText(this, gText_Supermarket_ThankYou);
                    dialog.ShowPortrait(TALK_PORTRAIT_JEFF_HAPPY);
                    *current_phase = receipt_phase;
                    break;

deliver_food:
                    save->farm.farm_house.GetFridge()->AddAmountOf(offer.item_id, unplaced);
#if defined(REGION_JP)
                    char const * const full_delivery = gText_Supermarket_FoodDelivery;
                    char const * const partial_delivery = gText_Supermarket_FoodDelivery_2;
#elif defined(REGION_US)
                    char const * const full_delivery = gText_Supermarket_DeliveryPartial;
                    char const * const partial_delivery = gText_Supermarket_FoodDelivery;
#endif
                    if (all_delivered)
                        SetShopMessageText(this, full_delivery);
                    else
                        SetShopMessageText(this, partial_delivery);
                    dialog.ShowPortrait(TALK_PORTRAIT_JEFF_HAPPY);
                    phase = receipt_phase;
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    SetShopMessageText(this, gText_Supermarket_FoodPurchaseConfirmation);
                    dialog.ShowPortrait(TALK_PORTRAIT_JEFF_AFRAID);
                    *current_phase = receipt_phase;
                } else if (quantity_selector.IsActive()) {
                    quantity_selector.Update();
                }
                break;
            case ShowFoodPurchaseReceipt:
                if (dialog_state == SeedShopNoticeComplete) {
                    *current_phase = FadeOutFoodPurchase;
                    closing = true;
                    fade->blend.End(SeedShopFadeStep, 1, 1);
                    GetHardwareCommandList(&state)->Append(fade);
                }
                break;
            case FadeOutFoodPurchase:
                break;
            }
        }
        UpdateShopScreenDisplay(this);
    }
}

SupermarketPurchaseScene::SupermarketPurchaseScene(
    SceneTransitionOwner next, GameStateSaveImage * image,
    i32 item)
    : core(new SupermarketPurchaseSceneCore(image, item)),
      continuation(next)
{
}

SupermarketPurchaseScene::~SupermarketPurchaseScene()
{
}

SceneTransitionOwner SupermarketPurchaseScene::Run()
{
    core->Run();
    return continuation;
}

SupermarketCatalogEntry const gSupermarketCropSeedCatalog[] = {
    { ITEM_TOOL_SEEDS_TURNIP      , 120 },
    { ITEM_TOOL_SEEDS_POTATO      , 150 },
    { ITEM_TOOL_SEEDS_CUCUMBER    , 200 },
    { ITEM_TOOL_SEEDS_STRAWBERRY  , 150 },
    { ITEM_TOOL_SEEDS_TOMATO      , 200 },
    { ITEM_TOOL_SEEDS_CORN        , 300 },
    { ITEM_TOOL_SEEDS_ONION       , 150 },
    { ITEM_TOOL_SEEDS_PUMPKIN     , 500 },
    { ITEM_TOOL_SEEDS_EGGPLANT    , 120 },
    { ITEM_TOOL_SEEDS_CARROT      , 300 },
    { ITEM_TOOL_SEEDS_SWEET_POTATO, 300 },
    { ITEM_TOOL_SEEDS_SPINACH     , 200 },
    { ITEM_TOOL_SEEDS_GRASS       , 500 },
};

#include FOMT_TEXT_INCLUDE(scene_supermarket_1.cc)

SupermarketCatalogEntry const gSupermarketFoodCatalog[] = {
    { ITEM_FOOD_RICE_BALL               , 100 },
    { ITEM_FOOD_BREAD                   , 100 },
    { ITEM_FOOD_OIL                     , 50  },
    { ITEM_FOOD_FLOUR                   , 50  },
    { ITEM_FOOD_CURRY_POWDER            , 50  },
    { ITEM_FOOD_MUFFIN_MIX_OR_RICE_FLOUR, 100 },
    { ITEM_FOOD_CHOCOLATE               , 100 },
    { 0                                 , 0   }, // Retained zero entry; the purchase routine indexes the table directly.
};

#include FOMT_TEXT_INCLUDE(scene_supermarket_2.cc)
