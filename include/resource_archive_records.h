#ifndef RESOURCE_ARCHIVE_RECORDS_H
#define RESOURCE_ARCHIVE_RECORDS_H

#include "prelude.h"

struct IndexedResourceArchiveEntry
{
    u16 entry_count;
    u16 first_entry_index;
};

struct IndexedResourceArchiveGroupDescriptor
{
    u16 sprite_count;
    u16 sprite_first_index;
    u16 tile_unit_count;
    u16 tile_first_index;
    u16 palette_bank_count;
    u16 palette_first_index;
    u16 auxiliary_count;
    u16 auxiliary_first_index;
};

struct IndexedResourceEntry
{
    // Passed to the provider's GetGroupData slot by sprite consumers.
    u16 group_index;
    u16 duration_frames;
};

enum NavigationArrowId
{
    NAVIGATION_ARROW_UP,
    NAVIGATION_ARROW_DOWN,
    NAVIGATION_ARROW_RIGHT,
    NAVIGATION_ARROW_LEFT,
};

enum ShopQuantityArrowId
{
    SHOP_QUANTITY_ARROW_UP,
    SHOP_QUANTITY_ARROW_DOWN,
};

// Each resource defines its own array sizes. Only the loader needs the byte layout.
EXTERN_C
extern struct ActorsArchive const gActorIndexedResourceArchive;
extern struct BeachHouseSpritesArchive const gWorldBeachHouseSpriteArchive;
extern struct BlacksmithCheeseMakerArchive const gBlacksmithCheeseMakerArchive;
extern struct BlacksmithMayonnaiseMakerArchive const gBlacksmithMayonnaiseMakerArchive;
extern struct BlacksmithYarnMakerArchive const gBlacksmithYarnMakerArchive;
extern struct CalendarInterfaceArchive const gCalendarUiIndexedResourceArchive;
extern struct CalendarMarkersArchive const gCalendarMarkerIndexedResourceArchive;
extern struct ClockIndicatorsArchive const gMapClockStatusHudSpriteArchive;
extern struct CookingSeasoningMarkArchive const gCookingSeasoningMarkArchive;
extern struct DialogueChoiceCursorArchive const gDialogueChoiceCursorArchive;
extern struct DialoguePortraitsArchive const gPortraitIndexedResourceArchive;
extern struct DustPuffArchive const gMinigameDustPuffArchive;
extern struct EmotionBubblesArchive const gCharacterEmotionBubbleArchive;
extern struct EventScrollingSpritesArchive const gEventScrollingSpriteArchive;
extern struct EventStarSparkleArchive const gEventStarSparkleSpriteArchive;
extern struct FarmStatusResourceArchive const gFarmStatusMapIndexedResourceArchive;
extern struct FestivalChickenChickenIconArchive const gChickenFestivalChickenIconArchive;
extern struct FestivalChickenLeftPortraitsArchive const gChickenFestivalLeftFacingPortraitsArchive;
extern struct FestivalChickenMatchBackdropArchive const gChickenFestivalMatchBackdropArchive;
extern struct FestivalChickenRightPortraitsArchive const gChickenFestivalRightFacingPortraitArchive;
extern struct FestivalChickenRoundLabelArchive const gChickenFestivalRoundLabelArchive;
extern struct FestivalChickenVersusBadgeArchive const gChickenFestivalVersusBadgeArchive;
extern struct FestivalHorseRaceBoostArchive const gHorseRaceBoostOverlayArchive;
extern struct FestivalHorseRaceLaneMarkerArchive const gHorseRaceLaneMarkerArchive;
extern struct FestivalHorseRaceStaminaIndicatorArchive const gHorseRaceStaminaIndicatorArchive;
extern struct FestivalHorseRaceTicketMarkerArchive const gHorseRaceTicketEntryMarkerArchive;
extern struct FestivalHorseRaceTrackDustArchive const gHorseRaceTrackDustArchive;
extern struct FestivalMoonViewingArchive const gMoonViewingSpriteArchive;
extern struct FestivalNewYearSunriseArchive const gNewYearSunriseSpriteArchive;
extern struct FireplaceArchive const gWorldFireplaceSpriteArchive;
extern struct GoldenSwirlArchive const gMinigameGoldenSwirlArchive;
extern struct HandCursorArchive const gUiHandCursorArchive;
extern struct HeartIndicatorArchive const gUiHeartIndicatorArchive;
extern struct IntroSpritesArchive const gIntroSceneSmallIndexedArchive;
extern struct MainMenuArchive const gMainMenuSpriteResourceArchive;
extern struct MenuSelectionHighlightArchive const gMenuSelectionHighlightArchive;
extern struct MinigameAnimalCareFeedArchive const gAnimalCareFeedSpriteArchive;
extern struct MinigameClearBannerArchive const gMinigameClearBannerArchive;
extern struct MinigameFrisbeeDirectionArrowArchive const gFrisbeeDirectionArrowArchive;
extern struct MinigameFrisbeeGoodBannerArchive const gFrisbeeGoodBannerArchive;
extern struct MinigameFrisbeeInterfaceArchive const gFrisbeeInterfaceSpriteArchive;
extern struct MinigameMissBannerArchive const gMinigameMissBannerArchive;
extern struct MinigamePauseBannerArchive const gMinigamePauseBannerArchive;
extern struct MinigameStartBannerArchive const gMinigameStartBannerArchive;
extern struct MinigameWateringSeedlingArchive const gWateringMinigameSeedlingArchive;
extern struct MinigameWateringSoilArchive const gWateringMinigameSoilTileArchive;
extern struct NavigationArrowArchive const gUiNavigationArrowArchive;
extern struct ObjectIconsArchive const gCommonIndexedResourceArchive;
extern struct ShopQuantityArrowArchive const gShopQuantityArrowArchive;
extern struct SpecialMerchantRecordPlayerArchive const gSpecialMerchantRecordPlayerArchive;
extern struct TelevisionArchive const gWorldTelevisionProgramArchive;
extern struct TownMapSpritesArchive const gWorldMapSpriteArchive;
extern struct WeatherRainArchive const gWorldRainSpriteArchive;
extern struct WeatherSnowArchive const gWorldSnowSpriteArchive;
EXTERN_C_END

#endif // RESOURCE_ARCHIVE_RECORDS_H
