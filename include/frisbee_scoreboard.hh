#ifndef FRISBEE_SCOREBOARD_HH
#define FRISBEE_SCOREBOARD_HH

#include "config.h"
#include "animal_festival_ranking.hh"
#include "scene.hh"
#include "smart_ptr.hh"

#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "resource_archive.hh"
#include "resource_handle.hh"
#include "hardware_input.hh"
#include "obj_palette_pool.hh"
#include "obj_tile_collection.hh"

enum FrisbeeScoreboardPhase {
    FRISBEE_SCOREBOARD_WAIT_FOR_FADE_IN,
    FRISBEE_SCOREBOARD_SCROLL,
    FRISBEE_SCOREBOARD_START_FADE_OUT,
    FRISBEE_SCOREBOARD_WAIT_FOR_FADE_OUT,
};

enum {
    FRISBEE_SCOREBOARD_SCROLL_STEP = 4,
    FRISBEE_SCOREBOARD_MAX_SCROLL = 32,
};

enum {
    FRISBEE_GLYPH_DECIMAL_POINT = 10,
    FRISBEE_GLYPH_METERS = 11,
    FRISBEE_GLYPH_RANK_MARK = 12,
    FRISBEE_GLYPH_FIRST_TILE = 0xC0,
    FRISBEE_GLYPH_TILE_BASE = (2 << 12) | FRISBEE_GLYPH_FIRST_TILE,
};

#if defined(LANGUAGE_JP)
enum {
    FRISBEE_RANK_GLYPH_WIDTH = 2,
    FRISBEE_HEADING_WIDTH = 22,
    FRISBEE_HEADING_COLUMN = 4,
    FRISBEE_RANK_TENS_COLUMN = 0,
    FRISBEE_RANK_ONES_COLUMN = 2,
    FRISBEE_RANK_MARK_COLUMN = 4
};
#elif defined(LANGUAGE_US)
enum {
    FRISBEE_RANK_GLYPH_WIDTH = 1,
    FRISBEE_HEADING_WIDTH = 27,
    FRISBEE_HEADING_COLUMN = 2,
    FRISBEE_RANK_TENS_COLUMN = 2,
    FRISBEE_RANK_ONES_COLUMN = 4,
    FRISBEE_RANK_MARK_COLUMN = 1
};
#endif

#if defined(LANGUAGE_JP) && !defined(I18N)
#define FRISBEE_SCOREBOARD_CONTESTANT_NAME_WIDTH 13
#else
#define FRISBEE_SCOREBOARD_CONTESTANT_NAME_WIDTH 14
#endif

extern char const gText_FrisbeeScoreboard_ContestantNames[FRISBEE_SCOREBOARD_CONTESTANT_COUNT][FRISBEE_SCOREBOARD_CONTESTANT_NAME_WIDTH];
extern u16 const gFrisbeeScoreboardCharacterCodes[];

extern char const gText_Frisbee_TournamentScoreboard[];
struct GameStateSaveImage;

// Each resource handle is followed by its native sprite parameters.
// The final word is not initialized by this constructor; its meaning is unknown.
struct FrisbeeScoreboardSpriteState {
    IndexedResourceHandle resource;
    IndexedResourceSpriteParameters parameters;
    u32 arrow_unknown_word;
    FrisbeeScoreboardSpriteState(IndexedResourceProvider * archive, u32 index)
        : resource(archive, index, 256), parameters() {}
};

#pragma interface "frisbee_scoreboard.hh"
struct FrisbeeScoreboardCore;

struct FrisbeeScoreboardScene : AScene {
    FrisbeeScoreboardScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~FrisbeeScoreboardScene();
    virtual SceneTransitionOwner Run();
    SmartPtr<FrisbeeScoreboardCore> core;
    SceneTransitionOwner continuation;

private:
    FrisbeeScoreboardScene(FrisbeeScoreboardScene const &);
    FrisbeeScoreboardScene & operator=(FrisbeeScoreboardScene const &);
};

// Unknown bytes below are runtime RAM, not recovered ROM data or padding.
struct FrisbeeScoreboardCore : HardwareContext {
    FrisbeeScoreboardCore(GameStateSaveImage * image);
    SceneTransitionOwner Run();
    void InitializeDisplay();
    void UpdateArrows();
    GameStateSaveImage * save;
    HardwareMusicPlayerSlot music_player;
    IndexedResourceArchive arrow_archive;
    FrisbeeScoreboardSpriteState up_arrow;
    FrisbeeScoreboardSpriteState down_arrow;
    ObjTileCollectionEntry sprite_tiles;
    ObjPaletteCollectionEntry obj_palette_collection;
    u16 tilemap[32][32];
    i16 scroll_y;
    i32 phase;
};

// Place one pre-rendered glyph in the core's 32-column tilemap. JP glyphs
// occupy two columns; western glyphs occupy one. Both use two tile rows.
extern "C" void WriteFrisbeeScoreboardGlyphTiles(FrisbeeScoreboardCore * core,
    unsigned x, unsigned y, unsigned glyph);

#endif // FRISBEE_SCOREBOARD_HH
