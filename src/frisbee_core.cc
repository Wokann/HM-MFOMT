#include <stddef.h>
#include "constants/animations.h"
#include "constants/articles.h"
#include "constants/characters.h"
#include "constants/object_icons.h"
#include "constants/songs.h"
#include "allocation_failure.hh"
#include "frisbee_core.hh"
#include "player_outfit_palettes.h"
#include "utility/algorithm.hh"
#include "utility/container_algorithms.hh"
#include "new.hh"
#include "thumb_register_scope.h"
#include "hardware_blend_owner.hh"
#include "hardware_dma_queue.hh"
#include "hardware_display_state.hh"
#include "compression.hh"
#include "game_state_types.hh"
#include "hardware_input.hh"
#include "gbasvc.h"
#include "obj_tile_collection.hh"
#include "obj_palette_collection.hh"

// Rows are 50-point affection bands. Columns are daily throws capped at five.
extern u8 const gFrisbeePracticeRefusalChance[FRISBEE_AFFECTION_BAND_COUNT][FRISBEE_PRACTICE_THROW_CAP + 1] ALIGN(1) = {
    {   0,  50, 100, 100, 100, 100 },
    {   0,  10, 100, 100, 100, 100 },
    {   0,   0,  50, 100, 100, 100 },
    {   0,   0,   0,  50, 100, 100 },
    {   0,   0,   0,   0,  50, 100 },
};

// Rows are eight-pixel cursor bands. Columns are 25-point dog skill bands.
extern u8 const gFrisbeeThrowFailedRollOutcomes[FRISBEE_CURSOR_BAND_COUNT][FRISBEE_SKILL_BAND_COUNT] ALIGN(1) = {
    { 2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3 },
    { 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3 },
    { 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3 },
    { 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3 },
    { 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3 },
    { 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3 },
    { 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
};

extern u8 const gFrisbeeThrowPassedRollOutcomes[FRISBEE_CURSOR_BAND_COUNT][FRISBEE_SKILL_BAND_COUNT] ALIGN(1) = {
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2 },
    { 0, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 0, 3, 3, 3, 3, 3, 3 },
    { 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
};

// Both native resource-selection readers load these IDs with LDRH.
extern u16 const gFrisbeeContestMarkerAnimations[] ALIGN(2) = {
    ANIMATION_FESTIVAL_CONTESTANT_0_WIN_UP,
    ANIMATION_FESTIVAL_CONTESTANT_1_WIN_UP,
    ANIMATION_FESTIVAL_CONTESTANT_2_WIN_UP,
};

extern u8 const gAnimalFestivalRewardChanceWeights[] ALIGN(1) = {
    3, 10, 10, 15, 20, 20, 12, 10,
};

extern u32 const gAnimalFestivalRewardArticleIds[] ALIGN(4) = {
    ITEM_ARTICLE_FOSSIL_OF_FISH,
    ITEM_ARTICLE_AGATE,
    ITEM_ARTICLE_GOLD,
    ITEM_ARTICLE_SILVER,
    ITEM_ARTICLE_COPPER,
    ITEM_ARTICLE_BRANCHES,
    ITEM_ARTICLE_FISH_BONES,
    ITEM_ARTICLE_EMPTY_CAN,
};

#include FOMT_TEXT_INCLUDE(frisbee_core.cc)

inline FrisbeeTextVariables::FrisbeeTextVariables() : article_id(0) {}

inline FrisbeePaletteSlot::FrisbeePaletteSlot() : ObjPaletteCollectionEntry(false) {}

inline FrisbeeSpriteState::FrisbeeSpriteState(IndexedResourceProvider * provider, u32 index)
    : resource(provider, index, 0x100), visible(0) {}

inline FrisbeeSpriteTiles::FrisbeeSpriteTiles() : tiles(4), palette(false) {}

inline FrisbeePalettePairTiles::FrisbeePalettePairTiles() : tiles(4)
{
    for (u32 i = 0; i < ARRAY_COUNT(palettes); ++i)
        palettes[i].Reset();
}

FrisbeeCore::FrisbeeCore(GameStateSaveImage * image, bool is_contest)
    : HardwareContext(HardwareInputRepeatParameters(30, 1)), save(image), window_mode(0),
      ui_state(new UiStateOwner(0, 31, 0, window_mode, ObjTileCollection(), ObjPaletteCollection())),
      music_player_1(1), music_player_0(0), music_player_2(2),
      actor_archive(&gActorIndexedResourceArchive),
      interface_archive(&gFrisbeeInterfaceSpriteArchive), direction_arrow_archive(&gFrisbeeDirectionArrowArchive),
      start_banner_archive(&gMinigameStartBannerArchive), pause_banner_archive(&gMinigamePauseBannerArchive),
      miss_banner_archive(&gMinigameMissBannerArchive),
      common_archive(&gCommonIndexedResourceArchive),
      good_banner_archive(&gFrisbeeGoodBannerArchive), dust_puff_archive(&gMinigameDustPuffArchive),
      emotion_bubble_archive(&gCharacterEmotionBubbleArchive),
      player_sprite(&actor_archive, ANIMATION_PLAYER_FRISBEE_INITIAL),
      dog_sprite(&actor_archive, ANIMATION_FARM_DOG_IDLE_RIGHT),
      interface_sprite(&interface_archive, 0), direction_arrow_sprite(&direction_arrow_archive, 0),
      shadow_sprite(&actor_archive, ANIMATION_SHADOW_SMALL_ANIMAL), disc_sprite(&common_archive, ICON_ARTICLE_FRISBEE),
      dog_dust_sprite(&dust_puff_archive, 1), disc_landing_sprite(&dust_puff_archive, 2),
      contest_marker_sprite(&actor_archive, ANIMATION_FESTIVAL_CONTESTANT_1_WIN_UP),
      emotion_bubble_sprite(&emotion_bubble_archive, 2),
      reward_sprite(&common_archive, 170),
      dog_tiles(4), dog_palette(),
      interface_sprite_tiles(7), interface_sprite_palette(),
      direction_arrow_tiles(3), direction_arrow_palette(),
      banner_tiles(6), banner_palette(),
      shadow_tiles(2), shadow_palette(),
      disc_tiles(2), disc_palette(),
      dog_dust_tiles(3), disc_landing_tiles(3), dust_palette(),
      emotion_bubble_tiles(3), emotion_bubble_palette(false),
      reward_tiles(3), reward_palette(false),
      contest(is_contest)
{
    dog_gauge_limit = save->dog.frisbee_gauge_limit;
    dog_affection = save->dog.GetAffection();
    round_banner = FRISBEE_ROUND_BANNER_NONE;
    loaded_round_banner = FRISBEE_ROUND_BANNER_NONE;
    background_animation_frame = 0;
    background_animation_tick = 0;
    first_throw_distance = 0;
    second_throw_distance = 0;
    last_distance = save->dog.frisbee_record;
    visible_distance_flags = FRISBEE_DISTANCE_ALL;
    distance_flash_mask = 0;
    distance_flash_timer = 0;
    round_throw_count = 0;
    daily_throw_count = save->dog.frisbee_throws_today;
    pause_flags = 0;
    dialogue_phase = FRISBEE_DIALOGUE_FINISHED;
}

extern "C" void LoadFrisbeeBackground(FrisbeeCore * core);
extern "C" void InitializeFrisbeeInterfaceResources(FrisbeeCore * core);
extern "C" i32 UpdateFrisbeeRound(FrisbeeCore * core);
extern "C" void DrawFrisbeeRound(FrisbeeCore * core);
static void UpdateFrisbeeDialogue(FrisbeeCore * core);

SceneTransitionOwner FrisbeeCore::Run()
{
    HardwareDisplayRegisterValue display_value;
    u32 throw_finished = 0;

    EnableHardwareForcedBlank(this);
    GetHardwareDisplayState(&state)->registers.blend.control =
        (display_value.value = BLDCNT_TGT1_ALL | BLDCNT_EFFECT_LIGHTEN);
    GetHardwareDisplayState(&state)->registers.blend_brightness = (display_value.value = 16);
    HardwareBlendOwner fade(new HardwareBlendObject(GetHardwareDisplayState(&state)));
    LoadFrisbeeBackground(this);
    InitializeFrisbeeInterfaceResources(this);
    previous_dog_animation_id = ANIMATION_FARM_DOG_IDLE_RIGHT;
    music_player_0.Start(AUDIO_BGM_FESTIVAL_HORSE_RACE_MINIGAME);

    round_phase = FRISBEE_ROUND_OPEN;
    bool finished = false;
    i32 restart = FRISBEE_RUN_FINISH;

    do {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        rand();

        if (pause_flags & FRISBEE_ROUND_PAUSE_AVAILABLE) {
            if (static_cast<u16>(GetHardwarePressedKeys(&state) & START_BUTTON)) {
                pause_flags ^= FRISBEE_ROUND_PAUSED;
                music_player_2.Start(AUDIO_SFX_ATTENTION_CHIME);
            }
            if (pause_flags & FRISBEE_ROUND_PAUSED) {
                DrawFrisbeeRound(this);
                continue;
            }
        }

        switch (round_phase) {
        case FRISBEE_ROUND_OPEN:
        case FRISBEE_ROUND_RESTART: {
            dog_x = 96 << 16;
            dog_y = 80 << 16;
            throw_outcome = FRISBEE_THROW_NONE;
            dog_movement_flags = 0;
            dog_animation_id = ANIMATION_FARM_DOG_IDLE_RIGHT;
            course_scroll_x = 0;
            power_gauge_cursor_y = FRISBEE_GAUGE_BOTTOM_Y;
            best_distance = 0;
            if (restart == FRISBEE_RUN_RESTART_AFTER_EXPLANATION) {
                UpdatePowerGauge(dog_gauge_limit);
                round_phase = FRISBEE_ROUND_WAIT_FOR_RESTART_FADE;
            } else {
                UpdatePowerGauge(128);
                round_phase = FRISBEE_ROUND_WAIT_FOR_INITIAL_FADE;
            }
            disc_sprite.visible = 0;
            disc_landing_effect_started = 0;
            round_action_phase = FRISBEE_ACTION_LOAD_IDLE;
            disc_phase = FRISBEE_DISC_REST;
            dog_action_phase = FRISBEE_DOG_WAIT_FOR_THROW;

            HardwareBlendObject * effect = fade.object;
            i16 step = BLEND_STEP_NORMAL;
            effect->blend.Begin(step, BLEND_MODE_LIGHTEN, 1);
            GetHardwareCommandList(&state)->Append(fade.object);
            break;
        }

        case FRISBEE_ROUND_WAIT_FOR_INITIAL_FADE: {
            if (fade.IsQueued())
                break;
            dialogue_phase = FRISBEE_DIALOGUE_REQUEST_WINDOW;
            if (restart == FRISBEE_RUN_FINISH) {
                round_phase = FRISBEE_ROUND_ASK_FOR_EXPLANATION;
                break;
            }
            round_phase = FRISBEE_ROUND_DESCRIBE_TIMING;
            break;
        }

        case FRISBEE_ROUND_ASK_FOR_EXPLANATION:
            if (dialogue_phase != FRISBEE_DIALOGUE_FINISHED)
                break;
            if (dialogue_choice == 1) {
                pause_flags = 0;
                restart = FRISBEE_RUN_RESTART_AFTER_EXPLANATION;
                round_phase = FRISBEE_ROUND_CLOSE;
            } else {
                round_action_phase = FRISBEE_ACTION_START_GAUGE;
                round_phase = FRISBEE_ROUND_DESCRIBE_TIMING;
            }
            break;

        case FRISBEE_ROUND_DESCRIBE_TIMING:
            if (dialogue_phase != FRISBEE_DIALOGUE_FINISHED)
                break;
            round_action_phase = FRISBEE_ACTION_START_GAUGE;
            round_phase = FRISBEE_ROUND_DEMONSTRATE_GAUGE;
            break;

        case FRISBEE_ROUND_DEMONSTRATE_GAUGE:
            if (power_gauge_sweep_count > 2 && power_gauge_cursor_y <= 111) {
                pause_flags = FRISBEE_ROUND_PAUSED;
                dialogue_phase = FRISBEE_DIALOGUE_REQUEST_WINDOW;
                round_phase = FRISBEE_ROUND_DESCRIBE_GREEN_ZONE;
            }
            break;

        case FRISBEE_ROUND_DESCRIBE_GREEN_ZONE:
            if (dialogue_phase != FRISBEE_DIALOGUE_FINISHED)
                break;
            dialogue_phase = FRISBEE_DIALOGUE_REQUEST_WINDOW;
            round_phase = FRISBEE_ROUND_DESCRIBE_RED_ZONE;
            break;

        case FRISBEE_ROUND_DESCRIBE_RED_ZONE:
            if (dialogue_phase != FRISBEE_DIALOGUE_FINISHED)
                break;
            dialogue_phase = FRISBEE_DIALOGUE_REQUEST_WINDOW;
            if (!contest)
                round_phase = FRISBEE_ROUND_DESCRIBE_PRACTICE;
            else
                round_phase = FRISBEE_ROUND_DESCRIBE_TOURNAMENT;
            break;

        case FRISBEE_ROUND_DESCRIBE_PRACTICE:
        case FRISBEE_ROUND_DESCRIBE_TOURNAMENT:
        case FRISBEE_ROUND_REPEAT_EXPLANATION:
            if (dialogue_phase != FRISBEE_DIALOGUE_FINISHED)
                break;
            if (dialogue_choice == 0) {
                restart = FRISBEE_RUN_RESTART_AFTER_EXPLANATION;
            } else {
                pause_flags = 0;
                round_action_phase = FRISBEE_ACTION_READY;
                restart = FRISBEE_RUN_RESTART_EXPLANATION;
            }
            round_phase = FRISBEE_ROUND_CLOSE;
            break;

        case FRISBEE_ROUND_WAIT_FOR_RESTART_FADE: {
            if (fade.IsQueued())
                break;
            pause_flags = 0;
            round_action_phase = FRISBEE_ACTION_READY;
            countdown_frames = 60;
            round_phase = FRISBEE_ROUND_START_COUNTDOWN;
            break;
        }

        case FRISBEE_ROUND_START_COUNTDOWN:
            if (--countdown_frames < 0) {
                music_player_2.Start(AUDIO_SFX_MINIGAME_TIME_UP);
                power_gauge_cursor_y = FRISBEE_GAUGE_BOTTOM_Y;
                countdown_frames = 60;
                round_banner = FRISBEE_ROUND_BANNER_START;
                round_phase++;
            }
            break;

        case FRISBEE_ROUND_HIDE_START_BANNER:
            if (--countdown_frames < 0) {
                round_banner = FRISBEE_ROUND_BANNER_NONE;
                round_action_phase = FRISBEE_ACTION_START_GAUGE;
                round_phase++;
            }
            break;

        case FRISBEE_ROUND_AIM:
            if (static_cast<u16>(GetHardwarePressedKeys(&state) & A_BUTTON)) {
                round_phase = FRISBEE_ROUND_THROW_ACTIVE;
                pause_flags = FRISBEE_ROUND_PAUSE_AVAILABLE;
            }
            break;

        case FRISBEE_ROUND_THROW_ACTIVE:
            if (!throw_finished)
                break;
            pause_flags = 0;
            switch (throw_outcome) {
            case FRISBEE_THROW_RUNNING_CATCH:
            case FRISBEE_THROW_JUMP_CATCH:
                if (power_gauge_cursor_y < power_gauge_endpoint_y)
                    dog_gauge_limit += 2;
                else
                    ++dog_gauge_limit;
                if (dog_gauge_limit > 250)
                    dog_gauge_limit = 250;
                music_player_2.Start(AUDIO_SFX_STAR_SPARKLE);
                countdown_frames = 60;
                round_banner = FRISBEE_ROUND_BANNER_GOOD;
                round_phase = FRISBEE_ROUND_HOLD_GOOD_BANNER;
                break;
            case FRISBEE_THROW_RUNNING_MISS:
            case FRISBEE_THROW_JUMP_MISS:
            case FRISBEE_THROW_RUN_PAST:
            case FRISBEE_THROW_MINIMUM_POWER:
                if (power_gauge_cursor_y < power_gauge_endpoint_y + 16)
                    dog_affection = dog_affection > 0 ? dog_affection - 1 : 0;
                music_player_2.Start(AUDIO_SFX_MINIGAME_FAILURE);
                countdown_frames = 60;
                round_banner = FRISBEE_ROUND_BANNER_MISS;
                round_phase = FRISBEE_ROUND_HOLD_MISS_BANNER;
                break;
            case FRISBEE_THROW_REFUSED:
                dialogue_phase = FRISBEE_DIALOGUE_REQUEST_WINDOW;
                round_phase = FRISBEE_ROUND_ANNOUNCE_DOG_REFUSAL;
                break;
            case FRISBEE_THROW_SEARCH:
                music_player_2.Start(AUDIO_SFX_STAR_SPARKLE);
                dialogue_phase = FRISBEE_DIALOGUE_REQUEST_WINDOW;
                round_phase = FRISBEE_ROUND_FOUND_ITEM;
                break;
            case FRISBEE_THROW_SEARCH_EMPTY:
                music_player_2.Start(AUDIO_SFX_MINIGAME_FAILURE);
                dialogue_phase = FRISBEE_DIALOGUE_REQUEST_WINDOW;
                round_phase = FRISBEE_ROUND_FOUND_NOTHING;
                break;
            }
            break;

        case FRISBEE_ROUND_HOLD_GOOD_BANNER:
            if (--countdown_frames < 0) {
                round_banner = FRISBEE_ROUND_BANNER_NONE;
                countdown_frames = 128;
                if (best_distance > last_distance)
                    last_distance = best_distance;
                if (!contest) {
                    distance_flash_mask = FRISBEE_DISTANCE_PRACTICE;
                } else if (round_throw_count == 0) {
                    distance_flash_mask = FRISBEE_DISTANCE_FIRST_THROW;
                    first_throw_distance = best_distance;
                } else {
                    distance_flash_mask = FRISBEE_DISTANCE_SECOND_THROW;
                    second_throw_distance = best_distance;
                }
                distance_flash_timer = 0;
                round_phase = FRISBEE_ROUND_HOLD_DISTANCE;
            }
            break;

        case FRISBEE_ROUND_HOLD_DISTANCE:
            if (--countdown_frames < 0) {
                visible_distance_flags = FRISBEE_DISTANCE_ALL;
                distance_flash_mask = 0;
                dialogue_phase = FRISBEE_DIALOGUE_REQUEST_WINDOW;
                round_phase = FRISBEE_ROUND_RECORD_THROW;
            }
            break;

        case FRISBEE_ROUND_HOLD_MISS_BANNER:
            if (--countdown_frames < 0) {
                round_banner = FRISBEE_ROUND_BANNER_NONE;
                dialogue_phase = FRISBEE_DIALOGUE_REQUEST_WINDOW;
                round_phase = FRISBEE_ROUND_RECORD_THROW;
            }
            break;

        case FRISBEE_ROUND_FOUND_ITEM:
            if (dialogue_phase == FRISBEE_DIALOGUE_FINISHED) {
                reward_sprite.visible = 0;
                dialogue_phase = FRISBEE_DIALOGUE_REQUEST_WINDOW;
                round_phase = FRISBEE_ROUND_RECORD_THROW;
            }
            break;

        case FRISBEE_ROUND_FOUND_NOTHING:
            if (dialogue_phase == FRISBEE_DIALOGUE_FINISHED) {
                dialogue_phase = FRISBEE_DIALOGUE_REQUEST_WINDOW;
                round_phase = FRISBEE_ROUND_RECORD_THROW;
            }
            break;

        case FRISBEE_ROUND_RECORD_THROW: {
            daily_throw_count++;
            ++round_throw_count;
            if (!contest) {
                round_phase = FRISBEE_ROUND_ASK_TO_PLAY_AGAIN;
                break;
            }
            if (round_throw_count == 1) {
                round_phase = FRISBEE_ROUND_ANNOUNCE_NEXT_THROW;
                break;
            }
            round_phase = FRISBEE_ROUND_ANNOUNCE_TOURNAMENT_END;
            break;
        }

        case FRISBEE_ROUND_ASK_TO_PLAY_AGAIN:
            if (dialogue_phase != FRISBEE_DIALOGUE_FINISHED)
                break;
            if (dialogue_choice == 0)
                restart = FRISBEE_RUN_RESTART_AFTER_EXPLANATION;
            else
                restart = FRISBEE_RUN_FINISH;
            round_phase = FRISBEE_ROUND_CLOSE;
            break;

        case FRISBEE_ROUND_ANNOUNCE_NEXT_THROW:
            if (dialogue_phase != FRISBEE_DIALOGUE_FINISHED)
                break;
            restart = FRISBEE_RUN_RESTART_AFTER_EXPLANATION;
            round_phase = FRISBEE_ROUND_CLOSE;
            break;

        case FRISBEE_ROUND_ANNOUNCE_TOURNAMENT_END:
        case FRISBEE_ROUND_ANNOUNCE_DOG_REFUSAL:
            if (dialogue_phase != FRISBEE_DIALOGUE_FINISHED)
                break;
            restart = FRISBEE_RUN_FINISH;
            round_phase = FRISBEE_ROUND_CLOSE;
            break;

        case FRISBEE_ROUND_CLOSE: {
            HardwareBlendObject * effect = fade.object;
            i16 step = BLEND_STEP_NORMAL;
            effect->blend.End(step, BLEND_MODE_LIGHTEN, 1);
            GetHardwareCommandList(&state)->Append(fade.object);
            round_phase++;
            break;
        }

        case FRISBEE_ROUND_WAIT_FOR_FINAL_FADE: {
            if (fade.IsQueued())
                break;
            if (restart != FRISBEE_RUN_FINISH) {
                round_phase = FRISBEE_ROUND_OPEN;
                break;
            }

            save->dog.frisbee_gauge_limit = dog_gauge_limit;
            save->dog.frisbee_throws_today = daily_throw_count > 6 ? 7 : daily_throw_count;
            save->dog.frisbee_record = last_distance;

            if (contest == 1) {
                AnimalFestivalRankingEntry ranking;
                // Address the scratch entry before clearing its byte and halfword separately.
                AnimalFestivalRankingEntry * const entry = &ranking;
                entry->animal_index = 0;
                entry->score = 0;
                i32 position = FRISBEE_RANKING_COUNT;
                if (first_throw_distance < second_throw_distance)
                    first_throw_distance = second_throw_distance;

                for (i32 i = 0; i < FRISBEE_RANKING_COUNT; ++i) {
                    CopyAnimalFestivalRankingEntry(save->animal_festival_opponents.entries,
                        &ranking, i);
                    if (static_cast<i16>(ranking.score) > first_throw_distance)
                        continue;
                    position = i;
                    break;
                }
                if (position < FRISBEE_RANKING_COUNT) {
                    if (position < FRISBEE_RANKING_COUNT - 1) {
                        for (i32 i = FRISBEE_RANKING_COUNT - 1; i > position; --i) {
                            CopyAnimalFestivalRankingEntry(save->animal_festival_opponents.entries,
                                &ranking, i - 1);
                            SetAnimalFestivalRankingEntry(save->animal_festival_opponents.entries,
                                &ranking, i);
                        }
                    }
                    ranking.animal_index = FRISBEE_PLAYER_DOG;
                    ranking.score = first_throw_distance;
                    SetAnimalFestivalRankingEntry(save->animal_festival_opponents.entries,
                        &ranking, position);
                    if (position == 0)
                        save->dog.SetFestivalWinner();
                }
            }
            finished = true;
            break;
        }
        }

        throw_finished = static_cast<u16>(UpdateFrisbeeRound(this));
        GetHardwareDisplayState(&state)->registers.background_scroll[3][0] =
            (display_value.value = course_scroll_x);
        u8 tick = background_animation_tick;
        if (tick < FRISBEE_COURSE_FRAMES_PER_BACKGROUND) {
            background_animation_tick = tick + 1;
        } else {
            // Keep the zero load on the rollover path, after the scroll update.
            do {
                tick = 0;
            } while (0);
            background_animation_tick = tick;
            background_animation_frame = (background_animation_frame + 1) & 3;
            QueueHardwareDmaTransfer(GetHardwareDmaQueue(&state),
                background_animation_tiles[background_animation_frame],
                BG_CHAR_BLOCKS[0], sizeof(background_animation_tiles[0]));
        }
        UpdateFrisbeeDialogue(this);
        DrawFrisbeeRound(this);
    } while (!finished);

    return SceneTransitionOwner();
}

void UpdateFrisbeeDialogue(FrisbeeCore * core)
{
    UiStateOwner const * window = core->ui_state.Get();
    HardwareInputState * input = &GetHardwareCoreState(&core->state)->input;
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    HardwareLinkedList * links = GetHardwareCommandList(&core->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);

    HardwareMusicPlayerSlot * const music = &core->music_player_1;
    switch (window->Update(input, sprites, display, links, interrupts, music)) {
    case UI_WINDOW_HIDDEN:
        if (core->dialogue_phase == FRISBEE_DIALOGUE_REQUEST_WINDOW) {
            OpenUiWindow(core->ui_state.Get());
            core->dialogue_phase = FRISBEE_DIALOGUE_QUEUE_MESSAGE;
        } else {
            core->dialogue_phase = FRISBEE_DIALOGUE_FINISHED;
        }
        break;
    case UI_WINDOW_READY:
        if (core->dialogue_phase == FRISBEE_DIALOGUE_MESSAGE_COMPLETE) {
            CloseUiWindow(core->ui_state.Get());
            core->dialogue_phase = FRISBEE_DIALOGUE_CLOSE_WINDOW;
        } else if (core->dialogue_phase == FRISBEE_DIALOGUE_WAIT_FOR_CHOICE) {
            u32 choice = core->ui_state->GetChoiceResult();
            i16 first_option = 0;
            core->dialogue_phase = FRISBEE_DIALOGUE_QUEUE_MESSAGE;
            switch (core->round_phase) {
            case FRISBEE_ROUND_ASK_FOR_EXPLANATION:
                if (choice == CHOICE_OPTION_1) {
                    core->dialogue_choice = first_option;
                    core->round_phase = FRISBEE_ROUND_DESCRIBE_TIMING;
                } else if (choice == CHOICE_OPTION_2) {
                    core->dialogue_choice = 1;
                    core->dialogue_phase = FRISBEE_DIALOGUE_MESSAGE_COMPLETE;
                }
                break;
            case FRISBEE_ROUND_REPEAT_EXPLANATION:
                if (choice == CHOICE_OPTION_1)
                    core->dialogue_choice = first_option;
                else if (choice == CHOICE_OPTION_2)
                    core->dialogue_choice = 1;
                core->dialogue_phase = FRISBEE_DIALOGUE_MESSAGE_COMPLETE;
                break;
            case FRISBEE_ROUND_ASK_TO_PLAY_AGAIN:
                if (choice == CHOICE_OPTION_1)
                    core->dialogue_choice = first_option;
                else if (choice == CHOICE_OPTION_2)
                    core->dialogue_choice = 1;
                core->dialogue_phase = FRISBEE_DIALOGUE_MESSAGE_COMPLETE;
                break;
            }
        } else if (core->dialogue_phase == FRISBEE_DIALOGUE_QUEUE_MESSAGE) {
            core->dialogue_phase = FRISBEE_DIALOGUE_MESSAGE_COMPLETE;
            switch (core->round_phase) {
            case FRISBEE_ROUND_ASK_FOR_EXPLANATION:
                SetUiWindowPromptChoices(core->ui_state.Get(), gText_Frisbee_ExplanationQuestion,
                    gText_Frisbee_Yes, gText_Frisbee_No, nullptr, nullptr, nullptr);
                core->dialogue_phase = FRISBEE_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case FRISBEE_ROUND_DESCRIBE_TIMING:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationCursorTiming);
                break;
            case FRISBEE_ROUND_DESCRIBE_GREEN_ZONE:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationGreenZone);
                break;
            case FRISBEE_ROUND_DESCRIBE_RED_ZONE:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationRedZone);
                break;
            case FRISBEE_ROUND_DESCRIBE_PRACTICE:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationPractice);
                core->round_phase = FRISBEE_ROUND_REPEAT_EXPLANATION;
                core->dialogue_phase = FRISBEE_DIALOGUE_QUEUE_MESSAGE;
                break;
            case FRISBEE_ROUND_DESCRIBE_TOURNAMENT:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationTournament);
                core->round_phase = FRISBEE_ROUND_REPEAT_EXPLANATION;
                core->dialogue_phase = FRISBEE_DIALOGUE_QUEUE_MESSAGE;
                break;
            case FRISBEE_ROUND_REPEAT_EXPLANATION:
                SetUiWindowPromptChoices(core->ui_state.Get(), gText_Frisbee_ExplainAgain,
                    gText_Frisbee_No, gText_Frisbee_Yes, nullptr, nullptr, nullptr);
                core->dialogue_phase = FRISBEE_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case FRISBEE_ROUND_ANNOUNCE_NEXT_THROW:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ThrowAgain);
                break;
            case FRISBEE_ROUND_ANNOUNCE_TOURNAMENT_END:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_TournamentFinished);
                break;
            case FRISBEE_ROUND_ASK_TO_PLAY_AGAIN:
                SetUiWindowPromptChoices(core->ui_state.Get(), gText_Frisbee_PlayAgain,
                    gText_Frisbee_Yes, gText_Frisbee_No, nullptr, nullptr, nullptr);
                core->dialogue_phase = FRISBEE_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case FRISBEE_ROUND_ANNOUNCE_DOG_REFUSAL:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_DogNoLongerWantsToPlay);
                break;
            case FRISBEE_ROUND_FOUND_ITEM:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_Frisbee_FoundItem, &core->text_variables);
                break;
            case FRISBEE_ROUND_FOUND_NOTHING:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_FoundNothing);
                break;
            }
        }
        break;
    case UI_WINDOW_OPENING:
    case UI_WINDOW_CLOSING:
    case UI_WINDOW_PRINTING:
    case UI_WINDOW_WAITING:
    case UI_WINDOW_CHOICES:
        break;
    }
}

static inline void GrowFrisbeeDmaQueue(HardwareDmaQueue * queue, DmaTransferDescriptor * old_end,
    u32 count, DmaTransferDescriptor const * transfer)
{
    u32 old_size = queue->Size();
    u32 new_size = old_size + Max(old_size, count);
    DmaTransferDescriptor * replacement = AllocateArrayStorage<DmaTransferDescriptor>(new_size);
    DmaTransferDescriptor * replacement_end = replacement;
    replacement_end = uninitialized_copy_ptrs(queue->first, old_end, replacement_end);
    if (count == 1)
    {
        std::construct(replacement_end, *transfer);
        ++replacement_end;
    }
    else
    {
        // Preserve the fill cursor when the grow operation inserts several entries.
        do {
            replacement_end = uninitialized_fill_n_ptrs(replacement_end, count, *transfer);
        } while (0);
    }
    std::destroy(queue->first, queue->last);
    if (queue->first != nullptr)
        free(queue->first);
    DmaTransferDescriptor * capacity_end;
    // Keep the capacity calculation in its own register before updating the queue.
    do {
        capacity_end = replacement + new_size;
    } while (0);
    SetArrayStorage(*queue, replacement, replacement_end, capacity_end);
}

static inline void AppendFrisbeeDmaTransfer(HardwareDmaQueue * queue, const DmaTransferDescriptor * transfer)
{
    const DmaTransferDescriptor * descriptor = transfer;
    if (queue->last != queue->allocation.end)
    {
        std::construct(queue->last, *descriptor);
        ++queue->last;
    }
    else
    {
        GrowFrisbeeDmaQueue(queue, queue->last, 1, descriptor);
    }
}

extern "C" i32 __modsi3(i32, i32);
extern "C" i32 __divsi3(i32 dividend, i32 divisor);
extern "C" i32 SelectFrisbeeThrowResult(FrisbeeCore *);

extern "C" i32 UpdateFrisbeeRound(FrisbeeCore * core)
{
    // Constructing the group here would initialize it before the provider fills its return slot.
    u8 group_return_storage[sizeof(IndexedResourceGroupResult)] ALIGN(__alignof__(IndexedResourceGroupResult));
    DmaTransferDescriptor transfer;
    u8 article_storage[sizeof(Article)] ALIGN(4);
    i32 round_finished = 0;
    if (core->pause_flags & FRISBEE_ROUND_PAUSED)
    {
        return 0;
    }
    switch (core->round_action_phase)
    {
        case FRISBEE_ACTION_LOAD_IDLE:
            ResolveIndexedResourceHandle(&core->player_sprite.resource, ANIMATION_PLAYER_FRISBEE_READY);
            core->round_action_phase++;
            break;
        case FRISBEE_ACTION_READY:
            ResolveIndexedResourceHandle(&core->player_sprite.resource, ANIMATION_PLAYER_FRISBEE_READY);
            break;
        case FRISBEE_ACTION_START_GAUGE:
            core->power_gauge_velocity = 0x4000;
            core->power_gauge_acceleration = 0x1000;
            core->power_gauge_sweep_count = 0;
            ResolveIndexedResourceHandle(&core->player_sprite.resource, ANIMATION_PLAYER_FRISBEE_WINDUP);
            core->round_action_phase++;
            break;
        case FRISBEE_ACTION_SWEEP_GAUGE:
            {
                i16 cursor_y = core->power_gauge_cursor_y;
                core->previous_power_gauge_cursor_y = cursor_y;
            }
            core->power_gauge_velocity +=
                core->power_gauge_acceleration;
            if (core->power_gauge_velocity > 0x30000)
            {
                core->power_gauge_velocity = 0x30000;
            }
            core->power_gauge_cursor_y -=
                (core->power_gauge_velocity >> 16);
            if (core->power_gauge_cursor_y < FRISBEE_GAUGE_TOP_Y)
            {
                core->power_gauge_cursor_y = FRISBEE_GAUGE_BOTTOM_Y;
                core->power_gauge_velocity = 0x4000;
                core->power_gauge_acceleration = 0x1000;
                core->power_gauge_sweep_count++;
            }
            if (core->round_phase == FRISBEE_ROUND_THROW_ACTIVE)
            {
                i16 previous_y = core->previous_power_gauge_cursor_y;
                i16 new_y = core->power_gauge_cursor_y;
                i16 sweep_distance;
                if (previous_y < core->power_gauge_cursor_y)
                {
                    new_y = FRISBEE_GAUGE_TOP_Y;
                }
                sweep_distance = previous_y - new_y;
                if (sweep_distance > 1)
                {
                    new_y = new_y + (rand() >> 8) % sweep_distance;
                    if (new_y < FRISBEE_GAUGE_TOP_Y)
                    {
                        new_y = FRISBEE_GAUGE_TOP_Y;
                    }
                }
                core->power_gauge_cursor_y = new_y;
                core->round_action_phase = FRISBEE_ACTION_WAIT_FOR_WINDUP;
            }
            break;
        case FRISBEE_ACTION_WAIT_FOR_WINDUP:
            if (core->player_sprite.animation_update.flags.wrapped)
            {
                ResolveIndexedResourceHandle(&core->player_sprite.resource, ANIMATION_PLAYER_FRISBEE_THROW);
                core->throw_animation_groups = 0;
                core->round_action_phase++;
            }
            break;
        case FRISBEE_ACTION_RELEASE:
            if (core->player_sprite.animation_update.flags.group_changed)
            {
                if (++core->throw_animation_groups == 3)
                {
                    core->disc_x = 0x500000;
                    core->disc_y = 0x440000;
                    if (core->power_gauge_cursor_y == FRISBEE_GAUGE_TOP_Y)
                    {
                        core->throw_distance = 999;
                    }
                    else
                    {
                        core->throw_distance =
                            (FRISBEE_GAUGE_BOTTOM_Y - core->power_gauge_cursor_y) * 10 + (rand() >> 8) % 10;
                    }
                    core->throw_outcome = static_cast<i16>(SelectFrisbeeThrowResult(core));
                    i32 disc_travel_margin;
                    if (core->throw_distance == 0)
                    {
                        disc_travel_margin = -10;
                    }
                    else if (core->throw_distance <= 219)
                    {
                        disc_travel_margin = 16;
                    }
                    else if (core->throw_distance <= 699)
                    {
                        disc_travel_margin = 32;
                    }
                    else
                    {
                        disc_travel_margin = 48;
                    }

                    i32 & flight_distance = core->disc_flight_distance;
                    i32 & throw_distance = core->throw_distance;
                    disc_travel_margin += 16;
                    flight_distance = throw_distance + disc_travel_margin;
                    throw_distance <<= 16;
                    flight_distance <<= 16;
                    core->disc_progress_decay = 0x200;
                    core->disc_progress_step = Sqrt((flight_distance >> 8) * 4) << 8;
                    core->dog_target_speed = (core->disc_progress_step >> 3) * 5;
                    if (core->dog_target_speed < 0x10000)
                    {
                        core->dog_target_speed = 0x10000;
                    }
                    core->dog_initial_target_speed = core->dog_target_speed;
                    core->disc_descent_end_progress = flight_distance >> 2;
                    i32 interval_divisor;
                    if (flight_distance > 0x12C0000)
                    {
                        interval_divisor = 16;
                    }
                    else if (flight_distance > 0xC80000)
                    {
                        interval_divisor = 12;
                    }
                    else
                    {
                        interval_divisor = 8;
                    }
                    core->disc_descent_interval =
                        core->disc_descent_end_progress / interval_divisor;
                    core->disc_next_descent_progress = core->disc_descent_interval;
                    core->disc_next_rise_progress = core->disc_descent_end_progress * 3;
                    if (core->throw_outcome != FRISBEE_THROW_JUMP_CATCH)
                    {
                        core->disc_rise_interval =
                            core->disc_descent_end_progress / (interval_divisor + 12);
                    }
                    else
                    {
                        core->disc_next_rise_progress +=
                            core->disc_descent_end_progress >> 1;
                        core->disc_rise_interval =
                            (core->disc_descent_end_progress -
                             (core->disc_descent_end_progress >> 1)) /
                            (interval_divisor + 12);
                    }
                    core->music_player_2.Start(AUDIO_SFX_DOCTOR_EXAMINATION);
                    core->disc_flight_progress = 0;
                    core->disc_phase = FRISBEE_DISC_FLYING;
                    core->disc_sprite.visible = 1;
                }
            }
            if (core->player_sprite.animation_update.flags.wrapped)
            {
                ResolveIndexedResourceHandle(&core->player_sprite.resource, ANIMATION_PLAYER_IDLE_EMPTY_HANDED_RIGHT);
                core->round_action_phase++;
            }
            break;
        case FRISBEE_ACTION_FOLLOW_THROUGH:
            break;
    }
    switch (core->disc_phase)
    {
        case FRISBEE_DISC_FLYING:
            core->disc_flight_progress +=
                core->disc_progress_step;
            core->disc_x = core->disc_flight_progress + 0x500000;
            if (core->disc_flight_progress <
                core->disc_descent_end_progress)
            {
                if (core->disc_flight_progress >
                    core->disc_next_descent_progress)
                {
                    core->disc_y -= 0x10000;
                    core->disc_next_descent_progress +=
                        core->disc_descent_interval;
                }
            }
            else if (
                core->disc_flight_progress >=
                core->disc_next_rise_progress)
            {
                core->disc_y += 0x10000;
                core->disc_next_rise_progress +=
                    core->disc_rise_interval;
                if ((core->disc_y >> 16) > 80)
                {
                    core->disc_y = 0x500000;
                    if (core->disc_landing_effect_started == 0)
                    {
                        core->disc_landing_sprite.visible = 1;
                        core->disc_landing_effect_started = 1;
                    }
                }
            }
            core->disc_progress_step -=
                core->disc_progress_decay;
            if (core->disc_progress_step < 0)
            {
                core->disc_progress_step = 0;
                core->disc_phase = FRISBEE_DISC_REST;
            }
            break;
        case FRISBEE_DISC_REST:
            ResolveIndexedResourceHandle(&core->disc_sprite.resource, ICON_ARTICLE_FRISBEE);
            break;
        case FRISBEE_DISC_CARRIED:
        {
            i32 anim;
            core->disc_x = core->dog_x;
            core->disc_y = core->dog_y;
            anim = ICON_DOG_FRISBEE_STATIONARY_5;
            switch (core->dog_animation_id)
            {
                case ANIMATION_FARM_DOG_STATIONARY_5:
                    anim = ICON_DOG_FRISBEE_STATIONARY_5;
                    break;
                case ANIMATION_FARM_DOG_STATIONARY_5_RIGHT:
                    anim = ICON_DOG_FRISBEE_STATIONARY_5_RIGHT;
                    break;
                case ANIMATION_FARM_DOG_WALK_RIGHT:
                    anim = ICON_DOG_FRISBEE_WALK_RIGHT;
                    break;
                case ANIMATION_FARM_DOG_FRISBEE_JUMP_RISE_RIGHT:
                    anim = ICON_DOG_FRISBEE_JUMP_RISE_RIGHT;
                    break;
                case ANIMATION_FARM_DOG_FRISBEE_JUMP_APEX_RIGHT:
                    anim = ICON_DOG_FRISBEE_JUMP_APEX_RIGHT;
                    break;
                case ANIMATION_FARM_DOG_FRISBEE_JUMP_FALL_RIGHT:
                    anim = ICON_DOG_FRISBEE_JUMP_FALL_RIGHT;
                    break;
            }
            ResolveIndexedResourceHandle(&core->disc_sprite.resource, anim);
            break;
        }
    }
    if (core->previous_dog_animation_id !=
        core->dog_animation_id)
    {
        ResolveIndexedResourceHandle(&core->dog_sprite.resource, core->dog_animation_id);
        core->previous_dog_animation_id = core->dog_animation_id;
    }
    if (core->dog_movement_flags & 1)
    {
        if (core->dog_x >
            core->disc_x - 0x100000)
        {
            core->dog_speed -=
                core->dog_target_speed >> 4;
            if (core->dog_speed <
                core->dog_target_speed >> 1)
            {
                core->dog_speed = core->dog_target_speed >> 1;
            }
        }
        else
        {
            core->dog_speed +=
                core->dog_target_speed >> 4;
            if (core->dog_speed >
                core->dog_target_speed)
            {
                core->dog_speed = core->dog_target_speed;
            }
        }
        core->dog_x += core->dog_speed;
        {
            i16 y = (core->dog_x >> 16) - 96;
            core->best_distance = y;
        }
        if (core->best_distance >
            (core->throw_distance >> 16))
        {
            core->best_distance = (core->throw_distance >> 16);
        }
        core->dog_dust_sprite.visible = 1;
    }
    else
    {
        core->dog_dust_sprite.visible = 0;
    }
    switch (core->dog_action_phase)
    {
        case FRISBEE_DOG_WAIT_FOR_THROW:
            switch (core->throw_outcome)
            {
                case FRISBEE_THROW_RUNNING_CATCH:
                case FRISBEE_THROW_JUMP_CATCH:
                case FRISBEE_THROW_RUNNING_MISS:
                case FRISBEE_THROW_JUMP_MISS:
                case FRISBEE_THROW_RUN_PAST:
                case FRISBEE_THROW_SEARCH:
                    core->dog_action_phase = FRISBEE_DOG_WAIT_FOR_DISC;
                    break;
                case FRISBEE_THROW_REFUSED:
                    core->dog_animation_id = ANIMATION_FARM_DOG_IDLE_RIGHT;
                    core->dog_movement_flags = 0;
                    core->dog_action_timer = 60;
                    core->dog_action_phase = FRISBEE_DOG_WAIT_FOR_REACTION;
                    break;
                case FRISBEE_THROW_MINIMUM_POWER:
                    core->dog_action_timer = 60;
                    core->dog_action_phase = FRISBEE_DOG_WAIT_FOR_LANDING;
                    break;
            }
            break;
        case FRISBEE_DOG_WAIT_FOR_DISC:
            if (core->disc_x - 0x100000 >
                core->dog_x)
            {
                core->dog_animation_id = ANIMATION_FARM_DOG_RUN_RIGHT;
                core->dog_speed = 0;
                core->dog_movement_flags = 3;
                switch (core->throw_outcome)
                {
                    case FRISBEE_THROW_RUNNING_CATCH:
                        core->dog_action_timer = 0;
                        core->dog_action_phase = FRISBEE_DOG_CHASE_TO_CATCH;
                        break;
                    case FRISBEE_THROW_JUMP_CATCH:
                        core->dog_action_timer = 0;
                        core->dog_action_phase = FRISBEE_DOG_APPROACH_JUMP;
                        break;
                    case FRISBEE_THROW_RUNNING_MISS:
                        if (core->throw_distance <= 0xDBFFFF)
                        {
                            core->throw_distance =
                                core->throw_distance > 0x13FFFF
                                ? core->throw_distance - 0x140000
                                : 0;
                        }
                        if (core->throw_distance <= 0x13FFFF)
                        {
                            core->dog_target_speed -=
                                core->disc_progress_step >> 3;
                        }
                        else
                        {
                            core->dog_target_speed -=
                                core->disc_progress_step >> 4;
                        }
                        core->dog_action_phase = FRISBEE_DOG_CHASE_TO_MISS;
                        break;
                    case FRISBEE_THROW_JUMP_MISS:
                        core->throw_distance =
                            core->throw_distance > 0x3BFFFF
                            ? core->throw_distance - 0x1E0000
                            : 0;
                        core->dog_action_phase = FRISBEE_DOG_APPROACH_JUMP;
                        break;
                    case FRISBEE_THROW_RUN_PAST:
                    case FRISBEE_THROW_SEARCH:
                        core->dog_action_phase = FRISBEE_DOG_RUN_TO_COURSE_END;
                        break;
                }
            }
            break;
        case FRISBEE_DOG_CHASE_TO_CATCH:
            if (core->dog_x - 0x600000 >=
                core->throw_distance)
            {
                core->dog_x = core->throw_distance + 0x600000;
                core->dog_speed = core->dog_target_speed >> 1;
                core->dog_action_timer = 60;
                core->dog_movement_flags = 0;
                core->dog_animation_id = ANIMATION_FARM_DOG_WALK_RIGHT;
                core->disc_phase = FRISBEE_DISC_CARRIED;
                core->dog_action_phase = FRISBEE_DOG_CARRY_DISC;
            }
            else
            {
                if ((++core->dog_action_timer & 0x3F) == 0 && (rand() & 1))
                {
                    core->music_player_2.Start(AUDIO_SFX_DOG_BARK);
                }
            }
            break;
        case FRISBEE_DOG_CARRY_DISC:
            core->dog_x +=
                core->dog_speed;
            if (--core->dog_action_timer < 0)
            {
                core->dog_animation_id = ANIMATION_FARM_DOG_STATIONARY_5_RIGHT;
                core->dog_action_phase = FRISBEE_DOG_FINISH;
            }
            break;
        case FRISBEE_DOG_FINISH:
            round_finished = 1;
            break;
        case FRISBEE_DOG_APPROACH_JUMP:
            if (core->dog_x - 0x600000 >=
                core->throw_distance - 0x100000)
            {
                core->music_player_2.Start(AUDIO_SFX_DOG_BARK);
                core->dog_jump_velocity = 0x10000;
                core->dog_action_phase++;
            }
            else
            {
                if ((++core->dog_action_timer & 0x3F) == 0 && (rand() & 1))
                {
                    core->music_player_2.Start(AUDIO_SFX_DOG_BARK);
                }
            }
            break;
        case FRISBEE_DOG_JUMP:
        {
            i32 v;
            core->dog_y -=
                core->dog_jump_velocity;
            v = core->dog_jump_velocity - 0x1000;
            core->dog_jump_velocity = v;
            if (core->dog_y > 0x4FFFFF)
            {
                if (core->throw_outcome == FRISBEE_THROW_JUMP_CATCH)
                {
                    core->dog_y = 0x500000;
                    core->dog_jump_velocity = 0;
                    core->dog_speed = core->dog_target_speed >> 1;
                    core->dog_action_timer = 60;
                    core->dog_movement_flags = 0;
                    core->dog_animation_id = ANIMATION_FARM_DOG_WALK_RIGHT;
                    core->dog_action_phase = FRISBEE_DOG_CARRY_DISC;
                }
                else
                {
                    core->dog_animation_id = ANIMATION_FARM_DOG_IDLE_RIGHT;
                    core->dog_movement_flags = 0;
                    core->dog_action_timer = 60;
                    core->dog_action_phase = FRISBEE_DOG_HOLD_MISS;
                }
            }
            else if (v > 0x8000)
            {
                core->dog_animation_id = ANIMATION_FARM_DOG_FRISBEE_JUMP_RISE_RIGHT;
            }
            else if (v < -0x8000)
            {
                core->dog_animation_id = ANIMATION_FARM_DOG_FRISBEE_JUMP_FALL_RIGHT;
            }
            else
            {
                core->dog_movement_flags &= 0xFFFD;
                core->dog_animation_id = ANIMATION_FARM_DOG_FRISBEE_JUMP_APEX_RIGHT;
                if (core->throw_outcome == FRISBEE_THROW_JUMP_CATCH)
                {
                    core->disc_phase = FRISBEE_DISC_CARRIED;
                }
            }
            break;
        }
        case FRISBEE_DOG_RUN_TO_COURSE_END:
            if (core->dog_x - 0x600000 > 0xC7FFFF)
            {
                if (core->dog_speed == 0)
                {
                    core->dog_animation_id = ANIMATION_FARM_DOG_IDLE_RIGHT;
                    core->dog_movement_flags = 0;
                    core->dog_action_timer = 60;
                    core->dog_action_phase = FRISBEE_DOG_WAIT_FOR_REACTION;
                }
                else
                {
                    core->dog_animation_id = ANIMATION_FARM_DOG_WALK_RIGHT;
                    core->dog_target_speed -=
                        core->dog_initial_target_speed >> 6;
                    if (core->dog_target_speed < 0)
                    {
                        core->dog_target_speed = 0;
                    }
                }
            }
            else
            {
                if ((++core->dog_action_timer & 0x3F) == 0 && (rand() & 1))
                {
                    core->music_player_2.Start(AUDIO_SFX_DOG_BARK);
                }
            }
            break;
        case FRISBEE_DOG_WAIT_FOR_REACTION:
            if (--core->dog_action_timer < 0)
            {
                if (core->throw_outcome != FRISBEE_THROW_SEARCH)
                {
                    core->dog_action_timer = 60;
                    core->dog_animation_id = ANIMATION_FARM_DOG_IDLE;
                    core->dog_action_phase = FRISBEE_DOG_HOLD_IDLE;
                }
                else
                {
                    core->dog_action_timer = 30;
                    core->dog_animation_id = ANIMATION_FARM_DOG_IDLE;
                    core->dog_action_phase = FRISBEE_DOG_SHOW_SEARCH_CUE;
                    ResolveIndexedResourceHandle(&core->emotion_bubble_sprite.resource, 2);
                    core->emotion_bubble_sprite.visible = 1;
                }
            }
            break;
        case FRISBEE_DOG_HOLD_IDLE:
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_timer = 0;
                round_finished = 1;
            }
            break;
        case FRISBEE_DOG_CHASE_TO_MISS:
            if (core->dog_x - 0x600000 >=
                core->throw_distance)
            {
                core->dog_speed = 0x8000;
                core->dog_action_timer = 30;
                if ((core->throw_distance >> 16) < 20)
                {
                    core->dog_action_timer = 15;
                }
                core->dog_movement_flags = 0;
                core->dog_animation_id = ANIMATION_FARM_DOG_WALK_RIGHT;
                core->dog_action_phase = FRISBEE_DOG_SLOW_AFTER_MISS;
            }
            else
            {
                if ((++core->dog_action_timer & 0x3F) == 0 && (rand() & 1))
                {
                    core->music_player_2.Start(AUDIO_SFX_DOG_BARK);
                }
            }
            break;
        case FRISBEE_DOG_SLOW_AFTER_MISS:
            core->dog_x +=
                core->dog_speed;
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_timer = 60;
                core->dog_animation_id = ANIMATION_FARM_DOG_PICK_UP_BALL_RIGHT;
                core->dog_action_phase = FRISBEE_DOG_HOLD_MISS;
            }
            break;
        case FRISBEE_DOG_HOLD_MISS:
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_timer = 60;
                core->dog_animation_id = ANIMATION_FARM_DOG_IDLE;
                core->dog_action_phase = FRISBEE_DOG_WAIT_FOR_LANDING;
            }
            break;
        case FRISBEE_DOG_WAIT_FOR_LANDING:
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_timer = 0;
                if (core->disc_phase == FRISBEE_DISC_REST)
                {
                    round_finished = 1;
                }
            }
            break;
        case FRISBEE_DOG_SHOW_SEARCH_CUE:
            if (--core->dog_action_timer < 0)
            {
                core->emotion_bubble_sprite.visible = 0;
                core->dog_action_timer = 30;
                core->dog_animation_id = ANIMATION_FARM_DOG_IDLE;
                core->dog_action_phase = FRISBEE_DOG_WAIT_TO_SEARCH;
            }
            break;
        case FRISBEE_DOG_WAIT_TO_SEARCH:
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_timer = 60;
                core->dog_animation_id = ANIMATION_FARM_DOG_PICK_UP_BALL;
                core->dog_action_phase = FRISBEE_DOG_SEARCH;
            }
            break;
        case FRISBEE_DOG_SEARCH:
            if (--core->dog_action_timer < 0)
            {
                if ((rand() >> 4) & 1)
                {
                    // Keep the two DMA pointers in their original stack slots through the icon load.
                    IndexedResourcePaletteRange * palette_range;
                    IndexedResourceTileRange * tile_range;
                    DmaTransferDescriptor * descriptor;
                    i32 ticket = (rand() >> 4) % 100;
                    i32 reward_index = ARRAY_COUNT(gAnimalFestivalRewardArticleIds) - 1;
                    i32 weight_index = 0;
                    u8 const * weights = gAnimalFestivalRewardChanceWeights;
                    void * reward_slot = article_storage;
                    IndexedResourceResult * resolved_entries = &core->reward_sprite.resource.resolved_resource;
                    // Keep the palette address live separately from the resolved entry list.
                    do
                    {
                        palette_range = reinterpret_cast<IndexedResourcePaletteRange *>(
                            group_return_storage + offsetof(IndexedResourceGroupResult, palettes));
                    } while (0);
                    descriptor = &transfer;
                    tile_range = reinterpret_cast<IndexedResourceTileRange *>(
                        group_return_storage + offsetof(IndexedResourceGroupResult, tiles));
                    if (ticket < weights[weight_index])
                    {
                        reward_index = weight_index;
                    }
                    else
                    {
                        // Keep the initial weight check separate from the repeat path.
                    subtract_reward_weight:
                        ticket -= gAnimalFestivalRewardChanceWeights[weight_index];
                        weight_index++;
                        if (weight_index < static_cast<i32>(ARRAY_COUNT(gAnimalFestivalRewardChanceWeights)))
                        {
                            if (ticket >= gAnimalFestivalRewardChanceWeights[weight_index])
                            {
                                goto subtract_reward_weight;
                            }
                            reward_index = weight_index;
                        }
                    }
                    i32 article_id = gAnimalFestivalRewardArticleIds[reward_index];
                    core->text_variables.article_id = article_id;
                    core->save->farmer.rucksack.AddAmountOfArticle(article_id, 1);
                    IndexedResourceHandle * reward_handle = &core->reward_sprite.resource;
                    new (InPlace, reward_slot) Article(article_id);
                    Article const * article = static_cast<Article *>(reward_slot);
                    ResolveIndexedResourceHandle(reward_handle, article->GetIconId());
                    new (InPlace, group_return_storage) IndexedResourceGroupResult(
                        reward_handle->resource->GetGroupData(
                            (*resolved_entries)[reward_handle->current_entry_index].group_index));

                    // Reload each range from the return slot after the virtual call. The length
                    // uses the earlier range pointer to preserve the original load order.
                    IndexedResourcePaletteRange const & palettes =
                        reinterpret_cast<IndexedResourceGroupResult *>(group_return_storage)->palettes;
                    HardwareDmaQueue * palette_queue = GetHardwareDmaQueue(&core->state);
                    void const * source = palettes.GetData();
                    i32 slot_index = core->reward_palette.GetIndex();
                    u16 byte_count = palettes.data ? palette_range->byte_count : 0;
                    {
                        HardwareDmaQueue * active_queue;
                        // Keep the queue pointer live across the descriptor setup.
                        THUMB_REGISTER_SCOPE(2, active_queue = palette_queue);
                        transfer.SetCopy(source, OBJ_PLTT_BANKS[slot_index], byte_count);
                        AppendFrisbeeDmaTransfer(active_queue, descriptor);
                    }

                    IndexedResourceTileRange const & tiles =
                        reinterpret_cast<IndexedResourceGroupResult *>(group_return_storage)->tiles;

                    HardwareDmaQueue * tile_queue = GetHardwareDmaQueue(&core->state);
                    source = tiles.GetData();
                    slot_index = core->reward_tiles.GetTileIndex();
                    byte_count = tiles.data ? tile_range->byte_count : 0;
                    {
                        HardwareDmaQueue * active_queue = tile_queue;
                        transfer.SetCopy(source, OBJ_VRAM_TILES[slot_index], byte_count);
                        AppendFrisbeeDmaTransfer(active_queue, descriptor);
                    }
                    core->reward_sprite.visible = 1;
                }
                else
                {
                    core->throw_outcome = FRISBEE_THROW_SEARCH_EMPTY;
                }
                core->reward_icon_rise = 0;
                core->dog_action_timer = 30;
                core->dog_animation_id = ANIMATION_FARM_DOG_IDLE;
                core->dog_action_phase = FRISBEE_DOG_SHOW_SEARCH_RESULT;
            }
            break;
        case FRISBEE_DOG_SHOW_SEARCH_RESULT:
            if (core->dog_action_timer & 1)
            {
                core->reward_icon_rise++;
            }
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_phase = FRISBEE_DOG_FINISH;
                round_finished = 1;
            }
            break;
    }
    {
        i16 dog_position = (core->dog_x >> 16);
        if (dog_position - core->course_scroll_x > 127)
        {
            core->course_scroll_x = dog_position - 128;
        }
    }
    core->player_sprite.animation_update = UpdateIndexedResourceHandle(&core->player_sprite.resource);
    core->dog_sprite.animation_update = UpdateIndexedResourceHandle(&core->dog_sprite.resource);
    if (core->disc_sprite.visible == 1)
    {
        core->disc_sprite.animation_update = UpdateIndexedResourceHandle(&core->disc_sprite.resource);
    }
    if (core->dog_dust_sprite.visible == 1)
    {
        core->dog_dust_sprite.animation_update = UpdateIndexedResourceHandle(&core->dog_dust_sprite.resource);
    }
    if (core->disc_landing_sprite.visible == 1)
    {
        core->disc_landing_sprite.animation_update = UpdateIndexedResourceHandle(&core->disc_landing_sprite.resource);
        if (core->disc_landing_sprite.animation_update.flags.wrapped)
        {
            core->disc_landing_sprite.visible = 0;
        }
    }
    if (core->emotion_bubble_sprite.visible == 1)
    {
        core->emotion_bubble_sprite.animation_update = UpdateIndexedResourceHandle(&core->emotion_bubble_sprite.resource);
    }
    return round_finished;
}

extern "C" i32 SelectFrisbeeThrowResult(FrisbeeCore * core)
{
    u16 cursor_band;
    i32 result = FRISBEE_THROW_NONE;
    if (!core->contest) {
        u16 affection_band;
        if (core->dog_affection != 0)
            affection_band = __divsi3(core->dog_affection - 1, FRISBEE_AFFECTION_BAND_WIDTH);
        else
            affection_band = 0;

        cursor_band = affection_band;
        u8 daily_throws = core->daily_throw_count;
        u32 throw_band = FRISBEE_PRACTICE_THROW_CAP;
        if (daily_throws <= FRISBEE_PRACTICE_THROW_CAP)
            throw_band = daily_throws;
        i32 refusal = gFrisbeePracticeRefusalChance[(i16)cursor_band][throw_band];
        if (refusal > __modsi3(rand(), 100)) {
            core->daily_throw_count = FRISBEE_PRACTICE_THROW_CAP;
            return FRISBEE_THROW_REFUSED;
        }
    }

    if (core->power_gauge_cursor_y == FRISBEE_GAUGE_BOTTOM_Y)
        return FRISBEE_THROW_MINIMUM_POWER;

    i32 cursor = core->power_gauge_cursor_y;
    i32 endpoint;
    // Keep the gauge endpoint in its original Thumb register across all thresholds.
    do {
        endpoint = core->power_gauge_endpoint_y;
    } while (0);
    i16 success;
    if (cursor > endpoint)
        success = 100;
    else if (cursor > endpoint - 8)
        success = 70;
    else if (cursor > endpoint - 16)
        success = 30;
    else
        success = 0;

    cursor_band = (core->power_gauge_cursor_y - FRISBEE_GAUGE_TOP_Y) / FRISBEE_CURSOR_BAND_HEIGHT;
    u16 skill_band;
    if (core->dog_gauge_limit != 0)
        skill_band = __divsi3(core->dog_gauge_limit - 1, FRISBEE_GAUGE_TIER_WIDTH) + 1;
    else
        skill_band = 0;

    if (success > __modsi3(rand(), 100)) {
        switch (gFrisbeeThrowPassedRollOutcomes[(i16)cursor_band][(i16)skill_band]) {
        case FRISBEE_PASS_RUN:
            result = FRISBEE_THROW_RUNNING_CATCH;
            break;
        case FRISBEE_PASS_JUMP:
            result = FRISBEE_THROW_JUMP_CATCH;
            break;
        case FRISBEE_PASS_RUN_OR_JUMP: {
            i32 roll = __modsi3(rand(), 100);
            result = FRISBEE_THROW_JUMP_CATCH;
            if (roll < 70)
                result = FRISBEE_THROW_RUNNING_CATCH;
            break;
        }
        }

        if (!core->contest && core->save->farmer.rucksack.GetFirstFreeItemSlot() != RUCKSACK_SLOT_NOT_FOUND &&
            core->throw_distance >= 300 && core->dog_gauge_limit > 100 && __modsi3(rand(), 100) < 5)
            result = FRISBEE_THROW_SEARCH;
    } else {
        switch (gFrisbeeThrowFailedRollOutcomes[(i16)cursor_band][(i16)skill_band]) {
        case FRISBEE_FAIL_RUN:
            result = FRISBEE_THROW_RUNNING_MISS;
            break;
        case FRISBEE_FAIL_RUN_PAST:
            result = FRISBEE_THROW_RUN_PAST;
            break;
        case FRISBEE_FAIL_RUN_OR_JUMP: {
            i32 roll = __modsi3(rand(), 100);
            result = FRISBEE_THROW_JUMP_MISS;
            if (roll < 70)
                result = FRISBEE_THROW_RUNNING_MISS;
            break;
        }
        }
    }
    return result;
}


extern "C" void LoadFrisbeeBackground(FrisbeeCore * core)
{
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[28], BG_SCREEN_SIZE);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[29], BG_SCREEN_SIZE);
    FillHardwareDma3(~0u, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    Unpack(gFrisbeeBackgroundTilemap, core->background_tilemap);
    CopyHardwareDma3(core->background_tilemap, BG_SCREEN_BLOCKS[28], sizeof(core->background_tilemap));
    CopyHardwareDma3(core->background_tilemap, BG_SCREEN_BLOCKS[29], 0xC0);
    Unpack(gFrisbeeOverlayTilemap, core->background_tilemap);
    Unpack(gFrisbeeOverlayTopTilemap, core->background_tilemap);
    Unpack(gBeachBackgroundTiles, BG_CHAR_BLOCKS[0]);
    // Retail copies all BG banks, including 352 bytes beyond this palette.
    CopyHardwareDma3(gFrisbeeBackgroundPalettes, BG_PLTT_BANKS[0], BG_PLTT_SIZE);
    Unpack(gFrisbeeBackgroundAnimationTiles, core->background_animation_tiles);
    HardwareCoreState * const * context = &core->state;
    GetHardwareDisplayState(context)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(context)->SetBackgroundFlags(3,
        BGCNT_PRIORITY(3) | BGCNT_MOSAIC | BGCNT_SCREENBASE(28));
    GetHardwareDisplayState(context)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29));
    GetHardwareDisplayState(context)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));
    GetHardwareDisplayState(context)->SetHorizontalOffset(1, 0);
    GetHardwareDisplayState(context)->SetVerticalOffset(1, 0);
    GetHardwareDisplayState(context)->SetHorizontalOffset(2, 0);
    GetHardwareDisplayState(context)->SetVerticalOffset(2, 0);
    GetHardwareDisplayState(context)->SetHorizontalOffset(3, 0);
    GetHardwareDisplayState(context)->SetVerticalOffset(3, 0);
}


void FrisbeeCore::UpdatePowerGauge(i32 power)
{
    i32 row = 17;
    while (power > 0) {
        background_tilemap[row][2] = 0x3046;
        background_tilemap[row][3] = 0x3047;
        power -= FRISBEE_GAUGE_TIER_WIDTH;
        --row;
    }
    power_gauge_endpoint_y = row * 8 + 8;
    background_tilemap[row][2] = 0x304A;
    background_tilemap[row][3] = 0x304B;
    --row;
    background_tilemap[row][2] = 0x3048;
    background_tilemap[row][3] = 0x3049;
    --row;
    for (; row > 5; --row) {
        background_tilemap[row][2] = 0x3044;
        background_tilemap[row][3] = 0x3045;
    }
    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&this->state), background_tilemap,
        BG_SCREEN_BLOCKS[30], sizeof(background_tilemap));
}

extern "C" void InitializeFrisbeeInterfaceResources(FrisbeeCore * core)
{
    IndexedResourceGroupResult group;

    group = core->dog_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->dog_palette.GetIndex()], group.palettes.GetByteCount());

    group = core->interface_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->interface_sprite_palette.GetIndex()], group.palettes.GetByteCount());
    {
        i32 tile_offset = 0;
        for (i32 group_index = 0; group_index < FRISBEE_INTERFACE_GROUP_COUNT; ++group_index) {
            ResolveIndexedResourceHandle(&core->interface_sprite.resource, group_index);
            group = core->interface_sprite.resource.GetGroupData();
            core->interface_sprite_tile_offsets[group_index] = tile_offset;
            CopyHardwareDma3(group.tiles.data,
                OBJ_VRAM_TILES[core->interface_sprite_tiles.GetTileIndex() + tile_offset],
                group.tiles.GetByteCount());
            // Weight the running tile offset so agbcp keeps it in a low register.
            do {
                tile_offset += group.tiles.GetByteCount() / TILE_SIZE_4BPP;
            } while (0);
        }
    }

    group = core->direction_arrow_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->direction_arrow_palette.GetIndex()], group.palettes.GetByteCount());
    {
        i32 tile_offset = 0;
        for (i32 animation = 0; animation < 3; ++animation) {
            group = core->direction_arrow_archive.GetGroupData(animation);
            CopyHardwareDma3(group.tiles.data,
                OBJ_VRAM_TILES[core->direction_arrow_tiles.GetTileIndex() + tile_offset],
                group.tiles.GetByteCount());
            u32 const tile_count = group.tiles.GetByteCount() / TILE_SIZE_4BPP;
            // Keep the arrow tile offset in a low register across the group load.
            do {
                tile_offset += tile_count;
            } while (0);
        }
    }

    ResolveIndexedResourceHandle(&core->shadow_sprite.resource, ANIMATION_SHADOW_SMALL_ANIMAL);
    group = core->shadow_sprite.resource.GetGroupData();
    {
        IndexedResourcePaletteRange const & palettes = group.palettes;
        CopyHardwareDma3(palettes.data,
            OBJ_PLTT_BANKS[core->shadow_palette.GetIndex()], palettes.GetByteCount());

        IndexedResourceTileRange const & tiles = group.tiles;
        CopyHardwareDma3(tiles.data,
            OBJ_VRAM_TILES[core->shadow_tiles.GetTileIndex()], tiles.GetByteCount());
    }

    ResolveIndexedResourceHandle(&core->shadow_sprite.resource, ANIMATION_SHADOW_DEFAULT);
    group = core->shadow_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.tiles.data,
        OBJ_VRAM_TILES[core->shadow_tiles.GetTileIndex() + 2], group.tiles.GetByteCount());

    group = core->disc_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->disc_palette.GetIndex()], group.palettes.GetByteCount());
    core->disc_sprite.visible = 0;

    group = core->dog_dust_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->dust_palette.GetIndex()], group.palettes.GetByteCount());

    if (core->contest == 1) {
        i32 const contestant_count = ARRAY_COUNT(gFrisbeeContestMarkerAnimations);
        for (i32 contestant = 0; contestant < contestant_count; ++contestant) {
            core->sprite_tiles[contestant].palette.Reset();
            ResolveIndexedResourceHandle(&core->contest_marker_sprite.resource,
                gFrisbeeContestMarkerAnimations[contestant]);
            group = core->contest_marker_sprite.resource.GetGroupData();
            CopyHardwareDma3(group.palettes.data,
                OBJ_PLTT_BANKS[core->sprite_tiles[contestant].palette.GetIndex()],
                group.palettes.GetByteCount());
            CopyHardwareDma3(group.tiles.data,
                OBJ_VRAM_TILES[core->sprite_tiles[contestant].tiles.GetTileIndex()],
                group.tiles.GetByteCount());
        }

        i16 position = 40;
        i32 const marker_count = ARRAY_COUNT(core->contest_markers);
        for (i32 index = 0; index < marker_count; ++index) {
            FrisbeeContestMarker & marker = core->contest_markers[index];
            i32 const distance =
                (index & 1 ? ((rand() >> 8) & 1) + 1 : ((rand() >> 8) & 3) + 4) * 24;
            marker.position = position + distance;
            position = marker.position;
            marker.kind = index % contestant_count;
        }
    } else {
        core->emotion_bubble_palette.Reset();
        group = core->emotion_bubble_sprite.resource.GetGroupData();
        CopyHardwareDma3(group.palettes.data,
            OBJ_PLTT_BANKS[core->emotion_bubble_palette.GetIndex()], group.palettes.GetByteCount());
        CopyHardwareDma3(group.tiles.data,
            OBJ_VRAM_TILES[core->emotion_bubble_tiles.GetTileIndex()], group.tiles.GetByteCount());
        core->emotion_bubble_sprite.visible = 0;

        core->reward_palette.Reset();
        core->reward_sprite.visible = 0;
    }
}

static void DrawFrisbeePaletteMappedSprites(
    FrisbeeCore *, HardwareSpriteOamRecord const *, u32, IndexedResourceSpriteParameters const *,
    FrisbeePalettePairTiles *);
extern "C" void DrawFrisbeeDistanceInterface(FrisbeeCore * core);

template <class Block>
static inline void QueueFrisbeeDrawTransfer(HardwareDmaQueue * pending_queue,
    void const * source, u32 slot_index, u32 byte_count, Block * base, u32 source_offset = 0)
{
    // Keep the queue live across descriptor initialization.
    HardwareDmaQueue * queue = pending_queue;
    QueueHardwareDmaTransfer(queue, static_cast<u8 const *>(source) + source_offset,
        base[slot_index], byte_count);
}

static inline void DrawFrisbeeSpriteGroup(FrisbeeCore * core, IndexedResourceGroupResult const & group,
    IndexedResourceSpriteParameters const & parameters)
{
    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
    DrawIndexedResourceSprites(buffer, group.sprites.Data(), group.sprites.Count(), &parameters);
}

extern "C" void DrawFrisbeeRound(FrisbeeCore * core)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group;

    if ((core->pause_flags & FRISBEE_ROUND_PAUSE_MASK) == FRISBEE_ROUND_PAUSE_MASK)
    {
        group = core->pause_banner_archive.GetGroupData(0);
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), OBJ_VRAM_TILES[core->banner_tiles.GetTileIndex()],
            group.tiles.GetByteCount());
        QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
            group.palettes.GetData(), OBJ_PLTT_BANKS[core->banner_palette.GetIndex()],
            group.palettes.GetByteCount());
        parameters.x = 64;
        parameters.y = 64;
        parameters.palette_offset = core->banner_palette.GetIndex();
        parameters.tile_offset = core->banner_tiles.GetTileIndex();
        parameters.priority = 2;
        parameters.mosaic = 1;
        DrawFrisbeeSpriteGroup(core, group, parameters);
    }

    i32 banner = core->round_banner;
    if (banner != FRISBEE_ROUND_BANNER_NONE)
    {
        switch (banner)
        {
            case FRISBEE_ROUND_BANNER_START:
                group = core->start_banner_archive.GetGroupData(0);
                if (core->loaded_round_banner != FRISBEE_ROUND_BANNER_START)
                {
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        group.tiles.GetData(), OBJ_VRAM_TILES[core->banner_tiles.GetTileIndex()],
                        group.tiles.GetByteCount());
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        group.palettes.GetData(), OBJ_PLTT_BANKS[core->banner_palette.GetIndex()],
                        group.palettes.GetByteCount());
                    core->loaded_round_banner = FRISBEE_ROUND_BANNER_START;
                }
                break;
            case FRISBEE_ROUND_BANNER_MISS:
                group = core->miss_banner_archive.GetGroupData(0);
                if (core->loaded_round_banner != FRISBEE_ROUND_BANNER_MISS)
                {
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        group.tiles.GetData(), OBJ_VRAM_TILES[core->banner_tiles.GetTileIndex()],
                        group.tiles.GetByteCount());
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        group.palettes.GetData(), OBJ_PLTT_BANKS[core->banner_palette.GetIndex()],
                        group.palettes.GetByteCount());
                    core->loaded_round_banner = FRISBEE_ROUND_BANNER_MISS;
                }
                break;
            case FRISBEE_ROUND_BANNER_GOOD:
                group = core->good_banner_archive.GetGroupData(0);
                if (core->loaded_round_banner != FRISBEE_ROUND_BANNER_GOOD)
                {
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        group.tiles.GetData(), OBJ_VRAM_TILES[core->banner_tiles.GetTileIndex()],
                        group.tiles.GetByteCount());
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        group.palettes.GetData(), OBJ_PLTT_BANKS[core->banner_palette.GetIndex()],
                        group.palettes.GetByteCount());
                    core->loaded_round_banner = FRISBEE_ROUND_BANNER_GOOD;
                }
                break;
        }
        parameters.x = 64;
        parameters.y = 64;
        parameters.palette_offset = core->banner_palette.GetIndex();
        parameters.tile_offset = core->banner_tiles.GetTileIndex();
        parameters.priority = 2;
        parameters.mosaic = 1;
        DrawFrisbeeSpriteGroup(core, group, parameters);
    }

    DrawFrisbeeDistanceInterface(core);
    {
        core->direction_arrow_sprite.animation_update = UpdateIndexedResourceHandle(&core->direction_arrow_sprite.resource);
        group = core->direction_arrow_sprite.resource.GetGroupData();
        parameters = core->direction_arrow_sprite.parameters;
        parameters.x = 24;
        parameters.y = core->power_gauge_cursor_y;
        parameters.priority = 2;
        parameters.palette_offset = core->direction_arrow_palette.GetIndex();
        u32 first_tile = core->direction_arrow_tiles.GetTileIndex();
        u32 group_id = core->direction_arrow_sprite.resource.CurrentGroupIndex();
        parameters.tile_offset = first_tile + group_id * 2;
        parameters.mosaic = 1;
        DrawFrisbeeSpriteGroup(core, group, parameters);
    }

    if (core->contest == true)
    {
        i32 const marker_count = ARRAY_COUNT(core->contest_markers);
        for (i32 marker_index = 0; marker_index < marker_count; ++marker_index)
        {
            FrisbeeContestMarker const * marker = &core->contest_markers[marker_index];
            ResolveIndexedResourceHandle(
                &core->contest_marker_sprite.resource,
                gFrisbeeContestMarkerAnimations[marker->kind]);
            group = core->contest_marker_sprite.resource.GetGroupData();
            parameters = core->contest_marker_sprite.parameters;
            parameters.x = marker->position - core->course_scroll_x;
            if (static_cast<u16>(parameters.x + 24) <= 272)
            {
                parameters.y = 144;
                parameters.priority = 2;
                parameters.tile_offset = core->sprite_tiles[marker->kind].tiles.GetTileIndex();
                parameters.palette_offset = core->sprite_tiles[marker->kind].palette.GetIndex();
                parameters.mosaic = 1;
                DrawFrisbeeSpriteGroup(core, group, parameters);
                ResolveIndexedResourceHandle(&core->shadow_sprite.resource, ANIMATION_SHADOW_DEFAULT);
                group = core->shadow_sprite.resource.GetGroupData();
                parameters = core->shadow_sprite.parameters;
                parameters.x = marker->position - core->course_scroll_x;
                parameters.y = 144;
                parameters.priority = 2;
                parameters.tile_offset = core->shadow_tiles.GetTileIndex() + 2;
                parameters.palette_offset = core->shadow_palette.GetIndex();
                parameters.mosaic = 1;
                DrawFrisbeeSpriteGroup(core, group, parameters);
            }
        }
    }

    if (core->course_scroll_x <= 255)
    {
        group = core->player_sprite.resource.GetGroupData();
        parameters = core->player_sprite.parameters;
        parameters.x = 64 - core->course_scroll_x;
        parameters.y = 80;
        parameters.priority = 2;
        parameters.tile_offset = core->palette_pair_tiles.tiles.GetTileIndex();
        parameters.palette_offset = core->palette_pair_tiles.palettes[0].GetIndex();
        parameters.mosaic = 1;
        if (core->player_sprite.animation_update.flags.group_changed)
        {
            QueueFrisbeeDrawTransfer(GetHardwareDmaQueue(&core->state),
                group.tiles.GetData(), core->palette_pair_tiles.tiles.GetTileIndex(),
                group.tiles.GetByteCount(), OBJ_VRAM_TILES);
            switch (GetFarmerOutfitColor(core->save->farmer))
            {
                case OUTFIT_COLOR_BLUE:
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        gPlayerOutfitBluePalette, OBJ_PLTT_BANKS[core->palette_pair_tiles.palettes[0].GetIndex()],
                        group.palettes.GetByteCount() >> 1);
                    break;
                case OUTFIT_COLOR_PINK:
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        gPlayerOutfitPinkPalette, OBJ_PLTT_BANKS[core->palette_pair_tiles.palettes[0].GetIndex()],
                        group.palettes.GetByteCount() >> 1);
                    break;
                case OUTFIT_COLOR_GREEN:
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        gPlayerOutfitGreenPalette, OBJ_PLTT_BANKS[core->palette_pair_tiles.palettes[0].GetIndex()],
                        group.palettes.GetByteCount() >> 1);
                    break;
                case OUTFIT_COLOR_ORANGE:
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        gPlayerOutfitOrangePalette, OBJ_PLTT_BANKS[core->palette_pair_tiles.palettes[0].GetIndex()],
                        group.palettes.GetByteCount() >> 1);
                    break;
                case OUTFIT_COLOR_WHITE:
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        gPlayerOutfitWhitePalette, OBJ_PLTT_BANKS[core->palette_pair_tiles.palettes[0].GetIndex()],
                        group.palettes.GetByteCount() >> 1);
                    break;
                case OUTFIT_COLOR_RED:
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        gPlayerOutfitRedPalette, OBJ_PLTT_BANKS[core->palette_pair_tiles.palettes[0].GetIndex()],
                        group.palettes.GetByteCount() >> 1);
                    break;
                default:
                    QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                        gPlayerOutfitBluePalette, OBJ_PLTT_BANKS[core->palette_pair_tiles.palettes[0].GetIndex()],
                        group.palettes.GetByteCount() >> 1);
                    break;
            }
            {
                HardwareDmaQueue * queue = GetHardwareDmaQueue(&core->state);
                IndexedResourcePaletteBank const * palette_source = group.palettes.GetData();
                u32 half_size = group.palettes.GetByteCount() >> 1;
                QueueFrisbeeDrawTransfer(queue, palette_source,
                    core->palette_pair_tiles.palettes[1].GetIndex(),
                    group.palettes.GetByteCount() >> 1, OBJ_PLTT_BANKS, half_size);
            }
        }
        {
            HardwareSpriteOamRecord const * sprites = group.sprites.Data();
            u32 sprite_count = 0;
            if (sprites)
                sprite_count = group.sprites.count;
            DrawFrisbeePaletteMappedSprites(
                core, sprites, sprite_count, &parameters,
                &core->palette_pair_tiles);
        }
    }

    if (core->dog_dust_sprite.visible == 1)
    {
        group = core->dog_dust_sprite.resource.GetGroupData();
        parameters = core->dog_dust_sprite.parameters;
        parameters.x = (core->dog_x >> 16) - core->course_scroll_x;
        parameters.y = core->dog_y >> 16;
        parameters.priority = 2;
        parameters.tile_offset = core->dog_dust_tiles.GetTileIndex();
        parameters.palette_offset = core->dust_palette.GetIndex();
        parameters.mosaic = 1;
        if (core->dog_dust_sprite.animation_update.flags.group_changed)
        {
            QueueFrisbeeDrawTransfer(GetHardwareDmaQueue(&core->state),
                group.tiles.GetData(), core->dog_dust_tiles.GetTileIndex(),
                group.tiles.GetByteCount(), OBJ_VRAM_TILES);
        }
        DrawFrisbeeSpriteGroup(core, group, parameters);
    }

    group = core->dog_sprite.resource.GetGroupData();
    parameters = core->dog_sprite.parameters;
    parameters.x = (core->dog_x >> 16) - core->course_scroll_x;
    parameters.y = core->dog_y >> 16;
    parameters.priority = 2;
    parameters.tile_offset = core->dog_tiles.GetTileIndex();
    parameters.palette_offset = core->dog_palette.GetIndex();
    parameters.mosaic = 1;
    if (core->dog_sprite.animation_update.flags.group_changed)
    {
        QueueFrisbeeDrawTransfer(GetHardwareDmaQueue(&core->state),
            group.tiles.GetData(), core->dog_tiles.GetTileIndex(),
            group.tiles.GetByteCount(), OBJ_VRAM_TILES);
    }
    DrawFrisbeeSpriteGroup(core, group, parameters);
    if (core->emotion_bubble_sprite.visible == 1)
    {
        group = core->emotion_bubble_sprite.resource.GetGroupData();
        parameters = core->emotion_bubble_sprite.parameters;
        parameters.x = (core->dog_x >> 16) - core->course_scroll_x - 8;
        parameters.y = (core->dog_y >> 16) - 24;
        parameters.priority = 2;
        parameters.tile_offset = core->emotion_bubble_tiles.GetTileIndex();
        parameters.palette_offset = core->emotion_bubble_palette.GetIndex();
        parameters.mosaic = 1;
        if (core->emotion_bubble_sprite.animation_update.flags.group_changed)
        {
            QueueFrisbeeDrawTransfer(GetHardwareDmaQueue(&core->state),
                group.tiles.GetData(), core->emotion_bubble_tiles.GetTileIndex(),
                group.tiles.GetByteCount(), OBJ_VRAM_TILES);
        }
        DrawFrisbeeSpriteGroup(core, group, parameters);
    }

    if (core->reward_sprite.visible == 1)
    {
        group = core->reward_sprite.resource.GetGroupData();
        parameters = core->reward_sprite.parameters;
        parameters.x = (core->dog_x >> 16) - core->course_scroll_x;
        parameters.y = (core->dog_y >> 16) - (core->reward_icon_rise + 8);
        parameters.priority = 2;
        parameters.tile_offset = core->reward_tiles.GetTileIndex();
        parameters.palette_offset = core->reward_palette.GetIndex();
        parameters.mosaic = 1;
        if (core->reward_sprite.animation_update.flags.group_changed)
        {
            QueueFrisbeeDrawTransfer(GetHardwareDmaQueue(&core->state),
                group.tiles.GetData(), core->reward_tiles.GetTileIndex(),
                group.tiles.GetByteCount(), OBJ_VRAM_TILES);
        }
        DrawFrisbeeSpriteGroup(core, group, parameters);
    }

    if (core->disc_landing_sprite.visible == 1)
    {
        group = core->disc_landing_sprite.resource.GetGroupData();
        parameters = core->disc_landing_sprite.parameters;
        parameters.x = (core->disc_x >> 16) - core->course_scroll_x;
        parameters.y = core->disc_y >> 16;
        parameters.priority = 2;
        parameters.tile_offset = core->disc_landing_tiles.GetTileIndex();
        parameters.palette_offset = core->dust_palette.GetIndex();
        parameters.mosaic = 1;
        if (core->disc_landing_sprite.animation_update.flags.group_changed)
        {
            QueueFrisbeeDrawTransfer(GetHardwareDmaQueue(&core->state),
                group.tiles.GetData(), core->disc_landing_tiles.GetTileIndex(),
                group.tiles.GetByteCount(), OBJ_VRAM_TILES);
        }
        DrawFrisbeeSpriteGroup(core, group, parameters);
    }

    if (core->disc_sprite.visible == 1)
    {
        group = core->disc_sprite.resource.GetGroupData();
        parameters = core->disc_sprite.parameters;
        parameters.x = (core->disc_x >> 16) - core->course_scroll_x;
        parameters.y = core->disc_y >> 16;
        parameters.priority = 2;
        parameters.tile_offset = core->disc_tiles.GetTileIndex();
        parameters.palette_offset = core->disc_palette.GetIndex();
        parameters.mosaic = 1;
        if (core->disc_sprite.animation_update.flags.group_changed)
        {
            QueueFrisbeeDrawTransfer(GetHardwareDmaQueue(&core->state),
                group.tiles.GetData(), core->disc_tiles.GetTileIndex(),
                group.tiles.GetByteCount(), OBJ_VRAM_TILES);
        }
        DrawFrisbeeSpriteGroup(core, group, parameters);
    }

    if (core->course_scroll_x <= 255)
    {
        ResolveIndexedResourceHandle(&core->shadow_sprite.resource, ANIMATION_SHADOW_DEFAULT);
        group = core->shadow_sprite.resource.GetGroupData();
        parameters = core->shadow_sprite.parameters;
        parameters.x = 64 - core->course_scroll_x;
        parameters.y = 80;
        parameters.priority = 2;
        parameters.tile_offset = core->shadow_tiles.GetTileIndex() + 2;
        parameters.palette_offset = core->shadow_palette.GetIndex();
        parameters.mosaic = 1;
        DrawFrisbeeSpriteGroup(core, group, parameters);
    }

    ResolveIndexedResourceHandle(&core->shadow_sprite.resource, ANIMATION_SHADOW_SMALL_ANIMAL);
    group = core->shadow_sprite.resource.GetGroupData();

    parameters = core->shadow_sprite.parameters;
    parameters.x = (core->dog_x >> 16) - core->course_scroll_x;
    parameters.y = 80;
    parameters.priority = 2;
    parameters.tile_offset = core->shadow_tiles.GetTileIndex();
    parameters.palette_offset = core->shadow_palette.GetIndex();
    parameters.mosaic = 1;
    DrawFrisbeeSpriteGroup(core, group, parameters);
    if (core->disc_sprite.visible == 1)
    {
        ResolveIndexedResourceHandle(&core->shadow_sprite.resource, ANIMATION_SHADOW_SMALL_ANIMAL);
        group = core->shadow_sprite.resource.GetGroupData();
        parameters = core->shadow_sprite.parameters;
        parameters.x = (core->disc_x >> 16) - core->course_scroll_x;
        parameters.y = 80;
        parameters.priority = 2;
        parameters.tile_offset = core->shadow_tiles.GetTileIndex();
        parameters.palette_offset = core->shadow_palette.GetIndex();
        parameters.mosaic = 1;
        DrawFrisbeeSpriteGroup(core, group, parameters);
    }
}

void DrawFrisbeePaletteMappedSprites(FrisbeeCore * core, HardwareSpriteOamRecord const * sprites,
    u32 count, IndexedResourceSpriteParameters const * parameters, FrisbeePalettePairTiles * resources)
{
    HardwareSpriteOamRecord const * cursor = sprites;
    HardwareSpriteOamRecord const * end = cursor + count;
    for (; cursor != end; ++cursor)
    {
        HardwareSpriteOamRecord sprite = *cursor;
        i32 x = static_cast<i16>(sprite.x);
        i32 y = static_cast<i16>(sprite.y);
        u32 const shape = sprite.shape;
        u32 const size = sprite.size;
        i32 width, height;
        if (shape == ST_OAM_SQUARE)
        {
            height = 8 << size;
            width = height;
        }
        else
        {
            u32 const long_side = 8 << (((size + 1) >> 1) + 1);
            u32 const short_side = size == ST_OAM_SIZE_1 ? 8 : long_side >> 1;
            if (shape != ST_OAM_H_RECTANGLE)
            {
                height = long_side;
                width = short_side;
            }
            else
            {
                height = short_side;
                width = long_side;
            }
        }
        if (parameters->flips & SPRITE_FLIP_HORIZONTAL)
        {
            x = -(x + width);
            sprite.horizontal_flip ^= 1;
        }
        if (parameters->flips & SPRITE_FLIP_VERTICAL)
        {
            y = -(y + height);
            sprite.vertical_flip ^= 1;
        }
        x += parameters->x;
        y += parameters->y;
        if (x + width <= 0 || x > 239 || y + height <= 0 || y > 159)
            continue;

        sprite.x = x;
        sprite.y = y;
        sprite.palette_bank = resources->palettes[sprite.palette_bank].GetIndex();
        sprite.tile_index += parameters->tile_offset;
        sprite.priority = parameters->priority;
        sprite.object_mode = parameters->object_mode;
        sprite.affine_mode = parameters->affine_mode;
        sprite.mosaic = parameters->mosaic;

        GetHardwareSpriteBuffer(&core->state)->AppendSprite(sprite);
    }
}

EC void DrawFrisbeeInterfaceSprite(FrisbeeCore * core, i32 x, i32 y, u32 index);
EC void DrawFrisbeeDistance(FrisbeeCore * core, i32 x, i32 y, i32 distance, u32 compact);

EC void DrawFrisbeeDistanceInterface(FrisbeeCore * core)
{
    DrawFrisbeeDistance(core, 8, 12, core->best_distance, false);
    DrawFrisbeeInterfaceSprite(core, 64, 20, FRISBEE_INTERFACE_METERS);
    if (!core->contest) {
        if (core->visible_distance_flags & FRISBEE_DISTANCE_PRACTICE) {
            DrawFrisbeeInterfaceSprite(core, FRISBEE_DISTANCE_X, FRISBEE_DISTANCE_Y, FRISBEE_INTERFACE_PRACTICE_THROW);
            DrawFrisbeeDistance(core, 192, 16, core->last_distance, true);
            DrawFrisbeeInterfaceSprite(core, 224, 16, FRISBEE_INTERFACE_COMPACT_METERS);
        }
    } else {
        if (core->visible_distance_flags & FRISBEE_DISTANCE_FIRST_THROW) {
            DrawFrisbeeInterfaceSprite(core, 160, 8, FRISBEE_INTERFACE_FIRST_THROW);
            DrawFrisbeeDistance(core, 192, 8, core->first_throw_distance, true);
            DrawFrisbeeInterfaceSprite(core, 224, 8, FRISBEE_INTERFACE_COMPACT_METERS);
        }
        if (core->visible_distance_flags & FRISBEE_DISTANCE_SECOND_THROW) {
            DrawFrisbeeInterfaceSprite(core, 160, 24, FRISBEE_INTERFACE_SECOND_THROW);
            DrawFrisbeeDistance(core, 192, 22, core->second_throw_distance, true);
            DrawFrisbeeInterfaceSprite(core, 224, 22, FRISBEE_INTERFACE_COMPACT_METERS);
        }
    }
    ++core->distance_flash_timer;
    if ((core->distance_flash_timer & 15) == 0)
        core->visible_distance_flags ^= core->distance_flash_mask;
}

EC void DrawFrisbeeDistance(FrisbeeCore * core, i32 x, i32 y, i32 distance, u32 compact)
{
    i32 divisor = 100;
    struct DigitLayout {
        u32 first_digit;
        i32 advance;
    };
    const DigitLayout layout = { compact ? FRISBEE_INTERFACE_FIRST_COMPACT_DIGIT : FRISBEE_INTERFACE_FIRST_DIGIT,
        compact == 0 ? 16 : 8 };
    const u32 first_digit = layout.first_digit;
    const i32 advance = layout.advance;

    do {
        const i32 digit = distance / divisor;
        DrawFrisbeeInterfaceSprite(core, x, y, digit + first_digit);
        x += advance;
        distance -= digit * divisor;
        divisor /= 10;
        if (divisor == 1) {
            DrawFrisbeeInterfaceSprite(core, x, y + advance, first_digit + FRISBEE_INTERFACE_DECIMAL_OFFSET);
            x += 8;
        }
    } while (divisor > 0);
}

EC void DrawFrisbeeInterfaceSprite(FrisbeeCore * core, i32 x, i32 y, u32 index)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group = core->interface_archive.GetGroupData(index);
    parameters.x = x;
    parameters.y = y;
    parameters.palette_offset = core->interface_sprite_palette.GetIndex();
    parameters.tile_offset = core->interface_sprite_tiles.GetTileIndex()
        + core->interface_sprite_tile_offsets[index];
    parameters.priority = 1;
    parameters.mosaic = 1;
    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(&core->state);
    DrawIndexedResourceSprites(buffer, group.sprites.Data(), group.sprites.Count(), &parameters);
}
