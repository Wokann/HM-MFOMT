#include "config.h"
#include "constants/animations.h"
#include "constants/articles.h"
#include "constants/object_icons.h"
#include "constants/portraits.h"
#include "constants/songs.h"
#include "constants/tools.h"
#include "hardware_blend_owner.hh"
#include "decimal_text.hh"
#include "scene_menu_transitions.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_blacksmith_upgrade.hh"
#include "shop_common.hh"
#include "game_state.hh"
#include "game_menu_panels.hh"

BlacksmithShopResultSceneCore::BlacksmithShopResultSceneCore(
    SceneTransitionOwner next, GameStateSaveImage * image, u8 purchased)
    : GameSceneMenuSelectionCore(image)
    , held_tool(&save->farmer.held_tool)
    , held_item(&save->farmer.held_item)
    , rucksack(&save->farmer.rucksack)
    , phase(BLACKSMITH_UPGRADE_SELECT_ITEMS)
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

void BlacksmithShopResultSceneCore::UpdateDescription(i32 selection)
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
            gText_BlacksmithUpgrade_EmptyDescription, 0, nullptr);
}

bool BlacksmithShopResultSceneCore::IsCursedTool(Tool tool) const
{
    if (tool.GetId() > ITEM_TOOL_FISHING_ROD_MYTHIC)
        return false;
    if ((tool.GetId() & Tool::LEVEL_MASK) != ITEM_TOOL_LEVEL_CURSED)
        return false;
    return true;
}

bool BlacksmithShopResultSceneCore::IsUpgradeOre(Article ore) const
{
    if (ore.GetId() == ITEM_ARTICLE_COPPER)
        return true;
    if (ore.GetId() == ITEM_ARTICLE_SILVER)
        return true;
    if (ore.GetId() == ITEM_ARTICLE_GOLD)
        return true;
    if (ore.GetId() == ITEM_ARTICLE_MYSTRILE)
        return true;
    if (ore.GetId() != ITEM_ARTICLE_MYTHIC_STONE)
        return false;
    return true;
}

u32 BlacksmithShopResultSceneCore::CompareUpgradeLevel(u32 tool_id, u32 ore_id) const
{
    u32 current_level = tool_id & Tool::LEVEL_MASK;
    u32 target_level = ITEM_TOOL_LEVEL_IRON;
    u32 result = 0;
    switch (ore_id) {
    case ITEM_ARTICLE_COPPER:
        target_level = ITEM_TOOL_LEVEL_COPPER;
        break;
    case ITEM_ARTICLE_SILVER:
        target_level = ITEM_TOOL_LEVEL_SILVER;
        break;
    case ITEM_ARTICLE_GOLD:
        target_level = ITEM_TOOL_LEVEL_GOLD;
        break;
    case ITEM_ARTICLE_MYSTRILE:
        target_level = ITEM_TOOL_LEVEL_MYSTRILE;
        break;
    case ITEM_ARTICLE_MYTHIC_STONE:
        target_level = ITEM_TOOL_LEVEL_MYTHIC;
        break;
    }
    if (current_level == target_level)
        result = BLACKSMITH_LEVEL_UNCHANGED;
    else if (current_level > target_level)
        result = BLACKSMITH_LEVEL_DOWNGRADE;
    else if (current_level < target_level)
        result = BLACKSMITH_LEVEL_UPGRADE;
    return result;
}

u32 BlacksmithShopResultSceneCore::GetUpgradeWorkDays(u32 tool_id, u32 ore_id) const
{
    u32 current_level = tool_id & Tool::LEVEL_MASK;
    u32 target_level = ITEM_TOOL_LEVEL_IRON;
    u32 result = 0;
    switch (ore_id) {
    case ITEM_ARTICLE_COPPER:
        target_level = ITEM_TOOL_LEVEL_COPPER;
        break;
    case ITEM_ARTICLE_SILVER:
        target_level = ITEM_TOOL_LEVEL_SILVER;
        break;
    case ITEM_ARTICLE_GOLD:
        target_level = ITEM_TOOL_LEVEL_GOLD;
        break;
    case ITEM_ARTICLE_MYSTRILE:
        target_level = ITEM_TOOL_LEVEL_MYSTRILE;
        break;
    case ITEM_ARTICLE_MYTHIC_STONE:
        target_level = ITEM_TOOL_LEVEL_MYTHIC;
        break;
    }
    if (current_level == target_level) {
        result = 0;
    } else if (current_level > target_level) {
        result = 1;
    } else if (current_level < target_level) {
        result = target_level - current_level;
        if (current_level == ITEM_TOOL_LEVEL_BLESSED && target_level == ITEM_TOOL_LEVEL_MYTHIC)
            result = 2;
    }
    return result;
}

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
    cursor = new GameSceneMenuCursorData(this, MENU_GRID_LEFT_FIRST);
    sprite = new GameSceneMenuSpriteData(this);
    ore_sprite = new GameSceneMenuSpriteData(this);
    UpdateDescription(cursor->selection);

    HardwareDisplayRegisterValue display_value;
    GetHardwareDisplayState(&state)->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&state)));
    blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&state)->Append(blend.object);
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
        case BLACKSMITH_UPGRADE_SELECT_ITEMS: {
            if (static_cast<u8>(GetHardwareRepeatedKeys(&state) & DPAD_UP)) {
                cursor->MoveUp();
                music.Start(AUDIO_SFX_MENU_CURSOR);
            } else if (static_cast<u8>(GetHardwareRepeatedKeys(&state) & DPAD_DOWN)) {
                cursor->MoveDown();
                music.Start(AUDIO_SFX_MENU_CURSOR);
            } else if (static_cast<u8>(GetHardwareRepeatedKeys(&state) & DPAD_RIGHT)) {
                cursor->MoveRight();
                music.Start(AUDIO_SFX_MENU_CURSOR);
            } else if (static_cast<u8>(GetHardwareRepeatedKeys(&state) & DPAD_LEFT)) {
                cursor->MoveLeft();
                music.Start(AUDIO_SFX_MENU_CURSOR);
            } else {
                bool switch_panel = false;
                if (HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(&state), R_BUTTON)
                        || HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(&state), L_BUTTON))
                    switch_panel = true;
                if (switch_panel) {
                    cursor->SwitchPanel();
                    music.Start(AUDIO_SFX_MENU_CURSOR);
                } else if (static_cast<u8>(GetHardwarePressedKeys(&state) & A_BUTTON)) {
                    if (!sprite->highlight_visible) {
                        i32 selection = cursor->selection;
                        if (selection > MENU_GRID_LEFT_LAST) {
                            bool empty = true;
                            if (selection == MENU_GRID_RIGHT_HEADER)
                                empty = IsHeldItemEmpty(held_item) != 0;
                            else if (!rucksack->GetItemAt(GetItemIndex(selection, 0)).IsEmpty())
                                empty = false;
                            if (!empty) {
                                SetUiWindowText(&ui, gText_BlacksmithUpgrade_SelectTool);
                                ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                music.Start(AUDIO_SFX_ERROR);
                                phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
                            }
                        } else if (selection == MENU_GRID_LEFT_HEADER) {
                            if (!held_tool->IsEmpty()) {
                                if (held_tool->GetTool().GetId() <= ITEM_TOOL_FISHING_ROD_MYTHIC) {
                                    if (IsCursedTool(held_tool->GetTool())) {
                                        SetUiWindowText(&ui, gText_BlacksmithUpgrade_CursedTool);
                                        ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_ANGRY);
                                        music.Start(AUDIO_SFX_ERROR);
                                        phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
                                    } else {
                                        sprite->Show(cursor->selection, 0);
                                        if ((held_tool->GetTool().GetId() & Tool::LEVEL_MASK) == ITEM_TOOL_LEVEL_IRON) {
                                            tool_id = save->farmer.GetUpgradedTool(
                                                held_tool->GetTool()).GetId();
                                            used_base_tool = true;
                                        } else {
                                            tool_id = held_tool->GetTool().GetId();
                                        }
                                        SetUiWindowText(&ui, gText_BlacksmithUpgrade_SelectOre);
                                        ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                        music.Start(AUDIO_SFX_MENU_CONFIRM);
                                        phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
                                    }
                                } else {
                                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_CannotUpgradeTool);
                                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                    music.Start(AUDIO_SFX_ERROR);
                                    phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
                                }
                            }
                        } else if (!rucksack->GetToolAt(GetItemIndex(selection, 0)).IsEmpty()) {
                            i32 slot = cursor->selection;
                            Tool tool = rucksack->GetToolAt(GetItemIndex(slot, 0)).GetTool();
                            if (tool.GetId() <= ITEM_TOOL_FISHING_ROD_MYTHIC) {
                                if (IsCursedTool(rucksack->GetToolAt(GetItemIndex(slot, 0)).GetTool())) {
                                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_CursedTool);
                                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                    music.Start(AUDIO_SFX_ERROR);
                                    phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
                                } else {
                                    sprite->Show(cursor->selection, 0);
                                    if ((rucksack->GetToolAt(GetItemIndex(slot, 0)).GetTool().GetId() & Tool::LEVEL_MASK) == ITEM_TOOL_LEVEL_IRON) {
                                        tool_id = save->farmer.GetUpgradedTool(
                                            rucksack->GetToolAt(GetItemIndex(slot, 0)).GetTool()).GetId();
                                        used_base_tool = true;
                                    } else {
                                        tool_id = rucksack->GetToolAt(GetItemIndex(slot, 0)).GetTool().GetId();
                                    }
                                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_SelectOre);
                                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                    music.Start(AUDIO_SFX_MENU_CONFIRM);
                                    phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
                                }
                            } else {
                                SetUiWindowText(&ui, gText_BlacksmithUpgrade_CannotUpgradeTool);
                                ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                music.Start(AUDIO_SFX_ERROR);
                                phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
                            }
                        }
                    } else {
                        i32 const current_selection = cursor->selection;
                        if (current_selection != static_cast<i32>(sprite->GetHighlightedSlot())) {
                            i32 selection = cursor->selection;
                            if (selection <= MENU_GRID_LEFT_LAST) {
                                bool occupied = false;
                                if (selection == MENU_GRID_LEFT_HEADER) {
                                    if (!held_tool->IsEmpty())
                                        occupied = true;
                                } else if (!rucksack->GetToolAt(GetItemIndex(selection, 0)).IsEmpty()) {
                                    occupied = true;
                                }
                                if (occupied) {
                                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_InvalidUpgradeOre);
                                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                    music.Start(AUDIO_SFX_ERROR);
                                    phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
                                }
                            } else if (selection == MENU_GRID_RIGHT_HEADER) {
                                if (!IsHeldItemEmpty(held_item)) {
                                    if (held_item->GetKind() == HELD_ITEM_KIND_ARTICLE
                                        && IsUpgradeOre(held_item->GetArticle())) {
                                        ore_sprite->Hide();
                                        ore_sprite->Show(cursor->selection, 0);
                                        ore_id = held_item->GetArticle().GetId();
                                        music.Start(AUDIO_SFX_MENU_CONFIRM);
                                        phase = BLACKSMITH_UPGRADE_CHECK_EXPERIENCE;
                                    } else {
                                        SetUiWindowText(&ui, gText_BlacksmithUpgrade_InvalidUpgradeOre);
                                        ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                        music.Start(AUDIO_SFX_ERROR);
                                        phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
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
                                    music.Start(AUDIO_SFX_MENU_CONFIRM);
                                    phase = BLACKSMITH_UPGRADE_CHECK_EXPERIENCE;
                                } else {
                                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_InvalidUpgradeOre);
                                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                                    music.Start(AUDIO_SFX_ERROR);
                                    phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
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
                        phase = BLACKSMITH_UPGRADE_LEAVE_WITHOUT_ORDER;
                    }
                }
            }
            if (previous != cursor->selection)
                UpdateDescription(cursor->selection);
            break;
        }
        case BLACKSMITH_UPGRADE_CHECK_EXPERIENCE: {
            u32 needed = 0;
            i32 experience_slot = Farmer::TOOL_SLOT_SICKLE;
            switch (tool_id >> Tool::KIND_SHIFT) {
            case ITEM_TOOL_KIND_SICKLE:
                experience_slot = Farmer::TOOL_SLOT_SICKLE;
                break;
            case ITEM_TOOL_KIND_HOE:
                experience_slot = Farmer::TOOL_SLOT_HOE;
                break;
            case ITEM_TOOL_KIND_AXE:
                experience_slot = Farmer::TOOL_SLOT_AXE;
                break;
            case ITEM_TOOL_KIND_HAMMER:
                experience_slot = Farmer::TOOL_SLOT_HAMMER;
                break;
            case ITEM_TOOL_KIND_WATERING_CAN:
                experience_slot = Farmer::TOOL_SLOT_WATERING_CAN;
                break;
            case ITEM_TOOL_KIND_FISHING_ROD:
                experience_slot = Farmer::TOOL_SLOT_FISHING_ROD;
                break;
            }
            switch (ore_id) {
            case ITEM_ARTICLE_COPPER:
                needed = ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_COPPER;
                break;
            case ITEM_ARTICLE_SILVER:
                needed = ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_SILVER;
                break;
            case ITEM_ARTICLE_GOLD:
                needed = ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_GOLD;
                break;
            case ITEM_ARTICLE_MYSTRILE:
            case ITEM_ARTICLE_MYTHIC_STONE:
                needed = ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_MYSTRILE_OR_MYTHIC;
                break;
            }
            if (needed > GetToolUpgradeExperience(GetMutableFarmerToolLevel(save->farmer, experience_slot))) {
                SetUiWindowText(&ui, gText_BlacksmithUpgrade_InsufficientExperience);
                ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                ore_sprite->Hide();
                phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
            } else {
                switch (CompareUpgradeLevel(tool_id, ore_id)) {
                case BLACKSMITH_LEVEL_UNCHANGED:
                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_AlreadyUpgradedWithOre);
                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                    ore_sprite->Hide();
                    phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
                    break;
                case BLACKSMITH_LEVEL_DOWNGRADE:
                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_DowngradeConfirmation);
                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                    confirm_downgrade = true;
                    phase = BLACKSMITH_UPGRADE_DISPLAY_CONFIRMATION;
                    break;
                case BLACKSMITH_LEVEL_UPGRADE:
                    phase = BLACKSMITH_UPGRADE_DISPLAY_WORK_ORDER;
                    break;
                }
            }
            break;
        }
        case BLACKSMITH_UPGRADE_DISPLAY_WORK_ORDER: {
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
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            work_order_description += gText_BlacksmithUpgrade_WorkOrderPrefix;
            FormatMenuDecimal(price, number, 0);
            (work_order_description += number) += gText_BlacksmithUpgrade_WorkOrderGoldSuffix;
            days = GetUpgradeWorkDays(tool_id, ore_id);
            FormatMenuDecimal(days, number, 0);
            char const * const days_suffix = gText_BlacksmithUpgrade_WorkOrderDaysSuffix;
            (work_order_description += number) += days_suffix;
#elif defined(REGION_US)
            FormatMenuDecimal(price, number, 0);
            ((work_order_description += gText_BlacksmithUpgrade_WorkOrderPrefix) += number)
                += gText_BlacksmithUpgrade_WorkOrderGoldSuffix;
            days = GetUpgradeWorkDays(tool_id, ore_id);
            FormatMenuDecimal(days, number, 0);
            (((work_order_description += gText_BlacksmithUpgrade_WorkOrderDaysPrefix) += number)
                += gText_BlacksmithUpgrade_WorkOrderDaysSuffix) += gText_BlacksmithUpgrade_WorkOrderConfirmation;
#endif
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
                phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
            } else {
                phase = BLACKSMITH_UPGRADE_DISPLAY_CONFIRMATION;
            }
            SetUiWindowText(&ui, work_order_description);
            ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
            break;
        }
        case BLACKSMITH_UPGRADE_DISPLAY_CONFIRMATION:
            if (ui_update_state == UI_WINDOW_READY) {
                HideUiWindowPortrait(&ui);
                SetUiWindowChoices(&ui, gText_BlacksmithUpgrade_ResultYes,
                    gText_BlacksmithUpgrade_ResultNo, nullptr, nullptr, nullptr, nullptr, nullptr);
                phase = BLACKSMITH_UPGRADE_WAIT_FOR_ANSWER;
            }
            break;
        case BLACKSMITH_UPGRADE_WAIT_FOR_ANSWER:
            if (ui_update_state == UI_WINDOW_READY) {
                switch (ui.GetChoiceResult()) {
                case CHOICE_OPTION_1:
                    if (confirm_downgrade) {
                        confirm_downgrade = false;
                        phase = BLACKSMITH_UPGRADE_DISPLAY_WORK_ORDER;
                    } else {
                        if (sprite->GetHighlightedSlot() == MENU_GRID_LEFT_HEADER)
                            held_tool->SubtractAmount(1);
                        else
                            rucksack->GetToolAt(GetItemIndex(sprite->GetHighlightedSlot(), 0))
                                .SubtractAmount(1);
                        if (used_base_tool)
                            tool_id = (tool_id >> Tool::KIND_SHIFT) * Tool::LEVEL_COUNT;
                        // Fetch the fade object before loading the step on the order path.
                        HardwareBlendObject * fade = blend.object;
                        i16 step = BLEND_STEP_NORMAL;
                        fade->blend.End(step, BLEND_MODE_LIGHTEN, 1);
                        GetHardwareCommandList(&state)->Append(blend.object);
                        phase = BLACKSMITH_UPGRADE_LEAVE_WITH_ORDER;
                    }
                    break;
                case CHOICE_OPTION_2:
                    SetUiWindowText(&ui, gText_BlacksmithUpgrade_CannotChangeMind);
                    ui.ShowPortrait(TALK_PORTRAIT_SAIBARA_NORMAL);
                    ore_sprite->Hide();
                    phase = BLACKSMITH_UPGRADE_CLOSE_MESSAGE;
                    break;
                }
            }
            break;
        case BLACKSMITH_UPGRADE_CLOSE_MESSAGE:
            if (ui_update_state == UI_WINDOW_READY) {
                HideUiWindowPortrait(&ui);
                UpdateDescription(cursor->selection);
                phase = BLACKSMITH_UPGRADE_SELECT_ITEMS;
            }
            break;
        case BLACKSMITH_UPGRADE_LEAVE_WITH_ORDER: {
            if (!blend.IsQueued()) {
                SceneTransitionOwner result(new BlacksmithShopTransition(continuation, save,
                    has_purchased, tool_id, ore_id, price, days));
                return result;
            }
            // Fall through while the blend is still queued.
        }
        case BLACKSMITH_UPGRADE_LEAVE_WITHOUT_ORDER:
            if (ui_update_state == UI_WINDOW_READY && !blend.IsQueued()) {
                finished = true;
                i16 step = BLEND_STEP_NORMAL;
                blend.End(step, BLEND_MODE_LIGHTEN, 1);
                GetHardwareCommandList(&state)->Append(blend.object);
            }
            break;
        }
    }
}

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
