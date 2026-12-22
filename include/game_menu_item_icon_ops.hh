#ifndef GAME_MENU_ITEM_ICON_OPS_HH
#define GAME_MENU_ITEM_ICON_OPS_HH

#include "game_menu_panels.hh"

inline IndexedResourceTileUnit const * GameMenuItemIcon::GetTiles() const
{
    return tiles;
}

inline IndexedResourcePaletteBank const * GameMenuItemIcon::GetPalette() const
{
    return palette;
}

#endif
