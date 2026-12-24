#include "constants/animations.h"
#include "constants/articles.h"
#include "constants/object_icons.h"
#include "constants/songs.h"
#include "game_menu_item_icon_ops.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "game_scene.hh"
#include "game_state.hh"
#include "scene_rucksack.hh"
#include "game_menu.hh"
#include "held_item.hh"
#include "ui_state.hh"
#include "game_menu_panels.hh"
#include "hardware_blend_owner.hh"
#include "hardware_input.hh"

RucksackMenuCore::RucksackMenuCore(GameStateSaveImage * image)
    : GameSceneMenuSelectionCore(image)
{
    held_tool = &save->farmer.held_tool;
    held_item = &save->farmer.held_item;
    rucksack = &save->farmer.rucksack;
    phase = RUCKSACK_MENU_SELECT_ITEM;
}

RucksackMenuCore::~RucksackMenuCore() {}

bool RucksackMenuCore::ExchangeHeldSlot(i32 selection)
{
    bool success = true;
    if (selection != MENU_GRID_RIGHT_HEADER && selection != MENU_GRID_LEFT_HEADER) {
        if (selection <= MENU_GRID_LEFT_LAST) {
            if (held_tool->IsEmpty()) {
                GameMenuItemIcon icon = *left_panel->GetCellIcon(GetItemIndex(selection, 0));
                if (!IsMenuItemIconEmpty(&icon)) {
                    left_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), GetMenuItemIconQuantity(&icon));
                    left_panel->ClearCellIcon(GetItemIndex(selection, 0));
                    ToolStack selected = rucksack->ExtractToolAt(GetItemIndex(selection, 0));
                    *held_tool = selected;
                }
            } else {
                GameMenuItemIcon held_icon = *left_panel->GetHeaderIcon();
                GameMenuItemIcon slot_icon = *left_panel->GetCellIcon(GetItemIndex(selection, 0));
                ToolStack previous = *held_tool;
                if (IsCursedTool(previous.GetTool())) {
                    SetUiWindowTextAtSpeedWithVariables(&ui, gItemDiscardCursedTextRef, 0, nullptr);
                    phase = RUCKSACK_MENU_WAIT_MESSAGE;
                    success = false;
                } else if (!IsMenuItemIconEmpty(&slot_icon)) {
                    ToolStack selected = rucksack->GetToolAt(GetItemIndex(selection, 0));
                    if (previous.GetTool().GetId() == selected.GetTool().GetId()) {
                        u32 remaining = ToolStack::MAX_AMOUNT - previous.GetAmount();
                        if (remaining >= selected.GetAmount()) {
                            held_tool->AddAmount(selected.GetAmount());
                            rucksack->ExtractToolAt(GetItemIndex(selection, 0));
                            left_panel->SetHeaderQuantity(held_tool->GetAmount());
                            left_panel->ClearCellIcon(GetItemIndex(selection, 0));
                        } else {
                            held_tool->AddAmount(remaining);
                            rucksack->GetToolAt(GetItemIndex(selection, 0)).SubtractAmount(remaining);
                            left_panel->SetHeaderQuantity(held_tool->GetAmount());
                            left_panel->SetCellQuantity(GetItemIndex(selection, 0), rucksack->GetToolAt(GetItemIndex(selection, 0)).GetAmount());
                        }
                    } else {
                        left_panel->SetHeaderIcon(slot_icon.GetTiles(), slot_icon.GetPalette(), GetMenuItemIconQuantity(&slot_icon));
                        left_panel->SetCellIcon(GetItemIndex(selection, 0), held_icon.GetTiles(), held_icon.GetPalette(), GetMenuItemIconQuantity(&held_icon));
                        *held_tool = rucksack->ExtractToolAt(GetItemIndex(selection, 0));
                        rucksack->GetToolAt(GetItemIndex(selection, 0)) = previous;
                    }
                } else {
                    left_panel->ClearHeaderIcon();
                    left_panel->SetCellIcon(GetItemIndex(selection, 0), held_icon.GetTiles(), held_icon.GetPalette(), GetMenuItemIconQuantity(&held_icon));
                    rucksack->GetToolAt(GetItemIndex(selection, 0)) = *held_tool;
                    *held_tool = ToolStack();
                }
            }
        } else {
            if (IsHeldItemEmpty(held_item)) {
                GameMenuItemIcon icon = *right_panel->GetCellIcon(GetItemIndex(selection, 0));
                if (!IsMenuItemIconEmpty(&icon)) {
                    right_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), 1);
                    right_panel->ClearCellIcon(GetItemIndex(selection, 0));
                    RucksackItem selected = rucksack->ExtractItemAt(GetItemIndex(selection, 0));
                    SetHeldItemFromRucksack(held_item, selected);
                }
            } else {
                switch (held_item->GetKind()) {
                case HELD_ITEM_KIND_FOOD:
                case HELD_ITEM_KIND_ARTICLE:
                {
                    GameMenuItemIcon icon = *right_panel->GetCellIcon(GetItemIndex(selection, 0));
                    GameMenuItemIcon held_icon = *right_panel->GetHeaderIcon();
                    if (!IsMenuItemIconEmpty(&icon)) {
                        right_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), 1);
                        right_panel->SetCellIcon(GetItemIndex(selection, 0), held_icon.GetTiles(), held_icon.GetPalette(), 1);
                        RucksackItem previous = MakeRucksackItemFromHeldItem(held_item);
                        ClearHeldItem(held_item);
                        RucksackItem selected = rucksack->ExtractItemAt(GetItemIndex(selection, 0));
                        rucksack->GetItemAt(GetItemIndex(selection, 0)) = previous;
                        SetHeldItemFromRucksack(held_item, selected);
                    } else {
                        right_panel->ClearHeaderIcon();
                        right_panel->SetCellIcon(GetItemIndex(selection, 0), held_icon.GetTiles(), held_icon.GetPalette(), 1);
                        RucksackItem previous = MakeRucksackItemFromHeldItem(held_item);
                        ClearHeldItem(held_item);
                        rucksack->GetItemAt(GetItemIndex(selection, 0)) = previous;
                    }
                    break;
                }
                case HELD_ITEM_KIND_DOG:
                case HELD_ITEM_KIND_CHICKEN:
                case HELD_ITEM_KIND_BASKET:
                    success = false;
                    break;
                case HELD_ITEM_KIND_ACTOR_GRAPHIC:
                    break;
                }
            }
        }
    }
    return success;
}

bool RucksackMenuCore::MoveSlot(i32 source, i32 destination)
{
    bool success = true;
    if (destination == MENU_GRID_LEFT_HEADER || destination == MENU_GRID_RIGHT_HEADER) {
        success = ExchangeHeldSlot(source);
    } else if (source == MENU_GRID_LEFT_HEADER) {
        if (held_tool->IsEmpty()) {
            GameMenuItemIcon icon = *left_panel->GetCellIcon(GetItemIndex(destination, 0));
            if (!IsMenuItemIconEmpty(&icon)) {
                left_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), GetMenuItemIconQuantity(&icon));
                left_panel->ClearCellIcon(GetItemIndex(destination, 0));
                ToolStack taken = rucksack->ExtractToolAt(GetItemIndex(destination, 0));
                *held_tool = taken;
            }
        } else {
            GameMenuItemIcon header = *left_panel->GetHeaderIcon();
            GameMenuItemIcon icon = *left_panel->GetCellIcon(GetItemIndex(destination, 0));
            ToolStack held = *held_tool;
            if (IsCursedTool(held.GetTool())) {
                SetUiWindowTextAtSpeedWithVariables(&ui, gItemDiscardCursedTextRef, 0, nullptr);
                phase = RUCKSACK_MENU_WAIT_MESSAGE;
                success = false;
            } else if (!IsMenuItemIconEmpty(&icon)) {
                ToolStack target = rucksack->GetToolAt(GetItemIndex(destination, 0));
                if (held.GetTool().GetId() == target.GetTool().GetId()) {
                    u32 space = ToolStack::MAX_AMOUNT - target.GetAmount();
                    if (space >= held.GetAmount()) {
                        rucksack->GetToolAt(GetItemIndex(destination, 0)).AddAmount(held.GetAmount());
                        *held_tool = ToolStack();
                        left_panel->SetCellQuantity(GetItemIndex(destination, 0),
                            rucksack->GetToolAt(GetItemIndex(destination, 0)).GetAmount());
                        left_panel->ClearHeaderIcon();
                    } else {
                        rucksack->GetToolAt(GetItemIndex(destination, 0)).AddAmount(space);
                        held_tool->SubtractAmount(space);
                        left_panel->SetHeaderQuantity(held_tool->GetAmount());
                        left_panel->SetCellQuantity(GetItemIndex(destination, 0),
                            rucksack->GetToolAt(GetItemIndex(destination, 0)).GetAmount());
                    }
                } else {
                    left_panel->SetHeaderIcon(icon.GetTiles(), icon.GetPalette(), GetMenuItemIconQuantity(&icon));
                    left_panel->SetCellIcon(GetItemIndex(destination, 0), header.GetTiles(),
                        header.GetPalette(), GetMenuItemIconQuantity(&header));
                    *held_tool = rucksack->ExtractToolAt(GetItemIndex(destination, 0));
                    rucksack->GetToolAt(GetItemIndex(destination, 0)) = held;
                }
            } else {
                left_panel->ClearHeaderIcon();
                left_panel->SetCellIcon(GetItemIndex(destination, 0), header.GetTiles(),
                    header.GetPalette(), GetMenuItemIconQuantity(&header));
                rucksack->GetToolAt(GetItemIndex(destination, 0)) = *held_tool;
                *held_tool = ToolStack();
            }
        }
    } else if (source == MENU_GRID_RIGHT_HEADER) {
        success = ExchangeHeldSlot(destination);
    } else if (source <= MENU_GRID_LEFT_LAST) {
        ToolStack item = rucksack->GetToolAt(GetItemIndex(source, 0));
        ToolStack target = rucksack->GetToolAt(GetItemIndex(destination, 0));
        GameMenuItemIcon source_icon = *left_panel->GetCellIcon(GetItemIndex(source, 0));
        GameMenuItemIcon target_icon = *left_panel->GetCellIcon(GetItemIndex(destination, 0));
        if (item.IsEmpty() && target.IsEmpty()) {
        } else if (item.IsEmpty()) {
            rucksack->GetToolAt(GetItemIndex(source, 0)) = target;
            rucksack->ExtractToolAt(GetItemIndex(destination, 0));
            left_panel->ClearCellIcon(GetItemIndex(destination, 0));
            left_panel->SetCellIcon(GetItemIndex(source, 0), target_icon.GetTiles(),
                target_icon.GetPalette(), GetMenuItemIconQuantity(&target_icon));
        } else if (target.IsEmpty()) {
            rucksack->GetToolAt(GetItemIndex(destination, 0)) = item;
            rucksack->ExtractToolAt(GetItemIndex(source, 0));
            left_panel->ClearCellIcon(GetItemIndex(source, 0));
            left_panel->SetCellIcon(GetItemIndex(destination, 0), source_icon.GetTiles(),
                source_icon.GetPalette(), GetMenuItemIconQuantity(&source_icon));
        } else if (item.GetTool().GetId() == target.GetTool().GetId()) {
            u32 space = ToolStack::MAX_AMOUNT - target.GetAmount();
            if (space > item.GetAmount()) {
                rucksack->GetToolAt(GetItemIndex(destination, 0)).AddAmount(item.GetAmount());
                rucksack->GetToolAt(GetItemIndex(source, 0)) = ToolStack();
                left_panel->SetCellQuantity(GetItemIndex(destination, 0),
                    rucksack->GetToolAt(GetItemIndex(destination, 0)).GetAmount());
                left_panel->ClearCellIcon(GetItemIndex(source, 0));
            } else {
                rucksack->GetToolAt(GetItemIndex(destination, 0)).AddAmount(space);
                rucksack->GetToolAt(GetItemIndex(source, 0)).SubtractAmount(space);
                left_panel->SetCellQuantity(GetItemIndex(source, 0),
                    rucksack->GetToolAt(GetItemIndex(source, 0)).GetAmount());
                left_panel->SetCellQuantity(GetItemIndex(destination, 0),
                    rucksack->GetToolAt(GetItemIndex(destination, 0)).GetAmount());
            }
        } else {
            rucksack->GetToolAt(GetItemIndex(source, 0)) = target;
            rucksack->GetToolAt(GetItemIndex(destination, 0)) = item;
            left_panel->SetCellIcon(GetItemIndex(source, 0), target_icon.GetTiles(),
                target_icon.GetPalette(), GetMenuItemIconQuantity(&target_icon));
            left_panel->SetCellIcon(GetItemIndex(destination, 0), source_icon.GetTiles(),
                source_icon.GetPalette(), GetMenuItemIconQuantity(&source_icon));
        }
    } else if (source == MENU_GRID_RIGHT_HEADER) {
        // The original rechecks the item header at the column boundary.
        success = ExchangeHeldSlot(destination);
    } else {
        GameMenuItemIcon source_icon = *right_panel->GetCellIcon(GetItemIndex(source, 0));
        GameMenuItemIcon target_icon = *right_panel->GetCellIcon(GetItemIndex(destination, 0));
        RucksackItem item = rucksack->GetItemAt(GetItemIndex(source, 0));
        RucksackItem target = rucksack->GetItemAt(GetItemIndex(destination, 0));
        if (item.IsEmpty() && target.IsEmpty()) {
        } else if (item.IsEmpty()) {
            rucksack->GetItemAt(GetItemIndex(source, 0)) = target;
            rucksack->GetItemAt(GetItemIndex(destination, 0)) = RucksackItem();
            right_panel->SetCellIcon(GetItemIndex(source, 0), target_icon.GetTiles(), target_icon.GetPalette(), 1);
            right_panel->ClearCellIcon(GetItemIndex(destination, 0));
        } else if (target.IsEmpty()) {
            rucksack->GetItemAt(GetItemIndex(source, 0)) = RucksackItem();
            rucksack->GetItemAt(GetItemIndex(destination, 0)) = item;
            right_panel->ClearCellIcon(GetItemIndex(source, 0));
            right_panel->SetCellIcon(GetItemIndex(destination, 0), source_icon.GetTiles(), source_icon.GetPalette(), 1);
        } else {
            rucksack->GetItemAt(GetItemIndex(source, 0)) = target;
            rucksack->GetItemAt(GetItemIndex(destination, 0)) = item;
            right_panel->SetCellIcon(GetItemIndex(source, 0), target_icon.GetTiles(), target_icon.GetPalette(), 1);
            right_panel->SetCellIcon(GetItemIndex(destination, 0), source_icon.GetTiles(), source_icon.GetPalette(), 1);
        }
    }
    return success;
}

void RucksackMenuCore::BeginDiscard(i32 selection)
{
    if (selection <= MENU_GRID_LEFT_LAST) {
        GameMenuItemIcon const * icon;
        if (selection == MENU_GRID_LEFT_HEADER)
            icon = left_panel->GetHeaderIcon();
        else
            icon = left_panel->GetCellIcon(GetItemIndex(selection, 0));
        if (!IsMenuItemIconEmpty(icon)) {
            SetUiWindowTextAtSpeedWithVariables(&ui,
                gItemDiscardCannotDiscardTextRef, 0, nullptr);
            phase = RUCKSACK_MENU_WAIT_MESSAGE;
            music.Start(AUDIO_SFX_ERROR);
        }
    } else if (selection == MENU_GRID_RIGHT_HEADER) {
        if (IsHeldItemEmpty(held_item))
            return;
        switch (held_item->GetKind()) {
        case HELD_ITEM_KIND_FOOD:
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_HomeStorage_ConfirmationYes, gText_HomeStorage_ConfirmationNo, nullptr);
            phase = RUCKSACK_MENU_CONFIRM_DISCARD;
            break;
        case HELD_ITEM_KIND_ARTICLE:
            if (!held_item->GetArticle().CanBeDiscarded()) {
                SetUiWindowTextAtSpeedWithVariables(&ui,
                    gItemDiscardCannotDiscardTextRef, 0, nullptr);
                phase = RUCKSACK_MENU_WAIT_MESSAGE;
                music.Start(AUDIO_SFX_ERROR);
            } else {
                ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                    gText_HomeStorage_ConfirmationYes, gText_HomeStorage_ConfirmationNo, nullptr);
                phase = RUCKSACK_MENU_CONFIRM_DISCARD;
            }
            break;
        default:
            SetUiWindowTextAtSpeedWithVariables(&ui,
                gItemDiscardCannotDiscardTextRef, 0, nullptr);
            phase = RUCKSACK_MENU_WAIT_MESSAGE;
            music.Start(AUDIO_SFX_ERROR);
            break;
        }
    } else {
        GameMenuItemIcon const & icon = *right_panel->GetCellIcon(GetItemIndex(selection, 0));
        if (IsMenuItemIconEmpty(&icon))
            return;
        RucksackItem item = rucksack->GetItemAt(GetItemIndex(selection, 0));
        if (item.GetKind() == RucksackItem::KIND_ARTICLE) {
            if (!item.GetArticle().CanBeDiscarded()) {
                SetUiWindowTextAtSpeedWithVariables(&ui,
                    gItemDiscardCannotDiscardTextRef, 0, nullptr);
                phase = RUCKSACK_MENU_WAIT_MESSAGE;
                music.Start(AUDIO_SFX_ERROR);
            } else {
                ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                    gText_HomeStorage_ConfirmationYes, gText_HomeStorage_ConfirmationNo, nullptr);
                phase = RUCKSACK_MENU_CONFIRM_DISCARD;
            }
        } else {
            ShowUiTwoChoicePrompt(&ui, gItemDiscardConfirmTextRef,
                gText_HomeStorage_ConfirmationYes, gText_HomeStorage_ConfirmationNo, nullptr);
            phase = RUCKSACK_MENU_CONFIRM_DISCARD;
        }
    }
}

void RucksackMenuCore::DiscardItem(i32 selection)
{
    if (selection == MENU_GRID_RIGHT_HEADER)
    {
        if (this->held_item->GetKind() == 1)
        {
            Article article = this->held_item->GetArticle();

            if (article.GetId() == ITEM_ARTICLE_BALL)
                this->save->farmer.ClearDogBallOwnership();
        }

        ClearHeldItem(this->held_item);
        this->right_panel->ClearHeaderIcon();
    }
    else
    {
        RucksackItem item =
            this->rucksack->ExtractItemAt(this->GetItemIndex(selection, 0));

        if (item.GetKind() == 1)
        {
            Article article = item.GetArticle();

            if (article.GetId() == ITEM_ARTICLE_BALL)
                this->save->farmer.ClearDogBallOwnership();
        }

        this->right_panel->ClearCellIcon(
            this->GetItemIndex(selection, 0));
    }
}

void RucksackMenuCore::DrawTools(u32 count)
{
    ObjectIconsArchive const * const archive = &gCommonIndexedResourceArchive;
    u16 icon;
    u32 slot = 0;
    if (count != 0) {
        do {
            ToolStack stack = rucksack->GetToolAt(slot);
            if (!stack.IsEmpty()) {
                Tool tool = stack.GetTool();
                icon = save->farmer.GetUpgradedTool(tool).GetIconId();
                left_panel->SetCellIcon(slot, archive, icon, stack.GetAmount());
            }
        } while (++slot < count);
    }
    if (!held_tool->IsEmpty()) {
        Tool tool = held_tool->GetTool();
        icon = save->farmer.GetUpgradedTool(tool).GetIconId();
        left_panel->SetHeaderIcon(archive, icon, held_tool->GetAmount());
    }
}

void RucksackMenuCore::DrawItems(u32 count)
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
            right_panel->SetCellIcon(slot, &gCommonIndexedResourceArchive, icon, 1);
        }
    }
    if (IsHeldItemEmpty(held_item))
        return;
    switch (held_item->GetKind()) {
    case HELD_ITEM_KIND_FOOD: {
        u16 icon = GetHeldFood(held_item).GetIconId();
        if (MakeRucksackItemFromHeldItem(held_item).IsWrapped())
            icon = ICON_WRAPPED_GIFT;
        right_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, icon, 1);
        break;
    }
    case HELD_ITEM_KIND_ARTICLE: {
        u16 icon = held_item->GetArticle().GetIconId();
        if (MakeRucksackItemFromHeldItem(held_item).IsWrapped())
            icon = ICON_WRAPPED_GIFT;
        right_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, icon, 1);
        break;
    }
    case HELD_ITEM_KIND_DOG:
        if (save->dog.GetGrowthStage() == ANIMAL_PET_GROWTH_STAGE_YOUNG)
            right_panel->SetHeaderIcon(&gActorIndexedResourceArchive, ANIMATION_FARM_DOG_PUPPY_HELD, 1);
        else
            right_panel->SetHeaderIcon(&gActorIndexedResourceArchive, ANIMATION_FARM_DOG_HELD, 1);
        break;
    case HELD_ITEM_KIND_CHICKEN: {
        u32 slot = GetHeldChickenSlot(held_item);
        Chicken * chicken = save->farm.coop.GetChicken(slot);
        if (chicken) {
            if (chicken->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_CHICK)
                right_panel->SetHeaderIcon(&gActorIndexedResourceArchive, ANIMATION_CHICK_HELD, 1);
            else
                right_panel->SetHeaderIcon(&gActorIndexedResourceArchive, ANIMATION_CHICKEN_HELD, 1);
        }
        break;
    }
    case HELD_ITEM_KIND_BASKET:
        right_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, ICON_BASKET, 1);
        break;
    case HELD_ITEM_KIND_ACTOR_GRAPHIC:
        break;
    }
}

void RucksackMenuCore::UpdateDescription(i32 selection)
{
    char const * text = nullptr;
    item_description[0] = '\0';
    switch (selection) {
    case MENU_GRID_LEFT_HEADER:
        if (!held_tool->IsEmpty())
            text = FormatMenuToolDescription(this, item_description, held_tool->GetTool(), 1);
        break;
    case MENU_GRID_RIGHT_HEADER:
        if (!IsHeldItemEmpty(held_item))
            text = FormatMenuHeldItemDescription(this, item_description, held_item);
        break;
    default:
        if (selection <= MENU_GRID_LEFT_LAST) {
            if (!rucksack->GetToolAt(GetItemIndex(selection, 0)).IsEmpty())
                text = FormatMenuToolDescription(this, item_description,
                    rucksack->GetToolAt(GetItemIndex(selection, 0)).GetTool(), 0);
        } else {
            RucksackItem item = rucksack->GetItemAt(GetItemIndex(selection, 0));
            if (!item.IsEmpty())
                text = FormatMenuRucksackItemDescription(this, item_description, item);
        }
        break;
    }
    if (text)
        SetUiWindowTextAtSpeedWithVariables(&ui, text, 0, nullptr);
    else
        SetUiWindowTextAtSpeedWithVariables(&ui,
            gText_HomeStorage_EmptyDescription, 0, nullptr);
}

void RucksackMenuCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeItemSelectionMenuDisplay(this);
    u32 count = rucksack->GetSize();
    left_panel = new GameMenuTilemapPanel(
        GetHardwareDmaQueue(&this->state),
        GetHardwareCommandList(&this->state),
        count, gText_HomeStorage_CategoryTools, true);
    left_panel->DrawFrame();
    DrawTools(count);
    right_panel = new GameMenuSpritePanel(
        GetHardwareDmaQueue(&this->state),
        GetHardwareCommandList(&this->state),
        count, gText_HomeStorage_CategoryItems, true);
    right_panel->DrawFrame();
    DrawItems(count);
    cursor = new GameSceneMenuCursorData(this, MENU_GRID_LEFT_FIRST);
    sprite = new GameSceneMenuSpriteData(this);
    UpdateDescription(cursor->selection);
    HardwareDisplayRegisterValue display_value;
    GetHardwareDisplayState(&this->state)->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&this->state)));
    blend.object->blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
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
        switch (static_cast<i32>(phase))
        {
        case RUCKSACK_MENU_SELECT_ITEM:
            if (static_cast<u8>(GetHardwareRepeatedKeys(&this->state) & DPAD_UP))
            {
                cursor->MoveUp();
                music.Start(AUDIO_SFX_MENU_CURSOR);
            }
            else if (static_cast<u8>(GetHardwareRepeatedKeys(&this->state) & DPAD_DOWN))
            {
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
                        sprite->Show(cursor->selection, 0);
                    else
                    {
                        i32 selection = cursor->selection;
                        if (selection == static_cast<i32>(sprite->GetHighlightedSlot()))
                        {
                            if (ExchangeHeldSlot(cursor->selection))
                            {
                                UpdateDescription(cursor->selection);
                                music.Start(AUDIO_SFX_MENU_CONFIRM);
                                sprite->Hide();
                            }
                            else
                                music.Start(AUDIO_SFX_ERROR);
                        }
                        else if ((cursor->selection <= MENU_GRID_LEFT_LAST && static_cast<i32>(sprite->GetHighlightedSlot()) > MENU_GRID_LEFT_LAST)
                            || (cursor->selection > MENU_GRID_LEFT_LAST && static_cast<i32>(sprite->GetHighlightedSlot()) <= MENU_GRID_LEFT_LAST))
                            music.Start(AUDIO_SFX_ERROR);
                        else
                        {
                            if (MoveSlot(static_cast<i32>(sprite->GetHighlightedSlot()), cursor->selection))
                            {
                                music.Start(AUDIO_SFX_MENU_CONFIRM);
                                UpdateDescription(cursor->selection);
                                sprite->Hide();
                            }
                            else
                                music.Start(AUDIO_SFX_ERROR);
                        }
                    }
                }
                else if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & B_BUTTON))
                {
                    if (sprite->highlight_visible)
                        sprite->Hide();
                    else if (!blend.IsQueued())
                    {
                        finished = true;
                        blend.object->blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                        GetHardwareCommandList(&this->state)->Append(blend.object);
                    }
                }
                else if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & START_BUTTON))
                    BeginDiscard(cursor->selection);
            }
            if (previous != cursor->selection)
                UpdateDescription(cursor->selection);
            break;
        case RUCKSACK_MENU_CONFIRM_DISCARD:
            if (ui_update_state == UI_WINDOW_READY)
            {
                if (ui.GetChoiceResult() == CHOICE_OPTION_1)
                    DiscardItem(cursor->selection);
                UpdateDescription(cursor->selection);
                phase = RUCKSACK_MENU_SELECT_ITEM;
            }
            break;
        case RUCKSACK_MENU_WAIT_MESSAGE:
            if (ui_update_state == UI_WINDOW_READY)
            {
                UpdateDescription(previous);
                phase = RUCKSACK_MENU_SELECT_ITEM;
            }
            break;
        }
    }
}

RucksackMenuScene::RucksackMenuScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new RucksackMenuCore(image)), continuation(next) {}

RucksackMenuScene::~RucksackMenuScene() {}

SceneTransitionOwner RucksackMenuScene::Run()
{
    core->Run();
    return continuation;
}

// Preserve independent runtime literals until their original emission is recovered.
#include FOMT_TEXT_INCLUDE(scene_rucksack.cc)
