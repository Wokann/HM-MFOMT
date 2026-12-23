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
    RecordsScreenPage(ScrollMenu * menu, GameStateSaveImage * image,
        u32 rows, char const * title);
    virtual ~RecordsScreenPage();
    virtual u32 Draw();

    u32 GetBestMinigameSprite(HarvestSprite::Task task) const;

    RecordsScreenTextRow text_rows[120];
    RecordsScreenTextTileBuffer text_buffers[8];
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

    UiTextTileBuffer<4> name_heading;
#if defined(LANGUAGE_JP)
    UiTextTileBuffer<10> maximum_size_heading;
    UiTextTileBuffer<4> results_heading;
    UiTextTileBuffer<2> fish_unit;
#elif defined(LANGUAGE_US)
    UiTextTileBuffer<12> maximum_size_heading;
    UiTextTileBuffer<8> results_heading;
    UiTextTileBuffer<4> fish_unit;
#endif
    UiTextTileBuffer<2> meter_unit;
    UiTextTileBuffer<4> centimeter_unit;
    UiTextTileBuffer<2> count_suffix;
};

struct OtherRecordsPage : RecordsScreenPage {
    OtherRecordsPage(ScrollMenu * menu, GameStateSaveImage * image);
    virtual u32 Draw();
    void DrawAnimalLifetime(u32 days, u32 row);
    UiTextTileBuffer<26> mini_game_heading;
#if defined(LANGUAGE_JP)
    UiTextTileBuffer<4> harvest_label;
    UiTextTileBuffer<8> animal_care_label;
    UiTextTileBuffer<6> watering_label;
    UiTextTileBuffer<10> frisbee_label;
#elif defined(LANGUAGE_US)
    UiTextTileBuffer<8> harvest_label;
    UiTextTileBuffer<16> animal_care_label;
    UiTextTileBuffer<8> watering_label;
    UiTextTileBuffer<8> frisbee_label;
#endif
    UiTextTileBuffer<2> count_suffix;
    UiTextTileBuffer<2> meter_unit;
    UiTextTileBuffer<4> centimeter_unit;
#if defined(LANGUAGE_JP)
    UiTextTileBuffer<2> seconds_unit;
#elif defined(LANGUAGE_US)
    UiTextTileBuffer<4> seconds_unit;
#endif
    UiTextTileBuffer<26> income_expenses_heading;
#if defined(LANGUAGE_JP)
    UiTextTileBuffer<8> highest_amount_label;
#elif defined(LANGUAGE_US)
    UiTextTileBuffer<14> highest_amount_label;
#endif
    UiTextTileBuffer<8> income_label;
    UiTextTileBuffer<8> expense_label;
    UiTextTileBuffer<2> gold_unit;
    UiTextTileBuffer<26> longest_lived_animal_heading;
#if defined(LANGUAGE_JP)
    UiTextTileBuffer<2> chicken_label;
    UiTextTileBuffer<2> cow_label;
    UiTextTileBuffer<2> sheep_label;
    UiTextTileBuffer<2> year_unit;
    UiTextTileBuffer<4> month_unit;
#elif defined(LANGUAGE_US)
    UiTextTileBuffer<8> chicken_label;
    UiTextTileBuffer<4> cow_label;
    UiTextTileBuffer<6> sheep_label;
    UiTextTileBuffer<6> year_unit;
    UiTextTileBuffer<2> month_unit;
#endif
    UiTextTileBuffer<2> day_unit;
    UiTextTileBuffer<26> mine_depth_heading;
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
    UiTextTileBuffer<4> below_ground_label;
#ifdef UNIFY_REGIONS
    UiTextTileBuffer<20> floor_unit;
#else
    UiTextTileBuffer<2> floor_unit;
#endif
#elif defined(REGION_US)
    UiTextTileBuffer<4> mine_depth_padding;
    UiTextTileBuffer<20> below_ground_label;
#endif
    UiTextTileBuffer<24> moles_heading;
    UiTextTileBuffer<2> mole_count_suffix;
    UiTextTileBuffer<12> chicken_name;
    UiTextTileBuffer<12> cow_name;
    UiTextTileBuffer<12> sheep_name;
};

struct RecordsScreenTaskResourcePair
{
    u8 const *tiles;
    u16 const *palette;
};

extern u8 const gRecordsMinigameTask00Tiles[];
extern u16 const gRecordsMinigameTask00Palette[];
extern u8 const gRecordsMinigameTask01Tiles[];
extern u16 const gRecordsMinigameTask01Palette[];
extern u8 const gRecordsMinigameTask02Tiles[];
extern u16 const gRecordsMinigameTask02Palette[];
extern u8 const gRecordsMinigameTask03Tiles[];
extern u16 const gRecordsMinigameTask03Palette[];
extern u8 const gRecordsMinigameTask04Tiles[];
extern u16 const gRecordsMinigameTask04Palette[];
extern u8 const gRecordsMinigameTask05Tiles[];
extern u16 const gRecordsMinigameTask05Palette[];
extern u8 const gRecordsMinigameTask06Tiles[];
extern u16 const gRecordsMinigameTask06Palette[];

extern RecordsScreenTaskResourcePair const gRecordsScreenMinigameTaskResources[];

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
