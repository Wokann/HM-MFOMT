#include "config.h"
#include "constants/food.h"
#include "constants/portraits.h"
#include "decimal_text.hh"
#include "font_decimal.hh"
#include "font_draw.hh"
#include "game_menu_panels.hh"
#include "game_state_types.hh"
#include "hardware_blend.hh"
#include "item.hh"
#include "money_account.hh"
#include "prelude.h"
#include "scene_winery_shop.hh"
#include "shop_ui.hh"
#include "thumb_register_scope.h"

WineryShopSceneCore::WineryShopSceneCore(GameStateSaveImage * image)
    : ShopScreenCore(image), phase(WINERY_SHOP_PHASE_BROWSE_CATALOG), has_purchased(false), description()
{
}

WineryShopSceneCore::~WineryShopSceneCore()
{
}

void WineryShopSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);
    catalog.PushBack(WINERY_SHOP_SLOT_WINE);
    catalog.PushBack(WINERY_SHOP_SLOT_GRAPE_JUICE);

    ShopScreenRow row;
    row.x = 16;
    u32 tile_y = 4;
    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    ShopScreenSprite sprite(&archive);
    IndexedResourceGroupResult group;

    // The food preview, display halfword and fade pointer occupy the same slot in turn.
    typedef HardwareBlendObject * BlendPointer;
    u8 storage[sizeof(BlendPointer)] ALIGN(4);
    WineryShopCatalogEntry entry;
    WineryShopCatalogEntry const * selection;

    u32 i = 0;
    if (i < catalog.Size()) {
        u32 const * count;
        ShopScreenList<ShopScreenRow, SHOP_LIST_CAPACITY> * list;
        do {
            count = &catalog.count;
            list = &rows;
            row.y = tile_y * 8;

            entry = gWineryShopCatalog[catalog[i]];
            selection = &entry;

            IndexedResourceHandle * handle = &sprite.handle;
            // Reload the preview from its slot after construction to preserve the call sequence.
            new (storage) Food(selection->food_id);
            Food const * preview = reinterpret_cast<Food *>(storage);
            ResolveIndexedResourceHandle(handle, preview->GetIconId());
            group = handle->GetGroupData();
            row.tiles = group.tiles.GetData();
            row.palette = group.palettes.GetData();
            list->PushBack(row);

            u16 * price_tile = &scroll->rows[tile_y][SHOP_PRICE_COLUMN];
            u32 const price = entry.price;
            DrawMenuDecimal(price, price_tile, SHOP_PRICE_FIRST_TILE, 0, 32);
            Fill2DGfxTilemapRect(&scroll->rows[tile_y][26], 32, 2, 2, 0, 32);
            tile_y += 2;
            ++i;
        } while (i < *count);
    }

    SetScrollPosition(scroll.Get(), scroll_y);
    SetScrollBottomLimit(scroll.Get(), (tile_y + 8) * 8);
    {
        new (storage) Food(gWineryShopCatalog[catalog[selected_row]].food_id);
        SetShopDescriptionText(this, reinterpret_cast<Food *>(storage)->GetDesc());
    }

    HardwareDisplayState * display = GetHardwareDisplayState(&state);
    HardwareDisplayRegisterValue * control = new (storage) HardwareDisplayRegisterValue;
    display->SetBlendControl(*control = BLDCNT_TGT1_ALL);

    HardwareBlendObject * fade = new HardwareBlendObject(GetHardwareDisplayState(&state));
    BlendPointer * owner = new (storage) BlendPointer(fade);
    fade->blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&state)->Append(*owner);

    bool exiting = false;
    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        // Reload the owner from the shared slot after each frame update.
        HardwareBlendObject * active = *reinterpret_cast<BlendPointer *>(storage);
        if (!active->IsLinked()) {
            if (exiting) {
                delete active;
                return;
            }

            switch (phase) {
            case WINERY_SHOP_PHASE_BROWSE_CATALOG:
                if (previous_selected_row != selected_row) {
                    SetShopDescriptionText(this,
                        Food(gWineryShopCatalog[catalog[selected_row]].food_id).GetDesc());
                }

                if (confirm_ready) {
                    entry = gWineryShopCatalog[catalog[selected_row]];

                    u32 price = entry.price;
                    u32 available;
                    u32 held_space = 0;
                    u32 fridge_space = 0;
                    u32 bag_space = save->farmer.rucksack.GetEmptyItemSlotCount();

                    Fridge * fridge = save->farm.farm_house.GetFridge();
                    selection = &entry;
                    if (fridge != nullptr)
                        fridge_space = save->farm.farm_house.GetFridge()->GetAvailableSpaceFor(entry.food_id);
                    if (IsHeldItemEmpty(&save->farmer.held_item))
                        held_space = 1;
                    available = bag_space + held_space + fridge_space;

                    bool const affordable = (save->money_account.GetBalance() >= selection->price);
                    if (affordable) {
                        if (available == 0) {
                            SetShopMessageText(this, gText_WineryShop_InventoryFull);
                            dialog.ShowPortrait(TALK_PORTRAIT_MANNA_AFRAID);
                            phase = WINERY_SHOP_PHASE_RETURN_AFTER_MESSAGE;
                        } else {
                            u32 held_amount = 0;
                            u32 fridge_amount = 0;
                            u32 bag_amount = save->farmer.rucksack.GetAmountOfFood(selection->food_id);
                            if (save->farm.farm_house.GetFridge() != nullptr)
                                fridge_amount = save->farm.farm_house.GetFridge()->GetAmountOf(selection->food_id);
                            if (!IsHeldItemEmpty(&save->farmer.held_item)
                                && save->farmer.held_item.GetKind() == HELD_ITEM_KIND_FOOD
                                && GetHeldFood(&save->farmer.held_item).GetId() == selection->food_id)
                                held_amount = 1;

                            char amount[SHOP_QUANTITY_BUFFER_SIZE];
                            FormatMenuDecimal(bag_amount + held_amount + fridge_amount, amount, SHOP_QUANTITY_DIGITS);

                            Food selected(entry.food_id);
                            description.Clear();
                            char const * const & name = selected.GetName();
                            FixedStr<99> & text = (description += name);
                            text += gText_WineryShop_BlankLinePair;
                            AppendShopOwnedQuantity(text, amount);
                            SetShopDescriptionText(this, description);

                            quantity_selector.Configure(price, available, SHOP_QUANTITY_SELECTOR_COLUMN);
                            phase = WINERY_SHOP_PHASE_CHOOSE_QUANTITY;
                        }
                    } else {
                        SetShopMessageText(this, gText_WineryShop_InsufficientGold);
                        dialog.ShowPortrait(TALK_PORTRAIT_MANNA_HAPPY);
                        phase = WINERY_SHOP_PHASE_RETURN_AFTER_MESSAGE;
                    }
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    if (has_purchased)
                        SetShopMessageText(this, gText_WineryShop_ReturnCustomer);
                    else
                        SetShopMessageText(this, gText_WineryShop_NoPurchase);
                    dialog.ShowPortrait(TALK_PORTRAIT_MANNA_HAPPY);
                    phase = WINERY_SHOP_PHASE_LEAVE_AFTER_MESSAGE;
                }
                previous_selected_row = selected_row;
                UpdateShopInputState(this, catalog.Size());
                break;

            case WINERY_SHOP_PHASE_RETURN_AFTER_MESSAGE:
                if (dialog_state == UI_WINDOW_READY) {
                    HideUiWindowPortrait(&dialog);
                    phase = WINERY_SHOP_PHASE_BROWSE_CATALOG;
                    previous_selected_row = -1;
                }
                break;

            case WINERY_SHOP_PHASE_CHOOSE_QUANTITY:
                if (GetHardwarePressedKeys(&state) & A_BUTTON) {
                    u32 quantity = quantity_selector.GetQuantity();
                    quantity_selector.Hide();
                    entry = gWineryShopCatalog[catalog[selected_row]];
                    SubtractMoneyFromAccount(&save->money_account, entry.price * quantity);
                    DrawShopMoney(this);

                    bool carried = false;
                    if (IsHeldItemEmpty(&save->farmer.held_item)) {
                        --quantity;
                        SetHeldFood(&save->farmer.held_item, Food(entry.food_id));
                        carried = true;
                    }

                    if (quantity != 0) {
                        u32 remainder = save->farmer.rucksack.AddAmountOfFood(entry.food_id, quantity);
                        if (quantity != remainder)
                            carried = true;
                        if (remainder != 0) {
                            save->farm.farm_house.GetFridge()->AddAmountOf(entry.food_id, remainder);
                            // The original English releases use one message for both delivery cases.
                            if (carried)
                                SetShopMessageText(this, gText_WineryShop_Delivery);
                            else
#if defined(BUGFIX) || defined(LANGUAGE_JP)
                                SetShopMessageText(this, gText_WineryShop_Delivery_2);
#elif defined(LANGUAGE_US)
                                SetShopMessageText(this, gText_WineryShop_Delivery);
#endif
                            // Share one portrait update without moving the delivery branch past the message pool.
                            goto show_purchase;
                        }
                    }
                    SetShopMessageText(this, gText_WineryShop_PurchaseComplete);

                show_purchase:
                    dialog.ShowPortrait(TALK_PORTRAIT_MANNA_HAPPY);
                    phase = WINERY_SHOP_PHASE_AFTER_PURCHASE;
                    has_purchased = true;
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    quantity_selector.Hide();
                    phase = WINERY_SHOP_PHASE_BROWSE_CATALOG;
                    previous_selected_row = -1;
                } else if (quantity_selector.IsActive())
                    quantity_selector.Update();
                break;

            case WINERY_SHOP_PHASE_AFTER_PURCHASE:
                if (dialog_state == UI_WINDOW_READY) {
                    SetShopMessageText(this, gText_WineryShop_PurchaseMorePrompt);
                    dialog.ShowPortrait(TALK_PORTRAIT_MANNA_HAPPY);
                    phase = WINERY_SHOP_PHASE_RETURN_AFTER_MESSAGE;
                }
                break;

            case WINERY_SHOP_PHASE_LEAVE_AFTER_MESSAGE:
                if (dialog_state == UI_WINDOW_READY) {
                    // Keep the slot address across the final fade and queue calls.
                    BlendPointer * slot = reinterpret_cast<BlendPointer *>(storage);
                    HardwareBlendObject * closing = *slot;
                    if (closing->IsLinked())
                        break;

                    exiting = true;
                    // Load the fade step before preparing the two mode arguments.
                    u32 step = BLEND_STEP_NORMAL;
                    closing->blend.End(step, BLEND_MODE_LIGHTEN, 1);
                    GetHardwareCommandList(&state)->Append(*slot);
                }
                break;
            }
        }
        UpdateShopScreenDisplay(this);
    }
}

WineryShopScene::WineryShopScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new WineryShopSceneCore(image)), continuation(next)
{
}

WineryShopScene::~WineryShopScene()
{
}

SceneTransitionOwner WineryShopScene::Run()
{
    core->Run();
    return continuation;
}

WineryShopCatalogEntry const gWineryShopCatalog[WINERY_SHOP_SLOT_COUNT] = {
    { ITEM_FOOD_WINE       , 300 },
    { ITEM_FOOD_GRAPE_JUICE, 200 },
};

#include FOMT_TEXT_INCLUDE(scene_winery_shop.cc)
