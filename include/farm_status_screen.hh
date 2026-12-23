#ifndef FARM_STATUS_SCREEN_HH
#define FARM_STATUS_SCREEN_HH

#include "config.h"
#include "constants/tools.h"
#include "prelude.h"

#include "scene.hh"
#include "smart_ptr.hh"

struct GameStateSaveImage;
struct Livestock;

#include "harvest_sprite.hh"
#include "scroll_menu.hh"
#include "hardware_context.hh"
#include "hardware_sprite_buffer.hh"
#include "sprite_oam.h"
#include "ui_text_rows.hh"

// Insertion initializes entries as they are added to the active range.
template <typename T, u32 Capacity>
struct FarmStatusEntries {
    FarmStatusEntries() : count(0) {}
    T * Begin() { return storage; }
    T * End()
    {
        return storage + count;
    }
    T & operator[](u32 index)
    {
        return storage[index];
    }
    ~FarmStatusEntries()
    {
        T * last = End();
        T * first = Begin();
        for (; first != last; ++first)
            first->~T();
    }
    inline void PushBack(T const & value);
    u32 count;
    T storage[Capacity];
};

struct FarmStatusPageEntry {
    void Clear()
    {
        page = 0;
        scroll_position = 0;
    }
    u32 page;
    i16 scroll_position;
};

// The overlay uses the signed Y and X fields. The final two words are copied
// during insertion but their meaning is not yet established.
struct FarmStatusEarningsMarkerRow {
    i16 y;
    i32 x;
    u32 marker_unknown_3;
    u32 marker_unknown_4;
};

#pragma interface "farm_status_screen.hh"

struct FarmStatusScreenCore;

// The scene owns the separately allocated menu core.
struct FarmStatusScreenScene : AScene
{
    FarmStatusScreenScene(SceneTransitionOwner next, GameStateSaveImage * image, u8 select_exit);
    virtual ~FarmStatusScreenScene();
    virtual SceneTransitionOwner Run();
    SmartPtr<FarmStatusScreenCore> core;
    SceneTransitionOwner continuation;
};

struct FarmStatusScreenCore : ScrollMenu {
    enum Page {
        PAGE_OVERVIEW,
        PAGE_CHICKENS,
        PAGE_COWS,
        PAGE_SHEEP,
        PAGE_HARVEST_SPRITES,
        PAGE_EARNINGS,
        PAGE_TOOLS,
        PAGE_COUNT,
    };

    FarmStatusScreenCore(GameStateSaveImage * image, u8 select_exit);
    virtual void ChangePage(i32 direction);
    void SelectPage(u32 page);
    GameStateSaveImage * GetSave() const;
    bool HasSheep() const;
    bool HasCows() const;
    bool HasChickens() const;

    GameStateSaveImage * save;
    FarmStatusEntries<FarmStatusPageEntry, PAGE_COUNT> pages;
    u32 selected_page;
};

struct FarmStatusOverviewPage : ScrollMenuPage {
    FarmStatusOverviewPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual inline u32 Draw()
    {
        ScrollMenuPage::Draw();
        return 1;
    }
    UiTextTileBuffer<2> bird_count_label;
    UiTextTileBuffer<2> head_count_label;
    UiTextTileBuffer<2> animal_count_label;
    UiTextTileBuffer<2> sheet_count_label;
    UiTextTileBuffer<2> piece_count_label;
    UiTextTileBuffer<2> lumber_count_label;
    UiTextTileBuffer<2> gold_unit;
    UiTextTileBuffer<12> farmer_name;
    UiTextTileBuffer<12> spouse_name;
    UiTextTileBuffer<12> child_name;
    u8 name_slot_unknown[sizeof(UiTextTileBuffer<12>)];
    UiTextTileBuffer<12> dog_name;
    UiTextTileBuffer<12> horse_name;
};

struct FarmStatusAnimalPage : ScrollMenuPage {
    FarmStatusAnimalPage(ScrollMenu * menu, GameStateSaveImage * image,
        u32 rows, char const * title);
    virtual u32 Draw();
    u32 const * DrawAnimalName(u32 index, char const * text);
    void AddAnimalRow(u32 row, Livestock const & animal,
        u8 const * tiles, u16 const * palette);
#if defined(LANGUAGE_JP)
    enum { CONDITION_LABEL_WIDTH = 6, SEASON_LABEL_WIDTH = 2, SEASON_COLUMN = 21 };
#elif defined(LANGUAGE_US)
    enum { CONDITION_LABEL_WIDTH = 8, SEASON_LABEL_WIDTH = 6, SEASON_COLUMN = 17 };
#endif
    enum {
        CONDITION_TILE = 0x38,
        SEASON_TILE = CONDITION_TILE + 3 * CONDITION_LABEL_WIDTH * 2,
        YEAR_TILE = SEASON_TILE + 4 * SEASON_LABEL_WIDTH * 2,
        DAY_TILE = YEAR_TILE + 4,
        CHAMPION_TILE = DAY_TILE + 4,
        HEART_TILE = CHAMPION_TILE + 4,
    };

    UiTextTileBuffer<CONDITION_LABEL_WIDTH> healthy_label;
    UiTextTileBuffer<CONDITION_LABEL_WIDTH> unhappy_label;
    UiTextTileBuffer<CONDITION_LABEL_WIDTH> sick_label;
#if defined(LANGUAGE_US)
    UiTextTileBuffer<2> age_label;
    UiTextTileBuffer<2> count_label;
#endif
    UiTextTileBuffer<SEASON_LABEL_WIDTH> spring_label;
    UiTextTileBuffer<SEASON_LABEL_WIDTH> summer_label;
    UiTextTileBuffer<SEASON_LABEL_WIDTH> autumn_label;
    UiTextTileBuffer<SEASON_LABEL_WIDTH> winter_label;
#if defined(LANGUAGE_JP)
    UiTextTileBuffer<2> age_label;
    UiTextTileBuffer<2> count_label;
#endif
    UiTextTileBuffer<12> name_tiles[16];
};

struct FarmStatusChickenPage : FarmStatusAnimalPage {
    FarmStatusChickenPage(ScrollMenu * menu, GameStateSaveImage * image);
};

struct FarmStatusCowPage : FarmStatusAnimalPage {
    FarmStatusCowPage(ScrollMenu * menu, GameStateSaveImage * image);
};

struct FarmStatusSheepPage : FarmStatusAnimalPage {
    FarmStatusSheepPage(ScrollMenu * menu, GameStateSaveImage * image);
};

enum {
    FARM_STATUS_DIGIT_TILE = 0x120,
    FARM_STATUS_SMALL_DIGIT_TILE = 0x150,
    FARM_STATUS_MULTIPLY_TILE = FARM_STATUS_SMALL_DIGIT_TILE + 10,
    FARM_STATUS_EQUALS_TILE = FARM_STATUS_SMALL_DIGIT_TILE + 11,
    FARM_STATUS_BAR_TILE_COUNT = 9,
#if defined(LANGUAGE_JP)
    FARM_STATUS_FIRST_BAR_TILE = 0x80,
#elif defined(LANGUAGE_US)
    FARM_STATUS_FIRST_BAR_TILE = 0x9C,
#endif
};

struct FarmStatusHarvestSpritesPage : ScrollMenuPage {
    FarmStatusHarvestSpritesPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual inline u32 Draw()
    {
        ScrollMenuPage::Draw();
        u32 index = 0;
        while (task_markers[index].y + 48 < scroll_position)
            ++index;

        u32 const initial_count = task_markers.count;
        if (index < initial_count) {
            // Keep the loop count address separate from the initial check in agbcp.
            u32 const & count = (&task_markers.count)[(index % 2u) / 2u];
            i16 const & position = scroll_position;
            size_t const row_offset = index * sizeof(ScrollMenuSpriteRow)
                + offsetof(FarmStatusHarvestSpritesPage, task_markers.storage);
            ScrollMenuSpriteRow const * marker = reinterpret_cast<ScrollMenuSpriteRow const *>(
                row_offset + reinterpret_cast<uptr>(this));
            do {
                if (marker->y <= position + 160) {
                    HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(
                        &menu->state);
                    i32 y = marker->y - position;
                    HardwareSpriteOamEntry sprite = InitializeMosaicSpriteOam(
                        marker->x, y, 5, 1, 1, ST_OAM_SIZE_0, ST_OAM_SQUARE);
                    buffer->AppendSprite(sprite);
                }
                ++marker;
                ++index;
            } while (index < count);
        }
        return 1;
    }
    enum { DAYS_REMAINING_WIDTH = 4, WORK_ASSIGNMENT_WIDTH = 8 };
#if defined(LANGUAGE_JP)
    enum { REMAINING_COLUMN = 19, DAYS_COLUMN = 24, UNIT_COLUMN = 25 };
#elif defined(LANGUAGE_US)
    enum { REMAINING_COLUMN = 24, DAYS_COLUMN = 19, UNIT_COLUMN = 21 };
#endif
    UiTextTileBuffer<2> day_unit;
    UiTextTileBuffer<DAYS_REMAINING_WIDTH> days_remaining;
    UiTextTileBuffer<WORK_ASSIGNMENT_WIDTH> work_assignment;
    UiTextTileBuffer<12> not_assigned;
    UiTextTileBuffer<12> name_tiles[HARVEST_SPRITE_COUNT];
    FarmStatusEntries<ScrollMenuSpriteRow, HARVEST_SPRITE_COUNT * HARVEST_SPRITE_TASK_COUNT> task_markers;
};

struct FarmStatusEarningsPage : ScrollMenuPage {
    FarmStatusEarningsPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual inline u32 Draw()
    {
        ScrollMenuPage::Draw();
        FarmStatusEarningsMarkerRow const * first_expense_marker;
        {
            u32 index = 0;
            while (income_markers[index].y + 48 < scroll_position)
                ++index;
            u32 const initial_count = income_markers.count;
            first_expense_marker = expense_markers.Begin();
            if (index < initial_count) {
                // Keep the loop count address separate from the initial check in agbcp.
                u32 const & count = (&income_markers.count)[(index % 2u) / 2u];
                i16 const & scroll = scroll_position;
                size_t const row_offset = index * sizeof(FarmStatusEarningsMarkerRow)
                    + offsetof(FarmStatusEarningsPage, income_markers.storage);
                FarmStatusEarningsMarkerRow const * row = reinterpret_cast<FarmStatusEarningsMarkerRow const *>(
                    row_offset + reinterpret_cast<uptr>(this));
                do {
                    if (row->y <= scroll + 160) {
                        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(
                            &menu->state);
                        i32 y = row->y - scroll;
                        HardwareSpriteOamEntry sprite = InitializeMosaicSpriteOam(
                            row->x, y, 16, 2, 1,
                            ST_OAM_SIZE_1, ST_OAM_SQUARE);
                        buffer->AppendSprite(sprite);
                    }
                    ++row;
                    ++index;
                } while (index < count);
            }
        }
        {
            u32 index = 0;
            if (first_expense_marker->y + 48 < scroll_position) {
                do {
                    ++index;
                } while (expense_markers[index].y + 48 < scroll_position);
            }
            u32 const initial_count = expense_markers.count;
            if (index < initial_count) {
                u32 const & count = (&expense_markers.count)[(index % 2u) / 2u];
                i16 const & scroll = scroll_position;
                size_t const row_offset = index * sizeof(FarmStatusEarningsMarkerRow)
                    + offsetof(FarmStatusEarningsPage, expense_markers.storage);
                FarmStatusEarningsMarkerRow const * row = reinterpret_cast<FarmStatusEarningsMarkerRow const *>(
                    row_offset + reinterpret_cast<uptr>(this));
                do {
                    if (row->y <= scroll + 160) {
                        HardwareSpriteBufferState * buffer = GetHardwareSpriteBuffer(
                            &menu->state);
                        i32 y = row->y - scroll;
                        HardwareSpriteOamEntry sprite = InitializeMosaicSpriteOam(
                            row->x, y, 5, 1, 1,
                            ST_OAM_SIZE_0, ST_OAM_SQUARE);
                        buffer->AppendSprite(sprite);
                    }
                    ++row;
                    ++index;
                } while (index < count);
            }
        }
        return 1;
    }
    UiTextTileBuffer<2> gold_unit;
    UiTextTileBuffer<2> plus_sign;
    UiTextTileBuffer<2> minus_sign;
    UiTextTileBuffer<2> day_unit;
#if defined(LANGUAGE_JP)
    enum { SEASON_LABEL_WIDTH = 2, INCOME_LABEL_WIDTH = 4, EXPENSE_LABEL_WIDTH = 4 };
#elif defined(LANGUAGE_US)
    enum { SEASON_LABEL_WIDTH = 6, INCOME_LABEL_WIDTH = 6, EXPENSE_LABEL_WIDTH = 8 };
    UiTextTileBuffer<4> year;
#endif
#if defined(LANGUAGE_JP)
    enum { SIGN_COLUMN = 5, LABEL_ROW = 1, INCOME_COLUMN = 12, EXPENSE_COLUMN = 20 };
#elif defined(LANGUAGE_US)
    enum { SIGN_COLUMN = 9, LABEL_ROW = 0, INCOME_COLUMN = 10, EXPENSE_COLUMN = 18 };
#endif
    enum {
        SEASON_TILE = 0x48,
#if defined(REGION_JP) && !defined(UNIFY_REGIONS)
        MONTH_TILE = SEASON_TILE + 8 * SEASON_LABEL_WIDTH,
        YEAR_TILE = MONTH_TILE + 8,
#else
        YEAR_TILE = SEASON_TILE + 8 * SEASON_LABEL_WIDTH,
#endif
        INCOME_TILE = YEAR_TILE + 8,
        EXPENSE_TILE = INCOME_TILE + 2 * INCOME_LABEL_WIDTH,
        INCOME_BAR_TILE = FARM_STATUS_FIRST_BAR_TILE,
        EXPENSE_BAR_TILE = INCOME_BAR_TILE + FARM_STATUS_BAR_TILE_COUNT,
#ifdef UNIFY_REGIONS
        MONTH_TILE = EXPENSE_BAR_TILE + FARM_STATUS_BAR_TILE_COUNT,
#endif
    };
    UiTextTileBuffer<SEASON_LABEL_WIDTH> spring;
    UiTextTileBuffer<SEASON_LABEL_WIDTH> summer;
    UiTextTileBuffer<SEASON_LABEL_WIDTH> autumn;
    UiTextTileBuffer<SEASON_LABEL_WIDTH> winter;
#if defined(UNIFY_REGIONS) || defined(LANGUAGE_JP)
    UiTextTileBuffer<4> month;
#endif
#if defined(LANGUAGE_JP)
    UiTextTileBuffer<4> year;
#endif
    UiTextTileBuffer<INCOME_LABEL_WIDTH> income;
    UiTextTileBuffer<EXPENSE_LABEL_WIDTH> expenses;
    FarmStatusEntries<FarmStatusEarningsMarkerRow, 61> income_markers;
    FarmStatusEntries<FarmStatusEarningsMarkerRow, 60> expense_markers;
};

struct FarmStatusToolsPage : ScrollMenuPage {
    FarmStatusToolsPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual inline u32 Draw()
    {
        ScrollMenuPage::Draw();
        return 1;
    }
    enum {
        GOLD_TO_MYSTRILE_EXPERIENCE = ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_MYSTRILE_OR_MYTHIC
            - ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_GOLD,
    };
    UiTextTileBuffer<2> percent_sign;
    UiTextTileBuffer<6> upgrade_status_label;
    UiTextTileBuffer<8> upgrade_offer_label;
    IndexedResourceArchive archive;
};

extern char const gText_FarmStatus_OverviewTitle[];
extern char const gText_FarmStatus_GoldUnit[];
extern char const gText_FarmStatus_Healthy[];
extern char const gText_FarmStatus_Unhappy[];
extern char const gText_FarmStatus_Sick[];
extern char const gText_FarmStatus_Spring[];
extern char const gText_FarmStatus_Summer[];
extern char const gText_FarmStatus_Autumn[];
extern char const gText_FarmStatus_Winter[];
extern char const gText_FarmStatus_AgeUnit[];
extern char const gText_FarmStatus_ChickenList[];
extern char const gText_FarmStatus_CattleList[];
extern char const gText_FarmStatus_SheepList[];
extern char const gText_FarmStatus_HarvestSpriteList[];
extern char const gText_FarmStatus_DaysRemaining[];
extern char const gText_FarmStatus_WorkAssignment[];
extern char const gText_FarmStatus_NotAssigned[];
extern char const gText_FarmStatus_EarningsReport[];
extern char const gText_FarmStatus_PlusSign[];
extern char const gText_FarmStatus_MinusSign[];
extern char const gText_FarmStatus_YearLabel[];
extern char const gText_FarmStatus_Income[];
extern char const gText_FarmStatus_Expenses[];
extern char const gText_FarmStatus_ToolLevelList[];
extern char const gText_FarmStatus_PercentSign[];
extern char const gText_FarmStatus_DayUnit[];
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
extern char const gText_FarmStatus_CounterBirds[];
extern char const gText_FarmStatus_CounterHeads[];
extern char const gText_FarmStatus_CounterAnimals[];
extern char const gText_FarmStatus_CounterSheets[];
extern char const gText_FarmStatus_CounterPieces[];
extern char const gText_FarmStatus_CounterLongObjects[];
#ifdef UNIFY_REGIONS
extern char const gText_FarmStatus_CounterDays[];
#endif
extern char const gText_FarmStatus_MonthSuffix[];
#elif defined(REGION_US)
extern char const gText_FarmStatus_CountFieldPadding[];
#endif
extern char const gText_FarmStatus_ToolUpgradeInProgress[];
extern char const gText_FarmStatus_ToolUpgradeAvailable[];

#endif // FARM_STATUS_SCREEN_HH
