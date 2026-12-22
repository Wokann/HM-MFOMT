#include "constants/animations.h"
#include "constants/articles.h"
#include "constants/portraits.h"
#include "constants/tools.h"
#include "hardware_blend_owner.hh"
#include "decimal_text.hh"
#include "scene_menu_transitions.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_blacksmith_upgrade.hh"
#include "game_state.hh"
#include "game_menu_panels.hh"

BlacksmithShopResultSceneCore::BlacksmithShopResultSceneCore(
    SceneTransitionOwner next, GameStateSaveImage * image, u8 purchased)
    : GameSceneMenuSelectionCore(image)
    , held_tool(&save->farmer.held_tool)
    , held_item(&save->farmer.held_item)
    , rucksack(&save->farmer.rucksack)
    , phase(0)
    , continuation(next)
    , has_purchased(purchased)
{
}

BlacksmithShopResultSceneCore::~BlacksmithShopResultSceneCore()
{
}

void BlacksmithShopResultSceneCore::DrawTools(u32 count)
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
                u32 quantity = stack.GetAmount();
                left_panel->SetCellIcon(slot, archive, icon, quantity);
            }
        } while (++slot < count);
    }
    if (!held_tool->IsEmpty()) {
        Tool tool = held_tool->GetTool();
        icon = save->farmer.GetUpgradedTool(tool).GetIconId();
        GameMenuTilemapPanel * panel = left_panel.Get();
        panel->SetHeaderIcon(archive, icon, held_tool->GetAmount());
    }
}

void BlacksmithShopResultSceneCore::DrawItems(u32 count)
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
                icon = GAME_MENU_ICON_WRAPPED_ITEM;
            right_panel->SetCellIcon(slot, &gCommonIndexedResourceArchive, icon, 1);
        }
    }
    if (IsHeldItemEmpty(held_item))
        return;
    switch (held_item->GetKind()) {
    case HELD_ITEM_KIND_FOOD: {
        u16 icon = GetHeldFood(held_item).GetIconId();
        if (MakeRucksackItemFromHeldItem(held_item).IsWrapped())
            icon = GAME_MENU_ICON_WRAPPED_ITEM;
        right_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, icon, 1);
        break;
    }
    case HELD_ITEM_KIND_ARTICLE: {
        u16 icon = held_item->GetArticle().GetIconId();
        if (MakeRucksackItemFromHeldItem(held_item).IsWrapped())
            icon = GAME_MENU_ICON_WRAPPED_ITEM;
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
        right_panel->SetHeaderIcon(&gCommonIndexedResourceArchive, GAME_MENU_ICON_BASKET, 1);
        break;
    case HELD_ITEM_KIND_ACTOR_GRAPHIC:
        break;
    }
}

void BlacksmithShopResultSceneCore::UpdateDescription(i32 selection)
{
    char const * text = nullptr;
    item_description[0] = '\0';
    switch (selection) {
    case 0:
        if (!held_tool->IsEmpty())
            text = FormatMenuToolDescription(this, item_description, held_tool->GetTool(), 1);
        break;
    case 9:
        if (!IsHeldItemEmpty(held_item))
            text = FormatMenuHeldItemDescription(this, item_description, held_item);
        break;
    default:
        if (selection <= 8) {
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
            gText_BlacksmithUpgrade_EmptyDescription, 0, nullptr);
}

bool BlacksmithShopResultSceneCore::IsCursedTool(Tool tool) const
{
    if (tool.GetId() > 0x2F)
        return false;
    if ((tool.GetId() & 7) != 5)
        return false;
    return true;
}

bool BlacksmithShopResultSceneCore::IsUpgradeOre(Article ore) const
{
    if (ore.GetId() == 0x12)
        return true;
    if (ore.GetId() == 0x13)
        return true;
    if (ore.GetId() == 0x14)
        return true;
    if (ore.GetId() == 0x15)
        return true;
    if (ore.GetId() != 0x1C)
        return false;
    return true;
}

u32 BlacksmithShopResultSceneCore::CompareUpgradeLevel(u32 tool_id, u32 ore_id) const
{
    u32 current_level = tool_id & 7;
    u32 target_level = 0;
    u32 result = 0;
    switch (ore_id) {
    case ITEM_ARTICLE_COPPER:
        target_level = 1;
        break;
    case ITEM_ARTICLE_SILVER:
        target_level = 2;
        break;
    case ITEM_ARTICLE_GOLD:
        target_level = 3;
        break;
    case ITEM_ARTICLE_MYSTRILE:
        target_level = 4;
        break;
    case ITEM_ARTICLE_MYTHIC_STONE:
        target_level = 7;
        break;
    }
    if (current_level == target_level)
        result = 1;
    else if (current_level > target_level)
        result = 2;
    else if (current_level < target_level)
        result = 3;
    return result;
}

u32 BlacksmithShopResultSceneCore::GetUpgradeWorkDays(u32 tool_id, u32 ore_id) const
{
    u32 current_level = tool_id & 7;
    u32 target_level = 0;
    u32 result = 0;
    switch (ore_id) {
    case ITEM_ARTICLE_COPPER:
        target_level = 1;
        break;
    case ITEM_ARTICLE_SILVER:
        target_level = 2;
        break;
    case ITEM_ARTICLE_GOLD:
        target_level = 3;
        break;
    case ITEM_ARTICLE_MYSTRILE:
        target_level = 4;
        break;
    case ITEM_ARTICLE_MYTHIC_STONE:
        target_level = 7;
        break;
    }
    if (current_level == target_level) {
        result = 0;
    } else if (current_level > target_level) {
        result = 1;
    } else if (current_level < target_level) {
        result = target_level - current_level;
        if (current_level == 6 && target_level == 7)
            result = 2;
    }
    return result;
}

#if defined(REGION_JP)
SceneTransitionOwner BlacksmithShopResultSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeItemSelectionMenuDisplay(this);
    u32 count = rucksack->GetSize();
    left_panel = new GameMenuTilemapPanel(
        GetHardwareDmaQueue(&state),
        GetHardwareCommandList(&state),
        count, gText_BlacksmithUpgrade_Tools, true);
    left_panel->DrawFrame();
    DrawTools(count);
    right_panel = new GameMenuSpritePanel(
        GetHardwareDmaQueue(&state),
        GetHardwareCommandList(&state),
        count, gText_BlacksmithUpgrade_Items, true);
    right_panel->DrawFrame();
    DrawItems(count);
    cursor = new GameSceneMenuCursorData(this, 1);
    sprite = new GameSceneMenuSpriteData(this);
    ore_sprite = new GameSceneMenuSpriteData(this);
    UpdateDescription(cursor->selection);

    HardwareDisplayRegisterValue display_value;
    GetHardwareDisplayState(&state)->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&state)));
    blend.Begin(0x889, 1, 1);
    GetHardwareCommandList(&state)->Append(blend.object);
    enum Phase {
        SELECT_ITEMS,
        CHECK_EXPERIENCE,
        DISPLAY_WORK_ORDER,
        DISPLAY_CONFIRMATION,
        WAIT_FOR_ANSWER,
        CLOSE_MESSAGE,
        LEAVE_WITH_ORDER,
        LEAVE_WITHOUT_ORDER
    };

    i32 price = 0;
    u32 days = 0;
    u32 tool_id = ITEM_TOOL_NONE;
    u32 ore_id = ITEM_ARTICLE_NONE;
    bool confirm_downgrade = false;
    bool used_base_tool = false;
    bool finished = false;
    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        Update();
        if (blend.IsQueued())
            continue;
        if (finished) {
            SceneTransitionOwner result(new BlacksmithShopTransition(continuation, save,
                has_purchased));
            return result;
        }
        i32 previous = cursor->selection;
        if (sprite.Get() != nullptr)
            UpdateMenuSpriteRendering(ore_sprite.Get());

        switch (phase) {
        case SELECT_ITEMS: {
            if (static_cast<u8>(GetHardwareRepeatedKeys(&state) & DPAD_UP)) {
                cursor->MoveUp();
                music.Start(0xCB);
            } else if (static_cast<u8>(GetHardwareRepeatedKeys(&state) & DPAD_DOWN)) {
                cursor->MoveDown();
                music.Start(0xCB);
            } else if (static_cast<u8>(GetHardwareRepeatedKeys(&state) & DPAD_RIGHT)) {
                cursor->MoveRight();
                music.Start(0xCB);
            } else if (static_cast<u8>(GetHardwareRepeatedKeys(&state) & DPAD_LEFT)) {
                cursor->MoveLeft();
                music.Start(0xCB);
            } else {
                bool switch_panel = false;
                if (HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(&state), R_BUTTON)
                        || HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(&state), L_BUTTON))
                    switch_panel = true;
                if (switch_panel) {
                    cursor->SwitchPanel();
                    music.Start(0xCB);
                } else if (static_cast<u8>(GetHardwarePressedKeys(&state) & A_BUTTON)) {
                    if (!sprite->highlight_visible) {
                        i32 selection = cursor->selection;
                        if (selection > 8) {
                            bool empty = true;
                            if (selection == 9)
                                empty = IsHeldItemEmpty(held_item) != 0;
                            else if (!rucksack->GetItemAt(GetItemIndex(selection, 0)).IsEmpty())
                                empty = false;
                            if (!empty) {
                                SetUiWindowText(&ui, gText_BlacksmithUpgrade_SelectTool);
                                ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                music.Start(0xC7);
                                phase = CLOSE_MESSAGE;
                            }
                        } else if (selection == 0) {
                            if (!held_tool->IsEmpty()) {
                                if (held_tool->GetTool().GetId() <= ITEM_TOOL_FISHING_ROD_MYTHIC) {
                                    if (IsCursedTool(held_tool->GetTool())) {
                                        SetUiWindowText(&ui, gText_BlacksmithUpgrade_CursedTool);
                                        ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_ANGRY);
                                        music.Start(0xC7);
                                        phase = CLOSE_MESSAGE;
                                    } else {
                                        sprite->Show(cursor->selection, 0);
                                        if ((held_tool->GetTool().GetId() & 7) == 0) {
                                            tool_id = save->farmer.GetUpgradedTool(
                                                held_tool->GetTool()).GetId();
                                            used_base_tool = true;
                                        } else {
                                            tool_id = held_tool->GetTool().GetId();
                                        }
                                        SetUiWindowText(&ui, gText_BlacksmithUpgrade_SelectOre);
                                        ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                        music.Start(0xC5);
                                        phase = CLOSE_MESSAGE;
                                    }
                                } else {
                                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_CannotUpgradeTool);
                                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                    music.Start(0xC7);
                                    phase = CLOSE_MESSAGE;
                                }
                            }
                        } else if (!rucksack->GetToolAt(GetItemIndex(selection, 0)).IsEmpty()) {
                            i32 slot = cursor->selection;
                            Tool tool = rucksack->GetToolAt(GetItemIndex(slot, 0)).GetTool();
                            if (tool.GetId() <= ITEM_TOOL_FISHING_ROD_MYTHIC) {
                                if (IsCursedTool(rucksack->GetToolAt(GetItemIndex(slot, 0)).GetTool())) {
                                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_CursedTool);
                                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                    music.Start(0xC7);
                                    phase = CLOSE_MESSAGE;
                                } else {
                                    sprite->Show(cursor->selection, 0);
                                    if ((rucksack->GetToolAt(GetItemIndex(slot, 0)).GetTool().GetId() & 7) == 0) {
                                        tool_id = save->farmer.GetUpgradedTool(
                                            rucksack->GetToolAt(GetItemIndex(slot, 0)).GetTool()).GetId();
                                        used_base_tool = true;
                                    } else {
                                        tool_id = rucksack->GetToolAt(GetItemIndex(slot, 0)).GetTool().GetId();
                                    }
                                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_SelectOre);
                                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                    music.Start(0xC5);
                                    phase = CLOSE_MESSAGE;
                                }
                            } else {
                                SetUiWindowText(&ui, gText_BlacksmithUpgrade_CannotUpgradeTool);
                                ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                music.Start(0xC7);
                                phase = CLOSE_MESSAGE;
                            }
                        }
                    } else {
                        i32 const current_selection = cursor->selection;
                        if (current_selection != static_cast<i32>(sprite->GetHighlightedSlot())) {
                            i32 selection = cursor->selection;
                            if (selection <= 8) {
                                bool occupied = false;
                                if (selection == 0) {
                                    if (!held_tool->IsEmpty())
                                        occupied = true;
                                } else if (!rucksack->GetToolAt(GetItemIndex(selection, 0)).IsEmpty()) {
                                    occupied = true;
                                }
                                if (occupied) {
                                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_InvalidUpgradeOre);
                                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                    music.Start(0xC7);
                                    phase = CLOSE_MESSAGE;
                                }
                            } else if (selection == 9) {
                                if (!IsHeldItemEmpty(held_item)) {
                                    if (held_item->GetKind() == HELD_ITEM_KIND_ARTICLE
                                        && IsUpgradeOre(held_item->GetArticle())) {
                                        ore_sprite->Hide();
                                        ore_sprite->Show(cursor->selection, 0);
                                        ore_id = held_item->GetArticle().GetId();
                                        music.Start(0xC5);
                                        phase = CHECK_EXPERIENCE;
                                    } else {
                                        SetUiWindowText(&ui, gText_BlacksmithUpgrade_InvalidUpgradeOre);
                                        ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                        music.Start(0xC7);
                                        phase = CLOSE_MESSAGE;
                                    }
                                }
                            } else if (!rucksack->GetItemAt(GetItemIndex(selection, 0)).IsEmpty()) {
                                i32 slot = cursor->selection;
                                if (rucksack->GetItemAt(GetItemIndex(slot, 0)).GetKind()
                                        == RucksackItem::KIND_ARTICLE
                                    && IsUpgradeOre(rucksack->GetItemAt(GetItemIndex(slot, 0)).GetArticle())) {
                                    ore_sprite->Hide();
                                    ore_sprite->Show(cursor->selection, 0);
                                    ore_id = rucksack->GetItemAt(
                                        GetItemIndex(ore_sprite->GetHighlightedSlot(), 0))
                                        .GetArticle().GetId();
                                    music.Start(0xC5);
                                    phase = CHECK_EXPERIENCE;
                                } else {
                                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_InvalidUpgradeOre);
                                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                    music.Start(0xC7);
                                    phase = CLOSE_MESSAGE;
                                }
                            }
                        }
                    }
                } else if (static_cast<u8>(GetHardwarePressedKeys(&state) & B_BUTTON)) {
                    if (ore_sprite->highlight_visible) {
                        ore_sprite->Hide();
                    } else if (sprite->highlight_visible) {
                        sprite->Hide();
                        used_base_tool = false;
                    } else {
                        ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                        SetUiWindowText(&ui, gText_BlacksmithUpgrade_CannotChangeMind);
                        phase = LEAVE_WITHOUT_ORDER;
                    }
                }
            }
            if (previous != cursor->selection)
                UpdateDescription(cursor->selection);
            break;
        }
        case CHECK_EXPERIENCE: {
            u32 needed = 0;
            i32 experience_slot = 1;
            switch (tool_id >> 3) {
            case ITEM_TOOL_SICKLE_IRON >> 3:
                experience_slot = 1;
                break;
            case ITEM_TOOL_HOE_IRON >> 3:
                experience_slot = 0;
                break;
            case ITEM_TOOL_AXE_IRON >> 3:
                experience_slot = 2;
                break;
            case ITEM_TOOL_HAMMER_IRON >> 3:
                experience_slot = 3;
                break;
            case ITEM_TOOL_WATERING_CAN_IRON >> 3:
                experience_slot = 4;
                break;
            case ITEM_TOOL_FISHING_ROD_IRON >> 3:
                experience_slot = 5;
                break;
            }
            switch (ore_id) {
            case ITEM_ARTICLE_COPPER:
                needed = 6000;
                break;
            case ITEM_ARTICLE_SILVER:
                needed = 18000;
                break;
            case ITEM_ARTICLE_GOLD:
                needed = 36000;
                break;
            case ITEM_ARTICLE_MYSTRILE:
            case ITEM_ARTICLE_MYTHIC_STONE:
                needed = 65535;
                break;
            }
            if (needed > GetToolUpgradeExperience(GetMutableFarmerToolLevel(save->farmer, experience_slot))) {
                SetUiWindowText(&ui, gText_BlacksmithUpgrade_InsufficientExperience);
                ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                ore_sprite->Hide();
                phase = CLOSE_MESSAGE;
            } else {
                switch (CompareUpgradeLevel(tool_id, ore_id)) {
                case 1:
                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_AlreadyUpgradedWithOre);
                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                    ore_sprite->Hide();
                    phase = CLOSE_MESSAGE;
                    break;
                case 2:
                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_DowngradeConfirmation);
                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                    confirm_downgrade = true;
                    phase = DISPLAY_CONFIRMATION;
                    break;
                case 3:
                    phase = DISPLAY_WORK_ORDER;
                    break;
                }
            }
            break;
        }
        case DISPLAY_WORK_ORDER: {
            switch (ore_id) {
            case ITEM_ARTICLE_COPPER:
                price = 1000;
                break;
            case ITEM_ARTICLE_SILVER:
                price = 2000;
                break;
            case ITEM_ARTICLE_GOLD:
                price = 3000;
                break;
            case ITEM_ARTICLE_MYSTRILE:
                price = 5000;
                break;
            case ITEM_ARTICLE_MYTHIC_STONE:
                price = 50000;
                break;
            }

            char number[20];
            char * start = &work_order_description[0];
            u8 terminator = 0;
            *start = terminator;
            work_order_description += gText_BlacksmithUpgrade_WorkOrderPrefix;
            FormatMenuDecimal(price, number, 0);
            (work_order_description += number) += gText_BlacksmithUpgrade_WorkOrderGoldSuffix;
            days = GetUpgradeWorkDays(tool_id, ore_id);
            FormatMenuDecimal(days, number, 0);
            char const * const days_suffix = gText_BlacksmithUpgrade_WorkOrderDaysSuffix;
            (work_order_description += number) += days_suffix;
            u32 const balance = save->money_account.GetBalance();
            // Materialize the comparison before choosing the warning page.
            bool insufficient = false;
            if (balance < static_cast<u32>(price))
                insufficient = true;
            if (insufficient) {
                FixedStr<159> & warning =
                    (work_order_description += gText_BlacksmithUpgrade_InsufficientGoldPageBreak);
                char const * const & text = gText_BlacksmithUpgrade_InsufficientGold;
                warning += text;
                ore_sprite->Hide();
                phase = CLOSE_MESSAGE;
            } else {
                phase = DISPLAY_CONFIRMATION;
            }
            SetUiWindowText(&ui, work_order_description);
            ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
            break;
        }
        case DISPLAY_CONFIRMATION:
            if (ui_update_state == 3) {
                HideUiWindowPortrait(&ui);
                SetUiWindowChoices(&ui, gText_BlacksmithUpgrade_ResultYes,
                    gText_BlacksmithUpgrade_ResultNo, nullptr, nullptr, nullptr, nullptr, nullptr);
                phase = WAIT_FOR_ANSWER;
            }
            break;
        case WAIT_FOR_ANSWER:
            if (ui_update_state == 3) {
                switch (ui.GetChoiceResult()) {
                case 1:
                    if (confirm_downgrade) {
                        confirm_downgrade = false;
                        phase = DISPLAY_WORK_ORDER;
                    } else {
                        if (sprite->GetHighlightedSlot() == 0)
                            held_tool->SubtractAmount(1);
                        else
                            rucksack->GetToolAt(GetItemIndex(sprite->GetHighlightedSlot(), 0))
                                .SubtractAmount(1);
                        if (used_base_tool)
                            tool_id = (tool_id >> 3) * 8;
                        // Fetch the fade object before loading the step on the order path.
                        HardwareBlendObject * fade = blend.object;
                        i16 step = 0x889;
                        fade->blend.End(step, 1, 1);
                        GetHardwareCommandList(&state)->Append(blend.object);
                        phase = LEAVE_WITH_ORDER;
                    }
                    break;
                case 2:
                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_CannotChangeMind);
                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                    ore_sprite->Hide();
                    phase = CLOSE_MESSAGE;
                    break;
                }
            }
            break;
        case CLOSE_MESSAGE:
            if (ui_update_state == 3) {
                HideUiWindowPortrait(&ui);
                UpdateDescription(cursor->selection);
                phase = SELECT_ITEMS;
            }
            break;
        case LEAVE_WITH_ORDER: {
            if (!blend.IsQueued()) {
                SceneTransitionOwner result(new BlacksmithShopTransition(continuation, save,
                    has_purchased, tool_id, ore_id, price, days));
                return result;
            }
            // Fall through while the blend is still queued.
        }
        case LEAVE_WITHOUT_ORDER:
            if (ui_update_state == 3 && !blend.IsQueued()) {
                finished = true;
                i16 step = 0x889;
                blend.End(step, 1, 1);
                GetHardwareCommandList(&state)->Append(blend.object);
            }
            break;
        }
    }
}
#elif defined(REGION_US)
asm_unified(
    "    .text\n"
    "    .align 2, 0\n"
    "    .thumb\n"
    "    .global Run__29BlacksmithShopResultSceneCore\n"
    "    .type Run__29BlacksmithShopResultSceneCore, %function\n"
    "    .thumb_func\n"
    "Run__29BlacksmithShopResultSceneCore:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x64\n"
    "    str r0, [sp, #0x40]\n"
    "    adds r7, r1, #0\n"
    "    adds r0, r7, #0\n"
    "    bl EnableHardwareForcedBlank\n"
    "    adds r0, r7, #0\n"
    "    bl InitializeItemSelectionMenuDisplay\n"
    "    movs r1, #0x82\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    ldr r0, [r0]\n"
    "    bl GetSize__C8Rucksack\n"
    "    mov r8, r0\n"
    "    movs r0, #0xa7\n"
    "    lsls r0, r0, #2\n"
    "    bl __builtin_new\n"
    "    adds r6, r0, #0\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareCommandList\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord0\n"
    "    str r0, [sp]\n"
    "    add r4, sp, #4\n"
    "    movs r0, #1\n"
    "    strb r0, [r4]\n"
    "    adds r0, r6, #0\n"
    "    adds r1, r5, #0\n"
    "    mov r3, r8\n"
    "    bl __20GameMenuTilemapPanelP16HardwareDmaQueueP18HardwareLinkedListUiPCcb\n"
    "    adds r6, r7, #0\n"
    "    adds r6, #0x78\n"
    "    adds r5, r0, #0\n"
    "    ldr r1, [r7, #0x78]\n"
    "    mov sb, r4\n"
    "    cmp r5, r1\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_124\n"
    "    cmp r1, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_124\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r1, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".LRun__29BlacksmithShopResultSceneCore_124:\n"
    "    str r5, [r6]\n"
    "    ldr r0, [r7, #0x78]\n"
    "    bl DrawFrame__20GameMenuTilemapPanel\n"
    "    adds r0, r7, #0\n"
    "    mov r1, r8\n"
    "    bl DrawTools__29BlacksmithShopResultSceneCoreUi\n"
    "    movs r0, #0xcb\n"
    "    lsls r0, r0, #2\n"
    "    bl __builtin_new\n"
    "    adds r5, r0, #0\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareCommandList\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord1\n"
    "    str r0, [sp]\n"
    "    movs r0, #1\n"
    "    mov r1, sb\n"
    "    strb r0, [r1]\n"
    "    adds r0, r5, #0\n"
    "    adds r1, r4, #0\n"
    "    mov r3, r8\n"
    "    bl __19GameMenuSpritePanelP16HardwareDmaQueueP18HardwareLinkedListUiPCcb\n"
    "    adds r5, r7, #0\n"
    "    adds r5, #0x7c\n"
    "    adds r4, r0, #0\n"
    "    ldr r1, [r7, #0x7c]\n"
    "    cmp r4, r1\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_220\n"
    "    cmp r1, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_220\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r1, r2\n"
    "    ldr r0, [r0]\n"
    "    ldr r2, [r0, #8]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    ".LRun__29BlacksmithShopResultSceneCore_220:\n"
    "    str r4, [r5]\n"
    "    ldr r0, [r7, #0x7c]\n"
    "    bl DrawFrame__19GameMenuSpritePanel\n"
    "    adds r0, r7, #0\n"
    "    mov r1, r8\n"
    "    bl DrawItems__29BlacksmithShopResultSceneCoreUi\n"
    "    movs r0, #0x8c\n"
    "    bl __builtin_new\n"
    "    adds r1, r7, #0\n"
    "    movs r2, #1\n"
    "    bl __23GameSceneMenuCursorDataP23GameSceneMenuCorePrefixUi\n"
    "    adds r6, r7, #0\n"
    "    adds r6, #0x8c\n"
    "    mov r8, r0\n"
    "    ldr r5, [r6]\n"
    "    str r6, [sp, #0x5c]\n"
    "    cmp r8, r5\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_316\n"
    "    cmp r5, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_316\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord2\n"
    "    str r0, [r5, #0x24]\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x1c\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl ReleaseObjPaletteHandle\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl _._19ObjPalettePoolOwner\n"
    "    subs r4, #8\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl ReleaseObjTileHandle\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl _._16ObjTilePoolOwner\n"
    "    adds r0, r5, #0\n"
    "    bl __builtin_delete\n"
    ".LRun__29BlacksmithShopResultSceneCore_316:\n"
    "    mov r0, r8\n"
    "    str r0, [r6]\n"
    "    movs r0, #0x88\n"
    "    bl __builtin_new\n"
    "    adds r1, r7, #0\n"
    "    bl __23GameSceneMenuSpriteDataP23GameSceneMenuCorePrefix\n"
    "    adds r6, r7, #0\n"
    "    adds r6, #0x90\n"
    "    mov r8, r0\n"
    "    ldr r5, [r6]\n"
    "    str r6, [sp, #0x60]\n"
    "    cmp r8, r5\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_398\n"
    "    cmp r5, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_398\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x74\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl ReleaseObjPaletteHandle\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl _._19ObjPalettePoolOwner\n"
    "    subs r4, #8\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl ReleaseObjTileHandle\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl _._16ObjTilePoolOwner\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord2\n"
    "    str r0, [r5, #4]\n"
    "    adds r0, r5, #0\n"
    "    bl __builtin_delete\n"
    ".LRun__29BlacksmithShopResultSceneCore_398:\n"
    "    mov r1, r8\n"
    "    str r1, [r6]\n"
    "    movs r0, #0x88\n"
    "    bl __builtin_new\n"
    "    adds r1, r7, #0\n"
    "    bl __23GameSceneMenuSpriteDataP23GameSceneMenuCorePrefix\n"
    "    movs r2, #0x86\n"
    "    lsls r2, r2, #1\n"
    "    adds r2, r2, r7\n"
    "    mov r8, r2\n"
    "    adds r6, r0, #0\n"
    "    ldr r5, [r2]\n"
    "    cmp r6, r5\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_482\n"
    "    cmp r5, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_482\n"
    "    adds r4, r5, #0\n"
    "    adds r4, #0x74\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl ReleaseObjPaletteHandle\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl _._19ObjPalettePoolOwner\n"
    "    subs r4, #8\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl ReleaseObjTileHandle\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #2\n"
    "    bl _._16ObjTilePoolOwner\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord2\n"
    "    str r0, [r5, #4]\n"
    "    adds r0, r5, #0\n"
    "    bl __builtin_delete\n"
    ".LRun__29BlacksmithShopResultSceneCore_482:\n"
    "    mov r0, r8\n"
    "    str r6, [r0]\n"
    "    ldr r1, [sp, #0x5c]\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0, #4]\n"
    "    adds r0, r7, #0\n"
    "    bl UpdateDescription__29BlacksmithShopResultSceneCorei\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    add r1, sp, #0x10\n"
    "    movs r2, #0x3f\n"
    "    strh r2, [r1]\n"
    "    adds r0, #0x50\n"
    "    strh r2, [r0]\n"
    "    movs r0, #0x10\n"
    "    bl __builtin_new\n"
    "    adds r4, r0, #0\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDisplayState\n"
    "    adds r1, r0, #0\n"
    "    movs r0, #0\n"
    "    str r0, [r4]\n"
    "    str r0, [r4, #4]\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord3\n"
    "    str r0, [r4, #8]\n"
    "    adds r5, r4, #0\n"
    "    adds r5, #0xc\n"
    "    adds r0, r5, #0\n"
    "    bl __23HardwareBlendControllerP20HardwareDisplayState\n"
    "    str r4, [sp, #0x14]\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord4\n"
    "    adds r0, r5, #0\n"
    "    movs r2, #1\n"
    "    movs r3, #1\n"
    "    bl BeginHardwareBlend\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareCommandList\n"
    "    ldr r2, [r0, #8]\n"
    "    ldr r1, [sp, #0x14]\n"
    "    ldr r2, [r2, #0x10]\n"
    "    bl _call_via_r2\n"
    "    movs r2, #0\n"
    "    str r2, [sp, #0x44]\n"
    "    mov sl, r2\n"
    "    movs r0, #0x51\n"
    "    str r0, [sp, #0x48]\n"
    "    movs r1, #0x6a\n"
    "    str r1, [sp, #0x4c]\n"
    "    str r2, [sp, #0x50]\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x54]\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #0x58]\n"
    ".LRun__29BlacksmithShopResultSceneCoreBranch604:\n"
    "    adds r0, r7, #0\n"
    "    bl UpdateHardwareFrame\n"
    "    adds r0, r7, #0\n"
    "    bl UpdateHardwareInput\n"
    "    adds r0, r7, #0\n"
    "    bl Update__26GameSceneMenuSelectionCore\n"
    "    ldr r0, [sp, #0x14]\n"
    "    ldr r1, [r0]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    lsrs r5, r0, #0x1f\n"
    "    cmp r5, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    "    ldr r2, [sp, #0x58]\n"
    "    cmp r2, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_716\n"
    "    movs r0, #0x20\n"
    "    bl __builtin_new\n"
    "    movs r2, #0x88\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    ldr r3, [r1]\n"
    "    str r5, [r1]\n"
    "    adds r2, #4\n"
    "    adds r1, r7, r2\n"
    "    ldrb r4, [r1]\n"
    "    ldr r2, [r7, #8]\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord5\n"
    "    str r1, [r0]\n"
    "    str r5, [sp, #0x1c]\n"
    "    str r3, [r0, #4]\n"
    "    str r2, [r0, #8]\n"
    "    movs r1, #0x51\n"
    "    str r1, [r0, #0xc]\n"
    "    movs r1, #0x6a\n"
    "    str r1, [r0, #0x10]\n"
    "    str r5, [r0, #0x14]\n"
    "    str r5, [r0, #0x18]\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch4024\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord0:\n"
    "    .word gText_BlacksmithUpgrade_Tools\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord1:\n"
    "    .word gText_BlacksmithUpgrade_Items\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord2:\n"
    "    .word __vt_23IndexedResourceProvider\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord3:\n"
    "    .word __vt_19HardwareBlendObject\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord4:\n"
    "    .word 0x889\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord5:\n"
    "    .word __vt_24BlacksmithShopTransition\n"
    ".LRun__29BlacksmithShopResultSceneCore_716:\n"
    "    ldr r2, [sp, #0x5c]\n"
    "    ldr r0, [r2]\n"
    "    ldr r0, [r0, #4]\n"
    "    mov sb, r0\n"
    "    ldr r1, [sp, #0x60]\n"
    "    ldr r0, [r1]\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_744\n"
    "    movs r2, #0x86\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r7, r2\n"
    "    ldr r0, [r0]\n"
    "    bl UpdateMenuSpriteRendering\n"
    ".LRun__29BlacksmithShopResultSceneCore_744:\n"
    "    movs r1, #0x84\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #7\n"
    "    bhi .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord6\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord6:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCoreTable772\n"
    ".LRun__29BlacksmithShopResultSceneCoreTable772:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_804\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase776:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2512\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase780:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2852\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase784:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_3606\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase788:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_3676\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase792:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_3912\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase796:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_3960\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase800:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_4056\n"
    ".LRun__29BlacksmithShopResultSceneCore_804:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareRepeatedKeys\n"
    "    movs r1, #0x40\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_828\n"
    "    ldr r2, [sp, #0x5c]\n"
    "    ldr r0, [r2]\n"
    "    bl MoveUp__23GameSceneMenuCursorData\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_948\n"
    ".LRun__29BlacksmithShopResultSceneCore_828:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareRepeatedKeys\n"
    "    movs r1, #0x80\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_852\n"
    "    ldr r1, [sp, #0x5c]\n"
    "    ldr r0, [r1]\n"
    "    bl MoveDown__23GameSceneMenuCursorData\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_948\n"
    ".LRun__29BlacksmithShopResultSceneCore_852:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareRepeatedKeys\n"
    "    movs r1, #0x10\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_876\n"
    "    ldr r2, [sp, #0x5c]\n"
    "    ldr r0, [r2]\n"
    "    bl MoveRight__23GameSceneMenuCursorData\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_948\n"
    ".LRun__29BlacksmithShopResultSceneCore_876:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareRepeatedKeys\n"
    "    movs r1, #0x20\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_900\n"
    "    ldr r1, [sp, #0x5c]\n"
    "    ldr r0, [r1]\n"
    "    bl MoveLeft__23GameSceneMenuCursorData\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_948\n"
    ".LRun__29BlacksmithShopResultSceneCore_900:\n"
    "    movs r4, #0\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareRepeatedKeys\n"
    "    lsrs r0, r0, #8\n"
    "    movs r1, #1\n"
    "    ands r1, r0\n"
    "    cmp r1, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_934\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareRepeatedKeys\n"
    "    lsrs r0, r0, #8\n"
    "    movs r1, #2\n"
    "    ands r1, r0\n"
    "    cmp r1, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_936\n"
    ".LRun__29BlacksmithShopResultSceneCore_934:\n"
    "    movs r4, #1\n"
    ".LRun__29BlacksmithShopResultSceneCore_936:\n"
    "    cmp r4, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_960\n"
    "    ldr r2, [sp, #0x5c]\n"
    "    ldr r0, [r2]\n"
    "    bl SwitchPanel__23GameSceneMenuCursorData\n"
    ".LRun__29BlacksmithShopResultSceneCore_948:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xcb\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_960:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwarePressedKeys\n"
    "    movs r1, #1\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_976\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2392\n"
    ".LRun__29BlacksmithShopResultSceneCore_976:\n"
    "    ldr r0, [sp, #0x60]\n"
    "    ldr r1, [r0]\n"
    "    adds r0, r1, #0\n"
    "    adds r0, #0x84\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_992\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_1840\n"
    ".LRun__29BlacksmithShopResultSceneCore_992:\n"
    "    ldr r1, [sp, #0x5c]\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0, #4]\n"
    "    cmp r1, #8\n"
    "    ble .LRun__29BlacksmithShopResultSceneCore_1120\n"
    "    movs r5, #1\n"
    "    cmp r1, #9\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_1032\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r7, r2\n"
    "    ldr r0, [r0]\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    lsrs r0, r0, #0x18\n"
    "    rsbs r1, r0, #0\n"
    "    orrs r1, r0\n"
    "    lsrs r5, r1, #0x1f\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_1068\n"
    ".LRun__29BlacksmithShopResultSceneCore_1032:\n"
    "    movs r2, #0x82\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r7, r2\n"
    "    ldr r4, [r0]\n"
    "    adds r0, r7, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetItemAt__8RucksackUi\n"
    "    bl IsEmpty__C12RucksackItem\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_1068\n"
    "    movs r5, #0\n"
    ".LRun__29BlacksmithShopResultSceneCore_1068:\n"
    "    cmp r5, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_1074\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_1074:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord7\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r0, #0x84\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r7, r0\n"
    "    movs r0, #5\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2486\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord7:\n"
    "    .word gText_BlacksmithUpgrade_SelectTool\n"
    ".LRun__29BlacksmithShopResultSceneCore_1120:\n"
    "    cmp r1, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_1126\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_1424\n"
    ".LRun__29BlacksmithShopResultSceneCore_1126:\n"
    "    adds r5, r7, #0\n"
    "    adds r5, #0xfc\n"
    "    ldr r0, [r5]\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_1144\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_1144:\n"
    "    ldr r0, [r5]\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x34\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x2f\n"
    "    bgt .LRun__29BlacksmithShopResultSceneCore_1380\n"
    "    ldr r0, [r5]\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r7, #0\n"
    "    bl IsCursedTool__C29BlacksmithShopResultSceneCoreG4Tool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_1228\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord8\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xaa\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #5\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2486\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord8:\n"
    "    .word gText_BlacksmithUpgrade_CursedTool\n"
    ".LRun__29BlacksmithShopResultSceneCore_1228:\n"
    "    ldr r1, [sp, #0x60]\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [sp, #0x5c]\n"
    "    ldr r1, [r2]\n"
    "    ldr r1, [r1, #4]\n"
    "    movs r2, #0\n"
    "    bl Show__23GameSceneMenuSpriteDataiUi\n"
    "    ldr r0, [r5]\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x35\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    movs r1, #7\n"
    "    ands r1, r0\n"
    "    cmp r1, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_1316\n"
    "    ldr r4, [r7, #8]\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord9\n"
    "    adds r4, r4, r0\n"
    "    ldr r0, [r5]\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetUpgradedTool__C6FarmerG4Tool\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x36\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    str r0, [sp, #0x48]\n"
    "    movs r1, #1\n"
    "    str r1, [sp, #0x54]\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_1336\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord9:\n"
    "    .word 0x1be8\n"
    ".LRun__29BlacksmithShopResultSceneCore_1316:\n"
    "    ldr r0, [r5]\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x37\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    str r0, [sp, #0x48]\n"
    ".LRun__29BlacksmithShopResultSceneCore_1336:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord10\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc5\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #5\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2486\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord10:\n"
    "    .word gText_BlacksmithUpgrade_SelectOre\n"
    ".LRun__29BlacksmithShopResultSceneCore_1380:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord11\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r0, #0x84\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r7, r0\n"
    "    movs r0, #5\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2486\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord11:\n"
    "    .word gText_BlacksmithUpgrade_CannotUpgradeTool\n"
    ".LRun__29BlacksmithShopResultSceneCore_1424:\n"
    "    movs r2, #0x82\n"
    "    lsls r2, r2, #1\n"
    "    adds r5, r7, r2\n"
    "    ldr r4, [r5]\n"
    "    adds r0, r7, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetToolAt__8RucksackUi\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_1460\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_1460:\n"
    "    ldr r1, [sp, #0x5c]\n"
    "    ldr r0, [r1]\n"
    "    ldr r6, [r0, #4]\n"
    "    ldr r4, [r5]\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetToolAt__8RucksackUi\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x38\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    cmp r0, #0x2f\n"
    "    ble .LRun__29BlacksmithShopResultSceneCore_1506\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_1796\n"
    ".LRun__29BlacksmithShopResultSceneCore_1506:\n"
    "    ldr r4, [r5]\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetToolAt__8RucksackUi\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r7, #0\n"
    "    bl IsCursedTool__C29BlacksmithShopResultSceneCoreG4Tool\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_1588\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord12\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #5\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2486\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord12:\n"
    "    .word gText_BlacksmithUpgrade_CursedTool\n"
    ".LRun__29BlacksmithShopResultSceneCore_1588:\n"
    "    ldr r1, [sp, #0x60]\n"
    "    ldr r0, [r1]\n"
    "    ldr r2, [sp, #0x5c]\n"
    "    ldr r1, [r2]\n"
    "    ldr r1, [r1, #4]\n"
    "    movs r2, #0\n"
    "    bl Show__23GameSceneMenuSpriteDataiUi\n"
    "    ldr r4, [r5]\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetToolAt__8RucksackUi\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x39\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    movs r1, #7\n"
    "    ands r1, r0\n"
    "    cmp r1, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_1712\n"
    "    ldr r4, [r7, #8]\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord13\n"
    "    adds r4, r4, r0\n"
    "    ldr r5, [r5]\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r5, #0\n"
    "    bl GetToolAt__8RucksackUi\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetUpgradedTool__C6FarmerG4Tool\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x3a\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    str r0, [sp, #0x48]\n"
    "    movs r1, #1\n"
    "    str r1, [sp, #0x54]\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_1750\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord13:\n"
    "    .word 0x1be8\n"
    ".LRun__29BlacksmithShopResultSceneCore_1712:\n"
    "    ldr r4, [r5]\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetToolAt__8RucksackUi\n"
    "    bl GetTool__C9ToolStack\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x3b\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C4Tool\n"
    "    str r0, [sp, #0x48]\n"
    ".LRun__29BlacksmithShopResultSceneCore_1750:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord14\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc5\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #5\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2486\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord14:\n"
    "    .word gText_BlacksmithUpgrade_SelectOre\n"
    ".LRun__29BlacksmithShopResultSceneCore_1796:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord15\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r0, #0x84\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r7, r0\n"
    "    movs r0, #5\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2486\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord15:\n"
    "    .word gText_BlacksmithUpgrade_CannotUpgradeTool\n"
    ".LRun__29BlacksmithShopResultSceneCore_1840:\n"
    "    ldr r2, [sp, #0x5c]\n"
    "    ldr r0, [r2]\n"
    "    ldr r4, [r0, #4]\n"
    "    adds r0, r1, #0\n"
    "    bl GetHighlightedSlot__C23GameSceneMenuSpriteData\n"
    "    cmp r4, r0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_1858\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_1858:\n"
    "    ldr r1, [sp, #0x5c]\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0, #4]\n"
    "    cmp r1, #8\n"
    "    bgt .LRun__29BlacksmithShopResultSceneCore_1980\n"
    "    movs r5, #0\n"
    "    cmp r1, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_1892\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xfc\n"
    "    ldr r0, [r0]\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_1928\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_1934\n"
    ".LRun__29BlacksmithShopResultSceneCore_1892:\n"
    "    movs r2, #0x82\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r7, r2\n"
    "    ldr r4, [r0]\n"
    "    adds r0, r7, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetToolAt__8RucksackUi\n"
    "    bl IsEmpty__C9ToolStack\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_1928\n"
    "    movs r5, #1\n"
    ".LRun__29BlacksmithShopResultSceneCore_1928:\n"
    "    cmp r5, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_1934\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_1934:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord16\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r0, #0x84\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r7, r0\n"
    "    movs r0, #5\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2486\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord16:\n"
    "    .word gText_BlacksmithUpgrade_InvalidUpgradeOre\n"
    ".LRun__29BlacksmithShopResultSceneCore_1980:\n"
    "    cmp r1, #9\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_2144\n"
    "    movs r1, #0x80\n"
    "    lsls r1, r1, #1\n"
    "    adds r5, r7, r1\n"
    "    ldr r0, [r5]\n"
    "    bl IsHeldItemEmpty\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_2004\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_2004:\n"
    "    ldr r0, [r5]\n"
    "    bl GetKind__C8HeldItem\n"
    "    adds r6, r0, #0\n"
    "    cmp r6, #1\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_2100\n"
    "    ldr r0, [r5]\n"
    "    bl GetArticle__C8HeldItem\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r7, #0\n"
    "    bl IsUpgradeOre__C29BlacksmithShopResultSceneCoreG7Article\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_2100\n"
    "    movs r2, #0x86\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r7, r2\n"
    "    ldr r0, [r4]\n"
    "    bl Hide__23GameSceneMenuSpriteData\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, [sp, #0x5c]\n"
    "    ldr r1, [r2]\n"
    "    ldr r1, [r1, #4]\n"
    "    movs r2, #0\n"
    "    bl Show__23GameSceneMenuSpriteDataiUi\n"
    "    ldr r0, [r5]\n"
    "    bl GetArticle__C8HeldItem\n"
    "    adds r1, r0, #0\n"
    "    add r0, sp, #0x3c\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C7Article\n"
    "    str r0, [sp, #0x4c]\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc5\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r1, #0x84\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    str r6, [r0]\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_2100:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord17\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #5\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2486\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord17:\n"
    "    .word gText_BlacksmithUpgrade_InvalidUpgradeOre\n"
    ".LRun__29BlacksmithShopResultSceneCore_2144:\n"
    "    movs r0, #0x82\n"
    "    lsls r0, r0, #1\n"
    "    adds r5, r7, r0\n"
    "    ldr r4, [r5]\n"
    "    adds r0, r7, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetItemAt__8RucksackUi\n"
    "    bl IsEmpty__C12RucksackItem\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_2180\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_2180:\n"
    "    ldr r1, [sp, #0x5c]\n"
    "    ldr r0, [r1]\n"
    "    ldr r6, [r0, #4]\n"
    "    ldr r4, [r5]\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetItemAt__8RucksackUi\n"
    "    bl GetKind__C12RucksackItem\n"
    "    mov r8, r0\n"
    "    cmp r0, #1\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_2346\n"
    "    ldr r4, [r5]\n"
    "    adds r0, r7, #0\n"
    "    adds r1, r6, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetItemAt__8RucksackUi\n"
    "    bl GetArticle__C12RucksackItem\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r7, #0\n"
    "    bl IsUpgradeOre__C29BlacksmithShopResultSceneCoreG7Article\n"
    "    lsls r0, r0, #0x18\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_2346\n"
    "    movs r2, #0x86\n"
    "    lsls r2, r2, #1\n"
    "    adds r4, r7, r2\n"
    "    ldr r0, [r4]\n"
    "    bl Hide__23GameSceneMenuSpriteData\n"
    "    ldr r0, [r4]\n"
    "    ldr r2, [sp, #0x5c]\n"
    "    ldr r1, [r2]\n"
    "    ldr r1, [r1, #4]\n"
    "    movs r2, #0\n"
    "    bl Show__23GameSceneMenuSpriteDataiUi\n"
    "    ldr r5, [r5]\n"
    "    ldr r0, [r4]\n"
    "    bl GetHighlightedSlot__C23GameSceneMenuSpriteData\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r7, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r5, #0\n"
    "    bl GetItemAt__8RucksackUi\n"
    "    bl GetArticle__C12RucksackItem\n"
    "    adds r1, r0, #0\n"
    "    mov r0, sp\n"
    "    adds r0, #0x3d\n"
    "    strb r1, [r0]\n"
    "    bl GetId__C7Article\n"
    "    str r0, [sp, #0x4c]\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc5\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r1, #0x84\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    mov r2, r8\n"
    "    str r2, [r0]\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_2346:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord18\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xc\n"
    "    movs r1, #0xc7\n"
    "    bl Start__23HardwareMusicPlayerSlotUs\n"
    "    movs r0, #0x84\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r7, r0\n"
    "    movs r0, #5\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2486\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord18:\n"
    "    .word gText_BlacksmithUpgrade_InvalidUpgradeOre\n"
    ".LRun__29BlacksmithShopResultSceneCore_2392:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwarePressedKeys\n"
    "    movs r1, #2\n"
    "    ands r0, r1\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_2488\n"
    "    movs r1, #0x86\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0]\n"
    "    adds r0, r1, #0\n"
    "    adds r0, #0x84\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_2432\n"
    "    adds r0, r1, #0\n"
    "    bl Hide__23GameSceneMenuSpriteData\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_2432:\n"
    "    ldr r2, [sp, #0x60]\n"
    "    ldr r1, [r2]\n"
    "    adds r0, r1, #0\n"
    "    adds r0, #0x84\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_2458\n"
    "    adds r0, r1, #0\n"
    "    bl Hide__23GameSceneMenuSpriteData\n"
    "    movs r0, #0\n"
    "    str r0, [sp, #0x54]\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2488\n"
    ".LRun__29BlacksmithShopResultSceneCore_2458:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord19\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #7\n"
    ".LRun__29BlacksmithShopResultSceneCore_2486:\n"
    "    str r0, [r1]\n"
    ".LRun__29BlacksmithShopResultSceneCore_2488:\n"
    "    ldr r1, [sp, #0x5c]\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0, #4]\n"
    "    cmp sb, r1\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_2500\n"
    "    b .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_2500:\n"
    "    adds r0, r7, #0\n"
    "    bl UpdateDescription__29BlacksmithShopResultSceneCorei\n"
    "    b .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord19:\n"
    "    .word gText_BlacksmithUpgrade_CannotChangeMind\n"
    ".LRun__29BlacksmithShopResultSceneCore_2512:\n"
    "    movs r4, #0\n"
    "    movs r2, #1\n"
    "    ldr r1, [sp, #0x48]\n"
    "    lsrs r0, r1, #3\n"
    "    cmp r0, #5\n"
    "    bhi .LRun__29BlacksmithShopResultSceneCore_2586\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord20\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord20:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCoreTable2540\n"
    ".LRun__29BlacksmithShopResultSceneCoreTable2540:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2564\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2544:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2568\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2548:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2572\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2552:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2576\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2556:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2580\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2560:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2584\n"
    ".LRun__29BlacksmithShopResultSceneCore_2564:\n"
    "    movs r2, #1\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2586\n"
    ".LRun__29BlacksmithShopResultSceneCore_2568:\n"
    "    movs r2, #0\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2586\n"
    ".LRun__29BlacksmithShopResultSceneCore_2572:\n"
    "    movs r2, #2\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2586\n"
    ".LRun__29BlacksmithShopResultSceneCore_2576:\n"
    "    movs r2, #3\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2586\n"
    ".LRun__29BlacksmithShopResultSceneCore_2580:\n"
    "    movs r2, #4\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2586\n"
    ".LRun__29BlacksmithShopResultSceneCore_2584:\n"
    "    movs r2, #5\n"
    ".LRun__29BlacksmithShopResultSceneCore_2586:\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    subs r0, #0x12\n"
    "    cmp r0, #0xa\n"
    "    bhi .LRun__29BlacksmithShopResultSceneCore_2678\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord21\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord21:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCoreTable2608\n"
    ".LRun__29BlacksmithShopResultSceneCoreTable2608:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2652\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2612:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2660\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2616:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2668\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2620:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2676\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2624:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2678\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2628:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2678\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2632:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2678\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2636:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2678\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2640:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2678\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2644:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2678\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2648:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2676\n"
    ".LRun__29BlacksmithShopResultSceneCore_2652:\n"
    "    ldr r4, .LRun__29BlacksmithShopResultSceneCoreWord22\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2678\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord22:\n"
    "    .word 0x1770\n"
    ".LRun__29BlacksmithShopResultSceneCore_2660:\n"
    "    ldr r4, .LRun__29BlacksmithShopResultSceneCoreWord23\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2678\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord23:\n"
    "    .word 0x4650\n"
    ".LRun__29BlacksmithShopResultSceneCore_2668:\n"
    "    ldr r4, .LRun__29BlacksmithShopResultSceneCoreWord24\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2678\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord24:\n"
    "    .word 0x8ca0\n"
    ".LRun__29BlacksmithShopResultSceneCore_2676:\n"
    "    ldr r4, .LRun__29BlacksmithShopResultSceneCoreWord25\n"
    ".LRun__29BlacksmithShopResultSceneCore_2678:\n"
    "    ldr r0, [r7, #8]\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord26\n"
    "    adds r0, r0, r1\n"
    "    adds r1, r2, #0\n"
    "    bl GetMutableFarmerToolLevel\n"
    "    bl GetToolUpgradeExperience\n"
    "    cmp r4, r0\n"
    "    bls .LRun__29BlacksmithShopResultSceneCore_2752\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord27\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    movs r2, #0x86\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r7, r2\n"
    "    ldr r0, [r0]\n"
    "    bl Hide__23GameSceneMenuSpriteData\n"
    "    movs r0, #0x84\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r7, r0\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_3898\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord25:\n"
    "    .word 0xffff\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord26:\n"
    "    .word 0x1be8\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord27:\n"
    "    .word gText_BlacksmithUpgrade_InsufficientExperience\n"
    ".LRun__29BlacksmithShopResultSceneCore_2752:\n"
    "    adds r0, r7, #0\n"
    "    ldr r1, [sp, #0x48]\n"
    "    ldr r2, [sp, #0x4c]\n"
    "    bl CompareUpgradeLevel__C29BlacksmithShopResultSceneCoreUiUi\n"
    "    cmp r0, #2\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_2800\n"
    "    cmp r0, #2\n"
    "    bhi .LRun__29BlacksmithShopResultSceneCore_2778\n"
    "    cmp r0, #1\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_2786\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_2778:\n"
    "    cmp r0, #3\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_2844\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_2786:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord28\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_3866\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord28:\n"
    "    .word gText_BlacksmithUpgrade_AlreadyUpgradedWithOre\n"
    ".LRun__29BlacksmithShopResultSceneCore_2800:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord29\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x50]\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #3\n"
    "    str r0, [r1]\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord29:\n"
    "    .word gText_BlacksmithUpgrade_DowngradeConfirmation\n"
    ".LRun__29BlacksmithShopResultSceneCore_2844:\n"
    "    movs r0, #0x84\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r7, r0\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_3728\n"
    ".LRun__29BlacksmithShopResultSceneCore_2852:\n"
    "    ldr r0, [sp, #0x4c]\n"
    "    subs r0, #0x12\n"
    "    cmp r0, #0xa\n"
    "    bhi .LRun__29BlacksmithShopResultSceneCore_2960\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord30\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord30:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCoreTable2876\n"
    ".LRun__29BlacksmithShopResultSceneCoreTable2876:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2920\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2880:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2928\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2884:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2934\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2888:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2944\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2892:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2960\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2896:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2960\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2900:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2960\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2904:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2960\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2908:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2960\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2912:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2960\n"
    ".LRun__29BlacksmithShopResultSceneCoreCase2916:\n"
    "    .word .LRun__29BlacksmithShopResultSceneCore_2956\n"
    ".LRun__29BlacksmithShopResultSceneCore_2920:\n"
    "    movs r1, #0xfa\n"
    "    lsls r1, r1, #2\n"
    "    str r1, [sp, #0x44]\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2960\n"
    ".LRun__29BlacksmithShopResultSceneCore_2928:\n"
    "    movs r2, #0xfa\n"
    "    lsls r2, r2, #3\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2958\n"
    ".LRun__29BlacksmithShopResultSceneCore_2934:\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord31\n"
    "    str r0, [sp, #0x44]\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2960\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord31:\n"
    "    .word 0xbb8\n"
    ".LRun__29BlacksmithShopResultSceneCore_2944:\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord32\n"
    "    str r1, [sp, #0x44]\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_2960\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord32:\n"
    "    .word 0x1388\n"
    ".LRun__29BlacksmithShopResultSceneCore_2956:\n"
    "    ldr r2, .LRun__29BlacksmithShopResultSceneCoreWord33\n"
    ".LRun__29BlacksmithShopResultSceneCore_2958:\n"
    "    str r2, [sp, #0x44]\n"
    ".LRun__29BlacksmithShopResultSceneCore_2960:\n"
    "    movs r0, #0x8c\n"
    "    lsls r0, r0, #1\n"
    "    adds r4, r7, r0\n"
    "    movs r1, #0\n"
    "    strb r1, [r4]\n"
    "    add r5, sp, #0x20\n"
    "    ldr r0, [sp, #0x44]\n"
    "    adds r1, r5, #0\n"
    "    movs r2, #0\n"
    "    bl FormatSignedDecimal\n"
    "    mov r8, r4\n"
    "    ldr r2, .LRun__29BlacksmithShopResultSceneCoreWord34\n"
    "    mov sl, r2\n"
    "    mov r0, r8\n"
    "    bl strlen\n"
    "    mov r1, r8\n"
    "    adds r1, r1, r0\n"
    "    mov sb, r1\n"
    "    movs r1, #0x9f\n"
    "    subs r4, r1, r0\n"
    "    cmp r4, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3040\n"
    "    mov r0, sl\n"
    "    bl strlen\n"
    "    adds r6, r0, #0\n"
    "    cmp r6, r4\n"
    "    bls .LRun__29BlacksmithShopResultSceneCore_3022\n"
    "    adds r6, r4, #0\n"
    ".LRun__29BlacksmithShopResultSceneCore_3022:\n"
    "    mov r0, sb\n"
    "    mov r1, sl\n"
    "    adds r2, r6, #0\n"
    "    bl memcpy\n"
    "    mov r2, sb\n"
    "    adds r0, r2, r6\n"
    "    movs r1, #0\n"
    "    strb r1, [r0]\n"
    ".LRun__29BlacksmithShopResultSceneCore_3040:\n"
    "    mov r5, r8\n"
    "    adds r0, r5, #0\n"
    "    bl strlen\n"
    "    adds r2, r5, r0\n"
    "    mov r8, r2\n"
    "    movs r1, #0x9f\n"
    "    subs r4, r1, r0\n"
    "    cmp r4, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3092\n"
    "    add r0, sp, #0x20\n"
    "    bl strlen\n"
    "    adds r6, r0, #0\n"
    "    cmp r6, r4\n"
    "    bls .LRun__29BlacksmithShopResultSceneCore_3074\n"
    "    adds r6, r4, #0\n"
    ".LRun__29BlacksmithShopResultSceneCore_3074:\n"
    "    mov r0, r8\n"
    "    add r1, sp, #0x20\n"
    "    adds r2, r6, #0\n"
    "    bl memcpy\n"
    "    mov r0, r8\n"
    "    adds r1, r0, r6\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".LRun__29BlacksmithShopResultSceneCore_3092:\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord35\n"
    "    mov r8, r1\n"
    "    adds r0, r5, #0\n"
    "    bl strlen\n"
    "    adds r5, r5, r0\n"
    "    movs r1, #0x9f\n"
    "    subs r6, r1, r0\n"
    "    cmp r6, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3142\n"
    "    mov r0, r8\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r6\n"
    "    bls .LRun__29BlacksmithShopResultSceneCore_3126\n"
    "    adds r4, r6, #0\n"
    ".LRun__29BlacksmithShopResultSceneCore_3126:\n"
    "    adds r0, r5, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r1, r5, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".LRun__29BlacksmithShopResultSceneCore_3142:\n"
    "    adds r0, r7, #0\n"
    "    ldr r1, [sp, #0x48]\n"
    "    ldr r2, [sp, #0x4c]\n"
    "    bl GetUpgradeWorkDays__C29BlacksmithShopResultSceneCoreUiUi\n"
    "    mov sl, r0\n"
    "    add r1, sp, #0x20\n"
    "    movs r2, #0\n"
    "    bl FormatSignedDecimal\n"
    "    movs r2, #0x8c\n"
    "    lsls r2, r2, #1\n"
    "    adds r6, r7, r2\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord36\n"
    "    mov sb, r0\n"
    "    adds r0, r6, #0\n"
    "    bl strlen\n"
    "    adds r1, r6, r0\n"
    "    mov r8, r1\n"
    "    movs r1, #0x9f\n"
    "    subs r5, r1, r0\n"
    "    cmp r5, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3222\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .LRun__29BlacksmithShopResultSceneCore_3204\n"
    "    adds r4, r5, #0\n"
    ".LRun__29BlacksmithShopResultSceneCore_3204:\n"
    "    mov r0, r8\n"
    "    mov r1, sb\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    mov r2, r8\n"
    "    adds r1, r2, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".LRun__29BlacksmithShopResultSceneCore_3222:\n"
    "    adds r0, r6, #0\n"
    "    bl strlen\n"
    "    adds r1, r6, r0\n"
    "    mov r8, r1\n"
    "    movs r1, #0x9f\n"
    "    subs r5, r1, r0\n"
    "    cmp r5, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3272\n"
    "    add r0, sp, #0x20\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .LRun__29BlacksmithShopResultSceneCore_3254\n"
    "    adds r4, r5, #0\n"
    ".LRun__29BlacksmithShopResultSceneCore_3254:\n"
    "    mov r0, r8\n"
    "    add r1, sp, #0x20\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    mov r2, r8\n"
    "    adds r1, r2, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".LRun__29BlacksmithShopResultSceneCore_3272:\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord37\n"
    "    mov sb, r0\n"
    "    adds r0, r6, #0\n"
    "    bl strlen\n"
    "    adds r1, r6, r0\n"
    "    mov r8, r1\n"
    "    movs r1, #0x9f\n"
    "    subs r5, r1, r0\n"
    "    cmp r5, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3326\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .LRun__29BlacksmithShopResultSceneCore_3308\n"
    "    adds r4, r5, #0\n"
    ".LRun__29BlacksmithShopResultSceneCore_3308:\n"
    "    mov r0, r8\n"
    "    mov r1, sb\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    mov r2, r8\n"
    "    adds r1, r2, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".LRun__29BlacksmithShopResultSceneCore_3326:\n"
    "    ldr r0, .LRun__29BlacksmithShopResultSceneCoreWord38\n"
    "    mov r8, r0\n"
    "    adds r0, r6, #0\n"
    "    bl strlen\n"
    "    adds r6, r6, r0\n"
    "    movs r1, #0x9f\n"
    "    subs r5, r1, r0\n"
    "    cmp r5, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3376\n"
    "    mov r0, r8\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .LRun__29BlacksmithShopResultSceneCore_3360\n"
    "    adds r4, r5, #0\n"
    ".LRun__29BlacksmithShopResultSceneCore_3360:\n"
    "    adds r0, r6, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r1, r6, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".LRun__29BlacksmithShopResultSceneCore_3376:\n"
    "    ldr r0, [r7, #8]\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord39\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #0\n"
    "    ldr r2, [sp, #0x44]\n"
    "    cmp r0, r2\n"
    "    bhs .LRun__29BlacksmithShopResultSceneCore_3394\n"
    "    movs r1, #1\n"
    ".LRun__29BlacksmithShopResultSceneCore_3394:\n"
    "    cmp r1, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3568\n"
    "    movs r0, #0x8c\n"
    "    lsls r0, r0, #1\n"
    "    adds r6, r7, r0\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord40\n"
    "    mov sb, r1\n"
    "    adds r0, r6, #0\n"
    "    bl strlen\n"
    "    adds r2, r6, r0\n"
    "    mov r8, r2\n"
    "    movs r1, #0x9f\n"
    "    subs r5, r1, r0\n"
    "    cmp r5, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3458\n"
    "    mov r0, sb\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .LRun__29BlacksmithShopResultSceneCore_3440\n"
    "    adds r4, r5, #0\n"
    ".LRun__29BlacksmithShopResultSceneCore_3440:\n"
    "    mov r0, r8\n"
    "    mov r1, sb\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    mov r0, r8\n"
    "    adds r1, r0, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".LRun__29BlacksmithShopResultSceneCore_3458:\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord41\n"
    "    mov r8, r1\n"
    "    mov r4, r8\n"
    "    adds r0, r6, #0\n"
    "    bl strlen\n"
    "    adds r6, r6, r0\n"
    "    movs r1, #0x9f\n"
    "    subs r5, r1, r0\n"
    "    cmp r5, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3510\n"
    "    adds r0, r4, #0\n"
    "    bl strlen\n"
    "    adds r4, r0, #0\n"
    "    cmp r4, r5\n"
    "    bls .LRun__29BlacksmithShopResultSceneCore_3494\n"
    "    adds r4, r5, #0\n"
    ".LRun__29BlacksmithShopResultSceneCore_3494:\n"
    "    adds r0, r6, #0\n"
    "    mov r1, r8\n"
    "    adds r2, r4, #0\n"
    "    bl memcpy\n"
    "    adds r1, r6, r4\n"
    "    movs r0, #0\n"
    "    strb r0, [r1]\n"
    ".LRun__29BlacksmithShopResultSceneCore_3510:\n"
    "    movs r2, #0x86\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r7, r2\n"
    "    ldr r0, [r0]\n"
    "    bl Hide__23GameSceneMenuSpriteData\n"
    "    movs r0, #0x84\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r7, r0\n"
    "    movs r0, #5\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_3576\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord33:\n"
    "    .word 0xc350\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord34:\n"
    "    .word gText_BlacksmithUpgrade_WorkOrderPrefix\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord35:\n"
    "    .word gText_BlacksmithUpgrade_WorkOrderGoldSuffix\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord36:\n"
    "    .word gText_BlacksmithUpgrade_WorkOrderDaysPrefix\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord37:\n"
    "    .word gText_BlacksmithUpgrade_WorkOrderDaysSuffix\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord38:\n"
    "    .word gText_BlacksmithUpgrade_WorkOrderConfirmation\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord39:\n"
    "    .word 0x1ab8\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord40:\n"
    "    .word gText_BlacksmithUpgrade_InsufficientGoldPageBreak\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord41:\n"
    "    .word gText_BlacksmithUpgrade_InsufficientGold\n"
    ".LRun__29BlacksmithShopResultSceneCore_3568:\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #3\n"
    ".LRun__29BlacksmithShopResultSceneCore_3576:\n"
    "    str r0, [r1]\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    movs r0, #0x8c\n"
    "    lsls r0, r0, #1\n"
    "    adds r1, r7, r0\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_3606:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x88\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #3\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3620\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_3620:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    adds r0, r4, #0\n"
    "    bl HideUiWindowPortrait\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord42\n"
    "    ldr r2, .LRun__29BlacksmithShopResultSceneCoreWord43\n"
    "    movs r0, #0\n"
    "    str r0, [sp]\n"
    "    str r0, [sp, #4]\n"
    "    str r0, [sp, #8]\n"
    "    str r0, [sp, #0xc]\n"
    "    adds r0, r4, #0\n"
    "    movs r3, #0\n"
    "    bl SetUiWindowChoices\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #4\n"
    "    str r0, [r1]\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord42:\n"
    "    .word gText_BlacksmithUpgrade_ResultYes\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord43:\n"
    "    .word gText_BlacksmithUpgrade_ResultNo\n"
    ".LRun__29BlacksmithShopResultSceneCore_3676:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x88\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #3\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3690\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_3690:\n"
    "    adds r4, r7, #0\n"
    "    adds r4, #0x80\n"
    "    adds r0, r4, #0\n"
    "    bl GetChoiceResult__C12UiStateOwner\n"
    "    cmp r0, #1\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3712\n"
    "    cmp r0, #2\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3864\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_3712:\n"
    "    ldr r0, [sp, #0x50]\n"
    "    cmp r0, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3736\n"
    "    movs r1, #0\n"
    "    str r1, [sp, #0x50]\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    ".LRun__29BlacksmithShopResultSceneCore_3728:\n"
    "    movs r0, #2\n"
    "    str r0, [r1]\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_3736:\n"
    "    ldr r1, [sp, #0x60]\n"
    "    ldr r0, [r1]\n"
    "    bl GetHighlightedSlot__C23GameSceneMenuSpriteData\n"
    "    cmp r0, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_3762\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0xfc\n"
    "    ldr r0, [r0]\n"
    "    movs r1, #1\n"
    "    bl SubtractAmount__9ToolStackUi\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_3802\n"
    ".LRun__29BlacksmithShopResultSceneCore_3762:\n"
    "    movs r2, #0x82\n"
    "    lsls r2, r2, #1\n"
    "    adds r0, r7, r2\n"
    "    ldr r4, [r0]\n"
    "    ldr r1, [sp, #0x60]\n"
    "    ldr r0, [r1]\n"
    "    bl GetHighlightedSlot__C23GameSceneMenuSpriteData\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r7, #0\n"
    "    movs r2, #0\n"
    "    bl GetItemIndex__C23GameSceneMenuCorePrefixii\n"
    "    adds r1, r0, #0\n"
    "    adds r0, r4, #0\n"
    "    bl GetToolAt__8RucksackUi\n"
    "    movs r1, #1\n"
    "    bl SubtractAmount__9ToolStackUi\n"
    ".LRun__29BlacksmithShopResultSceneCore_3802:\n"
    "    ldr r2, [sp, #0x54]\n"
    "    cmp r2, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3816\n"
    "    ldr r1, [sp, #0x48]\n"
    "    lsrs r0, r1, #3\n"
    "    lsls r0, r0, #3\n"
    "    str r0, [sp, #0x48]\n"
    ".LRun__29BlacksmithShopResultSceneCore_3816:\n"
    "    ldr r0, [sp, #0x14]\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord44\n"
    "    adds r0, #0xc\n"
    "    movs r2, #1\n"
    "    movs r3, #1\n"
    "    bl EndHardwareBlend\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareCommandList\n"
    "    ldr r2, [r0, #8]\n"
    "    ldr r1, [sp, #0x14]\n"
    "    ldr r2, [r2, #0x10]\n"
    "    bl _call_via_r2\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #6\n"
    "    str r0, [r1]\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord44:\n"
    "    .word 0x889\n"
    ".LRun__29BlacksmithShopResultSceneCore_3864:\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord45\n"
    ".LRun__29BlacksmithShopResultSceneCore_3866:\n"
    "    adds r0, r4, #0\n"
    "    bl SetUiWindowText\n"
    "    adds r0, r4, #0\n"
    "    movs r1, #0xa8\n"
    "    bl ShowPortrait__C12UiStateOwnerUi\n"
    "    movs r1, #0x86\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r7, r1\n"
    "    ldr r0, [r0]\n"
    "    bl Hide__23GameSceneMenuSpriteData\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    ".LRun__29BlacksmithShopResultSceneCore_3898:\n"
    "    movs r0, #5\n"
    "    str r0, [r1]\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    "    movs r0, r0\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord45:\n"
    "    .word gText_BlacksmithUpgrade_CannotChangeMind\n"
    ".LRun__29BlacksmithShopResultSceneCore_3912:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x88\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #3\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_3926\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_3926:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x80\n"
    "    bl HideUiWindowPortrait\n"
    "    ldr r1, [sp, #0x5c]\n"
    "    ldr r0, [r1]\n"
    "    ldr r1, [r0, #4]\n"
    "    adds r0, r7, #0\n"
    "    bl UpdateDescription__29BlacksmithShopResultSceneCorei\n"
    "    movs r2, #0x84\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    movs r0, #0\n"
    "    str r0, [r1]\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_3960:\n"
    "    ldr r0, [sp, #0x14]\n"
    "    ldr r1, [r0]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    lsrs r5, r0, #0x1f\n"
    "    cmp r5, #0\n"
    "    bne .LRun__29BlacksmithShopResultSceneCore_4056\n"
    "    movs r0, #0x20\n"
    "    bl __builtin_new\n"
    "    movs r2, #0x88\n"
    "    lsls r2, r2, #1\n"
    "    adds r1, r7, r2\n"
    "    ldr r3, [r1]\n"
    "    str r5, [r1]\n"
    "    adds r2, #4\n"
    "    adds r1, r7, r2\n"
    "    ldrb r4, [r1]\n"
    "    ldr r2, [r7, #8]\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord46\n"
    "    str r1, [r0]\n"
    "    str r5, [sp, #0x1c]\n"
    "    str r3, [r0, #4]\n"
    "    str r2, [r0, #8]\n"
    "    ldr r1, [sp, #0x48]\n"
    "    str r1, [r0, #0xc]\n"
    "    ldr r2, [sp, #0x4c]\n"
    "    str r2, [r0, #0x10]\n"
    "    ldr r1, [sp, #0x44]\n"
    "    str r1, [r0, #0x14]\n"
    "    mov r2, sl\n"
    "    str r2, [r0, #0x18]\n"
    ".LRun__29BlacksmithShopResultSceneCoreBranch4024:\n"
    "    strb r4, [r0, #0x1c]\n"
    "    str r5, [sp, #0x18]\n"
    "    ldr r1, [sp, #0x40]\n"
    "    str r0, [r1]\n"
    "    ldr r1, [sp, #0x14]\n"
    "    cmp r1, #0\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_4128\n"
    "    ldr r0, [r1, #8]\n"
    "    ldr r2, [r0, #0xc]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #3\n"
    "    bl _call_via_r2\n"
    "    b .LRun__29BlacksmithShopResultSceneCore_4128\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord46:\n"
    "    .word __vt_24BlacksmithShopTransition\n"
    ".LRun__29BlacksmithShopResultSceneCore_4056:\n"
    "    adds r0, r7, #0\n"
    "    adds r0, #0x88\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #3\n"
    "    beq .LRun__29BlacksmithShopResultSceneCore_4070\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_4070:\n"
    "    ldr r2, [sp, #0x14]\n"
    "    ldr r1, [r2]\n"
    "    rsbs r0, r1, #0\n"
    "    orrs r0, r1\n"
    "    cmp r0, #0\n"
    "    bge .LRun__29BlacksmithShopResultSceneCore_4086\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCore_4086:\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x58]\n"
    "    ldr r1, .LRun__29BlacksmithShopResultSceneCoreWord47\n"
    "    adds r0, r2, #0\n"
    "    adds r0, #0xc\n"
    "    movs r2, #1\n"
    "    movs r3, #1\n"
    "    bl EndHardwareBlend\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareCommandList\n"
    "    ldr r2, [r0, #8]\n"
    "    ldr r1, [sp, #0x14]\n"
    "    ldr r2, [r2, #0x10]\n"
    "    bl _call_via_r2\n"
    "    bl .LRun__29BlacksmithShopResultSceneCoreBranch604\n"
    ".LRun__29BlacksmithShopResultSceneCoreWord47:\n"
    "    .word 0x889\n"
    ".LRun__29BlacksmithShopResultSceneCore_4128:\n"
    "    ldr r0, [sp, #0x40]\n"
    "    add sp, #0x64\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r1}\n"
    "    bx r1\n"
    "    movs r0, r0\n"
    "    .size Run__29BlacksmithShopResultSceneCore, . - Run__29BlacksmithShopResultSceneCore\n"
);
#endif

BlacksmithShopResultScene::BlacksmithShopResultScene(SceneTransitionOwner next,
    GameStateSaveImage * image, u8 has_purchased)
    : core(new BlacksmithShopResultSceneCore(next, image, has_purchased)),
      continuation(next)
{
}

BlacksmithShopResultScene::~BlacksmithShopResultScene()
{
}

SceneTransitionOwner BlacksmithShopResultScene::Run()
{
    return core->Run();
}

// The upgrade UI is a distinct later rodata block in every regional ROM.
#include FOMT_TEXT_INCLUDE(scene_blacksmith_upgrade.cc)
