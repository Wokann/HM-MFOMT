#ifndef RECORDS_SCREEN_HH
#define RECORDS_SCREEN_HH

#include "config.h"
#include "prelude.h"
#include "utility/container_algorithms.hh"

#include "scene.hh"
#include "smart_ptr.hh"
#include "scroll_menu.hh"
#include "harvest_sprite.hh"
#include "utility/fixed_str.hh"
#include "ui_text_rows.hh"

struct GameStateSaveImage;

// These fixed-capacity records are RAM rendering state, not ROM strings.
// The native constructor initializes 120 rows; a negative Y ends the used run.
struct RecordsScreenTextRow {
    RecordsScreenTextRow() : y(-1), text(), buffer_index(0), rendered(false) {}

    i16 y;
    // Both the product name and the padded fish name occupy at most 28 bytes.
    FixedStr<28> text;
    u32 buffer_index;
    bool rendered;
};

typedef UiTextTileBuffer<20> RecordsScreenTextTileBuffer;

struct RecordsScreenPageEntry {
    void Clear()
    {
        page = 0;
        scroll_position = 0;
    }

    u32 page;
    i16 scroll_position;
};

// The native constructor initializes only the active pages.
struct RecordsScreenPageList {
    enum { CAPACITY = 10 };
    RecordsScreenPageList() : count(0) {}

    u32 count;
    RecordsScreenPageEntry storage[CAPACITY];
    RecordsScreenPageEntry & operator[](u32 index)
    {
        return storage[index];
    }
    RecordsScreenPageEntry * End()
    {
        return storage + count;
    }
    void Push(RecordsScreenPageEntry const & entry);
    ~RecordsScreenPageList()
    {
        destroy_ptrs(storage, End());
    }
};

#pragma interface "records_screen.hh"

struct RecordsScreenCore;

struct RecordsScreenScene : AScene
{
    RecordsScreenScene(SceneTransitionOwner next, GameStateSaveImage * image);
    virtual ~RecordsScreenScene();
    virtual SceneTransitionOwner Run();
    SmartPtr<RecordsScreenCore> core;
    SceneTransitionOwner continuation;
};

struct RecordsScreenCore : ScrollMenu {
    enum Page {
        PAGE_FARM_DEGREE = 0,
        PAGE_SHIPPING = 1,
        PAGE_FISHING = 2,
        PAGE_OTHER = 3,
    };

    RecordsScreenCore(GameStateSaveImage * image);
    virtual void ChangePage(i32 direction);
    void SelectPage(u32 page);

    GameStateSaveImage * save;
    RecordsScreenPageList pages;
    u32 selected_page;
};

struct RecordsScreenPage : ScrollMenuPage {
    enum {
        TEXT_BUFFER_COUNT = 8,
        LABEL_TILE = 56,
        NUMBER_TILE = 288,
        TEXT_TILE = 384,
    };

    RecordsScreenPage(ScrollMenu * menu, GameStateSaveImage * image,
        u32 rows, char const * title);
    virtual ~RecordsScreenPage();
    virtual u32 Draw();

    u32 GetBestMinigameSprite(HarvestSpriteTask task) const;

    RecordsScreenTextRow text_rows[120];
    RecordsScreenTextTileBuffer text_buffers[TEXT_BUFFER_COUNT];
};

struct FarmDegreeRecordsPage : RecordsScreenPage {
    FarmDegreeRecordsPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual u32 Draw();

    UiTextTileBuffer<4> degree_suffix;
};

struct ShippingRecordsPage : RecordsScreenPage {
    ShippingRecordsPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual u32 Draw();

    UiTextTileBuffer<2> shipped_count_suffix;
};

// The native constructor draws and uploads these seven independent buffers.
// Each has the same untouched word prefix as the base page's text buffers.
struct FishingRecordsPage : RecordsScreenPage {
    FishingRecordsPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual u32 Draw();

    enum {
        NAME_HEADING_WIDTH = 4,
#if defined(LANGUAGE_JP)
        MAXIMUM_SIZE_HEADING_WIDTH = 10,
        RESULTS_HEADING_WIDTH = 4,
        FISH_UNIT_WIDTH = 2,
#elif defined(LANGUAGE_US)
        MAXIMUM_SIZE_HEADING_WIDTH = 12,
        RESULTS_HEADING_WIDTH = 8,
        FISH_UNIT_WIDTH = 4,
#endif
        METER_UNIT_WIDTH = 2,
        CENTIMETER_UNIT_WIDTH = 4,
        COUNT_SUFFIX_WIDTH = 2,
    };

    enum {
        MAXIMUM_SIZE_TILE = LABEL_TILE + 2 * NAME_HEADING_WIDTH,
        RESULTS_TILE = MAXIMUM_SIZE_TILE + 2 * MAXIMUM_SIZE_HEADING_WIDTH,
        FISH_UNIT_TILE = RESULTS_TILE + 2 * RESULTS_HEADING_WIDTH,
        METER_UNIT_TILE = FISH_UNIT_TILE + 2 * FISH_UNIT_WIDTH,
        CENTIMETER_UNIT_TILE = METER_UNIT_TILE + 2 * METER_UNIT_WIDTH,
        COUNT_SUFFIX_TILE = CENTIMETER_UNIT_TILE + 2 * CENTIMETER_UNIT_WIDTH,
        FISH_UNIT_COLUMN = 26,
        NAME_COLUMN_WIDTH = 17,
    };

    UiTextTileBuffer<NAME_HEADING_WIDTH> name_heading;
    UiTextTileBuffer<MAXIMUM_SIZE_HEADING_WIDTH> maximum_size_heading;
    UiTextTileBuffer<RESULTS_HEADING_WIDTH> results_heading;
    UiTextTileBuffer<FISH_UNIT_WIDTH> fish_unit;
    UiTextTileBuffer<METER_UNIT_WIDTH> meter_unit;
    UiTextTileBuffer<CENTIMETER_UNIT_WIDTH> centimeter_unit;
    UiTextTileBuffer<COUNT_SUFFIX_WIDTH> count_suffix;
};

static inline void SetRecordLabelTransfer(DmaTransferDescriptor & transfer, void const * src, void * dst, u32 size)
{
    transfer.SetCopy(src, dst, size);
}

// Reuse one descriptor. Stage the queue pointer after the size calculation
// to preserve the order of the DMA arguments.
#define QUEUE_RECORD_LABEL(owner, descriptor, label, tile) \
    { \
        HardwareDmaQueue * queue = GetHardwareDmaQueue(&(owner)->state); \
        u32 const size = (label).TileBytes(); \
        HardwareDmaQueue * target = queue; \
        SetRecordLabelTransfer(descriptor, (label).TileData(), BG_VRAM_TILES[tile], size); \
        InsertDmaDescriptor(target, descriptor); \
    }

struct OtherRecordsPage : RecordsScreenPage {
    OtherRecordsPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual u32 Draw();
    void DrawAnimalLifetime(u32 days, u32 row);

    enum {
        MINI_GAME_HEADING_WIDTH = 26,
#if defined(LANGUAGE_JP)
        HARVEST_LABEL_WIDTH = 4,
        ANIMAL_CARE_LABEL_WIDTH = 8,
        WATERING_LABEL_WIDTH = 6,
        FRISBEE_LABEL_WIDTH = 10,
#elif defined(LANGUAGE_US)
        HARVEST_LABEL_WIDTH = 8,
        ANIMAL_CARE_LABEL_WIDTH = 16,
        WATERING_LABEL_WIDTH = 8,
        FRISBEE_LABEL_WIDTH = 8,
#endif
        COUNT_SUFFIX_WIDTH = 2,
        METER_UNIT_WIDTH = 2,
        CENTIMETER_UNIT_WIDTH = 4,
#if defined(LANGUAGE_JP)
        SECONDS_UNIT_WIDTH = 2,
#elif defined(LANGUAGE_US)
        SECONDS_UNIT_WIDTH = 4,
#endif
        INCOME_EXPENSES_HEADING_WIDTH = 26,
#if defined(LANGUAGE_JP)
        HIGHEST_AMOUNT_LABEL_WIDTH = 8,
#elif defined(LANGUAGE_US)
        HIGHEST_AMOUNT_LABEL_WIDTH = 14,
#endif
        INCOME_LABEL_WIDTH = 8,
        EXPENSE_LABEL_WIDTH = 8,
        GOLD_UNIT_WIDTH = 2,
        LONGEST_LIVED_ANIMAL_HEADING_WIDTH = 26,
#if defined(LANGUAGE_JP)
        CHICKEN_LABEL_WIDTH = 2,
        COW_LABEL_WIDTH = 2,
        SHEEP_LABEL_WIDTH = 2,
        YEAR_UNIT_WIDTH = 2,
        MONTH_UNIT_WIDTH = 4,
#elif defined(LANGUAGE_US)
        CHICKEN_LABEL_WIDTH = 8,
        COW_LABEL_WIDTH = 4,
        SHEEP_LABEL_WIDTH = 6,
        YEAR_UNIT_WIDTH = 6,
        MONTH_UNIT_WIDTH = 2,
#endif
        DAY_UNIT_WIDTH = 2,
        MINE_DEPTH_HEADING_WIDTH = 26,
#ifdef UNIFY_REGIONS
        BELOW_GROUND_LABEL_WIDTH = 4,
        FLOOR_UNIT_WIDTH = 20,
#elif defined(REGION_JP)
        BELOW_GROUND_LABEL_WIDTH = 4,
        FLOOR_UNIT_WIDTH = 2,
#elif defined(REGION_US)
        MINE_DEPTH_PADDING_WIDTH = 4,
        BELOW_GROUND_LABEL_WIDTH = 20,
#endif
        MOLES_HEADING_WIDTH = 24,
        MOLE_COUNT_SUFFIX_WIDTH = 2,
        CHICKEN_NAME_WIDTH = 12,
        COW_NAME_WIDTH = 12,
        SHEEP_NAME_WIDTH = 12,
    };

    enum {
        COUNT_SUFFIX_TILE = LABEL_TILE,
        METER_UNIT_TILE = COUNT_SUFFIX_TILE + 2 * COUNT_SUFFIX_WIDTH,
        CENTIMETER_UNIT_TILE = METER_UNIT_TILE + 2 * METER_UNIT_WIDTH,
        SECONDS_UNIT_TILE = CENTIMETER_UNIT_TILE + 2 * CENTIMETER_UNIT_WIDTH,
        GOLD_UNIT_TILE = SECONDS_UNIT_TILE + 2 * SECONDS_UNIT_WIDTH,
        CHICKEN_TILE = GOLD_UNIT_TILE + 2 * GOLD_UNIT_WIDTH,
        COW_TILE = CHICKEN_TILE + 2 * CHICKEN_LABEL_WIDTH,
        SHEEP_TILE = COW_TILE + 2 * COW_LABEL_WIDTH,
        YEAR_UNIT_TILE = SHEEP_TILE + 2 * SHEEP_LABEL_WIDTH,
        MONTH_UNIT_TILE = YEAR_UNIT_TILE + 2 * YEAR_UNIT_WIDTH,
        DAY_UNIT_TILE = MONTH_UNIT_TILE + 2 * MONTH_UNIT_WIDTH,
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
        BELOW_GROUND_TILE = DAY_UNIT_TILE + 2 * DAY_UNIT_WIDTH,
        FLOOR_UNIT_TILE = BELOW_GROUND_TILE + 2 * BELOW_GROUND_LABEL_WIDTH,
        MOLE_COUNT_SUFFIX_TILE = FLOOR_UNIT_TILE + 2 * FLOOR_UNIT_WIDTH,
#elif defined(REGION_US)
        MINE_DEPTH_PADDING_TILE = DAY_UNIT_TILE + 2 * DAY_UNIT_WIDTH,
        BELOW_GROUND_TILE = MINE_DEPTH_PADDING_TILE + 2 * MINE_DEPTH_PADDING_WIDTH,
        MOLE_COUNT_SUFFIX_TILE = BELOW_GROUND_TILE + 2 * BELOW_GROUND_LABEL_WIDTH,
#endif
        HARVEST_TILE = TEXT_TILE + 2 * MINI_GAME_HEADING_WIDTH + 24,
        ANIMAL_CARE_TILE = HARVEST_TILE + 2 * HARVEST_LABEL_WIDTH,
        WATERING_TILE = ANIMAL_CARE_TILE + 2 * ANIMAL_CARE_LABEL_WIDTH,
        FRISBEE_TILE = WATERING_TILE + 2 * WATERING_LABEL_WIDTH,
#if defined(LANGUAGE_JP)
        INCOME_EXPENSES_TILE = FRISBEE_TILE + 2 * FRISBEE_LABEL_WIDTH + 20,
#elif defined(LANGUAGE_US)
        INCOME_EXPENSES_TILE = FRISBEE_TILE + 2 * FRISBEE_LABEL_WIDTH,
#endif
        HIGHEST_AMOUNT_TILE = INCOME_EXPENSES_TILE + 2 * INCOME_EXPENSES_HEADING_WIDTH,
        INCOME_TILE = HIGHEST_AMOUNT_TILE + 2 * HIGHEST_AMOUNT_LABEL_WIDTH,
        EXPENSE_TILE = INCOME_TILE + 2 * INCOME_LABEL_WIDTH,
        LONGEST_LIVED_ANIMAL_TILE = EXPENSE_TILE + 2 * EXPENSE_LABEL_WIDTH,
        MINE_DEPTH_TILE = LONGEST_LIVED_ANIMAL_TILE + 2 * LONGEST_LIVED_ANIMAL_HEADING_WIDTH,
        MOLES_TILE = MINE_DEPTH_TILE + 2 * MINE_DEPTH_HEADING_WIDTH,
        CHICKEN_NAME_TILE = MOLES_TILE + 2 * MOLES_HEADING_WIDTH,
        COW_NAME_TILE = CHICKEN_NAME_TILE + 2 * CHICKEN_NAME_WIDTH,
        SHEEP_NAME_TILE = COW_NAME_TILE + 2 * COW_NAME_WIDTH,
#if defined(LANGUAGE_JP)
        CHICKEN_NAME_COLUMN = 8,
        COW_NAME_COLUMN = 8,
        SHEEP_NAME_COLUMN = 8,
#elif defined(LANGUAGE_US)
        CHICKEN_NAME_COLUMN = 4 + CHICKEN_LABEL_WIDTH,
        COW_NAME_COLUMN = 4 + COW_LABEL_WIDTH,
        SHEEP_NAME_COLUMN = 4 + SHEEP_LABEL_WIDTH,
#endif
        DAILY_LABEL_COLUMN = 4 + DAY_UNIT_WIDTH,
        DAILY_AMOUNT_COLUMN = DAILY_LABEL_COLUMN + EXPENSE_LABEL_WIDTH,
        SEASONAL_LABEL_COLUMN = 4 + MONTH_UNIT_WIDTH,
        SEASONAL_AMOUNT_COLUMN = SEASONAL_LABEL_COLUMN + EXPENSE_LABEL_WIDTH,
    };

    UiTextTileBuffer<MINI_GAME_HEADING_WIDTH> mini_game_heading;
    UiTextTileBuffer<HARVEST_LABEL_WIDTH> harvest_label;
    UiTextTileBuffer<ANIMAL_CARE_LABEL_WIDTH> animal_care_label;
    UiTextTileBuffer<WATERING_LABEL_WIDTH> watering_label;
    UiTextTileBuffer<FRISBEE_LABEL_WIDTH> frisbee_label;
    UiTextTileBuffer<COUNT_SUFFIX_WIDTH> count_suffix;
    UiTextTileBuffer<METER_UNIT_WIDTH> meter_unit;
    UiTextTileBuffer<CENTIMETER_UNIT_WIDTH> centimeter_unit;
    UiTextTileBuffer<SECONDS_UNIT_WIDTH> seconds_unit;
    UiTextTileBuffer<INCOME_EXPENSES_HEADING_WIDTH> income_expenses_heading;
    UiTextTileBuffer<HIGHEST_AMOUNT_LABEL_WIDTH> highest_amount_label;
    UiTextTileBuffer<INCOME_LABEL_WIDTH> income_label;
    UiTextTileBuffer<EXPENSE_LABEL_WIDTH> expense_label;
    UiTextTileBuffer<GOLD_UNIT_WIDTH> gold_unit;
    UiTextTileBuffer<LONGEST_LIVED_ANIMAL_HEADING_WIDTH> longest_lived_animal_heading;
    UiTextTileBuffer<CHICKEN_LABEL_WIDTH> chicken_label;
    UiTextTileBuffer<COW_LABEL_WIDTH> cow_label;
    UiTextTileBuffer<SHEEP_LABEL_WIDTH> sheep_label;
    UiTextTileBuffer<YEAR_UNIT_WIDTH> year_unit;
    UiTextTileBuffer<MONTH_UNIT_WIDTH> month_unit;
    UiTextTileBuffer<DAY_UNIT_WIDTH> day_unit;
    UiTextTileBuffer<MINE_DEPTH_HEADING_WIDTH> mine_depth_heading;
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
    UiTextTileBuffer<BELOW_GROUND_LABEL_WIDTH> below_ground_label;
    UiTextTileBuffer<FLOOR_UNIT_WIDTH> floor_unit;
#elif defined(REGION_US)
    UiTextTileBuffer<MINE_DEPTH_PADDING_WIDTH> mine_depth_padding;
    UiTextTileBuffer<BELOW_GROUND_LABEL_WIDTH> below_ground_label;
#endif
    UiTextTileBuffer<MOLES_HEADING_WIDTH> moles_heading;
    UiTextTileBuffer<MOLE_COUNT_SUFFIX_WIDTH> mole_count_suffix;
    UiTextTileBuffer<CHICKEN_NAME_WIDTH> chicken_name;
    UiTextTileBuffer<COW_NAME_WIDTH> cow_name;
    UiTextTileBuffer<SHEEP_NAME_WIDTH> sheep_name;
};

struct HarvestSpriteIcon
{
    u8 const *tiles;
    u16 const *palette;
};

extern u8 const gHarvestSpriteStaidIconTiles[];
extern u16 const gHarvestSpriteStaidIconPalette[];
extern u8 const gHarvestSpriteTimidIconTiles[];
extern u16 const gHarvestSpriteTimidIconPalette[];
extern u8 const gHarvestSpriteNappyIconTiles[];
extern u16 const gHarvestSpriteNappyIconPalette[];
extern u8 const gHarvestSpriteBoldIconTiles[];
extern u16 const gHarvestSpriteBoldIconPalette[];
extern u8 const gHarvestSpriteChefIconTiles[];
extern u16 const gHarvestSpriteChefIconPalette[];
extern u8 const gHarvestSpriteAquaIconTiles[];
extern u16 const gHarvestSpriteAquaIconPalette[];
extern u8 const gHarvestSpriteHoggyIconTiles[];
extern u16 const gHarvestSpriteHoggyIconPalette[];

extern HarvestSpriteIcon const gHarvestSpriteIcons[HARVEST_SPRITE_COUNT];

extern char const gText_Records_FarmDegree[];
extern char const gText_Records_DegreeSuffix[];
#if defined(UNIFY_REGIONS) || defined(LANGUAGE_JP)
extern char const gText_Records_MiniGameSuffix[];
#endif
#ifdef UNIFY_REGIONS
extern char const gText_Records_MoleCountSuffix[];
#endif
extern char const gText_Records_NumberShipped[];
extern char const gText_Records_ShippedCountSuffix[];
extern char const gText_Records_Fishing[];
extern char const gText_Records_Name[];
extern char const gText_Records_MaximumSize[];
extern char const gText_Records_Results[];
extern char const gText_Records_FishUnit[];
extern char const gText_Records_MeterUnit[];
extern char const gText_Records_CentimeterUnit[];
extern char const gText_Records_Separator[];
extern char const gText_Records_Other[];
extern char const gText_Records_MiniGameRecords[];
extern char const gText_Records_Harvest[];
extern char const gText_Records_AnimalHusbandry[];
extern char const gText_Records_Watering[];
extern char const gText_Records_Frisbee[];
extern char const gText_Records_SecondsUnit[];
extern char const gText_Records_IncomeExpenses[];
extern char const gText_Records_HighestAmount[];
extern char const gText_Records_Earned[];
extern char const gText_Records_Used[];
extern char const gText_Records_GoldUnit[];
extern char const gText_Records_LongestLivingAnimal[];
extern char const gText_Records_Chicken[];
extern char const gText_Records_Cow[];
extern char const gText_Records_Sheep[];
extern char const gText_Records_YearsUnit[];
extern char const gText_Records_MonthsUnit[];
extern char const gText_Records_DaysUnit[];
extern char const gText_Records_MineDepth[];
extern char const gText_Records_BelowGround[];
extern char const gText_Records_FloorUnit[];
extern char const gText_Records_MolesWhacked[];

#endif // RECORDS_SCREEN_HH
