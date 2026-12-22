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

struct SpecialMerchantShopTransition : SceneTransition {
    SpecialMerchantShopTransition(SceneTransitionOwner next, GameStateSaveImage * image);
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

inline SpecialMerchantShopTransition::SpecialMerchantShopTransition(SceneTransitionOwner next, GameStateSaveImage * image)
    : continuation(next), save(image) {}

#endif // SCENE_MENU_TRANSITIONS_HH
