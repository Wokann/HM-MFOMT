#include "constants/animations.h"
#include "constants/object_icons.h"
#include "constants/songs.h"
#include "hardware_blend_owner.hh"
#include "hardware_input.hh"
#include "game_state.hh"
#include "world_runtime.hh"
#include "money_account.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_gift_wrapping.hh"

GiftWrappingSceneCore::GiftWrappingSceneCore(GameStateSaveImage * image)
    : GameSceneMenuSelectionCore(image), item_description(),
      held_tool(&save->farmer.held_tool), held_item(&save->farmer.held_item),
      rucksack(&save->farmer.rucksack), phase(GIFT_WRAPPING_SELECT_ITEM)
{
}

GiftWrappingSceneCore::~GiftWrappingSceneCore()
{
}

void GiftWrappingSceneCore::DrawTools(u32 count)
{
    for (u32 index = 0; index < count; ++index)
    {
        ToolStack stack = rucksack->GetToolAt(index);
        if (!stack.IsEmpty())
        {
            Tool base_tool = stack.GetTool();
            Tool tool = save->farmer.GetUpgradedTool(base_tool);
            u16 icon = tool.GetIconId();
            u32 amount = stack.GetAmount();
            left_panel->SetCellIcon(index, &gCommonIndexedResourceArchive, icon, amount);
        }
    }
    if (!held_tool->IsEmpty())
    {
        Tool base_tool = held_tool->GetTool();
        Tool tool = save->farmer.GetUpgradedTool(base_tool);
        u16 icon = tool.GetIconId();
        left_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, icon, held_tool->GetAmount());
    }
}

void GiftWrappingSceneCore::DrawItems(u32 count)
{
    for (u32 index = 0; index < count; ++index)
    {
        RucksackItem item = rucksack->GetItemAt(index);
        if (!item.IsEmpty())
        {
            u16 icon = 0;
            switch (item.GetKind())
            {
            case RucksackItem::KIND_FOOD:
                icon = item.GetFood().GetIconId();
                break;
            case RucksackItem::KIND_ARTICLE:
                icon = item.GetArticle().GetIconId();
                break;
            }
            if (item.IsWrapped())
                icon = ICON_WRAPPED_GIFT;
            right_panel->SetCellIcon(index, &gCommonIndexedResourceArchive, icon, 1);
        }
    }
    if (!IsHeldItemEmpty(held_item))
    {
        switch (held_item->GetKind())
        {
        case HELD_ITEM_KIND_FOOD:
        {
            u16 icon = GetHeldFood(held_item).GetIconId();
            if (MakeRucksackItemFromHeldItem(held_item).IsWrapped())
                icon = ICON_WRAPPED_GIFT;
            right_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, icon, 1);
            break;
        }
        case HELD_ITEM_KIND_ARTICLE:
        {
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
        case HELD_ITEM_KIND_CHICKEN:
        {
            int slot = GetHeldChickenSlot(held_item);
            Chicken * chicken = save->farm.coop.GetChicken(slot);
            if (chicken != nullptr)
            {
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
}

void GiftWrappingSceneCore::UpdateDescription(i32 selection)
{
    char const * text = nullptr;
    item_description[0] = '\0';
    switch (selection)
    {
    case MENU_GRID_LEFT_HEADER:
        if (!held_tool->IsEmpty())
            text = FormatMenuToolDescription(this, item_description, held_tool->GetTool(), 1);
        break;
    case MENU_GRID_RIGHT_HEADER:
        if (!IsHeldItemEmpty(held_item))
            text = FormatMenuHeldItemDescription(this, item_description, held_item);
        break;
    default:
        if (selection <= MENU_GRID_LEFT_LAST)
        {
            if (!rucksack->GetToolAt(GetItemIndex(selection, 0)).IsEmpty())
                text = FormatMenuToolDescription(this, item_description,
                    rucksack->GetToolAt(GetItemIndex(selection, 0)).GetTool(), 0);
        }
        else
        {
            RucksackItem item = rucksack->GetItemAt(GetItemIndex(selection, 0));
            if (!item.IsEmpty())
                text = FormatMenuRucksackItemDescription(this, item_description, item);
        }
        break;
    }
    if (text != nullptr)
        SetUiWindowTextAtSpeedWithVariables(&ui, text, 0, nullptr);
    else
        SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_EmptyDescription, 0, nullptr);
}

void GiftWrappingSceneCore::BeginWrap(i32 selection)
{
    if (selection == MENU_GRID_LEFT_HEADER)
    {
        if (held_tool->IsEmpty())
            music.Start(AUDIO_SFX_ERROR);
        else
        {
            SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_CannotWrap, 0, nullptr);
            ui.ShowPortrait(0x43);
            phase = GIFT_WRAPPING_WAIT_MESSAGE;
            music.Start(AUDIO_SFX_ERROR);
        }
    }
    else if (selection <= MENU_GRID_LEFT_LAST)
    {
        ToolStack tool = rucksack->GetToolAt(GetItemIndex(selection, 0));
        if (tool.IsEmpty())
            music.Start(AUDIO_SFX_ERROR);
        else
        {
            SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_CannotWrap, 0, nullptr);
            ui.ShowPortrait(0x43);
            phase = GIFT_WRAPPING_WAIT_MESSAGE;
            music.Start(AUDIO_SFX_ERROR);
        }
    }
    else if (selection == MENU_GRID_RIGHT_HEADER)
    {
        if (IsHeldItemEmpty(held_item))
        {
            music.Start(AUDIO_SFX_ERROR);
            return;
        }
        switch (held_item->GetKind())
        {
        case HELD_ITEM_KIND_FOOD:
            if (IsHeldItemWrapped(held_item))
            {
                SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_CannotWrap, 0, nullptr);
                ui.ShowPortrait(0x43);
                phase = GIFT_WRAPPING_WAIT_MESSAGE;
                music.Start(AUDIO_SFX_ERROR);
            }
            else
            {
                SetUiWindowPromptChoices(&ui, gText_GiftWrap_Confirm, gText_GiftWrap_Yes, gText_GiftWrap_No, nullptr, nullptr, nullptr);
                ui.ShowPortrait(0x43);
                phase = GIFT_WRAPPING_CONFIRM_WRAP;
            }
            break;
        case HELD_ITEM_KIND_ARTICLE:
            if (IsHeldItemWrapped(held_item))
            {
                SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_CannotWrap, 0, nullptr);
                ui.ShowPortrait(0x43);
                phase = GIFT_WRAPPING_WAIT_MESSAGE;
                music.Start(AUDIO_SFX_ERROR);
            }
            else if (!held_item->GetArticle().CanBeDiscarded())
            {
                SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_CannotWrap, 0, nullptr);
                ui.ShowPortrait(0x43);
                phase = GIFT_WRAPPING_WAIT_MESSAGE;
                music.Start(AUDIO_SFX_ERROR);
            }
            else
            {
                SetUiWindowPromptChoices(&ui, gText_GiftWrap_Confirm, gText_GiftWrap_Yes, gText_GiftWrap_No, nullptr, nullptr, nullptr);
                ui.ShowPortrait(0x43);
                phase = GIFT_WRAPPING_CONFIRM_WRAP;
            }
            break;
        case HELD_ITEM_KIND_DOG:
            SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_DogWarning, 0, nullptr);
            ui.ShowPortrait(0x45);
            phase = GIFT_WRAPPING_WAIT_MESSAGE;
            music.Start(AUDIO_SFX_ERROR);
            break;
        default:
            SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_CannotWrap, 0, nullptr);
            ui.ShowPortrait(0x43);
            phase = GIFT_WRAPPING_WAIT_MESSAGE;
            music.Start(AUDIO_SFX_ERROR);
            break;
        }
    }
    else
    {
        RucksackItem item = rucksack->GetItemAt(GetItemIndex(selection, 0));
        if (item.IsEmpty())
            music.Start(AUDIO_SFX_ERROR);
        else if (item.IsWrapped())
        {
            SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_CannotWrap, 0, nullptr);
            ui.ShowPortrait(0x43);
            phase = GIFT_WRAPPING_WAIT_MESSAGE;
            music.Start(AUDIO_SFX_ERROR);
        }
        else if (item.GetKind() == RucksackItem::KIND_FOOD)
        {
            SetUiWindowPromptChoices(&ui, gText_GiftWrap_Confirm, gText_GiftWrap_Yes, gText_GiftWrap_No, nullptr, nullptr, nullptr);
            ui.ShowPortrait(0x43);
            phase = GIFT_WRAPPING_CONFIRM_WRAP;
        }
        else if (!item.GetArticle().CanBeDiscarded())
        {
            SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_CannotWrap, 0, nullptr);
            ui.ShowPortrait(0x43);
            phase = GIFT_WRAPPING_WAIT_MESSAGE;
            music.Start(AUDIO_SFX_ERROR);
        }
        else
        {
            SetUiWindowPromptChoices(&ui, gText_GiftWrap_Confirm, gText_GiftWrap_Yes, gText_GiftWrap_No, nullptr, nullptr, nullptr);
            ui.ShowPortrait(0x43);
            phase = GIFT_WRAPPING_CONFIRM_WRAP;
        }
    }
}

void GiftWrappingSceneCore::WrapItem(i32 selection)
{
    if (selection == MENU_GRID_RIGHT_HEADER)
    {
        TryWrapHeldItem(held_item);
        right_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, ICON_WRAPPED_GIFT, 1);
    }
    else
    {
        rucksack->GetItemAt(GetItemIndex(selection, 0)).TryWrap();
        GameMenuSpritePanel * panel = right_panel.value;
        panel->SetCellIcon(GetItemIndex(selection, 0), &gCommonIndexedResourceArchive, ICON_WRAPPED_GIFT, 1);
    }
    SubtractMoneyFromAccount(&save->money_account, 100);
}

void GiftWrappingSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeItemSelectionMenuDisplay(this);
    u32 count = rucksack->GetSize();
    left_panel = new GameMenuTilemapPanel(
            GetHardwareDmaQueue(&this->state),
            GetHardwareCommandList(&this->state), count, gText_GiftWrap_Tools, true);
    left_panel->DrawFrame();
    DrawTools(count);
    right_panel = new GameMenuSpritePanel(
            GetHardwareDmaQueue(&this->state),
            GetHardwareCommandList(&this->state), count, gText_GiftWrap_Items, true);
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
    bool leave = false;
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
        case GIFT_WRAPPING_SELECT_ITEM:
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
                    BeginWrap(cursor->selection);
                else if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & B_BUTTON))
                {
                    SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_Recommendation, 0, nullptr);
                    ui.ShowPortrait(0x43);
                    leave = true;
                    phase = GIFT_WRAPPING_WAIT_MESSAGE;
                }
            }
            if (previous != cursor->selection)
                UpdateDescription(cursor->selection);
            break;
        case GIFT_WRAPPING_CONFIRM_WRAP:
            if (ui_update_state == UI_WINDOW_READY)
            {
                switch (ui.GetChoiceResult())
                {
                case CHOICE_OPTION_1:
                    SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_Complete, 0, nullptr);
                    ui.ShowPortrait(0x43);
                    WrapItem(cursor->selection);
                    leave = true;
                    phase = GIFT_WRAPPING_WAIT_MESSAGE;
                    break;
                case CHOICE_OPTION_2:
                    SetUiWindowTextAtSpeedWithVariables(&ui, gText_GiftWrap_SelectItem, 0, nullptr);
                    ui.ShowPortrait(0x43);
                    phase = GIFT_WRAPPING_WAIT_MESSAGE;
                    break;
                }
            }
            break;
        case GIFT_WRAPPING_WAIT_MESSAGE:
            if (ui_update_state == UI_WINDOW_READY)
            {
                HideUiWindowPortrait(&ui);
                if (leave)
                {
                    if (!blend.IsQueued())
                    {
                        finished = true;
                        blend.object->blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
                        GetHardwareCommandList(&this->state)->Append(blend.object);
                    }
                    phase = GIFT_WRAPPING_SELECT_ITEM;
                }
                else
                    UpdateDescription(cursor->selection);
                phase = GIFT_WRAPPING_SELECT_ITEM;
            }
            break;
        }
    }
}

GiftWrappingScene::GiftWrappingScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new GiftWrappingSceneCore(image)), continuation(next)
{
}

GiftWrappingScene::~GiftWrappingScene()
{
}

SceneTransitionOwner GiftWrappingScene::Run()
{
    core->Run();
    return continuation;
}

// The leading library literal is emitted through the existing <new> dependency.
#include FOMT_TEXT_INCLUDE(scene_gift_wrapping.cc)
