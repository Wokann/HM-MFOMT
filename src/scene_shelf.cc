#include "constants/animations.h"
#include "constants/object_icons.h"
#include "constants/songs.h"
#include "game_menu_item_icon_ops.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_shelf.hh"
#include "hardware_blend_owner.hh"
#include "hardware_input.hh"

ShelfSceneCore::ShelfSceneCore(GameStateSaveImage * image)
    : GameSceneMenuSelectionCore(image)
    , held_item(&save->farmer.held_item)
    , rucksack(&save->farmer.rucksack)
    , shelf(save->farm.farm_house.GetShelf())
    , phase(STORAGE_MENU_SELECT_ITEM)
{
}

ShelfSceneCore::~ShelfSceneCore()
{
}

void ShelfSceneCore::DrawRucksackItems(u32 count)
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

void ShelfSceneCore::DrawShelfPage(u32 page)
{
    for (u32 slot = 0; slot < MENU_GRID_CELLS_PER_PANEL; ++slot) {
        ArticleStack stack = *shelf->GetArticleStackAt(page * MENU_GRID_CELLS_PER_PANEL + slot);
        if (!stack.IsEmpty()) {
            u16 icon = stack.GetArticle().GetIconId();
            u32 amount = stack.GetAmount();
            right_panel->SetCellIcon(slot, &gCommonIndexedResourceArchive, icon, amount);
        } else {
            right_panel->ClearCellIcon(slot);
        }
    }
}

void ShelfSceneCore::ShowNextPage()
{
    DrawShelfPage(AdvanceStorageMenuPage(tilemap.Get()));
}

void ShelfSceneCore::ShowPreviousPage()
{
    DrawShelfPage(RetreatStorageMenuPage(tilemap.Get()));
}

void ShelfSceneCore::UpdateDescription(i32 selection)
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
        if (!shelf->GetArticleStackAt(index)->IsEmpty()) {
            Article item = shelf->GetArticleStackAt(index)->GetArticle();
            text = item.GetDesc();
        }
    }
    if (text)
        SetUiWindowTextAtSpeedWithVariables(&ui, text, 0, nullptr);
    else
        SetUiWindowTextAtSpeedWithVariables(&ui, gText_Shelf_EmptyDescription, 0, nullptr);
}

bool ShelfSceneCore::ExchangeHeldItem(i32 selection, u32 page)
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
            ArticleStack stack = *shelf->GetArticleStackAt(index);
            if (IsHeldItemEmpty(held_item)) {
                if (!stack.IsEmpty()) {
                    SetHeldArticle(held_item, stack.GetArticle());
                    shelf->GetArticleStackAt(index)->SubtractAmount(1);
                    left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, stack.GetArticle().GetIconId(), 1);
                    if (tilemap->page_index == page) {
                        if (shelf->GetArticleStackAt(index)->IsEmpty())
                            right_panel->ClearCellIcon(GetItemIndex(selection, 0));
                        else
                            right_panel->SetCellQuantity(GetItemIndex(selection, 0),
                                shelf->GetArticleStackAt(index)->GetAmount());
                    }
                }
            } else {
                switch (held_item->GetKind()) {
                case HELD_ITEM_KIND_ARTICLE: {
                    Article held = held_item->GetArticle();
                    if (!stack.IsEmpty()) {
                        if (stack.GetAmount() > 1)
                            result = false;
                        else if (!IsHeldItemWrapped(held_item)) {
                            ClearHeldItem(held_item);
                            SetHeldArticle(held_item, stack.GetArticle());
                            *shelf->GetArticleStackAt(index) = ArticleStack(held, 1);
                            left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, stack.GetArticle().GetIconId(), 1);
                            if (tilemap->page_index == page) {
                                right_panel->SetCellIcon(GetItemIndex(selection, 0),
                                    &gCommonIndexedResourceArchive, held.GetIconId(), 1);
                            }
                        } else {
                            if (held.GetId() != stack.GetArticle().GetId()) {
                                SetUiWindowTextAtSpeedWithVariables(&ui, gText_Shelf_WrappedGiftWarning, 0, nullptr);
                                phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                            }
                            result = false;
                        }
                    } else {
                        if (!IsHeldItemWrapped(held_item)) {
                            ClearHeldItem(held_item);
                            *shelf->GetArticleStackAt(index) = ArticleStack(held, 1);
                            left_panel->ClearHeaderIcon();
                            if (tilemap->page_index == page) {
                                right_panel->SetCellIcon(GetItemIndex(selection, 0),
                                    &gCommonIndexedResourceArchive, held.GetIconId(), 1);
                            }
                        } else {
                            SetUiWindowTextAtSpeedWithVariables(&ui, gText_Shelf_WrappedGiftWarning, 0, nullptr);
                            phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                            result = false;
                        }
                    }
                    break;
                }
                case HELD_ITEM_KIND_FOOD:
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

bool ShelfSceneCore::MoveItem(i32 source_selection, i32 destination_selection)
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
        } else if (static_cast<i32>(held_item->GetKind()) != HELD_ITEM_KIND_ARTICLE) {
            success = false;
        } else {
            RucksackItem held = MakeRucksackItemFromHeldItem(held_item);
            Article article = held.GetArticle();
            i32 destination = GetItemIndex(destination_selection, tilemap->page_index);
            ArticleStack stack = *shelf->GetArticleStackAt(destination);

            if (stack.IsEmpty()) {
                if (!held.IsWrapped()) {
                    ClearHeldItem(held_item);
                    *shelf->GetArticleStackAt(destination) = ArticleStack(held.GetArticle(), 1);
                    left_panel->ClearHeaderIcon();
                    right_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                        &gCommonIndexedResourceArchive, article.GetIconId(), 1);
                } else {
                    SetUiWindowTextAtSpeedWithVariables(&ui, gText_Shelf_WrappedGiftWarning, 0, nullptr);
                    phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                    success = false;
                }
            } else {
                if (article.GetId() != stack.GetArticle().GetId()) {
                    if (stack.GetAmount() == 1) {
                        success = ExchangeHeldItem(destination_selection, tilemap->page_index);
                    } else {
                        success = false;
                    }
                } else if (stack.GetAmount() == ArticleStack::MAX_AMOUNT) {
                    success = false;
                } else if (!held.IsWrapped()) {
                    ClearHeldItem(held_item);
                    shelf->GetArticleStackAt(destination)->AddAmount(1);
                    left_panel->ClearHeaderIcon();
                    right_panel->SetCellQuantity(GetItemIndex(destination_selection, 0),
                        shelf->GetArticleStackAt(destination)->GetAmount());
                } else {
                    SetUiWindowTextAtSpeedWithVariables(&ui, gText_Shelf_WrappedGiftWarning, 0, nullptr);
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
            ArticleStack stack = *shelf->GetArticleStackAt(destination);

            if (item.IsEmpty()) {
                if (!stack.IsEmpty()) {
                    Article article = stack.GetArticle();
                    rucksack->GetItemAt(GetItemIndex(source_selection, 0)) = RucksackItem(article);
                    shelf->GetArticleStackAt(destination)->SubtractAmount(1);
                    left_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                        &gCommonIndexedResourceArchive, article.GetIconId(), 1);
                    if (shelf->GetArticleStackAt(destination)->IsEmpty()) {
                        right_panel->ClearCellIcon(GetItemIndex(destination_selection, 0));
                    } else {
                        right_panel->SetCellQuantity(GetItemIndex(destination_selection, 0),
                            shelf->GetArticleStackAt(destination)->GetAmount());
                    }
                }
            } else if (stack.IsEmpty()) {
                if (static_cast<i32>(item.GetKind()) != RucksackItem::KIND_ARTICLE) {
                    success = false;
                } else if (item.IsWrapped()) {
                    SetUiWindowTextAtSpeedWithVariables(&ui, gText_Shelf_WrappedGiftWarning, 0, nullptr);
                    phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                    success = false;
                } else {
                    Article article = item.GetArticle();
                    *shelf->GetArticleStackAt(destination) = ArticleStack(article, 1);
                    rucksack->GetItemAt(GetItemIndex(source_selection, 0)) = RucksackItem();
                    left_panel->ClearCellIcon(GetItemIndex(source_selection, 0));
                    right_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                        &gCommonIndexedResourceArchive, article.GetIconId(), 1);
                }
            } else if (static_cast<i32>(item.GetKind()) != RucksackItem::KIND_ARTICLE) {
                success = false;
            } else {
                Article article = item.GetArticle();
                Article stored_article = stack.GetArticle();

                if (article.GetId() != stored_article.GetId() && stack.GetAmount() != 1) {
                    success = false;
                } else if (article.GetId() != stored_article.GetId() && stack.GetAmount() == 1) {
                    if (item.IsWrapped()) {
                        SetUiWindowTextAtSpeedWithVariables(&ui, gText_Shelf_WrappedGiftWarning, 0, nullptr);
                        phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                        success = false;
                    } else {
                        *shelf->GetArticleStackAt(destination) = ArticleStack(article, 1);
                        rucksack->GetItemAt(GetItemIndex(source_selection, 0)) = RucksackItem(stored_article);
                        left_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                            &gCommonIndexedResourceArchive, stored_article.GetIconId(), 1);
                        right_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                            &gCommonIndexedResourceArchive, article.GetIconId(), 1);
                    }
                } else if (stack.GetAmount() == ArticleStack::MAX_AMOUNT) {
                    success = false;
                } else if (item.IsWrapped()) {
                    SetUiWindowTextAtSpeedWithVariables(&ui, gText_Shelf_WrappedGiftWarning, 0, nullptr);
                    phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                    success = false;
                } else {
                    shelf->GetArticleStackAt(destination)->AddAmount(1);
                    rucksack->GetItemAt(GetItemIndex(source_selection, 0)) = RucksackItem();
                    left_panel->ClearCellIcon(GetItemIndex(source_selection, 0));
                    right_panel->SetCellQuantity(GetItemIndex(destination_selection, 0),
                        shelf->GetArticleStackAt(destination)->GetAmount());
                }
            }
        }
    } else {
        // The cursor may have changed pages since the source was selected.
        i32 source = GetItemIndex(source_selection, sprite->GetHighlightedPage());

        if (destination_selection <= MENU_GRID_LEFT_LAST) {
            ArticleStack stack = *shelf->GetArticleStackAt(source);
            RucksackItem item = rucksack->GetItemAt(GetItemIndex(destination_selection, 0));

            if (!stack.IsEmpty() || !item.IsEmpty()) {
                if (item.IsEmpty()) {
                    rucksack->GetItemAt(GetItemIndex(destination_selection, 0)) = RucksackItem(stack.GetArticle());
                    shelf->GetArticleStackAt(source)->SubtractAmount(1);
                    left_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                        &gCommonIndexedResourceArchive, stack.GetArticle().GetIconId(), 1);
                    if (sprite->GetHighlightedPage() == tilemap->page_index) {
                        if (shelf->GetArticleStackAt(source)->IsEmpty()) {
                            right_panel->ClearCellIcon(GetItemIndex(source_selection, 0));
                        } else {
                            right_panel->SetCellQuantity(GetItemIndex(source_selection, 0),
                                shelf->GetArticleStackAt(source)->GetAmount());
                        }
                    }
                } else if (stack.IsEmpty()) {
                    if (static_cast<i32>(item.GetKind()) == RucksackItem::KIND_ARTICLE) {
                        if (item.IsWrapped()) {
                            SetUiWindowTextAtSpeedWithVariables(&ui,
                                gText_Shelf_WrappedGiftWarning, 0, nullptr);
                            phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                            success = false;
                        } else {
                            rucksack->GetItemAt(GetItemIndex(destination_selection, 0)) = RucksackItem();
                            *shelf->GetArticleStackAt(source) = ArticleStack(item.GetArticle(), 1);
                            left_panel->ClearCellIcon(GetItemIndex(destination_selection, 0));
                            if (sprite->GetHighlightedPage() == tilemap->page_index) {
                                right_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                                    &gCommonIndexedResourceArchive, item.GetArticle().GetIconId(), 1);
                            }
                        }
                    } else {
                        success = false;
                    }
                } else if (static_cast<i32>(item.GetKind()) != RucksackItem::KIND_ARTICLE) {
                    success = false;
                } else {
                    Article article = item.GetArticle();
                    Article stored_article = stack.GetArticle();

                    if (stored_article.GetId() != article.GetId() && stack.GetAmount() != 1) {
                        success = false;
                    } else if (stored_article.GetId() != article.GetId() && stack.GetAmount() == 1) {
                        if (item.IsWrapped()) {
                            SetUiWindowTextAtSpeedWithVariables(&ui,
                                gText_Shelf_WrappedGiftWarning, 0, nullptr);
                            phase = STORAGE_MENU_WAIT_WRAPPED_ITEM_WARNING;
                            success = false;
                        } else {
                            *shelf->GetArticleStackAt(source) = ArticleStack(article, 1);
                            rucksack->GetItemAt(GetItemIndex(destination_selection, 0)) =
                                RucksackItem(stored_article);
                            left_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                                &gCommonIndexedResourceArchive, stored_article.GetIconId(), 1);
                            if (sprite->GetHighlightedPage() == tilemap->page_index) {
                                right_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                                    &gCommonIndexedResourceArchive, article.GetIconId(), 1);
                            }
                        }
                    }
                }
            }
        } else {
            i32 destination = GetItemIndex(destination_selection, tilemap->page_index);
            ArticleStack source_stack = *shelf->GetArticleStackAt(source);
            ArticleStack destination_stack = *shelf->GetArticleStackAt(destination);

            if (!source_stack.IsEmpty() || !destination_stack.IsEmpty()) {
                if (source_stack.IsEmpty()) {
                    *shelf->GetArticleStackAt(source) = destination_stack;
                    *shelf->GetArticleStackAt(destination) = ArticleStack();
                    right_panel->ClearCellIcon(GetItemIndex(destination_selection, 0));
                    if (sprite->GetHighlightedPage() == tilemap->page_index) {
                        right_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                            &gCommonIndexedResourceArchive,
                            destination_stack.GetArticle().GetIconId(), destination_stack.GetAmount());
                    }
                } else if (destination_stack.IsEmpty()) {
                    *shelf->GetArticleStackAt(source) = ArticleStack();
                    *shelf->GetArticleStackAt(destination) = source_stack;
                    right_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                        &gCommonIndexedResourceArchive,
                        source_stack.GetArticle().GetIconId(), source_stack.GetAmount());
                    if (sprite->GetHighlightedPage() == tilemap->page_index) {
                        right_panel->ClearCellIcon(GetItemIndex(source_selection, 0));
                    }
                } else {
                    if (source_stack.GetArticle().GetId() == destination_stack.GetArticle().GetId()) {
                        u32 room = ArticleStack::MAX_AMOUNT - destination_stack.GetAmount();

                        if (room >= source_stack.GetAmount()) {
                            *shelf->GetArticleStackAt(source) = ArticleStack();
                            shelf->GetArticleStackAt(destination)->AddAmount(source_stack.GetAmount());
                            right_panel->SetCellQuantity(GetItemIndex(destination_selection, 0),
                                shelf->GetArticleStackAt(destination)->GetAmount());
                            if (sprite->GetHighlightedPage() == tilemap->page_index) {
                                right_panel->ClearCellIcon(GetItemIndex(source_selection, 0));
                            }
                        } else {
                            shelf->GetArticleStackAt(source)->SubtractAmount(
                                ArticleStack::MAX_AMOUNT - destination_stack.GetAmount());
                            shelf->GetArticleStackAt(destination)->AddAmount(
                                ArticleStack::MAX_AMOUNT - destination_stack.GetAmount());
                            right_panel->SetCellQuantity(GetItemIndex(destination_selection, 0),
                                shelf->GetArticleStackAt(destination)->GetAmount());
                            if (sprite->GetHighlightedPage() == tilemap->page_index) {
                                right_panel->SetCellQuantity(GetItemIndex(source_selection, 0),
                                    shelf->GetArticleStackAt(source)->GetAmount());
                            }
                        }
                    } else {
                        *shelf->GetArticleStackAt(source) = destination_stack;
                        *shelf->GetArticleStackAt(destination) = source_stack;
                        right_panel->SetCellIcon(GetItemIndex(destination_selection, 0),
                            &gCommonIndexedResourceArchive,
                            source_stack.GetArticle().GetIconId(), source_stack.GetAmount());
                        if (sprite->GetHighlightedPage() == tilemap->page_index) {
                            right_panel->SetCellIcon(GetItemIndex(source_selection, 0),
                                &gCommonIndexedResourceArchive,
                                destination_stack.GetArticle().GetIconId(), destination_stack.GetAmount());
                        }
                    }
                }
            }
        }
    }

    return success;
}

void ShelfSceneCore::ConfirmWrappedItemMove(i32 source, i32 destination)
{
    if (source == MENU_GRID_LEFT_HEADER) {
        Article item = held_item->GetArticle();
        u32 index = GetItemIndex(destination, tilemap->page_index);
        ArticleStack stack = *shelf->GetArticleStackAt(index);
        if (!stack.IsEmpty()) {
            Article previous = stack.GetArticle();
            if (item.GetId() == previous.GetId()) {
                shelf->GetArticleStackAt(index)->AddAmount(1);
                ClearHeldItem(held_item);
                left_panel->ClearHeaderIcon();
                right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                    shelf->GetArticleStackAt(index)->GetAmount());
            } else {
                *shelf->GetArticleStackAt(index) = ArticleStack(item, 1);
                ClearHeldItem(held_item);
                SetHeldArticle(held_item, previous);

                left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, previous.GetIconId(), 1);

                right_panel->SetCellIcon(GetItemIndex(destination, 0), &gCommonIndexedResourceArchive, item.GetIconId(), 1);
            }
        } else {
            *shelf->GetArticleStackAt(index) = ArticleStack(item, 1);
            ClearHeldItem(held_item);
            left_panel->ClearHeaderIcon();

            right_panel->SetCellIcon(GetItemIndex(destination, 0), &gCommonIndexedResourceArchive, item.GetIconId(), 1);
        }
    } else if (source <= MENU_GRID_LEFT_LAST) {
        Article item = rucksack->GetItemAt(GetItemIndex(source, 0)).GetArticle();
        u32 index = GetItemIndex(destination, tilemap->page_index);
        ArticleStack stack = *shelf->GetArticleStackAt(index);
        if (!stack.IsEmpty()) {
            Article previous = stack.GetArticle();
            if (item.GetId() == previous.GetId()) {
                shelf->GetArticleStackAt(index)->AddAmount(1);
                rucksack->GetItemAt(GetItemIndex(source, 0)) = RucksackItem();
                left_panel->ClearCellIcon(GetItemIndex(source, 0));
                right_panel->SetCellQuantity(GetItemIndex(destination, 0),
                    shelf->GetArticleStackAt(index)->GetAmount());
            } else {
                *shelf->GetArticleStackAt(index) = ArticleStack(item, 1);
                rucksack->GetItemAt(GetItemIndex(source, 0)) = RucksackItem(previous);

                left_panel->SetCellIcon(GetItemIndex(source, 0), &gCommonIndexedResourceArchive, previous.GetIconId(), 1);

                right_panel->SetCellIcon(GetItemIndex(destination, 0), &gCommonIndexedResourceArchive, item.GetIconId(), 1);
            }
        } else {
            *shelf->GetArticleStackAt(index) = ArticleStack(item, 1);
            rucksack->GetItemAt(GetItemIndex(source, 0)) = RucksackItem();
            left_panel->ClearCellIcon(GetItemIndex(source, 0));

            right_panel->SetCellIcon(GetItemIndex(destination, 0), &gCommonIndexedResourceArchive, item.GetIconId(), 1);
        }
    } else {
        if (source == destination)
            destination = MENU_GRID_LEFT_HEADER;
        u32 index = GetItemIndex(source, sprite->GetHighlightedPage());
        ArticleStack stack = *shelf->GetArticleStackAt(index);
        if (destination == MENU_GRID_LEFT_HEADER) {
            Article previous = held_item->GetArticle();
            if (!stack.IsEmpty()) {
                Article item = shelf->GetArticleStackAt(index)->GetArticle();
                if (item.GetId() != previous.GetId()) {
                    ClearHeldItem(held_item);
                    SetHeldArticle(held_item, item);
                    *shelf->GetArticleStackAt(index) = ArticleStack(previous, 1);

                    left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, item.GetIconId(), 1);
                    u32 visible_page = tilemap->page_index;
                    if (visible_page == sprite->GetHighlightedPage()) {

                        right_panel->SetCellIcon(GetItemIndex(source, 0), &gCommonIndexedResourceArchive, previous.GetIconId(), 1);
                    }
                }
            } else {
                *shelf->GetArticleStackAt(index) = ArticleStack(previous, 1);
                ClearHeldItem(held_item);
                left_panel->ClearHeaderIcon();
                u32 visible_page = tilemap->page_index;
                if (visible_page == sprite->GetHighlightedPage()) {

                    right_panel->SetCellIcon(GetItemIndex(source, 0), &gCommonIndexedResourceArchive, previous.GetIconId(), 1);
                }
            }
        } else {
            Article previous = rucksack->GetItemAt(GetItemIndex(destination, 0)).GetArticle();
            if (!stack.IsEmpty()) {
                Article item = shelf->GetArticleStackAt(index)->GetArticle();
                if (item.GetId() != previous.GetId()) {
                    rucksack->GetItemAt(GetItemIndex(destination, 0)) = RucksackItem(item);
                    *shelf->GetArticleStackAt(index) = ArticleStack(previous, 1);

                    left_panel->SetCellIcon(GetItemIndex(destination, 0), &gCommonIndexedResourceArchive, item.GetIconId(), 1);
                    u32 visible_page = tilemap->page_index;
                    if (visible_page == sprite->GetHighlightedPage()) {

                        right_panel->SetCellIcon(GetItemIndex(source, 0), &gCommonIndexedResourceArchive, previous.GetIconId(), 1);
                    }
                }
            } else {
                *shelf->GetArticleStackAt(index) = ArticleStack(previous, 1);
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

void ShelfSceneCore::BeginDiscard(i32 selection)
{
    if (selection == MENU_GRID_LEFT_HEADER) {
        if (IsHeldItemEmpty(held_item))
            return;
        switch (held_item->GetKind()) {
        case HELD_ITEM_KIND_FOOD:
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_Shelf_Yes, gText_Shelf_No, nullptr);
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
                    gText_Shelf_Yes, gText_Shelf_No, nullptr);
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
                    gText_Shelf_Yes, gText_Shelf_No, nullptr);
                phase = STORAGE_MENU_CONFIRM_DISCARD;
            }
        } else {
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_Shelf_Yes, gText_Shelf_No, nullptr);
            phase = STORAGE_MENU_CONFIRM_DISCARD;
        }
    } else {
        ArticleStack item = *shelf->GetArticleStackAt(GetItemIndex(selection, tilemap->page_index));
        GameMenuItemIcon const & icon = *right_panel->GetCellIcon(GetItemIndex(selection, 0));
        if (IsMenuItemIconEmpty(&icon))
            return;
        if (!item.GetArticle().CanBeDiscarded()) {
            SetUiWindowTextAtSpeedWithVariables(&ui,
                gItemDiscardCannotDiscardTextRef, 0, nullptr);
            phase = STORAGE_MENU_WAIT_MESSAGE;
            music.Start(AUDIO_SFX_ERROR);
        } else {
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_Shelf_Yes, gText_Shelf_No, nullptr);
            phase = STORAGE_MENU_CONFIRM_DISCARD;
        }
    }
}

void ShelfSceneCore::DiscardItem(i32 selection)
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
        ArticleStack * slot = shelf->GetArticleStackAt(index);
        ArticleStack empty;
        memcpy(slot, &empty, sizeof(empty));
        right_panel->ClearCellIcon(GetItemIndex(selection, 0));
    }
}

void ShelfSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeItemSelectionMenuDisplay(this);
    u32 count = rucksack->GetSize();
    left_panel = new GameMenuTilemapPanel(
        GetHardwareDmaQueue(&this->state),
        GetHardwareCommandList(&this->state),
        count, gText_Shelf_Items, true);
    left_panel->DrawFrame();
    DrawRucksackItems(count);
    right_panel = new GameMenuSpritePanel(
        GetHardwareDmaQueue(&this->state),
        GetHardwareCommandList(&this->state),
        MENU_GRID_CELLS_PER_PANEL, gText_Shelf_Title, false);
    right_panel->DrawFrame();
    tilemap = new GameSceneMenuTilemapData(this);
    DrawShelfPage(tilemap->page_index);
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
                SetUiWindowChoices(&ui, gText_Shelf_Yes, gText_Shelf_No, nullptr, nullptr, nullptr, nullptr, nullptr);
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

ShelfScene::ShelfScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new ShelfSceneCore(image)), continuation(next)
{
}

ShelfScene::~ShelfScene()
{
}

SceneTransitionOwner ShelfScene::Run()
{
    core->Run();
    return continuation;
}

// Preserve independent runtime literals until their original emission is recovered.
#include FOMT_TEXT_INCLUDE(scene_shelf.cc)
