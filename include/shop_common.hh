#ifndef SHOP_COMMON_HH
#define SHOP_COMMON_HH

#include "hardware_context.hh"
#include "smart_ptr.hh"
#include "hardware_dma.hh"
#include "hardware_sound.hh"
#include "scroll_state.hh"
#include "ui_state.hh"
#include "ui_vcount.hh"
#include "ui_quantity_selector.hh"
#include "resource_handle.hh"
#include "obj_tile_collection_storage.hh"
#include "obj_palette_pool.hh"
#include "ui_text_rows.hh"

enum {
    SHOP_LIST_CAPACITY = 40,
    SHOP_FIRST_ROW_Y = 40,
    SHOP_SECOND_ROW_Y = 56,
    SHOP_THIRD_ROW_Y = 72,
    SHOP_FOURTH_ROW_Y = 88,
    SHOP_ABOVE_FIRST_ROW_Y = 24,
    SHOP_ROW_HEIGHT = 16,
    SHOP_SCROLL_PIXELS_PER_FRAME = 4,
    SHOP_SCROLL_FRAMES_PER_ROW = SHOP_ROW_HEIGHT / SHOP_SCROLL_PIXELS_PER_FRAME,
    SHOP_VIEWPORT_HEIGHT = 160,
    SHOP_HEADER_LAST_SCANLINE = SHOP_ABOVE_FIRST_ROW_Y - 1,
    SHOP_VIEWPORT_LAST_SCANLINE = SHOP_VIEWPORT_HEIGHT - 1,
    SHOP_PRICE_COLUMN = 25,
    SHOP_PRICE_FIRST_TILE = 0xA0,
    SHOP_LABEL_FIRST_TILE = 0xD0,
    SHOP_QUANTITY_SELECTOR_COLUMN = 5,
};

struct GameStateSaveImage;

static inline DmaTransferDescriptor const & MakeShopTransfer(DmaTransferDescriptor & transfer,
    void const * source, void * destination, u32 size)
{
    // Pass the address of the local descriptor independently of the SetCopy return register.
    transfer.SetCopy(source, destination, size);
    return transfer;
}

// Overrides provide the icon and description directly. Other entries use a Food id.
struct ShopMealMenuEntry {
    u32 food_or_icon_id;
    u32 price;
    char const * description_override;
    u32 uses_description_override;
    i32 stamina_change;
    i32 fatigue_change;
    u32 is_water_or_milk;
};

struct ShopMealOrder {
    u32 icon_id;
    u32 is_water_or_milk;
    i32 stamina_change;
    i32 fatigue_change;
};

// Shop rows and catalog indices are plain records. Unused slots are left
// uninitialized, and insertion and erasure operate on the counted range.
template<class T, u32 Capacity>
struct ShopScreenList {
    u32 count;
    T entries[Capacity];

    ShopScreenList() : count(0) {}
    ~ShopScreenList() { destroy_ptrs(Begin(), End()); }
    u32 Size() const { return count; }
    T * Begin() { return entries; }
    T * End() { return entries + count; }
    void PushBack(T const & value)
    {
        if (count < Capacity) {
            new (End()) T(value);
            ++count;
        }
    }
    void Erase(T * position)
    {
        if (count != 0) {
            T * last = End();
            if (position + 1 != last) {
                typedef typename __type_traits<T>::has_trivial_assignment_operator Trait;
                copy_ptrs_inl(position + 1, last, position, Trait());
            }
            (last - 1)->~T();
            --count;
        }
    }
    T & operator[](u32 index)
    {
        return entries[index];
    }
};

// The native list stores forty 16-byte rows, followed by forty catalog indices.
// Rows reference native 4bpp tiles and an independent palette.
struct ShopScreenRow {
    i16 y;
    i32 x;
    // DMA sources may be static icon arrays or ranges from a resource group.
    void const * tiles;
    void const * palette;
};

struct ShopScreenSprite {
    explicit ShopScreenSprite(IndexedResourceProvider * provider, u32 index = 0)
        : x(0), y(0), handle(provider, index, 0x100), visible(0) {}
    i16 x;
    i16 y;
    IndexedResourceHandle handle;
    IndexedResourceSpriteParameters parameters;
    u8 visible;
};

// The cursor has a word-sized vertical position, unlike the other sprites.
// Cursor Y is initialized as its own word-sized position value.
struct ShopScreenCursorY {
    i32 value;
    ShopScreenCursorY(i32 initial) : value(initial) {}
};
struct ShopScreenCursor {
    explicit ShopScreenCursor(IndexedResourceProvider * provider)
        : x(12), y(SHOP_FIRST_ROW_Y), handle(provider, 0, ANIMATION_STEP_NORMAL), visible(1), scroll_frames(0) {}
    i16 x;
    ShopScreenCursorY y;
    IndexedResourceHandle handle;
    IndexedResourceSpriteParameters parameters;
    u8 visible;
    i32 scroll_frames;
};

// Item palette owners are empty during construction, then reset with their tile slots.
struct ShopScreenItemPalette : ObjPaletteCollectionEntry {
    ShopScreenItemPalette() : ObjPaletteCollectionEntry(false) {}
};

#pragma interface "shop_common.hh"
struct ShopScreenCore : HardwareContext {
    explicit ShopScreenCore(GameStateSaveImage * image);
    virtual ~ShopScreenCore();

    GameStateSaveImage * save;
    i16 scroll_y;
    u32 selected_row;
    i32 previous_selected_row;
    HardwareMusicPlayerSlot music;
    SmartPtr<ScrollState> scroll;
    // Fixed native capacities, not counts of the current shop's ROM catalog.
    ShopScreenList<ShopScreenRow, SHOP_LIST_CAPACITY> rows;
    ShopScreenList<u32, SHOP_LIST_CAPACITY> catalog;
    UiStateOwner dialog;
    i32 previous_dialog_state;
    i32 dialog_state;
    ObjTileCollectionEntry money_label_tiles;
    ObjPaletteCollectionEntry money_label_palette;
    ObjTileCollectionEntry cursor_tiles;
    ObjPaletteCollectionEntry cursor_palette;
    ObjTileCollectionEntry up_arrow_tiles;
    ObjTileCollectionEntry down_arrow_tiles;
    ObjPaletteCollectionEntry navigation_arrow_palette;
    ObjTileCollectionEntry quantity_up_arrow_tiles;
    ObjTileCollectionEntry quantity_down_arrow_tiles;
    ObjPaletteCollectionEntry quantity_arrow_palette;
    ObjTileCollectionEntry item_tiles[9];
    ShopScreenItemPalette item_palettes[9];
    // This mask uses SetInterruptNestingMask, not InterruptGuard's API.
    u16 interrupt_mask;
    UiVCountBinding vcount;
    UiTextTileBuffer<2> gold_unit;
    IndexedResourceArchive arrow_archive;
    IndexedResourceArchive cursor_archive;
    IndexedResourceArchive quantity_arrow_archive;
    ShopScreenSprite up_arrow;
    ShopScreenSprite down_arrow;
    ShopScreenSprite quantity_up_arrow;
    ShopScreenSprite quantity_down_arrow;
    ShopScreenCursor cursor;
    UiPurchaseQuantitySelector quantity_selector;
    u8 confirm_pending;
    u8 confirm_ready;
    u8 cancel_pending;
    u8 cancel_ready;
};

EXTERN_C
void DrawShopMoney(ShopScreenCore * core);
void InitializeShopScreenDisplay(ShopScreenCore * core);
void UpdateShopInputState(ShopScreenCore * core, u32 row_count);
void UpdateShopScreenDisplay(ShopScreenCore * core);
void UpdateUiVCount(ShopScreenCore * core);
EXTERN_C_END

extern u16 const gShopDigitGlyphs[10];
extern char const gText_ShopCommon_GoldUnit[];
extern char const gText_ShopCommon_QuantitySuffix[];
extern char const * const gShopCommonQuantitySuffixTextRef;
extern char const gText_ShopCommon_OwnedQuantityLabel[];
extern char const * const gShopCommonOwnedQuantityLabelTextRef;

#endif // SHOP_COMMON_HH
