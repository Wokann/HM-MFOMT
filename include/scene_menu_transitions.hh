#ifndef SCENE_MENU_TRANSITIONS_HH
#define SCENE_MENU_TRANSITIONS_HH

#include "scene.hh"
#include "constants/articles.h"
#include "constants/tools.h"

#pragma interface "scene_menu_transitions.hh"

struct GameStateSaveImage;

struct SupermarketTransition : SceneTransition {
    SupermarketTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct SupermarketPurchaseTransition : SceneTransition {
    SupermarketPurchaseTransition(SceneTransitionOwner next, GameStateSaveImage * image,
        i32 item);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 item_id;
};

struct BlacksmithShopTransition : SceneTransition {
    // The initial visit has no selected tool, ore or pending commission.
    BlacksmithShopTransition(SceneTransitionOwner next, GameStateSaveImage * image, u8 purchased = 0);
    BlacksmithShopTransition(SceneTransitionOwner next, GameStateSaveImage * image,
        u8 purchased, u32 tool, u32 ore, u32 price, u32 days);

    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    u32 tool_id;
    u32 ore_id;
    u32 order_price;
    u32 work_days;
    u8 has_purchased;
};

struct ClinicShopTransition : SceneTransition {
    ClinicShopTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct CarpenterShopTransition : SceneTransition {
    CarpenterShopTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct WonShopTransition : SceneTransition {
    WonShopTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct BeachCafeShopTransition : SceneTransition {
    BeachCafeShopTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct InnShopTransition : SceneTransition {
    InnShopTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct WineryShopTransition : SceneTransition {
    WineryShopTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct PoultryFarmShopTransition : SceneTransition {
    PoultryFarmShopTransition(SceneTransitionOwner next, GameStateSaveImage * image, u32 input);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    u32 unk_0C;
};

struct YodelRanchShopTransition : SceneTransition {
    YodelRanchShopTransition(SceneTransitionOwner next, GameStateSaveImage * image, u32 input);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    u32 unk_0C;
};

struct GiftWrappingTransition : SceneTransition {
    GiftWrappingTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct StaffCreditsTransition : SceneTransition {
    StaffCreditsTransition(SceneTransitionOwner next);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
};

struct SpecialMerchantShopTransition : SceneTransition {
    SpecialMerchantShopTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct ReferencePageTransition : SceneTransition {
    ReferencePageTransition(SceneTransitionOwner next, GameStateSaveImage * image, i32 page);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 page_id;
};

struct CookingTransition : SceneTransition {
    CookingTransition(SceneTransitionOwner next, GameStateSaveImage * image, u8 show_recipes);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    u8 recipe_list;
};

struct HorseRaceTransition : SceneTransition {
    HorseRaceTransition(SceneTransitionOwner next, GameStateSaveImage * image, bool compete);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    bool player_competes;
};

struct HorseRaceMedalExchangeTransition : SceneTransition {
    HorseRaceMedalExchangeTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct FrisbeeTransition : SceneTransition {
    FrisbeeTransition(SceneTransitionOwner next, GameStateSaveImage * image, bool contest);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    bool contest_mode;
};

struct FrisbeeScoreboardTransition : SceneTransition {
    FrisbeeScoreboardTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct RucksackMenuTransition : SceneTransition {
    RucksackMenuTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct ToolChestTransition : SceneTransition {
    ToolChestTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct ShelfTransition : SceneTransition {
    ShelfTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct RefrigeratorTransition : SceneTransition {
    RefrigeratorTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct CalendarTransition : SceneTransition {
    CalendarTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct ChickenFestivalContestTransition : SceneTransition {
    ChickenFestivalContestTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

struct HarvestSpriteAnimalCareTransition : SceneTransition {
    HarvestSpriteAnimalCareTransition(SceneTransitionOwner next, GameStateSaveImage * image, i32 id);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 sprite_id;
};

struct HarvestSpriteHarvestingTransition : SceneTransition {
    HarvestSpriteHarvestingTransition(SceneTransitionOwner next, GameStateSaveImage * image, i32 id);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 sprite_id;
};

struct HarvestSpriteWateringTransition : SceneTransition {
    HarvestSpriteWateringTransition(SceneTransitionOwner next, GameStateSaveImage * image, i32 id);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 sprite_id;
};

struct SavedNameEntryTransition : SceneTransition {
    SavedNameEntryTransition(SceneTransitionOwner next, GameStateSaveImage * image,
        i32 input_kind, u8 index);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 kind;
    u8 target_index;
};

struct FestivalAnimalSelectionTransition : SceneTransition {
    FestivalAnimalSelectionTransition(SceneTransitionOwner next, GameStateSaveImage * image,
        i32 input_kind);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    i32 kind;
};

struct IntroStoryTransition : SceneTransition
{
    IntroStoryTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * saved;
};

struct GameCubeLinkTransition : SceneTransition {
    GameCubeLinkTransition(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual SceneOwner CreateScene();

    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
};

#pragma interface "game_scene.hh"

inline SupermarketTransition::SupermarketTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline SupermarketPurchaseTransition::SupermarketPurchaseTransition(SceneTransitionOwner next, GameStateSaveImage * image,
        i32 item)
    : continuation(next), save(image), item_id(item) {}

inline BlacksmithShopTransition::BlacksmithShopTransition(SceneTransitionOwner next, GameStateSaveImage * image,
    u8 purchased)
    : continuation(next), save(image), tool_id(ITEM_TOOL_NONE), ore_id(ITEM_ARTICLE_NONE),
      order_price(0), work_days(0), has_purchased(purchased) {}

inline BlacksmithShopTransition::BlacksmithShopTransition(SceneTransitionOwner next, GameStateSaveImage * image,
    u8 purchased, u32 tool, u32 ore, u32 price, u32 days)
    : continuation(next), save(image), tool_id(tool), ore_id(ore),
      order_price(price), work_days(days), has_purchased(purchased) {}

inline ClinicShopTransition::ClinicShopTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline CarpenterShopTransition::CarpenterShopTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline WonShopTransition::WonShopTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline BeachCafeShopTransition::BeachCafeShopTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline InnShopTransition::InnShopTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline WineryShopTransition::WineryShopTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline PoultryFarmShopTransition::PoultryFarmShopTransition(SceneTransitionOwner next, GameStateSaveImage * image, u32 input)
    : continuation(next), save(image), unk_0C(input) {}

inline YodelRanchShopTransition::YodelRanchShopTransition(SceneTransitionOwner next, GameStateSaveImage * image, u32 input)
    : continuation(next), save(image), unk_0C(input) {}

inline GiftWrappingTransition::GiftWrappingTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline StaffCreditsTransition::StaffCreditsTransition(SceneTransitionOwner next)
    : continuation(next) {}

inline SpecialMerchantShopTransition::SpecialMerchantShopTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline ReferencePageTransition::ReferencePageTransition(SceneTransitionOwner next, GameStateSaveImage * image, i32 page)
    : continuation(next), save(image), page_id(page) {}

inline CookingTransition::CookingTransition(SceneTransitionOwner next, GameStateSaveImage * image, u8 show_recipes)
    : continuation(next), save(image), recipe_list(show_recipes) {}

inline HorseRaceTransition::HorseRaceTransition(SceneTransitionOwner next, GameStateSaveImage * image, bool compete)
    : continuation(next), save(image), player_competes(compete) {}

inline HorseRaceMedalExchangeTransition::HorseRaceMedalExchangeTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline FrisbeeTransition::FrisbeeTransition(SceneTransitionOwner next, GameStateSaveImage * image, bool contest)
    : continuation(next), save(image), contest_mode(contest) {}

inline FrisbeeScoreboardTransition::FrisbeeScoreboardTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline RucksackMenuTransition::RucksackMenuTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline ToolChestTransition::ToolChestTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline ShelfTransition::ShelfTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline RefrigeratorTransition::RefrigeratorTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline CalendarTransition::CalendarTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline ChickenFestivalContestTransition::ChickenFestivalContestTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

inline HarvestSpriteAnimalCareTransition::HarvestSpriteAnimalCareTransition(
    SceneTransitionOwner next, GameStateSaveImage * image, i32 id)
    : continuation(next), save(image), sprite_id(id) {}

inline HarvestSpriteHarvestingTransition::HarvestSpriteHarvestingTransition(
    SceneTransitionOwner next, GameStateSaveImage * image, i32 id)
    : continuation(next), save(image), sprite_id(id) {}

inline HarvestSpriteWateringTransition::HarvestSpriteWateringTransition(
    SceneTransitionOwner next, GameStateSaveImage * image, i32 id)
    : continuation(next), save(image), sprite_id(id) {}

inline SavedNameEntryTransition::SavedNameEntryTransition(SceneTransitionOwner next, GameStateSaveImage * image,
        i32 input_kind, u8 index)
    : continuation(next), save(image), kind(input_kind), target_index(index) {}

inline FestivalAnimalSelectionTransition::FestivalAnimalSelectionTransition(SceneTransitionOwner next, GameStateSaveImage * image,
        i32 input_kind)
    : continuation(next), save(image), kind(input_kind) {}

inline IntroStoryTransition::IntroStoryTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), saved(image) {}

inline GameCubeLinkTransition::GameCubeLinkTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

#endif // SCENE_MENU_TRANSITIONS_HH
