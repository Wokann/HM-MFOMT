#include "decimal_text.hh"
#include "config.h"
#include "constants/tools.h"
#include "hardware_display_state.hh"
#include "hardware_dma.hh"
#include "font.hh"
#include "game_menu_command_queue_ops.hh"
#include "font_draw.hh"
#include "font_decimal.hh"
#include "obj_palette_collection.hh"
#include "prelude.h"
#include "game_state.hh"
#include <new>

#include "game_menu.hh"
#include "hardware_dma_queue.hh"

inline void GameSceneMenuCursorData::RefreshBounds()
{
    left_limit = core->left_panel->item_count;
    right_limit = core->right_panel->item_count + MENU_GRID_RIGHT_HEADER;
}

GameSceneMenuCorePrefix::GameSceneMenuCorePrefix(GameStateSaveImage * image)
    : save(image), music(1),
      archive(&gMenuSelectionHighlightArchive),
      resource_state(&archive, 0, ANIMATION_STEP_NORMAL), left_panel(), right_panel(),
      ui(0, 29, 0, 0, ObjTileCollection(), ObjPaletteCollection())
{
}

extern "C" void InitializeGameMenuDisplay(GameSceneMenuCorePrefix * core)
{
    WriteHardwareDisplayRegister(
        GetHardwareDisplayState(&core->state)->registers.background_control[0],
        BGCNT_MOSAIC | BGCNT_SCREENBASE(29) | BGCNT_PRIORITY(0));
    WriteHardwareDisplayRegister(
        GetHardwareDisplayState(&core->state)->registers.background_control[1],
        BGCNT_MOSAIC | BGCNT_SCREENBASE(30) | BGCNT_PRIORITY(1));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(
        2, BGCNT_MOSAIC | BGCNT_SCREENBASE(31) | BGCNT_WRAP | BGCNT_PRIORITY(2));
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    FillHardwareDma3(0, BG_VRAM_DATA, 2 * BG_CHAR_SIZE);

    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    CopyHardwareDma3(gUiSharedPalette, BG_PLTT_BANKS[0], PLTT_SIZE_4BPP);
    CopyHardwareDma3(gUiSharedTiles, BG_VRAM_DATA, gUiSharedTileByteCount);
    FillHardwareDma3(0x00030003, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);

    for (i32 row = 0; row < 20; ++row) {
        u16 * line = BG_VRAM_DATA->screen_rows[31][row];
        line[14] = 8;
        line[15] = 2;
    }

    FillHardwareDma3(0x03ff03ff, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state), gUiNumberGlyphTiles,
        BG_VRAM_TILES[32], 14 * TILE_SIZE_4BPP);
    IndexedResourceGroupResult highlight = core->resource_state.handle.GetGroupData();
    CopyHardwareDma3(highlight.tiles.GetData(),
        BG_VRAM_TILES[28], highlight.tiles.GetByteCount());
    CopyHardwareDma3(highlight.palettes.GetData(),
        BG_PLTT_BANKS[1], highlight.palettes.GetByteCount());
    OpenUiWindow(&core->ui);
}

void GameSceneMenuCorePrefix::Update()
{
    HardwareCoreState * const * hardware_owner = &this->state;
    ui_state_before_update = ui.GetState();
    HardwareCoreState * hardware = GetHardwareCoreState(hardware_owner);
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(hardware_owner);
    HardwareDisplayState * display = GetHardwareDisplayState(hardware_owner);
    HardwareLinkedList * links = GetHardwareCommandList(hardware_owner);
    HardwareInterruptList * manager = GetHardwareInterruptList(hardware_owner);
    HardwareMusicPlayerSlot * music_player = &music;
    ui_update_state = ui.Update(&hardware->input, sprites, display, links, manager, music_player);
    if (left_panel.Get() != nullptr)
        left_panel->PruneCompletedCommands();
    GameMenuSpritePanel * renderer = right_panel.value;
    if (renderer != nullptr) {
        renderer->DrawItemIcons(GetHardwareSpriteBuffer(hardware_owner));
    }
}

u32 GetMenuPanelItemCount(GameMenuPanel const * panel)
{
    u8 const * storage = reinterpret_cast<u8 const *>(panel + 1);
    return *reinterpret_cast<u32 const *>(storage + offsetof(GameMenuPanelState, item_count));
}

u8 GetMenuPanelHeaderEnabled(GameMenuPanel const * panel)
{
    u8 const * storage = reinterpret_cast<u8 const *>(panel + 1);
    return storage[offsetof(GameMenuPanelState, show_header)];
}

GameMenuTilemapPanel::~GameMenuTilemapPanel()
{
}

#include "game_menu_panels.hh"
extern "C" void GetFirstMenuGridTilePosition(MenuGridPosition * out)
{
    *out = gMenuGridTilePositions[0];
}

extern "C" void GetMenuGridTilePositionAfterFirst(MenuGridPosition * out, u32 unused, u32 index)
{
    *out = (&gMenuGridTilePositions[1])[index];
}

GameSceneMenuCursorData::GameSceneMenuCursorData(GameSceneMenuCorePrefix * owner, u32 input)
    : core(owner), selection(input), previous(input), state(2), resource(),
      archive(&gUiHandCursorArchive), sprite(&archive, 0, ANIMATION_STEP_NORMAL)
{
    RefreshBounds();
}

i32 GameSceneMenuCursorData::MoveUp()
{
    RefreshBounds();
    i32 next = gMenuGridNavigation[selection].up;
    if (selection == MENU_GRID_LEFT_HEADER)
    {
        if (previous != MENU_GRID_RIGHT_HEADER)
        {
            u32 column = previous - (MENU_GRID_LEFT_TOP_END + 1);
            next = previous + MENU_GRID_COLUMNS;
            if (column < MENU_GRID_COLUMNS)
                next = previous;
        }
    }
    else if (selection == MENU_GRID_RIGHT_HEADER && previous != MENU_GRID_LEFT_HEADER)
    {
        u32 column = previous - (MENU_GRID_RIGHT_TOP_END + 1);
        next = previous + MENU_GRID_COLUMNS;
        if (column < MENU_GRID_COLUMNS)
            next = previous;
    }
    i32 old;
    if (next <= MENU_GRID_LEFT_LAST)
    {
        old = selection;
        if (next == MENU_GRID_LEFT_HEADER && core->left_panel->show_header == 0)
            next = old + MENU_GRID_COLUMNS;
        while (next > left_limit)
            next = gMenuGridNavigation[next].up;
    }
    else
    {
        old = selection;
        if (next == MENU_GRID_RIGHT_HEADER && core->right_panel->show_header == 0)
            next = old + MENU_GRID_COLUMNS;
        while (next > right_limit)
            next = gMenuGridNavigation[next].up;
    }
    if (next != old)
    {
        previous = old;
        selection = next;
    }
    return next;
}

i32 GameSceneMenuCursorData::MoveDown()
{
    RefreshBounds();
    i32 next = gMenuGridNavigation[selection].down;
    if (selection == MENU_GRID_LEFT_HEADER)
    {
        if (previous != MENU_GRID_RIGHT_HEADER)
        {
            u32 column = previous - MENU_GRID_LEFT_FIRST;
            next = previous - MENU_GRID_COLUMNS;
            if (column < MENU_GRID_COLUMNS)
                next = previous;
        }
    }
    else if (selection == MENU_GRID_RIGHT_HEADER && previous != MENU_GRID_LEFT_HEADER)
    {
        u32 column = previous - MENU_GRID_RIGHT_FIRST;
        next = previous - MENU_GRID_COLUMNS;
        if (column < MENU_GRID_COLUMNS)
            next = previous;
    }
    i32 old;
    if (next <= MENU_GRID_LEFT_LAST)
    {
        old = selection;
        if (next == MENU_GRID_LEFT_HEADER)
        {
            u8 header = core->left_panel->show_header;
            if (header == 0)
                next = old - MENU_GRID_COLUMNS;
        }
        while (next > left_limit)
        {
            next = gMenuGridNavigation[next].down;
            if (next == MENU_GRID_LEFT_HEADER) {
                // Keep the header offset local to the wrap check.
                u8 const GameMenuTilemapPanel::*header_flag = &GameMenuTilemapPanel::show_header;
                next = (core->left_panel.Get()->*header_flag) ? MENU_GRID_LEFT_HEADER : old;
            }
        }
    }
    else
    {
        old = selection;
        if (next == MENU_GRID_RIGHT_HEADER)
        {
            u8 header = core->right_panel->show_header;
            if (header == 0)
                next = old - MENU_GRID_COLUMNS;
        }
        while (next > right_limit)
        {
            next = gMenuGridNavigation[next].down;
            if (next == MENU_GRID_RIGHT_HEADER) {
                // Keep the header offset local to the wrap check.
                u8 const GameMenuSpritePanel::*header_flag = &GameMenuSpritePanel::show_header;
                next = (core->right_panel.value->*header_flag) ? MENU_GRID_RIGHT_HEADER : old;
            }
        }
    }
    if (next != old)
    {
        previous = old;
        selection = next;
    }
    return next;
}

i32 GameSceneMenuCursorData::MoveLeft()
{
    RefreshBounds();
    i32 next = gMenuGridNavigation[selection].left;
    if (next <= MENU_GRID_LEFT_LAST)
    {
        if (next == MENU_GRID_LEFT_HEADER)
        {
            u8 header = core->left_panel->show_header;
            if (header == 0)
                next = selection;
        }
        else
        {
            while (next > left_limit)
            {
                if (left_limit <= MENU_GRID_LEFT_TOP_END)
                    next = left_limit;
                else
                    next = gMenuGridNavigation[next].left;
            }
        }
        if (next == MENU_GRID_LEFT_TOP_END && previous == left_limit && previous > MENU_GRID_LEFT_TOP_END)
            next = previous;
    }
    else
    {
        if (next == MENU_GRID_RIGHT_HEADER)
        {
            u8 header = core->right_panel->show_header;
            if (header == 0)
                next = MENU_GRID_LEFT_HEADER;
        }
        else
        {
            while (next > right_limit)
            {
                if (right_limit <= MENU_GRID_RIGHT_TOP_END)
                    next = right_limit;
                else
                    next = gMenuGridNavigation[next].left;
            }
        }
        if (next == MENU_GRID_RIGHT_TOP_END && previous == right_limit && previous > MENU_GRID_RIGHT_TOP_END)
            next = previous;
    }
    if (next != selection)
    {
        previous = selection;
        selection = next;
    }
    return next;
}

i32 GameSceneMenuCursorData::MoveRight()
{
    RefreshBounds();
    i32 next = gMenuGridNavigation[selection].right;
    // Keep the column base across both scans. Jumping to the test avoids duplicating
    // the comparison or merging the two separate branches that select cell 1.
    char const * right_column = reinterpret_cast<char const *>(&gMenuGridNavigation)
        + offsetof(MenuGridNavigation, right);
    if (next <= MENU_GRID_LEFT_LAST)
    {
        if (next == MENU_GRID_LEFT_HEADER)
        {
            if (core->left_panel->show_header == 0)
                next = MENU_GRID_RIGHT_HEADER;
        }
        else if (next > left_limit)
        {
            if (selection == MENU_GRID_RIGHT_LAST)
                next = MENU_GRID_LEFT_FIRST;
            else
            {
                goto check_left;
                for (;;)
                {
                    next = *reinterpret_cast<i32 const *>(
                        right_column + next * sizeof(MenuGridNavigation));
                check_left:
                    if (next > MENU_GRID_LEFT_LAST)
                        break;
                }
            }
        }
    }
    else
    {
        if (next == MENU_GRID_RIGHT_HEADER)
        {
            if (core->right_panel->show_header == 0)
                next = MENU_GRID_LEFT_HEADER;
        }
        else if (next > right_limit)
        {
            if (right_limit <= MENU_GRID_RIGHT_TOP_END)
                next = MENU_GRID_LEFT_FIRST;
            else
            {
                goto check_right;
                for (;;)
                {
                    next = *reinterpret_cast<i32 const *>(
                        right_column + next * sizeof(MenuGridNavigation));
                check_right:
                    if (next <= MENU_GRID_LEFT_LAST)
                        break;
                }
            }
        }
    }
    if (next == MENU_GRID_RIGHT_FIRST && previous == MENU_GRID_RIGHT_TOP_END + 1)
        next = MENU_GRID_RIGHT_TOP_END + 1;
    if (next != selection)
    {
        previous = selection;
        selection = next;
    }
    return next;
}

i32 GameSceneMenuCursorData::SwitchPanel()
{
    i32 next = MENU_GRID_RIGHT_FIRST;
    if (selection < MENU_GRID_RIGHT_HEADER)
    {
        if (core->right_panel.value == nullptr)
            next = selection;
    }
    else
    {
        GameMenuPanel * destination = core->left_panel.Get();
        next = MENU_GRID_LEFT_FIRST;
        if (destination == nullptr)
            next = selection;
    }
    if (next != selection)
    {
        previous = selection;
        selection = next;
    }
    return next;
}

void GameSceneMenuCursorData::SetSelection(i32 next)
{
    RefreshBounds();
    previous = selection;
    selection = next;
}

extern "C" void UpdateMenuCursorRendering(GameSceneMenuCursorData * data)
{
    data->sprite.visible = 1;
    MenuGridPosition position = data->core->GetCursorPosition(data->selection);
    data->sprite.x = position.x;
    data->sprite.y = position.y;
    IndexedResourceSpriteParameters parameters;
    if (data->sprite.visible) {
        if (data->core->ui_update_state == UI_WINDOW_READY)
            UpdateIndexedResourceHandle(&data->sprite.handle);
        IndexedResourceGroupResult group = data->sprite.handle.GetGroupData();
        parameters = data->sprite.parameters;
        parameters.x = data->sprite.x;
        parameters.y = data->sprite.y;
        parameters.priority = 1;
        parameters.palette_offset = data->resource.GetIndex();
        parameters.tile_offset = data->state.GetTileIndex();
        parameters.mosaic = 1;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&data->core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
        QueueObjTileTransfer(GetHardwareDmaQueue(&data->core->state),
            group.tiles.GetData(), data->state.GetTileIndex(), 0, group.tiles.GetByteCount());
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&data->core->state),
            group.palettes.GetData(),
            OBJ_PLTT_BANKS[data->resource.GetIndex()],
            group.palettes.GetByteCount());
    }
}

MenuGridPosition GameSceneMenuCorePrefix::GetCursorPosition(i32 index) const
{
    MenuGridPosition position;
    switch (index) {
    case MENU_GRID_LEFT_HEADER:
        if (left_panel.Get() != nullptr)
            position = GetMenuGridLeftHeaderPosition(left_panel.Get());
        break;
    case MENU_GRID_RIGHT_HEADER:
        if (right_panel.value != nullptr)
            position = GetMenuGridRightHeaderPosition(right_panel.value);
        break;
    default:
        if (index <= MENU_GRID_LEFT_LAST) {
            if (left_panel.Get() != nullptr)
                position = GetMenuGridLeftCellPosition(left_panel.Get(), index - MENU_GRID_LEFT_FIRST);
        } else {
            if (right_panel.value != nullptr)
                position = GetMenuGridRightCellPosition(right_panel.value, index - MENU_GRID_RIGHT_FIRST);
        }
        break;
    }
    return position;
}

i32 GameSceneMenuCorePrefix::GetItemIndex(i32 selection, i32 page) const
{
    i32 offset;
    if (selection <= MENU_GRID_LEFT_LAST)
        offset = page * MENU_GRID_CELLS_PER_PANEL - MENU_GRID_LEFT_FIRST;
    else
        offset = page * MENU_GRID_CELLS_PER_PANEL - MENU_GRID_RIGHT_FIRST;
    return selection + offset;
}

GameSceneMenuSelectionCore::GameSceneMenuSelectionCore(GameStateSaveImage * image)
    : GameSceneMenuCorePrefix(image), cursor(), sprite(), tilemap()
{
}

bool GameSceneMenuSelectionCore::IsCursedTool(Tool tool) const
{
    switch (tool.GetId()) {
    case ITEM_TOOL_SICKLE_CURSED:
    case ITEM_TOOL_HOE_CURSED:
    case ITEM_TOOL_AXE_CURSED:
    case ITEM_TOOL_HAMMER_CURSED:
    case ITEM_TOOL_WATERING_CAN_CURSED:
    case ITEM_TOOL_FISHING_ROD_CURSED:
        return true;
    default:
        return false;
    }
}

void InitializeItemSelectionMenuDisplay(GameSceneMenuCorePrefix * self)
{
    InitializeGameMenuDisplay(self);

    UiStateOwner & ui = self->ui;

    DisableUiWindowSounds(ui, UI_SOUND_OPEN);
    DisableUiWindowSounds(ui, UI_SOUND_UNUSED);
    DisableUiWindowSounds(ui, UI_SOUND_TEXT);
    DisableUiWindowSounds(ui, UI_SOUND_WAIT);
}

void GameSceneMenuSelectionCore::Update()
{
    if (cursor.Get() != nullptr)
        UpdateMenuCursorRendering(cursor.Get());
    if (sprite.Get() != nullptr)
        UpdateMenuSpriteRendering(sprite.Get());
    if (tilemap.Get() != nullptr) {
        UpdateMenuTilemapRendering(tilemap.Get());
    }
    GameSceneMenuCorePrefix::Update();
}

GameSceneMenuTilemapData::GameSceneMenuTilemapData(GameSceneMenuCorePrefix * owner)
    : core(owner),
      upper_arrow_tiles(2), lower_arrow_tiles(2), arrow_palette(),
      archive(&gUiNavigationArrowArchive),
      upper_arrow(&archive, NAVIGATION_ARROW_UP, 0x100),
      lower_arrow(&archive, NAVIGATION_ARROW_DOWN, 0x100), page_index(0), commands()
{
}

GameSceneMenuTilemapData::~GameSceneMenuTilemapData()
{
    GameSceneMenuCommandIterator current = commands.Begin();
    GameSceneMenuCommandIterator end = commands.End();
    for (; current != end; ++current)
        delete *current;
}

extern "C" void QueueMenuTilemapRect(GameSceneMenuTilemapData * data, u16 * destination,
    u16 first_tile, u32 width, u32 height, u16 palette, u32 row_stride)
{
    FontTilemapRectCommand * command = new FontTilemapRectCommand(destination,
        first_tile, width, height, palette, row_stride);
    data->commands.Insert(data->commands.End(), command);
    GetHardwareCommandList(&data->core->state)->Append(command);
}

extern "C" void QueueMenuTilemapDecimal(GameSceneMenuTilemapData * data, u32 value,
    u16 * right_tile, u16 base_tile, u16 palette, u32 row_stride)
{
    FontTilemapSingleTileDecimalCommand * command = new FontTilemapSingleTileDecimalCommand(
        value, right_tile, base_tile, palette, row_stride);
    data->commands.Insert(data->commands.End(), command);
    GetHardwareCommandList(&data->core->state)->Append(command);
}

static u16 * const STORAGE_MENU_PAGE_NUMBER_TILE = &BG_SCREEN_BLOCKS[30][3 * 32 + 27];

extern "C" void InitializeStorageMenuPageDisplay(GameSceneMenuTilemapData * data)
{
    IndexedResourceGroupResult group = data->upper_arrow.handle.GetGroupData();
    HardwareDmaQueue * queue = GetHardwareDmaQueue(&data->core->state);
    IndexedResourcePaletteRange const & palettes = group.palettes;
    IndexedResourcePaletteBank const * source = palettes.GetData();
    ObjPaletteCollectionEntry & palette_slot = data->arrow_palette;
    u32 bank = palette_slot.GetIndex();
    u32 bytes = palettes.GetByteCount();
    HardwareDmaQueue & commands = *queue;
    // The zero term preserves agbcp's spill order for the arrow and page addresses.
    QueueHardwareDmaTransfer(&commands, source,
        OBJ_PLTT_BANKS[bank], bytes + (bytes % 2u) / 2u);

    data->upper_arrow.x = 232;
    data->upper_arrow.y = 40;
    data->lower_arrow.x = 232;
    data->lower_arrow.y = 80;
    QueueMenuTilemapDecimal(data, data->page_index + 1,
        STORAGE_MENU_PAGE_NUMBER_TILE, 32, 0, 32);
    QueueMenuTilemapRect(data, &BG_SCREEN_BLOCKS[30][3 * 32 + 28],
        45, 1, 1, 0, 32);
    QueueMenuTilemapDecimal(data, 8,
        &BG_SCREEN_BLOCKS[30][3 * 32 + 29], 32, 0, 32);
}

extern "C" void UpdateMenuTilemapRendering(GameSceneMenuTilemapData * data)
{
    data->upper_arrow.visible = 1;
    data->lower_arrow.visible = 1;
    IndexedResourceSpriteParameters parameters;
    if (data->upper_arrow.visible) {
        if (data->core->ui_update_state == UI_WINDOW_READY)
            UpdateIndexedResourceHandle(&data->upper_arrow.handle);
        IndexedResourceGroupResult group = data->upper_arrow.handle.GetGroupData();
        parameters = data->upper_arrow.parameters;
        parameters.x = data->upper_arrow.x;
        parameters.y = data->upper_arrow.y;
        parameters.priority = 1;
        parameters.palette_offset = data->arrow_palette.GetIndex();
        parameters.tile_offset = data->upper_arrow_tiles.GetTileIndex();
        parameters.mosaic = 1;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&data->core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&data->core->state), group.tiles.GetData(),
            OBJ_VRAM_TILES[data->upper_arrow_tiles.GetTileIndex()], group.tiles.GetByteCount());
    }
    if (data->lower_arrow.visible) {
        if (data->core->ui_update_state == UI_WINDOW_READY)
            UpdateIndexedResourceHandle(&data->lower_arrow.handle);
        IndexedResourceGroupResult group = data->lower_arrow.handle.GetGroupData();
        parameters = data->lower_arrow.parameters;
        parameters.x = data->lower_arrow.x;
        parameters.y = data->lower_arrow.y;
        parameters.priority = 1;
        parameters.palette_offset = data->arrow_palette.GetIndex();
        parameters.tile_offset = data->lower_arrow_tiles.GetTileIndex();
        parameters.mosaic = 1;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&data->core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&data->core->state), group.tiles.GetData(),
            OBJ_VRAM_TILES[data->lower_arrow_tiles.GetTileIndex()], group.tiles.GetByteCount());
    }
}

extern "C" void SetStorageMenuPage(GameSceneMenuTilemapData * data, u32 page_index)
{
    data->page_index = page_index;

    QueueMenuTilemapDecimal(data, page_index + 1, STORAGE_MENU_PAGE_NUMBER_TILE, 32, 0, 32);
}

extern "C" u32 AdvanceStorageMenuPage(GameSceneMenuTilemapData * data)
{
    if (data->page_index <= 6)
        data->page_index++;
    else
        data->page_index = 0;

    QueueMenuTilemapDecimal(data, data->page_index + 1, STORAGE_MENU_PAGE_NUMBER_TILE, 32, 0, 32);

    return data->page_index;
}

extern "C" u32 RetreatStorageMenuPage(GameSceneMenuTilemapData * data)
{
    if (data->page_index != 0)
        data->page_index--;
    else
        data->page_index = 7;

    QueueMenuTilemapDecimal(data, data->page_index + 1, STORAGE_MENU_PAGE_NUMBER_TILE, 32, 0, 32);

    return data->page_index;
}

GameSceneMenuSpriteData::GameSceneMenuSpriteData(GameSceneMenuCorePrefix * owner)
    : core(owner),
      archive(&gMenuSelectionHighlightArchive),
      sprite(&archive, 1, ANIMATION_STEP_NORMAL), state(4), resource(),
      highlighted_slot(MENU_GRID_SIZE), highlighted_page(0), highlight_visible(0)
{
}

void GameSceneMenuSpriteData::Show(i32 selection, u32 page)
{
    highlight_visible = 1;
    sprite.visible = 1;
    // Wait until the current animation wraps.
    for (;;) {
        if (UpdateIndexedResourceHandle(&sprite.handle).flags.wrapped)
            break;
    }
    MenuGridPosition position = core->GetCursorPosition(selection);
    sprite.x = position.x + 8;
    sprite.y = position.y;
    highlighted_slot = selection;
    highlighted_page = page;
}

void GameSceneMenuSpriteData::Hide()
{
    highlight_visible = 0;
    sprite.visible = 0;
    highlighted_slot = MENU_GRID_SIZE;
    highlighted_page = 0;
}

extern "C" void UpdateMenuSpriteRendering(GameSceneMenuSpriteData * data)
{
    if (data->highlight_visible) {
        GameSceneMenuTilemapData * tilemap = static_cast<GameSceneMenuSelectionCore *>(data->core)->tilemap.Get();
        if (tilemap != nullptr) {
            u32 const & highlighted_page = data->highlighted_page;
            u32 const current_page = tilemap->page_index;
            if (highlighted_page != current_page && static_cast<i32>(data->highlighted_slot) > MENU_GRID_RIGHT_HEADER)
                data->sprite.visible = 0;
            else
                data->sprite.visible = 1;
        }
    }
    if (!data->sprite.visible)
        return;

    if (data->core->ui_update_state == UI_WINDOW_READY)
        UpdateIndexedResourceHandle(&data->sprite.handle);
    IndexedResourceGroupResult group = data->sprite.handle.GetGroupData();
    IndexedResourceSpriteParameters parameters;
    if (group.sprites.Count() == 0)
        return;

    parameters = data->sprite.parameters;
    parameters.x = data->sprite.x;
    parameters.y = data->sprite.y;
    parameters.priority = 1;
    parameters.palette_offset = data->resource.GetIndex();
    parameters.tile_offset = data->state.GetTileIndex();
    parameters.mosaic = 1;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&data->core->state), group.sprites.Data(),
        group.sprites.Count(), &parameters);
    QueueObjTileTransfer(GetHardwareDmaQueue(&data->core->state),
        group.tiles.GetData(), data->state.GetTileIndex(), 0, group.tiles.GetByteCount());
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&data->core->state),
        group.palettes.GetData(),
        OBJ_PLTT_BANKS[data->resource.GetIndex()],
        group.palettes.GetByteCount());
}

u32 GameSceneMenuSpriteData::GetHighlightedSlot() const
{
    return highlighted_slot;
}

u32 GameSceneMenuSpriteData::GetHighlightedPage() const
{
    return highlighted_page;
}

char const * FormatMenuToolDescription(GameSceneMenuCorePrefix * core,
    FixedStr<99> & output, Tool const & tool, u8 held)
{
    i32 id = tool.GetId();
    char const * result = nullptr;
    output[0] = '\0';
    if (id == ITEM_TOOL_GEM_TRUTH) {
        if (held) {
            u32 stamina = GetFarmerStamina(core->save->farmer);
            u32 fatigue = GetFarmerFatigue(core->save->farmer);
            u32 maximum_stamina = GetFarmerMaxStamina(core->save->farmer);
            char stamina_text[8];
            char fatigue_text[8];
            char maximum_stamina_text[8];
            FormatMenuDecimal(stamina, stamina_text, 3);
            FormatMenuDecimal(fatigue, fatigue_text, 3);
            FormatMenuDecimal(maximum_stamina, maximum_stamina_text, 3);
            ((((((((output += gText_ToolStatus_GemOfTruth)
                += gText_ToolStatus_EnergyLabel) += stamina_text)
                += gText_ToolStatus_ValueSeparator) += maximum_stamina_text)
                += gText_ToolStatus_EnergyFatigueLineBreak)
                += gText_ToolStatus_FatigueLabel) += fatigue_text)
                += gText_ToolStatus_FatigueMaximum;
            result = output;
        } else {
            result = tool.GetDesc();
        }
    } else if (id == ITEM_TOOL_PEDOMETER) {
        char number[24];
        FormatMenuDecimal(core->save->farmer.GetStepCount(), number, 10);
        ((output += gText_ToolStatus_PedometerLabel) += number)
            += gText_ToolStatus_PedometerStepsSuffix;
        result = output;
    } else if (id == ITEM_TOOL_SICKLE_IRON || id == ITEM_TOOL_HOE_IRON
        || id == ITEM_TOOL_AXE_IRON || id == ITEM_TOOL_HAMMER_IRON
        || id == ITEM_TOOL_FISHING_ROD_IRON) {
        char const * description = core->save->farmer.GetUpgradedTool(tool).GetDesc();
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        output += gText_ToolStatus_DescriptionQuoteOpen;
#endif
        while (*description != '\r')
            output.AppendByte(*description++);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        output += gText_ToolStatus_DescriptionQuoteClose;
#endif
        while (*description)
            output.AppendByte(*description++);
        result = output;
    } else if (id == ITEM_TOOL_WATERING_CAN_IRON) {
        char const * description = core->save->farmer.GetUpgradedTool(tool).GetDesc();
        char number[8];
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        output += gText_ToolStatus_DescriptionQuoteOpen;
#endif
        while (*description != '\r')
            output.AppendByte(*description++);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        output += gText_ToolStatus_DescriptionQuoteClose;
#endif
        while (*description)
            output.AppendByte(*description++);
        FormatMenuDecimal(GetWateringCanWater(core->save->farmer), number, 3);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        ((output += gText_ToolStatus_RemainingSquaresPrefix) += number)
            += gText_ToolStatus_RemainingSquaresSuffix;
#elif defined(REGION_US)
        (output += number) += gText_ToolStatus_RemainingSquaresSuffix;
#endif
        result = output;
    } else if ((id >= ITEM_TOOL_WATERING_CAN_COPPER && id <= ITEM_TOOL_WATERING_CAN_MYSTRILE)
        || id == ITEM_TOOL_WATERING_CAN_BLESSED || id == ITEM_TOOL_WATERING_CAN_MYTHIC) {
        char number[8];
        FormatMenuDecimal(GetWateringCanWater(core->save->farmer), number, 3);
        char const * const & description = tool.GetDesc();
        FixedStr<99> & text = (output += description);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        ((text += gText_ToolStatus_RemainingSquaresPrefix) += number)
            += gText_ToolStatus_RemainingSquaresSuffix;
#elif defined(REGION_US)
        (text += number) += gText_ToolStatus_RemainingSquaresSuffix;
#endif
        result = output;
    } else {
        result = tool.GetDesc();
    }
    return result;
}

extern "C" char const * FormatMenuHeldItemDescription(GameSceneMenuCorePrefix * core,
    FixedStr<99> & output, HeldItem const * item)
{
    char const * result = nullptr;
    output.Clear();

    switch (item->GetKind()) {
    case HELD_ITEM_KIND_FOOD:
        if (IsHeldItemWrapped(item)) {
            output = GetHeldFood(item).GetName();
            output += gItemStatusWrappedAsPresentTextRef;
            result = output;
        } else {
            result = GetHeldFood(item).GetDesc();
        }
        break;

    case HELD_ITEM_KIND_ARTICLE:
        if (IsHeldItemWrapped(item)) {
            output = item->GetArticle().GetName();
            output += gItemStatusWrappedAsPresentTextRef;
            result = output;
        } else {
            result = item->GetArticle().GetDesc();
        }
        break;

    case HELD_ITEM_KIND_DOG: {
        if (core->save->dog.GetGrowthStage() == ANIMAL_PET_GROWTH_STAGE_ADULT)
            output = gText_AnimalStatus_Dog;
        else
            output = gText_AnimalStatus_Puppy;

        char const * const & name = core->save->dog.GetName();
        output += name;
        result = output;
        break;
    }

    case HELD_ITEM_KIND_CHICKEN: {
        Chicken * chicken = core->save->farm.coop.GetChicken(GetHeldChickenSlot(item));
        if (chicken->GetGrowthStage() == ANIMAL_CHICKEN_GROWTH_STAGE_ADULT)
            output = gText_AnimalStatus_Chicken;
        else
            output = gText_AnimalStatus_Chick;

        char const * const & name = chicken->GetName();
        output += name;

        if (chicken->IsSick())
            output += gText_AnimalStatus_Sick;
        else if (chicken->IsUnhappy())
            output += gText_AnimalStatus_Unhappy;
        else
            output += gText_AnimalStatus_Healthy;
        result = output;
        break;
    }

    case HELD_ITEM_KIND_BASKET: {
        char count[12];
        output = gText_ItemStatus_BasketName;
        u32 const size = core->save->shipping_basket.GetSize();
        FormatMenuDecimal(size, count, 0);
        FixedStr<99> & basket_text = (output += gText_ItemStatus_BasketDescription);
#if defined(UNIFY_REGIONS) || defined(REGION_US)
        basket_text += gText_ItemStatus_BasketHoldingPrefix;
#endif
        // Keep the count destination separate from the optional prefix.
        FixedStr<99> & quantity = basket_text;
        quantity += count;
#if defined(UNIFY_REGIONS) || (defined(BUGFIX) && !defined(REGION_JP))
        quantity += (size == 1 ? gText_ItemStatus_BasketHoldingSingularSuffix
                               : gText_ItemStatus_BasketHoldingSuffix);
#else
        quantity += gText_ItemStatus_BasketHoldingSuffix;
#endif
        result = output;
        break;
    }

    case HELD_ITEM_KIND_ACTOR_GRAPHIC:
        break;
    }
    return result;
}

char const * FormatMenuRucksackItemDescription(GameSceneMenuCorePrefix *, FixedStr<99> & output, RucksackItem item)
{
    char const * description = nullptr;
    output[0] = '\0';
    switch (item.GetKind()) {
    case RucksackItem::KIND_FOOD:
        if (item.IsWrapped()) {
            output = item.GetFood().GetName();
            output += gItemStatusWrappedAsPresentTextRef;
            description = output;
        } else {
            description = item.GetFood().GetDesc();
        }
        break;
    case RucksackItem::KIND_ARTICLE:
        if (item.IsWrapped()) {
            output = item.GetArticle().GetName();
            output += gItemStatusWrappedAsPresentTextRef;
            description = output;
        } else {
            description = item.GetArticle().GetDesc();
        }
        break;
    }
    return description;
}

// Selection targets in up, down, left, right order.
MenuGridNavigation const gMenuGridNavigation[MENU_GRID_SIZE] = {
    { 5, 1, 9, 9 },
    { 0, 5, 13, 2 },
    { 0, 6, 1, 3 },
    { 0, 7, 2, 4 },
    { 0, 8, 3, 10 },
    { 1, 0, 17, 6 },
    { 2, 0, 5, 7 },
    { 3, 0, 6, 8 },
    { 4, 0, 7, 14 },
    { 14, 10, 0, 0 },
    { 9, 14, 4, 11 },
    { 9, 15, 10, 12 },
    { 9, 16, 11, 13 },
    { 9, 17, 12, 1 },
    { 10, 9, 8, 15 },
    { 11, 9, 14, 16 },
    { 12, 9, 15, 17 },
    { 13, 9, 16, 5 },
};

#include FOMT_TEXT_INCLUDE(game_menu_1.cc)

char const * const gItemStatusWrappedAsPresentTextRef =
    gText_ItemStatus_WrappedAsPresent;

#include FOMT_TEXT_INCLUDE(game_menu_2.cc)

char const * const gItemDiscardConfirmTextRef =
    gText_ItemDiscard_Confirm;

#include FOMT_TEXT_INCLUDE(game_menu_3.cc)

char const * const gItemDiscardCannotDiscardTextRef =
    gText_ItemDiscard_CannotDiscard;

#include FOMT_TEXT_INCLUDE(game_menu_4.cc)

char const * const gItemDiscardCursedTextRef =
    gText_ItemDiscard_Cursed;
