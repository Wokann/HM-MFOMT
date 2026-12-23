#ifndef MAIN_MENU_DATA_HH
#define MAIN_MENU_DATA_HH

#include "ui_text_window.hh"
#include "ui_text_rows.hh"
#include "smart_ptr.hh"
#include "resource_handle.hh"
#include "obj_palette_collection.hh"
#include "obj_tile_collection.hh"
#include "hardware_dma.hh"

enum PauseMenuOption {
    PAUSE_MENU_DIARY = 0,
    PAUSE_MENU_RUCKSACK = 1,
    PAUSE_MENU_TOWN_MAP = 2,
    PAUSE_MENU_FARM_MAP = 3,
    PAUSE_MENU_FARM_STATUS = 4,
    PAUSE_MENU_RECORDS = 5,
    PAUSE_MENU_HELP = 6,
    PAUSE_MENU_OPTION_COUNT,
};

struct MainMenuSpriteResource {
    ObjTileCollectionEntry tiles;
    HardwareDmaCopyLink upload;
    IndexedResourceHandle handle;

    MainMenuSpriteResource(IndexedResourceProvider * provider, u32 index, i32 delta)
        : tiles(2), upload(), handle(provider, index, delta) {}
};

struct MainMenuLabelRenderer {
    UiTextTileBuffer<12> buffer;
    ObjTileCollectionEntry tiles[3];
    HardwareDmaCopyLink uploads[6];

    MainMenuLabelRenderer()
    {
        for (u32 i = 0; i < 3; ++i) {
            tiles[i].Reset(3);
        }
    }
};

struct MainMenuData {
    IndexedResourceArchive archive;
    ObjPaletteCollectionEntry palette;
    HardwareDmaCopyLink palette_upload;
    SmartPtr<MainMenuSpriteResource> cursor;
    SmartPtr<MainMenuSpriteResource> icons[PAUSE_MENU_OPTION_COUNT];
    MainMenuLabelRenderer label;

    MainMenuData();
    ~MainMenuData();
};

extern u32 const gMenuEntryIds[PAUSE_MENU_OPTION_COUNT];
extern char const gText_Menu_Diary[];
extern char const gText_Menu_Rucksack[];
extern char const gText_Menu_WorldMap[];
extern char const gText_Menu_FarmMap[];
extern char const gText_Menu_Earnings[];
extern char const gText_Menu_Memo[];
extern char const gText_Menu_Tutorial[];
extern char const * const gMenuEntryLabels[PAUSE_MENU_OPTION_COUNT];

#endif // MAIN_MENU_DATA_HH
