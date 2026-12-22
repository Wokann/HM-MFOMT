#include <stddef.h>
#include "graphics/archives/minigame_frisbee_interface/layout.h"
#include "constants/animations.h"
#include "constants/articles.h"
#include "constants/songs.h"
#include "allocation_failure.hh"
#include "frisbee_core.hh"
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
extern u8 const gFrisbeePracticeRefusalChance[5][6] ALIGN(1) = {
    {   0,  50, 100, 100, 100, 100 },
    {   0,  10, 100, 100, 100, 100 },
    {   0,   0,  50, 100, 100, 100 },
    {   0,   0,   0,  50, 100, 100 },
    {   0,   0,   0,   0,  50, 100 },
};

// Rows are eight-pixel cursor bands. Columns are 25-point dog skill bands.
extern u8 const gFrisbeeThrowFailedRollOutcomes[12][11] ALIGN(1) = {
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

extern u8 const gFrisbeeThrowPassedRollOutcomes[12][11] ALIGN(1) = {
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
extern u16 const gFrisbeeContestantPaletteResourceIds[] ALIGN(2) = {
    0x0659, 0x0665, 0x0671,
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
    : HardwareContext(HardwareInputRepeatParameters(30, 1)), save(image), unk_00C(0),
      ui_state(new UiStateOwner(0, 31, 0, unk_00C, ObjTileCollection(), ObjPaletteCollection())),
      music_player_1(1), music_player_0(0), music_player_2(2),
      actor_archive(&gActorIndexedResourceArchive),
      interface_archive(&gFrisbeeInterfaceSpriteArchive), direction_arrow_archive(&gFrisbeeDirectionArrowArchive),
      start_banner_archive(&gMinigameStartBannerArchive), pause_banner_archive(&gMinigamePauseBannerArchive),
      miss_banner_archive(&gMinigameMissBannerArchive),
      common_archive(&gCommonIndexedResourceArchive),
      good_banner_archive(&gFrisbeeGoodBannerArchive), dust_puff_archive(&gMinigameDustPuffArchive),
      emotion_bubble_archive(&gCharacterEmotionBubbleArchive),
      sprite_200(&actor_archive, 142), sprite_238(&actor_archive, 863),
      sprite_270(&interface_archive, 0), sprite_2A8(&direction_arrow_archive, 0),
      sprite_2E0(&actor_archive, ANIMATION_SHADOW_SMALL_ANIMAL), sprite_318(&common_archive, 204),
      sprite_350(&dust_puff_archive, 1), sprite_388(&dust_puff_archive, 2),
      sprite_3C0(&actor_archive, 1637), sprite_3F8(&emotion_bubble_archive, 2),
      sprite_430(&common_archive, 170),
      tiles_468(4), palette_470(), interface_sprite_tiles(7), interface_sprite_palette(),
      tiles_488(3), palette_490(), tiles_498(6), palette_4A0(),
      tiles_4A8(2), palette_4B0(), tiles_4B8(2), palette_4C0(),
      tiles_4C8(3), tiles_4D0(3), palette_4D8(),
      tiles_4E0(3), palette_4E8(false), tiles_4F0(3), palette_4F8(false),
      contest(is_contest)
{
    dog_gauge_limit = save->dog.frisbee_gauge_limit;
    dog_affection = save->dog.GetAffection();
    round_banner = 0;
    loaded_round_banner = 0;
    background_animation_frame = 0;
    background_animation_tick = 0;
    first_throw_distance = 0;
    second_throw_distance = 0;
    last_distance = save->dog.frisbee_record;
    visible_distance_flags = 7;
    distance_flash_mask = 0;
    distance_flash_timer = 0;
    round_throw_count = 0;
    daily_throw_count = save->dog.frisbee_throws_today;
    pause_flags = 0;
    dialogue_phase = 2;
}

enum FrisbeeRoundBanner {
    FRISBEE_ROUND_BANNER_NONE,
    FRISBEE_ROUND_BANNER_START,
    FRISBEE_ROUND_BANNER_MISS,
    FRISBEE_ROUND_BANNER_GOOD
};

enum FrisbeeDialoguePhase {
    DIALOGUE_REQUEST_WINDOW = 0,
    DIALOGUE_CLOSE_WINDOW = 1,
    DIALOGUE_FINISHED = 2,
    DIALOGUE_QUEUE_MESSAGE = 3,
    DIALOGUE_WAIT_FOR_CHOICE = 4,
    DIALOGUE_MESSAGE_COMPLETE = 5
};

extern "C" void LoadFrisbeeBackground(FrisbeeCore * core);
extern "C" void InitializeFrisbeeInterfaceResources(FrisbeeCore * core);
extern "C" i32 UpdateFrisbeeRound(FrisbeeCore * core);
extern "C" void DrawFrisbeeRound(FrisbeeCore * core);
static void UpdateFrisbeeDialogue(FrisbeeCore * core);

enum FrisbeeRoundPhase {
    ROUND_OPEN = 0,
    ROUND_WAIT_FOR_INITIAL_FADE = 1,
    ROUND_ASK_FOR_EXPLANATION = 2,
    ROUND_DESCRIBE_TIMING = 3,
    ROUND_DEMONSTRATE_GAUGE = 4,
    ROUND_DESCRIBE_GREEN_ZONE = 5,
    ROUND_DESCRIBE_RED_ZONE = 6,
    ROUND_DESCRIBE_PRACTICE = 7,
    ROUND_DESCRIBE_TOURNAMENT = 8,
    ROUND_REPEAT_EXPLANATION = 9,
    ROUND_RESTART = 10,
    ROUND_WAIT_FOR_RESTART_FADE = 11,
    ROUND_START_COUNTDOWN = 12,
    ROUND_HIDE_START_BANNER = 13,
    ROUND_AIM = 14,
    ROUND_THROW_ACTIVE = 16,
    ROUND_HOLD_GOOD_BANNER = 17,
    ROUND_HOLD_DISTANCE = 18,
    ROUND_HOLD_MISS_BANNER = 19,
    ROUND_FOUND_ITEM = 20,
    ROUND_FOUND_NOTHING = 21,
    ROUND_RECORD_THROW = 22,
    ROUND_ASK_TO_PLAY_AGAIN = 23,
    ROUND_ANNOUNCE_NEXT_THROW = 24,
    ROUND_ANNOUNCE_TOURNAMENT_END = 25,
    ROUND_ANNOUNCE_DOG_REFUSAL = 26,
    ROUND_CLOSE = 27,
    ROUND_WAIT_FOR_FINAL_FADE = 28,
};

enum FrisbeeRunState {
    RUN_FINISH = 0,
    RUN_RESTART_AFTER_EXPLANATION = 1,
    RUN_RESTART_EXPLANATION = 2,
};

enum {
    ROUND_PAUSED = 1,
    ROUND_PAUSE_AVAILABLE = 2,
    INITIAL_DOG_SPRITE_ID = 0x35F,
    COURSE_FRAMES_PER_BACKGROUND = 20,
};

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
    previous_dog_animation_id = INITIAL_DOG_SPRITE_ID;
    music_player_0.Start(0x21);

    round_phase = ROUND_OPEN;
    bool finished = false;
    i32 restart = RUN_FINISH;

    do {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        rand();

        if (pause_flags & ROUND_PAUSE_AVAILABLE) {
            if (static_cast<u16>(GetHardwarePressedKeys(&state) & START_BUTTON)) {
                pause_flags ^= ROUND_PAUSED;
                music_player_2.Start(0xB8);
            }
            if (pause_flags & ROUND_PAUSED) {
                DrawFrisbeeRound(this);
                continue;
            }
        }

        switch (round_phase) {
        case ROUND_OPEN:
        case ROUND_RESTART: {
            dog_x = 96 << 16;
            dog_y = 80 << 16;
            throw_outcome = 0;
            dog_movement_flags = 0;
            dog_animation_id = INITIAL_DOG_SPRITE_ID;
            course_scroll_x = 0;
            power_gauge_cursor_y = 143;
            best_distance = 0;
            if (restart == RUN_RESTART_AFTER_EXPLANATION) {
                UpdatePowerGauge(dog_gauge_limit);
                round_phase = ROUND_WAIT_FOR_RESTART_FADE;
            } else {
                UpdatePowerGauge(128);
                round_phase = ROUND_WAIT_FOR_INITIAL_FADE;
            }
            sprite_318.visible = 0;
            disc_landing_effect_started = 0;
            round_action_phase = 0;
            disc_phase = 0;
            dog_action_phase = 0;

            HardwareBlendObject * effect = fade.object;
            i16 step = 0x889;
            effect->blend.Begin(step, 1, 1);
            GetHardwareCommandList(&state)->Append(fade.object);
            break;
        }

        case ROUND_WAIT_FOR_INITIAL_FADE: {
            if (fade.IsQueued())
                break;
            dialogue_phase = DIALOGUE_REQUEST_WINDOW;
            if (restart == RUN_FINISH) {
                round_phase = ROUND_ASK_FOR_EXPLANATION;
                break;
            }
            round_phase = ROUND_DESCRIBE_TIMING;
            break;
        }

        case ROUND_ASK_FOR_EXPLANATION:
            if (dialogue_phase != DIALOGUE_FINISHED)
                break;
            if (dialogue_choice == 1) {
                pause_flags = 0;
                restart = RUN_RESTART_AFTER_EXPLANATION;
                round_phase = ROUND_CLOSE;
            } else {
                round_action_phase = 4;
                round_phase = ROUND_DESCRIBE_TIMING;
            }
            break;

        case ROUND_DESCRIBE_TIMING:
            if (dialogue_phase != DIALOGUE_FINISHED)
                break;
            round_action_phase = 4;
            round_phase = ROUND_DEMONSTRATE_GAUGE;
            break;

        case ROUND_DEMONSTRATE_GAUGE:
            if (power_gauge_sweep_count > 2 && power_gauge_cursor_y <= 111) {
                pause_flags = ROUND_PAUSED;
                dialogue_phase = DIALOGUE_REQUEST_WINDOW;
                round_phase = ROUND_DESCRIBE_GREEN_ZONE;
            }
            break;

        case ROUND_DESCRIBE_GREEN_ZONE:
            if (dialogue_phase != DIALOGUE_FINISHED)
                break;
            dialogue_phase = DIALOGUE_REQUEST_WINDOW;
            round_phase = ROUND_DESCRIBE_RED_ZONE;
            break;

        case ROUND_DESCRIBE_RED_ZONE:
            if (dialogue_phase != DIALOGUE_FINISHED)
                break;
            dialogue_phase = DIALOGUE_REQUEST_WINDOW;
            if (!contest)
                round_phase = ROUND_DESCRIBE_PRACTICE;
            else
                round_phase = ROUND_DESCRIBE_TOURNAMENT;
            break;

        case ROUND_DESCRIBE_PRACTICE:
        case ROUND_DESCRIBE_TOURNAMENT:
        case ROUND_REPEAT_EXPLANATION:
            if (dialogue_phase != DIALOGUE_FINISHED)
                break;
            if (dialogue_choice == 0) {
                restart = RUN_RESTART_AFTER_EXPLANATION;
            } else {
                pause_flags = 0;
                round_action_phase = 2;
                restart = RUN_RESTART_EXPLANATION;
            }
            round_phase = ROUND_CLOSE;
            break;

        case ROUND_WAIT_FOR_RESTART_FADE: {
            if (fade.IsQueued())
                break;
            pause_flags = 0;
            round_action_phase = 2;
            countdown_frames = 60;
            round_phase = ROUND_START_COUNTDOWN;
            break;
        }

        case ROUND_START_COUNTDOWN:
            if (--countdown_frames < 0) {
                music_player_2.Start(0xBB);
                power_gauge_cursor_y = 143;
                countdown_frames = 60;
                round_banner = FRISBEE_ROUND_BANNER_START;
                round_phase++;
            }
            break;

        case ROUND_HIDE_START_BANNER:
            if (--countdown_frames < 0) {
                round_banner = FRISBEE_ROUND_BANNER_NONE;
                round_action_phase = 4;
                round_phase++;
            }
            break;

        case ROUND_AIM:
            if (static_cast<u16>(GetHardwarePressedKeys(&state) & A_BUTTON)) {
                round_phase = ROUND_THROW_ACTIVE;
                pause_flags = ROUND_PAUSE_AVAILABLE;
            }
            break;

        case ROUND_THROW_ACTIVE:
            if (!throw_finished)
                break;
            pause_flags = 0;
            switch (throw_outcome) {
            case 1:
            case 2:
                if (power_gauge_cursor_y < power_gauge_endpoint_y)
                    dog_gauge_limit += 2;
                else
                    ++dog_gauge_limit;
                if (dog_gauge_limit > 250)
                    dog_gauge_limit = 250;
                music_player_2.Start(0xBC);
                countdown_frames = 60;
                round_banner = FRISBEE_ROUND_BANNER_GOOD;
                round_phase = ROUND_HOLD_GOOD_BANNER;
                break;
            case 3:
            case 4:
            case 5:
            case 7:
                if (power_gauge_cursor_y < power_gauge_endpoint_y + 16)
                    dog_affection = dog_affection > 0 ? dog_affection - 1 : 0;
                music_player_2.Start(0xB7);
                countdown_frames = 60;
                round_banner = FRISBEE_ROUND_BANNER_MISS;
                round_phase = ROUND_HOLD_MISS_BANNER;
                break;
            case 6:
                dialogue_phase = DIALOGUE_REQUEST_WINDOW;
                round_phase = ROUND_ANNOUNCE_DOG_REFUSAL;
                break;
            case 8:
                music_player_2.Start(0xBC);
                dialogue_phase = DIALOGUE_REQUEST_WINDOW;
                round_phase = ROUND_FOUND_ITEM;
                break;
            case 9:
                music_player_2.Start(0xB7);
                dialogue_phase = DIALOGUE_REQUEST_WINDOW;
                round_phase = ROUND_FOUND_NOTHING;
                break;
            }
            break;

        case ROUND_HOLD_GOOD_BANNER:
            if (--countdown_frames < 0) {
                round_banner = FRISBEE_ROUND_BANNER_NONE;
                countdown_frames = 128;
                if (best_distance > last_distance)
                    last_distance = best_distance;
                if (!contest) {
                    distance_flash_mask = 1;
                } else if (round_throw_count == 0) {
                    distance_flash_mask = 2;
                    first_throw_distance = best_distance;
                } else {
                    distance_flash_mask = 4;
                    second_throw_distance = best_distance;
                }
                distance_flash_timer = 0;
                round_phase = ROUND_HOLD_DISTANCE;
            }
            break;

        case ROUND_HOLD_DISTANCE:
            if (--countdown_frames < 0) {
                visible_distance_flags = 7;
                distance_flash_mask = 0;
                dialogue_phase = DIALOGUE_REQUEST_WINDOW;
                round_phase = ROUND_RECORD_THROW;
            }
            break;

        case ROUND_HOLD_MISS_BANNER:
            if (--countdown_frames < 0) {
                round_banner = FRISBEE_ROUND_BANNER_NONE;
                dialogue_phase = DIALOGUE_REQUEST_WINDOW;
                round_phase = ROUND_RECORD_THROW;
            }
            break;

        case ROUND_FOUND_ITEM:
            if (dialogue_phase == DIALOGUE_FINISHED) {
                sprite_430.visible = 0;
                dialogue_phase = DIALOGUE_REQUEST_WINDOW;
                round_phase = ROUND_RECORD_THROW;
            }
            break;

        case ROUND_FOUND_NOTHING:
            if (dialogue_phase == DIALOGUE_FINISHED) {
                dialogue_phase = DIALOGUE_REQUEST_WINDOW;
                round_phase = ROUND_RECORD_THROW;
            }
            break;

        case ROUND_RECORD_THROW: {
            daily_throw_count++;
            ++round_throw_count;
            if (!contest) {
                round_phase = ROUND_ASK_TO_PLAY_AGAIN;
                break;
            }
            if (round_throw_count == 1) {
                round_phase = ROUND_ANNOUNCE_NEXT_THROW;
                break;
            }
            round_phase = ROUND_ANNOUNCE_TOURNAMENT_END;
            break;
        }

        case ROUND_ASK_TO_PLAY_AGAIN:
            if (dialogue_phase != DIALOGUE_FINISHED)
                break;
            if (dialogue_choice == 0)
                restart = RUN_RESTART_AFTER_EXPLANATION;
            else
                restart = RUN_FINISH;
            round_phase = ROUND_CLOSE;
            break;

        case ROUND_ANNOUNCE_NEXT_THROW:
            if (dialogue_phase != DIALOGUE_FINISHED)
                break;
            restart = RUN_RESTART_AFTER_EXPLANATION;
            round_phase = ROUND_CLOSE;
            break;

        case ROUND_ANNOUNCE_TOURNAMENT_END:
        case ROUND_ANNOUNCE_DOG_REFUSAL:
            if (dialogue_phase != DIALOGUE_FINISHED)
                break;
            restart = RUN_FINISH;
            round_phase = ROUND_CLOSE;
            break;

        case ROUND_CLOSE: {
            HardwareBlendObject * effect = fade.object;
            i16 step = 0x889;
            effect->blend.End(step, 1, 1);
            GetHardwareCommandList(&state)->Append(fade.object);
            round_phase++;
            break;
        }

        case ROUND_WAIT_FOR_FINAL_FADE: {
            if (fade.IsQueued())
                break;
            if (restart != RUN_FINISH) {
                round_phase = ROUND_OPEN;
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
                i32 position = 10;
                if (first_throw_distance < second_throw_distance)
                    first_throw_distance = second_throw_distance;

                for (i32 i = 0; i < 10; ++i) {
                    CopyAnimalFestivalRankingEntry(save->animal_festival_opponents.entries,
                        &ranking, i);
                    if (static_cast<i16>(ranking.score) > first_throw_distance)
                        continue;
                    position = i;
                    break;
                }
                if (position < 10) {
                    if (position < 9) {
                        for (i32 i = 9; i > position; --i) {
                            CopyAnimalFestivalRankingEntry(save->animal_festival_opponents.entries,
                                &ranking, i - 1);
                            SetAnimalFestivalRankingEntry(save->animal_festival_opponents.entries,
                                &ranking, i);
                        }
                    }
                    ranking.animal_index = 0;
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
        if (tick < COURSE_FRAMES_PER_BACKGROUND) {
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
    case 0:
        if (core->dialogue_phase == DIALOGUE_REQUEST_WINDOW) {
            OpenUiWindow(core->ui_state.Get());
            core->dialogue_phase = DIALOGUE_QUEUE_MESSAGE;
        } else {
            core->dialogue_phase = DIALOGUE_FINISHED;
        }
        break;
    case 3:
        if (core->dialogue_phase == DIALOGUE_MESSAGE_COMPLETE) {
            CloseUiWindow(core->ui_state.Get());
            core->dialogue_phase = DIALOGUE_CLOSE_WINDOW;
        } else if (core->dialogue_phase == DIALOGUE_WAIT_FOR_CHOICE) {
            u32 choice = core->ui_state->GetChoiceResult();
            i16 first_option = 0;
            core->dialogue_phase = DIALOGUE_QUEUE_MESSAGE;
            switch (core->round_phase) {
            case ROUND_ASK_FOR_EXPLANATION:
                if (choice == 1) {
                    core->dialogue_choice = first_option;
                    core->round_phase = ROUND_DESCRIBE_TIMING;
                } else if (choice == 2) {
                    core->dialogue_choice = 1;
                    core->dialogue_phase = DIALOGUE_MESSAGE_COMPLETE;
                }
                break;
            case ROUND_REPEAT_EXPLANATION:
                if (choice == 1)
                    core->dialogue_choice = first_option;
                else if (choice == 2)
                    core->dialogue_choice = 1;
                core->dialogue_phase = DIALOGUE_MESSAGE_COMPLETE;
                break;
            case ROUND_ASK_TO_PLAY_AGAIN:
                if (choice == 1)
                    core->dialogue_choice = first_option;
                else if (choice == 2)
                    core->dialogue_choice = 1;
                core->dialogue_phase = DIALOGUE_MESSAGE_COMPLETE;
                break;
            }
        } else if (core->dialogue_phase == DIALOGUE_QUEUE_MESSAGE) {
            core->dialogue_phase = DIALOGUE_MESSAGE_COMPLETE;
            switch (core->round_phase) {
            case ROUND_ASK_FOR_EXPLANATION:
                SetUiWindowPromptChoices(core->ui_state.Get(), gText_Frisbee_ExplanationQuestion,
                    gText_Frisbee_Yes, gText_Frisbee_No, nullptr, nullptr, nullptr);
                core->dialogue_phase = DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case ROUND_DESCRIBE_TIMING:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationCursorTiming);
                break;
            case ROUND_DESCRIBE_GREEN_ZONE:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationGreenZone);
                break;
            case ROUND_DESCRIBE_RED_ZONE:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationRedZone);
                break;
            case ROUND_DESCRIBE_PRACTICE:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationPractice);
                core->round_phase = ROUND_REPEAT_EXPLANATION;
                core->dialogue_phase = DIALOGUE_QUEUE_MESSAGE;
                break;
            case ROUND_DESCRIBE_TOURNAMENT:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ExplanationTournament);
                core->round_phase = ROUND_REPEAT_EXPLANATION;
                core->dialogue_phase = DIALOGUE_QUEUE_MESSAGE;
                break;
            case ROUND_REPEAT_EXPLANATION:
                SetUiWindowPromptChoices(core->ui_state.Get(), gText_Frisbee_ExplainAgain,
                    gText_Frisbee_No, gText_Frisbee_Yes, nullptr, nullptr, nullptr);
                core->dialogue_phase = DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case ROUND_ANNOUNCE_NEXT_THROW:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_ThrowAgain);
                break;
            case ROUND_ANNOUNCE_TOURNAMENT_END:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_TournamentFinished);
                break;
            case ROUND_ASK_TO_PLAY_AGAIN:
                SetUiWindowPromptChoices(core->ui_state.Get(), gText_Frisbee_PlayAgain,
                    gText_Frisbee_Yes, gText_Frisbee_No, nullptr, nullptr, nullptr);
                core->dialogue_phase = DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case ROUND_ANNOUNCE_DOG_REFUSAL:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_DogNoLongerWantsToPlay);
                break;
            case ROUND_FOUND_ITEM:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_Frisbee_FoundItem, &core->text_variables);
                break;
            case ROUND_FOUND_NOTHING:
                SetUiWindowText(core->ui_state.Get(), gText_Frisbee_FoundNothing);
                break;
            }
        }
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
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
    if (core->pause_flags & 1)
    {
        return 0;
    }
    switch (core->round_action_phase)
    {
        case 0:
            ResolveIndexedResourceHandle(&core->sprite_200.resource, 0x8A);
            core->round_action_phase++;
            break;
        case 2:
            ResolveIndexedResourceHandle(&core->sprite_200.resource, 0x8A);
            break;
        case 4:
            core->power_gauge_velocity = 0x4000;
            core->power_gauge_acceleration = 0x1000;
            core->power_gauge_sweep_count = 0;
            ResolveIndexedResourceHandle(&core->sprite_200.resource, 0x92);
            core->round_action_phase++;
            break;
        case 5:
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
            if (core->power_gauge_cursor_y < 48)
            {
                core->power_gauge_cursor_y = 143;
                core->power_gauge_velocity = 0x4000;
                core->power_gauge_acceleration = 0x1000;
                core->power_gauge_sweep_count++;
            }
            if (core->round_phase == 16)
            {
                i16 previous_y = core->previous_power_gauge_cursor_y;
                i16 new_y = core->power_gauge_cursor_y;
                i16 sweep_distance;
                if (previous_y < core->power_gauge_cursor_y)
                {
                    new_y = 48;
                }
                sweep_distance = previous_y - new_y;
                if (sweep_distance > 1)
                {
                    new_y = new_y + (rand() >> 8) % sweep_distance;
                    if (new_y < 48)
                    {
                        new_y = 48;
                    }
                }
                core->power_gauge_cursor_y = new_y;
                core->round_action_phase = 7;
            }
            break;
        case 7:
            if (core->sprite_200.animation_update.flags.wrapped)
            {
                ResolveIndexedResourceHandle(&core->sprite_200.resource, 0x96);
                core->throw_animation_groups = 0;
                core->round_action_phase++;
            }
            break;
        case 8:
            if (core->sprite_200.animation_update.flags.group_changed)
            {
                if (++core->throw_animation_groups == 3)
                {
                    core->disc_x = 0x500000;
                    core->disc_y = 0x440000;
                    if (core->power_gauge_cursor_y == 48)
                    {
                        core->throw_distance = 999;
                    }
                    else
                    {
                        core->throw_distance =
                            (143 - core->power_gauge_cursor_y) * 10 + (rand() >> 8) % 10;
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
                    if (core->throw_outcome != 2)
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
                    core->disc_phase = 1;
                    core->sprite_318.visible = 1;
                }
            }
            if (core->sprite_200.animation_update.flags.wrapped)
            {
                ResolveIndexedResourceHandle(&core->sprite_200.resource, 0x195);
                core->round_action_phase++;
            }
            break;
        case 9:
            break;
    }
    switch (core->disc_phase)
    {
        case 1:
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
                        core->sprite_388.visible = 1;
                        core->disc_landing_effect_started = 1;
                    }
                }
            }
            core->disc_progress_step -=
                core->disc_progress_decay;
            if (core->disc_progress_step < 0)
            {
                core->disc_progress_step = 0;
                core->disc_phase = 0;
            }
            break;
        case 0:
            ResolveIndexedResourceHandle(&core->sprite_318.resource, 0xCC);
            break;
        case 2:
        {
            i32 anim;
            core->disc_x = core->dog_x;
            core->disc_y = core->dog_y;
            anim = 0xBC;
            switch (core->dog_animation_id)
            {
                case 0x370:
                    anim = 0xBC;
                    break;
                case 0x373:
                    anim = 0xBF;
                    break;
                case 0x363:
                    anim = 0xB3;
                    break;
                case 0x38B:
                    anim = 0xC3;
                    break;
                case 0x38F:
                    anim = 0xC7;
                    break;
                case 0x393:
                    anim = 0xCB;
                    break;
            }
            ResolveIndexedResourceHandle(&core->sprite_318.resource, anim);
            break;
        }
    }
    if (core->previous_dog_animation_id !=
        core->dog_animation_id)
    {
        ResolveIndexedResourceHandle(&core->sprite_238.resource, core->dog_animation_id);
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
        core->sprite_350.visible = 1;
    }
    else
    {
        core->sprite_350.visible = 0;
    }
    switch (core->dog_action_phase)
    {
        case 0:
            switch (core->throw_outcome)
            {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 8:
                    core->dog_action_phase = 1;
                    break;
                case 6:
                    core->dog_animation_id = 0x35F;
                    core->dog_movement_flags = 0;
                    core->dog_action_timer = 60;
                    core->dog_action_phase = 8;
                    break;
                case 7:
                    core->dog_action_timer = 60;
                    core->dog_action_phase = 13;
                    break;
            }
            break;
        case 1:
            if (core->disc_x - 0x100000 >
                core->dog_x)
            {
                core->dog_animation_id = 0x367;
                core->dog_speed = 0;
                core->dog_movement_flags = 3;
                switch (core->throw_outcome)
                {
                    case 1:
                        core->dog_action_timer = 0;
                        core->dog_action_phase = 2;
                        break;
                    case 2:
                        core->dog_action_timer = 0;
                        core->dog_action_phase = 5;
                        break;
                    case 3:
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
                        core->dog_action_phase = 10;
                        break;
                    case 4:
                        core->throw_distance =
                            core->throw_distance > 0x3BFFFF
                            ? core->throw_distance - 0x1E0000
                            : 0;
                        core->dog_action_phase = 5;
                        break;
                    case 5:
                    case 8:
                        core->dog_action_phase = 7;
                        break;
                }
            }
            break;
        case 2:
            if (core->dog_x - 0x600000 >=
                core->throw_distance)
            {
                core->dog_x = core->throw_distance + 0x600000;
                core->dog_speed = core->dog_target_speed >> 1;
                core->dog_action_timer = 60;
                core->dog_movement_flags = 0;
                core->dog_animation_id = 0x363;
                core->disc_phase = 2;
                core->dog_action_phase = 3;
            }
            else
            {
                if ((++core->dog_action_timer & 0x3F) == 0 && (rand() & 1))
                {
                    core->music_player_2.Start(AUDIO_SFX_DOG_BARK);
                }
            }
            break;
        case 3:
            core->dog_x +=
                core->dog_speed;
            if (--core->dog_action_timer < 0)
            {
                core->dog_animation_id = 0x373;
                core->dog_action_phase = 4;
            }
            break;
        case 4:
            round_finished = 1;
            break;
        case 5:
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
        case 6:
        {
            i32 v;
            core->dog_y -=
                core->dog_jump_velocity;
            v = core->dog_jump_velocity - 0x1000;
            core->dog_jump_velocity = v;
            if (core->dog_y > 0x4FFFFF)
            {
                if (core->throw_outcome == 2)
                {
                    core->dog_y = 0x500000;
                    core->dog_jump_velocity = 0;
                    core->dog_speed = core->dog_target_speed >> 1;
                    core->dog_action_timer = 60;
                    core->dog_movement_flags = 0;
                    core->dog_animation_id = 0x363;
                    core->dog_action_phase = 3;
                }
                else
                {
                    core->dog_animation_id = 0x35F;
                    core->dog_movement_flags = 0;
                    core->dog_action_timer = 60;
                    core->dog_action_phase = 12;
                }
            }
            else if (v > 0x8000)
            {
                core->dog_animation_id = 0x38B;
            }
            else if (v < -0x8000)
            {
                core->dog_animation_id = 0x393;
            }
            else
            {
                core->dog_movement_flags &= 0xFFFD;
                core->dog_animation_id = 0x38F;
                if (core->throw_outcome == 2)
                {
                    core->disc_phase = 2;
                }
            }
            break;
        }
        case 7:
            if (core->dog_x - 0x600000 > 0xC7FFFF)
            {
                if (core->dog_speed == 0)
                {
                    core->dog_animation_id = 0x35F;
                    core->dog_movement_flags = 0;
                    core->dog_action_timer = 60;
                    core->dog_action_phase = 8;
                }
                else
                {
                    core->dog_animation_id = 0x363;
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
        case 8:
            if (--core->dog_action_timer < 0)
            {
                if (core->throw_outcome != 8)
                {
                    core->dog_action_timer = 60;
                    core->dog_animation_id = ANIMATION_FARM_DOG_IDLE;
                    core->dog_action_phase = 9;
                }
                else
                {
                    core->dog_action_timer = 30;
                    core->dog_animation_id = ANIMATION_FARM_DOG_IDLE;
                    core->dog_action_phase = 14;
                    ResolveIndexedResourceHandle(&core->sprite_3F8.resource, 2);
                    core->sprite_3F8.visible = 1;
                }
            }
            break;
        case 9:
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_timer = 0;
                round_finished = 1;
            }
            break;
        case 10:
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
                core->dog_animation_id = 0x363;
                core->dog_action_phase = 11;
            }
            else
            {
                if ((++core->dog_action_timer & 0x3F) == 0 && (rand() & 1))
                {
                    core->music_player_2.Start(AUDIO_SFX_DOG_BARK);
                }
            }
            break;
        case 11:
            core->dog_x +=
                core->dog_speed;
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_timer = 60;
                core->dog_animation_id = 0x36B;
                core->dog_action_phase = 12;
            }
            break;
        case 12:
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_timer = 60;
                core->dog_animation_id = ANIMATION_FARM_DOG_IDLE;
                core->dog_action_phase = 13;
            }
            break;
        case 13:
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_timer = 0;
                if (core->disc_phase == 0)
                {
                    round_finished = 1;
                }
            }
            break;
        case 14:
            if (--core->dog_action_timer < 0)
            {
                core->sprite_3F8.visible = 0;
                core->dog_action_timer = 30;
                core->dog_animation_id = ANIMATION_FARM_DOG_IDLE;
                core->dog_action_phase = 15;
            }
            break;
        case 15:
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_timer = 60;
                core->dog_animation_id = 0x368;
                core->dog_action_phase = 16;
            }
            break;
        case 16:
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
                    IndexedResourceResult * resolved_entries = &core->sprite_430.resource.resolved_resource;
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
                    IndexedResourceHandle * reward_handle = &core->sprite_430.resource;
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
                    i32 slot_index = core->palette_4F8.GetIndex();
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
                    slot_index = core->tiles_4F0.GetTileIndex();
                    byte_count = tiles.data ? tile_range->byte_count : 0;
                    {
                        HardwareDmaQueue * active_queue = tile_queue;
                        transfer.SetCopy(source, OBJ_VRAM_TILES[slot_index], byte_count);
                        AppendFrisbeeDmaTransfer(active_queue, descriptor);
                    }
                    core->sprite_430.visible = 1;
                }
                else
                {
                    core->throw_outcome = 9;
                }
                core->reward_icon_rise = 0;
                core->dog_action_timer = 30;
                core->dog_animation_id = ANIMATION_FARM_DOG_IDLE;
                core->dog_action_phase = 17;
            }
            break;
        case 17:
            if (core->dog_action_timer & 1)
            {
                core->reward_icon_rise++;
            }
            if (--core->dog_action_timer < 0)
            {
                core->dog_action_phase = 4;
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
    core->sprite_200.animation_update = UpdateIndexedResourceHandle(&core->sprite_200.resource);
    core->sprite_238.animation_update = UpdateIndexedResourceHandle(&core->sprite_238.resource);
    if (core->sprite_318.visible == 1)
    {
        core->sprite_318.animation_update = UpdateIndexedResourceHandle(&core->sprite_318.resource);
    }
    if (core->sprite_350.visible == 1)
    {
        core->sprite_350.animation_update = UpdateIndexedResourceHandle(&core->sprite_350.resource);
    }
    if (core->sprite_388.visible == 1)
    {
        core->sprite_388.animation_update = UpdateIndexedResourceHandle(&core->sprite_388.resource);
        if (core->sprite_388.animation_update.flags.wrapped)
        {
            core->sprite_388.visible = 0;
        }
    }
    if (core->sprite_3F8.visible == 1)
    {
        core->sprite_3F8.animation_update = UpdateIndexedResourceHandle(&core->sprite_3F8.resource);
    }
    return round_finished;
}

extern "C" i32 SelectFrisbeeThrowResult(FrisbeeCore * core)
{
    u16 cursor_band;
    i32 result = 0;
    if (!core->contest) {
        u16 affection_band;
        if (core->dog_affection != 0)
            affection_band = __divsi3(core->dog_affection - 1, 50);
        else
            affection_band = 0;

        cursor_band = affection_band;
        u8 daily_throws = core->daily_throw_count;
        u32 throw_band = 5;
        if (daily_throws <= 5)
            throw_band = daily_throws;
        i32 refusal = gFrisbeePracticeRefusalChance[(i16)cursor_band][throw_band];
        if (refusal > __modsi3(rand(), 100)) {
            core->daily_throw_count = 5;
            return 6;
        }
    }

    if (core->power_gauge_cursor_y == 143)
        return 7;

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

    cursor_band = (core->power_gauge_cursor_y - 48) / 8;
    u16 skill_band;
    if (core->dog_gauge_limit != 0)
        skill_band = __divsi3(core->dog_gauge_limit - 1, 25) + 1;
    else
        skill_band = 0;

    if (success > __modsi3(rand(), 100)) {
        switch (gFrisbeeThrowPassedRollOutcomes[(i16)cursor_band][(i16)skill_band]) {
        case 1:
            result = 1;
            break;
        case 2:
            result = 2;
            break;
        case 3: {
            i32 roll = __modsi3(rand(), 100);
            result = 2;
            if (roll < 70)
                result = 1;
            break;
        }
        }

        if (!core->contest && core->save->farmer.rucksack.GetFirstFreeItemSlot() != (u32)-1 &&
            core->throw_distance >= 300 && core->dog_gauge_limit > 100 && __modsi3(rand(), 100) < 5)
            result = 8;
    } else {
        switch (gFrisbeeThrowFailedRollOutcomes[(i16)cursor_band][(i16)skill_band]) {
        case 1:
            result = 3;
            break;
        case 2:
            result = 5;
            break;
        case 3: {
            i32 roll = __modsi3(rand(), 100);
            result = 4;
            if (roll < 70)
                result = 3;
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
        power -= 25;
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

    group = core->sprite_238.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->palette_470.GetIndex()], group.palettes.GetByteCount());

    group = core->sprite_270.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->interface_sprite_palette.GetIndex()], group.palettes.GetByteCount());
    {
        i32 tile_offset = 0;
        for (i32 group_index = 0; group_index < FRISBEE_INTERFACE_GROUP_COUNT; ++group_index) {
            ResolveIndexedResourceHandle(&core->sprite_270.resource, group_index);
            group = core->sprite_270.resource.GetGroupData();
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

    group = core->sprite_2A8.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->palette_490.GetIndex()], group.palettes.GetByteCount());
    {
        i32 tile_offset = 0;
        for (i32 animation = 0; animation < 3; ++animation) {
            group = core->direction_arrow_archive.GetGroupData(animation);
            CopyHardwareDma3(group.tiles.data,
                OBJ_VRAM_TILES[core->tiles_488.GetTileIndex() + tile_offset],
                group.tiles.GetByteCount());
            u32 const tile_count = group.tiles.GetByteCount() / TILE_SIZE_4BPP;
            // Keep the arrow tile offset in a low register across the group load.
            do {
                tile_offset += tile_count;
            } while (0);
        }
    }

    ResolveIndexedResourceHandle(&core->sprite_2E0.resource, ANIMATION_SHADOW_SMALL_ANIMAL);
    group = core->sprite_2E0.resource.GetGroupData();
    {
        IndexedResourcePaletteRange const & palettes = group.palettes;
        CopyHardwareDma3(palettes.data,
            OBJ_PLTT_BANKS[core->palette_4B0.GetIndex()], palettes.GetByteCount());

        IndexedResourceTileRange const & tiles = group.tiles;
        CopyHardwareDma3(tiles.data,
            OBJ_VRAM_TILES[core->tiles_4A8.GetTileIndex()], tiles.GetByteCount());
    }

    ResolveIndexedResourceHandle(&core->sprite_2E0.resource, ANIMATION_SHADOW_DEFAULT);
    group = core->sprite_2E0.resource.GetGroupData();
    CopyHardwareDma3(group.tiles.data,
        OBJ_VRAM_TILES[core->tiles_4A8.GetTileIndex() + 2], group.tiles.GetByteCount());

    group = core->sprite_318.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->palette_4C0.GetIndex()], group.palettes.GetByteCount());
    core->sprite_318.visible = 0;

    group = core->sprite_350.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->palette_4D8.GetIndex()], group.palettes.GetByteCount());

    if (core->contest == 1) {
        i32 const contestant_count = ARRAY_COUNT(gFrisbeeContestantPaletteResourceIds);
        for (i32 contestant = 0; contestant < contestant_count; ++contestant) {
            core->sprite_tiles[contestant].palette.Reset();
            ResolveIndexedResourceHandle(&core->sprite_3C0.resource,
                gFrisbeeContestantPaletteResourceIds[contestant]);
            group = core->sprite_3C0.resource.GetGroupData();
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
        core->palette_4E8.Reset();
        group = core->sprite_3F8.resource.GetGroupData();
        CopyHardwareDma3(group.palettes.data,
            OBJ_PLTT_BANKS[core->palette_4E8.GetIndex()], group.palettes.GetByteCount());
        CopyHardwareDma3(group.tiles.data,
            OBJ_VRAM_TILES[core->tiles_4E0.GetTileIndex()], group.tiles.GetByteCount());
        core->sprite_3F8.visible = 0;

        core->palette_4F8.Reset();
        core->sprite_430.visible = 0;
    }
}

asm_unified(
    "    .text\n"
    "    .align 2\n"
    "    .thumb\n"
    "    .global DrawFrisbeeRound\n"
    "    .type DrawFrisbeeRound, %function\n"
    "    .thumb_func\n"
    "DrawFrisbeeRound:\n"
    "    push {r4, r5, r6, r7, lr}\n"
    "    mov r7, sl\n"
    "    mov r6, sb\n"
    "    mov r5, r8\n"
    "    push {r5, r6, r7}\n"
    "    sub sp, #0x170\n"
    "    adds r7, r0, #0\n"
    "    add r1, sp, #4\n"
    "    movs r2, #0\n"
    "    movs r0, #0\n"
    "    strh r0, [r1]\n"
    "    strh r0, [r1, #2]\n"
    "    strh r0, [r1, #4]\n"
    "    strh r0, [r1, #6]\n"
    "    strh r0, [r1, #8]\n"
    "    str r0, [sp, #0x10]\n"
    "    strb r2, [r1, #0x10]\n"
    "    strb r2, [r1, #0x11]\n"
    "    str r0, [sp, #0x18]\n"
    "    strb r2, [r1, #0x18]\n"
    "    add r4, sp, #0x20\n"
    "    str r0, [sp, #0x20]\n"
    "    strh r0, [r4, #4]\n"
    "    add r3, sp, #0x28\n"
    "    str r0, [sp, #0x28]\n"
    "    strh r0, [r3, #4]\n"
    "    add r2, sp, #0x30\n"
    "    str r0, [sp, #0x30]\n"
    "    strh r0, [r2, #4]\n"
    "    add r1, sp, #0x38\n"
    "    str r0, [sp, #0x38]\n"
    "    strh r0, [r1, #4]\n"
    "    ldr r1, .LFrisbeeDrawWord0\n"
    "    adds r0, r7, r1\n"
    "    ldrb r1, [r0]\n"
    "    movs r0, #3\n"
    "    ands r0, r1\n"
    "    add r2, sp, #0x40\n"
    "    mov sb, r2\n"
    "    cmp r0, #3\n"
    "    beq .LDrawFrisbeeRound_84\n"
    "    b .LDrawFrisbeeRound_792\n"
    ".LDrawFrisbeeRound_84:\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xe0\n"
    "    mov r0, sb\n"
    "    movs r2, #0\n"
    "    bl GetGroupData__C22IndexedResourceArchiveUi\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r3, r4, r5}\n"
    "    stm r1!, {r3, r4, r5}\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r4, r5}\n"
    "    stm r1!, {r4, r5}\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r5, [sp, #0x28]\n"
    "    movs r6, #0x93\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r7, r6\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_148\n"
    "    mov r0, sp\n"
    "    ldrh r3, [r0, #0x2c]\n"
    ".LDrawFrisbeeRound_148:\n"
    "    str r4, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LFrisbeeDrawWord1\n"
    "    adds r2, r2, r1\n"
    "    mov r0, sb\n"
    "    adds r1, r5, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_208\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_188\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_188:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_414\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord0:\n"
    "    .word 0x2321\n"
    ".LFrisbeeDrawWord1:\n"
    "    .word 0x6010000\n"
    ".LDrawFrisbeeRound_208:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x64]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    subs r0, r1, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x60]\n"
    "    add r1, sp, #0x64\n"
    "    add r0, sp, #0x60\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawFrisbeeRound_234\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_234:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_264\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_268\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_268\n"
    ".LDrawFrisbeeRound_264:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_268:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r0, [sp, #0x168]\n"
    "    ldr r2, [r0]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_306\n"
    ".LDrawFrisbeeRound_282:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_298\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_298:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_282\n"
    ".LDrawFrisbeeRound_306:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x64]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawFrisbeeRound_334\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_330\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_330:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_374\n"
    ".LDrawFrisbeeRound_334:\n"
    "    mov r8, r0\n"
    "    adds r2, r5, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_372\n"
    ".LDrawFrisbeeRound_342:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_358\n"
    "    adds r0, r2, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_358:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_342\n"
    ".LDrawFrisbeeRound_372:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_374:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_392\n"
    ".LDrawFrisbeeRound_386:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_386\n"
    ".LDrawFrisbeeRound_392:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_400\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_400:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x16c]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    str r1, [r2]\n"
    "    str r5, [r2, #4]\n"
    "    str r0, [r2, #0xc]\n"
    ".LDrawFrisbeeRound_414:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r5, [sp, #0x30]\n"
    "    movs r3, #0x94\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_450\n"
    "    mov r6, sp\n"
    "    ldrh r3, [r6, #0x34]\n"
    ".LDrawFrisbeeRound_450:\n"
    "    str r4, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LFrisbeeDrawWord2\n"
    "    adds r2, r2, r0\n"
    "    add r0, sp, #0x40\n"
    "    adds r1, r5, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r1, sb\n"
    "    str r1, [sp, #0x118]\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_508\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_494\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_494:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_714\n"
    ".LFrisbeeDrawWord2:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_508:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x6c]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    subs r0, r1, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x68]\n"
    "    add r1, sp, #0x6c\n"
    "    add r0, sp, #0x68\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawFrisbeeRound_534\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_534:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_564\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_568\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_568\n"
    ".LDrawFrisbeeRound_564:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_568:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r0, [sp, #0x168]\n"
    "    ldr r2, [r0]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_606\n"
    ".LDrawFrisbeeRound_582:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_598\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_598:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_582\n"
    ".LDrawFrisbeeRound_606:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x6c]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawFrisbeeRound_634\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_630\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x118]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_630:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_674\n"
    ".LDrawFrisbeeRound_634:\n"
    "    mov r8, r0\n"
    "    adds r2, r5, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_672\n"
    ".LDrawFrisbeeRound_642:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_658\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x118]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_658:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_642\n"
    ".LDrawFrisbeeRound_672:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_674:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_692\n"
    ".LDrawFrisbeeRound_686:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_686\n"
    ".LDrawFrisbeeRound_692:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_700\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_700:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x16c]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    str r1, [r2]\n"
    "    str r5, [r2, #4]\n"
    "    str r0, [r2, #0xc]\n"
    ".LDrawFrisbeeRound_714:\n"
    "    add r0, sp, #4\n"
    "    movs r1, #0x40\n"
    "    strh r1, [r0]\n"
    "    strh r1, [r0, #2]\n"
    "    movs r3, #0x94\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    movs r4, #0x93\n"
    "    lsls r4, r4, #3\n"
    "    adds r0, r7, r4\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #6]\n"
    "    movs r0, #2\n"
    "    strh r0, [r1, #8]\n"
    "    movs r0, #1\n"
    "    strb r0, [r1, #0x18]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_784\n"
    "    mov r5, sp\n"
    "    ldrh r2, [r5, #0x24]\n"
    ".LDrawFrisbeeRound_784:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    ".LDrawFrisbeeRound_792:\n"
    "    ldr r6, .LFrisbeeDrawWord3\n"
    "    adds r0, r7, r6\n"
    "    ldr r4, [r0]\n"
    "    movs r0, #0xab\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, r7, r0\n"
    "    str r0, [sp, #0x15c]\n"
    "    movs r1, #0xb9\n"
    "    lsls r1, r1, #2\n"
    "    adds r1, r7, r1\n"
    "    str r1, [sp, #0x160]\n"
    "    movs r2, #0x8f\n"
    "    lsls r2, r2, #2\n"
    "    adds r2, r7, r2\n"
    "    str r2, [sp, #0x158]\n"
    "    cmp r4, #0\n"
    "    bne .LDrawFrisbeeRound_830\n"
    "    bl .LFrisbeeRoundBranch2992\n"
    ".LDrawFrisbeeRound_830:\n"
    "    cmp r4, #2\n"
    "    bne .LDrawFrisbeeRound_836\n"
    "    b .LDrawFrisbeeRound_1544\n"
    ".LDrawFrisbeeRound_836:\n"
    "    cmp r4, #2\n"
    "    bgt .LDrawFrisbeeRound_852\n"
    "    cmp r4, #1\n"
    "    beq .LDrawFrisbeeRound_862\n"
    "    bl .LFrisbeeRoundBranch2914\n"
    ".LFrisbeeDrawWord3:\n"
    "    .word 0x225c\n"
    ".LDrawFrisbeeRound_852:\n"
    "    cmp r4, #3\n"
    "    bne .LDrawFrisbeeRound_858\n"
    "    b .LDrawFrisbeeRound_2232\n"
    ".LDrawFrisbeeRound_858:\n"
    "    bl .LFrisbeeRoundBranch2914\n"
    ".LDrawFrisbeeRound_862:\n"
    "    adds r1, r7, #0\n"
    "    adds r1, #0xb0\n"
    "    mov r0, sb\n"
    "    movs r2, #0\n"
    "    bl GetGroupData__C22IndexedResourceArchiveUi\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r3, r5, r6}\n"
    "    stm r1!, {r3, r5, r6}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r6}\n"
    "    stm r1!, {r2, r6}\n"
    "    ldr r3, .LFrisbeeDrawWord4\n"
    "    adds r0, r7, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawFrisbeeRound_902\n"
    "    b .LFrisbeeRoundBranch2914\n"
    ".LDrawFrisbeeRound_902:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r6, [sp, #0x28]\n"
    "    mov r8, r6\n"
    "    movs r1, #0x93\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_940\n"
    "    mov r6, sp\n"
    "    ldrh r3, [r6, #0x2c]\n"
    ".LDrawFrisbeeRound_940:\n"
    "    str r5, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LFrisbeeDrawWord5\n"
    "    adds r2, r2, r0\n"
    "    mov r0, sb\n"
    "    mov r1, r8\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_1000\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_980\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_980:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_1228\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord4:\n"
    "    .word 0x2260\n"
    ".LFrisbeeDrawWord5:\n"
    "    .word 0x6010000\n"
    ".LDrawFrisbeeRound_1000:\n"
    "    mov r8, r1\n"
    "    str r4, [sp, #0x74]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    subs r0, r1, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x70]\n"
    "    add r1, sp, #0x74\n"
    "    add r0, sp, #0x70\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawFrisbeeRound_1024\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_1024:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_1054\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_1058\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_1058\n"
    ".LDrawFrisbeeRound_1054:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_1058:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r0, [sp, #0x168]\n"
    "    ldr r2, [r0]\n"
    "    adds r3, r5, #0\n"
    "    movs r1, #0xab\n"
    "    lsls r1, r1, #2\n"
    "    adds r1, r7, r1\n"
    "    str r1, [sp, #0x15c]\n"
    "    movs r4, #0xb9\n"
    "    lsls r4, r4, #2\n"
    "    adds r4, r7, r4\n"
    "    str r4, [sp, #0x160]\n"
    "    movs r5, #0x8f\n"
    "    lsls r5, r5, #2\n"
    "    adds r5, r7, r5\n"
    "    str r5, [sp, #0x158]\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_1120\n"
    ".LDrawFrisbeeRound_1096:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_1112\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1112:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_1096\n"
    ".LDrawFrisbeeRound_1120:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x74]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawFrisbeeRound_1148\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_1144\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1144:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_1188\n"
    ".LDrawFrisbeeRound_1148:\n"
    "    mov r8, r0\n"
    "    adds r2, r5, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_1186\n"
    ".LDrawFrisbeeRound_1156:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_1172\n"
    "    adds r0, r2, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1172:\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    add r8, r0\n"
    "    adds r2, #0x10\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    bne .LDrawFrisbeeRound_1156\n"
    ".LDrawFrisbeeRound_1186:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_1188:\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3, #4]\n"
    "    ldr r0, [r3]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_1206\n"
    ".LDrawFrisbeeRound_1200:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_1200\n"
    ".LDrawFrisbeeRound_1206:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_1214\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_1214:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r4, [sp, #0x16c]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    str r4, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawFrisbeeRound_1228:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r5, [sp, #0x30]\n"
    "    movs r1, #0x94\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_1264\n"
    "    mov r6, sp\n"
    "    ldrh r3, [r6, #0x34]\n"
    ".LDrawFrisbeeRound_1264:\n"
    "    str r4, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LFrisbeeDrawWord6\n"
    "    adds r2, r2, r0\n"
    "    add r0, sp, #0x40\n"
    "    adds r1, r5, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r1, sb\n"
    "    str r1, [sp, #0x11c]\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_1324\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_1308\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1308:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_1530\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord6:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_1324:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    str r0, [sp, #0x7c]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    subs r0, r1, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x78]\n"
    "    add r1, sp, #0x7c\n"
    "    add r0, sp, #0x78\n"
    "    cmp r4, #1\n"
    "    bhs .LDrawFrisbeeRound_1350\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_1350:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_1380\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_1384\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_1384\n"
    ".LDrawFrisbeeRound_1380:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_1384:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r0, [sp, #0x168]\n"
    "    ldr r2, [r0]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_1422\n"
    ".LDrawFrisbeeRound_1398:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_1414\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1414:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_1398\n"
    ".LDrawFrisbeeRound_1422:\n"
    "    adds r5, r3, #0\n"
    "    ldr r0, [sp, #0x7c]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawFrisbeeRound_1450\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_1446\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x11c]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1446:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_1490\n"
    ".LDrawFrisbeeRound_1450:\n"
    "    mov r8, r0\n"
    "    adds r2, r5, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_1488\n"
    ".LDrawFrisbeeRound_1458:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_1474\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x11c]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1474:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_1458\n"
    ".LDrawFrisbeeRound_1488:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_1490:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_1508\n"
    ".LDrawFrisbeeRound_1502:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_1502\n"
    ".LDrawFrisbeeRound_1508:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_1516\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_1516:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x16c]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    str r1, [r2]\n"
    "    str r5, [r2, #4]\n"
    "    str r0, [r2, #0xc]\n"
    ".LDrawFrisbeeRound_1530:\n"
    "    ldr r3, .LFrisbeeDrawWord7\n"
    "    adds r1, r7, r3\n"
    "    movs r0, #1\n"
    "    b .LDrawFrisbeeRound_2912\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord7:\n"
    "    .word 0x2260\n"
    ".LDrawFrisbeeRound_1544:\n"
    "    movs r4, #0x88\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r7, r4\n"
    "    mov r0, sb\n"
    "    movs r2, #0\n"
    "    bl GetGroupData__C22IndexedResourceArchiveUi\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r4, r5}\n"
    "    stm r1!, {r3, r4, r5}\n"
    "    ldm r0!, {r2, r6}\n"
    "    stm r1!, {r2, r6}\n"
    "    ldr r3, .LFrisbeeDrawWord8\n"
    "    adds r0, r7, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #2\n"
    "    bne .LDrawFrisbeeRound_1586\n"
    "    b .LFrisbeeRoundBranch2914\n"
    ".LDrawFrisbeeRound_1586:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r5, [sp, #0x28]\n"
    "    movs r6, #0x93\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r7, r6\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_1622\n"
    "    mov r0, sp\n"
    "    ldrh r3, [r0, #0x2c]\n"
    ".LDrawFrisbeeRound_1622:\n"
    "    str r4, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LFrisbeeDrawWord9\n"
    "    adds r2, r2, r1\n"
    "    mov r0, sb\n"
    "    adds r1, r5, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_1680\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_1662\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1662:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_1914\n"
    ".LFrisbeeDrawWord8:\n"
    "    .word 0x2260\n"
    ".LFrisbeeDrawWord9:\n"
    "    .word 0x6010000\n"
    ".LDrawFrisbeeRound_1680:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x84\n"
    "    str r0, [r1]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    str r4, [sp, #0x80]\n"
    "    ldr r0, [r1]\n"
    "    add r2, sp, #0x80\n"
    "    cmp r4, r0\n"
    "    bhs .LDrawFrisbeeRound_1710\n"
    "    adds r2, r1, #0\n"
    ".LDrawFrisbeeRound_1710:\n"
    "    ldr r0, [r2]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_1740\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_1744\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_1744\n"
    ".LDrawFrisbeeRound_1740:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_1744:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3]\n"
    "    adds r3, r5, #0\n"
    "    movs r4, #0xab\n"
    "    lsls r4, r4, #2\n"
    "    adds r4, r7, r4\n"
    "    str r4, [sp, #0x15c]\n"
    "    movs r5, #0xb9\n"
    "    lsls r5, r5, #2\n"
    "    adds r5, r7, r5\n"
    "    str r5, [sp, #0x160]\n"
    "    movs r6, #0x8f\n"
    "    lsls r6, r6, #2\n"
    "    adds r6, r7, r6\n"
    "    str r6, [sp, #0x158]\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_1806\n"
    ".LDrawFrisbeeRound_1782:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_1798\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1798:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_1782\n"
    ".LDrawFrisbeeRound_1806:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0x84]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_1834\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_1830\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1830:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_1874\n"
    ".LDrawFrisbeeRound_1834:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_1872\n"
    ".LDrawFrisbeeRound_1842:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_1858\n"
    "    adds r0, r2, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1858:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_1842\n"
    ".LDrawFrisbeeRound_1872:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_1874:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_1892\n"
    ".LDrawFrisbeeRound_1886:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_1886\n"
    ".LDrawFrisbeeRound_1892:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_1900\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_1900:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x16c]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    str r1, [r2]\n"
    "    str r5, [r2, #4]\n"
    "    str r0, [r2, #0xc]\n"
    ".LDrawFrisbeeRound_1914:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r5, [sp, #0x30]\n"
    "    movs r3, #0x94\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_1950\n"
    "    mov r6, sp\n"
    "    ldrh r3, [r6, #0x34]\n"
    ".LDrawFrisbeeRound_1950:\n"
    "    str r4, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LFrisbeeDrawWord10\n"
    "    adds r2, r2, r0\n"
    "    add r0, sp, #0x40\n"
    "    adds r1, r5, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r1, sb\n"
    "    str r1, [sp, #0x120]\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_2008\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_1994\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_1994:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_2218\n"
    ".LFrisbeeDrawWord10:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_2008:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x8c\n"
    "    str r0, [r1]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x88\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_2038\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_2038:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_2068\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_2072\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_2072\n"
    ".LDrawFrisbeeRound_2068:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_2072:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_2110\n"
    ".LDrawFrisbeeRound_2086:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_2102\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_2102:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_2086\n"
    ".LDrawFrisbeeRound_2110:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0x8c]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_2138\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_2134\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x120]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_2134:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_2178\n"
    ".LDrawFrisbeeRound_2138:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_2176\n"
    ".LDrawFrisbeeRound_2146:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_2162\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x120]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_2162:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_2146\n"
    ".LDrawFrisbeeRound_2176:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_2178:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_2196\n"
    ".LDrawFrisbeeRound_2190:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_2190\n"
    ".LDrawFrisbeeRound_2196:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_2204\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_2204:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x16c]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    str r1, [r2]\n"
    "    str r5, [r2, #4]\n"
    "    str r0, [r2, #0xc]\n"
    ".LDrawFrisbeeRound_2218:\n"
    "    ldr r3, .LFrisbeeDrawWord11\n"
    "    adds r1, r7, r3\n"
    "    movs r0, #2\n"
    "    b .LDrawFrisbeeRound_2912\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord11:\n"
    "    .word 0x2260\n"
    ".LDrawFrisbeeRound_2232:\n"
    "    movs r4, #0xb8\n"
    "    lsls r4, r4, #1\n"
    "    adds r1, r7, r4\n"
    "    mov r0, sb\n"
    "    movs r2, #0\n"
    "    bl GetGroupData__C22IndexedResourceArchiveUi\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r4, r5}\n"
    "    stm r1!, {r3, r4, r5}\n"
    "    ldm r0!, {r2, r6}\n"
    "    stm r1!, {r2, r6}\n"
    "    ldr r3, .LFrisbeeDrawWord12\n"
    "    adds r0, r7, r3\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #3\n"
    "    bne .LDrawFrisbeeRound_2274\n"
    "    b .LFrisbeeRoundBranch2914\n"
    ".LDrawFrisbeeRound_2274:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r5, [sp, #0x28]\n"
    "    movs r6, #0x93\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r7, r6\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_2310\n"
    "    mov r0, sp\n"
    "    ldrh r3, [r0, #0x2c]\n"
    ".LDrawFrisbeeRound_2310:\n"
    "    str r4, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LFrisbeeDrawWord13\n"
    "    adds r2, r2, r1\n"
    "    mov r0, sb\n"
    "    adds r1, r5, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_2368\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_2350\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_2350:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_2602\n"
    ".LFrisbeeDrawWord12:\n"
    "    .word 0x2260\n"
    ".LFrisbeeDrawWord13:\n"
    "    .word 0x6010000\n"
    ".LDrawFrisbeeRound_2368:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x94\n"
    "    str r0, [r1]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x90\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_2398\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_2398:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_2428\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_2432\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_2432\n"
    ".LDrawFrisbeeRound_2428:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_2432:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3]\n"
    "    adds r3, r5, #0\n"
    "    movs r4, #0xab\n"
    "    lsls r4, r4, #2\n"
    "    adds r4, r7, r4\n"
    "    str r4, [sp, #0x15c]\n"
    "    movs r5, #0xb9\n"
    "    lsls r5, r5, #2\n"
    "    adds r5, r7, r5\n"
    "    str r5, [sp, #0x160]\n"
    "    movs r6, #0x8f\n"
    "    lsls r6, r6, #2\n"
    "    adds r6, r7, r6\n"
    "    str r6, [sp, #0x158]\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_2494\n"
    ".LDrawFrisbeeRound_2470:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_2486\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_2486:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_2470\n"
    ".LDrawFrisbeeRound_2494:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0x94]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_2522\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_2518\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_2518:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_2562\n"
    ".LDrawFrisbeeRound_2522:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_2560\n"
    ".LDrawFrisbeeRound_2530:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_2546\n"
    "    adds r0, r2, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_2546:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_2530\n"
    ".LDrawFrisbeeRound_2560:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_2562:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_2580\n"
    ".LDrawFrisbeeRound_2574:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_2574\n"
    ".LDrawFrisbeeRound_2580:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_2588\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_2588:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x16c]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    str r1, [r2]\n"
    "    str r5, [r2, #4]\n"
    "    str r0, [r2, #0xc]\n"
    ".LDrawFrisbeeRound_2602:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    ldr r5, [sp, #0x30]\n"
    "    movs r3, #0x94\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_2638\n"
    "    mov r6, sp\n"
    "    ldrh r3, [r6, #0x34]\n"
    ".LDrawFrisbeeRound_2638:\n"
    "    str r4, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r0, .LFrisbeeDrawWord14\n"
    "    adds r2, r2, r0\n"
    "    add r0, sp, #0x40\n"
    "    adds r1, r5, #0\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r1, sb\n"
    "    str r1, [sp, #0x124]\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_2696\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_2682\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_2682:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_2906\n"
    ".LFrisbeeDrawWord14:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_2696:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0x9c\n"
    "    str r0, [r1]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x98\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_2726\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_2726:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_2756\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_2760\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_2760\n"
    ".LDrawFrisbeeRound_2756:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_2760:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_2798\n"
    ".LDrawFrisbeeRound_2774:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_2790\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_2790:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_2774\n"
    ".LDrawFrisbeeRound_2798:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0x9c]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_2826\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_2822\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x124]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_2822:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_2866\n"
    ".LDrawFrisbeeRound_2826:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_2864\n"
    ".LDrawFrisbeeRound_2834:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_2850\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x124]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_2850:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_2834\n"
    ".LDrawFrisbeeRound_2864:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_2866:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_2884\n"
    ".LDrawFrisbeeRound_2878:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_2878\n"
    ".LDrawFrisbeeRound_2884:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_2892\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_2892:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x16c]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    str r1, [r2]\n"
    "    str r5, [r2, #4]\n"
    "    str r0, [r2, #0xc]\n"
    ".LDrawFrisbeeRound_2906:\n"
    "    ldr r3, .LFrisbeeDrawWord15\n"
    "    adds r1, r7, r3\n"
    "    movs r0, #3\n"
    ".LDrawFrisbeeRound_2912:\n"
    "    str r0, [r1]\n"
    ".LFrisbeeRoundBranch2914:\n"
    "    add r0, sp, #4\n"
    "    movs r1, #0x40\n"
    "    strh r1, [r0]\n"
    "    strh r1, [r0, #2]\n"
    "    movs r4, #0x94\n"
    "    lsls r4, r4, #3\n"
    "    adds r0, r7, r4\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    movs r5, #0x93\n"
    "    lsls r5, r5, #3\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #6]\n"
    "    movs r0, #2\n"
    "    strh r0, [r1, #8]\n"
    "    movs r0, #1\n"
    "    strb r0, [r1, #0x18]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_2984\n"
    "    mov r6, sp\n"
    "    ldrh r2, [r6, #0x24]\n"
    ".LDrawFrisbeeRound_2984:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    ".LFrisbeeRoundBranch2992:\n"
    "    adds r0, r7, #0\n"
    "    bl DrawFrisbeeDistanceInterface\n"
    "    movs r0, #0xb6\n"
    "    lsls r0, r0, #2\n"
    "    adds r4, r7, r0\n"
    "    movs r1, #0xaa\n"
    "    lsls r1, r1, #2\n"
    "    adds r5, r7, r1\n"
    "    adds r0, r5, #0\n"
    "    bl UpdateIndexedResourceHandle\n"
    "    str r0, [r4]\n"
    "    ldr r1, [r5]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, [sp, #0x15c]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sb\n"
    "    mov r1, sb\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r2, r4, r6}\n"
    "    stm r1!, {r2, r4, r6}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    add r1, sp, #4\n"
    "    movs r6, #0xaf\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r7, r6\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r1, sp, #4\n"
    "    movs r0, #0x18\n"
    "    strh r0, [r1]\n"
    "    ldr r4, .LFrisbeeDrawWord16\n"
    "    adds r0, r7, r4\n"
    "    ldrh r0, [r0]\n"
    "    strh r0, [r1, #2]\n"
    "    movs r0, #2\n"
    "    strh r0, [r1, #8]\n"
    "    movs r6, #0x92\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r7, r6\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    movs r1, #0x91\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    ldrh r2, [r5, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r3, [sp, #0x15c]\n"
    "    ldr r1, [r3]\n"
    "    adds r1, r1, r2\n"
    "    ldrh r1, [r1]\n"
    "    add r2, sp, #4\n"
    "    lsls r1, r1, #1\n"
    "    adds r0, r0, r1\n"
    "    strh r0, [r2, #6]\n"
    "    adds r1, r2, #0\n"
    "    movs r0, #1\n"
    "    strb r0, [r1, #0x18]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_3182\n"
    "    mov r4, sp\n"
    "    ldrh r2, [r4, #0x24]\n"
    ".LDrawFrisbeeRound_3182:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    "    ldr r5, .LFrisbeeDrawWord17\n"
    "    adds r0, r7, r5\n"
    "    ldrb r0, [r0]\n"
    "    cmp r0, #1\n"
    "    beq .LDrawFrisbeeRound_3202\n"
    "    b .LDrawFrisbeeRound_3606\n"
    ".LDrawFrisbeeRound_3202:\n"
    "    movs r6, #0xf1\n"
    "    lsls r6, r6, #2\n"
    "    adds r6, r7, r6\n"
    "    str r6, [sp, #0x164]\n"
    "    movs r0, #0xf0\n"
    "    lsls r0, r0, #2\n"
    "    adds r0, r7, r0\n"
    "    str r0, [sp, #0x12c]\n"
    "    mov r8, sb\n"
    "    add r5, sp, #4\n"
    "    ldr r1, .LFrisbeeDrawWord18\n"
    "    adds r6, r7, r1\n"
    "    ldr r2, .LFrisbeeDrawWord19\n"
    "    adds r2, r7, r2\n"
    "    str r2, [sp, #0x130]\n"
    "    movs r3, #0xf\n"
    "    str r3, [sp, #0x128]\n"
    ".LDrawFrisbeeRound_3236:\n"
    "    ldr r1, .LFrisbeeDrawWord20\n"
    "    ldrh r0, [r6, #2]\n"
    "    lsls r0, r0, #1\n"
    "    adds r0, r0, r1\n"
    "    ldrh r1, [r0]\n"
    "    ldr r0, [sp, #0x12c]\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r4, [sp, #0x12c]\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, [sp, #0x164]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, r8\n"
    "    mov r1, r8\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, r8\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    add r1, sp, #4\n"
    "    movs r4, #0xf5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r7, r4\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    ldrh r0, [r6]\n"
    "    ldr r2, [sp, #0x130]\n"
    "    ldrh r1, [r2]\n"
    "    subs r0, r0, r1\n"
    "    strh r0, [r5]\n"
    "    adds r0, #0x18\n"
    "    lsls r0, r0, #0x10\n"
    "    movs r1, #0x88\n"
    "    lsls r1, r1, #0x11\n"
    "    cmp r0, r1\n"
    "    bhi .LDrawFrisbeeRound_3592\n"
    "    movs r3, #0x90\n"
    "    strh r3, [r5, #2]\n"
    "    movs r4, #2\n"
    "    strh r4, [r5, #8]\n"
    "    ldrh r0, [r6, #2]\n"
    "    lsls r0, r0, #4\n"
    "    adds r0, r0, r7\n"
    "    movs r1, #0xa0\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r0, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    strh r0, [r5, #6]\n"
    "    ldrh r0, [r6, #2]\n"
    "    lsls r0, r0, #4\n"
    "    adds r0, r0, r7\n"
    "    movs r2, #0xa1\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r0, r2\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    strh r0, [r5, #4]\n"
    "    movs r3, #1\n"
    "    mov sl, r3\n"
    "    mov r4, sl\n"
    "    strb r4, [r5, #0x18]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_3424\n"
    "    mov r0, sp\n"
    "    ldrh r2, [r0, #0x24]\n"
    ".LDrawFrisbeeRound_3424:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    "    movs r1, #0xb8\n"
    "    lsls r1, r1, #2\n"
    "    adds r4, r7, r1\n"
    "    adds r0, r4, #0\n"
    "    ldr r1, .LFrisbeeDrawWord21\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, [sp, #0x160]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    mov r0, r8\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, r8\n"
    "    mov r1, r8\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, r8\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    add r1, sp, #4\n"
    "    movs r4, #0xbd\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r7, r4\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    ldrh r0, [r6]\n"
    "    ldr r2, [sp, #0x130]\n"
    "    ldrh r1, [r2]\n"
    "    subs r0, r0, r1\n"
    "    strh r0, [r5]\n"
    "    movs r3, #0x90\n"
    "    strh r3, [r5, #2]\n"
    "    movs r4, #2\n"
    "    strh r4, [r5, #8]\n"
    "    movs r1, #0x95\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    adds r0, #2\n"
    "    strh r0, [r5, #6]\n"
    "    movs r2, #0x96\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    strh r0, [r5, #4]\n"
    "    mov r3, sl\n"
    "    strb r3, [r5, #0x18]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    ldr r1, [sp, #0x20]\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_3586\n"
    "    mov r4, sp\n"
    "    ldrh r2, [r4, #0x24]\n"
    ".LDrawFrisbeeRound_3586:\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    ".LDrawFrisbeeRound_3592:\n"
    "    adds r6, #4\n"
    "    ldr r0, [sp, #0x128]\n"
    "    subs r0, #1\n"
    "    str r0, [sp, #0x128]\n"
    "    cmp r0, #0\n"
    "    blt .LDrawFrisbeeRound_3606\n"
    "    b .LDrawFrisbeeRound_3236\n"
    ".LDrawFrisbeeRound_3606:\n"
    "    ldr r1, .LFrisbeeDrawWord19\n"
    "    adds r4, r7, r1\n"
    "    ldrh r0, [r4]\n"
    "    cmp r0, #0xff\n"
    "    bls .LDrawFrisbeeRound_3620\n"
    "    bl .LFrisbeeRoundBranch6436\n"
    ".LDrawFrisbeeRound_3620:\n"
    "    movs r2, #0x80\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    movs r5, #0x81\n"
    "    lsls r5, r5, #2\n"
    "    adds r0, r7, r5\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sb\n"
    "    mov r1, sb\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r5}\n"
    "    stm r1!, {r3, r5}\n"
    "    add r1, sp, #4\n"
    "    movs r6, #0x85\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r7, r6\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r2, sp, #4\n"
    "    ldrh r1, [r4]\n"
    "    movs r0, #0x40\n"
    "    subs r0, r0, r1\n"
    "    strh r0, [r2]\n"
    "    adds r1, r2, #0\n"
    "    movs r0, #0x50\n"
    "    strh r0, [r1, #2]\n"
    "    movs r0, #2\n"
    "    strh r0, [r1, #8]\n"
    "    movs r5, #0xa8\n"
    "    lsls r5, r5, #3\n"
    "    adds r4, r7, r5\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #6]\n"
    "    movs r6, #0xa9\n"
    "    lsls r6, r6, #3\n"
    "    adds r0, r7, r6\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r1, #0\n"
    "    movs r1, #1\n"
    "    mov sl, r1\n"
    "    mov r2, sl\n"
    "    strb r2, [r0, #0x18]\n"
    "    movs r3, #0x8c\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r7, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    blt .LDrawFrisbeeRound_3782\n"
    "    bl .LFrisbeeRoundBranch6406\n"
    ".LDrawFrisbeeRound_3782:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r6, [sp, #0x28]\n"
    "    mov r8, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_3816\n"
    "    mov r0, sp\n"
    "    ldrh r3, [r0, #0x2c]\n"
    ".LDrawFrisbeeRound_3816:\n"
    "    str r5, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LFrisbeeDrawWord22\n"
    "    adds r2, r2, r1\n"
    "    mov r0, sb\n"
    "    mov r1, r8\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_3900\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_3856\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_3856:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_4110\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord15:\n"
    "    .word 0x2260\n"
    ".LFrisbeeDrawWord16:\n"
    "    .word 0x22d8\n"
    ".LFrisbeeDrawWord17:\n"
    "    .word 0x2324\n"
    ".LFrisbeeDrawWord18:\n"
    "    .word 0x22e0\n"
    ".LFrisbeeDrawWord19:\n"
    "    .word 0x2330\n"
    ".LFrisbeeDrawWord20:\n"
    "    .word gFrisbeeContestantPaletteResourceIds\n"
    ".LFrisbeeDrawWord21:\n"
    "    .word 0x963\n"
    ".LFrisbeeDrawWord22:\n"
    "    .word 0x6010000\n"
    ".LDrawFrisbeeRound_3900:\n"
    "    mov r8, r1\n"
    "    add r1, sp, #0xa4\n"
    "    mov r6, sl\n"
    "    str r6, [r1]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    ldr r0, [r2]\n"
    "    mov r3, r8\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xa0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_3930\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_3930:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_3960\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_3964\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_3964\n"
    ".LDrawFrisbeeRound_3960:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_3964:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x168]\n"
    "    ldr r2, [r4]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_4002\n"
    ".LDrawFrisbeeRound_3978:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_3994\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_3994:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_3978\n"
    ".LDrawFrisbeeRound_4002:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xa4]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_4030\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_4026\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_4026:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_4070\n"
    ".LDrawFrisbeeRound_4030:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_4068\n"
    ".LDrawFrisbeeRound_4038:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_4054\n"
    "    adds r0, r2, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_4054:\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    add r8, r0\n"
    "    adds r2, #0x10\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    bne .LDrawFrisbeeRound_4038\n"
    ".LDrawFrisbeeRound_4068:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_4070:\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3, #4]\n"
    "    ldr r0, [r3]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_4088\n"
    ".LDrawFrisbeeRound_4082:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_4082\n"
    ".LDrawFrisbeeRound_4088:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_4096\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_4096:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r4, [sp, #0x16c]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    str r4, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawFrisbeeRound_4110:\n"
    "    ldr r0, [r7, #8]\n"
    "    ldr r1, .LFrisbeeDrawWord23\n"
    "    adds r0, r0, r1\n"
    "    bl GetFarmerOutfitColor\n"
    "    cmp r0, #5\n"
    "    bls .LDrawFrisbeeRound_4126\n"
    "    b .LDrawFrisbeeRound_5776\n"
    ".LDrawFrisbeeRound_4126:\n"
    "    lsls r0, r0, #2\n"
    "    ldr r1, .LFrisbeeDrawWord24\n"
    "    adds r0, r0, r1\n"
    "    ldr r0, [r0]\n"
    "    mov pc, r0\n"
    ".LFrisbeeDrawWord23:\n"
    "    .word 0x1be8\n"
    ".LFrisbeeDrawWord24:\n"
    "    .word .LFrisbeeOutfitTable\n"
    ".LFrisbeeOutfitTable:\n"
    "    .word .LFrisbeeOutfit0\n"
    ".LFrisbeeDrawWord26:\n"
    "    .word .LFrisbeeOutfit1\n"
    ".LFrisbeeDrawWord27:\n"
    "    .word .LFrisbeeOutfit2\n"
    ".LFrisbeeDrawWord28:\n"
    "    .word .LFrisbeeOutfit3\n"
    ".LFrisbeeDrawWord29:\n"
    "    .word .LFrisbeeOutfit4\n"
    ".LFrisbeeDrawWord30:\n"
    "    .word .LFrisbeeOutfit5\n"
    ".LFrisbeeOutfit0:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    movs r2, #0xa9\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_4202\n"
    "    mov r5, sp\n"
    "    ldrh r3, [r5, #0x34]\n"
    ".LDrawFrisbeeRound_4202:\n"
    "    lsrs r3, r3, #1\n"
    "    str r4, [sp, #0x168]\n"
    "    ldr r1, .LFrisbeeDrawWord31\n"
    "    lsls r2, r2, #5\n"
    "    ldr r6, .LFrisbeeDrawWord32\n"
    "    adds r2, r2, r6\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r0, sb\n"
    "    str r0, [sp, #0x134]\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_4234\n"
    "    b .LDrawFrisbeeRound_5840\n"
    ".LDrawFrisbeeRound_4234:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xac\n"
    "    str r0, [r1]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xa8\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_4264\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_4264:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_4304\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_4308\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_4308\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord31:\n"
    "    .word gPlayerOutfitBluePalette\n"
    ".LFrisbeeDrawWord32:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_4304:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_4308:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_4346\n"
    ".LDrawFrisbeeRound_4322:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_4338\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_4338:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_4322\n"
    ".LDrawFrisbeeRound_4346:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xac]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_4374\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_4370\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x134]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_4370:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_4414\n"
    ".LDrawFrisbeeRound_4374:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_4412\n"
    ".LDrawFrisbeeRound_4382:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_4398\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x134]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_4398:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_4382\n"
    ".LDrawFrisbeeRound_4412:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_4414:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawFrisbeeRound_4428\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LDrawFrisbeeRound_4428:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_4428\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LFrisbeeOutfit1:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    movs r3, #0xa9\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_4470\n"
    "    mov r5, sp\n"
    "    ldrh r3, [r5, #0x34]\n"
    ".LDrawFrisbeeRound_4470:\n"
    "    lsrs r3, r3, #1\n"
    "    str r4, [sp, #0x168]\n"
    "    ldr r1, .LFrisbeeDrawWord33\n"
    "    lsls r2, r2, #5\n"
    "    ldr r6, .LFrisbeeDrawWord34\n"
    "    adds r2, r2, r6\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r0, sb\n"
    "    str r0, [sp, #0x138]\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_4502\n"
    "    b .LDrawFrisbeeRound_5840\n"
    ".LDrawFrisbeeRound_4502:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xb4\n"
    "    str r0, [r1]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xb0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_4532\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_4532:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_4572\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_4576\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_4576\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord33:\n"
    "    .word gPlayerOutfitPinkPalette\n"
    ".LFrisbeeDrawWord34:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_4572:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_4576:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_4614\n"
    ".LDrawFrisbeeRound_4590:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_4606\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_4606:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_4590\n"
    ".LDrawFrisbeeRound_4614:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xb4]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_4642\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_4638\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x138]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_4638:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_4682\n"
    ".LDrawFrisbeeRound_4642:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_4680\n"
    ".LDrawFrisbeeRound_4650:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_4666\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x138]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_4666:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_4650\n"
    ".LDrawFrisbeeRound_4680:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_4682:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawFrisbeeRound_4696\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LDrawFrisbeeRound_4696:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_4696\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LFrisbeeOutfit2:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    movs r3, #0xa9\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_4738\n"
    "    mov r5, sp\n"
    "    ldrh r3, [r5, #0x34]\n"
    ".LDrawFrisbeeRound_4738:\n"
    "    lsrs r3, r3, #1\n"
    "    str r4, [sp, #0x168]\n"
    "    ldr r1, .LFrisbeeDrawWord35\n"
    "    lsls r2, r2, #5\n"
    "    ldr r6, .LFrisbeeDrawWord36\n"
    "    adds r2, r2, r6\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r0, sb\n"
    "    str r0, [sp, #0x13c]\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_4770\n"
    "    b .LDrawFrisbeeRound_5840\n"
    ".LDrawFrisbeeRound_4770:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xbc\n"
    "    str r0, [r1]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xb8\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_4800\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_4800:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_4840\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_4844\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_4844\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord35:\n"
    "    .word gPlayerOutfitGreenPalette\n"
    ".LFrisbeeDrawWord36:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_4840:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_4844:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_4882\n"
    ".LDrawFrisbeeRound_4858:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_4874\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_4874:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_4858\n"
    ".LDrawFrisbeeRound_4882:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xbc]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_4910\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_4906\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x13c]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_4906:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_4950\n"
    ".LDrawFrisbeeRound_4910:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_4948\n"
    ".LDrawFrisbeeRound_4918:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_4934\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x13c]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_4934:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_4918\n"
    ".LDrawFrisbeeRound_4948:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_4950:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawFrisbeeRound_4964\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LDrawFrisbeeRound_4964:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_4964\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LFrisbeeOutfit3:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    movs r3, #0xa9\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_5006\n"
    "    mov r5, sp\n"
    "    ldrh r3, [r5, #0x34]\n"
    ".LDrawFrisbeeRound_5006:\n"
    "    lsrs r3, r3, #1\n"
    "    str r4, [sp, #0x168]\n"
    "    ldr r1, .LFrisbeeDrawWord37\n"
    "    lsls r2, r2, #5\n"
    "    ldr r6, .LFrisbeeDrawWord38\n"
    "    adds r2, r2, r6\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r0, sb\n"
    "    str r0, [sp, #0x140]\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_5038\n"
    "    b .LDrawFrisbeeRound_5840\n"
    ".LDrawFrisbeeRound_5038:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xc4\n"
    "    str r0, [r1]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xc0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_5068\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_5068:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_5108\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_5112\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_5112\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord37:\n"
    "    .word gPlayerOutfitOrangePalette\n"
    ".LFrisbeeDrawWord38:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_5108:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_5112:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_5150\n"
    ".LDrawFrisbeeRound_5126:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_5142\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_5142:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_5126\n"
    ".LDrawFrisbeeRound_5150:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xc4]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_5178\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_5174\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x140]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_5174:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_5218\n"
    ".LDrawFrisbeeRound_5178:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_5216\n"
    ".LDrawFrisbeeRound_5186:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_5202\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x140]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_5202:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_5186\n"
    ".LDrawFrisbeeRound_5216:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_5218:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawFrisbeeRound_5232\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LDrawFrisbeeRound_5232:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_5232\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LFrisbeeOutfit4:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    movs r3, #0xa9\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_5274\n"
    "    mov r5, sp\n"
    "    ldrh r3, [r5, #0x34]\n"
    ".LDrawFrisbeeRound_5274:\n"
    "    lsrs r3, r3, #1\n"
    "    str r4, [sp, #0x168]\n"
    "    ldr r1, .LFrisbeeDrawWord39\n"
    "    lsls r2, r2, #5\n"
    "    ldr r6, .LFrisbeeDrawWord40\n"
    "    adds r2, r2, r6\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r0, sb\n"
    "    str r0, [sp, #0x144]\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_5306\n"
    "    b .LDrawFrisbeeRound_5840\n"
    ".LDrawFrisbeeRound_5306:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xcc\n"
    "    str r0, [r1]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xc8\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_5336\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_5336:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_5376\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_5380\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_5380\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord39:\n"
    "    .word gPlayerOutfitWhitePalette\n"
    ".LFrisbeeDrawWord40:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_5376:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_5380:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_5418\n"
    ".LDrawFrisbeeRound_5394:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_5410\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_5410:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_5394\n"
    ".LDrawFrisbeeRound_5418:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xcc]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_5446\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_5442\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x144]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_5442:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_5486\n"
    ".LDrawFrisbeeRound_5446:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_5484\n"
    ".LDrawFrisbeeRound_5454:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_5470\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x144]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_5470:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_5454\n"
    ".LDrawFrisbeeRound_5484:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_5486:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawFrisbeeRound_5500\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LDrawFrisbeeRound_5500:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_5500\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LFrisbeeOutfit5:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    movs r3, #0xa9\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_5542\n"
    "    mov r5, sp\n"
    "    ldrh r3, [r5, #0x34]\n"
    ".LDrawFrisbeeRound_5542:\n"
    "    lsrs r3, r3, #1\n"
    "    str r4, [sp, #0x168]\n"
    "    ldr r1, .LFrisbeeDrawWord41\n"
    "    lsls r2, r2, #5\n"
    "    ldr r6, .LFrisbeeDrawWord42\n"
    "    adds r2, r2, r6\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r0, sb\n"
    "    str r0, [sp, #0x148]\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_5574\n"
    "    b .LDrawFrisbeeRound_5840\n"
    ".LDrawFrisbeeRound_5574:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xd4\n"
    "    str r0, [r1]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xd0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_5604\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_5604:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_5644\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_5648\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_5648\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord41:\n"
    "    .word gPlayerOutfitRedPalette\n"
    ".LFrisbeeDrawWord42:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_5644:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_5648:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_5686\n"
    ".LDrawFrisbeeRound_5662:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_5678\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_5678:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_5662\n"
    ".LDrawFrisbeeRound_5686:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xd4]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_5714\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_5710\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x148]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_5710:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_5754\n"
    ".LDrawFrisbeeRound_5714:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_5752\n"
    ".LDrawFrisbeeRound_5722:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_5738\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x148]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_5738:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_5722\n"
    ".LDrawFrisbeeRound_5752:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_5754:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    bne .LDrawFrisbeeRound_5768\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LDrawFrisbeeRound_5768:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_5768\n"
    "    b .LDrawFrisbeeRound_6064\n"
    ".LDrawFrisbeeRound_5776:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r4, r0, #0\n"
    "    movs r3, #0xa9\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_5810\n"
    "    mov r5, sp\n"
    "    ldrh r3, [r5, #0x34]\n"
    ".LDrawFrisbeeRound_5810:\n"
    "    lsrs r3, r3, #1\n"
    "    str r4, [sp, #0x168]\n"
    "    ldr r1, .LFrisbeeDrawWord43\n"
    "    lsls r2, r2, #5\n"
    "    ldr r6, .LFrisbeeDrawWord44\n"
    "    adds r2, r2, r6\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r0, sb\n"
    "    str r0, [sp, #0x14c]\n"
    "    ldr r1, [r4, #4]\n"
    "    ldr r0, [r4, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_5876\n"
    ".LDrawFrisbeeRound_5840:\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_5856\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_5856:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_6086\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord43:\n"
    "    .word gPlayerOutfitBluePalette\n"
    ".LFrisbeeDrawWord44:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_5876:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xdc\n"
    "    str r0, [r1]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r0, [r6]\n"
    "    mov r2, r8\n"
    "    subs r0, r2, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xd8\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_5906\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_5906:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_5936\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_5940\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_5940\n"
    ".LDrawFrisbeeRound_5936:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_5940:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_5978\n"
    ".LDrawFrisbeeRound_5954:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_5970\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_5970:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_5954\n"
    ".LDrawFrisbeeRound_5978:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xdc]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_6006\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_6002\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x14c]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_6002:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_6046\n"
    ".LDrawFrisbeeRound_6006:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_6044\n"
    ".LDrawFrisbeeRound_6014:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_6030\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x14c]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_6030:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_6014\n"
    ".LDrawFrisbeeRound_6044:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_6046:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_6064\n"
    ".LDrawFrisbeeRound_6058:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_6058\n"
    ".LDrawFrisbeeRound_6064:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_6072\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_6072:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x16c]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    str r1, [r2]\n"
    "    str r5, [r2, #4]\n"
    "    str r0, [r2, #0xc]\n"
    ".LDrawFrisbeeRound_6086:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r6, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    adds r4, r0, #0\n"
    "    add r0, sp, #0x30\n"
    "    movs r1, #0\n"
    "    cmp r4, #0\n"
    "    beq .LDrawFrisbeeRound_6108\n"
    "    ldrh r1, [r0, #4]\n"
    ".LDrawFrisbeeRound_6108:\n"
    "    lsrs r5, r1, #1\n"
    "    movs r3, #0xaa\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x30]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_6136\n"
    "    mov r0, sp\n"
    "    ldrh r3, [r0, #0x34]\n"
    ".LDrawFrisbeeRound_6136:\n"
    "    lsrs r3, r3, #1\n"
    "    str r6, [sp, #0x168]\n"
    "    adds r1, r4, r5\n"
    "    lsls r2, r2, #5\n"
    "    ldr r4, .LFrisbeeDrawWord45\n"
    "    adds r2, r2, r4\n"
    "    add r0, sp, #0x40\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    mov r5, sb\n"
    "    str r5, [sp, #0x150]\n"
    "    ldr r1, [r6, #4]\n"
    "    ldr r0, [r6, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_6196\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_6182\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_6182:\n"
    "    ldr r4, [sp, #0x168]\n"
    "    ldr r0, [r4, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r4, #4]\n"
    "    b .LFrisbeeRoundBranch6406\n"
    ".LFrisbeeDrawWord45:\n"
    "    .word 0x5000200\n"
    ".LDrawFrisbeeRound_6196:\n"
    "    mov r8, r1\n"
    "    movs r0, #1\n"
    "    add r1, sp, #0xe4\n"
    "    str r0, [r1]\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5]\n"
    "    mov r6, r8\n"
    "    subs r0, r6, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xe0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_6226\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_6226:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_6256\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_6260\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_6260\n"
    ".LDrawFrisbeeRound_6256:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_6260:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r0, [sp, #0x168]\n"
    "    ldr r2, [r0]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_6298\n"
    ".LDrawFrisbeeRound_6274:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_6290\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_6290:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_6274\n"
    ".LDrawFrisbeeRound_6298:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xe4]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_6326\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_6322\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, [sp, #0x150]\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_6322:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_6366\n"
    ".LDrawFrisbeeRound_6326:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_6364\n"
    ".LDrawFrisbeeRound_6334:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_6350\n"
    "    adds r0, r2, #0\n"
    "    ldr r1, [sp, #0x150]\n"
    "    ldm r1!, {r3, r5, r6}\n"
    "    stm r0!, {r3, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_6350:\n"
    "    movs r4, #1\n"
    "    rsbs r4, r4, #0\n"
    "    add r8, r4\n"
    "    adds r2, #0x10\n"
    "    mov r5, r8\n"
    "    cmp r5, #0\n"
    "    bne .LDrawFrisbeeRound_6334\n"
    ".LDrawFrisbeeRound_6364:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_6366:\n"
    "    ldr r6, [sp, #0x168]\n"
    "    ldr r2, [r6, #4]\n"
    "    ldr r0, [r6]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_6384\n"
    ".LDrawFrisbeeRound_6378:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_6378\n"
    ".LDrawFrisbeeRound_6384:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_6392\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_6392:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r1, [sp, #0x16c]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    str r1, [r2]\n"
    "    str r5, [r2, #4]\n"
    "    str r0, [r2, #0xc]\n"
    ".LFrisbeeRoundBranch6406:\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_6420\n"
    "    mov r3, sp\n"
    "    ldrh r2, [r3, #0x24]\n"
    ".LDrawFrisbeeRound_6420:\n"
    "    movs r4, #0xa8\n"
    "    lsls r4, r4, #3\n"
    "    adds r0, r7, r4\n"
    "    str r0, [sp]\n"
    "    adds r0, r7, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawFrisbeePaletteMappedSprites__FP11FrisbeeCorePC23HardwareSpriteOamRecordUiPC31IndexedResourceSpriteParametersP23FrisbeePalettePairTiles\n"
    ".LFrisbeeRoundBranch6436:\n"
    "    movs r5, #0xe1\n"
    "    lsls r5, r5, #2\n"
    "    adds r0, r7, r5\n"
    "    ldrb r0, [r0]\n"
    "    mov sl, r0\n"
    "    cmp r0, #1\n"
    "    beq .LDrawFrisbeeRound_6452\n"
    "    b .LDrawFrisbeeRound_6964\n"
    ".LDrawFrisbeeRound_6452:\n"
    "    movs r6, #0xd4\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r7, r6\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    movs r4, #0xd5\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r7, r4\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sb\n"
    "    mov r1, sb\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r4, r5}\n"
    "    stm r1!, {r3, r4, r5}\n"
    "    ldm r0!, {r2, r6}\n"
    "    stm r1!, {r2, r6}\n"
    "    add r1, sp, #4\n"
    "    movs r3, #0xd9\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r7, r3\n"
    "    ldm r0!, {r4, r5, r6}\n"
    "    stm r1!, {r4, r5, r6}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r2, sp, #4\n"
    "    ldr r5, .LFrisbeeDrawWord46\n"
    "    adds r0, r7, r5\n"
    "    movs r6, #2\n"
    "    ldrsh r0, [r0, r6]\n"
    "    ldr r3, .LFrisbeeDrawWord47\n"
    "    adds r1, r7, r3\n"
    "    ldrh r1, [r1]\n"
    "    subs r0, r0, r1\n"
    "    strh r0, [r2]\n"
    "    adds r1, r2, #0\n"
    "    ldr r4, .LFrisbeeDrawWord48\n"
    "    adds r0, r7, r4\n"
    "    movs r5, #2\n"
    "    ldrsh r0, [r0, r5]\n"
    "    strh r0, [r1, #2]\n"
    "    movs r0, #2\n"
    "    strh r0, [r1, #8]\n"
    "    movs r6, #0x99\n"
    "    lsls r6, r6, #3\n"
    "    adds r4, r7, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #6]\n"
    "    movs r1, #0x9b\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r1, #0\n"
    "    mov r2, sl\n"
    "    strb r2, [r0, #0x18]\n"
    "    movs r3, #0xe0\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r7, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    blt .LDrawFrisbeeRound_6624\n"
    "    b .LDrawFrisbeeRound_6934\n"
    ".LDrawFrisbeeRound_6624:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r6, [sp, #0x28]\n"
    "    mov r8, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_6658\n"
    "    mov r0, sp\n"
    "    ldrh r3, [r0, #0x2c]\n"
    ".LDrawFrisbeeRound_6658:\n"
    "    str r5, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LFrisbeeDrawWord49\n"
    "    adds r2, r2, r1\n"
    "    mov r0, sb\n"
    "    mov r1, r8\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_6724\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_6698\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_6698:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_6934\n"
    ".LFrisbeeDrawWord46:\n"
    "    .word 0x2268\n"
    ".LFrisbeeDrawWord47:\n"
    "    .word 0x2330\n"
    ".LFrisbeeDrawWord48:\n"
    "    .word 0x226c\n"
    ".LFrisbeeDrawWord49:\n"
    "    .word 0x6010000\n"
    ".LDrawFrisbeeRound_6724:\n"
    "    mov r8, r1\n"
    "    add r1, sp, #0xec\n"
    "    mov r6, sl\n"
    "    str r6, [r1]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    ldr r0, [r2]\n"
    "    mov r3, r8\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xe8\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_6754\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_6754:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_6784\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_6788\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_6788\n"
    ".LDrawFrisbeeRound_6784:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_6788:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x168]\n"
    "    ldr r2, [r4]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_6826\n"
    ".LDrawFrisbeeRound_6802:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_6818\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_6818:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_6802\n"
    ".LDrawFrisbeeRound_6826:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xec]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_6854\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_6850\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_6850:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_6894\n"
    ".LDrawFrisbeeRound_6854:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_6892\n"
    ".LDrawFrisbeeRound_6862:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_6878\n"
    "    adds r0, r2, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_6878:\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    add r8, r0\n"
    "    adds r2, #0x10\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    bne .LDrawFrisbeeRound_6862\n"
    ".LDrawFrisbeeRound_6892:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_6894:\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3, #4]\n"
    "    ldr r0, [r3]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_6912\n"
    ".LDrawFrisbeeRound_6906:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_6906\n"
    ".LDrawFrisbeeRound_6912:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_6920\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_6920:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r4, [sp, #0x16c]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    str r4, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawFrisbeeRound_6934:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_6956\n"
    "    mov r0, sp\n"
    "    ldrh r2, [r0, #0x24]\n"
    ".LDrawFrisbeeRound_6956:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    ".LDrawFrisbeeRound_6964:\n"
    "    movs r1, #0x8e\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, [sp, #0x158]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sb\n"
    "    mov r1, sb\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r4, r5}\n"
    "    stm r1!, {r3, r4, r5}\n"
    "    ldm r0!, {r2, r6}\n"
    "    stm r1!, {r2, r6}\n"
    "    add r1, sp, #4\n"
    "    movs r3, #0x93\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r7, r3\n"
    "    ldm r0!, {r4, r5, r6}\n"
    "    stm r1!, {r4, r5, r6}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r2, sp, #4\n"
    "    ldr r5, .LFrisbeeDrawWord50\n"
    "    adds r0, r7, r5\n"
    "    movs r6, #2\n"
    "    ldrsh r0, [r0, r6]\n"
    "    ldr r3, .LFrisbeeDrawWord51\n"
    "    adds r1, r7, r3\n"
    "    ldrh r1, [r1]\n"
    "    subs r0, r0, r1\n"
    "    strh r0, [r2]\n"
    "    adds r1, r2, #0\n"
    "    ldr r4, .LFrisbeeDrawWord52\n"
    "    adds r0, r7, r4\n"
    "    movs r5, #2\n"
    "    ldrsh r0, [r0, r5]\n"
    "    strh r0, [r1, #2]\n"
    "    movs r0, #2\n"
    "    strh r0, [r1, #8]\n"
    "    movs r6, #0x8d\n"
    "    lsls r6, r6, #3\n"
    "    adds r4, r7, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #6]\n"
    "    movs r1, #0x8e\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r1, #0\n"
    "    movs r2, #1\n"
    "    mov sl, r2\n"
    "    mov r3, sl\n"
    "    strb r3, [r0, #0x18]\n"
    "    movs r5, #0x9a\n"
    "    lsls r5, r5, #2\n"
    "    adds r0, r7, r5\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    blt .LDrawFrisbeeRound_7136\n"
    "    b .LDrawFrisbeeRound_7446\n"
    ".LDrawFrisbeeRound_7136:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r6, [sp, #0x28]\n"
    "    mov r8, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_7170\n"
    "    mov r0, sp\n"
    "    ldrh r3, [r0, #0x2c]\n"
    ".LDrawFrisbeeRound_7170:\n"
    "    str r5, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LFrisbeeDrawWord53\n"
    "    adds r2, r2, r1\n"
    "    mov r0, sb\n"
    "    mov r1, r8\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_7236\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_7210\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_7210:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_7446\n"
    ".LFrisbeeDrawWord50:\n"
    "    .word 0x2268\n"
    ".LFrisbeeDrawWord51:\n"
    "    .word 0x2330\n"
    ".LFrisbeeDrawWord52:\n"
    "    .word 0x226c\n"
    ".LFrisbeeDrawWord53:\n"
    "    .word 0x6010000\n"
    ".LDrawFrisbeeRound_7236:\n"
    "    mov r8, r1\n"
    "    add r1, sp, #0xf4\n"
    "    mov r6, sl\n"
    "    str r6, [r1]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    ldr r0, [r2]\n"
    "    mov r3, r8\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xf0\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_7266\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_7266:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_7296\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_7300\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_7300\n"
    ".LDrawFrisbeeRound_7296:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_7300:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x168]\n"
    "    ldr r2, [r4]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_7338\n"
    ".LDrawFrisbeeRound_7314:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_7330\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_7330:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_7314\n"
    ".LDrawFrisbeeRound_7338:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xf4]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_7366\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_7362\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_7362:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_7406\n"
    ".LDrawFrisbeeRound_7366:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_7404\n"
    ".LDrawFrisbeeRound_7374:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_7390\n"
    "    adds r0, r2, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_7390:\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    add r8, r0\n"
    "    adds r2, #0x10\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    bne .LDrawFrisbeeRound_7374\n"
    ".LDrawFrisbeeRound_7404:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_7406:\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3, #4]\n"
    "    ldr r0, [r3]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_7424\n"
    ".LDrawFrisbeeRound_7418:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_7418\n"
    ".LDrawFrisbeeRound_7424:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_7432\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_7432:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r4, [sp, #0x16c]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    str r4, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawFrisbeeRound_7446:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_7468\n"
    "    mov r0, sp\n"
    "    ldrh r2, [r0, #0x24]\n"
    ".LDrawFrisbeeRound_7468:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    "    ldr r1, .LFrisbeeDrawWord54\n"
    "    adds r0, r7, r1\n"
    "    ldrb r0, [r0]\n"
    "    mov sl, r0\n"
    "    cmp r0, #1\n"
    "    beq .LDrawFrisbeeRound_7490\n"
    "    b .LDrawFrisbeeRound_8012\n"
    ".LDrawFrisbeeRound_7490:\n"
    "    movs r2, #0xfe\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    movs r4, #0xff\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r7, r4\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sb\n"
    "    mov r1, sb\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r4, r5}\n"
    "    stm r1!, {r3, r4, r5}\n"
    "    ldm r0!, {r2, r6}\n"
    "    stm r1!, {r2, r6}\n"
    "    add r1, sp, #4\n"
    "    ldr r3, .LFrisbeeDrawWord55\n"
    "    adds r0, r7, r3\n"
    "    ldm r0!, {r4, r5, r6}\n"
    "    stm r1!, {r4, r5, r6}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r2, sp, #4\n"
    "    ldr r5, .LFrisbeeDrawWord56\n"
    "    adds r0, r7, r5\n"
    "    movs r6, #2\n"
    "    ldrsh r0, [r0, r6]\n"
    "    ldr r3, .LFrisbeeDrawWord57\n"
    "    adds r1, r7, r3\n"
    "    ldrh r1, [r1]\n"
    "    subs r0, r0, r1\n"
    "    subs r0, #8\n"
    "    strh r0, [r2]\n"
    "    adds r1, r2, #0\n"
    "    ldr r4, .LFrisbeeDrawWord58\n"
    "    adds r0, r7, r4\n"
    "    movs r5, #2\n"
    "    ldrsh r0, [r0, r5]\n"
    "    subs r0, #0x18\n"
    "    strh r0, [r1, #2]\n"
    "    movs r0, #2\n"
    "    strh r0, [r1, #8]\n"
    "    movs r6, #0x9c\n"
    "    lsls r6, r6, #3\n"
    "    adds r4, r7, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #6]\n"
    "    movs r1, #0x9d\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r1, #0\n"
    "    mov r2, sl\n"
    "    strb r2, [r0, #0x18]\n"
    "    movs r3, #0x85\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    blt .LDrawFrisbeeRound_7664\n"
    "    b .LDrawFrisbeeRound_7982\n"
    ".LDrawFrisbeeRound_7664:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r6, [sp, #0x28]\n"
    "    mov r8, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_7698\n"
    "    mov r0, sp\n"
    "    ldrh r3, [r0, #0x2c]\n"
    ".LDrawFrisbeeRound_7698:\n"
    "    str r5, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LFrisbeeDrawWord59\n"
    "    adds r2, r2, r1\n"
    "    mov r0, sb\n"
    "    mov r1, r8\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_7772\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_7738\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_7738:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_7982\n"
    ".LFrisbeeDrawWord54:\n"
    "    .word 0x42c\n"
    ".LFrisbeeDrawWord55:\n"
    "    .word 0x40c\n"
    ".LFrisbeeDrawWord56:\n"
    "    .word 0x2268\n"
    ".LFrisbeeDrawWord57:\n"
    "    .word 0x2330\n"
    ".LFrisbeeDrawWord58:\n"
    "    .word 0x226c\n"
    ".LFrisbeeDrawWord59:\n"
    "    .word 0x6010000\n"
    ".LDrawFrisbeeRound_7772:\n"
    "    mov r8, r1\n"
    "    add r1, sp, #0xfc\n"
    "    mov r6, sl\n"
    "    str r6, [r1]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    ldr r0, [r2]\n"
    "    mov r3, r8\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0xf8\n"
    "    str r4, [r0]\n"
    "    ldr r2, [r1]\n"
    "    cmp r4, r2\n"
    "    bhs .LDrawFrisbeeRound_7802\n"
    "    adds r0, r1, #0\n"
    ".LDrawFrisbeeRound_7802:\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_7832\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_7836\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_7836\n"
    ".LDrawFrisbeeRound_7832:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_7836:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x168]\n"
    "    ldr r2, [r4]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_7874\n"
    ".LDrawFrisbeeRound_7850:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_7866\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_7866:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_7850\n"
    ".LDrawFrisbeeRound_7874:\n"
    "    adds r5, r3, #0\n"
    "    ldr r1, [sp, #0xfc]\n"
    "    cmp r1, #1\n"
    "    bne .LDrawFrisbeeRound_7902\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_7898\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_7898:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_7942\n"
    ".LDrawFrisbeeRound_7902:\n"
    "    mov r8, r1\n"
    "    adds r2, r5, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_7940\n"
    ".LDrawFrisbeeRound_7910:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_7926\n"
    "    adds r0, r2, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_7926:\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    add r8, r0\n"
    "    adds r2, #0x10\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    bne .LDrawFrisbeeRound_7910\n"
    ".LDrawFrisbeeRound_7940:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_7942:\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3, #4]\n"
    "    ldr r0, [r3]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_7960\n"
    ".LDrawFrisbeeRound_7954:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_7954\n"
    ".LDrawFrisbeeRound_7960:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_7968\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_7968:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r4, [sp, #0x16c]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    str r4, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawFrisbeeRound_7982:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_8004\n"
    "    mov r0, sp\n"
    "    ldrh r2, [r0, #0x24]\n"
    ".LDrawFrisbeeRound_8004:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    ".LDrawFrisbeeRound_8012:\n"
    "    ldr r1, .LFrisbeeDrawWord60\n"
    "    adds r0, r7, r1\n"
    "    ldrb r0, [r0]\n"
    "    mov sl, r0\n"
    "    cmp r0, #1\n"
    "    beq .LDrawFrisbeeRound_8026\n"
    "    b .LDrawFrisbeeRound_8564\n"
    ".LDrawFrisbeeRound_8026:\n"
    "    movs r2, #0x86\n"
    "    lsls r2, r2, #3\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    ldr r4, .LFrisbeeDrawWord61\n"
    "    adds r0, r7, r4\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sb\n"
    "    mov r1, sb\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r4, r5}\n"
    "    stm r1!, {r3, r4, r5}\n"
    "    ldm r0!, {r2, r6}\n"
    "    stm r1!, {r2, r6}\n"
    "    add r1, sp, #4\n"
    "    ldr r3, .LFrisbeeDrawWord62\n"
    "    adds r0, r7, r3\n"
    "    ldm r0!, {r4, r5, r6}\n"
    "    stm r1!, {r4, r5, r6}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r2, sp, #4\n"
    "    ldr r5, .LFrisbeeDrawWord63\n"
    "    adds r0, r7, r5\n"
    "    movs r6, #2\n"
    "    ldrsh r0, [r0, r6]\n"
    "    ldr r3, .LFrisbeeDrawWord64\n"
    "    adds r1, r7, r3\n"
    "    ldrh r1, [r1]\n"
    "    subs r0, r0, r1\n"
    "    strh r0, [r2]\n"
    "    ldr r4, .LFrisbeeDrawWord65\n"
    "    adds r0, r7, r4\n"
    "    movs r5, #2\n"
    "    ldrsh r1, [r0, r5]\n"
    "    ldr r6, .LFrisbeeDrawWord66\n"
    "    adds r0, r7, r6\n"
    "    ldrh r0, [r0]\n"
    "    adds r0, #8\n"
    "    subs r1, r1, r0\n"
    "    strh r1, [r2, #2]\n"
    "    adds r1, r2, #0\n"
    "    movs r0, #2\n"
    "    strh r0, [r1, #8]\n"
    "    movs r0, #0x9e\n"
    "    lsls r0, r0, #3\n"
    "    adds r4, r7, r0\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #6]\n"
    "    movs r1, #0x9f\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r1, #0\n"
    "    mov r2, sl\n"
    "    strb r2, [r0, #0x18]\n"
    "    movs r3, #0x8c\n"
    "    lsls r3, r3, #3\n"
    "    adds r0, r7, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    blt .LDrawFrisbeeRound_8204\n"
    "    b .LDrawFrisbeeRound_8534\n"
    ".LDrawFrisbeeRound_8204:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r6, [sp, #0x28]\n"
    "    mov r8, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_8238\n"
    "    mov r0, sp\n"
    "    ldrh r3, [r0, #0x2c]\n"
    ".LDrawFrisbeeRound_8238:\n"
    "    str r5, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LFrisbeeDrawWord67\n"
    "    adds r2, r2, r1\n"
    "    mov r0, sb\n"
    "    mov r1, r8\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_8320\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_8278\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_8278:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_8534\n"
    ".LFrisbeeDrawWord60:\n"
    "    .word 0x464\n"
    ".LFrisbeeDrawWord61:\n"
    "    .word 0x434\n"
    ".LFrisbeeDrawWord62:\n"
    "    .word 0x444\n"
    ".LFrisbeeDrawWord63:\n"
    "    .word 0x2268\n"
    ".LFrisbeeDrawWord64:\n"
    "    .word 0x2330\n"
    ".LFrisbeeDrawWord65:\n"
    "    .word 0x226c\n"
    ".LFrisbeeDrawWord66:\n"
    "    .word 0x228c\n"
    ".LFrisbeeDrawWord67:\n"
    "    .word 0x6010000\n"
    ".LDrawFrisbeeRound_8320:\n"
    "    mov r8, r1\n"
    "    add r2, sp, #0x104\n"
    "    mov r6, sl\n"
    "    str r6, [r2]\n"
    "    ldr r1, [sp, #0x168]\n"
    "    ldr r0, [r1]\n"
    "    mov r3, r8\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r1, sp, #0x100\n"
    "    str r4, [r1]\n"
    "    adds r3, r2, #0\n"
    "    ldr r0, [r2]\n"
    "    cmp r4, r0\n"
    "    bhs .LDrawFrisbeeRound_8352\n"
    "    adds r1, r3, #0\n"
    ".LDrawFrisbeeRound_8352:\n"
    "    ldr r0, [r1]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_8382\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_8386\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_8386\n"
    ".LDrawFrisbeeRound_8382:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_8386:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x168]\n"
    "    ldr r2, [r4]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_8424\n"
    ".LDrawFrisbeeRound_8400:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_8416\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_8416:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_8400\n"
    ".LDrawFrisbeeRound_8424:\n"
    "    adds r5, r3, #0\n"
    "    add r0, sp, #0x104\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawFrisbeeRound_8454\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_8450\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_8450:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_8494\n"
    ".LDrawFrisbeeRound_8454:\n"
    "    mov r8, r0\n"
    "    adds r2, r5, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_8492\n"
    ".LDrawFrisbeeRound_8462:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_8478\n"
    "    adds r0, r2, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_8478:\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    add r8, r0\n"
    "    adds r2, #0x10\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    bne .LDrawFrisbeeRound_8462\n"
    ".LDrawFrisbeeRound_8492:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_8494:\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3, #4]\n"
    "    ldr r0, [r3]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_8512\n"
    ".LDrawFrisbeeRound_8506:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_8506\n"
    ".LDrawFrisbeeRound_8512:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_8520\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_8520:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r4, [sp, #0x16c]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    str r4, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawFrisbeeRound_8534:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_8556\n"
    "    mov r0, sp\n"
    "    ldrh r2, [r0, #0x24]\n"
    ".LDrawFrisbeeRound_8556:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    ".LDrawFrisbeeRound_8564:\n"
    "    movs r1, #0xef\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    ldrb r0, [r0]\n"
    "    mov sl, r0\n"
    "    cmp r0, #1\n"
    "    beq .LDrawFrisbeeRound_8580\n"
    "    b .LDrawFrisbeeRound_9098\n"
    ".LDrawFrisbeeRound_8580:\n"
    "    movs r2, #0xe2\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    movs r4, #0xe3\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r7, r4\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sb\n"
    "    mov r1, sb\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r4, r5}\n"
    "    stm r1!, {r3, r4, r5}\n"
    "    ldm r0!, {r2, r6}\n"
    "    stm r1!, {r2, r6}\n"
    "    add r1, sp, #4\n"
    "    movs r3, #0xe7\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r7, r3\n"
    "    ldm r0!, {r4, r5, r6}\n"
    "    stm r1!, {r4, r5, r6}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r2, sp, #4\n"
    "    ldr r5, .LFrisbeeDrawWord68\n"
    "    adds r0, r7, r5\n"
    "    movs r6, #2\n"
    "    ldrsh r0, [r0, r6]\n"
    "    ldr r3, .LFrisbeeDrawWord69\n"
    "    adds r1, r7, r3\n"
    "    ldrh r1, [r1]\n"
    "    subs r0, r0, r1\n"
    "    strh r0, [r2]\n"
    "    adds r1, r2, #0\n"
    "    ldr r4, .LFrisbeeDrawWord70\n"
    "    adds r0, r7, r4\n"
    "    movs r5, #2\n"
    "    ldrsh r0, [r0, r5]\n"
    "    strh r0, [r1, #2]\n"
    "    movs r0, #2\n"
    "    strh r0, [r1, #8]\n"
    "    movs r6, #0x9a\n"
    "    lsls r6, r6, #3\n"
    "    adds r4, r7, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #6]\n"
    "    movs r1, #0x9b\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r1, #0\n"
    "    mov r2, sl\n"
    "    strb r2, [r0, #0x18]\n"
    "    movs r3, #0xee\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r7, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    blt .LDrawFrisbeeRound_8752\n"
    "    b .LDrawFrisbeeRound_9068\n"
    ".LDrawFrisbeeRound_8752:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r6, [sp, #0x28]\n"
    "    mov r8, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_8786\n"
    "    mov r0, sp\n"
    "    ldrh r3, [r0, #0x2c]\n"
    ".LDrawFrisbeeRound_8786:\n"
    "    str r5, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LFrisbeeDrawWord71\n"
    "    adds r2, r2, r1\n"
    "    mov r0, sb\n"
    "    mov r1, r8\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_8852\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_8826\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_8826:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_9068\n"
    ".LFrisbeeDrawWord68:\n"
    "    .word 0x2294\n"
    ".LFrisbeeDrawWord69:\n"
    "    .word 0x2330\n"
    ".LFrisbeeDrawWord70:\n"
    "    .word 0x2298\n"
    ".LFrisbeeDrawWord71:\n"
    "    .word 0x6010000\n"
    ".LDrawFrisbeeRound_8852:\n"
    "    mov r8, r1\n"
    "    add r1, sp, #0x10c\n"
    "    mov r6, sl\n"
    "    str r6, [r1]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    ldr r0, [r2]\n"
    "    mov r3, r8\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x108\n"
    "    str r4, [r0]\n"
    "    adds r2, r1, #0\n"
    "    ldr r0, [r1]\n"
    "    add r1, sp, #0x108\n"
    "    cmp r4, r0\n"
    "    bhs .LDrawFrisbeeRound_8886\n"
    "    adds r1, r2, #0\n"
    ".LDrawFrisbeeRound_8886:\n"
    "    ldr r0, [r1]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_8916\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_8920\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_8920\n"
    ".LDrawFrisbeeRound_8916:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_8920:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x168]\n"
    "    ldr r2, [r4]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_8958\n"
    ".LDrawFrisbeeRound_8934:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_8950\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_8950:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_8934\n"
    ".LDrawFrisbeeRound_8958:\n"
    "    adds r5, r3, #0\n"
    "    add r0, sp, #0x10c\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawFrisbeeRound_8988\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_8984\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_8984:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_9028\n"
    ".LDrawFrisbeeRound_8988:\n"
    "    mov r8, r0\n"
    "    adds r2, r5, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_9026\n"
    ".LDrawFrisbeeRound_8996:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_9012\n"
    "    adds r0, r2, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_9012:\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    add r8, r0\n"
    "    adds r2, #0x10\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    bne .LDrawFrisbeeRound_8996\n"
    ".LDrawFrisbeeRound_9026:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_9028:\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3, #4]\n"
    "    ldr r0, [r3]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_9046\n"
    ".LDrawFrisbeeRound_9040:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_9040\n"
    ".LDrawFrisbeeRound_9046:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_9054\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_9054:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r4, [sp, #0x16c]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    str r4, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawFrisbeeRound_9068:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_9090\n"
    "    mov r0, sp\n"
    "    ldrh r2, [r0, #0x24]\n"
    ".LDrawFrisbeeRound_9090:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    ".LDrawFrisbeeRound_9098:\n"
    "    movs r1, #0xd3\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    ldrb r0, [r0]\n"
    "    mov sl, r0\n"
    "    cmp r0, #1\n"
    "    beq .LDrawFrisbeeRound_9114\n"
    "    b .LDrawFrisbeeRound_9634\n"
    ".LDrawFrisbeeRound_9114:\n"
    "    movs r2, #0xc6\n"
    "    lsls r2, r2, #2\n"
    "    adds r0, r7, r2\n"
    "    ldr r1, [r0]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r0, #0xc]\n"
    "    movs r4, #0xc7\n"
    "    lsls r4, r4, #2\n"
    "    adds r0, r7, r4\n"
    "    lsls r2, r2, #2\n"
    "    ldr r0, [r0]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sb\n"
    "    mov r1, sb\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r5, r6}\n"
    "    stm r1!, {r2, r5, r6}\n"
    "    ldm r0!, {r3, r4, r5}\n"
    "    stm r1!, {r3, r4, r5}\n"
    "    ldm r0!, {r2, r6}\n"
    "    stm r1!, {r2, r6}\n"
    "    add r1, sp, #4\n"
    "    movs r3, #0xcb\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r7, r3\n"
    "    ldm r0!, {r4, r5, r6}\n"
    "    stm r1!, {r4, r5, r6}\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r2, sp, #4\n"
    "    ldr r5, .LFrisbeeDrawWord72\n"
    "    adds r0, r7, r5\n"
    "    movs r6, #2\n"
    "    ldrsh r0, [r0, r6]\n"
    "    ldr r3, .LFrisbeeDrawWord73\n"
    "    adds r1, r7, r3\n"
    "    ldrh r1, [r1]\n"
    "    subs r0, r0, r1\n"
    "    strh r0, [r2]\n"
    "    adds r1, r2, #0\n"
    "    ldr r4, .LFrisbeeDrawWord74\n"
    "    adds r0, r7, r4\n"
    "    movs r5, #2\n"
    "    ldrsh r0, [r0, r5]\n"
    "    strh r0, [r1, #2]\n"
    "    movs r0, #2\n"
    "    strh r0, [r1, #8]\n"
    "    movs r6, #0x97\n"
    "    lsls r6, r6, #3\n"
    "    adds r4, r7, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #6]\n"
    "    movs r1, #0x98\n"
    "    lsls r1, r1, #3\n"
    "    adds r0, r7, r1\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r1, #0\n"
    "    mov r2, sl\n"
    "    strb r2, [r0, #0x18]\n"
    "    movs r3, #0xd2\n"
    "    lsls r3, r3, #2\n"
    "    adds r0, r7, r3\n"
    "    ldrb r0, [r0]\n"
    "    lsls r0, r0, #0x1e\n"
    "    cmp r0, #0\n"
    "    blt .LDrawFrisbeeRound_9286\n"
    "    b .LDrawFrisbeeRound_9604\n"
    ".LDrawFrisbeeRound_9286:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareDmaQueue\n"
    "    adds r5, r0, #0\n"
    "    ldr r6, [sp, #0x28]\n"
    "    mov r8, r6\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjTileIndex\n"
    "    adds r2, r0, #0\n"
    "    ldr r0, [sp, #0x28]\n"
    "    movs r3, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_9320\n"
    "    mov r0, sp\n"
    "    ldrh r3, [r0, #0x2c]\n"
    ".LDrawFrisbeeRound_9320:\n"
    "    str r5, [sp, #0x168]\n"
    "    lsls r2, r2, #5\n"
    "    ldr r1, .LFrisbeeDrawWord75\n"
    "    adds r2, r2, r1\n"
    "    mov r0, sb\n"
    "    mov r1, r8\n"
    "    bl SetCopy__21DmaTransferDescriptorPCvPvUi\n"
    "    ldr r1, [r5, #4]\n"
    "    ldr r0, [r5, #0xc]\n"
    "    cmp r1, r0\n"
    "    beq .LDrawFrisbeeRound_9388\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_9360\n"
    "    adds r0, r1, #0\n"
    "    mov r1, sb\n"
    "    ldm r1!, {r2, r3, r4}\n"
    "    stm r0!, {r2, r3, r4}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_9360:\n"
    "    ldr r5, [sp, #0x168]\n"
    "    ldr r0, [r5, #4]\n"
    "    adds r0, #0x10\n"
    "    str r0, [r5, #4]\n"
    "    b .LDrawFrisbeeRound_9604\n"
    "    movs r0, r0\n"
    ".LFrisbeeDrawWord72:\n"
    "    .word 0x2294\n"
    ".LFrisbeeDrawWord73:\n"
    "    .word 0x2330\n"
    ".LFrisbeeDrawWord74:\n"
    "    .word 0x2298\n"
    ".LFrisbeeDrawWord75:\n"
    "    .word 0x6010000\n"
    ".LDrawFrisbeeRound_9388:\n"
    "    mov r8, r1\n"
    "    add r1, sp, #0x114\n"
    "    mov r6, sl\n"
    "    str r6, [r1]\n"
    "    ldr r2, [sp, #0x168]\n"
    "    ldr r0, [r2]\n"
    "    mov r3, r8\n"
    "    subs r0, r3, r0\n"
    "    asrs r4, r0, #4\n"
    "    add r0, sp, #0x110\n"
    "    str r4, [r0]\n"
    "    adds r2, r1, #0\n"
    "    ldr r0, [r1]\n"
    "    add r1, sp, #0x110\n"
    "    cmp r4, r0\n"
    "    bhs .LDrawFrisbeeRound_9422\n"
    "    adds r1, r2, #0\n"
    ".LDrawFrisbeeRound_9422:\n"
    "    ldr r0, [r1]\n"
    "    adds r0, r4, r0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_9452\n"
    "    lsls r4, r0, #4\n"
    "    adds r0, r4, #0\n"
    "    bl malloc\n"
    "    mov sl, r4\n"
    "    cmp r0, #0\n"
    "    bne .LDrawFrisbeeRound_9456\n"
    "    mov r0, sl\n"
    "    bl RetryMemoryAllocation\n"
    "    b .LDrawFrisbeeRound_9456\n"
    ".LDrawFrisbeeRound_9452:\n"
    "    movs r0, #0\n"
    "    mov sl, r0\n"
    ".LDrawFrisbeeRound_9456:\n"
    "    adds r5, r0, #0\n"
    "    str r5, [sp, #0x16c]\n"
    "    ldr r4, [sp, #0x168]\n"
    "    ldr r2, [r4]\n"
    "    adds r3, r5, #0\n"
    "    cmp r2, r8\n"
    "    beq .LDrawFrisbeeRound_9494\n"
    ".LDrawFrisbeeRound_9470:\n"
    "    cmp r3, #0\n"
    "    beq .LDrawFrisbeeRound_9486\n"
    "    adds r0, r3, #0\n"
    "    adds r1, r2, #0\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_9486:\n"
    "    adds r2, #0x10\n"
    "    adds r3, #0x10\n"
    "    cmp r2, r8\n"
    "    bne .LDrawFrisbeeRound_9470\n"
    ".LDrawFrisbeeRound_9494:\n"
    "    adds r5, r3, #0\n"
    "    add r0, sp, #0x114\n"
    "    ldr r0, [r0]\n"
    "    cmp r0, #1\n"
    "    bne .LDrawFrisbeeRound_9524\n"
    "    cmp r5, #0\n"
    "    beq .LDrawFrisbeeRound_9520\n"
    "    adds r0, r5, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r2, r3, r6}\n"
    "    stm r0!, {r2, r3, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_9520:\n"
    "    adds r5, #0x10\n"
    "    b .LDrawFrisbeeRound_9564\n"
    ".LDrawFrisbeeRound_9524:\n"
    "    mov r8, r0\n"
    "    adds r2, r5, #0\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_9562\n"
    ".LDrawFrisbeeRound_9532:\n"
    "    cmp r2, #0\n"
    "    beq .LDrawFrisbeeRound_9548\n"
    "    adds r0, r2, #0\n"
    "    add r1, sp, #0x40\n"
    "    ldm r1!, {r4, r5, r6}\n"
    "    stm r0!, {r4, r5, r6}\n"
    "    ldr r1, [r1]\n"
    "    str r1, [r0]\n"
    ".LDrawFrisbeeRound_9548:\n"
    "    movs r0, #1\n"
    "    rsbs r0, r0, #0\n"
    "    add r8, r0\n"
    "    adds r2, #0x10\n"
    "    mov r1, r8\n"
    "    cmp r1, #0\n"
    "    bne .LDrawFrisbeeRound_9532\n"
    ".LDrawFrisbeeRound_9562:\n"
    "    adds r5, r2, #0\n"
    ".LDrawFrisbeeRound_9564:\n"
    "    ldr r3, [sp, #0x168]\n"
    "    ldr r2, [r3, #4]\n"
    "    ldr r0, [r3]\n"
    "    adds r1, r0, #0\n"
    "    cmp r0, r2\n"
    "    beq .LDrawFrisbeeRound_9582\n"
    ".LDrawFrisbeeRound_9576:\n"
    "    adds r1, #0x10\n"
    "    cmp r1, r2\n"
    "    bne .LDrawFrisbeeRound_9576\n"
    ".LDrawFrisbeeRound_9582:\n"
    "    cmp r0, #0\n"
    "    beq .LDrawFrisbeeRound_9590\n"
    "    bl free\n"
    ".LDrawFrisbeeRound_9590:\n"
    "    ldr r0, [sp, #0x16c]\n"
    "    add r0, sl\n"
    "    ldr r4, [sp, #0x16c]\n"
    "    ldr r6, [sp, #0x168]\n"
    "    str r4, [r6]\n"
    "    str r5, [r6, #4]\n"
    "    str r0, [r6, #0xc]\n"
    ".LDrawFrisbeeRound_9604:\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_9626\n"
    "    mov r0, sp\n"
    "    ldrh r2, [r0, #0x24]\n"
    ".LDrawFrisbeeRound_9626:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    ".LDrawFrisbeeRound_9634:\n"
    "    ldr r1, .LFrisbeeDrawWord76\n"
    "    adds r5, r7, r1\n"
    "    ldrh r0, [r5]\n"
    "    cmp r0, #0xff\n"
    "    bhi .LDrawFrisbeeRound_9816\n"
    "    movs r2, #0xb8\n"
    "    lsls r2, r2, #2\n"
    "    adds r4, r7, r2\n"
    "    ldr r1, .LFrisbeeDrawWord77\n"
    "    adds r0, r4, #0\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r4]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r4, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, [sp, #0x160]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sb\n"
    "    mov r1, sb\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r2, r4, r6}\n"
    "    stm r1!, {r2, r4, r6}\n"
    "    ldm r0!, {r3, r4}\n"
    "    stm r1!, {r3, r4}\n"
    "    add r1, sp, #4\n"
    "    movs r6, #0xbd\n"
    "    lsls r6, r6, #2\n"
    "    adds r0, r7, r6\n"
    "    ldm r0!, {r2, r3, r4}\n"
    "    stm r1!, {r2, r3, r4}\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r2, sp, #4\n"
    "    ldrh r1, [r5]\n"
    "    movs r0, #0x40\n"
    "    subs r0, r0, r1\n"
    "    strh r0, [r2]\n"
    "    adds r1, r2, #0\n"
    "    movs r0, #0x50\n"
    "    strh r0, [r1, #2]\n"
    "    movs r0, #2\n"
    "    strh r0, [r1, #8]\n"
    "    movs r4, #0x95\n"
    "    lsls r4, r4, #3\n"
    "    adds r0, r7, r4\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    adds r0, #2\n"
    "    strh r0, [r1, #6]\n"
    "    movs r5, #0x96\n"
    "    lsls r5, r5, #3\n"
    "    adds r0, r7, r5\n"
    "    ldr r1, [r0, #4]\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    movs r0, #1\n"
    "    strb r0, [r1, #0x18]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_9808\n"
    "    mov r6, sp\n"
    "    ldrh r2, [r6, #0x24]\n"
    ".LDrawFrisbeeRound_9808:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    ".LDrawFrisbeeRound_9816:\n"
    "    movs r0, #0xb8\n"
    "    lsls r0, r0, #2\n"
    "    adds r5, r7, r0\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, .LFrisbeeDrawWord78\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    add r1, sp, #0x20\n"
    "    mov r8, r1\n"
    "    ldr r1, [r5]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r4, [sp, #0x160]\n"
    "    ldr r0, [r4]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    add r0, sp, #0x40\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r4, sb\n"
    "    adds r0, r4, #0\n"
    "    adds r1, r4, #0\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    mov r0, r8\n"
    "    ldm r4!, {r1, r2, r6}\n"
    "    stm r0!, {r1, r2, r6}\n"
    "    ldm r4!, {r1, r3, r6}\n"
    "    stm r0!, {r1, r3, r6}\n"
    "    ldm r4!, {r2, r3}\n"
    "    stm r0!, {r2, r3}\n"
    "    movs r4, #0xbd\n"
    "    lsls r4, r4, #2\n"
    "    adds r4, r7, r4\n"
    "    str r4, [sp, #0x154]\n"
    "    add r1, sp, #4\n"
    "    adds r0, r4, #0\n"
    "    ldm r0!, {r2, r3, r6}\n"
    "    stm r1!, {r2, r3, r6}\n"
    "    ldm r0!, {r2, r4, r6}\n"
    "    stm r1!, {r2, r4, r6}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r2, sp, #4\n"
    "    ldr r3, .LFrisbeeDrawWord79\n"
    "    adds r0, r7, r3\n"
    "    movs r4, #2\n"
    "    ldrsh r0, [r0, r4]\n"
    "    ldr r6, .LFrisbeeDrawWord76\n"
    "    adds r6, r6, r7\n"
    "    mov sl, r6\n"
    "    ldrh r1, [r6]\n"
    "    subs r0, r0, r1\n"
    "    strh r0, [r2]\n"
    "    adds r0, r2, #0\n"
    "    movs r1, #0x50\n"
    "    strh r1, [r0, #2]\n"
    "    movs r2, #2\n"
    "    strh r2, [r0, #8]\n"
    "    movs r3, #0x95\n"
    "    lsls r3, r3, #3\n"
    "    adds r6, r7, r3\n"
    "    ldr r1, [r6, #4]\n"
    "    adds r0, r6, #0\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #6]\n"
    "    movs r0, #0x96\n"
    "    lsls r0, r0, #3\n"
    "    adds r4, r7, r0\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    movs r0, #1\n"
    "    strb r0, [r1, #0x18]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    adds r3, r0, #0\n"
    "    ldr r0, [sp, #0x20]\n"
    "    adds r1, r0, #0\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_10002\n"
    "    mov r0, r8\n"
    "    ldrh r2, [r0, #4]\n"
    ".LDrawFrisbeeRound_10002:\n"
    "    adds r0, r3, #0\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    "    movs r1, #0xd3\n"
    "    lsls r1, r1, #2\n"
    "    adds r0, r7, r1\n"
    "    ldrb r0, [r0]\n"
    "    mov r8, r0\n"
    "    cmp r0, #1\n"
    "    bne .LDrawFrisbeeRound_10180\n"
    "    adds r0, r5, #0\n"
    "    ldr r1, .LFrisbeeDrawWord78\n"
    "    bl ResolveIndexedResourceHandle\n"
    "    ldr r1, [r5]\n"
    "    ldr r3, [r1]\n"
    "    ldrh r2, [r5, #0xc]\n"
    "    lsls r2, r2, #2\n"
    "    ldr r5, [sp, #0x160]\n"
    "    ldr r0, [r5]\n"
    "    adds r0, r0, r2\n"
    "    ldrh r2, [r0]\n"
    "    mov r0, sb\n"
    "    ldr r3, [r3, #0x10]\n"
    "    bl _call_via_r3\n"
    "    mov r0, sb\n"
    "    mov r1, sb\n"
    "    movs r2, #0x20\n"
    "    bl memcpy\n"
    "    add r1, sp, #0x20\n"
    "    mov r0, sb\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3}\n"
    "    stm r1!, {r2, r3}\n"
    "    add r1, sp, #4\n"
    "    ldr r0, [sp, #0x154]\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldm r0!, {r2, r3, r5}\n"
    "    stm r1!, {r2, r3, r5}\n"
    "    ldr r0, [r0]\n"
    "    str r0, [r1]\n"
    "    add r2, sp, #4\n"
    "    ldr r5, .LFrisbeeDrawWord80\n"
    "    adds r0, r7, r5\n"
    "    movs r1, #2\n"
    "    ldrsh r0, [r0, r1]\n"
    "    mov r3, sl\n"
    "    ldrh r1, [r3]\n"
    "    subs r0, r0, r1\n"
    "    strh r0, [r2]\n"
    "    adds r0, r2, #0\n"
    "    movs r5, #0x50\n"
    "    strh r5, [r0, #2]\n"
    "    movs r1, #2\n"
    "    strh r1, [r0, #8]\n"
    "    ldr r1, [r6, #4]\n"
    "    adds r0, r6, #0\n"
    "    bl GetObjTileIndex\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #6]\n"
    "    ldr r1, [r4, #4]\n"
    "    adds r0, r4, #0\n"
    "    bl GetObjPaletteBank\n"
    "    add r1, sp, #4\n"
    "    strh r0, [r1, #4]\n"
    "    adds r0, r1, #0\n"
    "    mov r2, r8\n"
    "    strb r2, [r0, #0x18]\n"
    "    adds r0, r7, #0\n"
    "    bl GetHardwareSpriteBuffer\n"
    "    ldr r1, [sp, #0x20]\n"
    "    movs r2, #0\n"
    "    cmp r1, #0\n"
    "    beq .LDrawFrisbeeRound_10174\n"
    "    mov r3, sp\n"
    "    ldrh r2, [r3, #0x24]\n"
    ".LDrawFrisbeeRound_10174:\n"
    "    add r3, sp, #4\n"
    "    bl DrawIndexedResourceSprites\n"
    ".LDrawFrisbeeRound_10180:\n"
    "    add sp, #0x170\n"
    "    pop {r3, r4, r5}\n"
    "    mov r8, r3\n"
    "    mov sb, r4\n"
    "    mov sl, r5\n"
    "    pop {r4, r5, r6, r7}\n"
    "    pop {r0}\n"
    "    bx r0\n"
    ".LFrisbeeDrawWord76:\n"
    "    .word 0x2330\n"
    ".LFrisbeeDrawWord77:\n"
    "    .word 0x963\n"
    ".LFrisbeeDrawWord78:\n"
    "    .word 0x962\n"
    ".LFrisbeeDrawWord79:\n"
    "    .word 0x2268\n"
    ".LFrisbeeDrawWord80:\n"
    "    .word 0x2294\n"
    "    .size DrawFrisbeeRound, . - DrawFrisbeeRound\n"
);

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
        if (parameters->flips & 1)
        {
            x = -(x + width);
            sprite.horizontal_flip ^= 1;
        }
        if (parameters->flips & 2)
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
    DrawFrisbeeInterfaceSprite(core, 64, 20, 11);
    if (!core->contest) {
        if (core->visible_distance_flags & 1) {
            DrawFrisbeeInterfaceSprite(core, FRISBEE_DISTANCE_X, FRISBEE_DISTANCE_Y, 26);
            DrawFrisbeeDistance(core, 192, 16, core->last_distance, true);
            DrawFrisbeeInterfaceSprite(core, 224, 16, 23);
        }
    } else {
        if (core->visible_distance_flags & 2) {
            DrawFrisbeeInterfaceSprite(core, 160, 8, 24);
            DrawFrisbeeDistance(core, 192, 8, core->first_throw_distance, true);
            DrawFrisbeeInterfaceSprite(core, 224, 8, 23);
        }
        if (core->visible_distance_flags & 4) {
            DrawFrisbeeInterfaceSprite(core, 160, 24, 25);
            DrawFrisbeeDistance(core, 192, 22, core->second_throw_distance, true);
            DrawFrisbeeInterfaceSprite(core, 224, 22, 23);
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
    const DigitLayout layout = { compact ? 12 : 0, compact == 0 ? 16 : 8 };
    const u32 first_digit = layout.first_digit;
    const i32 advance = layout.advance;

    do {
        const i32 digit = distance / divisor;
        DrawFrisbeeInterfaceSprite(core, x, y, digit + first_digit);
        x += advance;
        distance -= digit * divisor;
        divisor /= 10;
        if (divisor == 1) {
            DrawFrisbeeInterfaceSprite(core, x, y + advance, first_digit + 10);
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
