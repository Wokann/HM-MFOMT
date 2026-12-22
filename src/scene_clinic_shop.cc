#include "decimal_text.hh"
#include "constants/food.h"
#include "constants/portraits.h"
#include "thumb_register_scope.h"
#include "font_decimal.hh"
#include "font_draw.hh"
#include "game_state_types.hh"
#include "hardware_blend.hh"
#include "shop_ui.hh"

#include "money_account.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_clinic_shop.hh"
#include "item.hh"

ClinicShopSceneCore::ClinicShopSceneCore(GameStateSaveImage * image)
    : ShopScreenCore(image)
{
    description[0] = '\0';
    phase = 0;
    has_purchased = false;
}

ClinicShopSceneCore::~ClinicShopSceneCore()
{
}

void ClinicShopSceneCore::UpdateDescription(u32 selection)
{
    Food food(gClinicCatalog[catalog[selection]].food_id);

    SetShopDescriptionText(this, food.GetDesc());
}

namespace {

enum ClinicCatalogSlot {
    Bodigizer,
    BodigizerXL,
    Turbojolt,
    TurbojoltXL,
};

enum ClinicShopPhase {
    BrowseMedicine,
    OfferMoreMedicine,
    DismissClinicNotice,
    ChooseMedicineQuantity,
    ConfirmClinicExit,
};

enum {
    HerbShippingRequirement = 50,
    PriceFirstTile = 160,
    QuantitySelectorColumn = 5,
    ClinicFadeStep = 0x889,
    ClinicNoticeComplete = 3,
};

} // namespace

void ClinicShopSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);
    catalog.PushBack(Bodigizer);
    catalog.PushBack(Turbojolt);
    if (save->farm.shipping_bin.IsDisplayEnabled(ITEM_FOOD_YELLOW_GRASS)
        && save->farm.shipping_bin.GetAmountShipped(ITEM_FOOD_YELLOW_GRASS) >= HerbShippingRequirement)
        catalog.PushBack(BodigizerXL);
    if (save->farm.shipping_bin.IsDisplayEnabled(ITEM_FOOD_ORANGE_GRASS)
        && save->farm.shipping_bin.GetAmountShipped(ITEM_FOOD_ORANGE_GRASS) >= HerbShippingRequirement)
        catalog.PushBack(TurbojoltXL);

    ShopScreenRow row;
    ClinicCatalogEntry offer;
    ClinicCatalogEntry const * selected;
    row.x = 16;
    u32 tile_row = 4;
    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    ShopScreenSprite icon(&archive);
    IndexedResourceGroupResult group;

    u32 const * item_count;
    ShopScreenList<ShopScreenRow, 40> * display_rows;
    u32 i = 0;
    if (i < catalog.Size()) {
        do {
            item_count = &catalog.count;
            display_rows = &rows;
            row.y = tile_row * 8;
            offer = gClinicCatalog[catalog[i]];
            selected = &offer;

            {
                Food preview(selected->food_id);
                u16 icon_id = preview.GetIconId();
                ResolveIndexedResourceHandle(&icon.handle, icon_id);
            }
            group = icon.handle.GetGroupData();
            row.tiles = group.tiles.GetData();
            row.palette = group.palettes.GetData();
            display_rows->PushBack(row);

            u16 * price_tile = &scroll->rows[tile_row][25];
            u32 const price = selected->price;
#if MENU_DIGIT_WIDTH == 2
            DrawDecimalTo2x2Tilemap(price, price_tile, PriceFirstTile, 0, 32);
#elif MENU_DIGIT_WIDTH == 1
            DrawDecimalTo1x2Tilemap(price, price_tile, PriceFirstTile, 0, 32);
#endif
            Fill2DGfxTilemapRect(&scroll->rows[tile_row][26], 32, 2, 2, 0, 32);
            tile_row += 2;
            ++i;
        } while (i < *item_count);
    }
    SetScrollPosition(scroll.Get(), scroll_y);
    SetScrollBottomLimit(scroll.Get(), static_cast<i16>((tile_row + 8) * 8));
    UpdateDescription(selected_row);
    GetHardwareDisplayState(&state)->SetBlendControl(BLDCNT_TGT1_ALL);

    SmartPtr<HardwareBlendObject> fade(new HardwareBlendObject(GetHardwareDisplayState(&state)));
    fade->Begin(ClinicFadeStep, 1, 1);
    GetHardwareCommandList(&state)->Append(fade.Get());
    bool closing = false;

    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        if (!fade->IsLinked()) {
            if (closing)
                return;

            switch (phase) {
            case BrowseMedicine:
                if (previous_selected_row != static_cast<i32>(selected_row))
                    UpdateDescription(selected_row);
                if (confirm_ready) {
                    offer = gClinicCatalog[catalog[selected_row]];
                    u32 price = offer.price;
                    u32 empty_hand = 0;
                    u32 capacity = 0;
                    u32 bag_space = save->farmer.rucksack.GetEmptyItemSlotCount();
                    if (save->farm.farm_house.GetFridge() != nullptr)
                        capacity = save->farm.farm_house.GetFridge()->GetAvailableSpaceFor(offer.food_id);
                    if (IsHeldItemEmpty(&save->farmer.held_item))
                        empty_hand = 1;
                    capacity += bag_space + empty_hand;

                    u32 held_count = 0;
                    u32 fridge_count = 0;
                    u32 bag_count = save->farmer.rucksack.GetAmountOfFood(offer.food_id);
                    if (save->farm.farm_house.GetFridge() != nullptr)
                        fridge_count = save->farm.farm_house.GetFridge()->GetAmountOf(offer.food_id);
                    if (!IsHeldItemEmpty(&save->farmer.held_item)
                        && save->farmer.held_item.GetKind() == HELD_ITEM_KIND_FOOD) {
                        Food held = GetHeldFood(&save->farmer.held_item);
                        bool same_food = (held.GetId() == offer.food_id);
                        if (same_food)
                            held_count = 1;
                    }

                    char owned_quantity[SHOP_QUANTITY_BUFFER_SIZE];
                    FormatMenuDecimal(bag_count + held_count + fridge_count, owned_quantity, SHOP_QUANTITY_DIGITS);

                    // Folded away before emission. The two catalog accesses keep the
                    // offer address in a high register across the stock and price checks.
                    if ((static_cast<u16>(price) >> 16) != 0) {
                        THUMB_REGISTER_SCOPE(6, {
                            if (offer.price != gClinicCatalog[catalog[selected_row]].price
                                || offer.food_id != gClinicCatalog[catalog.entries[selected_row]].food_id)
                                asm ("" : : "r"(&offer));
                        });
                    }

                    bool affordable = (save->money_account.GetBalance() >= offer.price);
                    if (affordable) {
                        if (capacity == 0) {
                            SetShopMessageText(this, gText_Clinic_InventoryFull);
                            dialog.ShowPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                            phase = OfferMoreMedicine;
                        } else {
                            // Keep capacity in a high register through quantity selection.
                            THUMB_REGISTER_SCOPE(4, quantity_selector.Configure(
                                price, capacity, QuantitySelectorColumn));
                            phase = ChooseMedicineQuantity;
                            Food medicine(offer.food_id);
                            description.Clear();
                            char const * const & name = medicine.GetName();
                            FixedStr<99> & text = (description += name);
                            text += gText_Clinic_BlankLinePair;
                            AppendShopOwnedQuantity(text, owned_quantity);
                            SetShopDescriptionText(this, description);
                        }
                    } else {
                        SetShopMessageText(this, gText_Clinic_InsufficientGold);
                        dialog.ShowPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                        phase = OfferMoreMedicine;
                    }
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    if (has_purchased)
                        SetShopMessageText(this, gText_Clinic_NoAdditionalPurchase);
                    else
                        SetShopMessageText(this, gText_Clinic_NoPurchaseRestAdvice);
                    dialog.ShowPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                    phase = ConfirmClinicExit;
                }
                previous_selected_row = selected_row;
                UpdateShopInputState(this, catalog.Size());
                break;

            case OfferMoreMedicine:
                if (dialog_state == ClinicNoticeComplete) {
                    SetShopMessageText(this, gText_Clinic_PurchaseMorePrompt);
                    dialog.ShowPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                    phase = DismissClinicNotice;
                }
                break;

            case DismissClinicNotice:
                if (dialog_state == ClinicNoticeComplete) {
                    HideUiWindowPortrait(&dialog);
                    phase = BrowseMedicine;
                    previous_selected_row = -1;
                }
                break;

            case ChooseMedicineQuantity:
                if (GetHardwarePressedKeys(&state) & A_BUTTON) {
                    u32 remaining = quantity_selector.GetQuantity();
                    bool all_delivered = true;
                    quantity_selector.Hide();
                    UpdateDescription(selected_row);
                    selected = &gClinicCatalog[catalog[selected_row]];
                    offer = *selected;
                    SubtractMoneyFromAccount(&save->money_account, offer.price * remaining);
                    DrawShopMoney(this);

                    if (IsHeldItemEmpty(&save->farmer.held_item)) {
                        --remaining;
                        SetHeldFood(&save->farmer.held_item, Food(offer.food_id));
                        all_delivered = false;
                    }
                    if (remaining != 0) {
                        u32 unplaced = save->farmer.rucksack.AddAmountOfFood(offer.food_id, remaining);
                        if (remaining > unplaced)
                            all_delivered = false;
                        if (unplaced != 0) {
                            save->farm.farm_house.GetFridge()->AddAmountOf(offer.food_id, unplaced);
                            if (all_delivered)
                                SetShopMessageText(this, gText_Clinic_Delivery);
                            else
                                SetShopMessageText(this, gText_Clinic_DeliveryPartial);
                            dialog.ShowPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                            // Delivery skips the in-person receipt but shares its phase update.
                            goto receipt;
                        }
                    }
                    SetShopMessageText(this, gText_Clinic_PurchaseComplete);
                    dialog.ShowPortrait(TALK_PORTRAIT_ELLI_HAPPY);
receipt:
                    phase = OfferMoreMedicine;
                    has_purchased = true;
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    quantity_selector.Hide();
                    UpdateDescription(selected_row);
                    phase = BrowseMedicine;
                } else if (quantity_selector.IsActive()) {
                    quantity_selector.Update();
                }
                break;

            case ConfirmClinicExit:
                if (dialog_state == ClinicNoticeComplete) {
                    if (!fade->IsLinked()) {
                        phase = BrowseMedicine;
                        closing = true;
                        i16 step = ClinicFadeStep;
                        fade->blend.End(step, 1, 1);
                        GetHardwareCommandList(&state)->Append(fade.Get());
                    }
                }
                break;
            }
        }
        UpdateShopScreenDisplay(this);
    }
}

ClinicShopScene::ClinicShopScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new ClinicShopSceneCore(image)), continuation(next)
{
}

ClinicShopScene::~ClinicShopScene()
{
}

SceneTransitionOwner ClinicShopScene::Run()
{
    core->Run();
    return continuation;
}

ClinicCatalogEntry const gClinicCatalog[] = {
    { ITEM_FOOD_BODIGIZER   , 500 },
    { ITEM_FOOD_BODIGIZER_XL, 1000 },
    { ITEM_FOOD_TURBOJOLT   , 1000 },
    { ITEM_FOOD_TURBOJOLT_XL, 2000 },
};

#include FOMT_TEXT_INCLUDE(scene_clinic_shop.cc)
