#include "farm_status_graphics.h"
#include "decimal_text.hh"
#include "config.h"
#include "horse_race.hh"
#include "player_outfit_palettes.h"
#include "constants/animations.h"
#include "constants/characters.h"
#include "constants/portraits.h"
#include "constants/songs.h"

extern HorseRaceStatRange const gHorseRaceStatRanges[HORSE_RACE_RANGE_COUNT] = {
    { 0  , 250, 0, 250 },
    { 0  , 90 , 0, 250 },
    { 150, 250, 0, 250 },
    { 100, 149, 0, 250 },
    { 0  , 70 , 0, 250 },
    { 100, 250, 0, 250 },
    { 0  , 250, 0, 250 },
};

#include "game_state_types.hh"
#include "horse.hh"
#include "hardware_blend.hh"
#include "hardware_blend_owner.hh"
#include "hardware_input.hh"
#include <stdlib.h>
#include "obj_palette_collection.hh"
#include "new_game_name_input.hh"

#include "hardware_display_state.hh"
#include "hardware_dma_queue.hh"
#include "hardware_sprite_buffer.hh"
#include "ui_text_rows.hh"
#include "ui_text_window_border.hh"
#include "compression.hh"
#include "gbaio.h"

// Text and tables follow their original read-only order.
#include FOMT_TEXT_INCLUDE(horse_race_1.cc)

extern u8 const gHorseRaceContestantBoostProbabilities[][HORSE_RACE_BOOST_PROBABILITY_COUNT] = {
    { 70 , 80 , 40 , 90  },
    { 30 , 20 , 40 , 40  },
    { 20 , 20 , 20 , 20  },
    { 100, 100, 100, 100 },
    { 30 , 40 , 40 , 40  },
    { 0  , 100, 0  , 0   },
    { 70 , 90 , 90 , 70  },
    { 20 , 30 , 30 , 50  },
    { 10 , 50 , 70 , 20  },
    { 40 , 70 , 50 , 50  },
    { 30 , 60 , 40 , 70  },
    { 40 , 50 , 30 , 30  },
    { 100, 0  , 0  , 0   },
    { 60 , 70 , 60 , 70  },
    { 10 , 40 , 20 , 20  },
    { 0  , 60 , 60 , 0   },
    { 20 , 30 , 50 , 30  },
    { 40 , 0  , 30 , 40  },
    { 0  , 50 , 0  , 50  },
    { 0  , 0  , 0  , 0   },
    { 50 , 50 , 50 , 50  },
    { 60 , 50 , 40 , 50  },
    { 10 , 20 , 30 , 40  },
    { 40 , 20 , 40 , 30  },
    { 0  , 30 , 10 , 20  },
    { 0  , 0  , 100, 0   },
    { 30 , 20 , 0  , 90  },
    { 0  , 0  , 0  , 100 },
    { 50 , 20 , 60 , 10  },
    { 10 , 30 , 20 , 50  },
    { 20 , 40 , 20 , 40  },
    { 30 , 30 , 40 , 20  },
    { 90 , 0  , 0  , 60  },
    { 70 , 20 , 40 , 30  },
    { 30 , 50 , 40 , 20  },
    { 50 , 0  , 50 , 0   },
    { 20 , 70 , 40 , 30  },
    { 20 , 10 , 40 , 50  },
    { 30 , 40 , 40 , 20  },
    { 60 , 10 , 40 , 80  },
};

#include FOMT_TEXT_INCLUDE(horse_race_2.cc)

char const * const gHorseRaceTicketControls[] = {
    gText_HorseRace_TicketControls_DPadUpDown,
    gText_HorseRace_TicketControls_SelectHorse,
    gText_HorseRace_TicketControls_DPadLeftRight,
    gText_HorseRace_TicketControls_ChangeQuantity,
    gText_HorseRace_TicketControls_LRButtons,
    gText_HorseRace_TicketControls_ChangeQuantityByTen,
    gText_HorseRace_TicketControls_ChangeQuantityByTen_2,
    gText_HorseRace_TicketControls_MoveCursorToConfirm,
    gText_HorseRace_TicketControls_Buy,
    gText_HorseRace_TicketControls_Cancel,
    nullptr,
};

extern "C" void PrepareHorseRaceEntries(HorseRaceSaveData * state, bool compete, u32 year)
{
    state->round_index = 0;
    state->player_horse_entered = compete;
    for (i32 index = 0; index < HORSE_RACE_ENTRANT_COUNT; ++index)
        state->contestant_name_ids[index] = HORSE_RACE_EMPTY_NAME_ID;
    for (i32 index = 0; index < HORSE_RACE_ENTRANT_COUNT; ++index)
    {
        bool duplicate;
        do
        {
            state->contestant_name_ids[index] = (rand() >> 8) % ANIMAL_FESTIVAL_LIVESTOCK_CONTESTANT_NAME_COUNT;
            duplicate = false;
            for (i32 other = 0; other < HORSE_RACE_ENTRANT_COUNT; ++other)
                if (index != other && state->contestant_name_ids[other] == state->contestant_name_ids[index])
                    duplicate = true;
        } while (duplicate);
    }
    GenerateHorseRaceRoundEntries(state, year);
}

extern "C" void AdvanceHorseRaceRound(HorseRaceSaveData * state, u32 year)
{
    ++state->round_index;
    GenerateHorseRaceRoundEntries(state, year);
}

extern "C" bool AreHorseRacesComplete(HorseRaceSaveData * state)
{
    return state->round_index == HORSE_RACE_ROUND_COUNT;
}

extern "C" void GenerateHorseRaceRoundEntries(HorseRaceSaveData * state, u32 year)
{
    bool player_round = state->round_index == HORSE_RACE_PLAYER_ROUND_INDEX
        ? state->player_horse_entered : false;
    HorseRaceSavedEntry * entry = state->entries;
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index, ++entry)
    {
        i32 range;
        if (!player_round)
            range = index;
        else
        {
            switch (year)
            {
            case 1:
            case 3:
                range = index;
                break;
            case 2:
                range = HORSE_RACE_RANGE_YEAR_2;
                break;
            case 4:
                range = HORSE_RACE_RANGE_YEAR_4;
                break;
            default:
                range = HORSE_RACE_RANGE_OTHER_YEARS;
                break;
            }
        }
        i32 minimum = gHorseRaceStatRanges[range].adequacy_minimum;
        i32 limit = gHorseRaceStatRanges[range].adequacy_limit;
        entry->adequacy = rand() % (limit - minimum) + minimum;
        minimum = gHorseRaceStatRanges[range].affection_minimum;
        limit = gHorseRaceStatRanges[range].affection_limit;
        entry->affection = rand() % (limit - minimum) + minimum;
        entry->contestant_name_id = state->contestant_name_ids[state->round_index * HORSE_RACE_RUNNER_COUNT + index];
        i32 remaining = 250 - entry->adequacy;
        i32 odds = remaining * remaining / 1000;
        i32 random_odds = rand();
        random_odds &= 3;
        ++random_odds;
        odds += random_odds;
        entry->odds = odds;
    }
}

HorseRaceCore::HorseRaceCore(GameStateSaveImage * image, bool player_competes)
    : HardwareContext(HardwareInputRepeatParameters(30, 1)), save(image), talk_window_mode(0),
      ui_state(::operator new(sizeof(UiStateOwner)), 0, talk_window_mode),
      music_1(1),
      music_0(0),
      music_2(2),
      lane_marker_archive(&gHorseRaceLaneMarkerArchive), track_dust_archive(&gHorseRaceTrackDustArchive),
      stamina_archive(&gHorseRaceStaminaIndicatorArchive), ticket_marker_archive(&gHorseRaceTicketEntryMarkerArchive),
      pause_banner_archive(&gMinigamePauseBannerArchive), runner_dust_archive(&gMinigameDustPuffArchive),
      boost_overlay_archive(&gHorseRaceBoostOverlayArchive), cursor_archive(&gUiHandCursorArchive),
      actor_archive(&gActorIndexedResourceArchive),
      lane_marker(&lane_marker_archive, 0),
      runner_sprite_1(&actor_archive, ANIMATION_HORSE_RACE_RUNNER_1_START),
      runner_sprite_2(&actor_archive, ANIMATION_HORSE_RACE_RUNNER_2_START),
      runner_sprite_3(&actor_archive, ANIMATION_HORSE_RACE_RUNNER_3_START),
      runner_sprite_4(&actor_archive, ANIMATION_HORSE_RACE_RUNNER_4_START),
      player_runner_sprite(&actor_archive, ANIMATION_HORSE_RACE_PLAYER_START),
      stamina_indicator(&stamina_archive, 0),
      ticket_entry_marker(&ticket_marker_archive, 0),
      runner_effect_1(&runner_dust_archive, 0),
      runner_effect_2(&runner_dust_archive, 0),
      runner_effect_3(&runner_dust_archive, 0),
      runner_effect_4(&runner_dust_archive, 0),
      boost_overlay_1(&boost_overlay_archive, 0),
      boost_overlay_2(&boost_overlay_archive, 0),
      boost_overlay_3(&boost_overlay_archive, 0),
      boost_overlay_4(&boost_overlay_archive, 0),
      ticket_cursor(&cursor_archive, 0),
      runner_shadow_sprite(&actor_archive, ANIMATION_SHADOW_LIVESTOCK),
      lane_marker_tiles(4), lane_marker_palette(false),
      track_dust_tiles(4), dust_and_shadow_palette(false),
      stamina_indicator_tiles(5), stamina_indicator_palette(false),
      pause_banner_tiles(6), pause_banner_palette(false),
      ticket_entry_marker_tiles(4), ticket_entry_marker_palette(),
      ticket_glyph_tiles(7), ticket_glyph_palette(), ticket_icon_palette(),
      runner_dust_tiles(4), boost_overlay_tiles(4), runner_effect_palette(false),
      ticket_cursor_tiles(2), ticket_cursor_palette(),
      runner_shadow_tiles(3)
{
    HorseRaceTextVariables & variables = text_variables;
    variables.contestant_name_ids[0] = 0;
    variables.contestant_name_ids[1] = 0;
    variables.contestant_name_ids[2] = 0;
    variables.contestant_name_ids[3] = 0;
    variables.round_number = 0;
    variables.player_horse_name = nullptr;
    if (AreHorseRacesComplete(&save->horse_race))
        PrepareHorseRaceEntries(&save->horse_race, false, 1);
    compete = player_competes;
    u32 const balance = save->money_account.balance;
    money = balance;
    money_after_tickets = balance;
    medals = save->horse_race.medals;
    if (medals > HORSE_RACE_MEDAL_LIMIT)
        medals = HORSE_RACE_MEDAL_LIMIT;
    player_stamina_level = 0;
    payout_remaining = 0;
    total_tickets = 0;
    round = save->horse_race.round_index;
    if (round == HORSE_RACE_PLAYER_ROUND_INDEX)
        player_competes_this_round = save->horse_race.player_horse_entered;
    else
        player_competes_this_round = false;
    pause_flags = 0;
    showing_controls = false;
    phase = HORSE_RACE_PHASE_TICKET_FADE_IN;
    dialogue_state = HORSE_RACE_DIALOGUE_CLOSED;
    player_horse = save->farm.GetHorse();
}

SceneTransitionOwner HorseRaceCore::Run()
{
    EnableHardwareForcedBlank(this);
    WriteHardwareDisplayRegister(*GetHardwareDisplayState(&this->state),
        REG_BASE + REG_OFFSET_BLDCNT, BLDCNT_TGT1_ALL);
    HardwareBlendOwner blend(new HardwareBlendObject(
        GetHardwareDisplayState(&this->state)));
    ui_state->ShowPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
    {
        runners[index].contestant_name_id = save->horse_race.entries[index].contestant_name_id;
        runners[index].adequacy = save->horse_race.entries[index].adequacy;
        runners[index].affection = save->horse_race.entries[index].affection;
        runners[index].odds = save->horse_race.entries[index].odds;
        runners[index].ticket_count = 0;
    }
    InitializeHorseRaceRunners(this);
    save->horse_race.race_cancelled = false;
    save->horse_race.player_horse_won = false;
    if (compete)
        phase = HORSE_RACE_PHASE_TRACK_FADE_IN;
    else
    {
        InitializeHorseRaceTicketGraphics(this);
        RenderHorseRaceTicketPurchaseScreen(this, false);
        LoadHorseRaceTicketControls(this);
        {
            HardwareBlendObject & fade = *blend.object;
            i16 step = BLEND_STEP_NORMAL;
            fade.blend.Begin(step, BLEND_MODE_LIGHTEN, 1);
        }
        GetHardwareCommandList(&this->state)->Append(blend.object);
    }
    while (phase != HORSE_RACE_PHASE_TRACK_FADE_IN)
    {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        switch (phase)
        {
        case HORSE_RACE_PHASE_TICKET_FADE_IN:
            if (!blend.IsQueued())
            {
                selected_ticket = 0;
                ++phase;
            }
            break;
        case HORSE_RACE_PHASE_SELECT_TICKETS:
            if (!showing_controls)
            {
                if (static_cast<u8>(GetHardwareHeldKeys(&this->state) & SELECT_BUTTON))
                {
                    WriteHardwareDisplayRegister(GetHardwareDisplayState(&this->state)->registers.control.dispcnt,
                        DISPCNT_OBJ_1D_MAP | DISPCNT_BG2_ON | DISPCNT_BG3_ON);
                    WriteHardwareDisplayRegister(GetHardwareDisplayState(&this->state)->registers.background_control[2],
                        BGCNT_PRIORITY(1) | BGCNT_CHARBASE(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(31));
                    showing_controls = true;
                    break;
                }
            }
            else
            {
                if (!(static_cast<u8>(GetHardwareHeldKeys(&this->state) & SELECT_BUTTON)))
                {
                    WriteHardwareDisplayRegister(GetHardwareDisplayState(&this->state)->registers.control.dispcnt,
                        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
                    WriteHardwareDisplayRegister(GetHardwareDisplayState(&this->state)->registers.background_control[2],
                        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29));
                    showing_controls = false;
                }
                break;
            }
            if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & DPAD_UP))
            {
                selected_ticket = selected_ticket > 0 ? selected_ticket - 1 : HORSE_RACE_TICKET_CONFIRM;
                music_2.Start(AUDIO_SFX_MENU_CURSOR);
            }
            else if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & DPAD_DOWN))
            {
                selected_ticket = selected_ticket < HORSE_RACE_TICKET_CONFIRM ? selected_ticket + 1 : 0;
                music_2.Start(AUDIO_SFX_MENU_CURSOR);
            }
            if (selected_ticket != HORSE_RACE_TICKET_CONFIRM)
            {
                i32 delta = 0;
                if (static_cast<u8>(GetHardwareRepeatedKeys(&this->state) & DPAD_RIGHT))
                    delta = 1;
                else if (static_cast<u8>(GetHardwareRepeatedKeys(&this->state) & DPAD_LEFT))
                    delta = -1;
                else if (HardwareKeySnapshot::ShoulderBits(
                    GetHardwareRepeatedKeys(&this->state), R_BUTTON))
                    delta = 10;
                else if (HardwareKeySnapshot::ShoulderBits(
                    GetHardwareRepeatedKeys(&this->state), L_BUTTON))
                    delta = -10;
                if (delta)
                {
                    AdjustHorseRaceTicketQuantity(this, delta);
                    music_2.Start(AUDIO_SFX_MENU_CURSOR);
                    break;
                }
            }
            if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & B_BUTTON))
            {
                music_2.Start(AUDIO_SFX_MENU_CANCEL);
                dialogue_state = HORSE_RACE_DIALOGUE_OPEN;
                phase = HORSE_RACE_PHASE_CONFIRM_CANCEL;
            }
            else
            {
                bool confirm = static_cast<u8>(GetHardwarePressedKeys(&this->state) & START_BUTTON)
                    || (static_cast<u8>(GetHardwarePressedKeys(&this->state) & A_BUTTON)
                        && selected_ticket == HORSE_RACE_TICKET_CONFIRM);
                if (confirm)
                {
                    music_2.Start(AUDIO_SFX_MENU_CONFIRM);
                    total_tickets = 0;
                    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
                        total_tickets += runners[index].ticket_count;
                    if (total_tickets > 0)
                    {
                        dialogue_state = HORSE_RACE_DIALOGUE_OPEN;
                        phase = HORSE_RACE_PHASE_CONFIRM_PURCHASE;
                    }
                    else
                    {
                        dialogue_state = HORSE_RACE_DIALOGUE_OPEN;
                        phase = HORSE_RACE_PHASE_CONFIRM_CANCEL;
                    }
                }
            }
            break;
        case HORSE_RACE_PHASE_CONFIRM_CANCEL:
        case HORSE_RACE_PHASE_CANCEL_ACCEPTED:
        case HORSE_RACE_PHASE_CANCEL_DECLINED:
            UpdateHorseRaceDialogue(this);
            if (dialogue_state == HORSE_RACE_DIALOGUE_CLOSED)
            {
                if (dialogue_choice == 0)
                    phase = HORSE_RACE_PHASE_START_CANCEL_FADE;
                else
                {
                    phase = HORSE_RACE_PHASE_SELECT_TICKETS;
                    LoadHorseRaceTicketControls(this);
                }
            }
            break;
        case HORSE_RACE_PHASE_CONFIRM_PURCHASE:
        case HORSE_RACE_PHASE_PURCHASE_ACCEPTED:
        case HORSE_RACE_PHASE_PURCHASE_DECLINED:
            UpdateHorseRaceDialogue(this);
            if (dialogue_state == HORSE_RACE_DIALOGUE_CLOSED)
            {
                if (dialogue_choice == 0)
                    phase = HORSE_RACE_PHASE_START_PURCHASE_FADE;
                else
                {
                    phase = HORSE_RACE_PHASE_SELECT_TICKETS;
                    LoadHorseRaceTicketControls(this);
                }
            }
            break;
        case HORSE_RACE_PHASE_START_CANCEL_FADE:
        case HORSE_RACE_PHASE_START_PURCHASE_FADE:
            {
                HardwareBlendObject & fade = *blend.object;
                i16 step = BLEND_STEP_NORMAL;
                fade.blend.End(step, BLEND_MODE_LIGHTEN, 1);
            }
            GetHardwareCommandList(&this->state)->Append(blend.object);
            ++phase;
            break;
        case HORSE_RACE_PHASE_PAY_FOR_TICKETS:
            if (!blend.IsQueued())
            {
                SubtractMoneyFromAccount(&save->money_account, total_tickets * HORSE_RACE_TICKET_PRICE);
                money -= total_tickets * HORSE_RACE_TICKET_PRICE;
                phase = HORSE_RACE_PHASE_TRACK_FADE_IN;
            }
            break;
        case HORSE_RACE_PHASE_WAIT_CANCEL_FADE:
            if (!blend.IsQueued())
            {
                save->horse_race.race_cancelled = true;
                return SceneTransitionOwner();
            }
            break;
        }
        BuildHorseRaceTicketGlyphs(this, false);
        RenderHorseRaceTicketSprites(this);
    }
    EnableHardwareForcedBlank(this);
    ticket_entry_marker_palette.Clear();
    ticket_glyph_palette.Clear();
    ticket_icon_palette.Clear();
    ticket_cursor_palette.Clear();
    lane_marker_palette.Reset();
    dust_and_shadow_palette.Reset();
    stamina_indicator_palette.Reset();
    pause_banner_palette.Reset();
    runner_effect_palette.Reset();
    InitializeHorseRaceBackground(this);
    UpdateHorseRaceBackground(this);
    LoadHorseRaceSpriteResources(this);
    music_0.Start(AUDIO_BGM_FESTIVAL_HORSE_RACE_MINIGAME);
    {
        HardwareBlendObject & fade = *blend.object;
        i16 step = BLEND_STEP_NORMAL;
        fade.blend.Begin(step, BLEND_MODE_LIGHTEN, 1);
    }
    GetHardwareCommandList(&this->state)->Append(blend.object);
    while (phase != HORSE_RACE_PHASE_PAYOUT_FADE_IN)
    {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        bool toggle_pause = false;
        if ((static_cast<u8>(GetHardwarePressedKeys(&this->state) & START_BUTTON))
            && (pause_flags & HORSE_RACE_PAUSE_ENABLED))
            toggle_pause = true;
        if (toggle_pause)
        {
            pause_flags ^= HORSE_RACE_PAUSED;
            if (pause_flags & HORSE_RACE_PAUSED)
                music_2.Start(AUDIO_SFX_ATTENTION_CHIME);
        }
        if (pause_flags & HORSE_RACE_PAUSED)
        {
            RenderHorseRaceSprites(this);
            continue;
        }
        switch (phase)
        {
        case HORSE_RACE_PHASE_TRACK_FADE_IN:
            if (!blend.IsQueued())
            {
                dialogue_state = HORSE_RACE_DIALOGUE_OPEN;
                if (!player_competes_this_round)
                {
                    HideUiWindowPortrait(ui_state.Get());
                    phase = HORSE_RACE_PHASE_ANNOUNCE_START;
                }
                else
                {
                    ui_state->ShowPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                    ++phase;
                }
            }
            break;
        case HORSE_RACE_PHASE_OFFER_EXPLANATION:
        case HORSE_RACE_PHASE_EXPLAIN_BASICS:
        case HORSE_RACE_PHASE_EXPLAIN_GREEN_STAMINA:
        case HORSE_RACE_PHASE_EXPLAIN_YELLOW_STAMINA:
        case HORSE_RACE_PHASE_EXPLAIN_RED_STAMINA:
        case HORSE_RACE_PHASE_EXPLAIN_RECOVERY:
        case HORSE_RACE_PHASE_CONFIRM_EXPLANATION:
        case HORSE_RACE_PHASE_READY_TO_RACE:
            UpdateHorseRaceDialogue(this);
            if (dialogue_state == HORSE_RACE_DIALOGUE_CLOSED)
            {
                dialogue_state = HORSE_RACE_DIALOGUE_OPEN;
                HideUiWindowPortrait(ui_state.Get());
                ++phase;
            }
            break;
        case HORSE_RACE_PHASE_ANNOUNCE_START:
            text_variables.contestant_name_ids[0] = runners[0].contestant_name_id;
            text_variables.contestant_name_ids[1] = runners[1].contestant_name_id;
            text_variables.contestant_name_ids[2] = runners[2].contestant_name_id;
            text_variables.contestant_name_ids[3] = runners[3].contestant_name_id;
            text_variables.player_horse_name = player_horse->GetName();
            UpdateHorseRaceDialogue(this);
            if (dialogue_state == HORSE_RACE_DIALOGUE_CLOSED)
            {
                ++phase;
                timer = 120;
                pause_flags |= HORSE_RACE_PAUSE_ENABLED;
            }
            break;
        case HORSE_RACE_PHASE_COUNTDOWN:
            if (--timer <= 0)
            {
                ResolveIndexedResourceHandle(&runner_sprite_1.resource, ANIMATION_HORSE_RACE_RUNNER_1_RUN);
                ResolveIndexedResourceHandle(&runner_sprite_2.resource, ANIMATION_HORSE_RACE_RUNNER_2_RUN);
                ResolveIndexedResourceHandle(&runner_sprite_3.resource, ANIMATION_HORSE_RACE_RUNNER_3_RUN);
                ResolveIndexedResourceHandle(&runner_sprite_4.resource, ANIMATION_HORSE_RACE_RUNNER_4_RUN);
                ResolveIndexedResourceHandle(&player_runner_sprite.resource, ANIMATION_HORSE_RACE_PLAYER_RUN);
                finish_count = 0;
                for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(finishing_order)); ++index)
                    finishing_order[index] = index;
                music_2.Start(AUDIO_SFX_HORSE_RACE_START);
                ++phase;
            }
            break;
        case HORSE_RACE_PHASE_RUNNING:
            if (UpdateHorseRaceRunners(this) >= HORSE_RACE_RUNNER_COUNT)
            {
                timer = 120;
                ++phase;
            }
            UpdateHorseRaceBackground(this);
            break;
        case HORSE_RACE_PHASE_FINISH_DELAY:
            if (--timer <= 0)
            {
                if (player_competes_this_round == 1 && finishing_order[0] == HORSE_RACE_PLAYER_RUNNER_INDEX)
                {
                    save->horse_race.player_horse_won = true;
                    player_horse->SetFestivalWinner();
                }
                pause_flags &= ~HORSE_RACE_PAUSE_ENABLED;
                dialogue_state = HORSE_RACE_DIALOGUE_OPEN;
                ++phase;
            }
            break;
        case HORSE_RACE_PHASE_SHOW_RESULTS:
            text_variables.contestant_name_ids[0] = runners[finishing_order[0]].contestant_name_id;
            text_variables.contestant_name_ids[1] = runners[finishing_order[1]].contestant_name_id;
            text_variables.contestant_name_ids[2] = runners[finishing_order[2]].contestant_name_id;
            text_variables.contestant_name_ids[3] = runners[finishing_order[3]].contestant_name_id;
            UpdateHorseRaceDialogue(this);
            if (dialogue_state == HORSE_RACE_DIALOGUE_CLOSED)
                ++phase;
            break;
        case HORSE_RACE_PHASE_START_TRACK_FADE:
            {
                HardwareBlendObject & fade = *blend.object;
                i16 step = BLEND_STEP_NORMAL;
                fade.blend.End(step, BLEND_MODE_LIGHTEN, 1);
            }
            GetHardwareCommandList(&this->state)->Append(blend.object);
            ++phase;
            break;
        case HORSE_RACE_PHASE_WAIT_TRACK_FADE:
            if (!blend.IsQueued())
                ++phase;
            break;
        }
        RenderHorseRaceSprites(this);
    }
    EnableHardwareForcedBlank(this);
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
    {
        contestant_tiles[index].palettes[0].Clear();
        contestant_tiles[index].palettes[1].Clear();
    }
    ticket_entry_marker_palette.Reset();
    ticket_glyph_palette.Reset();
    ticket_icon_palette.Reset();
    selected_ticket = -1;
    InitializeHorseRaceTicketGraphics(this);
    RenderHorseRaceTicketPurchaseScreen(this, true);
    payout_remaining = runners[finishing_order[0]].ticket_count * runners[finishing_order[0]].odds;
    {
        HardwareBlendObject & fade = *blend.object;
        i16 step = BLEND_STEP_NORMAL;
        fade.blend.Begin(step, BLEND_MODE_LIGHTEN, 1);
    }
    GetHardwareCommandList(&this->state)->Append(blend.object);
    while (phase != HORSE_RACE_PHASE_DONE)
    {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&this->state);
        switch (phase)
        {
        case HORSE_RACE_PHASE_PAYOUT_FADE_IN:
            if (!blend.IsQueued())
            {
                HideUiWindowPortrait(ui_state.Get());
                dialogue_state = HORSE_RACE_DIALOGUE_OPEN;
                ++phase;
            }
            break;
        case HORSE_RACE_PHASE_ANNOUNCE_PAYOUT:
            text_variables.round_number = round + 1;
            UpdateHorseRaceDialogue(this);
            if (dialogue_state == HORSE_RACE_DIALOGUE_CLOSED)
            {
                payout_delay = 8;
                total_tickets = 0;
                timer = 60;
                ++phase;
            }
            break;
        case HORSE_RACE_PHASE_AWARD_MEDALS:
            if (static_cast<u8>(GetHardwarePressedKeys(&this->state) & A_BUTTON))
            {
                payout_delay = 0;
                if (timer == 0)
                {
                    medals += payout_remaining;
                    if (medals > HORSE_RACE_MEDAL_LIMIT)
                        medals = HORSE_RACE_MEDAL_LIMIT;
                    payout_remaining = 0;
                    music_2.Start(AUDIO_SFX_HORSE_RACE_MEDAL_PAYOUT);
                }
            }
            if (timer > 0)
                --timer;
            else if (payout_remaining > 0)
            {
                music_2.Start(AUDIO_SFX_HORSE_RACE_MEDAL_PAYOUT);
                --payout_remaining;
                ++medals;
                if (medals > HORSE_RACE_MEDAL_LIMIT)
                    medals = HORSE_RACE_MEDAL_LIMIT;
                ++total_tickets;
                if (total_tickets % 5 == 0 && payout_delay > 0)
                    --payout_delay;
                timer = payout_delay;
            }
            else
            {
                save->horse_race.medals = medals;
                timer = 30;
                ++phase;
            }
            break;
        case HORSE_RACE_PHASE_PREPARE_EXCHANGE:
            // Preserve the native signed countdown branch, including its > 0 test.
            if (--timer > 0)
            {
                ui_state->ShowPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                dialogue_state = HORSE_RACE_DIALOGUE_OPEN;
                ++phase;
            }
            break;
        case HORSE_RACE_PHASE_EXPLAIN_EXCHANGE:
            UpdateHorseRaceDialogue(this);
            if (dialogue_state == HORSE_RACE_DIALOGUE_CLOSED
                && (static_cast<u8>(GetHardwarePressedKeys(&this->state) & A_BUTTON)))
                ++phase;
            break;
        case HORSE_RACE_PHASE_START_EXIT_FADE:
            {
                HardwareBlendObject & fade = *blend.object;
                i16 step = BLEND_STEP_NORMAL;
                fade.blend.End(step, BLEND_MODE_LIGHTEN, 1);
            }
            GetHardwareCommandList(&this->state)->Append(blend.object);
            ++phase;
            break;
        case HORSE_RACE_PHASE_WAIT_EXIT_FADE:
            if (!blend.IsQueued())
            {
                ++phase;
                AdvanceHorseRaceRound(&save->horse_race, 1);
            }
            break;
        case HORSE_RACE_PHASE_DONE:
            break;
        }
        BuildHorseRaceTicketGlyphs(this, true);
        RenderHorseRaceTicketSprites(this);
    }
    return SceneTransitionOwner();
}

extern "C" i32 AdjustHorseRaceTicketQuantity(HorseRaceCore * core, i32 delta)
{
    core->total_tickets = 0;
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
        if (index != core->selected_ticket)
            core->total_tickets += core->runners[index].ticket_count;
    i32 maximum = (core->money - core->total_tickets * HORSE_RACE_TICKET_PRICE) / HORSE_RACE_TICKET_PRICE;
    if (maximum > HORSE_RACE_TICKET_LIMIT)
        maximum = HORSE_RACE_TICKET_LIMIT;
    i16 quantity = core->runners[core->selected_ticket].ticket_count;
    if (quantity == maximum && delta > 0)
        quantity = 0;
    else if (quantity == 0 && delta < 0)
        quantity = maximum;
    else
    {
        quantity += delta;
        if (quantity > maximum)
            quantity = maximum;
        if (quantity < 0)
            quantity = 0;
    }
    core->runners[core->selected_ticket].ticket_count = quantity;
    core->total_tickets += quantity;
    core->money_after_tickets = core->money - core->total_tickets * HORSE_RACE_TICKET_PRICE;
    return quantity;
}

extern "C" void UpdateHorseRaceDialogue(HorseRaceCore * core)
{
    UiStateOwner * ui = core->ui_state.Get();
    HardwareCoreState * state = GetHardwareCoreState(&core->state);
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&core->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&core->state);
    HardwareLinkedList * commands = GetHardwareCommandList(&core->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&core->state);
    HardwareMusicPlayerSlot * music = &core->music_1;
    switch (ui->Update(&state->input, sprites, display, commands, interrupts, music))
    {
    case UI_WINDOW_HIDDEN:
        if (core->dialogue_state == HORSE_RACE_DIALOGUE_OPEN)
        {
            OpenUiWindow(core->ui_state.Get());
            core->dialogue_state = HORSE_RACE_DIALOGUE_SHOW_MESSAGE;
        }
        else
            core->dialogue_state = HORSE_RACE_DIALOGUE_CLOSED;
        break;
    case UI_WINDOW_OPENING:
    case UI_WINDOW_CLOSING:
        break;
    case UI_WINDOW_READY:
        if (core->dialogue_state == HORSE_RACE_DIALOGUE_WAIT_FOR_DISMISSAL)
        {
            CloseUiWindow(core->ui_state.Get());
            core->dialogue_state = HORSE_RACE_DIALOGUE_CLOSING;
        }
        else if (core->dialogue_state == HORSE_RACE_DIALOGUE_WAIT_FOR_CHOICE)
        {
            u32 choice = core->ui_state->GetChoiceResult();
            core->dialogue_state = HORSE_RACE_DIALOGUE_SHOW_MESSAGE;
            switch (core->phase)
            {
            case HORSE_RACE_PHASE_CONFIRM_CANCEL:
                if (choice == CHOICE_OPTION_1)
                {
                    core->dialogue_choice = 0;
                    core->phase = HORSE_RACE_PHASE_CANCEL_ACCEPTED;
                }
                else if (choice == CHOICE_OPTION_2)
                {
                    core->dialogue_choice = 1;
                    core->phase = HORSE_RACE_PHASE_CANCEL_DECLINED;
                }
                break;
            case HORSE_RACE_PHASE_CONFIRM_PURCHASE:
                if (choice == CHOICE_OPTION_1)
                {
                    core->dialogue_choice = 0;
                    core->phase = HORSE_RACE_PHASE_PURCHASE_ACCEPTED;
                }
                else if (choice == CHOICE_OPTION_2)
                {
                    core->dialogue_choice = 1;
                    core->phase = HORSE_RACE_PHASE_PURCHASE_DECLINED;
                }
                break;
            case HORSE_RACE_PHASE_OFFER_EXPLANATION:
                if (choice == CHOICE_OPTION_1)
                    core->phase = HORSE_RACE_PHASE_EXPLAIN_BASICS;
                else if (choice == CHOICE_OPTION_2)
                    core->phase = HORSE_RACE_PHASE_READY_TO_RACE;
                break;
            case HORSE_RACE_PHASE_CONFIRM_EXPLANATION:
                if (choice == CHOICE_OPTION_1)
                    core->phase = HORSE_RACE_PHASE_READY_TO_RACE;
                else if (choice == CHOICE_OPTION_2)
                    core->phase = HORSE_RACE_PHASE_EXPLAIN_BASICS;
                break;
            }
        }
        else if (core->dialogue_state == HORSE_RACE_DIALOGUE_SHOW_MESSAGE)
        {
            core->dialogue_state = HORSE_RACE_DIALOGUE_WAIT_FOR_DISMISSAL;
            switch (core->phase)
            {
            case HORSE_RACE_PHASE_CONFIRM_CANCEL:
                ShowUiTwoChoicePrompt(core->ui_state.Get(), gText_HorseRace_BuyTicketDeclined,
#if defined(REGION_JP) && !defined(UNIFY_REGIONS)
                    gText_HorseRace_Yes, gText_HorseRace_No, &core->text_variables);
#elif defined(UNIFY_REGIONS) || defined(REGION_US)
                    gText_HorseRace_DeclineBet, gText_HorseRace_AcceptBet, &core->text_variables);
#endif
                core->dialogue_state = HORSE_RACE_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case HORSE_RACE_PHASE_CANCEL_ACCEPTED:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_ComeAgain, &core->text_variables);
                break;
            case HORSE_RACE_PHASE_CANCEL_DECLINED:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_TakeYourTime, &core->text_variables);
                break;
            case HORSE_RACE_PHASE_CONFIRM_PURCHASE:
                ShowUiTwoChoicePrompt(core->ui_state.Get(), gText_HorseRace_TicketPurchaseConfirmation,
                    gText_HorseRace_Yes, gText_HorseRace_No, &core->text_variables);
                core->dialogue_state = HORSE_RACE_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case HORSE_RACE_PHASE_PURCHASE_ACCEPTED:
                if (!core->player_competes_this_round)
                    SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_TicketPurchaseApproval, &core->text_variables);
                else
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_TicketPurchaseApproval_2, &core->text_variables);
#elif defined(REGION_US)
                    SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_TicketPurchaseApproval, &core->text_variables);
#endif
                break;
            case HORSE_RACE_PHASE_PURCHASE_DECLINED:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_ChangeMind, &core->text_variables);
                break;
            case HORSE_RACE_PHASE_OFFER_EXPLANATION:
                ShowUiTwoChoicePrompt(core->ui_state.Get(), gText_HorseRace_ExplanationQuestion,
                    gText_HorseRace_Yes, gText_HorseRace_No, &core->text_variables);
                core->dialogue_state = HORSE_RACE_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case HORSE_RACE_PHASE_EXPLAIN_BASICS:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_ExplanationBasics, &core->text_variables);
                core->phase = HORSE_RACE_PHASE_EXPLAIN_GREEN_STAMINA;
                core->dialogue_state = HORSE_RACE_DIALOGUE_SHOW_MESSAGE;
                break;
            case HORSE_RACE_PHASE_EXPLAIN_GREEN_STAMINA:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_ExplanationGreenStamina, &core->text_variables);
                core->phase = HORSE_RACE_PHASE_EXPLAIN_YELLOW_STAMINA;
                core->dialogue_state = HORSE_RACE_DIALOGUE_SHOW_MESSAGE;
                break;
            case HORSE_RACE_PHASE_EXPLAIN_YELLOW_STAMINA:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_ExplanationYellowStamina, &core->text_variables);
                core->runners[HORSE_RACE_PLAYER_RUNNER_INDEX].stamina = 120;
                core->phase = HORSE_RACE_PHASE_EXPLAIN_RED_STAMINA;
                core->dialogue_state = HORSE_RACE_DIALOGUE_SHOW_MESSAGE;
                break;
            case HORSE_RACE_PHASE_EXPLAIN_RED_STAMINA:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_ExplanationRedStamina, &core->text_variables);
                core->runners[HORSE_RACE_PLAYER_RUNNER_INDEX].stamina = 60;
                core->phase = HORSE_RACE_PHASE_EXPLAIN_RECOVERY;
                core->dialogue_state = HORSE_RACE_DIALOGUE_SHOW_MESSAGE;
                break;
            case HORSE_RACE_PHASE_EXPLAIN_RECOVERY:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_ExplanationStaminaRecovery, &core->text_variables);
                core->runners[HORSE_RACE_PLAYER_RUNNER_INDEX].stamina = HORSE_RACE_MAX_STAMINA;
                core->phase = HORSE_RACE_PHASE_CONFIRM_EXPLANATION;
                core->dialogue_state = HORSE_RACE_DIALOGUE_SHOW_MESSAGE;
                break;
            case HORSE_RACE_PHASE_CONFIRM_EXPLANATION:
                ShowUiTwoChoicePrompt(core->ui_state.Get(), gText_HorseRace_ExplanationUnderstoodQuestion,
                    gText_HorseRace_ExplanationUnderstood, gText_HorseRace_ExplanationRepeat,
                    &core->text_variables);
                core->dialogue_state = HORSE_RACE_DIALOGUE_WAIT_FOR_CHOICE;
                break;
            case HORSE_RACE_PHASE_READY_TO_RACE:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_StartRace, &core->text_variables);
                break;
            case HORSE_RACE_PHASE_ANNOUNCE_START:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_RaceStartAnnouncement, &core->text_variables);
                break;
            case HORSE_RACE_PHASE_SHOW_RESULTS:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_RaceResults, &core->text_variables);
                break;
            case HORSE_RACE_PHASE_ANNOUNCE_PAYOUT:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_RacePayouts, &core->text_variables);
                break;
            case HORSE_RACE_PHASE_EXPLAIN_EXCHANGE:
                SetUiWindowTextWithVariables(core->ui_state.Get(), gText_HorseRace_MedalExchangeExplanation, &core->text_variables);
                break;
            }
        }
        break;
    case UI_WINDOW_PRINTING:
    case UI_WINDOW_WAITING:
    case UI_WINDOW_CHOICES:
        break;
    }
}

extern "C" void InitializeHorseRaceTicketGraphics(HorseRaceCore * core)
{
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    group = HorseRaceSpriteGroup(core->ticket_entry_marker.resource);
    group = HorseRaceSpriteGroup(core->ticket_entry_marker.resource);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[core->ticket_entry_marker_palette.GetIndex()],
        group.palettes.GetByteCount());
    u32 tile_offset = 0;
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
    {
        ResolveIndexedResourceHandle(&core->ticket_entry_marker.resource, index);
        group = HorseRaceSpriteGroup(core->ticket_entry_marker.resource);
        CopyHardwareDma3(group.tiles.data,
            OBJ_VRAM_TILES[core->ticket_entry_marker_tiles.GetTileIndex() + tile_offset],
            group.tiles.GetByteCount());
        tile_offset += group.tiles.GetByteCount() / TILE_SIZE_4BPP;
    }
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[28], BG_SCREEN_SIZE);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[29], BG_SCREEN_SIZE);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[30], BG_SCREEN_SIZE);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(3,
        BGCNT_SIZE(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(28) | BGCNT_PRIORITY(3));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_MOSAIC | BGCNT_SCREENBASE(29) | BGCNT_PRIORITY(1));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_SIZE(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30) | BGCNT_PRIORITY(2));
    CopyHardwareDma3(gUiSharedTiles, BG_CHAR_BLOCKS[0], gUiSharedTileByteCount);
    FillHardwareDma3(0x00030003, BG_SCREEN_BLOCKS[28], BG_SCREEN_SIZE);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(3, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(3, 0);
    DrawUiTextWindowBorder(BG_SCREEN_BLOCKS[29], 0, 0, 32, 3, 0, 0);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(2, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(2, 0);
    GetHardwareDisplayState(&core->state)->SetHorizontalOffset(1, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(1, 0);
    CopyHardwareDma3(gUiSharedPalette, BG_PLTT_BANKS[0], PLTT_SIZE_4BPP);
    volatile u16 * const text_palette = BG_PLTT_BANKS[2];
    text_palette[0] = RGB(0, 31, 0);
    text_palette[1] = RGB(0, 0, 0);
    text_palette[2] = RGB(24, 16, 16);
    OBJ_PLTT_BANKS[core->ticket_glyph_palette.GetIndex()][0] = RGB(0, 31, 0);
    OBJ_PLTT_BANKS[core->ticket_glyph_palette.GetIndex()][1] = RGB(0, 0, 0);
    OBJ_PLTT_BANKS[core->ticket_glyph_palette.GetIndex()][2] = RGB(24, 16, 16);
    UiSpriteGlyphBuffer glyph;
    for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(gHorseRaceTicketCharacterCodes)); ++index)
    {
        u32 character = gHorseRaceTicketCharacterCodes[index];
#ifdef UNIFY_REGIONS
        glyph.Clear();
#endif
        glyph.DrawCharacterExt(0, 0, character, 0, 1);
        u32 tile = core->ticket_glyph_tiles.GetTileIndex() +
            index * UiMenuGlyphCell::TileCount;
        CopyHardwareDma3(glyph.tiles, OBJ_VRAM_TILES[tile], sizeof(glyph.tiles));
    }

}

static inline void * TicketBackgroundTileAddress(u32 tile_index)
{
    return BG_VRAM_TILES[tile_index];
}

extern "C" void RenderHorseRaceTicketPurchaseScreen(HorseRaceCore * core, i32 payout)
{
    if (!payout)
    {
        IndexedResourceGroupResult group = core->cursor_archive.GetGroupData(0);
        CopyHardwareDma3(group.palettes.GetData(),
            OBJ_PLTT_BANKS[core->ticket_cursor_palette.GetIndex()],
            group.palettes.GetByteCount());
        CopyHardwareDma3(group.tiles.GetData(),
            OBJ_VRAM_TILES[core->ticket_cursor_tiles.GetTileIndex()],
            group.tiles.GetByteCount());
        CopyHardwareDma3(gFarmStatusMoneyIconTiles,
            OBJ_VRAM_TILES[HORSE_RACE_TICKET_ICON_INDEX * UiMenuGlyphCell::TileCount
                + core->ticket_glyph_tiles.GetTileIndex()], 4 * TILE_SIZE_4BPP);
        CopyHardwareDma3(gFarmStatusMoneyIconPalette,
            OBJ_PLTT_BANKS[core->ticket_icon_palette.GetIndex()], PLTT_SIZE_4BPP);
    }
    else
    {
        CopyHardwareDma3(gAnimalFestivalIcon01Tiles,
            OBJ_VRAM_TILES[HORSE_RACE_TICKET_ICON_INDEX * UiMenuGlyphCell::TileCount
                + core->ticket_glyph_tiles.GetTileIndex()], 4 * TILE_SIZE_4BPP);
        CopyHardwareDma3(gAnimalFestivalIcon01Palette,
            OBJ_PLTT_BANKS[core->ticket_icon_palette.GetIndex()], PLTT_SIZE_4BPP);
    }
    UiTextTileBuffer<12> name;
    HorseRaceRunner const * runner = core->runners;
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index, ++runner)
    {
        name.Clear();
        if (runner->contestant_name_id < ANIMAL_FESTIVAL_LIVESTOCK_CONTESTANT_NAME_COUNT)
            name.DrawStringExt(0, 0, gText_AnimalFestival_LivestockContestantNames[runner->contestant_name_id], 0, 1);
        else
            name.DrawStringExt(0, 0, core->player_horse->GetName(), 0, 1);
        CopyHardwareDma3(name.tiles,
            TicketBackgroundTileAddress(HORSE_RACE_TICKET_NAME_TILE + index * name.TileCount), sizeof(name.tiles));
    }
    UiTextTileBuffer<32> label;
    label.Clear();
    label.DrawStringExt(0, 0, gText_HorseRace_TicketPurchaseTitle, 0, 1);
    CopyHardwareDma3(label.tiles, TicketBackgroundTileAddress(HORSE_RACE_TICKET_TITLE_TILE), sizeof(label.tiles));
    label.Clear();
    if (!payout)
        label.DrawStringExt(0, 0, gText_HorseRace_TicketPurchaseConfirm, 0, 1);
    else
        label.DrawStringExt(0, 0, gText_HorseRace_TicketPurchaseMedalsToWin, 0, 1);
    CopyHardwareDma3(label.tiles,
        TicketBackgroundTileAddress(HORSE_RACE_TICKET_TITLE_TILE + label.TileCount), sizeof(label.tiles));
    FillHardwareDma3(0xFFFFFFFF, core->background_tilemap.ticket, sizeof(core->background_tilemap.ticket));
    u16 first_tile = (2 << 12) + HORSE_RACE_TICKET_NAME_TILE;
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
    {
        for (i32 column = 0; column < name.TileWidth; ++column)
        {
            core->background_tilemap.ticket[index * 2 + 6][4 + column] = first_tile + column;
            core->background_tilemap.ticket[index * 2 + 7][4 + column] = first_tile + name.TileWidth + column;
        }
        first_tile += name.TileCount;
    }
    for (i32 index = 0; index < label.TileCount; ++index)
    {
        core->background_tilemap.ticket[index / 32 + 4][index % 32] = (2 << 12) + HORSE_RACE_TICKET_TITLE_TILE + index;
        core->background_tilemap.ticket[index / 32 + 15][index % 32] =
            (2 << 12) + HORSE_RACE_TICKET_TITLE_TILE + label.TileCount + index;
    }
    CopyHardwareDma3(core->background_tilemap.ticket, BG_SCREEN_BLOCKS[30], sizeof(core->background_tilemap.ticket));
}

extern "C" void LoadHorseRaceTicketControls(HorseRaceCore * core)
{
    FillHardwareDma3(0, BG_CHAR_BLOCKS[2], 0x2C00);
    FillHardwareDma3(0, BG_SCREEN_BLOCKS[31], BG_SCREEN_SIZE);
    u16 (*tilemap)[32] = BG_VRAM_DATA->screen_rows[31];
    for (u32 row = 0; row < 22; ++row)
        for (u32 column = 0; column < 32; ++column)
            tilemap[row][column] = 0x2000 + row * 32 + column;
    UiTextTileBuffer<32> line;
    for (i32 index = 0; gHorseRaceTicketControls[index]; ++index)
    {
        line.Clear();
        u32 * destination = BG_VRAM_TILES[0x8000 / TILE_SIZE_4BPP + index * line.TileCount];
        line.DrawStringExt(0, 0, gHorseRaceTicketControls[index], 0, 1);
        CopyHardwareDma3(line.TileData(), destination, line.TileBytes());
    }
}

extern "C" void BuildHorseRaceTicketGlyphs(HorseRaceCore * core, i32 payout)
{
    core->glyph_count = 0;
    if (!payout)
    {
        AppendHorseRaceGlyph(core, 16, 4, HORSE_RACE_TICKET_ICON_INDEX, 1);
        AppendHorseRaceNumber(core, 40, 4, 1, core->money_after_tickets, 10, HORSE_RACE_GOLD_UNIT);
    }
    else
    {
        for (i32 index = 0; index < HORSE_RACE_TICKET_ICON_INDEX - HORSE_RACE_BALANCE_TITLE; ++index)
            AppendHorseRaceGlyph(core, 8 + index * (UiSpriteGlyphBuffer::TileWidth * 8),
                4, HORSE_RACE_BALANCE_TITLE + index, 1);
        AppendHorseRaceNumber(core, HORSE_RACE_MEDALS_X, 4, 1, core->medals, 5, HORSE_RACE_MEDAL_UNIT);
        AppendHorseRaceNumber(core, 160, 120, 2, core->payout_remaining, 4, HORSE_RACE_MEDAL_UNIT);
        AppendHorseRaceGlyph(core, 0, 48 + core->finishing_order[0] * 16,
            HORSE_RACE_TICKET_ICON_INDEX, 2);
    }
#if defined(REGION_JP)
    AppendHorseRaceNumber(core, 16, 32, 2, core->round + 1, 1, 0);
#elif defined(REGION_US)
    AppendHorseRaceNumber(core, 32, 32, 2, core->round + 1, 1, 0);
#endif
    HorseRaceRunner * runner = core->runners;
    for (i32 index = 0; index < static_cast<i32>(ARRAY_COUNT(core->runners)); ++index, ++runner)
    {
        i32 y = 48 + index * 16;
#if defined(LANGUAGE_JP)
        AppendHorseRaceNumber(core, 136, y, 2, runner->odds, 2, HORSE_RACE_ODDS_UNIT);
#elif defined(LANGUAGE_US)
        AppendHorseRaceGlyph(core, 136, y, HORSE_RACE_ODDS_UNIT, 2);
        AppendHorseRaceNumber(core, 144, y, 2, runner->odds, 2, HORSE_RACE_MEDAL_UNIT);
#endif
        AppendHorseRaceNumber(core, 192, y, 2, runner->ticket_count, 2, HORSE_RACE_MEDAL_UNIT);
    }
}

extern "C" void AppendHorseRaceNumber(HorseRaceCore * core, i32 x, i32 y,
    u32 priority, i32 value, i32 digits, i32 suffix)
{
    i32 divisor = digits;
    i32 digit;
    if (divisor > 1)
    {
        --divisor;
        digit = 10;
        while (divisor > 1)
        {
            digit *= 10;
            --divisor;
        }
        divisor = digit;
    }
    else
        divisor = 1;
    bool started = false;
    for (; divisor > 0; divisor /= 10)
    {
        if (divisor == 1)
            started = true;
        digit = value / divisor;
        if (digit || started)
        {
            AppendHorseRaceGlyph(core, x, y, digit, priority);
            started = true;
        }
        x += MENU_DIGIT_WIDTH * 8;
        value -= digit * divisor;
    }
    if (suffix)
        AppendHorseRaceGlyph(core, x, y, suffix, priority);
}

extern "C" void AppendHorseRaceGlyph(HorseRaceCore * core, i32 x, i32 y, i32 glyph, u32 priority)
{
    core->glyphs[core->glyph_count].x = x;
    core->glyphs[core->glyph_count].y = y;
    core->glyphs[core->glyph_count].glyph_index = glyph;
    core->glyphs[core->glyph_count].priority = priority;
    ++core->glyph_count;
}

extern "C" void RenderHorseRaceTicketSprites(HorseRaceCore * core)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    if (core->selected_ticket >= 0)
    {
        UpdateIndexedResourceHandle(&core->ticket_cursor.resource);
        group = core->ticket_cursor.resource.GetGroupData();
        parameters = core->ticket_cursor.parameters;
        parameters.x = core->selected_ticket < HORSE_RACE_TICKET_CONFIRM ? 12 : 28;
        parameters.y = core->selected_ticket < HORSE_RACE_TICKET_CONFIRM ? core->selected_ticket * 16 + 56 : 128;
        parameters.tile_offset = core->ticket_cursor_tiles.GetTileIndex();
        parameters.palette_offset = core->ticket_cursor_palette.GetIndex();
        parameters.priority = 2;
        parameters.mosaic = 1;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
    }
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
    {
        ResolveIndexedResourceHandle(&core->ticket_entry_marker.resource, index);
        group = core->ticket_entry_marker.resource.GetGroupData();
        parameters.x = 16;
        parameters.y = 48 + index * 16;
        parameters.palette_offset = core->ticket_entry_marker_palette.GetIndex();
        parameters.tile_offset = core->ticket_entry_marker_tiles.GetTileIndex() + index * 4;
        parameters.priority = 2;
        parameters.mosaic = 1;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
    }
    HardwareSpriteOamRecord attributes;
    attributes.affine_mode = ST_OAM_AFFINE_NONE;
    attributes.object_mode = ST_OAM_OBJ_NORMAL;
    attributes.mosaic = 1;
    attributes.color_mode = ST_OAM_4BPP;
    attributes.shape = ST_OAM_SQUARE;
    attributes.affine_index_low = 0;
    attributes.horizontal_flip = 0;
    attributes.vertical_flip = 0;
    attributes.size = ST_OAM_SIZE_1;
    attributes.palette_bank = core->ticket_glyph_palette.GetIndex();
    attributes.affine_coefficient = 0;
    --core->glyph_count;
    while (core->glyph_count >= 0)
    {
        attributes.priority = core->glyphs[core->glyph_count].priority;
        attributes.x = core->glyphs[core->glyph_count].x;
        attributes.y = core->glyphs[core->glyph_count].y;
        attributes.tile_index = core->ticket_glyph_tiles.GetTileIndex() +
            core->glyphs[core->glyph_count].glyph_index * UiMenuGlyphCell::TileCount;
        if (core->glyphs[core->glyph_count].glyph_index != HORSE_RACE_TICKET_ICON_INDEX)
        {
            attributes.palette_bank = core->ticket_glyph_palette.GetIndex();
#if defined(LANGUAGE_US)
            attributes.shape = ST_OAM_V_RECTANGLE;
            attributes.size = ST_OAM_SIZE_0;
#endif
        }
        else
        {
            attributes.palette_bank = core->ticket_icon_palette.GetIndex();
#if defined(LANGUAGE_US)
            attributes.shape = ST_OAM_SQUARE;
            attributes.size = ST_OAM_SIZE_1;
#endif
        }
        GetHardwareSpriteBuffer(&core->state)->AppendSprite(attributes);
        --core->glyph_count;
    }
}

extern "C" void InitializeHorseRaceBackground(HorseRaceCore * core)
{
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[25], 2 * BG_SCREEN_SIZE);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[27], 2 * BG_SCREEN_SIZE);
    FillHardwareDma3(0xFFFFFFFF, BG_SCREEN_BLOCKS[29], 2 * BG_SCREEN_SIZE);
    Unpack(gUiThreeLayerBackgroundTilemap0, core->background_tilemap.race);
    Unpack(gUiThreeLayerBackgroundTilemap1, core->background_tilemap.race + 0x80);
    Unpack(gUiThreeLayerBackgroundTilemap2, core->background_tilemap.race + 0x100);
    Unpack(gUiThreeLayerBackgroundTilemap3, core->background_tilemap.race + 0x180);
    Unpack(gUiThreeLayerBackgroundTiles, BG_CHAR_BLOCKS[0]);
    CopyHardwareDma3(gUiThreeLayerBackgroundPalette, BG_PLTT_BANKS[0], BG_PLTT_SIZE);
    GetHardwareDisplayState(&core->state)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(3,
        BGCNT_SIZE(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(25) | BGCNT_PRIORITY(3));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(2,
        BGCNT_SIZE(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(27) | BGCNT_PRIORITY(2));
    GetHardwareDisplayState(&core->state)->SetBackgroundFlags(1,
        BGCNT_SIZE(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29) | BGCNT_PRIORITY(1));
    for (i32 column = 0; column < 32; ++column)
        for (i32 row = 0; row < 30; row += 6)
        {
            CopyHardwareDma3(core->background_tilemap.race + column * 6,
                BG_SCREEN_BLOCKS[25] + column * 32 + row, 6 * sizeof(u16));
            if (row != 18)
                CopyHardwareDma3(core->background_tilemap.race + 0x80 + column * 6,
                    BG_SCREEN_BLOCKS[27] + column * 32 + row, 6 * sizeof(u16));
            else
                CopyHardwareDma3(core->background_tilemap.race + 0x180 + column * 6,
                    BG_SCREEN_BLOCKS[27] + column * 32 + row, 6 * sizeof(u16));
            CopyHardwareDma3(core->background_tilemap.race + 0x100 + column * 6,
                BG_SCREEN_BLOCKS[29] + column * 32 + row, 6 * sizeof(u16));
        }
    core->background_x[0] = 1536;
    core->background_x[1] = 1536;
    core->background_x[2] = 1536;
    core->previous_background_x[0] = 0;
    core->previous_background_x[1] = 0;
    core->previous_background_x[2] = 0;
    core->background_column[0] = 0;
    core->background_column[1] = 0;
    core->background_column[2] = 0;
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(1, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(2, 0);
    GetHardwareDisplayState(&core->state)->SetVerticalOffset(3, 0);
}

extern "C" void UpdateHorseRaceBackground(HorseRaceCore * core)
{
    i32 row;
    i32 tile_x;

    GetHardwareDisplayState(&core->state)->SetBackgroundX(1, core->background_x[0]);
    GetHardwareDisplayState(&core->state)->SetBackgroundX(2, core->background_x[1]);
    GetHardwareDisplayState(&core->state)->SetBackgroundX(3, core->background_x[2]);
    if (core->previous_background_x[2] != (core->background_x[2] & 0xFFF0))
    {
        core->previous_background_x[2] = core->background_x[2] & 0xFFF0;
        if (--core->background_column[2] < 0)
            core->background_column[2] = 2;
        tile_x = ((core->previous_background_x[2] - 16) & 0x1F0) >> 3;
        for (row = 0; row < 20; ++row)
        {
            QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                core->background_tilemap.race + (row * 3 + core->background_column[2]) * 2,
                BG_SCREEN_BLOCKS[25 + (tile_x >> 5)] + row * 32 + (tile_x & 31), 2 * sizeof(u16));
        }
    }
    if (core->previous_background_x[1] != (core->background_x[1] & 0xFFF0))
    {
        core->previous_background_x[1] = core->background_x[1] & 0xFFF0;
        if (--core->background_column[1] < 0)
            core->background_column[1] = 2;
        tile_x = ((core->previous_background_x[1] - 16) & 0x1F0) >> 3;
        if (static_cast<u16>(core->previous_background_x[1] - 144) <= 47)
        {
            for (row = 3; row < 18; ++row)
            {
                QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                    core->background_tilemap.race + 0x180 + (row * 3 + core->background_column[1]) * 2,
                    BG_SCREEN_BLOCKS[27 + (tile_x >> 5)] + row * 32 + (tile_x & 31), 2 * sizeof(u16));
            }
        }
        else
        {
            for (row = 3; row < 18; ++row)
            {
                QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                    core->background_tilemap.race + 0x80 + (row * 3 + core->background_column[1]) * 2,
                    BG_SCREEN_BLOCKS[27 + (tile_x >> 5)] + row * 32 + (tile_x & 31), 2 * sizeof(u16));
            }
        }
    }
    if (core->previous_background_x[0] != (core->background_x[0] & 0xFFF0))
    {
        core->previous_background_x[0] = core->background_x[0] & 0xFFF0;
        if (--core->background_column[0] < 0)
            core->background_column[0] = 2;
        tile_x = ((core->previous_background_x[0] - 16) & 0x1F0) >> 3;
        for (row = 17; row < 20; ++row)
        {
            QueueHardwareDmaTransfer(GetHardwareDmaQueue(&core->state),
                core->background_tilemap.race + 0x100 + (row * 3 + core->background_column[0]) * 2,
                BG_SCREEN_BLOCKS[29 + (tile_x >> 5)] + row * 32 + (tile_x & 31), 2 * sizeof(u16));
        }
    }
}

extern "C" void LoadHorseRaceSpriteResources(HorseRaceCore * core)
{
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    group = HorseRaceSpriteGroup(core->lane_marker.resource);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[core->lane_marker_palette.GetIndex()],
        group.palettes.GetByteCount());
    u32 tile_offset = 0;
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
    {
        ResolveIndexedResourceHandle(&core->lane_marker.resource, index);
        group = HorseRaceSpriteGroup(core->lane_marker.resource);
        CopyHardwareDma3(group.tiles.GetData(),
            OBJ_VRAM_TILES[core->lane_marker_tiles.GetTileIndex() + tile_offset],
            group.tiles.GetByteCount());
        tile_offset += group.tiles.GetByteCount() / TILE_SIZE_4BPP;
    }
    group = HorseRaceSpriteGroup(core->runner_sprite_1.resource);
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->contestant_tiles[0].palettes[0].GetIndex()],
        group.palettes.GetByteCount() / 2);
    CopyHardwareDma3(reinterpret_cast<u8 const *>(group.palettes.data) + group.palettes.GetByteCount() / 2,
        OBJ_PLTT_BANKS[core->contestant_tiles[0].palettes[1].GetIndex()],
        group.palettes.GetByteCount() / 2);
    group = HorseRaceSpriteGroup(core->runner_sprite_2.resource);
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->contestant_tiles[1].palettes[0].GetIndex()],
        group.palettes.GetByteCount() / 2);
    CopyHardwareDma3(reinterpret_cast<u8 const *>(group.palettes.data) + group.palettes.GetByteCount() / 2,
        OBJ_PLTT_BANKS[core->contestant_tiles[1].palettes[1].GetIndex()],
        group.palettes.GetByteCount() / 2);
    if (!core->player_competes_this_round)
    {
        group = HorseRaceSpriteGroup(core->runner_sprite_3.resource);
        CopyHardwareDma3(group.palettes.data,
            OBJ_PLTT_BANKS[core->contestant_tiles[2].palettes[0].GetIndex()],
            group.palettes.GetByteCount() / 2);
        CopyHardwareDma3(reinterpret_cast<u8 const *>(group.palettes.data) + group.palettes.GetByteCount() / 2,
            OBJ_PLTT_BANKS[core->contestant_tiles[2].palettes[1].GetIndex()],
            group.palettes.GetByteCount() / 2);
    }
    else
    {
        group = HorseRaceSpriteGroup(core->player_runner_sprite.resource);
        CopyHardwareDma3(group.palettes.GetData(),
            OBJ_PLTT_BANKS[core->contestant_tiles[2].palettes[0].GetIndex()],
            group.palettes.GetByteCount() / 2);
        switch (GetFarmerOutfitColor(core->save->farmer))
        {
        case OUTFIT_COLOR_BLUE:
            CopyHardwareDma3(gPlayerOutfitBluePalette,
                OBJ_PLTT_BANKS[core->contestant_tiles[2].palettes[1].GetIndex()],
                group.palettes.GetByteCount() / 2);
            break;
        case OUTFIT_COLOR_PINK:
            CopyHardwareDma3(gPlayerOutfitPinkPalette,
                OBJ_PLTT_BANKS[core->contestant_tiles[2].palettes[1].GetIndex()],
                group.palettes.GetByteCount() / 2);
            break;
        case OUTFIT_COLOR_GREEN:
            CopyHardwareDma3(gPlayerOutfitGreenPalette,
                OBJ_PLTT_BANKS[core->contestant_tiles[2].palettes[1].GetIndex()],
                group.palettes.GetByteCount() / 2);
            break;
        case OUTFIT_COLOR_ORANGE:
            CopyHardwareDma3(gPlayerOutfitOrangePalette,
                OBJ_PLTT_BANKS[core->contestant_tiles[2].palettes[1].GetIndex()],
                group.palettes.GetByteCount() / 2);
            break;
        case OUTFIT_COLOR_WHITE:
            CopyHardwareDma3(gPlayerOutfitWhitePalette,
                OBJ_PLTT_BANKS[core->contestant_tiles[2].palettes[1].GetIndex()],
                group.palettes.GetByteCount() / 2);
            break;
        case OUTFIT_COLOR_RED:
            CopyHardwareDma3(gPlayerOutfitRedPalette,
                OBJ_PLTT_BANKS[core->contestant_tiles[2].palettes[1].GetIndex()],
                group.palettes.GetByteCount() / 2);
            break;
        }
    }
    group = HorseRaceSpriteGroup(core->runner_sprite_4.resource);
    CopyHardwareDma3(group.palettes.data,
        OBJ_PLTT_BANKS[core->contestant_tiles[3].palettes[0].GetIndex()],
        group.palettes.GetByteCount() / 2);
    CopyHardwareDma3(reinterpret_cast<u8 const *>(group.palettes.data) + group.palettes.GetByteCount() / 2,
        OBJ_PLTT_BANKS[core->contestant_tiles[3].palettes[1].GetIndex()],
        group.palettes.GetByteCount() / 2);
    group = core->track_dust_archive.GetGroupData(0);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[core->dust_and_shadow_palette.GetIndex()],
        group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[core->track_dust_tiles.GetTileIndex()],
        group.tiles.GetByteCount());
    group = core->track_dust_archive.GetGroupData(1);
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[8 + core->track_dust_tiles.GetTileIndex()],
        group.tiles.GetByteCount());
    for (i32 index = 0; index < HORSE_RACE_DUST_SLOT_COUNT; ++index)
    {
        core->dust_points[index][HORSE_RACE_DUST_X] = -1;
        core->dust_points[index][HORSE_RACE_DUST_Y] = (index >> 3) * 24 + 64;
    }
    group = HorseRaceSpriteGroup(core->stamina_indicator.resource);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[core->stamina_indicator_palette.GetIndex()],
        group.palettes.GetByteCount());
    tile_offset = 0;
    for (i32 index = 0; index < 3; ++index)
    {
        for (i32 frame = 0; frame < 2; ++frame)
        {
            group = ResolveIndexedResourceGroup(&core->stamina_archive, index, frame);
            CopyHardwareDma3(group.tiles.GetData(),
                OBJ_VRAM_TILES[core->stamina_indicator_tiles.GetTileIndex() + tile_offset],
                group.tiles.GetByteCount());
            tile_offset += group.tiles.GetByteCount() / TILE_SIZE_4BPP;
        }
    }
    group = core->pause_banner_archive.GetGroupData(0);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[core->pause_banner_palette.GetIndex()],
        group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[core->pause_banner_tiles.GetTileIndex()],
        group.tiles.GetByteCount());
    tile_offset = 0;
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
    {
        core->runner_effect_tile_offsets[index] = tile_offset;
        group = ResolveIndexedResourceGroup(&core->runner_dust_archive, 0, index);
        CopyHardwareDma3(group.tiles.GetData(),
            OBJ_VRAM_TILES[core->runner_dust_tiles.GetTileIndex() + tile_offset],
            group.tiles.GetByteCount());
        tile_offset += group.tiles.GetByteCount() / TILE_SIZE_4BPP;
    }
    group = HorseRaceSpriteGroup(core->boost_overlay_1.resource);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[core->runner_effect_palette.GetIndex()],
        group.palettes.GetByteCount());
    tile_offset = 0;
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
    {
        core->runner_overlay_tile_offsets[index] = tile_offset;
        group = ResolveIndexedResourceGroup(&core->boost_overlay_archive, 0, index);
        CopyHardwareDma3(group.tiles.GetData(),
            OBJ_VRAM_TILES[core->boost_overlay_tiles.GetTileIndex() + tile_offset],
            group.tiles.GetByteCount());
        tile_offset += group.tiles.GetByteCount() / TILE_SIZE_4BPP;
    }
    group = HorseRaceSpriteGroup(core->runner_shadow_sprite.resource);
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[core->runner_shadow_tiles.GetTileIndex()],
        group.tiles.GetByteCount());
}

extern "C" void RenderHorseRaceSprites(HorseRaceCore * core)
{
    HorseRaceSpriteState * sprite = nullptr;
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group(nullptr, 0, nullptr, 0, nullptr, 0, nullptr, 0);
    i32 index;
    if (core->pause_flags & HORSE_RACE_PAUSED)
    {
        group = core->pause_banner_archive.GetGroupData(0);
        parameters.x = 64;
        parameters.y = 64;
        parameters.palette_offset = core->pause_banner_palette.GetIndex();
        parameters.tile_offset = core->pause_banner_tiles.GetTileIndex();
        parameters.priority = 2;
        parameters.mosaic = 1;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
    }
    if (core->background_x[1] > 1472)
    {
        for (index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
        {
            ResolveIndexedResourceHandle(&core->lane_marker.resource, index);
            group = core->lane_marker.resource.GetGroupData();
            parameters.x = 1752 - core->background_x[1];
            parameters.y = 48 + index * 24;
            parameters.palette_offset = core->lane_marker_palette.GetIndex();
            parameters.tile_offset = core->lane_marker_tiles.GetTileIndex() + index * 4;
            parameters.priority = 2;
            parameters.mosaic = 1;
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                group.sprites.Data(), group.sprites.Count(), &parameters);
        }
    }
    if ((core->pause_flags & HORSE_RACE_PAUSED) == 0)
    {
        core->runner_sprite_1.update_result = UpdateIndexedResourceHandle(&core->runner_sprite_1.resource);
        core->runner_sprite_2.update_result = UpdateIndexedResourceHandle(&core->runner_sprite_2.resource);
        core->runner_sprite_3.update_result = UpdateIndexedResourceHandle(&core->runner_sprite_3.resource);
        core->runner_sprite_4.update_result = UpdateIndexedResourceHandle(&core->runner_sprite_4.resource);
        core->player_runner_sprite.update_result = UpdateIndexedResourceHandle(&core->player_runner_sprite.resource);
        if (core->player_competes_this_round)
        {
            i32 const stamina = core->runners[HORSE_RACE_PLAYER_RUNNER_INDEX].stamina;
            i32 level = 0;
            if (stamina <= 171)
                level = stamina > 85 ? 1 : 2;
            if (core->player_stamina_level != level)
            {
                core->player_stamina_level = level;
                ResolveIndexedResourceHandle(&core->stamina_indicator.resource, core->player_stamina_level);
            }
            else
                core->stamina_indicator.update_result = UpdateIndexedResourceHandle(&core->stamina_indicator.resource);
        }
        if (core->phase == HORSE_RACE_PHASE_RUNNING)
        {
            UpdateIndexedResourceHandle(&core->runner_effect_1.resource);
            UpdateIndexedResourceHandle(&core->runner_effect_2.resource);
            UpdateIndexedResourceHandle(&core->runner_effect_3.resource);
            UpdateIndexedResourceHandle(&core->runner_effect_4.resource);
        }
        for (index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index)
            if (core->runners[index].boost_phase >= HORSE_RACE_BOOST_ACCELERATING)
                switch (index)
                {
                case HORSE_RACE_RUNNER_1: UpdateIndexedResourceHandle(&core->boost_overlay_1.resource); break;
                case HORSE_RACE_RUNNER_2: UpdateIndexedResourceHandle(&core->boost_overlay_2.resource); break;
                case HORSE_RACE_RUNNER_3: UpdateIndexedResourceHandle(&core->boost_overlay_3.resource); break;
                case HORSE_RACE_RUNNER_4: UpdateIndexedResourceHandle(&core->boost_overlay_4.resource); break;
                }
    }
    for (index = 3; index >= 0; --index)
    {
        if (core->phase == HORSE_RACE_PHASE_RUNNING)
        {
            HorseRaceSpriteState * overlay = nullptr;
            switch (index)
            {
            case HORSE_RACE_RUNNER_1: sprite = &core->runner_effect_1; overlay = &core->boost_overlay_1; break;
            case HORSE_RACE_RUNNER_2: sprite = &core->runner_effect_2; overlay = &core->boost_overlay_2; break;
            case HORSE_RACE_RUNNER_3: sprite = &core->runner_effect_3; overlay = &core->boost_overlay_3; break;
            case HORSE_RACE_RUNNER_4: sprite = &core->runner_effect_4; overlay = &core->boost_overlay_4; break;
            default: break;
            }
            group = sprite->resource.GetGroupData();
            parameters = sprite->parameters;
            parameters.x = (core->runners[index].x_fixed >> 16) - core->background_x[1];
            parameters.y = 60 + index * 24;
            parameters.priority = 2;
            parameters.palette_offset = core->runner_effect_palette.GetIndex();
            parameters.tile_offset = core->runner_dust_tiles.GetTileIndex() +
                core->runner_effect_tile_offsets[sprite->resource.resolved_resource[sprite->resource.current_entry_index].group_index];
            parameters.mosaic = 1;
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                group.sprites.Data(), group.sprites.Count(), &parameters);
            if (core->runners[index].boost_phase >= HORSE_RACE_BOOST_ACCELERATING)
            {
                group = overlay->resource.GetGroupData();
                parameters = overlay->parameters;
                parameters.x = (core->runners[index].x_fixed >> 16) - core->background_x[1] + 16;
                parameters.y = 60 + index * 24;
                parameters.priority = 2;
                parameters.palette_offset = core->runner_effect_palette.GetIndex();
                parameters.tile_offset = core->boost_overlay_tiles.GetTileIndex() +
                    core->runner_overlay_tile_offsets[overlay->resource.resolved_resource[overlay->resource.current_entry_index].group_index];
                parameters.mosaic = 1;
                DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                    group.sprites.Data(), group.sprites.Count(), &parameters);
            }
        }
        switch (index)
        {
        case HORSE_RACE_RUNNER_1: sprite = &core->runner_sprite_1; break;
        case HORSE_RACE_RUNNER_2: sprite = &core->runner_sprite_2; break;
        case HORSE_RACE_RUNNER_3:
            if (!core->player_competes_this_round)
                sprite = &core->runner_sprite_3;
            else
                sprite = &core->player_runner_sprite;
            break;
        case HORSE_RACE_RUNNER_4: sprite = &core->runner_sprite_4; break;
        default: break;
        }
        group = sprite->resource.GetGroupData();
        parameters = sprite->parameters;
        parameters.x = (core->runners[index].x_fixed >> 16) - core->background_x[1];
        parameters.y = 60 + index * 24;
        parameters.priority = 2;
        parameters.tile_offset = core->contestant_tiles[index].tiles.GetTileIndex();
        parameters.mosaic = 1;
        if (sprite->update_result.flags.group_changed)
        {
            QueueObjTileTransfer(GetHardwareDmaQueue(&core->state),
                group.tiles.GetData(), core->contestant_tiles[index].tiles.GetTileIndex(), 0,
                group.tiles.GetByteCount());
        }
        DrawHorseRaceContestantSprites(core, group.sprites.Data(), group.sprites.Count(), &parameters,
            &core->contestant_tiles[index]);
        if (core->player_competes_this_round && index == HORSE_RACE_PLAYER_RUNNER_INDEX)
        {
            IndexedResourceHandle const & player_animation = core->stamina_indicator.resource;
            group = HorseRaceSpriteGroup(player_animation);
            parameters = core->stamina_indicator.parameters;
            parameters.x = (core->runners[HORSE_RACE_PLAYER_RUNNER_INDEX].x_fixed >> 16) - core->background_x[1] - 39;
            parameters.y = 76;
            parameters.palette_offset = core->stamina_indicator_palette.GetIndex();
            parameters.priority = 2;
            parameters.mosaic = 1;
            parameters.tile_offset = core->stamina_indicator_tiles.GetTileIndex() +
                player_animation.resolved_resource[player_animation.current_entry_index].group_index * 4;
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                group.sprites.Data(), group.sprites.Count(), &parameters);
        }
        group = core->runner_shadow_sprite.resource.GetGroupData();
        parameters = core->runner_shadow_sprite.parameters;
        parameters.x = (core->runners[index].x_fixed >> 16) - core->background_x[1];
        parameters.y = 60 + index * 24;
        parameters.priority = 2;
        parameters.palette_offset = core->dust_and_shadow_palette.GetIndex();
        parameters.tile_offset = core->runner_shadow_tiles.GetTileIndex();
        parameters.mosaic = 1;
        DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
            group.sprites.Data(), group.sprites.Count(), &parameters);
    }
    for (index = 0; index < HORSE_RACE_DUST_SLOT_COUNT; ++index)
    {
        if (core->dust_points[index][HORSE_RACE_DUST_X] != -1)
        {
            group = core->track_dust_archive.GetGroupData(index & 1);
            parameters.x = core->dust_points[index][HORSE_RACE_DUST_X] - core->background_x[1];
            parameters.y = core->dust_points[index][HORSE_RACE_DUST_Y];
            parameters.palette_offset = core->dust_and_shadow_palette.GetIndex();
            parameters.tile_offset = core->track_dust_tiles.GetTileIndex() + (index & 1) * 8;
            parameters.priority = 2;
            parameters.mosaic = 1;
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&core->state),
                group.sprites.Data(), group.sprites.Count(), &parameters);
        }
    }
}

extern "C" void DrawHorseRaceContestantSprites(HorseRaceCore * core,
    HardwareSpriteOamRecord const * records, u32 count,
    IndexedResourceSpriteParameters const * parameters, HorseRaceContestantTiles * tiles)
{
    HardwareSpriteOamRecord const * cursor = records;
    HardwareSpriteOamRecord const * end = cursor + count;
    for (; cursor != end; ++cursor)
    {
        HardwareSpriteOamRecord attributes = *cursor;
        i32 x = static_cast<i16>(attributes.x);
        i32 y = static_cast<i16>(attributes.y);
        u32 const shape = attributes.shape;
        u32 size = attributes.size;
        i32 width, height;
        if (shape == ST_OAM_SQUARE)
            width = height = 8 << size;
        else
        {
            u32 longer = 8 << (((size + 1) >> 1) + 1);
            u32 shorter = size == 1 ? 8 : longer / 2;
            if (shape != ST_OAM_H_RECTANGLE)
            {
                height = longer;
                width = shorter;
            }
            else
            {
                height = shorter;
                width = longer;
            }
        }
        if (parameters->flips & SPRITE_FLIP_HORIZONTAL)
        {
            x = -(x + width);
            attributes.horizontal_flip ^= 1;
        }
        if (parameters->flips & SPRITE_FLIP_VERTICAL)
        {
            y = -(y + height);
            attributes.vertical_flip ^= 1;
        }
        x += parameters->x;
        y += parameters->y;
        if (x + width <= 0 || x > 239 || y + height <= 0 || y > 159)
            continue;
        attributes.x = x;
        attributes.y = y;
        attributes.palette_bank = tiles->palettes[attributes.palette_bank].GetIndex();
        attributes.tile_index += parameters->tile_offset;
        attributes.priority = parameters->priority;
        attributes.object_mode = parameters->object_mode;
        attributes.affine_mode = parameters->affine_mode;
        attributes.mosaic = parameters->mosaic;
        GetHardwareSpriteBuffer(&core->state)->AppendSprite(attributes);
    }
}

extern "C" void InitializeHorseRaceRunners(HorseRaceCore * core)
{
    HorseRaceRunner * runner = core->runners;
    if (core->player_competes_this_round == 1)
    {
        core->runners[HORSE_RACE_PLAYER_RUNNER_INDEX].contestant_name_id = HORSE_RACE_PLAYER_NAME_ID;
        core->runners[HORSE_RACE_PLAYER_RUNNER_INDEX].adequacy = core->player_horse->GetAdequacy();
        core->runners[HORSE_RACE_PLAYER_RUNNER_INDEX].affection = core->player_horse->GetAffection();
        i32 remaining = 250 - core->runners[HORSE_RACE_PLAYER_RUNNER_INDEX].adequacy;
        i32 odds = remaining * remaining / 1000;
        i32 random_odds = rand();
        random_odds &= 3;
        ++random_odds;
        odds += random_odds;
        core->runners[HORSE_RACE_PLAYER_RUNNER_INDEX].odds = odds;
    }
    for (i32 index = 0; index < HORSE_RACE_RUNNER_COUNT; ++index, ++runner)
    {
        i32 normal = (0xC49 * runner->adequacy + (88 << 16)) / 60;
        runner->normal_speed = normal;
        runner->boosted_speed = (0xC49 * runner->affection + (12 << 16)) / 60 + normal;
        runner->acceleration = (runner->boosted_speed - normal) / 60;
        runner->deceleration = 0;
        runner->timer = 12;
        runner->stamina = HORSE_RACE_MAX_STAMINA;
        runner->stamina_recovery_ticks = 0;
        runner->speed = normal;
        runner->x_fixed = HORSE_RACE_START_X;
        runner->finishing_place = HORSE_RACE_UNPLACED;
        runner->boost_phase = HORSE_RACE_BOOST_IDLE;
        runner->ticket_count = 0;
        if (core->phase == HORSE_RACE_PHASE_TICKET_FADE_IN)
        {
            if (core->player_competes_this_round == 1 && index == HORSE_RACE_PLAYER_RUNNER_INDEX)
            {
                for (i32 byte = 0; byte < HORSE_RACE_BOOST_PROBABILITY_COUNT; ++byte)
                    runner->boost_probabilities[byte] = 0;
            }
            else
                for (i32 byte = 0; byte < HORSE_RACE_BOOST_PROBABILITY_COUNT; ++byte)
                    runner->boost_probabilities[byte] = gHorseRaceContestantBoostProbabilities[runner->contestant_name_id][byte];
        }
    }
}

extern "C" i32 UpdateHorseRaceRunners(HorseRaceCore * core)
{
    i32 order[HORSE_RACE_RUNNER_COUNT];
    i32 positions[HORSE_RACE_RUNNER_COUNT];
    HorseRaceRunner * current = core->runners;
    i32 nearest = HORSE_RACE_START_X;
    i32 entry;
    for (entry = 0; entry < HORSE_RACE_RUNNER_COUNT; ++entry, ++current)
    {
        if (++current->stamina_recovery_ticks > 9)
        {
            current->stamina_recovery_ticks = 0;
            current->stamina += 3;
            if (current->stamina >= HORSE_RACE_MAX_STAMINA)
                current->stamina = HORSE_RACE_MAX_STAMINA;
        }
        switch (current->boost_phase)
        {
        case HORSE_RACE_BOOST_IDLE:
            break;
        case HORSE_RACE_BOOST_START:
            switch (entry)
            {
            case HORSE_RACE_RUNNER_1:
                core->runner_sprite_1.resource.SetPlaybackStep(HORSE_RACE_BOOST_ANIMATION_STEP);
                core->runner_effect_1.resource.SetPlaybackStep(HORSE_RACE_BOOST_ANIMATION_STEP);
                ResolveIndexedResourceHandle(&core->boost_overlay_1.resource, 0);
                break;
            case HORSE_RACE_RUNNER_2:
                core->runner_sprite_2.resource.SetPlaybackStep(HORSE_RACE_BOOST_ANIMATION_STEP);
                core->runner_effect_2.resource.SetPlaybackStep(HORSE_RACE_BOOST_ANIMATION_STEP);
                ResolveIndexedResourceHandle(&core->boost_overlay_2.resource, 0);
                break;
            case HORSE_RACE_RUNNER_3:
                if (!core->player_competes_this_round)
                    core->runner_sprite_3.resource.SetPlaybackStep(HORSE_RACE_BOOST_ANIMATION_STEP);
                else
                    core->player_runner_sprite.resource.SetPlaybackStep(HORSE_RACE_BOOST_ANIMATION_STEP);
                core->runner_effect_3.resource.SetPlaybackStep(HORSE_RACE_BOOST_ANIMATION_STEP);
                ResolveIndexedResourceHandle(&core->boost_overlay_3.resource, 0);
                break;
            case HORSE_RACE_RUNNER_4:
                core->runner_sprite_4.resource.SetPlaybackStep(HORSE_RACE_BOOST_ANIMATION_STEP);
                core->runner_effect_4.resource.SetPlaybackStep(HORSE_RACE_BOOST_ANIMATION_STEP);
                ResolveIndexedResourceHandle(&core->boost_overlay_4.resource, 0);
                break;
            }
            current->timer = HORSE_RACE_BOOST_DURATION_FRAMES;
            current->boost_phase = HORSE_RACE_BOOST_ACCELERATING;
            // The trigger frame also advances the acceleration phase.
        case HORSE_RACE_BOOST_ACCELERATING:
            current->speed += current->acceleration;
            --current->timer;
            if (current->speed >= current->boosted_speed)
                current->timer = 0;
            if (current->timer <= 0)
            {
                current->boost_phase = HORSE_RACE_BOOST_CRUISING;
                current->speed = current->boosted_speed;
                current->timer = HORSE_RACE_BOOST_DURATION_FRAMES;
            }
            break;
        case HORSE_RACE_BOOST_CRUISING:
            if (--current->timer <= 0)
            {
                current->boost_phase = HORSE_RACE_BOOST_DECELERATING;
                current->timer = 60 / current->stamina + 30;
                current->deceleration = (current->boosted_speed - current->normal_speed) / current->timer;
            }
            break;
        case HORSE_RACE_BOOST_DECELERATING:
            current->speed -= current->deceleration;
            --current->timer;
            if (current->speed <= current->normal_speed)
                current->timer = 0;
            if (current->timer <= 0)
            {
                current->boost_phase = HORSE_RACE_BOOST_IDLE;
                current->speed = current->normal_speed;
                current->timer = 12;
                switch (entry)
                {
                case HORSE_RACE_RUNNER_1:
                    core->runner_sprite_1.resource.SetPlaybackStep(ANIMATION_STEP_NORMAL);
                    core->runner_effect_1.resource.SetPlaybackStep(ANIMATION_STEP_NORMAL);
                    break;
                case HORSE_RACE_RUNNER_2:
                    core->runner_sprite_2.resource.SetPlaybackStep(ANIMATION_STEP_NORMAL);
                    core->runner_effect_2.resource.SetPlaybackStep(ANIMATION_STEP_NORMAL);
                    break;
                case HORSE_RACE_RUNNER_3:
                    if (!core->player_competes_this_round)
                        core->runner_sprite_3.resource.SetPlaybackStep(ANIMATION_STEP_NORMAL);
                    else
                        core->player_runner_sprite.resource.SetPlaybackStep(ANIMATION_STEP_NORMAL);
                    core->runner_effect_3.resource.SetPlaybackStep(ANIMATION_STEP_NORMAL);
                    break;
                case HORSE_RACE_RUNNER_4:
                    core->runner_sprite_4.resource.SetPlaybackStep(ANIMATION_STEP_NORMAL);
                    core->runner_effect_4.resource.SetPlaybackStep(ANIMATION_STEP_NORMAL);
                    break;
                }
            }
            break;
        }
        i32 position = current->x_fixed - current->speed;
        current->x_fixed = position;
        positions[entry] = position;
        if (nearest > position)
            nearest = position;
        i16 x = static_cast<u32>(position) >> 16;
        if (x > 31)
        {
            i16 dust_slot = (x >> 5) & (HORSE_RACE_DUST_SLOTS_PER_RUNNER - 1);
            if ((core->dust_points[entry * HORSE_RACE_DUST_SLOTS_PER_RUNNER + dust_slot][HORSE_RACE_DUST_X] & 0xFFE0) != (x & 0xFFE0))
                core->dust_points[entry * HORSE_RACE_DUST_SLOTS_PER_RUNNER + dust_slot][HORSE_RACE_DUST_X] = x;
        }
    }
    // Count the runners ahead of each entry before recording its rank.
    i32 count;
    for (entry = 0; entry < HORSE_RACE_RUNNER_COUNT; ++entry)
    {
        count = 0;
        for (i32 other = 0; other < HORSE_RACE_RUNNER_COUNT; ++other)
            if (entry != other && positions[entry] > positions[other])
                ++count;
        order[count] = entry;
    }
    // Reuse the counter for runners that have cleared the finish area.
    count = 0;
    for (entry = 0; entry < HORSE_RACE_RUNNER_COUNT; ++entry)
    {
        i32 const & index = order[entry];
        current = &core->runners[index];
        if (current->finishing_place == HORSE_RACE_UNPLACED)
        {
            if (current->x_fixed <= HORSE_RACE_FINISH_X)
            {
                core->finishing_order[core->finish_count] = index;
                current->finishing_place = core->finish_count++;
                if (current->finishing_place == 0)
                {
                    HorseRaceSpriteState * sprite;
                    i32 animation;
                    switch (index)
                    {
                    case HORSE_RACE_RUNNER_1:
                        sprite = &core->runner_sprite_1;
                        animation = ANIMATION_HORSE_RACE_RUNNER_1_WIN;
                        break;
                    case HORSE_RACE_RUNNER_2:
                        sprite = &core->runner_sprite_2;
                        animation = ANIMATION_HORSE_RACE_RUNNER_2_WIN;
                        break;
                    case HORSE_RACE_RUNNER_3:
                        if (!core->player_competes_this_round)
                        {
                            sprite = &core->runner_sprite_3;
                            animation = ANIMATION_HORSE_RACE_RUNNER_3_WIN;
                        }
                        else
                        {
                            sprite = &core->player_runner_sprite;
                            animation = ANIMATION_HORSE_RACE_PLAYER_WIN;
                        }
                        break;
                    case HORSE_RACE_RUNNER_4:
                        sprite = &core->runner_sprite_4;
                        animation = ANIMATION_HORSE_RACE_RUNNER_4_WIN;
                        break;
                    default:
                        continue;
                    }
                    ResolveIndexedResourceHandle(&sprite->resource, animation);
                    sprite->resource.playback_step_q8 = ANIMATION_STEP_NORMAL;
                }
            }
            else if (core->player_competes_this_round == 1 && index == HORSE_RACE_PLAYER_RUNNER_INDEX)
            {
                if (static_cast<u8>(GetHardwarePressedKeys(&core->state)) & A_BUTTON)
                {
                    core->music_2.Start(AUDIO_SFX_HORSE_NEIGH);
                    if (current->stamina > HORSE_RACE_BOOST_STAMINA_COST)
                    {
                        switch (current->boost_phase)
                        {
                        case HORSE_RACE_BOOST_START:
                        case HORSE_RACE_BOOST_ACCELERATING:
                            break;
                        case HORSE_RACE_BOOST_IDLE:
                        case HORSE_RACE_BOOST_DECELERATING:
                            current->boost_phase = HORSE_RACE_BOOST_START;
                            current->stamina -= HORSE_RACE_BOOST_STAMINA_COST;
                            break;
                        case HORSE_RACE_BOOST_CRUISING:
                            current->timer += HORSE_RACE_BOOST_DURATION_FRAMES;
                            current->stamina -= HORSE_RACE_BOOST_STAMINA_COST;
                            break;
                        }
                    }
                }
            }
            else if (current->boost_phase == HORSE_RACE_BOOST_IDLE)
            {
                if (current->timer > 0)
                    --current->timer;
                else
                {
                    i32 probability_index = 0;
                    if (entry > 0 && positions[order[entry]] - positions[order[entry - 1]] >= HORSE_RACE_BOOST_GAP)
                        probability_index = HORSE_RACE_BOOST_GAP_INDEX;
                    if (current->x_fixed < HORSE_RACE_FINAL_STRETCH_X)
                        probability_index += HORSE_RACE_BOOST_FINAL_STRETCH_INDEX;
                    if (current->boost_probabilities[probability_index] > rand() % 100)
                    {
                        if (current->stamina >= HORSE_RACE_BOOST_STAMINA_COST)
                        {
                            current->stamina -= HORSE_RACE_BOOST_STAMINA_COST;
                            current->boost_phase = HORSE_RACE_BOOST_START;
                            if (!core->player_competes_this_round)
                                core->music_2.Start(AUDIO_SFX_HORSE_NEIGH);
                        }
                    }
                    else
                        current->timer = 12;
                }
            }
        }
        else if (current->x_fixed < 0)
        {
            current->speed = 0;
            ++count;
        }
    }
    if (core->player_competes_this_round == 1)
        nearest = positions[HORSE_RACE_PLAYER_RUNNER_INDEX];
    if (core->background_x[1] > 48)
    {
        nearest >>= 16;
        if (nearest < core->background_x[1] + 120)
        {
            core->background_x[1] = nearest - 120;
            if (core->background_x[1] < 48)
                core->background_x[1] = 48;
            core->background_x[0] = 1536 - (1536 - core->background_x[1]) * 2;
            core->background_x[2] = core->background_x[1];
        }
    }
    return count;
}

HorseRaceScene::HorseRaceScene(SceneTransitionOwner next, GameStateSaveImage * image, bool compete)
    : core(new HorseRaceCore(image, compete)), continuation(next)
{
}

HorseRaceScene::~HorseRaceScene()
{
}

SceneTransitionOwner HorseRaceScene::Run()
{
    core->Run();
    return continuation;
}
