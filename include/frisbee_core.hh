#ifndef FRISBEE_CORE_HH
#define FRISBEE_CORE_HH

#include "scene.hh"

#include "hardware_context.hh"
#include "hardware_sound.hh"
#include "resource_archive.hh"
#include "resource_handle.hh"
#include "ui_state.hh"
#include "smart_ptr.hh"
#include "item.hh"

// The uploaded interface archive has one tile offset per sprite group.
#define FRISBEE_INTERFACE_GROUP_COUNT 27

// Native throw results indexed by the gauge and the dog's saved values.
extern u8 const gFrisbeePracticeRefusalChance[5][6];
extern u8 const gFrisbeeThrowFailedRollOutcomes[12][11];
extern u8 const gFrisbeeThrowPassedRollOutcomes[12][11];
extern u16 const gFrisbeeContestantPaletteResourceIds[];
extern u8 const gAnimalFestivalRewardChanceWeights[];
extern u32 const gAnimalFestivalRewardArticleIds[];

// Compressed background streams and the native palette bank source.
extern u8 const gFrisbeeBackgroundTilemap[];
extern u8 const gFrisbeeOverlayTilemap[];
extern u8 const gFrisbeeOverlayTopTilemap[];
extern u8 const gBeachBackgroundTiles[];
extern u16 const gFrisbeeBackgroundPalettes[];
extern u8 const gFrisbeeBackgroundAnimationTiles[];

// Static UI text used by the Frisbee practice and tournament flow.
extern char const gText_Frisbee_ExplanationQuestion[];
extern char const gText_Frisbee_Yes[];
extern char const gText_Frisbee_No[];
extern char const gText_Frisbee_ExplanationCursorTiming[];
extern char const gText_Frisbee_ExplanationGreenZone[];
extern char const gText_Frisbee_ExplanationRedZone[];
extern char const gText_Frisbee_ExplanationPractice[];
extern char const gText_Frisbee_ExplanationTournament[];
extern char const gText_Frisbee_ExplainAgain[];
extern char const gText_Frisbee_ThrowAgain[];
extern char const gText_Frisbee_TournamentFinished[];
extern char const gText_Frisbee_PlayAgain[];
extern char const gText_Frisbee_DogNoLongerWantsToPlay[];
extern char const gText_Frisbee_FoundItem[];
extern char const gText_Frisbee_FoundNothing[];

struct GameStateSaveImage;

// FF substitutes the Article found by the dog. The native variable store
// owns the 16-bit item ID; the returned substitution is limited to 31 bytes.
#pragma interface "frisbee.hh"
struct FrisbeeTextVariables : ScriptTextVariableStore {
    inline FrisbeeTextVariables();
    virtual ~FrisbeeTextVariables() {}
    virtual UiTextSubstitution Lookup(u32 code);
    u16 article_id;
};

struct FrisbeeSpriteState {
    inline FrisbeeSpriteState(IndexedResourceProvider * provider, u32 index);
    IndexedResourceHandle resource;
    IndexedResourceSpriteParameters parameters;
    IndexedResourceUpdateResult animation_update;
    u8 visible;
};

struct FrisbeeSpriteTiles {
    inline FrisbeeSpriteTiles();
    ObjTileCollectionEntry tiles;
    ObjPaletteCollectionEntry palette;
};

// Each bank starts empty; the paired owner allocates them after construction.
struct FrisbeePaletteSlot : ObjPaletteCollectionEntry {
    inline FrisbeePaletteSlot();
};

struct FrisbeePalettePairTiles {
    inline FrisbeePalettePairTiles();
    ObjTileCollectionEntry tiles;
    FrisbeePaletteSlot palettes[2];
};

#pragma interface "frisbee.hh"

// Sixteen contest sprites: horizontal course position and resource-variant index.
struct FrisbeeContestMarker {
    i16 position;
    u16 kind;
};

#pragma interface "frisbee_core.hh"
// Preserve the native cleanup's archive address allocation.
template <>
inline SmartPtr<UiStateOwner>::~SmartPtr()
{
    uptr const address = reinterpret_cast<uptr>(inner);
    delete reinterpret_cast<UiStateOwner *>(address + (address % 2u) / 2u);
}
#pragma interface "frisbee.hh"

// Owned resources are released in reverse construction order. The remaining
// unknown RAM contains native game state, not invented padding or ROM data.
struct FrisbeeCore : HardwareContext {
    FrisbeeCore(GameStateSaveImage * image, bool contest);
    SceneTransitionOwner Run();
    void UpdatePowerGauge(i32 power);
    GameStateSaveImage * save;
    u32 unk_00C;
    SmartPtr<UiStateOwner> ui_state;
    HardwareMusicPlayerSlot music_player_1;
    HardwareMusicPlayerSlot music_player_0;
    HardwareMusicPlayerSlot music_player_2;
    IndexedResourceArchive actor_archive;
    IndexedResourceArchive interface_archive;
    IndexedResourceArchive direction_arrow_archive;
    IndexedResourceArchive start_banner_archive;
    IndexedResourceArchive pause_banner_archive;
    IndexedResourceArchive miss_banner_archive;
    IndexedResourceArchive common_archive;
    IndexedResourceArchive good_banner_archive;
    IndexedResourceArchive dust_puff_archive;
    IndexedResourceArchive emotion_bubble_archive;
    FrisbeeSpriteState sprite_200;
    FrisbeeSpriteState sprite_238;
    FrisbeeSpriteState sprite_270;
    FrisbeeSpriteState sprite_2A8;
    FrisbeeSpriteState sprite_2E0;
    FrisbeeSpriteState sprite_318;
    FrisbeeSpriteState sprite_350;
    FrisbeeSpriteState sprite_388;
    FrisbeeSpriteState sprite_3C0;
    FrisbeeSpriteState sprite_3F8;
    FrisbeeSpriteState sprite_430;
    ObjTileCollectionEntry tiles_468;
    ObjPaletteCollectionEntry palette_470;
    ObjTileCollectionEntry interface_sprite_tiles;
    ObjPaletteCollectionEntry interface_sprite_palette;
    ObjTileCollectionEntry tiles_488;
    ObjPaletteCollectionEntry palette_490;
    ObjTileCollectionEntry tiles_498;
    ObjPaletteCollectionEntry palette_4A0;
    ObjTileCollectionEntry tiles_4A8;
    ObjPaletteCollectionEntry palette_4B0;
    ObjTileCollectionEntry tiles_4B8;
    ObjPaletteCollectionEntry palette_4C0;
    ObjTileCollectionEntry tiles_4C8;
    ObjTileCollectionEntry tiles_4D0;
    ObjPaletteCollectionEntry palette_4D8;
    ObjTileCollectionEntry tiles_4E0;
    ObjPaletteCollectionEntry palette_4E8;
    ObjTileCollectionEntry tiles_4F0;
    ObjPaletteCollectionEntry palette_4F8;
    FrisbeeSpriteTiles sprite_tiles[4];
    FrisbeePalettePairTiles palette_pair_tiles;
    u32 background_animation_tiles[4][48 * TILE_SIZE_4BPP / sizeof(u32)];
    u8 background_animation_frame;
    u8 background_animation_tick;
    // Loaded by the background initializer and copied to BG screen block30.
    u16 background_tilemap[20][32];
    u8 unk_225A[2];
    u32 round_banner;
    u32 loaded_round_banner;
    i16 dog_gauge_limit;
    i16 dog_affection;
    // Positions use 16.16 fixed point; course_scroll_x is in whole pixels.
    i32 dog_x;
    i32 dog_y;
    i32 throw_distance;
    i32 dog_target_speed;
    i32 dog_initial_target_speed;
    i32 dog_speed;
    i32 dog_jump_velocity;
    i32 dog_action_timer;
    i16 dog_animation_id;
    i16 previous_dog_animation_id;
    u16 reward_icon_rise;
    u16 dog_movement_flags;
    i16 throw_outcome;
    i16 dog_action_phase;
    i32 disc_x;
    i32 disc_y;
    i32 disc_flight_progress;
    i32 disc_flight_distance;
    i32 disc_progress_step;
    i32 disc_progress_decay;
    i32 disc_descent_interval;
    i32 disc_next_descent_progress;
    i32 disc_descent_end_progress;
    i32 disc_next_rise_progress;
    i32 disc_rise_interval;
    i16 disc_phase;
    i16 disc_landing_effect_started;
    i16 best_distance;
    i16 last_distance;
    i16 first_throw_distance;
    i16 second_throw_distance;
    u8 visible_distance_flags;
    u8 distance_flash_mask;
    u8 distance_flash_timer;
    u8 unk_22CF;
    i32 power_gauge_velocity;
    i32 power_gauge_acceleration;
    i16 power_gauge_cursor_y;
    i16 previous_power_gauge_cursor_y;
    u8 power_gauge_endpoint_y;
    u8 unk_22DD;
    i16 power_gauge_sweep_count;
    FrisbeeContestMarker contest_markers[16];
    u8 throw_animation_groups;
    u8 pause_flags;
    i16 countdown_frames;
    bool contest;
    u8 round_throw_count;
    u8 daily_throw_count;
    u8 unk_2327;
    i16 round_phase;
    i16 round_action_phase;
    i16 dialogue_phase;
    i16 dialogue_choice;
    u16 course_scroll_x;
    u8 unk_2332[2];
    u32 interface_sprite_tile_offsets[FRISBEE_INTERFACE_GROUP_COUNT];
    FrisbeeTextVariables text_variables;
};

#pragma interface "frisbee.hh"




#endif // FRISBEE_CORE_HH
