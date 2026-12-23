#include "main_menu_data.hh"

u32 const gMenuEntryIds[PAUSE_MENU_OPTION_COUNT] = {
    PAUSE_MENU_DIARY,
    PAUSE_MENU_RUCKSACK,
    PAUSE_MENU_TOWN_MAP,
    PAUSE_MENU_FARM_MAP,
    PAUSE_MENU_FARM_STATUS,
    PAUSE_MENU_RECORDS,
    PAUSE_MENU_HELP,
};

#include FOMT_TEXT_INCLUDE(main_menu_data.cc)

char const * const gMenuEntryLabels[PAUSE_MENU_OPTION_COUNT] = {
    gText_Menu_Diary,
    gText_Menu_Rucksack,
    gText_Menu_WorldMap,
    gText_Menu_FarmMap,
    gText_Menu_Earnings,
    gText_Menu_Memo,
    gText_Menu_Tutorial,
};

// This implementation allocates the menu's actual sprite owners.
#include <new>

MainMenuData::MainMenuData()
    : archive(&gMainMenuSpriteResourceArchive),
      cursor(new MainMenuSpriteResource(&archive, 7, 256))
{
    for (u32 i = 0; i < PAUSE_MENU_OPTION_COUNT; ++i)
        icons[i] = new MainMenuSpriteResource(&archive, gMenuEntryIds[i], 256);
}

MainMenuData::~MainMenuData()
{
}
