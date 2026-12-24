#ifndef SCENE_COOKING_HH
#define SCENE_COOKING_HH

#include "config.h"
#include "scene.hh"
#include "smart_ptr.hh"

#include "game_menu.hh"
#include "cooking_recipe_inventory.hh"
#include "furniture.hh"
#include "rucksack_item.hh"
#include "obj_palette_pool.hh"
#include "obj_tile_pool.hh"
#include "ui_state.hh"
#include "ui_text_rows.hh"

struct CookingSceneCore;

#pragma interface "scene_cooking.hh"
struct CookingScene : AScene {
    CookingScene(SceneTransitionOwner next, GameStateSaveImage * image, u8 show_recipes);
    virtual ~CookingScene();
    virtual SceneTransitionOwner Run();

    SmartPtr<CookingSceneCore> core;
    SceneTransitionOwner continuation;
};

// Supplies the cooking result's item name and recovery descriptions to the
// dialogue renderer. The item code is food index + 1 or article index + COOKING_ARTICLE_BASE.
struct CookingTextVariables : ScriptTextVariableStore {
    enum Code {
        STAMINA_DESCRIPTION = 0xF0,
        FATIGUE_DESCRIPTION = 0xF1,
        ITEM_NAME = 0xFF,
    };

    inline CookingTextVariables();
    virtual ~CookingTextVariables() {}
    virtual inline UiTextSubstitution Lookup(u32 code);

    u16 item_code;
    u8 stamina_description;
    u8 fatigue_description;
};

// Page and list controls store the flags after advancing their resource handle.
struct CookingSpriteState {
    inline CookingSpriteState(IndexedResourceProvider * provider, u32 index);
    IndexedResourceHandle resource;
    IndexedResourceSpriteParameters parameters;
    IndexedResourceUpdateResult update_result;
    u8 sprite_initial_byte;
};

// Recipe navigation mutates a stored index and borrows its updated value.
template<typename Value>
struct PACKED CookingRecipeListIndex {
    operator Value const &() const { return value; }
    Value const & operator++() { return ++value; }
    Value const & operator--() { return --value; }
    CookingRecipeListIndex & operator=(Value input)
    {
        value = input;
        return *this;
    }
    Value value;
};

typedef UiTextTileBuffer<10> CookingSeasoningNameRow;
typedef UiTextTileBuffer<MENU_TEXT_TILE_WIDTH> CookingSeasoningSprite;

enum {
    COOKING_RECIPES_PER_PAGE = 8,
    COOKING_RECIPE_LABEL_FIRST_TILE = 256,
    COOKING_PAGE_SEPARATOR_GLYPH = 0x0D,
    COOKING_SEASONING_SLOT = COOKING_SEASONING_FIRST_BIT,
    COOKING_UTENSIL_ICON_COUNT = COOKING_SEASONING_SLOT + 1,
    COOKING_FIRST_SEASONING_LABEL = 1 + COOKING_SEASONING_FIRST_BIT,
    COOKING_SEASONING_SPRITES_PER_ROW = CookingSeasoningNameRow::TileCount / CookingSeasoningSprite::TileCount,
    COOKING_INGREDIENT_SLOT_TILE = 0x101C,
    COOKING_INGREDIENT_BACKGROUND_TILE = 3,
    COOKING_RUCKSACK_PAGE = 0,
    COOKING_STORAGE_PAGE_SIZE = MENU_GRID_CELLS_PER_PANEL,
    COOKING_FRIDGE_PAGES = Fridge::CAPACITY / COOKING_STORAGE_PAGE_SIZE,
    COOKING_STORAGE_PAGES = 1 + COOKING_FRIDGE_PAGES,
    COOKING_STORAGE_SLOTS = COOKING_STORAGE_PAGES * COOKING_STORAGE_PAGE_SIZE,
};

// The cursor scans both panels from bit 7 (left) to bit 0 (right).
enum {
    COOKING_CURSOR_COLUMNS = MENU_GRID_COLUMNS * 2,
    COOKING_CURSOR_ROWS = 3,
    COOKING_CURSOR_HELD_ITEM = 0x08,
    COOKING_CURSOR_LEFT_ONLY = 0xF0,
    COOKING_CURSOR_SMALL_BAG = 0xFC,
    COOKING_CURSOR_BOTH_PANELS = 0xFF,
};

enum CookingScenePhase {
    COOKING_SCENE_START,
    COOKING_SCENE_RECIPE_LIST,
    COOKING_SCENE_STORED_RECIPE,
    COOKING_SCENE_UTENSILS,
    COOKING_SCENE_INGREDIENTS,
    COOKING_SCENE_COOK,
    COOKING_SCENE_COMPARE_PREPARED,
    COOKING_SCENE_COMPARE_STORED,
};

enum CookingBookPhase {
    COOKING_BOOK_FADE_IN,
    COOKING_BOOK_SELECT,
    COOKING_BOOK_REDRAW_PAGE,
    COOKING_BOOK_FADE_OUT,
    COOKING_BOOK_WAIT_FOR_EXIT,
};

enum CookingStoredRecipePhase {
    COOKING_STORED_FADE_IN,
    COOKING_STORED_CHOOSE_COMPLETE,
    COOKING_STORED_FADE_OUT_FOR_COOKING,
    COOKING_STORED_WAIT_FOR_FADE_OUT,
    COOKING_STORED_COOK,
    COOKING_STORED_WAIT_FOR_REVEAL,
    COOKING_STORED_SHOW_RESULT,
    COOKING_STORED_CHOOSE_INCOMPLETE,
    COOKING_STORED_PREPARE_AVAILABLE,
    COOKING_STORED_LEAVE,
    COOKING_STORED_WAIT_FOR_EXIT,
};

enum CookingUtensilPhase {
    COOKING_UTENSIL_FADE_IN,
    COOKING_UTENSIL_SELECT,
    COOKING_UTENSIL_SELECT_SEASONING,
    COOKING_UTENSIL_SHOW_CONFIRMATION,
    COOKING_UTENSIL_WAIT_FOR_CONFIRMATION,
    COOKING_UTENSIL_FADE_OUT,
    COOKING_UTENSIL_WAIT_FOR_EXIT,
};

enum CookingIngredientPhase {
    COOKING_INGREDIENT_FADE_IN,
    COOKING_INGREDIENT_SELECT,
    COOKING_INGREDIENT_WAIT_FOR_PROMPT,
    COOKING_INGREDIENT_FADE_OUT,
    COOKING_INGREDIENT_WAIT_FOR_EXIT,
};

enum CookingPreviewPhase {
    COOKING_PREVIEW_FADE_IN,
    COOKING_PREVIEW_CHOOSE,
    COOKING_PREVIEW_FADE_OUT,
    COOKING_PREVIEW_WAIT_FOR_FADE_OUT,
    COOKING_PREVIEW_COOK,
    COOKING_PREVIEW_REVEAL_RESULT,
    COOKING_PREVIEW_WAIT_FOR_DIALOGUE,
    COOKING_PREVIEW_HIDE_RESULT,
    COOKING_PREVIEW_WAIT_FOR_EXIT,
};

enum CookingComparisonPhase {
    COOKING_COMPARE_FADE_IN,
    COOKING_COMPARE_CHOOSE,
    COOKING_COMPARE_FADE_OUT,
    COOKING_COMPARE_WAIT_FOR_EXIT,
};

enum CookingResult {
    COOKING_RESULT_FAILURE,
    COOKING_RESULT_NEW_RECIPE,
    COOKING_RESULT_SAME_RECIPE,
    COOKING_RESULT_DIFFERENT_RECIPE,
};

enum CookingDialogue {
    COOKING_DIALOGUE_FOLLOW_RECIPE,
    COOKING_DIALOGUE_MISSING_INGREDIENTS,
    COOKING_DIALOGUE_CONFIRM_INGREDIENTS,
    COOKING_DIALOGUE_FAILURE,
    COOKING_DIALOGUE_NEW_RECIPE,
    COOKING_DIALOGUE_SUCCESS,
    COOKING_DIALOGUE_SUCCESS_BEFORE_COMPARISON,
    COOKING_DIALOGUE_COMPARISON,
    COOKING_DIALOGUE_PREPARED_RECIPE,
    COOKING_DIALOGUE_STORED_RECIPE,
    COOKING_DIALOGUE_INGREDIENTS_REQUIRED,
};

enum CookingDialoguePhase {
    COOKING_DIALOGUE_OPENING = 0,
    COOKING_DIALOGUE_CLOSED = 2,
    COOKING_DIALOGUE_SHOW = 3,
    COOKING_DIALOGUE_WAIT_FOR_CHOICE = 4,
    COOKING_DIALOGUE_WAIT_FOR_CLOSE = 5,
};

enum {
    COOKING_DURATION_FRAMES = 120,
};

enum CookingRecipeChoice {
    COOKING_CHOICE_FOLLOW,
    COOKING_CHOICE_IMPROVISE,
    COOKING_CHOICE_ANOTHER_RECIPE,
};

enum CookingMissingIngredientChoice {
    COOKING_MISSING_IMPROVISE,
    COOKING_MISSING_ANOTHER_RECIPE,
};

enum CookingComparisonChoice {
    COOKING_CHOICE_REPLACE,
    COOKING_CHOICE_KEEP,
    COOKING_CHOICE_SWITCH_RECIPE,
};

enum CookingPreviewResult {
    COOKING_CHOICE_COOK,
    COOKING_CHOICE_RESTART_INGREDIENTS,
    COOKING_CHOICE_RESTART_UTENSILS,
    COOKING_PREVIEW_FINISHED,
    COOKING_PREVIEW_COMPARE,
};

struct CookingSceneCore : GameSceneMenuCorePrefix {
    CookingSceneCore(GameStateSaveImage * image, u8 show_recipes);
    // The implicit virtual destructor releases the actual owned members.
    SceneTransitionOwner Run();

    GameStateSaveImage * image;
    HardwareMusicPlayerSlot music_player_0;
    HardwareMusicPlayerSlot music_player_2;
    IndexedResourceArchive navigation_arrow_archive;
    IndexedResourceArchive hand_cursor_archive;
    IndexedResourceArchive selection_highlight_archive;
    IndexedResourceArchive seasoning_mark_archive;
    CookingSpriteState previous_page;
    CookingSpriteState next_page;
    CookingSpriteState scroll_up;
    CookingSpriteState scroll_down;
    CookingSpriteState hand_cursor;
    CookingSpriteState selection_marks;
    CookingSpriteState seasoning_marks;
    ObjTileCollectionEntry page_arrow_tiles;
    ObjPaletteCollectionEntry page_arrow_palette;
    ObjTileCollectionEntry hand_cursor_tiles;
    ObjPaletteCollectionEntry hand_cursor_palette;
    ObjTileCollectionEntry label_tiles;
    ObjPaletteCollectionEntry label_palette;
    ObjTileCollectionEntry page_glyph_tiles;
    ObjTileCollectionEntry selection_highlight_tiles;
    ObjPaletteCollectionEntry selection_highlight_palette;
    ObjTileCollectionEntry seasoning_mark_tiles;
    u16 owned_utensils;
    CookingRecipeRecord stored_recipe;
    CookingRecipeRecord prepared_recipe;
    u8 available_ingredients_mask;
    u8 has_missing_ingredients;
    u8 show_recipes;
    i16 cursor_x;
    i16 cursor_y;
    CookingRecipeListIndex<u8> selected_recipe_row;
    u8 last_recipe_row;
    CookingRecipeListIndex<u8> recipe_page;
    u8 last_recipe_page;
    u8 recipe_count;
    u8 page_glyphs[5];
    UiTextTileBuffer<20> recipe_labels[COOKING_RECIPES_PER_PAGE];
    // Zero selects the rucksack; 1..8 select refrigerator pages.
    u8 ingredient_page;
    // Runtime RAM between two verified fields. No use has yet established
    // the internal types; this is not ROM padding or freely reusable space.
    u8 ingredient_unknown_after_page[15];
    u32 rucksack_capacity;
    u8 selectable_columns_by_row[COOKING_CURSOR_ROWS];
    // One bit per slot: rucksack page 0 and refrigerator pages 1..8.
    u8 ingredient_slot_masks[COOKING_STORAGE_PAGES];
    RucksackItem ingredients[COOKING_INGREDIENT_SLOTS];
    u16 tilemap[32][32];
    i16 phase;
    i8 dialogue_phase;
    u8 dialogue_choice;
    u16 dialogue_id;
    CookingTextVariables text_variables;
};

EXTERN_C

// The recipe screen indexes all eight utensil flags.
extern char const gText_Cooking_Recipe_PageBreak[];
extern u16 const gCookingRecipeUtensilIconIds[COOKING_UTENSIL_ICON_COUNT];

EXTERN_C_END

// The native formatter indexes these fixed 29-byte recovery descriptions.
extern char const gText_StaminaRecoveryStatus[9][29];
extern char const gText_FatigueRecoveryStatus[18][29];

extern char const gText_Cooking_SeasoningSet[];
extern char const gText_Cooking_CompleteUtensilSelection[];
extern char const gText_Cooking_WrappedGiftDescription[];
#if defined(LANGUAGE_US) && !defined(I18N)
extern char const gText_Cooking_WrappedGiftPrefix[];
#endif
extern char const gText_Cooking_FollowRecipe[];
extern char const gText_Cooking_ImproviseRecipe[];
extern char const gText_Cooking_MakeAnotherRecipe[];
extern char const gText_Cooking_NotEnoughIngredients[];
extern char const gText_Cooking_UseTheseIngredients[];
extern char const gText_Cooking_RestartIngredients[];
extern char const gText_Cooking_RestartUtensils[];
extern char const gText_Cooking_Recipe_MakeThis[];
extern char const gText_Cooking_Recipe_LeaveAsIs[];
extern char const gText_Cooking_Recipe_ViewCurrent[];
extern char const gText_Cooking_Recipe_ListTitle[];
extern char const gText_Cooking_Recipe_Utensils[];
extern char const gText_Cooking_Recipe_Ingredients[];
extern char const gText_Cooking_Recipe_IngredientsRequired[];
extern char const gText_Cooking_Recipe_Empty[];
#if defined(I18N) || defined(LANGUAGE_JP)
extern char const gText_Cooking_Recipe_Rewrite[];
extern char const gText_Cooking_Recipe_LeaveAsIs_2[];
extern char const gText_Cooking_Recipe_ViewNew[];
extern char const gText_Cooking_Recipe_UseIngredients[];
#endif
#ifdef I18N
extern char const gText_Cooking_Recipe_StorageItems[];
extern char const gText_Cooking_Recipe_StorageFridge[];
#elif defined(LANGUAGE_JP)
extern char const gText_Cooking_Recipe_StorageHeader[];
#endif

#if defined(LANGUAGE_JP) && !defined(I18N)
#define COOKING_SELECTION_NAME_WIDTH 11
#else
#define COOKING_SELECTION_NAME_WIDTH 12
#endif

#if defined(I18N) || defined(LANGUAGE_JP)
extern char const gText_Cooking_Recipe_SelectionNames[13][COOKING_SELECTION_NAME_WIDTH];
#elif defined(LANGUAGE_US)
struct CookingRecipeStorageLabels {
    char fridge[13];
    char selection_names[13][COOKING_SELECTION_NAME_WIDTH];
};
extern CookingRecipeStorageLabels const gText_Cooking_Recipe_StorageHeader;
#endif
extern char const gText_Cooking_ResultFailure[];
extern char const gText_Cooking_ResultSuccessNewRecipe[];
extern char const gText_Cooking_ResultSuccess[];
extern char const gText_Cooking_ResultComparison[];

inline UiTextSubstitution CookingTextVariables::Lookup(u32 code)
{
    switch (static_cast<i32>(code)) {
    case STAMINA_DESCRIPTION:
        return UiTextSubstitution(true, FixedStr<31>(gText_StaminaRecoveryStatus[stamina_description]));
    case FATIGUE_DESCRIPTION:
        return UiTextSubstitution(true, FixedStr<31>(gText_FatigueRecoveryStatus[fatigue_description]));
    case ITEM_NAME:
        if (item_code <= ITEM_FOOD_NONE)
            return UiTextSubstitution(true, FixedStr<31>(Food(item_code - 1).GetName()));
        return UiTextSubstitution(true, FixedStr<31>(Article(item_code - COOKING_ARTICLE_BASE).GetName()));
    }
    return UiTextSubstitution(false, FixedStr<31>());
}

extern "C" u8 ReadCookingIngredient(CookingSceneCore *, RucksackItem &, i32 page, i32 slot);

extern "C" i16 SelectMatchingCookingIngredients(CookingSceneCore *, RucksackItem const &);
extern "C" void DeselectMatchingCookingIngredients(CookingSceneCore *, RucksackItem const &);

extern "C" void RenderCookingCursor(CookingSceneCore *);
extern "C" i16 ConfirmCookingRecipe(CookingSceneCore *, u32 current_recipe);
extern "C" void UpdateCookingDialogue(CookingSceneCore *);

extern "C" u16 EvaluateCookingRecipeWithFallback(CookingSceneCore const *,
    CookingRecipeRecord const & recipe, CookingRecipeEvaluation & result);
extern "C" i16 RecordCookingResult(CookingSceneCore *, CookingRecipeEvaluation const &);
extern "C" i16 ExecuteCookingRecipe(CookingSceneCore *);

#endif // SCENE_COOKING_HH
