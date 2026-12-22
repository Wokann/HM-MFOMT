#include "constants/food.h"
#include "constants/portraits.h"
#include <new>

#include "new.hh"
#include "hardware_blend.hh"
#include "font_decimal.hh"
#include "game_state.hh"
#include "game_menu_panels.hh"
#include "money_account.hh"
#include "prelude.h"
#include "scene_beach_cafe_shop.hh"
#include "shop_ui.hh"
#include "thumb_register_scope.h"
#include "item.hh"

BeachCafeShopSceneCore::BeachCafeShopSceneCore(GameStateSaveImage * image)
    : ShopScreenCore(image), phase(0), has_ordered(false), order()
{
}

BeachCafeShopSceneCore::~BeachCafeShopSceneCore()
{
}

SmartPtr<ShopMealOrder> BeachCafeShopSceneCore::TakeOrder()
{
    return order;
}

void BeachCafeShopSceneCore::UpdateDescription(u32 selection)
{
    if (gBeachCafeShopMenu[this->catalog[this->selected_row]]
            .uses_description_override == 0)
    {
        Food food(gBeachCafeShopMenu[this->catalog[selection]].food_or_icon_id);

        SetShopDescriptionText(this, food.GetDesc());
    }
    else
    {
        SetShopDescriptionText(this,
            gBeachCafeShopMenu[this->catalog[selection]].description_override);
    }
}

namespace {

enum { BeachCafeFadeStep = 0x889 };

enum BeachCafePhase {
    BEACH_CAFE_SELECTING,
    BEACH_CAFE_DIALOGUE,
    BEACH_CAFE_CHARGE_ORDER,
    BEACH_CAFE_CLOSING
};

typedef ShopScreenList<u32, 40> ShopCatalog;

}

void BeachCafeShopSceneCore::Run()
{
    struct CatalogRowWork {
        ShopScreenRow row;
        ShopMealMenuEntry menu_entry;
    } work;

    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);
    this->catalog.PushBack(0);
    this->catalog.PushBack(1);
    this->catalog.PushBack(2);
    this->catalog.PushBack(3);
    this->catalog.PushBack(4);

    work.row.x = 16;
    i32 row_index = 4;
    IndexedResourceArchive archive(&gCommonIndexedResourceArchive);
    ShopScreenSprite sprite(&archive);
    IndexedResourceGroupResult group;

    // The food preview, display control and blend pointer occupy this slot in turn.
    u8 storage[sizeof(HardwareBlendObject *)] ALIGN(4);

    ShopMealMenuEntry const * selected_entry;
    ShopCatalog * catalog_entries;
    void * shared_slot;
    u32 catalog_index = 0;
    {
        u32 count = this->catalog.count;
        shared_slot = storage;
        if (catalog_index < count)
        {
            do
            {
                u32 icon;
                // Keep the row entry address live through the icon lookup.
                ShopMealMenuEntry * entry;
                do {
                    entry = &work.menu_entry;
                } while (0);
                catalog_entries = &this->catalog;
                work.row.y = row_index * 8;
                *entry = gBeachCafeShopMenu[(*catalog_entries)[catalog_index]];
                selected_entry = &work.menu_entry;
                if (entry->uses_description_override == 0)
                {
                    new (InPlace, shared_slot) Food(work.menu_entry.food_or_icon_id);
                    icon = static_cast<Food *>(shared_slot)->GetIconId();
                }
                else
                {
                    icon = work.menu_entry.food_or_icon_id;
                }

                // Borrow the handle after choosing the icon so it does not compete with the catalog cursor.
                IndexedResourceHandle * icon_handle = &sprite.handle;
                ResolveIndexedResourceHandle(icon_handle, icon);
                group = icon_handle->GetGroupData();
                work.row.tiles = group.tiles.GetData();
                work.row.palette = group.palettes.GetData();
                this->rows.PushBack(work.row);
                {
                    ScrollBufferRow * rows = this->scroll->rows.first;
                    u16 * destination = &rows[row_index].tiles[25];
#if MENU_DIGIT_WIDTH == 2
                    ::DrawDecimalTo2x2Tilemap(selected_entry->price, destination, 160, 0, 32);
#else
                    ::DrawDecimalTo1x2Tilemap(selected_entry->price, destination, 160, 0, 32);
#endif
                }
                Fill2DGfxTilemapRect(&this->scroll->rows[row_index].tiles[26],
                    32, 2, 2, 0, 32);
                row_index += 2;
                ++catalog_index;
            } while (catalog_index < catalog_entries->count);
        }
    }

    SetScrollPosition(this->scroll.Get(), this->scroll_y);
    SetScrollBottomLimit(this->scroll.Get(), (row_index + 8) * 8);
    this->UpdateDescription(this->selected_row);
    {
        HardwareDisplayState * display = ::GetHardwareDisplayState(&this->state);
        HardwareDisplayRegisterValue * control = new (shared_slot) HardwareDisplayRegisterValue;
        display->SetBlendControl(*control = BLDCNT_TGT1_ALL);
    }
    HardwareBlendObject * blend = new HardwareBlendObject(::GetHardwareDisplayState(&this->state));
    typedef HardwareBlendObject * BlendPointer;
    BlendPointer * blend_slot = new (shared_slot) BlendPointer;
    // Form the pointer slot before assigning the blend object to it.
    *blend_slot = blend;
    blend->Begin(BeachCafeFadeStep, 1, 1);
    GetHardwareCommandList(&this->state)->Append(*blend_slot);
    bool closing = false;
    {
        HardwareBlendObject * const & active_blend = *blend_slot;
        ShopCatalog & selection_catalog = this->catalog;

        SmartPtr<ShopMealOrder> * active_order;
        // agbcp weights register references by loop depth, even for these one-pass loops.
        // Keep the order pointer in a register without changing the catalog loop's stack layout.
        THUMB_REGISTER_SCOPE(11, active_order = &order);

        for (;;)
        {
            ::UpdateHardwareFrame(this);
            UpdateHardwareInput(&this->state);
            if (active_blend->IsLinked())
            {
                UpdateShopScreenDisplay(this);
                continue;
            }
            if (closing)
            {
                delete active_blend;
                return;
            }

            switch (this->phase)
            {
            case BEACH_CAFE_SELECTING:
                if (this->previous_selected_row != this->selected_row)
                    this->UpdateDescription(this->selected_row);

                if (this->confirm_ready)
                {
                    ShopMealMenuEntry * entry = &work.menu_entry;
                    *entry = gBeachCafeShopMenu[selection_catalog[this->selected_row]];
                    // The zero high half of the narrowed price keeps the entry
                    // address live across the balance lookup in agbcp.
                    entry += static_cast<u16>(entry->price) >> 16;
                    u32 const balance = this->save->money_account.GetBalance();
                    bool can_afford_order = false;
                    u32 const price = entry->price;
                    selected_entry = entry;
                    if (balance >= price)
                        can_afford_order = true;

                    if (can_afford_order)
                    {
                        this->phase = BEACH_CAFE_CHARGE_ORDER;
                        ShopMealOrder * purchase = new ShopMealOrder;
                        order = purchase;
                        if (selected_entry->uses_description_override == 0)
                        {
                            Food food(work.menu_entry.food_or_icon_id);
                            purchase->icon_id = food.GetIconId();
                        }
                        else
                        {
                            purchase->icon_id = work.menu_entry.food_or_icon_id;
                        }

                        (*active_order)->unk_04 = selected_entry->unk_18;
                        SetHeldActorGraphicIndex(&this->save->farmer.held_item,
                            static_cast<u16>((*active_order)->icon_id));
                        AdjustFarmerStamina(this->save->farmer, selected_entry->stamina_change);
                        AdjustFarmerFatigue(this->save->farmer, selected_entry->fatigue_change);
                        (*active_order)->stamina_change = selected_entry->stamina_change;
                        (*active_order)->fatigue_change = selected_entry->fatigue_change;
                    }
                    else
                    {
                        SetShopMessageText(this, gText_BeachCafeShop_InsufficientGold);
                        this->dialog.ShowPortrait(TALK_PORTRAIT_KAI_SURPRISED);
                        this->phase = BEACH_CAFE_DIALOGUE;
                    }
                }
                else if (static_cast<u16>(GetHardwarePressedKeys(&this->state)) & B_BUTTON)
                {
                    SetShopMessageText(this, gText_BeachCafeShop_NoOrder);
                    this->dialog.ShowPortrait(TALK_PORTRAIT_KAI_NORMAL);
                    this->phase = BEACH_CAFE_CLOSING;
                }
                this->previous_selected_row = this->selected_row;
                // Keep the catalog count and scene base in their original registers at the input update.
                THUMB_REGISTER_SCOPE(10, ::UpdateShopInputState(this, selection_catalog.count));
                break;

            case BEACH_CAFE_DIALOGUE:
                if (this->dialog_state == 3)
                {
                    if (this->has_ordered)
                    {
                        this->phase = BEACH_CAFE_CLOSING;
                    }
                    else
                    {
                        HideUiWindowPortrait(&this->dialog);
                        this->phase = BEACH_CAFE_SELECTING;
                        this->previous_selected_row = -1;
                    }
                }
                break;

            case BEACH_CAFE_CHARGE_ORDER:
            {
                ShopMealMenuEntry * entry = &work.menu_entry;
                *entry = gBeachCafeShopMenu[selection_catalog[this->selected_row]];
                this->save->npcs.AddBeachCafeOrders(1);
                // Preserve register allocation at the debit call.
                THUMB_REGISTER_SCOPE(11, ::SubtractMoneyFromAccount(
                    &this->save->money_account, entry->price));
                this->has_ordered = true;
                ::DrawShopMoney(this);
                SetShopMessageText(this, gText_BeachCafeShop_OrderComplete);
                this->dialog.ShowPortrait(TALK_PORTRAIT_KAI_HAPPY);
                this->phase = BEACH_CAFE_DIALOGUE;
                break;
            }

            case BEACH_CAFE_CLOSING:
                if (this->dialog_state == 3)
                {
                    closing = true;
                    active_blend->blend.End(BeachCafeFadeStep, 1, 1);
                    GetHardwareCommandList(&this->state)->Append(active_blend);
                }
                break;
            }
            UpdateShopScreenDisplay(this);
        }
    }
}

BeachCafeShopScene::BeachCafeShopScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new BeachCafeShopSceneCore(image)), continuation(next)
{
}

BeachCafeShopScene::~BeachCafeShopScene()
{
}

SceneTransitionOwner BeachCafeShopScene::Run()
{
    core->Run();
    return continuation;
}

SmartPtr<ShopMealOrder> BeachCafeShopScene::TakeOrder()
{
    return core->TakeOrder();
}

#include FOMT_TEXT_INCLUDE(scene_beach_cafe_shop_1.cc)

ShopMealMenuEntry const gBeachCafeShopMenu[] = {
    { 0x1D8               ,   0, gText_BeachCafeShop_WaterDescription    , 1,  1,   0, 1 },
    { ITEM_FOOD_BAKED_CORN, 250, gText_BeachCafeShop_EmptyDescription    , 0, 20,  -3, 0 },
    { 0x1B1               , 300, gText_BeachCafeShop_SpaghettiDescription, 1, 40,  -5, 0 },
    { ITEM_FOOD_PIZZA     , 200, gText_BeachCafeShop_EmptyDescription    , 0, 30,  -3, 0 },
    { 0xFA                , 300, gText_BeachCafeShop_SnowConeDescription , 1,  1, -20, 0 },
};

#include FOMT_TEXT_INCLUDE(scene_beach_cafe_shop_2.cc)
