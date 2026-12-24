#include "constants/food.h"
#include "constants/object_icons.h"
#include "constants/songs.h"
#include "rucksack.hh"
#include "prelude.h"
#include "scene_cooking.hh"
#include "ui_text_rows.hh"
#include <string.h>
#include "config.h"
#include "game_state.hh"
#include "obj_palette_collection.hh"
#include "obj_tile_collection.hh"
#include "hardware_blend_owner.hh"
#include "hardware_dma_queue.hh"
#include "farm_house.hh"
#include "font.hh"
#include "ui_text_window_border.hh"
#include <new>

inline CookingSpriteState::CookingSpriteState(IndexedResourceProvider * provider, u32 index)
    : resource(provider, index, 0x100), sprite_initial_byte(0)
{
}

inline CookingTextVariables::CookingTextVariables()
    : item_code(0), stamina_description(0), fatigue_description(0)
{
}

CookingSceneCore::CookingSceneCore(GameStateSaveImage * input, u8 show)
    : GameSceneMenuCorePrefix(input), image(input),
      music_player_0(0), music_player_2(2), navigation_arrow_archive(&gUiNavigationArrowArchive),
      hand_cursor_archive(&gUiHandCursorArchive),
      selection_highlight_archive(&gMenuSelectionHighlightArchive), seasoning_mark_archive(&gCookingSeasoningMarkArchive),
      previous_page(&navigation_arrow_archive, NAVIGATION_ARROW_LEFT),
      next_page(&navigation_arrow_archive, NAVIGATION_ARROW_RIGHT),
      scroll_up(&navigation_arrow_archive, NAVIGATION_ARROW_UP),
      scroll_down(&navigation_arrow_archive, NAVIGATION_ARROW_DOWN),
      hand_cursor(&hand_cursor_archive, 0), selection_marks(&selection_highlight_archive, 1),
      seasoning_marks(&seasoning_mark_archive, 0),
      page_arrow_tiles(2), page_arrow_palette(false), hand_cursor_tiles(2), hand_cursor_palette(),
#ifdef BUGFIX
      // Five seasoning rows of ten columns need 100 OBJ tiles.
      label_tiles(7),
#else
      label_tiles(6),
#endif
      label_palette(false), page_glyph_tiles(4), selection_highlight_tiles(4),
      selection_highlight_palette(false), seasoning_mark_tiles(7)
{
    show_recipes = show;
    recipe_count = image->cooking_recipes.record_count;
    owned_utensils = 0;
    if (image->farm.farm_house.HasKitchenKnife())
        owned_utensils |= COOKING_UTENSIL_KNIFE;
    if (image->farm.farm_house.HasKitchenFryingPan())
        owned_utensils |= COOKING_UTENSIL_FRYING_PAN;
    if (image->farm.farm_house.HasKitchenPot())
        owned_utensils |= COOKING_UTENSIL_POT;
    if (image->farm.farm_house.HasKitchenMixer())
        owned_utensils |= COOKING_UTENSIL_MIXER;
    if (image->farm.farm_house.HasKitchenWhisk())
        owned_utensils |= COOKING_UTENSIL_WHISK;
    if (image->farm.farm_house.HasKitchenRollingPin())
        owned_utensils |= COOKING_UTENSIL_ROLLING_PIN;
    if (image->farm.farm_house.HasKitchenOven())
        owned_utensils |= COOKING_UTENSIL_OVEN;
    if (image->farm.farm_house.HasKitchenSeasoningSet())
        owned_utensils |= COOKING_UTENSIL_SEASONING_SET;
    rucksack_capacity = image->farmer.rucksack.GetSize();
    for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(ingredients)); ++i)
        ingredients[i] = RucksackItem();
    for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(ingredient_slot_masks)); ++i)
        ingredient_slot_masks[i] = 0;
    phase = COOKING_SCENE_START;
}

extern "C" i16 SelectStoredCookingRecipe(CookingSceneCore *);
extern "C" i16 RunSelectedCookingRecipe(CookingSceneCore *);
extern "C" void InitializeCookingUtensilSelection(CookingSceneCore *, CookingRecipeRecord const &);
extern "C" void RenderCookingCursorAndSeasoningNames(CookingSceneCore *, u8);
extern "C" void InitializeCookingIngredientSelection(CookingSceneCore *);
extern "C" void RenderCookingIngredientSelection(CookingSceneCore *);
extern "C" void RefreshCookingIngredientPage(CookingSceneCore *);
extern "C" i16 SelectCookingUtensils(CookingSceneCore *);
extern "C" i16 SelectCookingIngredients(CookingSceneCore *);
extern "C" i16 ConfirmAndCookRecipe(CookingSceneCore *);

SceneTransitionOwner CookingSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    u8 finished = 0;
    do {
        switch (phase) {
        case COOKING_SCENE_START:
            if (!show_recipes) {
                phase = COOKING_SCENE_UTENSILS;
                break;
            }
            recipe_page = 0;
            last_recipe_page = recipe_count / COOKING_RECIPES_PER_PAGE;
            if (recipe_count % COOKING_RECIPES_PER_PAGE == 0)
                --last_recipe_page;
            selected_recipe_row = 0;
            last_recipe_row = COOKING_RECIPES_PER_PAGE - 1;
            phase = COOKING_SCENE_RECIPE_LIST;
            break;
        case COOKING_SCENE_RECIPE_LIST: {
            i16 result = SelectStoredCookingRecipe(this);
            if (result == -1)
                finished = 1;
            if (result == 1)
                phase = COOKING_SCENE_STORED_RECIPE;
            break;
        }
        case COOKING_SCENE_STORED_RECIPE: {
            i16 result = RunSelectedCookingRecipe(this);
            if (result == -1)
                finished = 1;
            if (result == 1)
                phase = COOKING_SCENE_UTENSILS;
            if (result == 2)
                phase = COOKING_SCENE_RECIPE_LIST;
            break;
        }
        case COOKING_SCENE_UTENSILS: {
            i16 result = SelectCookingUtensils(this);
            if (result == -1)
                finished = 1;
            if (result == 1)
                phase = COOKING_SCENE_INGREDIENTS;
            if (result == 2 && !show_recipes) {
                finished = 1;
                break;
            }
            if (result == 2)
                phase = COOKING_SCENE_RECIPE_LIST;
            break;
        }
        case COOKING_SCENE_INGREDIENTS: {
            i16 result = SelectCookingIngredients(this);
            if (result == -1)
                finished = 1;
            if (result == 1)
                phase = COOKING_SCENE_COOK;
            if (result == 2)
                phase = COOKING_SCENE_UTENSILS;
            break;
        }
        case COOKING_SCENE_COOK: {
            i16 result = ConfirmAndCookRecipe(this);
            if (result == -1)
                finished = 1;
            if (result == COOKING_CHOICE_RESTART_INGREDIENTS)
                phase = COOKING_SCENE_INGREDIENTS;
            if (result == COOKING_CHOICE_RESTART_UTENSILS)
                phase = COOKING_SCENE_UTENSILS;
            if (result == COOKING_PREVIEW_FINISHED)
                finished = 1;
            if (result == COOKING_PREVIEW_COMPARE)
                phase = COOKING_SCENE_COMPARE_PREPARED;
            break;
        }
        case COOKING_SCENE_COMPARE_PREPARED:
        case COOKING_SCENE_COMPARE_STORED: {
            i16 result = ConfirmCookingRecipe(this, phase != COOKING_SCENE_COMPARE_PREPARED);
            if (result == -1)
                finished = 1;
            if (result == 1) {
                if (phase == COOKING_SCENE_COMPARE_PREPARED)
                    phase = COOKING_SCENE_COMPARE_STORED;
                else
                    phase = COOKING_SCENE_COMPARE_PREPARED;
            }
            break;
        }
        }
    } while (finished != 1);

    return SceneTransitionOwner();
}

extern "C" void InitializeCookingRecipeBookDisplay(CookingSceneCore *);
extern "C" void DrawCookingRecipeListPage(CookingSceneCore *);
extern "C" void RenderCookingRecipeBook(CookingSceneCore *);

extern "C" i16 SelectStoredCookingRecipe(CookingSceneCore * core)
{
    i32 result = 0;
    i8 phase = COOKING_BOOK_FADE_IN;
    EnableHardwareForcedBlank(core);
    core->page_arrow_palette.Reset();
    core->label_palette.Reset();
    InitializeCookingRecipeBookDisplay(core);
    HardwareDisplayRegisterValue display_value;
    GetHardwareDisplayState(&core->state)->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&core->state)));
    blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&core->state)->Append(blend.object);
    DrawCookingRecipeListPage(core);
    bool finished = false;
    do {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (phase) {
        case COOKING_BOOK_FADE_IN:
            if (!blend.IsQueued())
                phase = COOKING_BOOK_SELECT;
            break;
        case COOKING_BOOK_SELECT: {
            u8 old_page = core->recipe_page;
            u8 old_row = core->selected_recipe_row;
            bool right = static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_RIGHT)
                || HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(&core->state), R_BUTTON);
            if (right) {
                core->recipe_page = core->recipe_page < core->last_recipe_page
                    ? ++core->recipe_page : 0;
                phase = COOKING_BOOK_REDRAW_PAGE;
            } else {
                bool left = static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_LEFT)
                    || HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(&core->state), L_BUTTON);
                if (left) {
                    core->recipe_page = core->recipe_page != 0
                        ? --core->recipe_page : core->last_recipe_page;
                    phase = COOKING_BOOK_REDRAW_PAGE;
                } else if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_DOWN)) {
                    core->selected_recipe_row = core->selected_recipe_row < core->last_recipe_row
                        ? ++core->selected_recipe_row : 0;
                } else if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_UP)) {
                    core->selected_recipe_row = core->selected_recipe_row != 0
                        ? --core->selected_recipe_row : core->last_recipe_row;
                }
            }
            if (old_page != core->recipe_page)
                core->music_player_2.Start(AUDIO_SFX_PAGE_ADVANCE);
            else if (old_row != core->selected_recipe_row)
                core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
            bool accept = static_cast<u8>(GetHardwarePressedKeys(&core->state) & A_BUTTON)
                || static_cast<u8>(GetHardwarePressedKeys(&core->state) & START_BUTTON);
            if (accept) {
                CookingRecipeRecord recipe;
                CookingRecipeInventory const & recipes = core->image->cooking_recipes;
                u32 recipe_index = core->recipe_page * COOKING_RECIPES_PER_PAGE;
                recipe_index += core->selected_recipe_row;
                recipes.CopyRecipe(&recipe, recipe_index);
                if (recipe.learned) {
                    core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                    core->stored_recipe = recipe;
                    result = 1;
                    phase = COOKING_BOOK_FADE_OUT;
                } else {
                    core->music_player_2.Start(AUDIO_SFX_ERROR);
                }
            } else if (static_cast<u8>(GetHardwarePressedKeys(&core->state) & B_BUTTON)) {
                core->music_player_2.Start(AUDIO_SFX_MENU_CANCEL);
                result = -1;
                phase = COOKING_BOOK_FADE_OUT;
            }
            break;
        }
        case COOKING_BOOK_REDRAW_PAGE:
            DrawCookingRecipeListPage(core);
            phase = COOKING_BOOK_SELECT;
            break;
        case COOKING_BOOK_FADE_OUT: {
            HardwareBlendObject * command = blend.object;
            i16 fade_step = BLEND_STEP_NORMAL;
            EndHardwareBlend(&command->blend, fade_step, BLEND_MODE_LIGHTEN, 1);
            GetHardwareCommandList(&core->state)->Append(blend.object);
            phase = COOKING_BOOK_WAIT_FOR_EXIT;
            break;
        }
        case COOKING_BOOK_WAIT_FOR_EXIT:
            if (!blend.IsQueued())
                finished = true;
            break;
        }
        core->cursor_x = 16;
        core->cursor_y = core->selected_recipe_row * 16 + 40;
        RenderCookingRecipeBook(core);
    } while (!finished);
    core->page_arrow_palette.Clear();
    core->label_palette.Clear();
    return result;
}

extern "C" void DrawCookingRecipeListPage(CookingSceneCore * core)
{
    typedef UiTextTileBuffer<20> RecipeLabel;
    CookingRecipeRecord recipe;
    i32 first_recipe = core->recipe_page * COOKING_RECIPES_PER_PAGE;
    core->last_recipe_row = 0;
    for (i32 row = 0; row < COOKING_RECIPES_PER_PAGE; ++row) {
        core->recipe_labels[row].Clear();

        i32 index = first_recipe + row;
        if (index < core->recipe_count) {
            core->image->cooking_recipes.CopyRecipe(&recipe, index);
            char const * name;
            if (recipe.recipe_id <= ITEM_FOOD_NONE)
                name = Food(recipe.recipe_id - 1).GetName();
            else
                name = Article(recipe.recipe_id - COOKING_ARTICLE_BASE).GetName();

            if (recipe.learned) {
                core->recipe_labels[row].DrawStringExt(0, 0, name, 0, 1);
            } else {
                // Names from the retail item tables fit in this row buffer.
                // JP replaces each two-byte glyph; overseas uses one byte.
#if defined(REGION_JP)
                char concealed[24];
#elif defined(REGION_US)
                char concealed[28];
#endif
                i32 written = 0;
                while (*name) {
#if defined(REGION_JP)
                    concealed[written] = static_cast<char>(0x81);
                    concealed[written + 1] = 0x48;
                    name += 2;
                    written += 2;
#elif defined(REGION_US)
                    concealed[written] = 0x3f;
                    ++name;
                    ++written;
#endif
                }
                concealed[written] = '\0';
                core->recipe_labels[row].DrawStringExt(0, 0, concealed, 0, 1);
            }
            ++core->last_recipe_row;
        }

        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
            core->recipe_labels[row].TileData(),
            BG_VRAM_TILES[COOKING_RECIPE_LABEL_FIRST_TILE + row * RecipeLabel::TileCount],
            core->recipe_labels[row].TileBytes());
    }

    u8 * last_row = &core->last_recipe_row;
    i32 count = *last_row;
    i32 last = count - 1;
    *last_row = last;
    u8 * selected_row = &core->selected_recipe_row.value;
    u8 selected = *selected_row;
    if (selected > static_cast<u8>(last))
        *selected_row = last;
    core->page_glyphs[0] = (core->recipe_page + 1) / 10;
    core->page_glyphs[1] = (core->recipe_page + 1) % 10;
    core->page_glyphs[2] = COOKING_PAGE_SEPARATOR_GLYPH;
    core->page_glyphs[3] = (core->last_recipe_page + 1) / 10;
    core->page_glyphs[4] = (core->last_recipe_page + 1) % 10;
}

extern "C" void InitializeCookingRecipePanels(CookingSceneCore * core, CookingRecipeRecord const & recipe);
extern "C" void RenderCookingSelectionMarkers(CookingSceneCore * core, u16 utensils,
    u16 ingredients, u8 show_seasonings);

static inline void AppendCookingBlend(HardwareLinkedList * list, HardwareBlendObject * const & object)
{
    // Pass the slot by reference so the virtual call loads the object after the vtable.
    list->Append(object);
}

extern "C" i16 RunSelectedCookingRecipe(CookingSceneCore * core)
{
    i32 result = 0;
    i16 stage = COOKING_STORED_FADE_IN;
    bool draw_markers = true;
    i16 frames = 0;

    {
        // The empty ingredient and the display value occupy the same temporary word.
        volatile u32 preparation_storage;
        EnableHardwareForcedBlank(core);
        core->selection_highlight_palette.Reset();
        for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(core->ingredients)); ++i) {
            RucksackItem * const empty = reinterpret_cast<RucksackItem *>(const_cast<u32 *>(&preparation_storage));
            new (empty) RucksackItem;
            core->ingredients[i] = *empty;
        }
        for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(core->ingredient_slot_masks)); ++i)
            core->ingredient_slot_masks[i] = 0;
        InitializeCookingRecipePanels(core, core->stored_recipe);
        {
            HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
            HardwareDisplayRegisterValue * registers =
                new (const_cast<u32 *>(&preparation_storage)) HardwareDisplayRegisterValue;
            u16 const control = BLDCNT_TGT1_ALL;
            WriteHardwareDisplayHalfword(registers->value, control);
            WriteHardwareDisplayHalfword(display->registers.blend.control, control);
        }
    }
    HardwareBlendObject * effect = new HardwareBlendObject(GetHardwareDisplayState(&core->state));
    HardwareBlendOwner blend(effect);
    {
        i16 step = BLEND_STEP_NORMAL;
        BeginHardwareBlend(&effect->blend, step, BLEND_MODE_LIGHTEN, 1);
    }
    AppendCookingBlend(GetHardwareCommandList(&core->state), blend.object);
    core->dialogue_phase = COOKING_DIALOGUE_CLOSED;
    bool finished = false;

    do {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (stage) {
        case COOKING_STORED_FADE_IN:
            if (!blend.IsQueued()) {
                if (core->has_missing_ingredients == 0) {
                    core->dialogue_id = COOKING_DIALOGUE_FOLLOW_RECIPE;
                    core->dialogue_phase = COOKING_DIALOGUE_OPENING;
                    stage = COOKING_STORED_CHOOSE_COMPLETE;
                } else {
                    core->dialogue_id = COOKING_DIALOGUE_MISSING_INGREDIENTS;
                    core->dialogue_phase = COOKING_DIALOGUE_OPENING;
                    stage = COOKING_STORED_CHOOSE_INCOMPLETE;
                }
            }
            break;
        case COOKING_STORED_CHOOSE_COMPLETE:
            if (core->dialogue_phase == COOKING_DIALOGUE_CLOSED) {
                i8 choice = static_cast<i8>(core->dialogue_choice);
                switch (choice) {
                case COOKING_CHOICE_FOLLOW:
                    SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
                    stage = COOKING_STORED_FADE_OUT_FOR_COOKING;
                    break;
                case COOKING_CHOICE_IMPROVISE:
                    stage = COOKING_STORED_PREPARE_AVAILABLE;
                    break;
                case COOKING_CHOICE_ANOTHER_RECIPE:
                    result = 2;
                    stage = COOKING_STORED_LEAVE;
                    break;
                }
            }
            break;
        case COOKING_STORED_FADE_OUT_FOR_COOKING:
            {
                HardwareBlendObject * effect = blend.object;
                i16 step = BLEND_STEP_NORMAL;
                EndHardwareBlend(&effect->blend, step, BLEND_MODE_DARKEN, 1);
            }
            AppendCookingBlend(GetHardwareCommandList(&core->state), blend.object);
            stage = COOKING_STORED_WAIT_FOR_FADE_OUT;
            break;
        case COOKING_STORED_WAIT_FOR_FADE_OUT:
            if (!blend.IsQueued()) {
                core->music_player_2.Start(AUDIO_SFX_HARVEST_SPRITE_FUSION_FINISH);
                frames = COOKING_DURATION_FRAMES;
                stage = COOKING_STORED_COOK;
            }
            break;
        case COOKING_STORED_COOK:
            if (--frames < 0) {
                GetHardwareDisplayState(&core->state)->SetDisplayFlags(DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
                core->right_panel = nullptr;
                core->left_panel = nullptr;
                volatile u16 * const palette = BG_PLTT_BANKS[0];
                palette[0] = 0;
                draw_markers = false;
                {
                    HardwareBlendObject * effect = blend.object;
                    i16 step = BLEND_STEP_NORMAL;
                    BeginHardwareBlend(&effect->blend, step, BLEND_MODE_DARKEN, 1);
                }
                AppendCookingBlend(GetHardwareCommandList(&core->state), blend.object);
                stage = COOKING_STORED_WAIT_FOR_REVEAL;
            }
            break;
        case COOKING_STORED_WAIT_FOR_REVEAL:
            if (!blend.IsQueued()) {
                core->prepared_recipe = core->stored_recipe;
                ExecuteCookingRecipe(core);
                result = -1;
                stage = COOKING_STORED_SHOW_RESULT;
            }
            break;
        case COOKING_STORED_SHOW_RESULT:
            if (core->dialogue_phase == COOKING_DIALOGUE_CLOSED) {
                SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
                stage = COOKING_STORED_LEAVE;
            }
            break;
        case COOKING_STORED_CHOOSE_INCOMPLETE:
            if (core->dialogue_phase == COOKING_DIALOGUE_CLOSED) {
                switch (static_cast<i8>(core->dialogue_choice)) {
                case COOKING_MISSING_IMPROVISE:
                    stage = COOKING_STORED_PREPARE_AVAILABLE;
                    break;
                case COOKING_MISSING_ANOTHER_RECIPE:
                    result = 2;
                    stage = COOKING_STORED_LEAVE;
                    break;
                }
            }
            break;
        case COOKING_STORED_PREPARE_AVAILABLE:
            core->prepared_recipe = core->stored_recipe;
            for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(core->ingredients)); ++i) {
                if (!(core->available_ingredients_mask & (1 << i))) {
                    core->prepared_recipe.ingredients[i] = 0;
                    core->ingredients[i] = RucksackItem();
                }
            }
            for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(core->ingredients)) - 1; ++i) {
                if (core->prepared_recipe.ingredients[i] != 0)
                    continue;
                for (i32 from = i + 1; from < static_cast<i32>(ARRAY_COUNT(core->ingredients)); ++from) {
                    if (core->prepared_recipe.ingredients[from] != 0) {
                        core->prepared_recipe.ingredients[i] = core->prepared_recipe.ingredients[from];
                        core->ingredients[i] = core->ingredients[from];
                        core->prepared_recipe.ingredients[from] = 0;
                        core->ingredients[from] = RucksackItem();
                        break;
                    }
                }
            }
            result = 1;
            stage = COOKING_STORED_LEAVE;
            break;
        case COOKING_STORED_LEAVE:
            SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
            {
                HardwareBlendObject * effect = blend.object;
                i16 step = BLEND_STEP_NORMAL;
                EndHardwareBlend(&effect->blend, step, BLEND_MODE_LIGHTEN, 1);
            }
            AppendCookingBlend(GetHardwareCommandList(&core->state), blend.object);
            stage = COOKING_STORED_WAIT_FOR_EXIT;
            break;
        case COOKING_STORED_WAIT_FOR_EXIT:
            if (!blend.IsQueued())
                finished = true;
            break;
        }
        if (draw_markers)
            RenderCookingSelectionMarkers(core, core->stored_recipe.utensil_mask,
                core->available_ingredients_mask, 0);
        core->Update();
        UpdateCookingDialogue(core);
    } while (!finished);

    core->selection_highlight_palette.Clear();
    return result;
}

extern "C" i16 SelectCookingUtensils(CookingSceneCore * core)
{
    i32 result = 0;
    i8 state = COOKING_UTENSIL_FADE_IN;
    EnableHardwareForcedBlank(core);
    core->selection_highlight_palette.Reset();
    core->label_palette.Reset();
    InitializeCookingUtensilSelection(core, core->prepared_recipe);
    HardwareDisplayRegisterValue display_value;
    GetHardwareDisplayState(&core->state)->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&core->state)));
    blend.object->blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&core->state)->Append(blend.object);
    i32 column = 0;
    i32 row = 0;
    i32 seasoning = 0;
    u32 select_seasoning = 0;
    i32 last_selection = -1;
    core->cursor_y = 200;
    bool finished = false;
    do {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (state) {
        case COOKING_UTENSIL_FADE_IN:
            if (!blend.IsQueued())
                state = COOKING_UTENSIL_SELECT;
            break;
        case COOKING_UTENSIL_SELECT: {
            i32 old_column = column;
            i32 old_row = row;
            if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_RIGHT)) {
                i32 next_column;
                if (column < 3) {
                    next_column = column;
                    ++next_column;
                } else {
                    next_column = 0;
                }
                column = next_column;
            } else if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_LEFT)) {
                i32 next_column;
                if (column > 0) {
                    next_column = column;
                    --next_column;
                } else {
                    next_column = 3;
                }
                column = next_column;
            } else {
                bool vertical = static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_DOWN)
                    || static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_UP);
                if (vertical)
                    row ^= 1;
            }
            if (old_column != column || old_row != row)
                core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
            i32 selection = row * 4 + column;
            core->cursor_x = gMenuGridPositions[selection + 1].x;
            core->cursor_y = gMenuGridPositions[selection + 1].y;
            if (last_selection != selection) {
                last_selection = selection;
                if ((core->owned_utensils >> selection) & 1) {
                    if (selection != COOKING_SEASONING_SLOT) {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        char const * description = gText_Cooking_Recipe_SelectionNames[selection + 1];
#elif defined(REGION_US)
                        char const * description = gText_Cooking_Recipe_StorageHeader.selection_names[selection + 1];
#endif
                        DisableUiWindowSounds(core->ui, UI_SOUND_TEXT);
                        SetUiWindowTextAtSpeedWithVariables(&core->ui,
                            description, 0, nullptr);
                    } else {
                        char const * prompt = gText_Cooking_SeasoningSet;
                        DisableUiWindowSounds(core->ui, UI_SOUND_TEXT);
                        SetUiWindowTextAtSpeedWithVariables(&core->ui,
                            prompt, 0, nullptr);
                    }
                } else {
                    SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
                }
            }
            if (static_cast<u8>(GetHardwarePressedKeys(&core->state) & A_BUTTON)) {
                if ((core->owned_utensils >> selection) & 1) {
                    if (selection != COOKING_SEASONING_SLOT) {
                        core->prepared_recipe.utensil_mask ^= 1 << selection;
                    } else {
                        select_seasoning = 1;
                        state = COOKING_UTENSIL_SELECT_SEASONING;
                    }
                    core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                } else {
                    core->music_player_2.Start(AUDIO_SFX_ERROR);
                }
            } else if (static_cast<u8>(GetHardwarePressedKeys(&core->state) & B_BUTTON)) {
                if (core->prepared_recipe.utensil_mask != 0) {
                    if (selection != COOKING_SEASONING_SLOT) {
                        if (core->prepared_recipe.utensil_mask & (1 << selection))
                            core->prepared_recipe.utensil_mask &= ~(1 << selection);
                        else
                            core->prepared_recipe.utensil_mask = 0;
                        core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                    } else {
                        core->music_player_2.Start(AUDIO_SFX_ERROR);
                    }
                } else {
                    core->music_player_2.Start(AUDIO_SFX_MENU_CANCEL);
                    result = 2;
                    state = COOKING_UTENSIL_FADE_OUT;
                    SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
                }
            } else if (static_cast<u8>(GetHardwarePressedKeys(&core->state) & START_BUTTON)) {
                core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                state = COOKING_UTENSIL_SHOW_CONFIRMATION;
            }
            break;
        }
        case COOKING_UTENSIL_SELECT_SEASONING: {
            i32 old_seasoning = seasoning;
            if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_DOWN)) {
                i32 next_seasoning;
                if (seasoning < COOKING_SEASONING_COUNT - 1) {
                    next_seasoning = seasoning;
                    ++next_seasoning;
                } else {
                    next_seasoning = 0;
                }
                seasoning = next_seasoning;
            } else if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_UP)) {
                i32 next_seasoning;
                if (seasoning > 0) {
                    next_seasoning = seasoning;
                    --next_seasoning;
                } else {
                    next_seasoning = COOKING_SEASONING_COUNT - 1;
                }
                seasoning = next_seasoning;
            } else if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_RIGHT)) {
                seasoning += 2;
                if (seasoning >= COOKING_SEASONING_COUNT)
                    seasoning -= COOKING_SEASONING_COUNT;
            } else if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_LEFT)) {
                seasoning -= 2;
                if (seasoning < 0)
                    seasoning += COOKING_SEASONING_COUNT;
            }
            if (old_seasoning != seasoning)
                core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
            core->cursor_x = 144;
            core->cursor_y = seasoning * 16 + 24;
            if (static_cast<u8>(GetHardwarePressedKeys(&core->state) & A_BUTTON)) {
                core->prepared_recipe.utensil_mask ^= 1 << (seasoning + COOKING_SEASONING_FIRST_BIT);
                core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
            }
            if (static_cast<u8>(GetHardwarePressedKeys(&core->state) & B_BUTTON)) {
                select_seasoning = 0;
                state = COOKING_UTENSIL_SELECT;
                core->music_player_2.Start(AUDIO_SFX_MENU_CANCEL);
            }
            break;
        }
        case COOKING_UTENSIL_SHOW_CONFIRMATION: {
            char const * prompt = gText_Cooking_CompleteUtensilSelection;
            DisableUiWindowSounds(core->ui, UI_SOUND_TEXT);
            SetUiWindowTextAtSpeedWithVariables(&core->ui,
                prompt, 0, nullptr);
            state = COOKING_UTENSIL_WAIT_FOR_CONFIRMATION;
            break;
        }
        case COOKING_UTENSIL_WAIT_FOR_CONFIRMATION: {
            bool confirmed = static_cast<u8>(GetHardwarePressedKeys(&core->state) & A_BUTTON)
                || static_cast<u8>(GetHardwarePressedKeys(&core->state) & B_BUTTON);
            if (confirmed) {
                core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
                result = 1;
                state = COOKING_UTENSIL_FADE_OUT;
            }
            break;
        }
        case COOKING_UTENSIL_FADE_OUT: {
            HardwareBlendObject * effect = blend.object;
            i16 step = BLEND_STEP_NORMAL;
            effect->blend.End(step, BLEND_MODE_LIGHTEN, 1);
            GetHardwareCommandList(&core->state)->Append(blend.object);
            state = COOKING_UTENSIL_WAIT_FOR_EXIT;
            break;
        }
        case COOKING_UTENSIL_WAIT_FOR_EXIT:
            if (!blend.IsQueued())
                finished = true;
            break;
        }
        RenderCookingCursorAndSeasoningNames(core, select_seasoning);
        RenderCookingSelectionMarkers(core, core->prepared_recipe.utensil_mask, 0, select_seasoning);
        core->Update();
    } while (!finished);
    core->selection_highlight_palette.Clear();
    core->label_palette.Clear();
    return result;
}

extern "C" i16 SelectCookingIngredients(CookingSceneCore * core)
{
    i32 result = 0;
    i8 state = COOKING_INGREDIENT_FADE_IN;
    FixedStr<127> description;
#if defined(REGION_US) && !defined(BUGFIX)
    FixedStr<7> gift;
#endif
    EnableHardwareForcedBlank(core);
    core->page_arrow_palette.Reset();
    core->selection_highlight_palette.Reset();
    core->label_palette.Reset();
    InitializeCookingIngredientSelection(core);
    HardwareDisplayRegisterValue display_value;
    GetHardwareDisplayState(&core->state)->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&core->state)));
    core->ingredient_page = COOKING_RUCKSACK_PAGE;
    RefreshCookingIngredientPage(core);
    i32 column = 0;
    i32 row = 1;
    i32 cached_column = 0;
    i32 last_selection = -1;
    core->cursor_y = 200;
    HardwareBlendObject * fade = blend.object;
    i16 fade_step = BLEND_STEP_NORMAL;
    fade->blend.Begin(fade_step, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&core->state)->Append(blend.object);
    core->dialogue_phase = COOKING_DIALOGUE_CLOSED;
    bool finished = false;
    do {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (state) {
        case COOKING_INGREDIENT_FADE_IN:
            if (!blend.IsQueued())
                state = COOKING_INGREDIENT_SELECT;
            break;
        case COOKING_INGREDIENT_SELECT: {
            bool selectable = false;
            do {
                bool shoulder = HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(&core->state), L_BUTTON)
                    || HardwareKeySnapshot::ShoulderBits(GetHardwareRepeatedKeys(&core->state), R_BUTTON);
                if (shoulder) {
                    column = column >= MENU_GRID_COLUMNS ? 0 : MENU_GRID_COLUMNS;
                    row = 1;
                    core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
                } else if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_RIGHT)) {
                    i32 next;
                    if (column < COOKING_CURSOR_COLUMNS - 1) {
                        next = column;
                        ++next;
                    } else
                        next = 0;
                    column = next;
                    cached_column = column;
                    core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
                } else if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_LEFT)) {
                    i32 next;
                    if (column > 0) {
                        next = column;
                        --next;
                    } else
                        next = COOKING_CURSOR_COLUMNS - 1;
                    column = next;
                    cached_column = column;
                    core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
                } else if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_DOWN)) {
                    ++row;
                    if (row >= COOKING_CURSOR_ROWS) {
                        row = 0;
                        if (column >= MENU_GRID_COLUMNS) {
                            // A non-wrapping step stores the page before the common assignment.
                            i32 next_page;
                            if (core->ingredient_page < COOKING_FRIDGE_PAGES) {
                                next_page = core->ingredient_page + 1;
                                core->ingredient_page = next_page;
                            } else {
                                next_page = COOKING_RUCKSACK_PAGE;
                            }
                            core->ingredient_page = next_page;
                            RefreshCookingIngredientPage(core);
                            if (core->ingredient_page == COOKING_RUCKSACK_PAGE) {
                                cached_column = column;
                                column = MENU_GRID_COLUMNS;
                            }
                        }
                    } else if (core->ingredient_page == COOKING_RUCKSACK_PAGE && row == 1) {
                        i32 capacity = core->rucksack_capacity;
                        column = cached_column;
                        if (capacity < MENU_GRID_COLUMNS && capacity <= cached_column - MENU_GRID_COLUMNS)
                            column = capacity + MENU_GRID_COLUMNS - 1;
                    }
                    core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
                } else if (static_cast<u8>(GetHardwareRepeatedKeys(&core->state) & DPAD_UP)) {
                    --row;
                    if (row < 0) {
                        row = COOKING_CURSOR_ROWS - 1;
                        if (column >= MENU_GRID_COLUMNS) {
                            // A non-wrapping step stores the page before the common assignment.
                            i32 next_page;
                            if (core->ingredient_page != COOKING_RUCKSACK_PAGE) {
                                next_page = core->ingredient_page - 1;
                                core->ingredient_page = next_page;
                            } else {
                                next_page = COOKING_FRIDGE_PAGES;
                            }
                            core->ingredient_page = next_page;
                            RefreshCookingIngredientPage(core);
                            if (core->ingredient_page == COOKING_RUCKSACK_PAGE) {
                                i32 capacity = core->rucksack_capacity;
                                column = cached_column;
                                if (capacity < MENU_GRID_COLUMNS && capacity <= cached_column - MENU_GRID_COLUMNS)
                                    column = capacity + MENU_GRID_COLUMNS - 1;
                            } else {
                                column = cached_column;
                            }
                        }
                    } else if (column >= MENU_GRID_COLUMNS && core->ingredient_page == COOKING_RUCKSACK_PAGE && row == 0) {
                        cached_column = column;
                        column = MENU_GRID_COLUMNS;
                    }
                    core->music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
                }
                if ((core->selectable_columns_by_row[row] >> (COOKING_CURSOR_COLUMNS - 1 - column)) & 1)
                    selectable = true;
            } while (!selectable);

            i32 grid = row != 0 ? (row - 1) * MENU_GRID_COLUMNS + (column & (MENU_GRID_COLUMNS - 1)) + 1 : 0;
            core->cursor_x = 120 * ((column & 4) >> 2) + gMenuGridPositions[grid].x;
            core->cursor_y = gMenuGridPositions[grid].y;
            i32 selection = core->ingredient_page * COOKING_STORAGE_PAGE_SIZE + row * 3 + column;
            if (last_selection != selection) {
                last_selection = selection;
                char const * text;
                if (row != 0) {
                    RucksackItem item;
                    if (column >= MENU_GRID_COLUMNS)
                        ReadCookingIngredient(core, item, core->ingredient_page, grid - 1);
                    else
                        item = core->ingredients[grid - 1];
                    u32 empty = item.IsEmpty();
                    if (!empty) {
                        if (item.IsWrapped()) {
#if defined(REGION_US) && !defined(BUGFIX)
                            u32 gift_length = strlen(gText_Cooking_WrappedGiftPrefix);
                            if (gift_length > 7)
                                gift_length = 7;
                            memcpy(&gift[0], gText_Cooking_WrappedGiftPrefix, gift_length);
                            gift[gift_length] = empty;
#endif
                            if (item.GetKind() == RucksackItem::KIND_FOOD) {
                                text = item.GetFood().GetName();
                                u32 name_length = strlen(text);
                                if (name_length > 127)
                                    name_length = 127;
                                memcpy(&description[0], text, name_length);
                                description[name_length] = empty;
                            } else {
                                text = item.GetArticle().GetName();
                                u32 name_length = strlen(text);
                                if (name_length > 127)
                                    name_length = 127;
                                memcpy(&description[0], text, name_length);
                                description[name_length] = empty;
                            }
                            description += gText_Cooking_WrappedGiftDescription;
#if defined(REGION_US) && !defined(BUGFIX)
                            gift += description;
#endif
                            text = description;
                        } else if (item.GetKind() == RucksackItem::KIND_FOOD) {
                            text = item.GetFood().GetDesc();
                        } else {
                            text = item.GetArticle().GetDesc();
                        }
                    } else {
                        text = nullptr;
                    }
                    // Share the header and empty-cell clear path without keeping text live across rows.
                    if (text == nullptr)
                        goto clear_description;

                    DisableUiWindowSounds(core->ui, UI_SOUND_TEXT);
                    SetUiWindowTextAtSpeedWithVariables(&core->ui, text, 0, nullptr);
                } else {
clear_description:
                    SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
                }
            }

            if (static_cast<u8>(GetHardwarePressedKeys(&core->state)) & A_BUTTON) {
                if (row != 0) {
                    i32 slot = (row - 1) * MENU_GRID_COLUMNS + (column & (MENU_GRID_COLUMNS - 1));
                    if (column >= MENU_GRID_COLUMNS) {
                        RucksackItem item;
                        ReadCookingIngredient(core, item, core->ingredient_page, slot);
                        if (((core->ingredient_slot_masks[core->ingredient_page] >> slot) & 1) == 0) {
                            i32 empty_slot;
                            for (empty_slot = 0; empty_slot < COOKING_INGREDIENT_SLOTS; ++empty_slot) {
                                if (core->ingredients[empty_slot].IsEmpty())
                                    break;
                            }
                            if (empty_slot < COOKING_INGREDIENT_SLOTS) {
                                if (!item.IsEmpty()) {
                                    if (!item.IsWrapped()) {
                                        u16 icon;
                                        if (item.GetKind() == RucksackItem::KIND_FOOD) {
                                            icon = item.GetFood().GetIconId();
                                            core->ingredients[empty_slot] = item;
                                            core->left_panel->SetCellIcon(empty_slot,
                                                &gCommonIndexedResourceArchive,
                                                icon, 1);
                                            SelectMatchingCookingIngredients(core, item);
                                            core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                                        } else if (item.GetArticle().CanBeDiscarded()) {
                                            icon = item.GetArticle().GetIconId();
                                            core->ingredients[empty_slot] = item;
                                            core->left_panel->SetCellIcon(empty_slot,
                                                &gCommonIndexedResourceArchive,
                                                icon, 1);
                                            SelectMatchingCookingIngredients(core, item);
                                            core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                                        } else {
                                            core->music_player_2.Start(AUDIO_SFX_ERROR);
                                        }
                                    } else {
                                        core->music_player_2.Start(AUDIO_SFX_ERROR);
                                    }
                                } else {
                                    core->music_player_2.Start(AUDIO_SFX_ERROR);
                                }
                            } else {
                                core->music_player_2.Start(AUDIO_SFX_ERROR);
                            }
                        } else {
                            DeselectMatchingCookingIngredients(core, item);
                            core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                        }
                    } else if (!core->ingredients[slot].IsEmpty()) {
                        DeselectMatchingCookingIngredients(core, core->ingredients[slot]);
                        SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
                        core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                    } else {
                        core->music_player_2.Start(AUDIO_SFX_ERROR);
                    }
                } else {
                    core->music_player_2.Start(AUDIO_SFX_ERROR);
                }
            } else if (static_cast<u8>(GetHardwarePressedKeys(&core->state)) & B_BUTTON) {
                result = 2;
                state = COOKING_INGREDIENT_FADE_OUT;
                SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
                core->music_player_2.Start(AUDIO_SFX_MENU_CANCEL);
            } else if (static_cast<u8>(GetHardwarePressedKeys(&core->state)) & START_BUTTON) {
                i32 count = 0;
                core->available_ingredients_mask = 0;
                for (i32 i = 0; i < COOKING_INGREDIENT_SLOTS; ++i) {
                    if (!core->ingredients[i].IsEmpty()) {
                        if (core->ingredients[i].GetKind() == RucksackItem::KIND_FOOD)
                            core->prepared_recipe.ingredients[count] = core->ingredients[i].GetFood().GetId() + 1;
                        else
                            core->prepared_recipe.ingredients[count] =
                                core->ingredients[i].GetArticle().GetId() + COOKING_ARTICLE_BASE;
                        core->available_ingredients_mask |= 1 << count;
                        ++count;
                    }
                }
                if (count != 0) {
                    for (; count < COOKING_INGREDIENT_SLOTS; ++count)
                        core->prepared_recipe.ingredients[count] = 0;
                    SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
                    result = 1;
                    state = COOKING_INGREDIENT_FADE_OUT;
                    core->music_player_2.Start(AUDIO_SFX_MENU_CONFIRM);
                } else {
                    core->dialogue_id = COOKING_DIALOGUE_INGREDIENTS_REQUIRED;
                    core->dialogue_phase = COOKING_DIALOGUE_OPENING;
                    core->music_player_2.Start(AUDIO_SFX_ERROR);
                    state = COOKING_INGREDIENT_WAIT_FOR_PROMPT;
                }
            }
            break;
        }
        case COOKING_INGREDIENT_WAIT_FOR_PROMPT:
            if (core->dialogue_phase == COOKING_DIALOGUE_CLOSED) {
                last_selection = -1;
                state = COOKING_INGREDIENT_SELECT;
            }
            break;
        case COOKING_INGREDIENT_FADE_OUT: {
            HardwareBlendObject * closing = blend.object;
            i16 step = BLEND_STEP_NORMAL;
            closing->blend.End(step, BLEND_MODE_LIGHTEN, 1);
            GetHardwareCommandList(&core->state)->Append(blend.object);
            state = COOKING_INGREDIENT_WAIT_FOR_EXIT;
            break;
        }
        case COOKING_INGREDIENT_WAIT_FOR_EXIT:
            if (!blend.IsQueued())
                finished = true;
            break;
        }
        RenderCookingIngredientSelection(core);
        core->Update();
        UpdateCookingDialogue(core);
    } while (!finished);
    core->page_arrow_palette.Clear();
    core->selection_highlight_palette.Clear();
    core->label_palette.Clear();
    return result;
}

extern "C" void RefreshCookingIngredientPage(CookingSceneCore * core)
{
    i32 count = COOKING_STORAGE_PAGE_SIZE;
    RucksackItem item;
    if (core->ingredient_page == COOKING_RUCKSACK_PAGE)
        count = core->rucksack_capacity;
    for (i32 index = 0; index < count; ++index) {
        u8 quantity = ReadCookingIngredient(core, item, core->ingredient_page, index);
        if (!item.IsEmpty()) {
            u16 icon;
            if (item.IsWrapped())
                icon = ICON_WRAPPED_GIFT;
            else if (item.GetKind() == RucksackItem::KIND_FOOD)
                icon = item.GetFood().GetIconId();
            else
                icon = item.GetArticle().GetIconId();
            core->right_panel->SetCellIcon(index,
                &gCommonIndexedResourceArchive,
                icon, quantity);
        } else {
            core->right_panel->ClearCellIcon(index);
        }
    }
    if (count < COOKING_STORAGE_PAGE_SIZE) {
        i32 index = count;
        do {
            core->right_panel->ClearCellIcon(index);
        } while (++index < COOKING_STORAGE_PAGE_SIZE);
    }

    u32 capacity = core->ingredient_page == COOKING_RUCKSACK_PAGE
        ? static_cast<u16>(core->rucksack_capacity) : COOKING_STORAGE_PAGE_SIZE;
    i32 slots = capacity;
    u16 header_tile = core->ingredient_page == COOKING_RUCKSACK_PAGE
        ? COOKING_INGREDIENT_SLOT_TILE : COOKING_INGREDIENT_BACKGROUND_TILE;
    // Menu selection zero is the header; cell selections are numbered 1..8.
    for (i32 selection = 0; selection < slots;) {
        ++selection;
        MenuGridPosition const * grid = gMenuGridTilePositions;
        MenuGridPosition const & cell = grid[selection];
        u8 x = cell.x + 15;
        u32 y = cell.y;
        for (i32 row = 0; row < 2; ++row) {
            core->tilemap[y + row][x] = COOKING_INGREDIENT_SLOT_TILE;
            core->tilemap[y + row][x + 1] = COOKING_INGREDIENT_SLOT_TILE;
        }
        // The zero high half keeps the loop indexed instead of advancing a grid pointer.
        selection += static_cast<u16>(selection) >> 16;
    }
    if (static_cast<u32>(slots) < COOKING_STORAGE_PAGE_SIZE) {
        for (i32 selection = slots; selection < COOKING_STORAGE_PAGE_SIZE;) {
            ++selection;
            MenuGridPosition const * grid = gMenuGridTilePositions;
            MenuGridPosition const & cell = grid[selection];
            u8 x = cell.x + 15;
            u32 y = cell.y;
            for (i32 row = 0; row < 2; ++row) {
                core->tilemap[y + row][x] = COOKING_INGREDIENT_BACKGROUND_TILE;
                core->tilemap[y + row][x + 1] = COOKING_INGREDIENT_BACKGROUND_TILE;
            }
            // The zero high half keeps the loop indexed instead of advancing a grid pointer.
            selection += static_cast<u16>(selection) >> 16;
        }
    }
    for (i32 row = 0; row < 2; ++row) {
        core->tilemap[row + 1][17] = header_tile;
        core->tilemap[row + 1][18] = header_tile;
    }
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
        core->tilemap, BG_SCREEN_BLOCKS[31], 0x300);
    core->page_glyphs[0] = core->ingredient_page;
    core->page_glyphs[1] = COOKING_PAGE_SEPARATOR_GLYPH;
    core->page_glyphs[2] = COOKING_FRIDGE_PAGES;
    core->selectable_columns_by_row[0] = 0;
    core->selectable_columns_by_row[1] = COOKING_CURSOR_BOTH_PANELS;
    core->selectable_columns_by_row[2] = COOKING_CURSOR_BOTH_PANELS;
    if (core->ingredient_page == COOKING_RUCKSACK_PAGE) {
        core->selectable_columns_by_row[0] = COOKING_CURSOR_HELD_ITEM;
        switch (core->rucksack_capacity) {
        case Rucksack::SMALL_CAPACITY:
            core->selectable_columns_by_row[1] = COOKING_CURSOR_SMALL_BAG;
            // Both smaller bags leave the lower right row empty.
        case Rucksack::MEDIUM_CAPACITY:
            core->selectable_columns_by_row[2] = COOKING_CURSOR_LEFT_ONLY;
        }
    }
}

extern "C" u8 ReadCookingIngredient(CookingSceneCore * core, RucksackItem & output, i32 page, i32 slot)
{
    u8 quantity = 0;
    if (page == COOKING_RUCKSACK_PAGE) {
        if (slot < static_cast<i32>(core->rucksack_capacity)) {
            output = core->image->farmer.rucksack.GetItemAt(slot);
            quantity = 1;
        } else {
            output = RucksackItem();
        }
    } else {
        FoodStack stack = *core->image->farm.farm_house.GetFridge()->GetFoodStackAt(
            (page - 1) * COOKING_STORAGE_PAGE_SIZE + slot);
        if (!stack.IsEmpty()) {
            output = RucksackItem(stack.GetFood());
            quantity = stack.GetAmount();
        } else {
            output = RucksackItem();
        }
    }
    return quantity;
}

extern "C" i16 SelectMatchingCookingIngredients(CookingSceneCore * core, RucksackItem const & match)
{
    RucksackItem item;
    i16 first = -1;
    RucksackItem::Kind kind = match.GetKind();
    i32 item_id;
    if (kind == RucksackItem::KIND_FOOD)
        item_id = match.GetFood().GetId();
    else
        item_id = match.GetArticle().GetId();

    for (i32 slot = 0; slot < COOKING_STORAGE_PAGE_SIZE; ++slot) {
        ReadCookingIngredient(core, item, 0, slot);
        if (!item.IsEmpty() && item.GetKind() == kind) {
            i32 id;
            if (kind == RucksackItem::KIND_FOOD)
                id = item.GetFood().GetId();
            else
                id = item.GetArticle().GetId();
            if (id == item_id) {
                core->ingredient_slot_masks[COOKING_RUCKSACK_PAGE] |= 1 << slot;
                first = first == -1 ? slot : first;
            }
        }
    }
    if (kind == RucksackItem::KIND_FOOD) {
        for (i32 slot = COOKING_STORAGE_PAGE_SIZE; slot < COOKING_STORAGE_SLOTS; ++slot) {
            i32 page = slot / COOKING_STORAGE_PAGE_SIZE;
            i32 column = slot - page * COOKING_STORAGE_PAGE_SIZE;
            ReadCookingIngredient(core, item, page, column);
            if (!item.IsEmpty() && item_id == item.GetFood().GetId()) {
                core->ingredient_slot_masks[page] |= 1 << column;
                first = first == -1 ? slot : first;
            }
        }
    }
    return first;
}

extern "C" void DeselectMatchingCookingIngredients(CookingSceneCore * core, RucksackItem const & match)
{
    RucksackItem item;
    RucksackItem::Kind kind = match.GetKind();
    i32 item_id;
    if (kind == RucksackItem::KIND_FOOD)
        item_id = match.GetFood().GetId();
    else
        item_id = match.GetArticle().GetId();

    for (i32 slot = 0; slot < COOKING_STORAGE_PAGE_SIZE; ++slot) {
        ReadCookingIngredient(core, item, 0, slot);
        if (!item.IsEmpty() && item.GetKind() == kind) {
            i32 id;
            if (kind == RucksackItem::KIND_FOOD)
                id = item.GetFood().GetId();
            else
                id = item.GetArticle().GetId();
            if (id == item_id)
                core->ingredient_slot_masks[COOKING_RUCKSACK_PAGE] &= ~(1 << slot);
        }
    }
    if (kind == RucksackItem::KIND_FOOD) {
        for (i32 slot = COOKING_STORAGE_PAGE_SIZE; slot < COOKING_STORAGE_SLOTS; ++slot) {
            i32 page = slot / COOKING_STORAGE_PAGE_SIZE;
            i32 column = slot - page * COOKING_STORAGE_PAGE_SIZE;
            ReadCookingIngredient(core, item, page, column);
            if (!item.IsEmpty() && item_id == item.GetFood().GetId())
                core->ingredient_slot_masks[page] &= ~(1 << column);
        }
    }
    for (i32 slot = 0; slot < COOKING_INGREDIENT_SLOTS; ++slot) {
        item = core->ingredients[slot];
        if (!item.IsEmpty() && item.GetKind() == kind) {
            i32 id;
            if (kind == RucksackItem::KIND_FOOD)
                id = item.GetFood().GetId();
            else
                id = item.GetArticle().GetId();
            if (id == item_id) {
                core->ingredients[slot] = RucksackItem();
                core->left_panel->ClearCellIcon(slot);
            }
        }
    }
}

extern "C" i16 ConfirmAndCookRecipe(CookingSceneCore * core)
{
    i32 result = 0;
    i8 phase = COOKING_PREVIEW_FADE_IN;
    bool draw_markers = true;
    i16 frames = 0;

    EnableHardwareForcedBlank(core);
    core->selection_highlight_palette.Reset();
    InitializeCookingRecipePanels(core, core->prepared_recipe);
    {
        HardwareDisplayRegisterValue display_value;
        GetHardwareDisplayState(&core->state)->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    }
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&core->state)));
    blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&core->state)->Append(blend.object);
    core->dialogue_phase = COOKING_DIALOGUE_CLOSED;

    bool finished = false;
    do {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (phase) {
        case COOKING_PREVIEW_FADE_IN:
            if (!blend.IsQueued()) {
                core->dialogue_id = COOKING_DIALOGUE_CONFIRM_INGREDIENTS;
                core->dialogue_phase = COOKING_DIALOGUE_OPENING;
                phase = COOKING_PREVIEW_CHOOSE;
            }
            break;
        case COOKING_PREVIEW_CHOOSE:
            if (core->dialogue_phase == COOKING_DIALOGUE_CLOSED) {
                i32 choice = static_cast<i8>(core->dialogue_choice);
                if (choice == COOKING_CHOICE_COOK) {
                    phase = COOKING_PREVIEW_FADE_OUT;
                } else if (choice >= COOKING_CHOICE_COOK) {
                    if (choice <= COOKING_CHOICE_RESTART_UTENSILS) {
                        result = choice;
                        phase = COOKING_PREVIEW_HIDE_RESULT;
                    }
                }
                SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
            }
            break;
        case COOKING_PREVIEW_FADE_OUT:
            {
                HardwareBlendObject * command = blend.object;
                i16 step = BLEND_STEP_NORMAL;
                EndHardwareBlend(&command->blend, step, BLEND_MODE_DARKEN, 1);
            }
            GetHardwareCommandList(&core->state)->Append(blend.object);
            phase = COOKING_PREVIEW_WAIT_FOR_FADE_OUT;
            break;
        case COOKING_PREVIEW_WAIT_FOR_FADE_OUT:
            if (!blend.IsQueued()) {
                core->music_player_2.Start(AUDIO_SFX_HARVEST_SPRITE_FUSION_FINISH);
                frames = COOKING_DURATION_FRAMES;
                phase = COOKING_PREVIEW_COOK;
            }
            break;
        case COOKING_PREVIEW_COOK:
            if (--frames < 0) {
                GetHardwareDisplayState(&core->state)->SetDisplayFlags(DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON);
                core->right_panel = static_cast<GameMenuSpritePanel *>(nullptr);
                core->left_panel = static_cast<GameMenuTilemapPanel *>(nullptr);
                static_cast<volatile u16 &>(BG_PLTT_BANKS[0][0]) = 0;
                draw_markers = false;
                {
                    HardwareBlendObject * command = blend.object;
                    i16 step = BLEND_STEP_NORMAL;
                    BeginHardwareBlend(&command->blend, step, BLEND_MODE_DARKEN, 1);
                }
                GetHardwareCommandList(&core->state)->Append(blend.object);
                phase = COOKING_PREVIEW_REVEAL_RESULT;
            }
            break;
        case COOKING_PREVIEW_REVEAL_RESULT:
            if (!blend.IsQueued()) {
                i16 outcome = ExecuteCookingRecipe(core);
                result = outcome != COOKING_RESULT_DIFFERENT_RECIPE
                    ? COOKING_PREVIEW_FINISHED : COOKING_PREVIEW_COMPARE;
                phase = COOKING_PREVIEW_WAIT_FOR_DIALOGUE;
            }
            break;
        case COOKING_PREVIEW_WAIT_FOR_DIALOGUE:
            if (core->dialogue_phase == COOKING_DIALOGUE_CLOSED) {
                SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
                phase = COOKING_PREVIEW_HIDE_RESULT;
            }
            break;
        case COOKING_PREVIEW_HIDE_RESULT:
            {
                HardwareBlendObject * command = blend.object;
                i16 step = BLEND_STEP_NORMAL;
                EndHardwareBlend(&command->blend, step, BLEND_MODE_LIGHTEN, 1);
            }
            GetHardwareCommandList(&core->state)->Append(blend.object);
            phase = COOKING_PREVIEW_WAIT_FOR_EXIT;
            break;
        case COOKING_PREVIEW_WAIT_FOR_EXIT:
            if (!blend.IsQueued())
                finished = true;
            break;
        }

        if (draw_markers)
            RenderCookingSelectionMarkers(core, core->prepared_recipe.utensil_mask,
                core->available_ingredients_mask, 0);
        core->Update();
        UpdateCookingDialogue(core);
    } while (!finished);

    core->selection_highlight_palette.Clear();
    return result;
}

extern "C" i16 ExecuteCookingRecipe(CookingSceneCore * core)
{
    CookingRecipeEvaluation evaluation;
    core->prepared_recipe.recipe_id = EvaluateCookingRecipeWithFallback(core, core->prepared_recipe, evaluation);
    Fridge * fridge = core->image->farm.farm_house.GetFridge();
    for (i32 index = 0; index < COOKING_INGREDIENT_SLOTS; ++index) {
        RucksackItem const & ingredient = core->ingredients[index];
        if (!ingredient.IsEmpty()) {
            i16 slot = SelectMatchingCookingIngredients(core, ingredient);
            if (slot != -1) {
                if (slot < COOKING_STORAGE_PAGE_SIZE)
                    core->image->farmer.rucksack.GetItemAt(slot) = RucksackItem();
                else
                    fridge->GetFoodStackAt(slot - COOKING_STORAGE_PAGE_SIZE)->SubtractAmount(1);
            }
        }
    }
    if (core->prepared_recipe.recipe_id <= ITEM_FOOD_NONE) {
        Food food(core->prepared_recipe.recipe_id - 1);
        food.AddBonuses(evaluation.stamina_bonus, evaluation.fatigue_bonus);
        SetHeldFood(&core->image->farmer.held_item, food);
    } else {
        Article article(core->prepared_recipe.recipe_id - COOKING_ARTICLE_BASE);
        SetHeldArticle(&core->image->farmer.held_item, article);
    }
    i16 result = RecordCookingResult(core, evaluation);
    if (result != COOKING_RESULT_FAILURE)
        core->text_variables.item_code = core->prepared_recipe.recipe_id;
    switch (result) {
    case COOKING_RESULT_FAILURE:
        core->dialogue_id = COOKING_DIALOGUE_FAILURE;
        break;
    case COOKING_RESULT_NEW_RECIPE:
        core->dialogue_id = COOKING_DIALOGUE_NEW_RECIPE;
        break;
    case COOKING_RESULT_SAME_RECIPE:
        core->dialogue_id = COOKING_DIALOGUE_SUCCESS;
        break;
    case COOKING_RESULT_DIFFERENT_RECIPE:
        core->dialogue_id = COOKING_DIALOGUE_SUCCESS_BEFORE_COMPARISON;
        break;
    }
    core->dialogue_phase = COOKING_DIALOGUE_OPENING;
    return result;
}

extern "C" u16 EvaluateCookingRecipeWithFallback(CookingSceneCore const *,
    CookingRecipeRecord const & recipe, CookingRecipeEvaluation & result)
{
    result = EvaluateCookingRecipe(recipe);
    if (result.recipe_id == 0) {
        result.stamina_bonus = 0;
        result.fatigue_bonus = 0;

        // The last entry supplies the default when no utensil matches.
        i32 const last = ARRAY_COUNT(gCookingRecipeInventoryMaskEntries) - 1;
        i32 row = 0;
        CookingRecipeInventoryMaskEntry const * rules = gCookingRecipeInventoryMaskEntries;
        u16 const utensil_mask = result.utensil_mask;
        do {
            if (rules[row].required_mask & utensil_mask) {
                u16 const & recipe_id = gCookingRecipeInventoryMaskEntries[row].selected_value;
                result.recipe_id = recipe_id;
                break;
            }
            ++row;
        } while (row < last);

        if (result.recipe_id == 0)
            result.recipe_id = rules[last].selected_value;
    }
    return result.recipe_id;
}

extern "C" i16 RecordCookingResult(CookingSceneCore * core, CookingRecipeEvaluation const & evaluation)
{
    if (static_cast<u16>(evaluation.recipe_id - (ITEM_FOOD_FAILED_DISH + 1)) <=
        ITEM_FOOD_FAILED_NOODLES - ITEM_FOOD_FAILED_DISH) {
        if (core->image->cooking_recipes.RecordFailedDish(evaluation.recipe_id))
            ++core->image->event_state.gamecube_link_lou_or_ruby_reward_dialogues_pending;
        return COOKING_RESULT_FAILURE;
    }

    for (i32 index = 0; index < core->recipe_count; ++index) {
        core->image->cooking_recipes.CopyRecipe(&core->stored_recipe, index);
        if (core->prepared_recipe.recipe_id == core->stored_recipe.recipe_id) {
            if (core->stored_recipe.learned)
                break;

            core->image->cooking_recipes.LearnRecipe(&core->prepared_recipe);
            switch (evaluation.recipe_id) {
            case ITEM_FOOD_MAYONNAISE_L + 1:
            case ITEM_FOOD_MISO_SOUP + 1:
            case ITEM_FOOD_GRAPE_JAM + 1:
            case ITEM_FOOD_CHOCOLATE_COOKIES + 1:
                ++core->image->event_state.gamecube_link_lou_or_ruby_reward_dialogues_pending;
                break;
            }
            return COOKING_RESULT_NEW_RECIPE;
        }
    }

    CookingRecipeEvaluation stored_result;
    bool different_recipe = false;
    CookingRecipeRecord remaining = core->stored_recipe;
    for (i32 index = 0; index < COOKING_INGREDIENT_SLOTS; ++index) {
        if (core->prepared_recipe.ingredients[index] != 0) {
            i32 stored_index;
            for (stored_index = 0; stored_index < COOKING_INGREDIENT_SLOTS; ++stored_index) {
                if (core->prepared_recipe.ingredients[index] == remaining.ingredients[stored_index]) {
                    remaining.ingredients[stored_index] = 0;
                    break;
                }
            }
            if (stored_index == COOKING_INGREDIENT_SLOTS) {
                different_recipe = true;
                break;
            }
        }
    }
    for (i32 index = 0; index < COOKING_INGREDIENT_SLOTS; ++index) {
        if (remaining.ingredients[index] != 0) {
            different_recipe = true;
            break;
        }
    }
    if (core->prepared_recipe.utensil_mask != core->stored_recipe.utensil_mask)
        different_recipe = true;
    if (!different_recipe)
        return COOKING_RESULT_SAME_RECIPE;

    EvaluateCookingRecipeWithFallback(core, core->stored_recipe, stored_result);
    i32 const stamina_difference = evaluation.stamina_bonus - stored_result.stamina_bonus;
    i32 const fatigue_difference = evaluation.fatigue_bonus - stored_result.fatigue_bonus;
    u8 stamina_description = 0;
    u8 fatigue_description = 0;

    if (stamina_difference <= -11)
        stamina_description = 0;
    else if (stamina_difference <= -6)
        stamina_description = 1;
    else if (stamina_difference <= -2)
        stamina_description = 2;
    else if (stamina_difference == -1)
        stamina_description = 3;
    else if (stamina_difference == 0)
        stamina_description = 4;
    else if (stamina_difference == 1)
        stamina_description = 5;
    else if (stamina_difference <= 5)
        stamina_description = 6;
    else if (stamina_difference <= 10)
        stamina_description = 7;
    else
        stamina_description = 8;

    if (fatigue_difference <= -11) {
        fatigue_description = 17;
        if (stamina_description == 8)
            fatigue_description = 16;
    } else if (fatigue_difference <= -6) {
        fatigue_description = 15;
        if (stamina_description == 7)
            fatigue_description = 14;
    } else if (fatigue_difference <= -2) {
        fatigue_description = 13;
        if (stamina_description == 6)
            fatigue_description = 12;
    } else if (fatigue_difference == -1) {
        fatigue_description = 11;
        if (stamina_description == 5)
            fatigue_description = 10;
    } else if (fatigue_difference == 0) {
        fatigue_description = 9;
        if (stamina_description == 4)
            fatigue_description = 8;
    } else if (fatigue_difference == 1) {
        fatigue_description = 7;
        if (stamina_description == 3)
            fatigue_description = 6;
    } else if (fatigue_difference <= 5) {
        fatigue_description = 5;
        if (stamina_description == 2)
            fatigue_description = 4;
    } else if (fatigue_difference <= 10) {
        fatigue_description = 3;
        if (stamina_description == 1)
            fatigue_description = 2;
    } else {
        fatigue_description = stamina_description != 0;
    }
    core->text_variables.stamina_description = stamina_description;
    core->text_variables.fatigue_description = fatigue_description;
    return COOKING_RESULT_DIFFERENT_RECIPE;
}

extern "C" i16 ConfirmCookingRecipe(CookingSceneCore * core, u32 use_stored_recipe)
{
    i32 result = 0;
    i8 state = COOKING_COMPARE_FADE_IN;
    EnableHardwareForcedBlank(core);
    core->selection_highlight_palette.Reset();
    if (use_stored_recipe == 0)
        InitializeCookingRecipePanels(core, core->prepared_recipe);
    else
        InitializeCookingRecipePanels(core, core->stored_recipe);
    HardwareDisplayRegisterValue display_value;
    GetHardwareDisplayState(&core->state)->SetBlendControl(display_value = BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&core->state)));
    blend.object->blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&core->state)->Append(blend.object);
    core->dialogue_phase = COOKING_DIALOGUE_CLOSED;
    bool finished = false;
    do {
        UpdateHardwareFrame(core);
        UpdateHardwareInput(&core->state);
        switch (state) {
        case COOKING_COMPARE_FADE_IN:
            if (!blend.IsQueued()) {
                if (use_stored_recipe == 0)
                    core->dialogue_id = COOKING_DIALOGUE_PREPARED_RECIPE;
                else
                    core->dialogue_id = COOKING_DIALOGUE_STORED_RECIPE;
                core->dialogue_phase = COOKING_DIALOGUE_OPENING;
                state = COOKING_COMPARE_CHOOSE;
            }
            break;
        case COOKING_COMPARE_CHOOSE:
            if (core->dialogue_phase == COOKING_DIALOGUE_CLOSED) {
                switch (static_cast<i8>(core->dialogue_choice)) {
                case COOKING_CHOICE_REPLACE:
                    core->image->cooking_recipes.LearnRecipe(&core->prepared_recipe);
                    result = -1;
                    state = COOKING_COMPARE_FADE_OUT;
                    break;
                case COOKING_CHOICE_KEEP:
                    result = -1;
                    state = COOKING_COMPARE_FADE_OUT;
                    break;
                case COOKING_CHOICE_SWITCH_RECIPE:
                    result = 1;
                    state = COOKING_COMPARE_FADE_OUT;
                    break;
                }
            }
            break;
        case COOKING_COMPARE_FADE_OUT:
            SetUiWindowText(&core->ui, gText_Cooking_Recipe_PageBreak);
            blend.object->blend.End(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
            GetHardwareCommandList(&core->state)->Append(blend.object);
            state = COOKING_COMPARE_WAIT_FOR_EXIT;
            break;
        case COOKING_COMPARE_WAIT_FOR_EXIT:
            if (!blend.IsQueued())
                finished = true;
            break;
        }
        if (use_stored_recipe == 0)
            RenderCookingSelectionMarkers(core, core->prepared_recipe.utensil_mask, core->available_ingredients_mask, 0);
        else
            RenderCookingSelectionMarkers(core, core->stored_recipe.utensil_mask, core->available_ingredients_mask, 0);
        core->Update();
        UpdateCookingDialogue(core);
    } while (!finished);
    core->selection_highlight_palette.Clear();
    return result;
}

extern "C" void UpdateCookingDialogue(CookingSceneCore * core)
{
    switch (core->ui_update_state) {
    case UI_WINDOW_HIDDEN:
    case UI_WINDOW_OPENING:
    case UI_WINDOW_CLOSING:
    case UI_WINDOW_PRINTING:
    case UI_WINDOW_WAITING:
    case UI_WINDOW_CHOICES:
    default:
        break;
    case UI_WINDOW_READY:
        if (core->dialogue_phase == COOKING_DIALOGUE_OPENING) {
            core->dialogue_phase = COOKING_DIALOGUE_SHOW;
        } else if (core->dialogue_phase == COOKING_DIALOGUE_WAIT_FOR_CLOSE) {
            core->dialogue_phase = COOKING_DIALOGUE_CLOSED;
        } else if (core->dialogue_phase == COOKING_DIALOGUE_WAIT_FOR_CHOICE) {
            u32 choice = core->ui.GetChoiceResult();
            core->dialogue_phase = COOKING_DIALOGUE_SHOW;
            switch (core->dialogue_id) {
            case COOKING_DIALOGUE_FOLLOW_RECIPE:
            case COOKING_DIALOGUE_MISSING_INGREDIENTS:
            case COOKING_DIALOGUE_CONFIRM_INGREDIENTS:
            case COOKING_DIALOGUE_PREPARED_RECIPE:
            case COOKING_DIALOGUE_STORED_RECIPE:
                if (choice == CHOICE_OPTION_1)
                    core->dialogue_choice = 0;
                else if (choice == CHOICE_OPTION_2)
                    core->dialogue_choice = 1;
                else if (choice == CHOICE_OPTION_3)
                    core->dialogue_choice = 2;
                core->dialogue_phase = COOKING_DIALOGUE_WAIT_FOR_CLOSE;
                break;
            }
        } else if (core->dialogue_phase == COOKING_DIALOGUE_SHOW) {
            core->dialogue_phase = COOKING_DIALOGUE_WAIT_FOR_CLOSE;
            switch (core->dialogue_id) {
            case COOKING_DIALOGUE_FOLLOW_RECIPE:
                SetUiWindowChoices(&core->ui, gText_Cooking_FollowRecipe,
                    gText_Cooking_ImproviseRecipe, gText_Cooking_MakeAnotherRecipe,
                    nullptr, nullptr, nullptr, nullptr);
                core->dialogue_phase = COOKING_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case COOKING_DIALOGUE_MISSING_INGREDIENTS:
                SetUiWindowPromptChoices(&core->ui, gText_Cooking_NotEnoughIngredients,
                    gText_Cooking_ImproviseRecipe,
                    gText_Cooking_MakeAnotherRecipe, nullptr, nullptr, nullptr);
                core->dialogue_phase = COOKING_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case COOKING_DIALOGUE_CONFIRM_INGREDIENTS:
                SetUiWindowChoices(&core->ui, gText_Cooking_UseTheseIngredients,
                    gText_Cooking_RestartIngredients, gText_Cooking_RestartUtensils,
                    nullptr, nullptr, nullptr, nullptr);
                core->dialogue_phase = COOKING_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case COOKING_DIALOGUE_FAILURE: {
                char const * text = gText_Cooking_ResultFailure;
                UiStateOwner & ui = core->ui;
                EnableUiWindowSounds(ui, UI_SOUND_TEXT);
                SetUiWindowTextWithVariables(&core->ui, text, &core->text_variables);
                break;
            }
            case COOKING_DIALOGUE_NEW_RECIPE: {
                char const * text = gText_Cooking_ResultSuccessNewRecipe;
                UiStateOwner & ui = core->ui;
                EnableUiWindowSounds(ui, UI_SOUND_TEXT);
                SetUiWindowTextWithVariables(&core->ui, text, &core->text_variables);
                break;
            }
            case COOKING_DIALOGUE_SUCCESS: {
                char const * text = gText_Cooking_ResultSuccess;
                UiStateOwner & ui = core->ui;
                EnableUiWindowSounds(ui, UI_SOUND_TEXT);
                SetUiWindowTextWithVariables(&core->ui, text, &core->text_variables);
                break;
            }
            case COOKING_DIALOGUE_SUCCESS_BEFORE_COMPARISON: {
                char const * text = gText_Cooking_ResultSuccess;
                UiStateOwner & ui = core->ui;
                EnableUiWindowSounds(ui, UI_SOUND_TEXT);
                SetUiWindowTextWithVariables(&core->ui, text, &core->text_variables);
                core->dialogue_phase = COOKING_DIALOGUE_SHOW;
                core->dialogue_id = COOKING_DIALOGUE_COMPARISON;
                break;
            }
            case COOKING_DIALOGUE_COMPARISON: {
                char const * text = gText_Cooking_ResultComparison;
                UiStateOwner & ui = core->ui;
                EnableUiWindowSounds(ui, UI_SOUND_TEXT);
                SetUiWindowTextWithVariables(&core->ui, text, &core->text_variables);
                break;
            }
            case COOKING_DIALOGUE_PREPARED_RECIPE:
                SetUiWindowChoices(&core->ui, gText_Cooking_Recipe_MakeThis,
                    gText_Cooking_Recipe_LeaveAsIs,
                    gText_Cooking_Recipe_ViewCurrent, nullptr, nullptr, nullptr, nullptr);
                core->dialogue_phase = COOKING_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case COOKING_DIALOGUE_STORED_RECIPE:
#if defined(UNIFY_REGIONS) || defined(LANGUAGE_JP)
                SetUiWindowChoices(&core->ui, gText_Cooking_Recipe_Rewrite,
                    gText_Cooking_Recipe_LeaveAsIs_2,
                    gText_Cooking_Recipe_ViewNew, nullptr, nullptr, nullptr, nullptr);
#elif defined(LANGUAGE_US)
                SetUiWindowChoices(&core->ui, gText_Cooking_Recipe_MakeThis,
                    gText_Cooking_Recipe_LeaveAsIs,
                    gText_Cooking_Recipe_ViewCurrent, nullptr, nullptr, nullptr, nullptr);
#endif
                core->dialogue_phase = COOKING_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case COOKING_DIALOGUE_INGREDIENTS_REQUIRED: {
                char const * text = gText_Cooking_Recipe_IngredientsRequired;
                UiStateOwner & ui = core->ui;
                DisableUiWindowSounds(ui, UI_SOUND_TEXT);
                SetUiWindowTextAtSpeedWithVariables(&core->ui,
                    text, 0, nullptr);
                break;
            }
            }
        }
        break;
    }
}

#ifdef UNIFY_REGIONS
// OBJ columns are stored in sprite order, with the bottom tiles following each top row.
static void DrawCookingLabel(u32 first_tile, u32 columns, char const * text)
{
    FillHardwareDma3(0, OBJ_VRAM_TILES[first_tile], columns * 2 * TILE_SIZE_4BPP);
    u32 column = 0;
    u32 code = 0;
    while (*text && column < columns) {
        code = (code << 8) | static_cast<u8>(*text++);
        UiTextTileBuffer<2> glyph;
        glyph.Clear();
        UiTextTileDimensions size(2, 2);
        u32 width = DrawCharacterGlyphTo2DGfxBufferExt(size.Pack(), glyph.tiles, 0, 0, code, 0, 1);
        if (!width)
            continue;
        if (column + width > columns)
            break;
        for (u32 half = 0; half < width; ++half, ++column) {
            u32 tile = first_tile + column / MENU_TEXT_TILE_WIDTH * MENU_TEXT_TILE_WIDTH * 2
                + column % MENU_TEXT_TILE_WIDTH;
            CopyHardwareDma3(glyph.tiles + half * FONT_TILE_ROWS, OBJ_VRAM_TILES[tile], TILE_SIZE_4BPP);
            CopyHardwareDma3(glyph.tiles + (half + 2) * FONT_TILE_ROWS,
                OBJ_VRAM_TILES[tile + MENU_TEXT_TILE_WIDTH], TILE_SIZE_4BPP);
        }
        code = 0;
    }
}
#endif

extern "C" void InitializeCookingRecipeBookDisplay(CookingSceneCore * core)
{
    // The register writes and the Shift-JIS pair use the same aligned two-byte slot.
    u16 staged;
    u16 blank;

    STAGE_DISPLAY_REGISTER(&core->state, staged, background_scroll[1][0], 0);
    STAGE_DISPLAY_REGISTER(&core->state, staged, background_scroll[1][1], 0);
    STAGE_DISPLAY_REGISTER(&core->state, staged, background_scroll[2][0], 0);
    STAGE_DISPLAY_REGISTER(&core->state, staged, background_scroll[2][1], 0);
    STAGE_DISPLAY_REGISTER(&core->state, staged, background_scroll[3][0], 0);
    STAGE_DISPLAY_REGISTER(&core->state, staged, background_scroll[3][1], 0);

    FillHardwareDma3(0, BG_VRAM_DATA->bytes, 0x8000);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[28], BG_SCREEN_SIZE);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);

    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    staged = DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON
        | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP;
    blank = 0;
    u16 & control = display->registers.control.dispcnt;
    control = staged;
    STAGE_DISPLAY_REGISTER(&core->state, staged, background_control[3],
        BGCNT_PRIORITY(3) | BGCNT_MOSAIC | BGCNT_SCREENBASE(28));
    STAGE_DISPLAY_REGISTER(&core->state, staged, background_control[2],
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(31));
    STAGE_DISPLAY_REGISTER(&core->state, staged, background_control[1],
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));

    CopyHardwareDma3(gUiSharedTiles, BG_VRAM_DATA->bytes, gUiSharedTileByteCount);
    FillHardwareDma3(0x00030003, BG_SCREEN_BLOCKS[28], BG_SCREEN_SIZE);
    DrawUiTextWindowBorder(BG_SCREEN_BLOCKS[31], 0, 0, 32, 3, blank, blank);
    CopyHardwareDma3(gUiSharedPalette, BG_PLTT_BANKS[0], PLTT_SIZE_4BPP);
    BG_PLTT_BANKS[2][0] = RGB(0, 31, 0);
    BG_PLTT_BANKS[2][1] = blank;
    BG_PLTT_BANKS[2][2] = RGB(24, 16, 16);
    FillHardwareDma3(~0u, core->tilemap, sizeof(core->tilemap));
    u16 tile = 0x2000 | COOKING_RECIPE_LABEL_FIRST_TILE;
    for (i32 row = 0; row < COOKING_RECIPES_PER_PAGE; ++row) {
        for (i32 column = 0; column < 20; ++column) {
            core->tilemap[row * 2 + 4][column + 2] = tile + column;
            core->tilemap[row * 2 + 5][column + 2] = tile + 20 + column;
        }
        tile += 40;
    }
    CopyHardwareDma3(core->tilemap, BG_SCREEN_BLOCKS[30], sizeof(core->tilemap));
    CopyHardwareDma3(gUiNumberGlyphTiles, OBJ_VRAM_TILES[core->page_glyph_tiles.GetTileIndex()], 448);
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    group = core->previous_page.resource.GetGroupData();
    {
        IndexedResourcePaletteBank const * source = group.palettes.GetData();
        void * destination = OBJ_PLTT_BANKS[core->page_arrow_palette.GetIndex()];
        CopyHardwareDma3(source, destination, group.palettes.GetByteCount());
    }
    group = core->hand_cursor_archive.GetGroupData(0);
    {
        IndexedResourcePaletteBank const * source = group.palettes.GetData();
        void * destination = OBJ_PLTT_BANKS[core->hand_cursor_palette.GetIndex()];
        CopyHardwareDma3(source, destination, group.palettes.GetByteCount());
    }
    {
        IndexedResourceTileUnit const * source = group.tiles.GetData();
        void * destination = OBJ_VRAM_TILES[core->hand_cursor_tiles.GetTileIndex()];
        CopyHardwareDma3(source, destination, group.tiles.GetByteCount());
    }
#ifdef UNIFY_REGIONS
    DrawCookingLabel(core->label_tiles.GetTileIndex(), 22, gText_Cooking_Recipe_ListTitle);
#else
    FillHardwareDma3(0, OBJ_VRAM_TILES[core->label_tiles.GetTileIndex()], 1792);
    UiSpriteGlyphBuffer glyph;
#if defined(REGION_JP)
    for (i32 i = 0; i < 11; ++i) {
        u8 const first = gText_Cooking_Recipe_ListTitle[i * 2];
        u8 * const pair = reinterpret_cast<u8 *>(&staged);
        pair[0] = first;
        if (pair[0] != 0) {
            pair[1] = gText_Cooking_Recipe_ListTitle[i * 2 + 1];
            i32 origin = 0;
            glyph.Clear();
            // Reload the lead byte after clearing the glyph buffer.
            u8 const volatile & lead = pair[0];
            u32 const high = lead << 8;
            glyph.DrawCharacterExt(origin, origin, pair[1] | high, 0, 1);
            CopyHardwareDma3(glyph.TileData(),
                OBJ_VRAM_TILES[core->label_tiles.GetTileIndex() + i * 4],
                glyph.TileBytes());
        }
    }
#elif defined(REGION_US)
    for (i32 index = 0; index < 22; ++index) {
        u8 character =
                gText_Cooking_Recipe_ListTitle[index];
        if (character != 0) {
            glyph.Clear();
            glyph.DrawCharacterExt(0, 0, character, 0, 1);
            CopyHardwareDma3(glyph.TileData(),
                OBJ_VRAM_TILES[core->label_tiles.GetTileIndex() + index * 2], glyph.TileBytes());
        }
    }
#endif
#endif
    OBJ_PLTT_BANKS[core->label_palette.GetIndex()][0] = RGB(0, 31, 0);
    OBJ_PLTT_BANKS[core->label_palette.GetIndex()][1] = 0;
    OBJ_PLTT_BANKS[core->label_palette.GetIndex()][2] = RGB(24, 16, 16);
}

extern "C" void RenderCookingRecipeBook(CookingSceneCore * core)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    HardwareSpriteOamRecord title;
    HardwareSpriteOamRecord page;
    title.affine_mode = ST_OAM_AFFINE_NONE;
    title.object_mode = ST_OAM_OBJ_NORMAL;
    title.mosaic = 1;
    title.color_mode = ST_OAM_4BPP;
    title.shape = MENU_TEXT_SHAPE;
    title.affine_index_low = 0;
    title.horizontal_flip = 0;
    title.vertical_flip = 0;
    title.size = MENU_TEXT_SIZE;
    title.palette_bank = static_cast<u16>(core->label_palette.GetIndex());
    title.affine_coefficient = 0;
    title.priority = 1;
    title.y = 4;
    for (i32 i = 0; i < 22 / MENU_TEXT_TILE_WIDTH; ++i) {
        title.x = i * (MENU_TEXT_TILE_WIDTH * 8) + 8;
        title.tile_index = core->label_tiles.GetTileIndex() + i * (MENU_TEXT_TILE_WIDTH * 2);
        GetHardwareSpriteBuffer(&core->state)->AppendSprite(title);
    }
    page.affine_mode = ST_OAM_AFFINE_NONE;
    page.object_mode = ST_OAM_OBJ_NORMAL;
    page.mosaic = 1;
    page.color_mode = ST_OAM_4BPP;
    page.shape = ST_OAM_SQUARE;
    page.affine_index_low = 0;
    page.horizontal_flip = 0;
    page.vertical_flip = 0;
    page.size = ST_OAM_SIZE_0;
    // The folded high half keeps page and title records in separate Thumb registers.
    page.palette_bank = static_cast<u16>(core->label_palette.GetIndex()
        + (static_cast<u16>(core->page_glyphs[1]) >> 16));
    page.affine_coefficient = 0;
    page.priority = 1;
    page.y = 12;
    for (i32 i = 0; i < static_cast<i32>(ARRAY_COUNT(core->page_glyphs)); ++i) {
        page.x = i * 8 + 192;
        page.tile_index = core->page_glyphs[i] + core->page_glyph_tiles.GetTileIndex();
        GetHardwareSpriteBuffer(&core->state)->AppendSprite(page);
    }

    core->previous_page.update_result = UpdateIndexedResourceHandle(&core->previous_page.resource);
    group = core->previous_page.resource.GetGroupData();
    parameters = core->previous_page.parameters;
    parameters.x = 0;
    parameters.y = 8;
    parameters.tile_offset = core->page_arrow_tiles.GetTileIndex();
    parameters.palette_offset = core->page_arrow_palette.GetIndex();
    parameters.priority = 1;
    parameters.mosaic = 1;
    if (core->previous_page.update_result.flags.group_changed) {
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), group.tiles.GetData(),
            OBJ_VRAM_TILES[core->page_arrow_tiles.GetTileIndex()], group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);

    core->next_page.update_result = UpdateIndexedResourceHandle(&core->next_page.resource);
    group = core->next_page.resource.GetGroupData();
    parameters = core->next_page.parameters;
    parameters.x = 232;
    parameters.y = 8;
    parameters.tile_offset = core->page_arrow_tiles.GetTileIndex() + 2;
    parameters.palette_offset = core->page_arrow_palette.GetIndex();
    parameters.priority = 1;
    parameters.mosaic = 1;
    if (core->next_page.update_result.flags.group_changed) {
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), group.tiles.GetData(),
            OBJ_VRAM_TILES[core->page_arrow_tiles.GetTileIndex() + 2], group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    RenderCookingCursor(core);
}

extern "C" void InitializeCookingRecipePanels(CookingSceneCore * core, CookingRecipeRecord const & recipe)
{
    InitializeGameMenuDisplay(core);
    core->left_panel = nullptr;
    core->left_panel = new GameMenuTilemapPanel(
        GetHardwareDmaQueue(&core->state),
        GetHardwareCommandList(&core->state),
        8, gText_Cooking_Recipe_Utensils, false);
    core->left_panel->DrawFrame();
    for (i32 i = 0; i < COOKING_UTENSIL_ICON_COUNT; ++i) {
        if ((core->owned_utensils >> i) & 1) {
            core->left_panel->SetCellIcon(i,
                &gCommonIndexedResourceArchive,
                gCookingRecipeUtensilIconIds[i], 1);
        }
    }
    core->right_panel = nullptr;
    core->right_panel = new GameMenuSpritePanel(
        GetHardwareDmaQueue(&core->state),
        GetHardwareCommandList(&core->state),
        8, gText_Cooking_Recipe_Ingredients, false);
    core->right_panel->DrawFrame();
    RucksackItem item;
    core->has_missing_ingredients = 0;
    core->available_ingredients_mask = 0;
    for (i32 i = 0; i < COOKING_INGREDIENT_SLOTS; ++i) {
        if (recipe.ingredients[i] != 0) {
            u16 icon;
            if (recipe.ingredients[i] <= ITEM_FOOD_NONE) {
                item = RucksackItem(Food(recipe.ingredients[i] - 1));
                icon = Food(recipe.ingredients[i] - 1).GetIconId();
            } else {
                item = RucksackItem(Article(recipe.ingredients[i] - COOKING_ARTICLE_BASE));
                icon = Article(recipe.ingredients[i] - COOKING_ARTICLE_BASE).GetIconId();
            }
            core->right_panel->SetCellIcon(i,
                &gCommonIndexedResourceArchive,
                icon, 1);
            core->ingredients[i] = item;
            if (SelectMatchingCookingIngredients(core, item) != -1)
                core->available_ingredients_mask |= 1 << i;
            else
                core->has_missing_ingredients = 1;
        } else {
            core->ingredients[i] = RucksackItem();
        }
    }
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    group = ResolveIndexedResourceGroup(&core->selection_highlight_archive, 1);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[core->selection_highlight_palette.GetIndex()],
        group.palettes.GetByteCount());
}

extern "C" void InitializeCookingUtensilSelection(CookingSceneCore * core, CookingRecipeRecord const &)
{
    // Keep the scene pointer in a low Thumb register across the US glyph loop.
    do {
        InitializeGameMenuDisplay(core);
    } while (0);
    core->left_panel = nullptr;
    core->left_panel = new GameMenuTilemapPanel(
        GetHardwareDmaQueue(&core->state),
        GetHardwareCommandList(&core->state),
        8, gText_Cooking_Recipe_Utensils, false);
    core->left_panel->DrawFrame();
    for (i32 i = 0; i < COOKING_UTENSIL_ICON_COUNT; ++i) {
        if ((core->owned_utensils >> i) & 1) {
            core->left_panel->SetCellIcon(i,
                &gCommonIndexedResourceArchive,
                gCookingRecipeUtensilIconIds[i], 1);
        }
    }
    core->right_panel = nullptr;
    {
        IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
        group = ResolveIndexedResourceGroup(&core->selection_highlight_archive, 1);
        CopyHardwareDma3(group.palettes.GetData(),
            OBJ_PLTT_BANKS[core->selection_highlight_palette.GetIndex()],
            group.palettes.GetByteCount());
        group = core->hand_cursor_archive.GetGroupData(0);
        CopyHardwareDma3(group.palettes.GetData(),
            OBJ_PLTT_BANKS[core->hand_cursor_palette.GetIndex()],
            group.palettes.GetByteCount());
        CopyHardwareDma3(group.tiles.GetData(),
            OBJ_VRAM_TILES[core->hand_cursor_tiles.GetTileIndex()],
            group.tiles.GetByteCount());
    }
#ifdef UNIFY_REGIONS
    for (u32 row = 0; row < COOKING_SEASONING_COUNT; ++row)
        DrawCookingLabel(core->label_tiles.GetTileIndex() + row * CookingSeasoningNameRow::TileCount,
            CookingSeasoningNameRow::TileWidth,
            gText_Cooking_Recipe_SelectionNames[row + COOKING_FIRST_SEASONING_LABEL]);
#else
    i32 row;
    FillHardwareDma3(0,
        OBJ_VRAM_TILES[core->label_tiles.GetTileIndex()], 1792);
    UiSpriteGlyphBuffer glyph;
#if defined(LANGUAGE_JP)
    for (row = 0; row < COOKING_SEASONING_COUNT; ++row) {
        for (i32 column = 0; column < COOKING_SEASONING_SPRITES_PER_ROW; ++column) {
            u8 character[2];
            character[0] =
                gText_Cooking_Recipe_SelectionNames[row + COOKING_FIRST_SEASONING_LABEL][column * 2];
            character[1] =
                gText_Cooking_Recipe_SelectionNames[row + COOKING_FIRST_SEASONING_LABEL][column * 2 + 1];
            glyph.Clear();
            u32 lead = character[0] << 8;
            glyph.DrawCharacterExt(0, 0, character[1] | lead, 0, 1);
            CopyHardwareDma3(glyph.TileData(),
                OBJ_VRAM_TILES[core->label_tiles.GetTileIndex()
                    + row * CookingSeasoningNameRow::TileCount + column * UiSpriteGlyphBuffer::TileCount],
                glyph.TileBytes());
        }
    }
#elif defined(LANGUAGE_US)
    for (row = 0; row < COOKING_SEASONING_COUNT;) {
        i32 next_row;
        for (i32 column = 0; column < COOKING_SEASONING_SPRITES_PER_ROW; ++column) {
            u8 character =
                gText_Cooking_Recipe_StorageHeader.selection_names[row + COOKING_FIRST_SEASONING_LABEL][column];
            glyph.Clear();
            glyph.DrawCharacterExt(0, 0, character, 0, 1);
            CopyHardwareDma3(glyph.TileData(),
                OBJ_VRAM_TILES[core->label_tiles.GetTileIndex()
                    + row * CookingSeasoningNameRow::TileCount + column * UiSpriteGlyphBuffer::TileCount],
                glyph.TileBytes());
            next_row = row + 1;
        }
        row = next_row;
    }
#endif
#endif
    static_cast<volatile u16 &>(OBJ_PLTT_BANKS[core->label_palette.GetIndex()][0]) = RGB(0, 31, 0);
    static_cast<volatile u16 &>(OBJ_PLTT_BANKS[core->label_palette.GetIndex()][1]) = 0;
    static_cast<volatile u16 &>(OBJ_PLTT_BANKS[core->label_palette.GetIndex()][2]) = RGB(24, 16, 16);
}

extern "C" void RenderCookingCursorAndSeasoningNames(CookingSceneCore * core, u8 show_seasonings)
{
    RenderCookingCursor(core);
    if (show_seasonings == 1) {
        HardwareSpriteOamRecord attributes;
        attributes.affine_mode = ST_OAM_AFFINE_NONE;
        attributes.object_mode = ST_OAM_OBJ_NORMAL;
        attributes.mosaic = 1;
        attributes.color_mode = ST_OAM_4BPP;
        attributes.shape = MENU_TEXT_SHAPE;
        attributes.affine_index_low = 0;
        attributes.horizontal_flip = 0;
        attributes.vertical_flip = 0;
        attributes.size = MENU_TEXT_SIZE;
        attributes.palette_bank = core->label_palette.GetIndex();
        attributes.affine_coefficient = 0;
        attributes.priority = 1;
        for (i32 row = 0; row < COOKING_SEASONING_COUNT; ++row) {
            for (i32 column = 0; column < COOKING_SEASONING_SPRITES_PER_ROW; ++column) {
                attributes.x = 152 + column * (CookingSeasoningSprite::TileWidth * 8);
                attributes.y = 16 + row * 16;
                attributes.tile_index = core->label_tiles.GetTileIndex() +
                    (row * CookingSeasoningNameRow::TileCount + column * CookingSeasoningSprite::TileCount);
                GetHardwareSpriteBuffer(&core->state)->AppendSprite(attributes);
            }
        }
    }
}

extern "C" void RenderCookingSelectionMarkers(CookingSceneCore * core,
    u16 utensils, u16 ingredients, u8 seasoning_page)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    core->selection_marks.update_result = UpdateIndexedResourceHandle(&core->selection_marks.resource);
    group = core->selection_marks.resource.GetGroupData();
    parameters = core->selection_marks.parameters;
    parameters.tile_offset = core->selection_highlight_tiles.GetTileIndex();
    parameters.palette_offset = core->selection_highlight_palette.GetIndex();
    parameters.priority = 2;
    parameters.mosaic = 1;
    if (core->selection_marks.update_result.flags.group_changed && group.tiles.GetByteCount() != 0) {
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), group.tiles.GetData(),
            OBJ_VRAM_TILES[core->selection_highlight_tiles.GetTileIndex()], group.tiles.GetByteCount());
    }
    for (i32 i = 0; i < COOKING_SEASONING_SLOT;) {
        u32 selected = (utensils >> i) & 1;
        i32 next = i + 1;
        if (selected != 0) {
            // The folded high half keeps the grid base after the sprite parameters in Thumb code.
            u32 bias = static_cast<u16>(parameters.x) >> 16;
            MenuGridPosition const * grid = gMenuGridPositions;
            MenuGridPosition const & cell = grid[next + bias];
            parameters.x = cell.x + 8;
            parameters.y = cell.y;
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                group.sprites.Data(), group.sprites.Count(), &parameters);
        }
        i = next;
    }
    if (utensils & COOKING_UTENSIL_SEASONING_SET) {
        parameters.x = gMenuGridPositions[COOKING_SEASONING_SLOT + 1].x + 8;
        parameters.y = gMenuGridPositions[COOKING_SEASONING_SLOT + 1].y;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
    }
    if (seasoning_page != 1) {
        for (i32 i = 0; i < COOKING_INGREDIENT_SLOTS;) {
            u32 selected = (ingredients >> i) & 1;
            i32 next = i + 1;
            if (selected != 0) {
                // The folded high half keeps the grid base after the sprite parameters in Thumb code.
                u32 bias = static_cast<u16>(parameters.x) >> 16;
                MenuGridPosition const * grid = gMenuGridPositions;
                MenuGridPosition const & cell = grid[next + bias];
                parameters.x = cell.x + 128;
                parameters.y = cell.y;
                DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                    group.sprites.Data(), group.sprites.Count(), &parameters);
            }
            i = next;
        }
    }
    if (seasoning_page == 1) {
        core->seasoning_marks.update_result = UpdateIndexedResourceHandle(&core->seasoning_marks.resource);
        group = core->seasoning_marks.resource.GetGroupData();
        parameters = core->seasoning_marks.parameters;
        parameters.tile_offset = core->seasoning_mark_tiles.GetTileIndex();
        parameters.palette_offset = core->selection_highlight_palette.GetIndex();
        parameters.priority = 2;
        parameters.mosaic = 1;
        if (core->seasoning_marks.update_result.flags.group_changed && group.tiles.GetByteCount() != 0) {
            QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), group.tiles.GetData(),
                OBJ_VRAM_TILES[core->seasoning_mark_tiles.GetTileIndex()], group.tiles.GetByteCount());
        }
        for (i32 i = 0; i < COOKING_SEASONING_COUNT; ++i) {
            if ((utensils >> (i + COOKING_SEASONING_FIRST_BIT)) & 1) {
                parameters.x = 144;
                parameters.y = i * 16 + 16;
                DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                    group.sprites.Data(), group.sprites.Count(), &parameters);
            }
        }
    }
}

extern "C" void InitializeCookingIngredientSelection(CookingSceneCore * core)
{
    InitializeGameMenuDisplay(core);
    core->left_panel = nullptr;
    core->left_panel = new GameMenuTilemapPanel(
        GetHardwareDmaQueue(&core->state),
        GetHardwareCommandList(&core->state),
#if defined(UNIFY_REGIONS) || defined(LANGUAGE_JP)
        8, gText_Cooking_Recipe_UseIngredients, false);
#elif defined(LANGUAGE_US)
        8, gText_Cooking_Recipe_Ingredients, false);
#endif
    core->left_panel->DrawFrame();
    for (i32 i = 0; i < COOKING_INGREDIENT_SLOTS; ++i) {
        RucksackItem const & item = core->ingredients[i];
        if (!item.IsEmpty()) {
            u16 icon;
            if (item.GetKind() == RucksackItem::KIND_FOOD)
                icon = item.GetFood().GetIconId();
            else
                icon = item.GetArticle().GetIconId();
            core->left_panel->SetCellIcon(i,
                &gCommonIndexedResourceArchive,
                icon, 1);
        }
    }
    core->right_panel = nullptr;
    core->right_panel = new GameMenuSpritePanel(
        GetHardwareDmaQueue(&core->state),
        GetHardwareCommandList(&core->state),
        8, gText_Cooking_Recipe_Empty, false);
    core->right_panel->DrawFrame();
    CopyHardwareDma3(gUiNumberGlyphTiles,
        OBJ_VRAM_TILES[core->page_glyph_tiles.GetTileIndex()], 448);
    {
        IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
        group = core->scroll_up.resource.GetGroupData();
        CopyHardwareDma3(group.palettes.GetData(),
            OBJ_PLTT_BANKS[core->page_arrow_palette.GetIndex()],
            group.palettes.GetByteCount());
        group = ResolveIndexedResourceGroup(&core->selection_highlight_archive, 1);
        CopyHardwareDma3(group.palettes.GetData(),
            OBJ_PLTT_BANKS[core->selection_highlight_palette.GetIndex()],
            group.palettes.GetByteCount());
        group = core->hand_cursor_archive.GetGroupData(0);
        CopyHardwareDma3(group.palettes.GetData(),
            OBJ_PLTT_BANKS[core->hand_cursor_palette.GetIndex()],
            group.palettes.GetByteCount());
        CopyHardwareDma3(group.tiles.GetData(),
            OBJ_VRAM_TILES[core->hand_cursor_tiles.GetTileIndex()],
            group.tiles.GetByteCount());
    }
#ifdef UNIFY_REGIONS
    u32 first_tile = core->label_tiles.GetTileIndex();
    DrawCookingLabel(first_tile, 6, gText_Cooking_Recipe_StorageItems);
    DrawCookingLabel(first_tile + 12, 12, gText_Cooking_Recipe_StorageFridge);
#else
    FillHardwareDma3(0,
        OBJ_VRAM_TILES[core->label_tiles.GetTileIndex()], 1792);
    UiSpriteGlyphBuffer glyph;
#if defined(REGION_JP)
    u8 character[2];
    for (i32 i = 0; i < 11; ++i) {
        character[0] =
                gText_Cooking_Recipe_StorageHeader[i * 2];
        if (character[0] != 0) {
            character[1] =
                gText_Cooking_Recipe_StorageHeader[i * 2 + 1];
            glyph.Clear();
            // Reload the lead byte after clearing the glyph buffer.
            u8 const volatile & lead = character[0];
            u32 const high = lead << 8;
            glyph.DrawCharacterExt(0, 0, character[1] | high, 0, 1);
            CopyHardwareDma3(glyph.TileData(),
                OBJ_VRAM_TILES[core->label_tiles.GetTileIndex() + i * 4],
                glyph.TileBytes());
        }
    }
#elif defined(REGION_US)
    // The 17 heading cells include the first four bytes of the blank selection row.
    for (i32 i = 0; i < 17; ++i) {
        u32 character = reinterpret_cast<u8 const *>(&gText_Cooking_Recipe_StorageHeader)[i];
        if (character != 0) {
            glyph.Clear();
            glyph.DrawCharacterExt(0, 0, character, 0, 1);
            CopyHardwareDma3(glyph.TileData(),
                OBJ_VRAM_TILES[core->label_tiles.GetTileIndex() + i * 2],
                glyph.TileBytes());
        }
    }
#endif
#endif
    static_cast<volatile u16 &>(OBJ_PLTT_BANKS[core->label_palette.GetIndex()][0]) = RGB(0, 31, 0);
    static_cast<volatile u16 &>(OBJ_PLTT_BANKS[core->label_palette.GetIndex()][1]) = 0;
    static_cast<volatile u16 &>(OBJ_PLTT_BANKS[core->label_palette.GetIndex()][2]) = RGB(24, 16, 16);
    FillHardwareDma3(0x00030003, core->tilemap, 768);
    for (i32 selection = 0; selection < COOKING_STORAGE_PAGE_SIZE;) {
        ++selection;
        MenuGridPosition const * grid = gMenuGridTilePositions;
        MenuGridPosition const & cell = grid[selection];
        u32 x = cell.x;
        u32 y = cell.y;
        for (i32 row = 0; row < 2; ++row) {
            core->tilemap[y + row][x] = COOKING_INGREDIENT_SLOT_TILE;
            core->tilemap[y + row][x + 1] = COOKING_INGREDIENT_SLOT_TILE;
        }
        // The zero high half keeps the loop indexed instead of advancing a grid pointer.
        selection += static_cast<u16>(selection) >> 16;
    }
    u16 left_tile = 8;
    u16 * border = &core->tilemap[0][14];
    u16 right_tile = 2;
    for (i32 row = 11; row >= 0; --row) {
        border[0] = left_tile;
        border[1] = right_tile;
        border += 32;
    }
}

extern "C" void RenderCookingIngredientSelection(CookingSceneCore * core)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    RenderCookingCursor(core);
    u8 first = core->page_glyphs[0];
    i32 heading_offset = 0;
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
    if (first != 0)
        heading_offset = 12;
#elif defined(REGION_US)
    if (first == 0)
        heading_offset = 24;
#endif
    HardwareSpriteOamRecord title;
    title.affine_mode = ST_OAM_AFFINE_NONE;
    title.object_mode = ST_OAM_OBJ_NORMAL;
    title.mosaic = 1;
    title.color_mode = ST_OAM_4BPP;
    title.shape = MENU_TEXT_SHAPE;
    title.affine_index_low = 0;
    title.horizontal_flip = 0;
    title.vertical_flip = 0;
    title.size = MENU_TEXT_SIZE;
    title.palette_bank = static_cast<u16>(core->label_palette.GetIndex());
    title.affine_coefficient = 0;
    title.priority = 1;
    title.y = 0;
#ifdef UNIFY_REGIONS
    u32 columns = first ? 12 : 6;
    for (u32 i = 0; i < columns; i += MENU_TEXT_TILE_WIDTH) {
        title.x = (first ? 136 : 184) + i * 8;
        title.tile_index = core->label_tiles.GetTileIndex() + heading_offset + i * 2;
        GetHardwareSpriteBuffer(&core->state)->AppendSprite(title);
    }
#elif defined(REGION_JP)
    for (i32 i = 0; i < 3; ++i) {
        title.x = i * 16 + 184;
        title.tile_index = core->label_tiles.GetTileIndex() + i * 4 + heading_offset;
        GetHardwareSpriteBuffer(&core->state)->AppendSprite(title);
    }
#elif defined(REGION_US)
    if (heading_offset != 0) {
        for (i32 i = 0; i < 4; ++i) {
            title.x = i * 8 + 184;
            title.tile_index = core->label_tiles.GetTileIndex() + i * 2 + heading_offset;
            GetHardwareSpriteBuffer(&core->state)->AppendSprite(title);
        }
    } else {
        for (i32 i = 0; i < 12; ++i) {
            title.x = i * 8 + 136;
            // The folded offset preserves tile-handle lookup order in the sprite loop.
            u32 zero = static_cast<u16>(i) >> 16;
            ObjTileCollectionEntry & tiles = core->label_tiles;
            title.tile_index = GetObjTileIndex(&tiles, tiles.handle + zero) + i * 2 + heading_offset;
            GetHardwareSpriteBuffer(&core->state)->AppendSprite(title);
        }
    }
#endif
    if (core->page_glyphs[0] != 0) {
        title.size = ST_OAM_SIZE_0;
        title.y = 24;
#if defined(LANGUAGE_US)
        title.shape = ST_OAM_SQUARE;
#endif
        for (i32 i = 0; i < 3; ++i) {
            title.x = i * 8 + 208;
            // The folded offset preserves tile-handle lookup order in the sprite loop.
            u32 zero = static_cast<u16>(i) >> 16;
            ObjTileCollectionEntry & tiles = core->page_glyph_tiles;
            title.tile_index = core->page_glyphs[i] + GetObjTileIndex(&tiles, tiles.handle + zero);
            GetHardwareSpriteBuffer(&core->state)->AppendSprite(title);
        }
    }

    core->selection_marks.update_result = UpdateIndexedResourceHandle(&core->selection_marks.resource);
    group = core->selection_marks.resource.GetGroupData();
    parameters = core->selection_marks.parameters;
    parameters.tile_offset = core->selection_highlight_tiles.GetTileIndex();
    parameters.palette_offset = core->selection_highlight_palette.GetIndex();
    parameters.priority = 2;
    parameters.mosaic = 1;
    if (core->selection_marks.update_result.flags.group_changed && group.tiles.GetByteCount() != 0) {
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), group.tiles.GetData(),
            OBJ_VRAM_TILES[core->selection_highlight_tiles.GetTileIndex()], group.tiles.GetByteCount());
    }
    for (i32 i = 0; i < COOKING_STORAGE_PAGE_SIZE; ++i) {
        if (!core->ingredients[i].IsEmpty()) {
            parameters.x = gMenuGridPositions[i + 1].x + 8;
            parameters.y = gMenuGridPositions[i + 1].y;
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                group.sprites.Data(), group.sprites.Count(), &parameters);
        }
        if ((core->ingredient_slot_masks[core->ingredient_page] >> i) & 1) {
            parameters.x = gMenuGridPositions[i + 1].x + 128;
            parameters.y = gMenuGridPositions[i + 1].y;
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                group.sprites.Data(), group.sprites.Count(), &parameters);
        }
    }

    core->scroll_up.update_result = UpdateIndexedResourceHandle(&core->scroll_up.resource);
    group = core->scroll_up.resource.GetGroupData();
    parameters = core->scroll_up.parameters;
    parameters.x = 232;
    parameters.y = 40;
    parameters.tile_offset = core->page_arrow_tiles.GetTileIndex();
    parameters.palette_offset = core->page_arrow_palette.GetIndex();
    parameters.priority = 1;
    parameters.mosaic = 1;
    if (core->scroll_up.update_result.flags.group_changed) {
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), group.tiles.GetData(),
            OBJ_VRAM_TILES[core->page_arrow_tiles.GetTileIndex()], group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);

    core->scroll_down.update_result = UpdateIndexedResourceHandle(&core->scroll_down.resource);
    group = core->scroll_down.resource.GetGroupData();
    parameters = core->scroll_down.parameters;
    parameters.x = 232;
    parameters.y = 80;
    parameters.tile_offset = core->page_arrow_tiles.GetTileIndex() + 2;
    parameters.palette_offset = core->page_arrow_palette.GetIndex();
    parameters.priority = 1;
    parameters.mosaic = 1;
    if (core->scroll_down.update_result.flags.group_changed) {
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), group.tiles.GetData(),
            OBJ_VRAM_TILES[core->page_arrow_tiles.GetTileIndex() + 2], group.tiles.GetByteCount());
    }
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
}

extern "C" void RenderCookingCursor(CookingSceneCore * core)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    CookingSpriteState & cursor = core->hand_cursor;
    UpdateIndexedResourceHandle(&cursor.resource);
    group = cursor.resource.GetGroupData();
    parameters = cursor.parameters;
    parameters.x = core->cursor_x;
    parameters.y = core->cursor_y;
    parameters.tile_offset = core->hand_cursor_tiles.GetTileIndex();
    parameters.palette_offset = core->hand_cursor_palette.GetIndex();
    parameters.priority = 1;
    parameters.mosaic = 1;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
}

CookingScene::CookingScene(SceneTransitionOwner next, GameStateSaveImage * image, u8 show_recipes)
    : core(new CookingSceneCore(image, show_recipes)), continuation(next)
{
}

CookingScene::~CookingScene()
{
}

SceneTransitionOwner CookingScene::Run()
{
    core->Run();
    return continuation;
}

#include FOMT_TEXT_INCLUDE(scene_cooking_1.cc)

// Icon IDs in the common archive, in utensil flag order.
u16 const gCookingRecipeUtensilIconIds[] = {
    ICON_COOKING_UTENSIL_KNIFE,
    ICON_COOKING_UTENSIL_FRYING_PAN,
    ICON_COOKING_UTENSIL_POT,
    ICON_COOKING_UTENSIL_MIXER,
    ICON_COOKING_UTENSIL_WHISK,
    ICON_COOKING_UTENSIL_ROLLING_PIN,
    ICON_COOKING_UTENSIL_OVEN,
    ICON_COOKING_UTENSIL_SEASONING_SET,
};

#include FOMT_TEXT_INCLUDE(scene_cooking_2.cc)
