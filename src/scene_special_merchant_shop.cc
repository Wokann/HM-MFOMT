#include "decimal_text.hh"
#include "constants/articles.h"
#include "constants/portraits.h"
#include "money_account.hh"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_special_merchant_shop.hh"
#include "item.hh"
#include "thumb_register_scope.h"
#include "font_decimal.hh"
#include "font_draw.hh"
#include <iterator>

enum SpecialMerchantShopPhase {
    SPECIAL_MERCHANT_BROWSE,
    SPECIAL_MERCHANT_BUY_ONE,
    SPECIAL_MERCHANT_WAIT_FOR_RECEIPT,
    SPECIAL_MERCHANT_WAIT_FOR_DIALOG,
    SPECIAL_MERCHANT_CHOOSE_QUANTITY,
    SPECIAL_MERCHANT_LEAVE,
};

SpecialMerchantShopSceneCore::SpecialMerchantShopSceneCore(GameStateSaveImage * image)
    : ShopScreenCore(image), phase(SPECIAL_MERCHANT_BROWSE), has_purchased(false), description()
{
}

SpecialMerchantShopSceneCore::~SpecialMerchantShopSceneCore()
{
}

static inline void AssignArticleIcon(IndexedResourceGroupResult & group, IndexedResourceGroupResult const & icon)
{
    // The 16-bit tile byte count has no high half. Advancing by zero keeps
    // the return slot ahead of the catalog cursor in agbcp's loop setup.
    IndexedResourceGroupResult * destination = &group;
    std::advance(destination, icon.tiles.byte_count >> 16);
    THUMB_REGISTER_SCOPE(3, *destination = icon);
}

void SpecialMerchantShopSceneCore::DrawCatalog()
{
    ShopScreenRow row;
    row.x = 16;
    i32 tile_row = 4;
    IndexedResourceArchive article_archive(&gCommonIndexedResourceArchive);
    ShopScreenSprite article_sprite(&article_archive);
    IndexedResourceGroupResult current_group;

    ClearScrollBuffer(scroll.Get());
    u32 * count_address = &rows.count;
    ShopScreenRow * const first = rows.Begin();
    // Keep the first row in ip while the end iterator is calculated.
    do {
        ShopScreenRow * const last = rows.End();
        ShopScreenRow * const finish = last;
        ShopScreenRow * current = first;
        // A zero offset keeps the count reload separate from the end iterator.
        count_address += static_cast<u16>(*count_address) >> 16;
        u32 const previous_count = *count_address;
        do {
            ShopScreenRow * const entry = current;
            if (entry == finish)
                break;
            entry->~ShopScreenRow();
        } while (++current != finish);
        *count_address = previous_count - (last - first);
    } while (0);

    u32 index = 0;
    if (index < catalog.count) {
        u32 const * catalog_count;
        do {
            u32 const & selection = catalog.entries[index];
            row.y = tile_row * 8;
            SpecialMerchantShopCatalogEntry entry;
            entry = gSpecialMerchantShopCatalog[selection];
            catalog_count = &catalog.count;

            if (entry.item_id != SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL) {
                Article article(entry.item_id);
                u16 const icon_id = article.GetIconId();
                ResolveIndexedResourceHandle(&article_sprite.handle, icon_id);

                AssignArticleIcon(current_group, article_sprite.handle.GetGroupData());
                row.tiles = current_group.tiles.GetData();
                row.palette = current_group.palettes.GetData();
                rows.PushBack(row);
            } else {
                // Retain the zero used by the record player sprite in a low register.
                THUMB_REGISTER_SCOPE(2, {
                    IndexedResourceArchive player_archive(&gSpecialMerchantRecordPlayerArchive);
                    ShopScreenSprite player_sprite(&player_archive);

                    current_group = player_sprite.handle.GetGroupData();
                    row.tiles = current_group.tiles.GetData();
                    row.palette = current_group.palettes.GetData();
                    rows.PushBack(row);
                });
            }

            u32 row_stride = 32;
            u16 * const price_tile = &scroll->rows[tile_row][25];
#if MENU_DIGIT_WIDTH == 2
            DrawDecimalTo2x2Tilemap(entry.price, price_tile, 0xA0, 0, row_stride);
#elif MENU_DIGIT_WIDTH == 1
            DrawDecimalTo1x2Tilemap(entry.price, price_tile, 0xA0, 0, row_stride);
#endif
            Fill2DGfxTilemapRect(&scroll->rows[tile_row][26], 32, 2, 2, 0, row_stride);
            tile_row += 2;
            // Keep the catalog cursor in a high register across both icon lookups.
            THUMB_REGISTER_SCOPE(3, ++index);
        } while (index < *catalog_count);
    }

    scroll_y = 0;
    cursor.y.value = 40;
    ResetScrollPosition(scroll.Get(), scroll_y);
    SetScrollBottomLimit(scroll.Get(), (tile_row + 8) * 8);
}

#include "shop_ui.hh"
void SpecialMerchantShopSceneCore::UpdateDescription(u32 selection)
{
    if (selection != SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL)
    {
        Article article(gSpecialMerchantShopCatalog[selection].item_id);
        SetShopDescriptionText(this, article.GetDesc());
    }
    else
    {
        SetShopDescriptionText(this, gText_SpecialMerchantShop_RecordPlayerDescription);
    }
}

#include "game_state.hh"
#include "hardware_blend_owner.hh"

void SpecialMerchantShopSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    InitializeShopScreenDisplay(this);
    for (u32 album = 0; album < SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL; ++album) {
        if (save->npcs.van.IsAlbumAvailable(album))
            catalog.PushBack(album);
    }
    if (save->farm.farm_house.GetRecordPlayer() == nullptr)
        catalog.PushBack(SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL);
    catalog.PushBack(SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 1);
    catalog.PushBack(SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 2);
    catalog.PushBack(SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 3);
    catalog.PushBack(SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 4);
    DrawCatalog();
    UpdateDescription(catalog[selected_row]);
    GetHardwareDisplayState(&state)->SetBlendControl(BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&state)));
    blend.Begin(0x889, 1, 1);
    GetHardwareCommandList(&state)->Append(blend.object);
    u32 exiting = 0;
    SpecialMerchantShopCatalogEntry entry;
    for (;;) {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        if (!blend.IsQueued()) {
            if (exiting)
                return;
            switch (phase) {
            case SPECIAL_MERCHANT_BROWSE:
                if (previous_selected_row != selected_row)
                    UpdateDescription(catalog[selected_row]);
                if (confirm_ready) {
                    u32 selection = catalog[selected_row];
                    entry = gSpecialMerchantShopCatalog[selection];
                    u32 const balance = save->money_account.GetBalance();
                    bool const insufficient = (entry.price > balance);
                    if (insufficient) {
                        SetShopMessageText(this, gText_SpecialMerchantShop_InsufficientGold);
                        dialog.ShowPortrait(TALK_PORTRAIT_VAN_AFRAID);
                        phase = SPECIAL_MERCHANT_WAIT_FOR_DIALOG;
                    } else {
                        switch (selection) {
                        case SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL:
                            phase = SPECIAL_MERCHANT_BUY_ONE;
                            break;
                        case SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 1:
                        case SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 2:
                        case SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 3:
                        case SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL + 4: {
                            u32 held_space = 0;
                            u32 shelf_space = 0;
                            u32 bag_space = save->farmer.rucksack.GetEmptyItemSlotCount();
                            if (save->farm.farm_house.GetShelf() != nullptr)
                                shelf_space = save->farm.farm_house.GetShelf()->GetAvailableSpaceFor(entry.item_id);
                            if (IsHeldItemEmpty(&save->farmer.held_item))
                                held_space = 1;
                            u32 available = bag_space + held_space + shelf_space;
                            if (available == 0) {
                                SetShopMessageText(this, gText_SpecialMerchantShop_InventoryFull);
                                dialog.ShowPortrait(TALK_PORTRAIT_VAN_AFRAID);
                                phase = SPECIAL_MERCHANT_WAIT_FOR_DIALOG;
                            } else {
                                u32 bag_amount = save->farmer.rucksack.GetAmountOfArticles(entry.item_id);
                                u32 held_amount = 0;
                                u32 shelf_amount = 0;
                                if (save->farm.farm_house.GetShelf() != nullptr)
                                    shelf_amount = save->farm.farm_house.GetShelf()->GetAmountOf(entry.item_id);
                                if (!IsHeldItemEmpty(&save->farmer.held_item)
                                    && save->farmer.held_item.GetKind() == HELD_ITEM_KIND_ARTICLE
                                    && save->farmer.held_item.GetArticle().GetId() == entry.item_id)
                                    held_amount = 1;
                                char amount[SHOP_QUANTITY_BUFFER_SIZE];
                                FormatMenuDecimal(bag_amount + held_amount + shelf_amount, amount, SHOP_QUANTITY_DIGITS);
                                Article article(entry.item_id);
                                description.Clear();
                                char const * const & name = article.GetName();
                                FixedStr<99> & text = (description += name);
                                text += gText_SpecialMerchantShop_BlankLinePair;
                                AppendShopOwnedQuantity(text, amount);
                                SetShopDescriptionText(this, description);
                                quantity_selector.Configure(entry.price, available, 5);
                                phase = SPECIAL_MERCHANT_CHOOSE_QUANTITY;
                            }
                            break;
                        }
                        default: {
                            u32 held_space = 0;
                            u32 shelf_space = 0;
                            u32 bag_space = save->farmer.rucksack.GetEmptyItemSlotCount();
                            if (save->farm.farm_house.GetShelf() != nullptr)
                                shelf_space = save->farm.farm_house.GetShelf()->GetAvailableSpaceFor(entry.item_id);
                            if (IsHeldItemEmpty(&save->farmer.held_item))
                                held_space = 1;
                            if (bag_space + held_space + shelf_space == 0) {
                                SetShopMessageText(this, gText_SpecialMerchantShop_InventoryFull);
                                dialog.ShowPortrait(TALK_PORTRAIT_VAN_AFRAID);
                                phase = SPECIAL_MERCHANT_WAIT_FOR_DIALOG;
                            } else {
                                phase = SPECIAL_MERCHANT_BUY_ONE;
                            }
                            break;
                        }
                        }
                    }
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    // Both original farewell paths use the same text.
                    if (has_purchased)
                        SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseComplete);
                    else
                        SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseComplete);
                    dialog.ShowPortrait(TALK_PORTRAIT_VAN_NORMAL);
                    phase = SPECIAL_MERCHANT_LEAVE;
                }
                previous_selected_row = selected_row;
                UpdateShopInputState(this, catalog.Size());
                break;
            case SPECIAL_MERCHANT_BUY_ONE: {
                ShopScreenList<u32, 40> & choices = catalog;
                entry = gSpecialMerchantShopCatalog[choices[selected_row]];
                SubtractMoneyFromAccount(&save->money_account, entry.price);
                DrawShopMoney(this);
                if (entry.item_id == SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL) {
                    save->farm.farm_house.AddRecordPlayer();
                    SetShopMessageText(this, gText_SpecialMerchantShop_RecordPlayerDelivery);
                    choices.Erase(&choices[selected_row]);
                    DrawCatalog();
                    selected_row = 0;
                    previous_selected_row = -1;
                } else if (IsHeldItemEmpty(&save->farmer.held_item)) {
                    SetHeldArticle(&save->farmer.held_item, Article(entry.item_id));
                    SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseCompleteShort);
                } else if (save->farmer.rucksack.GetEmptyItemSlotCount() != 0) {
                    if (save->farmer.rucksack.AddAmountOfArticle(entry.item_id, 1) == 0)
                        SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseCompleteShort);
                } else if (save->farm.farm_house.GetShelf() != nullptr) {
                    save->farm.farm_house.GetShelf()->AddAmountOf(entry.item_id, 1);
                    SetShopMessageText(this, gText_SpecialMerchantShop_ArticleDelivery);
                }
                dialog.ShowPortrait(TALK_PORTRAIT_VAN_HAPPY);
                phase = SPECIAL_MERCHANT_WAIT_FOR_RECEIPT;
                break;
            }
            case SPECIAL_MERCHANT_WAIT_FOR_RECEIPT:
                if (dialog_state == 3) {
                    SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseMorePrompt);
                    phase = SPECIAL_MERCHANT_WAIT_FOR_DIALOG;
                }
                break;
            case SPECIAL_MERCHANT_WAIT_FOR_DIALOG:
                if (dialog_state == 3) {
                    HideUiWindowPortrait(&dialog);
                    phase = SPECIAL_MERCHANT_BROWSE;
                    previous_selected_row = -1;
                }
                break;
            case SPECIAL_MERCHANT_CHOOSE_QUANTITY:
                if (GetHardwarePressedKeys(&state) & A_BUTTON) {
                    u32 quantity = quantity_selector.GetQuantity();
                    quantity_selector.Hide();
                    entry = gSpecialMerchantShopCatalog[catalog[selected_row]];
                    MoneyAccount * const account = &save->money_account;
                    SubtractMoneyFromAccount(account, entry.price * quantity);
                    DrawShopMoney(this);
                    if (IsHeldItemEmpty(&save->farmer.held_item)) {
                        --quantity;
                        SetHeldArticle(&save->farmer.held_item, Article(entry.item_id));
                    }
                    if (quantity != 0
                        && (quantity = save->farmer.rucksack.AddAmountOfArticle(entry.item_id, quantity)) != 0) {
                        save->farm.farm_house.GetShelf()->AddAmountOf(entry.item_id, quantity);
                        SetShopMessageText(this, gText_SpecialMerchantShop_ArticleDelivery);
                    } else
                        SetShopMessageText(this, gText_SpecialMerchantShop_PurchaseCompleteShort);
                    dialog.ShowPortrait(TALK_PORTRAIT_VAN_HAPPY);
                    phase = SPECIAL_MERCHANT_WAIT_FOR_RECEIPT;
                    has_purchased = true;
                } else if (static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON) {
                    quantity_selector.Hide();
                    phase = SPECIAL_MERCHANT_BROWSE;
                    previous_selected_row = -1;
                } else if (quantity_selector.IsActive())
                    quantity_selector.Update();
                break;
            case SPECIAL_MERCHANT_LEAVE:
                if (dialog_state == 3 && !blend.IsQueued()) {
                    exiting = 1;
                    blend.End(0x889, 1, 1);
                    GetHardwareCommandList(&state)->Append(blend.object);
                }
                break;
            }
        }
        UpdateShopScreenDisplay(this);
    }
}

SpecialMerchantShopScene::SpecialMerchantShopScene(SceneTransitionOwner next, GameStateSaveImage * image)
    : core(new SpecialMerchantShopSceneCore(image)), continuation(next)
{
}

SpecialMerchantShopScene::~SpecialMerchantShopScene()
{
}

SceneTransitionOwner SpecialMerchantShopScene::Run()
{
    core->Run();
    return continuation;
}

SpecialMerchantShopCatalogEntry const gSpecialMerchantShopCatalog[] = {
    { ITEM_ARTICLE_ALBUM_1                   , 500  },
    { ITEM_ARTICLE_ALBUM_2                   , 600  },
    { ITEM_ARTICLE_ALBUM_3                   , 700  },
    { ITEM_ARTICLE_ALBUM_4                   , 800  },
    { ITEM_ARTICLE_ALBUM_5                   , 900  },
    { ITEM_ARTICLE_ALBUM_6                   , 1000 },
    { ITEM_ARTICLE_ALBUM_7                   , 1100 },
    { ITEM_ARTICLE_ALBUM_8                   , 1200 },
    { ITEM_ARTICLE_ALBUM_9                   , 1300 },
    { ITEM_ARTICLE_ALBUM_10                  , 1400 },
    { SPECIAL_MERCHANT_RECORD_PLAYER_SENTINEL, 2000 },
    { ITEM_ARTICLE_COPPER                    , 150  },
    { ITEM_ARTICLE_SILVER                    , 200  },
    { ITEM_ARTICLE_GOLD                      , 250  },
    { ITEM_ARTICLE_MYSTRILE                  , 400  },
};

#include FOMT_TEXT_INCLUDE(scene_special_merchant_shop.cc)
