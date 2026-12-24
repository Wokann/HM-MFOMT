#ifndef INTRO_TITLE_SCREEN_LAYOUT_H
#define INTRO_TITLE_SCREEN_LAYOUT_H

// Animation indices in the title archive. Only the Japanese logo has a separate subtitle.
#if defined(LANGUAGE_JP)
#define TITLE_HAS_SUBTITLE 1
#define TITLE_LOGO_START_Y (-56)
#elif defined(LANGUAGE_US)
#define TITLE_HAS_SUBTITLE 0
#define TITLE_LOGO_START_Y (-96)
#endif

enum {
    TITLE_LOGO,
#if TITLE_HAS_SUBTITLE
    TITLE_SUBTITLE,
#endif
    TITLE_NEW_GAME,
    TITLE_NEW_GAME_SELECTED,
    TITLE_NEW_GAME_PRESSED,
    TITLE_CONTINUE,
    TITLE_CONTINUE_SELECTED,
    TITLE_CONTINUE_PRESSED,
    TITLE_COPYRIGHT,
};

enum {
    TITLE_CENTER_X       = 120,
    TITLE_SUBTITLE_Y     = 88,
    TITLE_SINGLE_ITEM_X  = 80,
    TITLE_NEW_GAME_X     = 24,
    TITLE_CONTINUE_X     = 136,
#if defined(LANGUAGE_JP)
    TITLE_MENU_Y         = 128,
    TITLE_CURSOR_Y       = 136,
#elif defined(LANGUAGE_US)
    TITLE_MENU_Y         = 112,
    TITLE_CURSOR_Y       = 120,
#endif
    TITLE_COPYRIGHT_Y    = 144,
};

// The publisher line belongs to the cartridge, independently of the menu language.
enum {
#if defined(ROM_REGION_JP)
    TITLE_COPYRIGHT_SPRITES = 6,
#elif defined(ROM_REGION_US)
    TITLE_COPYRIGHT_SPRITES = 8,
#endif
};

#define TITLE_COPYRIGHT_TILES (INCBIN_SIZE("graphics/archives/intro_title_screen/title_copyright.4bpp") / TILE_SIZE_4BPP)

#endif
