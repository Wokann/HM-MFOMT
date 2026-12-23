#include "constants/calendar.h"
#include "constants/songs.h"
#include <algorithm>
#include "npc_collection.hh"
#include "hardware_blend_owner.hh"
#include "thumb_register_scope.h"
#include "obj_palette_collection.hh"
#include "game_state.hh"
#include "scene_calendar_core.hh"

#include "hardware_display_state.hh"
#include "hardware_dma.hh"
#include "compression.hh"
#include "gbaio.h"

inline CalendarTextVariables::CalendarTextVariables()
    : day(0), season(0), partner_name(nullptr)
{
}

inline CalendarSprite::CalendarSprite(IndexedResourceProvider * archive)
    : resource(archive, 0, 0x100)
{
}

CalendarSceneCore::CalendarSceneCore(GameStateSaveImage * image)
    : HardwareContext(HardwareInputRepeatParameters(30, 1)), image(image), dialogue_mode(0),
      ui(new UiStateOwner(0, 31, 15, dialogue_mode, ObjTileCollection(), ObjPaletteCollection())),
      music_player_1(1), music_player_0(0), music_player_2(2),
      glyph_archive(&gCalendarUiIndexedResourceArchive),
      marker_archive(&gCalendarMarkerIndexedResourceArchive),
      cursor_archive(&gUiHandCursorArchive),
      glyph_sprite(&glyph_archive), marker_sprite(&marker_archive), cursor_sprite(&cursor_archive),
      glyph_tiles(7), marker_tiles(6), cursor_tiles(4), date(SEASON_SPRING, 0)
{
    date = this->image->clock.calendar.date;
    u32 value = this->image->clock.calendar.year.encoded;
    u32 remainder = value << 29;
    u32 cycles = value >> 3;
    u32 elapsed = cycles * 7;
    year = (remainder >> 29) + elapsed - 1;
    // The calendar rolls over at 06:00.
    if (this->image->clock.calendar.time.clock_hour < 6) {
        GameDate & current = date;
        u32 previous_day = current.GetDay();
        if (previous_day == 0) {
            current.season = static_cast<Season>(current.GetSeason() - 1);
            previous_day = 29;
        } else {
            --previous_day;
        }
        current.day = previous_day;
        GameDate::SeasonValue const previous_season(date.GetSeason());
        if (previous_season.value == SEASON_WINTER && date.GetDay() == 29)
            --year;
    }

    switch (date.GetSeason()) {
    case SEASON_SPRING: season = SEASON_SPRING; break;
    case SEASON_SUMMER: season = SEASON_SUMMER; break;
    case SEASON_FALL:   season = SEASON_FALL;   break;
    case SEASON_WINTER: season = SEASON_WINTER; break;
    }

    if (this->image->npcs.GetPartnerCharacterId() == 0) {
        wedding_year = -1;
        wedding_season = -1;
        wedding_day = -1;
    } else {
        WeddingDate const & wedding = this->image->npcs.GetWeddingDate();
        u32 max_year = 200;
        u32 encoded = wedding.encoded_year;
        u32 anniversary = (encoded >> 3) * 7 + (encoded << 29 >> 29);
        wedding_year = std::min(max_year, anniversary) - 1;
        switch (wedding.date.GetSeason()) {
        case SEASON_SPRING: wedding_season = SEASON_SPRING; break;
        case SEASON_SUMMER: wedding_season = SEASON_SUMMER; break;
        case SEASON_FALL:   wedding_season = SEASON_FALL;   break;
        case SEASON_WINTER: wedding_season = SEASON_WINTER; break;
        }
        wedding_day = wedding.date.GetDay() + 1;
    }
}

static inline u32 AdvanceCalendarCursor(u8 & cursor, u32 last)
{
    u32 next = cursor;
    if (next <= last - 1) {
        ++next;
        cursor = next;
        return next & 0xFF;
    }
    return 0;
}

SceneTransitionOwner CalendarSceneCore::Run()
{
    EnableHardwareForcedBlank(this);
    LoadGraphics();
    BuildMonthGrid();
    HardwareDisplayState * display = GetHardwareDisplayState(&state);
    HardwareDisplayRegisterValue mask(BLDCNT_TGT1_ALL);
    display->SetBlendControl(mask);
    HardwareBlendOwner blend(new HardwareBlendObject(GetHardwareDisplayState(&state)));
    blend.object->blend.Begin(BLEND_STEP_NORMAL, BLEND_MODE_LIGHTEN, 1);
    GetHardwareCommandList(&state)->Append(blend.object);
    dialogue_phase = CALENDAR_DIALOGUE_CLOSED;
    phase = CALENDAR_PHASE_WAIT_FOR_FADE_IN;
    u32 finished = 0;
    do {
        UpdateHardwareFrame(this);
        UpdateHardwareInput(&state);
        switch (phase) {
        case CALENDAR_PHASE_WAIT_FOR_FADE_IN: {
            if (!blend.IsQueued())
                phase = CALENDAR_PHASE_SELECT_DAY;
            break;
        }
        case CALENDAR_PHASE_SELECT_DAY: {
            i32 valid = 0;
            do {
                if (static_cast<u16>(GetHardwareRepeatedKeys(&state)) & DPAD_RIGHT) {
                    // Keep the byte update and the wraparound assignment separate.
                    u8 const next_column = AdvanceCalendarCursor(cursor_column, DAY_OF_WEEK_SATURDAY);
                    cursor_column = next_column;
                    music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
                } else if (static_cast<u16>(GetHardwareRepeatedKeys(&state)) & DPAD_LEFT) {
                    u8 const next_column = cursor_column != 0 ? --cursor_column : DAY_OF_WEEK_SATURDAY;
                    cursor_column = next_column;
                    music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
                } else if (static_cast<u16>(GetHardwareRepeatedKeys(&state)) & DPAD_DOWN) {
                    cursor_row = AdvanceCalendarCursor(cursor_row, CALENDAR_WEEK_ROWS - 1);
                    music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
                } else if (static_cast<u16>(GetHardwareRepeatedKeys(&state)) & DPAD_UP) {
                    u8 const next_row = cursor_row != 0 ? --cursor_row : CALENDAR_WEEK_ROWS - 1;
                    cursor_row = next_row;
                    music_player_2.Start(AUDIO_SFX_MENU_CURSOR);
                }
                if (days[cursor_row][cursor_column])
                    valid = 1;
            } while (!valid);
            if (static_cast<u16>(GetHardwarePressedKeys(&state)) & A_BUTTON) {
                selected_event = CALENDAR_EVENT_NO_PLANS;
                for (i32 index = 1; index < CALENDAR_EVENT_CAPACITY; ++index) {
                    // Test the signed empty marker before comparing the two cell coordinates.
                    i8 const event_id = events[index].event_id;
                    if (event_id != CALENDAR_EVENT_UNUSED
                        && events[index].icon.column == cursor_column
                        && events[index].position.row == cursor_row) {
                        text_variables.day = events[index].day;
                        text_variables.season = season;
                        selected_event = events[index].event_id;
                        break;
                    }
                }
                dialogue_phase = CALENDAR_DIALOGUE_OPEN;
                phase = CALENDAR_PHASE_WAIT_FOR_DIALOGUE;
            } else {
                i32 cancel = 0;
                if ((static_cast<u16>(GetHardwarePressedKeys(&state)) & B_BUTTON)
                    || (static_cast<u16>(GetHardwarePressedKeys(&state)) & START_BUTTON))
                    cancel = 1;
                if (cancel)
                    phase = CALENDAR_PHASE_START_FADE_OUT;
            }
            break;
        }
        case CALENDAR_PHASE_WAIT_FOR_DIALOGUE:
            if (dialogue_phase == CALENDAR_DIALOGUE_CLOSED)
                phase = CALENDAR_PHASE_SELECT_DAY;
            break;
        case CALENDAR_PHASE_START_FADE_OUT:
            {
                HardwareBlendObject * active = blend.object;
                i32 speed = BLEND_STEP_NORMAL;
                active->blend.End(speed, BLEND_MODE_LIGHTEN, 1);
            }
            GetHardwareCommandList(&state)->Append(blend.object);
            phase = CALENDAR_PHASE_WAIT_FOR_FADE_OUT;
            break;
        case CALENDAR_PHASE_WAIT_FOR_FADE_OUT: {
            if (!blend.IsQueued())
                finished = 1;
            break;
        }
        }
        UpdateDialogue();
        Draw();
    } while (!finished);
    return SceneTransitionOwner();
}

void CalendarSceneCore::UpdateDialogue()
{
    UiStateOwner * window = ui.Get();
    HardwareCoreState * hardware = GetHardwareCoreState(&this->state);
    HardwareSpriteBufferState * sprites = GetHardwareSpriteBuffer(&this->state);
    HardwareDisplayState * display = GetHardwareDisplayState(&this->state);
    HardwareLinkedList * commands = GetHardwareCommandList(&this->state);
    HardwareInterruptList * interrupts = GetHardwareInterruptList(&this->state);
    HardwareMusicPlayerSlot * music = &music_player_1;
    switch (window->Update(&hardware->input, sprites, display, commands, interrupts, music))
    {
    case UI_WINDOW_HIDDEN:
        if (dialogue_phase == CALENDAR_DIALOGUE_OPEN)
        {
            OpenUiWindowImmediately(ui.Get());
            dialogue_phase = CALENDAR_DIALOGUE_SHOW_MESSAGE;
        }
        else
            dialogue_phase = CALENDAR_DIALOGUE_CLOSED;
        break;
    case UI_WINDOW_OPENING:
    case UI_WINDOW_CLOSING:
        break;
    case UI_WINDOW_READY:
        if (dialogue_phase == CALENDAR_DIALOGUE_WAIT_FOR_DISMISSAL)
        {
            CloseUiWindowImmediately(ui.Get());
            dialogue_phase = CALENDAR_DIALOGUE_CLOSING;
        }
        else if (dialogue_phase == CALENDAR_DIALOGUE_SHOW_MESSAGE)
        {
            dialogue_phase = CALENDAR_DIALOGUE_WAIT_FOR_DISMISSAL;
            switch (selected_event)
            {
            case CALENDAR_EVENT_NEW_YEAR_FESTIVAL:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_NewYearFestival, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_SPRING_THANKSGIVING:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_SpringThanksgiving, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_SPRING_HORSE_RACE:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_SpringHorseRace, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_COOKING_FESTIVAL:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_CookingFestival, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_BEACH_DAY:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_BeachDay, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_CHICKEN_FESTIVAL:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_ChickenFestival, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_COW_FESTIVAL:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_CowFestival, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_FIREWORKS_FESTIVAL:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_FireworksFestival, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_MUSIC_FESTIVAL:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_MusicFestival, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_HARVEST_FESTIVAL:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_HarvestFestival, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_FULL_MOON_FESTIVAL:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_FullMoonFestival, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_FALL_HORSE_RACE:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_FallHorseRace, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_SHEEP_FESTIVAL:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_SheepFestival, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_PUMPKIN_FESTIVAL:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_PumpkinFestival, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_WINTER_THANKSGIVING:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_WinterThanksgiving, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_STARRY_NIGHT_FESTIVAL:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_StarryNightFestival, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_YEAR_END_GATHERING:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_YearEndGathering, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_WEDDING:
                {
                    NpcCollection const & npcs = image->npcs;
                    text_variables.partner_name = npcs.GetCharacterName(npcs.GetPartnerCharacterId());
                }
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_Marriage, 0,
                    &text_variables);
                break;
            case CALENDAR_EVENT_WEDDING_ANNIVERSARY:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_WeddingAnniversary, 0,
                    &text_variables);
                break;
            default:
                SetUiWindowTextAtSpeedWithVariables(ui.Get(),
                    gText_Calendar_Festival_NoPlans, 0,
                    &text_variables);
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

extern u8 const gUiSceneBackgroundLayer0Tilemap[];
extern u8 const gUiSceneBackgroundLayer1Tilemap[];
extern u8 const gUiSceneBackgroundLayer2Tilemap[];
extern u8 const gUiSceneBackgroundTiles[];
extern u16 const gCalendarBackgroundPalette[];

void CalendarSceneCore::LoadGraphics()
{
    HardwareCoreState * const * context = &this->state;
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->registers.background_scroll[1][0], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->registers.background_scroll[1][1], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->registers.background_scroll[2][0], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->registers.background_scroll[2][1], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->registers.background_scroll[3][0], 0);
    WriteHardwareDisplayRegister(GetHardwareDisplayState(context)->registers.background_scroll[3][1], 0);
    FillHardwareDma3(0, &BG_CHAR_BLOCKS[1][BG_CHAR_SIZE - TILE_SIZE_4BPP], TILE_SIZE_4BPP);
    u16 * const layer_0_tilemap = BG_SCREEN_BLOCKS[28];
    FillHardwareDma3(~0u, layer_0_tilemap, BG_SCREEN_SIZE);
    u16 * const layer_1_tilemap = BG_SCREEN_BLOCKS[29];
    FillHardwareDma3(~0u, layer_1_tilemap, BG_SCREEN_SIZE);
    u16 * const layer_2_tilemap = BG_SCREEN_BLOCKS[30];
    FillHardwareDma3(~0u, layer_2_tilemap, BG_SCREEN_SIZE);
    Unpack(gUiSceneBackgroundLayer0Tilemap, layer_0_tilemap);
    Unpack(gUiSceneBackgroundLayer1Tilemap, layer_1_tilemap);
    Unpack(gUiSceneBackgroundLayer2Tilemap, layer_2_tilemap);
    Unpack(gUiSceneBackgroundTiles, BG_CHAR_BLOCKS[0]);
    CopyHardwareDma3(gCalendarBackgroundPalette, BG_PLTT_BANKS[0], BG_PLTT_SIZE);
    GetHardwareDisplayState(context)->SetDisplayFlags(
        DISPCNT_OBJ_1D_MAP | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_BG3_ON | DISPCNT_OBJ_ON);
    GetHardwareDisplayState(context)->SetBackgroundFlags(3,
        BGCNT_PRIORITY(3) | BGCNT_MOSAIC | BGCNT_SCREENBASE(28));
    GetHardwareDisplayState(context)->SetBackgroundFlags(2,
        BGCNT_PRIORITY(1) | BGCNT_MOSAIC | BGCNT_SCREENBASE(29));
    GetHardwareDisplayState(context)->SetBackgroundFlags(1,
        BGCNT_PRIORITY(2) | BGCNT_MOSAIC | BGCNT_SCREENBASE(30));

    IndexedResourceGroupResult group;
    group = cursor_archive.GetGroupData(0);
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[cursor_palette.GetIndex()], group.palettes.GetByteCount());
    CopyHardwareDma3(group.tiles.GetData(),
        OBJ_VRAM_TILES[cursor_tiles.GetTileIndex()], group.tiles.GetByteCount());

    ResolveIndexedResourceHandle(&glyph_sprite.resource, 0);
    group = glyph_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[weekday_palette.GetIndex()], group.palettes.GetByteCount());
    ResolveIndexedResourceHandle(&glyph_sprite.resource, 15);
    group = glyph_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[sunday_palette.GetIndex()], group.palettes.GetByteCount());
    ResolveIndexedResourceHandle(&glyph_sprite.resource, 21);
    group = glyph_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[saturday_palette.GetIndex()], group.palettes.GetByteCount());

    i32 tile_offset = 0;
    for (i32 index = 0; index < CALENDAR_GLYPH_COUNT; ++index) {
        ResolveIndexedResourceHandle(&glyph_sprite.resource, index);
        group = glyph_sprite.resource.GetGroupData();
        glyph_tile_offsets[index] = tile_offset;
        CopyHardwareDma3(group.tiles.GetData(),
            OBJ_VRAM_TILES[glyph_tiles.GetTileIndex() + tile_offset],
            group.tiles.GetByteCount());
        tile_offset += group.tiles.GetByteCount() >> 5;
    }
    ResolveIndexedResourceHandle(&marker_sprite.resource, 0);
    group = marker_sprite.resource.GetGroupData();
    CopyHardwareDma3(group.palettes.GetData(),
        OBJ_PLTT_BANKS[marker_palette.GetIndex()], group.palettes.GetByteCount());
    tile_offset = 0;
    for (i32 index = 0; index < CALENDAR_MARKER_COUNT; ++index) {
        ResolveIndexedResourceHandle(&marker_sprite.resource, index);
        group = marker_sprite.resource.GetGroupData();
        marker_tile_offsets[index] = tile_offset;
        CopyHardwareDma3(group.tiles.GetData(),
            OBJ_VRAM_TILES[marker_tiles.GetTileIndex() + tile_offset],
            group.tiles.GetByteCount());
        tile_offset += group.tiles.GetByteCount() >> 5;
    }
}


void CalendarSceneCore::BuildMonthGrid()
{
    // Add the week offset before the grid address to preserve the Thumb operand order.
    i32 line = 0;
    i32 grid_offset;
    u8 blank = 0;
    uptr const cells = reinterpret_cast<uptr>(days);
    do {
        i32 row_offset = line * 8;
        i32 const next = line + 1;
        row_offset -= line;
        grid_offset = DAYS_PER_WEEK - 1;
        uptr cell = row_offset + cells + grid_offset;
        do {
            *reinterpret_cast<u8 *>(cell) = blank;
            --cell;
        } while (--grid_offset >= 0);
        line = next;
    } while (line < CALENDAR_WEEK_ROWS);
    for (i32 index = 0; index < CALENDAR_EVENT_CAPACITY; ++index)
        events[index].event_id = CALENDAR_EVENT_UNUSED;

    i32 row;
    i32 event_index;
    i32 day;

    // Each 30-day season advances the first weekday by two columns.
    grid_offset = year * 4 + season;
    i32 column = (grid_offset * 2) % DAYS_PER_WEEK;
    CalendarFestivalDate const * festivals = gCalendarFestivalDates;
    row = 0;
    event_index = 1;
    day = 1;
    GameDate const & current = date;
    do {
        days[row][column] = day;
        if (current.GetDay() + 1 == day) {
            // Keep the original cursor store order inside the month loop.
            THUMB_REGISTER_SCOPE(2, cursor_column = column);
            cursor_row = row;
        }

        for (i32 festival = 0; festival < CALENDAR_FESTIVAL_COUNT; ++festival) {
            i32 offset = festival * static_cast<i32>(sizeof(CalendarFestivalDate));
            if (festivals[festival].season != season)
                continue;
            u8 const * day_table = &festivals[0].day;
            if (*reinterpret_cast<u8 const *>(offset + reinterpret_cast<uptr>(day_table)) == day) {
                // The festival ID uses a single byte store at the start of the marker.
                u8 * base = reinterpret_cast<u8 *>(this) + event_index * sizeof(CalendarEventMarker);
                u32 field = offsetof(CalendarSceneCore, events);
                base[field] = festival;
                field = row;
                events[event_index].day = day;
                events[event_index].icon.index = CALENDAR_MARKER_FESTIVAL;
                events[event_index].icon.column = column;
                events[event_index].position.row = row;

                // This unused key folds away but keeps the two marker cursors in separate registers.
                u32 packed = field;
                u32 key = (packed << 4) | column;
                packed = (key << 8) | day;
                key = (packed << 8) | static_cast<u8>(festival);
                ++event_index;
            }
        }

        i32 this_year = year;
        if (this_year != -1 && season == wedding_season && day == wedding_day) {
            if (this_year == wedding_year) {
                events[event_index].event_id = CALENDAR_EVENT_WEDDING;
                events[event_index].icon.index = CALENDAR_MARKER_WEDDING;
            } else {
                events[event_index].event_id = CALENDAR_EVENT_WEDDING_ANNIVERSARY;
                events[event_index].icon.index = CALENDAR_MARKER_WEDDING_ANNIVERSARY;
            }
            events[event_index].day = day;
            events[event_index].icon.column = column;
            events[event_index].position.row = row;
            ++event_index;
        }
        ++column;
        if (column > DAY_OF_WEEK_SATURDAY) {
            column = 0;
            ++row;
        }
        day = static_cast<u8>(day + 1);
    } while (static_cast<u32>(day) <= DAYS_PER_SEASON);
}

void CalendarSceneCore::Draw()
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group;
    UpdateIndexedResourceHandle(&cursor_sprite.resource);
    group = cursor_sprite.resource.GetGroupData();
    parameters = cursor_sprite.parameters;
    parameters.x = cursor_column * CALENDAR_COLUMN_WIDTH + 16;
    parameters.y = cursor_row * CALENDAR_ROW_HEIGHT + 48;
    parameters.tile_offset = cursor_tiles.GetTileIndex();
    parameters.palette_offset = cursor_palette.GetIndex();
    parameters.priority = 1;
    parameters.mosaic = 1;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&this->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
    for (i32 index = 0; index < CALENDAR_EVENT_CAPACITY; ++index) {
        CalendarEventMarker const & event = events[index];
        if (event.event_id != CALENDAR_EVENT_UNUSED) {
            CalendarEventMarker::Position const & position = event.position;
            CalendarEventMarker::Icon const & icon = event.icon;
            ResolveIndexedResourceHandle(&marker_sprite.resource, icon.index);
            group = marker_sprite.resource.GetGroupData();
            parameters = marker_sprite.parameters;
            parameters.x = icon.column * CALENDAR_COLUMN_WIDTH + 10;
            parameters.y = position.row * CALENDAR_ROW_HEIGHT + 42;
            u32 first_tile = marker_tiles.GetTileIndex();
            parameters.tile_offset = marker_tile_offsets[icon.index] + first_tile;
            parameters.palette_offset = marker_palette.GetIndex();
            parameters.priority = 1;
            parameters.mosaic = 1;
            DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&this->state),
                group.sprites.Data(), group.sprites.Count(), &parameters);
        }
    }
    i16 display_year = year + 1;
    if (display_year > 200)
        display_year = 200;
    DrawNumber(17, 1, display_year, 3, CALENDAR_PALETTE_WEEKDAY);
    DrawGlyph(65, 2, CALENDAR_YEAR_LABEL, CALENDAR_PALETTE_WEEKDAY);
    DrawGlyph(128, 2, season + CALENDAR_SPRING_LABEL, CALENDAR_PALETTE_WEEKDAY);
    i32 x = CALENDAR_WEEKDAY_X;
    for (i32 column = 0; column < DAYS_PER_WEEK; x += CALENDAR_COLUMN_WIDTH, ++column) {
        i32 palette = CALENDAR_PALETTE_WEEKDAY;
        if (column == DAY_OF_WEEK_SUNDAY)
            palette = CALENDAR_PALETTE_SUNDAY;
        else if (column == DAY_OF_WEEK_SATURDAY)
            palette = CALENDAR_PALETTE_SATURDAY;
        DrawGlyph(x, CALENDAR_WEEKDAY_Y, column + CALENDAR_SUNDAY_LABEL, palette);
    }
    for (i32 row = 0; row < CALENDAR_WEEK_ROWS; ++row) {
        for (i32 column = 0; column < DAYS_PER_WEEK; ++column) {
            if (days[row][column] != 0) {
                i32 palette = CALENDAR_PALETTE_WEEKDAY;
                if (column == DAY_OF_WEEK_SUNDAY)
                    palette = CALENDAR_PALETTE_SUNDAY;
                else if (column == DAY_OF_WEEK_SATURDAY)
                    palette = CALENDAR_PALETTE_SATURDAY;
                DrawNumber(CALENDAR_DAY_X + column * CALENDAR_COLUMN_WIDTH,
                    CALENDAR_DAY_Y + row * CALENDAR_ROW_HEIGHT, days[row][column], 2, palette);
            }
        }
    }
}

void CalendarSceneCore::DrawNumber(i32 x, i32 y, i32 value, i32 width, i32 palette)
{
    i32 divisor = width;
    bool started = false;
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

    while (divisor > 0)
    {
        if (divisor == 1)
            started = true;
        digit = value / divisor;
        if (digit != 0 || started)
        {
            DrawGlyph(x, y, CALENDAR_DIGIT_ZERO + digit, palette);
            started = true;
        }
        x += 16;
        value -= digit * divisor;
        divisor /= 10;
    }
}

void CalendarSceneCore::DrawGlyph(i32 x, i32 y, i32 glyph, i32 palette)
{
    IndexedResourceSpriteParameters parameters;
    IndexedResourceGroupResult group;
    IndexedResourceHandle & handle = glyph_sprite.resource;
    ResolveIndexedResourceHandle(&handle, glyph);
    group = handle.GetGroupData();
    parameters = glyph_sprite.parameters;
    parameters.x = x;
    parameters.y = y;
    u32 first_tile = glyph_tiles.GetTileIndex();
    parameters.tile_offset = glyph_tile_offsets[glyph] + first_tile;
    switch (palette) {
    case CALENDAR_PALETTE_WEEKDAY:
        parameters.palette_offset = weekday_palette.GetIndex();
        break;
    case CALENDAR_PALETTE_SUNDAY:
        parameters.palette_offset = sunday_palette.GetIndex();
        break;
    case CALENDAR_PALETTE_SATURDAY:
        parameters.palette_offset = saturday_palette.GetIndex();
        break;
    }
    parameters.priority = 1;
    parameters.mosaic = 1;
    DrawIndexedResourceSprites(GetHardwareSpriteBuffer(&this->state),
        group.sprites.Data(), group.sprites.Count(), &parameters);
}



#include FOMT_TEXT_INCLUDE(scene_calendar_core_1.cc)

// The native calendar scans 17 season/day pairs at this byte-aligned boundary.
CalendarFestivalDate const gCalendarFestivalDates[CALENDAR_FESTIVAL_COUNT] ALIGN(1) = {
    { SEASON_OF(DATE_NEW_YEAR_FESTIVAL),     DAY_OF(DATE_NEW_YEAR_FESTIVAL)     },
    { SEASON_OF(DATE_SPRING_THANKSGIVING),   DAY_OF(DATE_SPRING_THANKSGIVING)   },
    { SEASON_OF(DATE_SPRING_HORSE_RACE),     DAY_OF(DATE_SPRING_HORSE_RACE)     },
    { SEASON_OF(DATE_COOKING_FESTIVAL),      DAY_OF(DATE_COOKING_FESTIVAL)      },
    { SEASON_OF(DATE_BEACH_DAY),             DAY_OF(DATE_BEACH_DAY)             },
    { SEASON_OF(DATE_CHICKEN_FESTIVAL),      DAY_OF(DATE_CHICKEN_FESTIVAL)      },
    { SEASON_OF(DATE_COW_FESTIVAL),          DAY_OF(DATE_COW_FESTIVAL)          },
    { SEASON_OF(DATE_FIREWORKS_FESTIVAL),    DAY_OF(DATE_FIREWORKS_FESTIVAL)    },
    { SEASON_OF(DATE_MUSIC_FESTIVAL),        DAY_OF(DATE_MUSIC_FESTIVAL)        },
    { SEASON_OF(DATE_HARVEST_FESTIVAL),      DAY_OF(DATE_HARVEST_FESTIVAL)      },
    { SEASON_OF(DATE_FULL_MOON_FESTIVAL),    DAY_OF(DATE_FULL_MOON_FESTIVAL)    },
    { SEASON_OF(DATE_FALL_HORSE_RACE),       DAY_OF(DATE_FALL_HORSE_RACE)       },
    { SEASON_OF(DATE_SHEEP_FESTIVAL),        DAY_OF(DATE_SHEEP_FESTIVAL)        },
    { SEASON_OF(DATE_PUMPKIN_FESTIVAL),      DAY_OF(DATE_PUMPKIN_FESTIVAL)      },
    { SEASON_OF(DATE_WINTER_THANKSGIVING),   DAY_OF(DATE_WINTER_THANKSGIVING)   },
    { SEASON_OF(DATE_STARRY_NIGHT_FESTIVAL), DAY_OF(DATE_STARRY_NIGHT_FESTIVAL) },
    { SEASON_OF(DATE_YEAR_END_GATHERING),    DAY_OF(DATE_YEAR_END_GATHERING)    },
};

#include FOMT_TEXT_INCLUDE(scene_calendar_core_2.cc)
