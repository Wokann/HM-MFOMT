#ifndef SCENE_BLACKSMITH_SHOP_HH
#define SCENE_BLACKSMITH_SHOP_HH

#include "scene.hh"
#include "smart_ptr.hh"
#include "shop_common.hh"
#include "ui_text_rows.hh"

struct GameStateSaveImage;

enum BlacksmithShopPhase {
    BLACKSMITH_BROWSE,
    BLACKSMITH_BUY_TOOL,
    BLACKSMITH_PROMPT_MORE_RESET_PORTRAIT,
    BLACKSMITH_PROMPT_MORE_KEEP_PORTRAIT,
    BLACKSMITH_RETURN_TO_CATALOG,
    BLACKSMITH_OFFER_CRAFT_ORDER,
    BLACKSMITH_READ_CRAFT_CHOICE,
    BLACKSMITH_UNUSED_PHASE,
    BLACKSMITH_CHECK_UPGRADE_ITEMS,
    BLACKSMITH_PLACE_UPGRADE_ORDER,
    BLACKSMITH_FINISH_ORDER,
    BLACKSMITH_CLOSE_SHOP,
    BLACKSMITH_OPEN_UPGRADE_MENU,
};

enum {
    BLACKSMITH_MAKER_WORK_DAYS = 5,
    BLACKSMITH_ACCESSORY_WORK_DAYS = 1,
};

enum BlacksmithCatalogSlot {
    BLACKSMITH_SLOT_TOOL_UPGRADE = 0,
    BLACKSMITH_SLOT_BRUSH = 1,
    BLACKSMITH_SLOT_MILKER = 2,
    BLACKSMITH_SLOT_CLIPPERS = 3,
    BLACKSMITH_SLOT_MAYONNAISE_MAKER = 4,
    BLACKSMITH_SLOT_CHEESE_MAKER = 5,
    BLACKSMITH_SLOT_YARN_MAKER = 6,
    BLACKSMITH_SLOT_NECKLACE = 7,
    BLACKSMITH_SLOT_EARRINGS = 8,
    BLACKSMITH_SLOT_BRACELET = 9,
    BLACKSMITH_SLOT_BROOCH = 10,
    BLACKSMITH_SLOT_COUNT = 11,
};

enum BlacksmithUpgradeTier {
    BLACKSMITH_TIER_COPPER,
    BLACKSMITH_TIER_SILVER,
    BLACKSMITH_TIER_GOLD,
    BLACKSMITH_TIER_MYSTRILE,
    BLACKSMITH_TIER_MYTHIC,
    BLACKSMITH_TIER_COUNT,
};

enum BlacksmithEntryKind {
    BLACKSMITH_ENTRY_UPGRADE = 0,
    BLACKSMITH_ENTRY_TOOL = 1,
    BLACKSMITH_ENTRY_ARTICLE = 2,
    BLACKSMITH_ENTRY_MAKER = 3,
};

#pragma interface "scene_blacksmith_shop.hh"

typedef UiTextTileBuffer<24> BlacksmithShopLabelTiles;

struct BlacksmithShopSceneCore;

struct BlacksmithShopScene : AScene {
    BlacksmithShopScene(SceneTransitionOwner next, GameStateSaveImage * image,
        u8 input, u32 tool_id, u32 ore_id, u32 order_price, u32 work_days);
    virtual ~BlacksmithShopScene();
    virtual SceneTransitionOwner Run();
    SmartPtr<BlacksmithShopSceneCore> core;
    SceneTransitionOwner continuation;
    u32 tool_id;
    u32 ore_id;
    u32 order_price;
    u32 work_days;
    GameStateSaveImage * save;
};

// This transition preserves the shop purchase flag while selecting a tool and ore.
struct BlacksmithShopResultTransition : SceneTransition {
    inline BlacksmithShopResultTransition(SceneTransitionOwner next, GameStateSaveImage * image, u8 has_purchased);
    virtual SceneOwner CreateScene();
    SceneTransitionOwner continuation;
    GameStateSaveImage * save;
    u8 has_purchased;
};

struct BlacksmithShopSceneCore : ShopScreenCore {
    BlacksmithShopSceneCore(GameStateSaveImage * image, u8 input,
        u32 tool_id, u32 ore_id, u32 order_price, u32 work_days);
    virtual ~BlacksmithShopSceneCore();
    void AppendResourceRow(u32 resource_id, i32 x, i32 y, void const * archive);
    void DrawToolIcon(u32 tool_id, u32 tile_x, u32 tile_y);
    void DrawCatalog();
    void PrepareCraftOrder(u32 ore_id, u32 price);
    void UpdateDescription(u32 selection);
    bool IsToolUnowned(u32 tool_id) const;
    u32 Run();

    i32 phase;
    bool has_purchased;
    BlacksmithShopLabelTiles label_tiles[BLACKSMITH_SLOT_COUNT];
    u32 tool_id;
    u32 ore_id;
    u32 order_price;
    u32 work_days;
};

extern char const gText_Blacksmith_ToolUpgradeMenuLabel[];
extern char const gText_Blacksmith_ToolUpgradeTitle[];
extern char const gText_Blacksmith_Empty[];
extern char const gText_Blacksmith_MakeMayonnaiseMaker[];
extern char const gText_Blacksmith_CostAdamantite[];
extern char const gText_Blacksmith_MakeCheeseMaker[];
extern char const gText_Blacksmith_MakeYarnMaker[];
extern char const gText_Blacksmith_MakeNecklace[];
extern char const gText_Blacksmith_CostOrichalc[];
extern char const gText_Blacksmith_MakeEarrings[];
extern char const gText_Blacksmith_MakeBracelet[];
extern char const gText_Blacksmith_MakeBroach[];

// Tools and articles use item IDs. Makers use their catalog slots.
struct BlacksmithCatalogEntry
{
    u32 selection_id;
    char const * menu_text;
    u32 price;
    i32 entry_kind;
    char const * detail_text;
};

extern char const gText_Blacksmith_InsufficientGoldAdamantite[];
extern char const gText_Blacksmith_InsufficientGoldOrichalc[];
extern char const gText_Blacksmith_MakerFiveDays[];
extern char const gText_Blacksmith_MakerOneDay[];
extern char const gText_Blacksmith_InsufficientOreAdamantite[];
extern char const gText_Blacksmith_InsufficientOreOrichalc[];
extern char const gText_Blacksmith_SelectToolAndOre[];
extern char const gText_Blacksmith_InsufficientGold[];
extern char const gText_Blacksmith_EquipmentFull[];
extern char const gText_Blacksmith_NeedAnythingElse[];
extern char const gText_Blacksmith_NothingElse[];
extern char const gText_Blacksmith_PurchaseComplete[];
extern char const gText_Blacksmith_Delivery[];
extern char const gText_Blacksmith_PurchaseMore[];
extern char const gText_Blacksmith_MakeIt[];
extern char const gText_Blacksmith_DontMakeIt[];
extern char const gText_Blacksmith_StartWork[];
extern char const gText_Blacksmith_CannotChangeMind[];
extern char const gText_Blacksmith_NoToolToUpgrade[];
extern char const gText_Blacksmith_NoOreToUpgrade[];

extern BlacksmithCatalogEntry const gBlacksmithCatalog[];

#endif // SCENE_BLACKSMITH_SHOP_HH
