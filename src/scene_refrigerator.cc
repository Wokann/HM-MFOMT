#include "constants/animations.h"
#include "constants/object_icons.h"
#include "constants/songs.h"
#include "game_menu_item_icon_ops.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_refrigerator.hh"
#include "hardware_blend_owner.hh"
#include "hardware_input.hh"

RefrigeratorSceneCore::RefrigeratorSceneCore(GameStateSaveImage * image)
    : GameSceneMenuSelectionCore(image)
    , held_item(&save->farmer.held_item)
    , rucksack(&save->farmer.rucksack)
    , fridge(save->farm.farm_house.GetFridge())
    , phase(STORAGE_MENU_SELECT_ITEM)
{
}

RefrigeratorSceneCore::~RefrigeratorSceneCore()
{
}

void RefrigeratorSceneCore::DrawRucksackItems(u32 count)
{
    for (u32 slot = 0; slot < count; ++slot) {
        RucksackItem item = rucksack->GetItemAt(slot);
        if (!item.IsEmpty()) {
            u16 icon = 0;
            switch (item.GetKind()) {
            case RucksackItem::KIND_FOOD:
                icon = item.GetFood().GetIconId();
                break;
            case RucksackItem::KIND_ARTICLE:
                icon = item.GetArticle().GetIconId();
                break;
            }
            if (item.IsWrapped())
                icon = ICON_WRAPPED_GIFT;
            left_panel->SetCellIcon(slot, &gCommonIndexedResourceArchive, icon, 1);
        }
    }
    if (IsHeldItemEmpty(held_item))
        return;
    u16 icon;
    switch (held_item->GetKind()) {
    case HELD_ITEM_KIND_FOOD: {
        icon = GetHeldFood(held_item).GetIconId();
        if (MakeRucksackItemFromHeldItem(held_item).IsWrapped())
            icon = ICON_WRAPPED_GIFT;
        left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, icon, 1);
        break;
    }
    case HELD_ITEM_KIND_ARTICLE: {
        icon = held_item->GetArticle().GetIconId();
        if (MakeRucksackItemFromHeldItem(held_item).IsWrapped())
            icon = ICON_WRAPPED_GIFT;
        left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, icon, 1);
        break;
    }
    case HELD_ITEM_KIND_DOG:
        if (save->dog.GetGrowthStage() == ANIMAL_PET_GROWTH_STAGE_YOUNG)
            left_panel->SetHeaderIcon(&gActorIndexedResourceArchive, ANIMATION_FARM_DOG_PUPPY_HELD, 1);
        else
            left_panel->SetHeaderIcon(&gActorIndexedResourceArchive, ANIMATION_FARM_DOG_HELD, 1);
        break;
    case HELD_ITEM_KIND_CHICKEN: {
        u32 slot = GetHeldChickenSlot(held_item);
        Chicken * chicken = save->farm.coop.GetChicken(slot);
        if (chicken) {
            if (chicken->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_CHICK)
                left_panel->SetHeaderIcon(&gActorIndexedResourceArchive, ANIMATION_CHICK_HELD, 1);
            else
                left_panel->SetHeaderIcon(&gActorIndexedResourceArchive, ANIMATION_CHICKEN_HELD, 1);
        }
        break;
    }
    case HELD_ITEM_KIND_BASKET:
        left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, ICON_BASKET, 1);
        break;
    case HELD_ITEM_KIND_ACTOR_GRAPHIC:
        break;
    }
}

void RefrigeratorSceneCore::DrawFridgePage(u32 page)
{
    for (u32 slot = 0; slot < MENU_GRID_CELLS_PER_PANEL; ++slot) {
        FoodStack stack = *fridge->GetFoodStackAt(page * MENU_GRID_CELLS_PER_PANEL + slot);
        if (!stack.IsEmpty()) {
            u16 icon = stack.GetFood().GetIconId();
            u32 amount = stack.GetAmount();
            right_panel->SetCellIcon(slot, &gCommonIndexedResourceArchive, icon, amount);
        } else {
            right_panel->ClearCellIcon(slot);
        }
    }
}

void RefrigeratorSceneCore::ShowNextPage()
{
    DrawFridgePage(AdvanceStorageMenuPage(tilemap.Get()));
}

void RefrigeratorSceneCore::ShowPreviousPage()
{
    DrawFridgePage(RetreatStorageMenuPage(tilemap.Get()));
}

void RefrigeratorSceneCore::UpdateDescription(i32 selection)
{
    char const * text = nullptr;
    item_description[0] = '\0';
    if (selection == MENU_GRID_LEFT_HEADER) {
        if (!IsHeldItemEmpty(held_item))
            text = FormatMenuHeldItemDescription(this, item_description, held_item);
    } else if (selection <= MENU_GRID_LEFT_LAST) {
        RucksackItem item = rucksack->GetItemAt(GetItemIndex(selection, 0));
        if (!item.IsEmpty())
            text = FormatMenuRucksackItemDescription(this, item_description, item);
    } else {
        u32 page = tilemap->page_index;
        u32 index = page * MENU_GRID_CELLS_PER_PANEL + GetItemIndex(selection, 0);
        if (!fridge->GetFoodStackAt(index)->IsEmpty()) {
            Food item = fridge->GetFoodStackAt(index)->GetFood();
            text = item.GetDesc();
        }
    }
    if (text)
        SetUiWindowTextAtSpeedWithVariables(&ui, text, 0, nullptr);
    else
        SetUiWindowTextAtSpeedWithVariables(&ui, gText_Fridge_EmptyDescription, 0, nullptr);
}

bool RefrigeratorSceneCore::ExchangeHeldItem(i32 selection, u32 page)
{
    bool result = true;
    if (selection != MENU_GRID_LEFT_HEADER) {
        if (selection <= MENU_GRID_LEFT_LAST) {
            if (IsHeldItemEmpty(held_item)) {
                GameMenuItemIcon icon = *left_panel->GetCellIcon(GetItemIndex(selection, 0));
                if (!IsMenuItemIconEmpty(&icon)) {
                    left_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), 1);
                    left_panel->ClearCellIcon(GetItemIndex(selection, 0));
                    RucksackItem item = rucksack->ExtractItemAt(GetItemIndex(selection, 0));
                    SetHeldItemFromRucksack(held_item, item);
                }
            } else {
                switch (held_item->GetKind()) {
                case HELD_ITEM_KIND_FOOD:
                case HELD_ITEM_KIND_ARTICLE: {
                    GameMenuItemIcon icon = *left_panel->GetCellIcon(GetItemIndex(selection, 0));
                    GameMenuItemIcon header = *left_panel->GetHeaderIcon();
                    if (!IsMenuItemIconEmpty(&icon)) {
                        left_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), 1);
                        left_panel->SetCellIcon(GetItemIndex(selection, 0), header.GetTiles(), header.GetPalette(), 1);
                        RucksackItem held = MakeRucksackItemFromHeldItem(held_item);
                        ClearHeldItem(held_item);
                        RucksackItem previous = rucksack->ExtractItemAt(GetItemIndex(selection, 0));
                        rucksack->GetItemAt(GetItemIndex(selection, 0)) = held;
                        SetHeldItemFromRucksack(held_item, previous);
                    } else {
                        left_panel->ClearHeaderIcon();
                        left_panel->SetCellIcon(GetItemIndex(selection, 0), header.GetTiles(), header.GetPalette(), 1);
                        RucksackItem held = MakeRucksackItemFromHeldItem(held_item);
                        ClearHeldItem(held_item);
                        rucksack->GetItemAt(GetItemIndex(selection, 0)) = held;
                    }
                    break;
                }
                case HELD_ITEM_KIND_DOG:
                case HELD_ITEM_KIND_CHICKEN:
                case HELD_ITEM_KIND_BASKET:
                    result = false;
                    break;
                case HELD_ITEM_KIND_ACTOR_GRAPHIC:
                    break;
                }
            }
        } else {
            u32 index = GetItemIndex(selection, page);
            FoodStack stack = *fridge->GetFoodStackAt(index);
            if (IsHeldItemEmpty(held_item)) {
                if (!stack.IsEmpty()) {
                    SetHeldFood(held_item, stack.GetFood());
                    fridge->GetFoodStackAt(index)->SubtractAmount(1);
                    left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, stack.GetFood().GetIconId(), 1);
                    if (tilemap->page_index == page) {
                        if (fridge->GetFoodStackAt(index)->IsEmpty())
                            right_panel->ClearCellIcon(GetItemIndex(selection, 0));
                        else
                            right_panel->SetCellQuantity(GetItemIndex(selection, 0),
                                fridge->GetFoodStackAt(index)->GetAmount());
                    }
                }
            } else {
                switch (held_item->GetKind()) {
                case HELD_ITEM_KIND_FOOD: {
                    Food held = GetHeldFood(held_item);
                    if (!stack.IsEmpty()) {
                        if (stack.GetAmount() > 1)
                            result = false;
                        else if (!IsHeldItemWrapped(held_item)) {
                            ClearHeldItem(held_item);
                            SetHeldFood(held_item, stack.GetFood());
                            *fridge->GetFoodStackAt(index) = FoodStack(held, 1);
                            left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, stack.GetFood().GetIconId(), 1);
                            if (tilemap->page_index == page) {
                                right_panel->SetCellIcon(GetItemIndex(selection, 0),
                                    &gCommonIndexedResourceArchive, held.GetIconId(), 1);
                            }
                        } else {
                            if (held.GetId() != stack.GetFood().GetId()) {
                                SetUiWindowTextAtSpeedWithVariables(&ui, gText_Fridge_WrappedGiftWarning, 0, nullptr);
                                phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                            }
                            result = false;
                        }
                    } else {
                        if (!IsHeldItemWrapped(held_item)) {
                            ClearHeldItem(held_item);
                            *fridge->GetFoodStackAt(index) = FoodStack(held, 1);
                            left_panel->ClearHeaderIcon();
                            if (tilemap->page_index == page) {
                                right_panel->SetCellIcon(GetItemIndex(selection, 0),
                                    &gCommonIndexedResourceArchive, held.GetIconId(), 1);
                            }
                        } else {
                            SetUiWindowTextAtSpeedWithVariables(&ui, gText_Fridge_WrappedGiftWarning, 0, nullptr);
                            phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                            result = false;
                        }
                    }
                    break;
                }
                case HELD_ITEM_KIND_ARTICLE:
                case HELD_ITEM_KIND_DOG:
                case HELD_ITEM_KIND_CHICKEN:
                case HELD_ITEM_KIND_BASKET:
                    result = false;
                    break;
                case HELD_ITEM_KIND_ACTOR_GRAPHIC:
                    break;
                }
            }
        }
    }
    return result;
}

bool RefrigeratorSceneCore::MoveItem(i32 source_selection, i32 destination_selection)
{
    bool success = true;

    // Slot zero is the held item. Storage slots follow the rucksack.
    // Compare item kinds as integers to retain the direct Thumb branches.
    if (destination_selection == MENU_GRID_LEFT_HEADER) {
        success = ExchangeHeldItem(source_selection, sprite->GetHighlightedPage());
    } else if (source_selection == MENU_GRID_LEFT_HEADER) {
        if (destination_selection <= MENU_GRID_LEFT_LAST) {
            ExchangeHeldItem(destination_selection, 0);
        } else if (IsHeldItemEmpty(held_item)) {
            ExchangeHeldItem(destination_selection, tilemap->page_index);
        } else if (static_cast<i32>(held_item->GetKind()) != HELD_ITEM_KIND_FOOD) {
            success = false;
        } else {
            RucksackItem held = MakeRucksackItemFromHeldItem(held_item);
            Food food = held.GetFood();
            i32 destination = GetItemIndex(destination_selection, tilemap->page_index);
            FoodStack stack = *fridge->GetFoodStackAt(destination);

            if (stack.IsEmpty()) {
                if (!held.IsWrapped()) {
                    ClearHeldItem(held_item);
                    *fridge->GetFoodStackAt(destination) = FoodStack(held.GetFood(), 1);
                    left_panel->ClearHeaderIcon();
                    right_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                        &gCommonIndexedResourceArchive, food.GetIconId(), 1);
                } else {
                    SetUiWindowTextAtSpeedWithVariables(&ui, gText_Fridge_WrappedGiftWarning, 0, nullptr);
                    phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                    success = false;
                }
            } else {
                if (food.GetId() != stack.GetFood().GetId()) {
                    if (stack.GetAmount() == 1) {
                        success = ExchangeHeldItem(destination_selection, tilemap->page_index);
                    } else {
                        success = false;
                    }
                } else if (stack.GetAmount() == FoodStack::MAX_AMOUNT) {
                    success = false;
                } else if (!held.IsWrapped()) {
                    ClearHeldItem(held_item);
                    fridge->GetFoodStackAt(destination)->AddAmount(1);
                    left_panel->ClearHeaderIcon();
                    right_panel->SetCellQuantity(GetItemIndex(destination_selection, 0),
                        fridge->GetFoodStackAt(destination)->GetAmount());
                } else {
                    SetUiWindowTextAtSpeedWithVariables(&ui, gText_Fridge_WrappedGiftWarning, 0, nullptr);
                    phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                    success = false;
                }
            }
        }
    } else if (source_selection <= MENU_GRID_LEFT_LAST) {
        if (destination_selection <= MENU_GRID_LEFT_LAST) {
            GameMenuItemIcon source_icon = *left_panel->GetCellIcon(GetItemIndex(source_selection, 0));
            GameMenuItemIcon destination_icon = *left_panel->GetCellIcon(GetItemIndex(destination_selection, 0));
            RucksackItem first = rucksack->GetItemAt(GetItemIndex(source_selection, 0));
            RucksackItem second = rucksack->GetItemAt(GetItemIndex(destination_selection, 0));

            if (!first.IsEmpty() || !second.IsEmpty()) {
                if (first.IsEmpty()) {
                    rucksack->GetItemAt(GetItemIndex(source_selection, 0)) = second;
                    rucksack->GetItemAt(GetItemIndex(destination_selection, 0)) = RucksackItem();
                    left_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                        destination_icon.GetTiles(), destination_icon.GetPalette(), 1);
                    left_panel->ClearCellIcon(GetItemIndex(destination_selection, 0));
                } else if (second.IsEmpty()) {
                    rucksack->GetItemAt(GetItemIndex(source_selection, 0)) = RucksackItem();
                    rucksack->GetItemAt(GetItemIndex(destination_selection, 0)) = first;
                    left_panel->ClearCellIcon(GetItemIndex(source_selection, 0));
                    left_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                        source_icon.GetTiles(), source_icon.GetPalette(), 1);
                } else {
                    rucksack->GetItemAt(GetItemIndex(source_selection, 0)) = second;
                    rucksack->GetItemAt(GetItemIndex(destination_selection, 0)) = first;
                    left_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                        destination_icon.GetTiles(), destination_icon.GetPalette(), 1);
                    left_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                        source_icon.GetTiles(), source_icon.GetPalette(), 1);
                }
            }
        } else {
            RucksackItem item = rucksack->GetItemAt(GetItemIndex(source_selection, 0));
            i32 destination = GetItemIndex(destination_selection, tilemap->page_index);
            FoodStack stack = *fridge->GetFoodStackAt(destination);

            if (item.IsEmpty()) {
                if (!stack.IsEmpty()) {
                    Food food = stack.GetFood();
                    rucksack->GetItemAt(GetItemIndex(source_selection, 0)) = RucksackItem(food);
                    fridge->GetFoodStackAt(destination)->SubtractAmount(1);
                    left_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                        &gCommonIndexedResourceArchive, food.GetIconId(), 1);
                    if (fridge->GetFoodStackAt(destination)->IsEmpty()) {
                        right_panel->ClearCellIcon(GetItemIndex(destination_selection, 0));
                    } else {
                        right_panel->SetCellQuantity(GetItemIndex(destination_selection, 0),
                            fridge->GetFoodStackAt(destination)->GetAmount());
                    }
                }
            } else if (stack.IsEmpty()) {
                if (static_cast<i32>(item.GetKind()) != RucksackItem::KIND_FOOD) {
                    success = false;
                } else if (item.IsWrapped()) {
                    SetUiWindowTextAtSpeedWithVariables(&ui, gText_Fridge_WrappedGiftWarning, 0, nullptr);
                    phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                    success = false;
                } else {
                    Food food = item.GetFood();
                    *fridge->GetFoodStackAt(destination) = FoodStack(food, 1);
                    rucksack->GetItemAt(GetItemIndex(source_selection, 0)) = RucksackItem();
                    left_panel->ClearCellIcon(GetItemIndex(source_selection, 0));
                    right_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                        &gCommonIndexedResourceArchive, food.GetIconId(), 1);
                }
            } else if (static_cast<i32>(item.GetKind()) != RucksackItem::KIND_FOOD) {
                success = false;
            } else {
                Food food = item.GetFood();
                Food stored_food = stack.GetFood();

                if (food.GetId() != stored_food.GetId() && stack.GetAmount() != 1) {
                    success = false;
                } else if (food.GetId() != stored_food.GetId() && stack.GetAmount() == 1) {
                    if (item.IsWrapped()) {
                        SetUiWindowTextAtSpeedWithVariables(&ui, gText_Fridge_WrappedGiftWarning, 0, nullptr);
                        phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                        success = false;
                    } else {
                        *fridge->GetFoodStackAt(destination) = FoodStack(food, 1);
                        rucksack->GetItemAt(GetItemIndex(source_selection, 0)) = RucksackItem(stored_food);
                        left_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                            &gCommonIndexedResourceArchive, stored_food.GetIconId(), 1);
                        right_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                            &gCommonIndexedResourceArchive, food.GetIconId(), 1);
                    }
                } else if (stack.GetAmount() == FoodStack::MAX_AMOUNT) {
                    success = false;
                } else if (item.IsWrapped()) {
                    SetUiWindowTextAtSpeedWithVariables(&ui, gText_Fridge_WrappedGiftWarning, 0, nullptr);
                    phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                    success = false;
                } else {
                    fridge->GetFoodStackAt(destination)->AddAmount(1);
                    rucksack->GetItemAt(GetItemIndex(source_selection, 0)) = RucksackItem();
                    left_panel->ClearCellIcon(GetItemIndex(source_selection, 0));
                    right_panel->SetCellQuantity(GetItemIndex(destination_selection, 0),
                        fridge->GetFoodStackAt(destination)->GetAmount());
                }
            }
        }
    } else {
        // The cursor may have changed pages since the source was selected.
        i32 source = GetItemIndex(source_selection, sprite->GetHighlightedPage());

        if (destination_selection <= MENU_GRID_LEFT_LAST) {
            FoodStack stack = *fridge->GetFoodStackAt(source);
            RucksackItem item = rucksack->GetItemAt(GetItemIndex(destination_selection, 0));

            if (!stack.IsEmpty() || !item.IsEmpty()) {
                if (item.IsEmpty()) {
                    rucksack->GetItemAt(GetItemIndex(destination_selection, 0)) = RucksackItem(stack.GetFood());
                    fridge->GetFoodStackAt(source)->SubtractAmount(1);
                    left_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                        &gCommonIndexedResourceArchive, stack.GetFood().GetIconId(), 1);
                    if (sprite->GetHighlightedPage() == tilemap->page_index) {
                        if (fridge->GetFoodStackAt(source)->IsEmpty()) {
                            right_panel->ClearCellIcon(GetItemIndex(source_selection, 0));
                        } else {
                            right_panel->SetCellQuantity(GetItemIndex(source_selection, 0),
                                fridge->GetFoodStackAt(source)->GetAmount());
                        }
                    }
                } else if (stack.IsEmpty()) {
                    if (static_cast<i32>(item.GetKind()) == RucksackItem::KIND_FOOD) {
                        if (item.IsWrapped()) {
                            SetUiWindowTextAtSpeedWithVariables(&ui,
                                gText_Fridge_WrappedGiftWarning, 0, nullptr);
                            phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                            success = false;
                        } else {
                            rucksack->GetItemAt(GetItemIndex(destination_selection, 0)) = RucksackItem();
                            *fridge->GetFoodStackAt(source) = FoodStack(item.GetFood(), 1);
                            left_panel->ClearCellIcon(GetItemIndex(destination_selection, 0));
                            if (sprite->GetHighlightedPage() == tilemap->page_index) {
                                right_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                                    &gCommonIndexedResourceArchive, item.GetFood().GetIconId(), 1);
                            }
                        }
                    } else {
                        success = false;
                    }
                } else if (static_cast<i32>(item.GetKind()) != RucksackItem::KIND_FOOD) {
                    success = false;
                } else {
                    Food food = item.GetFood();
                    Food stored_food = stack.GetFood();

                    if (stored_food.GetId() != food.GetId() && stack.GetAmount() != 1) {
                        success = false;
                    } else if (stored_food.GetId() != food.GetId() && stack.GetAmount() == 1) {
                        if (item.IsWrapped()) {
                            SetUiWindowTextAtSpeedWithVariables(&ui,
                                gText_Fridge_WrappedGiftWarning, 0, nullptr);
                            phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                            success = false;
                        } else {
                            *fridge->GetFoodStackAt(source) = FoodStack(food, 1);
                            rucksack->GetItemAt(GetItemIndex(destination_selection, 0)) =
                                RucksackItem(stored_food);
                            left_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                                &gCommonIndexedResourceArchive, stored_food.GetIconId(), 1);
                            if (sprite->GetHighlightedPage() == tilemap->page_index) {
                                right_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                                    &gCommonIndexedResourceArchive, food.GetIconId(), 1);
                            }
                        }
                    }
                }
            }
        } else {
            i32 destination = GetItemIndex(destination_selection, tilemap->page_index);
            FoodStack source_stack = *fridge->GetFoodStackAt(source);
            FoodStack destination_stack = *fridge->GetFoodStackAt(destination);

            if (!source_stack.IsEmpty() || !destination_stack.IsEmpty()) {
                if (source_stack.IsEmpty()) {
                    *fridge->GetFoodStackAt(source) = destination_stack;
                    *fridge->GetFoodStackAt(destination) = FoodStack();
                    right_panel->ClearCellIcon(GetItemIndex(destination_selection, 0));
                    if (sprite->GetHighlightedPage() == tilemap->page_index) {
                        right_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                            &gCommonIndexedResourceArchive,
                            destination_stack.GetFood().GetIconId(), destination_stack.GetAmount());
                    }
                } else if (destination_stack.IsEmpty()) {
                    *fridge->GetFoodStackAt(source) = FoodStack();
                    *fridge->GetFoodStackAt(destination) = source_stack;
                    right_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                        &gCommonIndexedResourceArchive,
                        source_stack.GetFood().GetIconId(), source_stack.GetAmount());
                    if (sprite->GetHighlightedPage() == tilemap->page_index) {
                        right_panel->ClearCellIcon(GetItemIndex(source_selection, 0));
                    }
                } else {
                    if (source_stack.GetFood().GetId() == destination_stack.GetFood().GetId()) {
                        u32 room = FoodStack::MAX_AMOUNT - destination_stack.GetAmount();

                        if (room >= source_stack.GetAmount()) {
                            *fridge->GetFoodStackAt(source) = FoodStack();
                            fridge->GetFoodStackAt(destination)->AddAmount(source_stack.GetAmount());
                            right_panel->SetCellQuantity(GetItemIndex(destination_selection, 0),
                                fridge->GetFoodStackAt(destination)->GetAmount());
                            if (sprite->GetHighlightedPage() == tilemap->page_index) {
                                right_panel->ClearCellIcon(GetItemIndex(source_selection, 0));
                            }
                        } else {
                            fridge->GetFoodStackAt(source)->SubtractAmount(
                                FoodStack::MAX_AMOUNT - destination_stack.GetAmount());
                            fridge->GetFoodStackAt(destination)->AddAmount(
                                FoodStack::MAX_AMOUNT - destination_stack.GetAmount());
                            right_panel->SetCellQuantity(GetItemIndex(destination_selection, 0),
                                fridge->GetFoodStackAt(destination)->GetAmount());
                            if (sprite->GetHighlightedPage() == tilemap->page_index) {
                                right_panel->SetCellQuantity(GetItemIndex(source_selection, 0),
                                    fridge->GetFoodStackAt(source)->GetAmount());
                            }
                        }
                    } else {
                        *fridge->GetFoodStackAt(source) = destination_stack;
                        *fridge->GetFoodStackAt(destination) = source_stack;
                        right_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                            &gCommonIndexedResourceArchive,
                            source_stack.GetFood().GetIconId(), source_stack.GetAmount());
                        if (sprite->GetHighlightedPage() == tilemap->page_index) {
                            right_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                                &gCommonIndexedResourceArchive,
                                destination_stack.GetFood().GetIconId(), destination_stack.GetAmount());
                        }
                    }
                }
            }
        }
    }

    return success;
}

void RefrigeratorSceneCore::ConfirmWrappedItemMove(i32 source, i32 destination)
{
    if (source == MENU_GRID_LEFT_HEADER) {
        Food item = GetHeldFood(held_item);
        u32 index = GetItemIndex(destination, tilemap->page_index);
        FoodStack stack = *fridge->GetFoodStackAt(index);
        if (!stack.IsEmpty()) {
            Food previous = stack.GetFood();
            if (item.GetId() == previous.GetId()) {
                fridge->GetFoodStackAt(index)->AddAmount(1);
                ClearHeldItem(held_item);
                left_panel->ClearHeaderIcon();
                right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                    fridge->GetFoodStackAt(index)->GetAmount());
            } else {
                *fridge->GetFoodStackAt(index) = FoodStack(item, 1);
                ClearHeldItem(held_item);
                SetHeldFood(held_item, previous);

                left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, previous.GetIconId(), 1);

                right_panel->SetCellIcon(GetItemIndex(destination, 0), &gCommonIndexedResourceArchive, item.GetIconId(), 1);
            }
        } else {
            *fridge->GetFoodStackAt(index) = FoodStack(item, 1);
            ClearHeldItem(held_item);
            left_panel->ClearHeaderIcon();

            right_panel->SetCellIcon(GetItemIndex(destination, 0), &gCommonIndexedResourceArchive, item.GetIconId(), 1);
        }
    } else if (source <= MENU_GRID_LEFT_LAST) {
        Food item = rucksack->GetItemAt(GetItemIndex(source, 0)).GetFood();
        u32 index = GetItemIndex(destination, tilemap->page_index);
        FoodStack stack = *fridge->GetFoodStackAt(index);
        if (!stack.IsEmpty()) {
            Food previous = stack.GetFood();
            if (item.GetId() == previous.GetId()) {
                fridge->GetFoodStackAt(index)->AddAmount(1);
                rucksack->GetItemAt(GetItemIndex(source, 0)) = RucksackItem();
                left_panel->ClearCellIcon(GetItemIndex(source, 0));
                right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                    fridge->GetFoodStackAt(index)->GetAmount());
            } else {
                *fridge->GetFoodStackAt(index) = FoodStack(item, 1);
                rucksack->GetItemAt(GetItemIndex(source, 0)) = RucksackItem(previous);

                left_panel->SetCellIcon(GetItemIndex(source, 0), &gCommonIndexedResourceArchive, previous.GetIconId(), 1);

                right_panel->SetCellIcon(GetItemIndex(destination, 0), &gCommonIndexedResourceArchive, item.GetIconId(), 1);
            }
        } else {
            *fridge->GetFoodStackAt(index) = FoodStack(item, 1);
            rucksack->GetItemAt(GetItemIndex(source, 0)) = RucksackItem();
            left_panel->ClearCellIcon(GetItemIndex(source, 0));

            right_panel->SetCellIcon(GetItemIndex(destination, 0), &gCommonIndexedResourceArchive, item.GetIconId(), 1);
        }
    } else {
        if (source == destination)
            destination = MENU_GRID_LEFT_HEADER;
        u32 index = GetItemIndex(source, sprite->GetHighlightedPage());
        FoodStack stack = *fridge->GetFoodStackAt(index);
        if (destination == MENU_GRID_LEFT_HEADER) {
            Food previous = GetHeldFood(held_item);
            if (!stack.IsEmpty()) {
                Food item = fridge->GetFoodStackAt(index)->GetFood();
                if (item.GetId() != previous.GetId()) {
                    ClearHeldItem(held_item);
                    SetHeldFood(held_item, item);
                    *fridge->GetFoodStackAt(index) = FoodStack(previous, 1);

                    left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, item.GetIconId(), 1);
                    u32 visible_page = tilemap->page_index;
                    if (visible_page == sprite->GetHighlightedPage()) {

                        right_panel->SetCellIcon(GetItemIndex(source, 0), &gCommonIndexedResourceArchive, previous.GetIconId(), 1);
                    }
                }
            } else {
                *fridge->GetFoodStackAt(index) = FoodStack(previous, 1);
                ClearHeldItem(held_item);
                left_panel->ClearHeaderIcon();
                u32 visible_page = tilemap->page_index;
                if (visible_page == sprite->GetHighlightedPage()) {

                    right_panel->SetCellIcon(GetItemIndex(source, 0), &gCommonIndexedResourceArchive, previous.GetIconId(), 1);
                }
            }
        } else {
            Food previous = rucksack->GetItemAt(GetItemIndex(destination, 0)).GetFood();
            if (!stack.IsEmpty()) {
                Food item = fridge->GetFoodStackAt(index)->GetFood();
                if (item.GetId() != previous.GetId()) {
                    rucksack->GetItemAt(GetItemIndex(destination, 0)) = RucksackItem(item);
                    *fridge->GetFoodStackAt(index) = FoodStack(previous, 1);

                    left_panel->SetCellIcon(GetItemIndex(destination, 0), &gCommonIndexedResourceArchive, item.GetIconId(), 1);
                    u32 visible_page = tilemap->page_index;
                    if (visible_page == sprite->GetHighlightedPage()) {

                        right_panel->SetCellIcon(GetItemIndex(source, 0), &gCommonIndexedResourceArchive, previous.GetIconId(), 1);
                    }
                }
            } else {
                *fridge->GetFoodStackAt(index) = FoodStack(previous, 1);
                rucksack->GetItemAt(GetItemIndex(destination, 0)) = RucksackItem();
                left_panel->ClearCellIcon(GetItemIndex(destination, 0));
                u32 visible_page = tilemap->page_index;
                if (visible_page == sprite->GetHighlightedPage()) {

                    right_panel->SetCellIcon(GetItemIndex(source, 0), &gCommonIndexedResourceArchive, previous.GetIconId(), 1);
                }
            }
        }
    }
    sprite->Hide();
}

void RefrigeratorSceneCore::BeginDiscard(i32 selection)
{
    if (selection == MENU_GRID_LEFT_HEADER) {
        if (IsHeldItemEmpty(held_item))
            return;
        switch (held_item->GetKind()) {
        case HELD_ITEM_KIND_FOOD:
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_Fridge_Yes, gText_Fridge_No, nullptr);
            phase = STORAGE_MENU_CONFIRM_DISCARD;
            break;
        case HELD_ITEM_KIND_ARTICLE:
            if (!held_item->GetArticle().CanBeDiscarded()) {
                SetUiWindowTextAtSpeedWithVariables(&ui,
                    gItemDiscardCannotDiscardTextRef, 0, nullptr);
                phase = STORAGE_MENU_WAIT_MESSAGE;
                music.Start(AUDIO_SFX_ERROR);
            } else {
                ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                    gText_Fridge_Yes, gText_Fridge_No, nullptr);
                phase = STORAGE_MENU_CONFIRM_DISCARD;
            }
            break;
        default:
            SetUiWindowTextAtSpeedWithVariables(&ui,
                gItemDiscardCannotDiscardTextRef, 0, nullptr);
            phase = STORAGE_MENU_WAIT_MESSAGE;
            music.Start(AUDIO_SFX_ERROR);
            break;
        }
    } else if (selection <= MENU_GRID_LEFT_LAST) {
        GameMenuItemIcon const & icon = *left_panel->GetCellIcon(GetItemIndex(selection, 0));
        if (IsMenuItemIconEmpty(&icon))
            return;
        RucksackItem item = rucksack->GetItemAt(GetItemIndex(selection, 0));
        if (item.GetKind() == RucksackItem::KIND_ARTICLE) {
            if (!item.GetArticle().CanBeDiscarded()) {
                SetUiWindowTextAtSpeedWithVariables(&ui,
                    gItemDiscardCannotDiscardTextRef, 0, nullptr);
                phase = STORAGE_MENU_WAIT_MESSAGE;
                music.Start(AUDIO_SFX_ERROR);
            } else {
                ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                    gText_Fridge_Yes, gText_Fridge_No, nullptr);
                phase = STORAGE_MENU_CONFIRM_DISCARD;
            }
        } else {
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_Fridge_Yes, gText_Fridge_No, nullptr);
            phase = STORAGE_MENU_CONFIRM_DISCARD;
        }
    } else {
        GameMenuItemIcon const & icon = *right_panel->GetCellIcon(GetItemIndex(selection, 0));
        if (IsMenuItemIconEmpty(&icon))
            return;
        ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
            gText_Fridge_Yes, gText_Fridge_No, nullptr);
        phase = STORAGE_MENU_CONFIRM_DISCARD;
    }
}

void RefrigeratorSceneCore::DiscardItem(i32 selection)
{
    if (selection == MENU_GRID_LEFT_HEADER)
    {
        ClearHeldItem(held_item);
        left_panel->ClearHeaderIcon();
    }
    else if (selection <= MENU_GRID_LEFT_LAST)
    {
        RucksackItem item =
            rucksack->ExtractItemAt(GetItemIndex(selection, 0));
        left_panel->ClearCellIcon(GetItemIndex(selection, 0));
    }
    else
    {
        i32 index = GetItemIndex(selection, tilemap->page_index);
        FoodStack * slot = fridge->GetFoodStackAt(index);
        FoodStack empty;
        *slot = empty;
        right_panel->ClearCellIcon(GetItemIndex(selection, 0));
    }
}

void RefrigeratorSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeItemSelectionMenuDisplay(this);
    u32 count = rucksack->GetSize();
    left_panel = new GameMenuTilemapPanel(
        GetHardwareDmaQueue(&this->state),
        GetHardwareCommandList(&this->state),
        count, gText_Fridge_Items, true);
    left_panel->DrawFrame();
    DrawRucksackItems(count);
    right_panel = new GameMenuSpritePanel(
        GetHardwareDmaQueue(&this->state),
        GetHardwareCommandList(&this->state),
        MENU_GRID_CELLS_PER_PANEL, gText_Fridge_Title, false);
    right_panel->DrawFrame();
    tilemap = new GameSceneMenuTilemapData(this);
    DrawFridgePage(tilemap->page_index);
    InitializeStorageMenuPageDisplay(tilemap.Get());
    cursor = new GameSceneMenuCursorData(this, MENU_GRID_LEFT_FIRST);
    sprite = new GameSceneMenuSpriteData(this);
    UpdateDescription(cursor->selection);
    HardwareDisplayRegisterValue display_value;
    GetHardwareDisplayState(&this->state)->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&this->state)));
    blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&this->state)->Append(blend.object);
    bool finished = false;
    for (;;)
    {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        Update();
        if (blend.IsQueued())
            continue;
        if (finished)
            return;
        i32 previous = cursor->selection;
        switch (phase)
        {
        case STORAGE_MENU_SELECT_ITEM:
            if (static_cast<u8>(GetHardwareRepeatedKeys(&this->state) & DPAD_UP))
            {
                if (cursor->selection > MENU_GRID_RIGHT_HEADER)
                {
                    if (cursor->selection <= MENU_GRID_RIGHT_TOP_END)
                        ShowPreviousPage();
                }
                cursor->MoveUp();
                music.Start(AUDIO_SFX_MENU_CURSOR);
            }
            else if (static_cast<u8>(GetHardwareRepeatedKeys(&this->state) & DPAD_DOWN))
            {
                if (cursor->selection > MENU_GRID_RIGHT_TOP_END)
                    ShowNextPage();
                cursor->MoveDown();
                music.Start(AUDIO_SFX_MENU_CURSOR);
            }
            else if (static_cast<u8>(GetHardwareRepeatedKeys(&this->state) & DPAD_RIGHT))
            {
                cursor->MoveRight();
                music.Start(AUDIO_SFX_MENU_CURSOR);
            }
            else if (static_cast<u8>(GetHardwareRepeatedKeys(&this->state) & DPAD_LEFT))
            {
                cursor->MoveLeft();
                music.Start(AUDIO_SFX_MENU_CURSOR);
            }
            else
            {
                bool switch_panel = false;
                if (HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(&this->state), R_BUTTON)
                    || HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(&this->state), L_BUTTON))
                    switch_panel = true;
                if (switch_panel)
                {
                    cursor->SwitchPanel();
                    music.Start(AUDIO_SFX_MENU_CURSOR);
                }
                else if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & A_BUTTON))
                {
                    if (!sprite->highlight_visible)
                    {
                        if (cursor->selection <= MENU_GRID_LEFT_LAST)
                            sprite->Show(cursor->selection, 0);
                        else
                            sprite->Show(cursor->selection, tilemap->page_index);
                    }
                    else
                    {
                        i32 selection = cursor->selection;
                        if (selection == static_cast<i32>(sprite->GetHighlightedSlot()))
                        {
                            if (static_cast<i32>(sprite->GetHighlightedSlot()) > MENU_GRID_RIGHT_HEADER)
                            {
                                u32 page = tilemap->page_index;
                                if (page != sprite->GetHighlightedPage())
                                {
                                    if (MoveItem(static_cast<i32>(sprite->GetHighlightedSlot()), cursor->selection))
                                    {
                                        UpdateDescription(cursor->selection);
                                        music.Start(AUDIO_SFX_MENU_CONFIRM);
                                        sprite->Hide();
                                    }
                                    else if (phase != STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING)
                                        music.Start(AUDIO_SFX_ERROR);
                                    goto update_selection;
                                }
                            }
                            i32 source = static_cast<i32>(sprite->GetHighlightedSlot());
                            if (ExchangeHeldItem(source, sprite->GetHighlightedPage()))
                            {
                                UpdateDescription(cursor->selection);
                                music.Start(AUDIO_SFX_MENU_CONFIRM);
                                sprite->Hide();
                            }
                            else if (phase != STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING)
                                music.Start(AUDIO_SFX_ERROR);
                        }
                        else if (MoveItem(static_cast<i32>(sprite->GetHighlightedSlot()), cursor->selection))
                        {
                            UpdateDescription(cursor->selection);
                            music.Start(AUDIO_SFX_MENU_CONFIRM);
                            sprite->Hide();
                        }
                        else if (phase != STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING)
                            music.Start(AUDIO_SFX_ERROR);
                    }
                }
                else if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & B_BUTTON))
                {
                    if (sprite->highlight_visible)
                        sprite->Hide();
                    else if (!blend.IsQueued())
                    {
                        finished = true;
                        blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                        GetHardwareCommandList(&this->state)->Append(blend.object);
                    }
                }
                else if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & START_BUTTON))
                    BeginDiscard(cursor->selection);
            }
        update_selection:
            if (previous != cursor->selection)
                UpdateDescription(cursor->selection);
            break;
        case STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING:
            if (ui_update_state == UI_WINDOW_READY)
            {
                SetUiWindowChoices(&ui, gText_Fridge_Yes, gText_Fridge_No, nullptr, nullptr, nullptr, nullptr, nullptr);
                phase = STORAGE_MENU_CONFIRM_WRAPPED_ITEM_MOVE;
            }
            break;
        case STORAGE_MENU_CONFIRM_WRAPPED_ITEM_MOVE:
            if (ui_update_state == UI_WINDOW_READY)
            {
                switch (ui.GetChoiceResult())
                {
                case CHOICE_OPTION_1:
                    ConfirmWrappedItemMove(static_cast<i32>(sprite->GetHighlightedSlot()), cursor->selection);
                    break;
                case CHOICE_OPTION_2:
                    sprite->Hide();
                    break;
                }
                UpdateDescription(cursor->selection);
                phase = STORAGE_MENU_SELECT_ITEM;
            }
            break;
        case STORAGE_MENU_CONFIRM_DISCARD:
            if (ui_update_state == UI_WINDOW_READY)
            {
                if (ui.GetChoiceResult() == CHOICE_OPTION_1)
                    DiscardItem(cursor->selection);
                UpdateDescription(cursor->selection);
                phase = STORAGE_MENU_SELECT_ITEM;
            }
            break;
        case STORAGE_MENU_WAIT_MESSAGE:
            if (ui_update_state == UI_WINDOW_READY)
            {
                UpdateDescription(cursor->selection);
                phase = STORAGE_MENU_SELECT_ITEM;
            }
            break;
        }
    }
}

RefrigeratorScene::RefrigeratorScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new RefrigeratorSceneCore(image)), continuation(next)
{
}

RefrigeratorScene::~RefrigeratorScene()
{
}

SceneTransitionOwner RefrigeratorScene::Run()
{
    core->Run();
    return continuation;
}

// The leading library literal is emitted through the existing <new> dependency.
#include FOMT_TEXT_INCLUDE(scene_refrigerator.cc)
