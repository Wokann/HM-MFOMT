#include "constants/articles.h"
#include "constants/calendar.h"
#include "constants/upgrades.h"
#include "farm_house.hh"

#include <stdlib.h>

u16 const gFarmHouseBedXPositions[3] = {
    143,
    263,
    327,
};

FarmHouse::FarmHouse()
    : upgrade_level(FARMHOUSE_UPGRADE_ORIGINAL),
      window_style(FARMHOUSE_WINDOW_STYLE_WITH_SHUTTERS),
      mailbox_style(FARMHOUSE_MAILBOX_STYLE_RED),
      doghouse_style(FARMHOUSE_DOGHOUSE_STYLE_RED),
      has_bathroom(false),
      has_fridge(false),
      has_shelf(false),
      has_record_player(false),
      has_large_bed(false),
      has_carpet(false),
      has_vase(false),
      vase_article_id(ITEM_ARTICLE_NONE),
      has_mirror(false),
      has_clock(false),
      has_stocking(false),
      stocking_article_id(ITEM_ARTICLE_NONE),
      fireplace_lighted(false),
      has_kitchen(false),
      has_kitchen_knife(false),
      has_kitchen_frying_pan(false),
      has_kitchen_pot(false),
      has_kitchen_mixer(false),
      has_kitchen_whisk(false),
      has_kitchen_rolling_pin(false),
      has_kitchen_oven(false),
      has_kitchen_seasoning_set(false)
{
}

u32 FarmHouse::GetUpgradeLevel() const
{
    return upgrade_level;
}

Fridge const * FarmHouse::GetFridge() const
{
    return !has_fridge ? nullptr : &fridge;
}

Shelf const * FarmHouse::GetShelf() const
{
    return !has_shelf ? nullptr : &shelf;
}

RecordPlayer const * FarmHouse::GetRecordPlayer() const
{
    return !has_record_player ? nullptr : &record_player;
}

u32 FarmHouse::GetWindowStyle() const
{
    return window_style;
}

u32 FarmHouse::GetMailboxStyle() const
{
    return mailbox_style;
}

u32 FarmHouse::GetDoghouseStyle() const
{
    return doghouse_style;
}

bool FarmHouse::HasBathroom() const
{
    return has_bathroom;
}

bool FarmHouse::HasLargeBed() const
{
    return has_large_bed;
}

bool FarmHouse::HasCarpet() const
{
    return has_carpet;
}

bool FarmHouse::HasVase() const
{
    return has_vase;
}

u32 FarmHouse::GetVaseArticleId() const
{
    return vase_article_id;
}

bool FarmHouse::HasMirror() const
{
    return has_mirror;
}

bool FarmHouse::HasClock() const
{
    return has_clock;
}

bool FarmHouse::HasStocking() const
{
    return has_stocking;
}

bool FarmHouse::IsFireplaceLighted() const
{
    return fireplace_lighted;
}

bool FarmHouse::HasKitchen() const
{
    return has_kitchen;
}

bool FarmHouse::HasKitchenKnife() const
{
    return has_kitchen_knife;
}

bool FarmHouse::HasKitchenFryingPan() const
{
    return has_kitchen_frying_pan;
}

bool FarmHouse::HasKitchenPot() const
{
    return has_kitchen_pot;
}

bool FarmHouse::HasKitchenMixer() const
{
    return has_kitchen_mixer;
}

bool FarmHouse::HasKitchenWhisk() const
{
    return has_kitchen_whisk;
}

bool FarmHouse::HasKitchenRollingPin() const
{
    return has_kitchen_rolling_pin;
}

bool FarmHouse::HasKitchenOven() const
{
    return has_kitchen_oven;
}

bool FarmHouse::HasKitchenSeasoningSet() const
{
    return has_kitchen_seasoning_set;
}

u32 FarmHouse::GetStockingArticleId() const
{
    return stocking_article_id;
}

void FarmHouse::UpgradeHouseLevel()
{
    if (upgrade_level < FARMHOUSE_UPGRADE_SECOND_EXTENSION)
        upgrade_level++;
}

Fridge * FarmHouse::GetFridge()
{
    return !has_fridge ? nullptr : &fridge;
}

Shelf * FarmHouse::GetShelf()
{
    return !has_shelf ? nullptr : &shelf;
}

RecordPlayer * FarmHouse::GetRecordPlayer()
{
    return !has_record_player ? nullptr : &record_player;
}

void FarmHouse::SetWindowStyle(u32 style_id)
{
    if (upgrade_level > FARMHOUSE_UPGRADE_FIRST_EXTENSION)
        window_style = style_id;
}

void FarmHouse::SetMailboxStyle(u32 style_id)
{
    if (upgrade_level > FARMHOUSE_UPGRADE_FIRST_EXTENSION)
        mailbox_style = style_id;
}

void FarmHouse::SetDoghouseStyle(u32 style_id)
{
    if (upgrade_level > FARMHOUSE_UPGRADE_FIRST_EXTENSION)
        doghouse_style = style_id;
}

void FarmHouse::AddBathroom()
{
    if (upgrade_level == FARMHOUSE_UPGRADE_SECOND_EXTENSION)
        has_bathroom = true;
}

void FarmHouse::AddFridge()
{
    if (upgrade_level != FARMHOUSE_UPGRADE_ORIGINAL)
        has_fridge = true;
}

void FarmHouse::AddShelf()
{
    if (upgrade_level != FARMHOUSE_UPGRADE_ORIGINAL)
        has_shelf = true;
}

void FarmHouse::AddRecordPlayer()
{
    has_record_player = true;
}

void FarmHouse::AddLargeBed()
{
    if (upgrade_level > FARMHOUSE_UPGRADE_FIRST_EXTENSION)
        has_large_bed = true;
}

void FarmHouse::AddCarpet()
{
    if (upgrade_level != FARMHOUSE_UPGRADE_ORIGINAL)
        has_carpet = true;
}

void FarmHouse::AddVase()
{
    has_vase = true;
}

void FarmHouse::SetVaseArticleId(u32 article_id)
{
    vase_article_id = article_id;

    switch (vase_article_id)
    {
        default:
            vase_article_lifespan = 0;
            break;

        case ITEM_ARTICLE_FLOWER_MOON_DROP:
            vase_article_lifespan = 7;
            break;

        case ITEM_ARTICLE_FLOWER_MAGIC_BLUE:
            vase_article_lifespan = 10;
            break;

        case ITEM_ARTICLE_FLOWER_PINK_CAT:
        case ITEM_ARTICLE_FLOWER_MAGIC_RED:
        case ITEM_ARTICLE_FLOWER_TOY:
            vase_article_lifespan = 5;
            break;
    }
}

void FarmHouse::AddMirror()
{
    has_mirror = true;
}

void FarmHouse::AddClock()
{
    has_clock = true;
}

void FarmHouse::AddStocking()
{
    has_stocking = true;
}

void FarmHouse::RemoveStocking()
{
    has_stocking = false;
}

void FarmHouse::LightFireplace()
{
    if (upgrade_level > FARMHOUSE_UPGRADE_FIRST_EXTENSION && !fireplace_lighted)
        fireplace_lighted = true;
}

void FarmHouse::AddKitchen()
{
    if (upgrade_level != FARMHOUSE_UPGRADE_ORIGINAL && GetFridge() != nullptr)
        has_kitchen = true;
}

void FarmHouse::AddKitchenKnife()
{
    if (has_kitchen)
        has_kitchen_knife = true;
}

void FarmHouse::AddKitchenFryingPan()
{
    if (has_kitchen)
        has_kitchen_frying_pan = true;
}

void FarmHouse::AddKitchenPot()
{
    if (has_kitchen)
        has_kitchen_pot = true;
}

void FarmHouse::AddKitchenMixer()
{
    if (has_kitchen)
        has_kitchen_mixer = true;
}

void FarmHouse::AddKitchenWhisk()
{
    if (has_kitchen)
        has_kitchen_whisk = true;
}

void FarmHouse::AddKitchenRollingPin()
{
    if (has_kitchen)
        has_kitchen_rolling_pin = true;
}

void FarmHouse::AddKitchenOven()
{
    if (has_kitchen)
        has_kitchen_oven = true;
}

void FarmHouse::AddKitchenSeasoningSet()
{
    if (has_kitchen)
        has_kitchen_seasoning_set = true;
}

void FarmHouse::SetStockingArticleId(u32 article_id)
{
    stocking_article_id = article_id;
}

void FarmHouse::DayUpdate(Season season)
{
    fireplace_lighted = false;

    if (!has_vase || (u8)vase_article_id == ITEM_ARTICLE_NONE)
        return;

    if (vase_article_lifespan)
        vase_article_lifespan--;

    switch (vase_article_id)
    {
        case ITEM_ARTICLE_FLOWER_MOON_DROP:
        case ITEM_ARTICLE_FLOWER_TOY:
            if (season != SEASON_SPRING)
                vase_article_id = ITEM_ARTICLE_NONE;

            break;

        case ITEM_ARTICLE_FLOWER_PINK_CAT:
            if (season != SEASON_SUMMER)
                vase_article_id = ITEM_ARTICLE_NONE;

            break;

        case ITEM_ARTICLE_FLOWER_MAGIC_BLUE:
        case ITEM_ARTICLE_FLOWER_MAGIC_RED:
            if (season != SEASON_FALL)
                vase_article_id = ITEM_ARTICLE_NONE;

            break;
    }

    if (vase_article_lifespan == 0 && (rand() & 0xFF) <= 100)
        vase_article_id = ITEM_ARTICLE_NONE;
}
