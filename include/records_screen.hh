#ifndef RECORDS_SCREEN_HH
#define RECORDS_SCREEN_HH

#include "prelude.h"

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
#if defined(REGION_JP)
extern char const gText_Records_Girl[];
#endif
extern char const gText_Records_Points[];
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
