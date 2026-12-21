#include "town_map.hh"

char const gText_TownMap_PlayerFarmNameSuffix[] =
    " Farm\r\n";

char const gText_TownMap_PlayerFarmDescription[] =
    "This is your house.";

char const gText_TownMap_PlayerFarmLabel[] =
    " Farm";

char const gText_TownMap_MountainCottageLabel[] =
    "Mountain Cottage";

char const gText_TownMap_SeasideCottageLabel[] =
    "Seaside Cottage";

char const gText_TownMap_TownCottageLabel[] =
    "Town Cottage";

char const gText_TownMap_TimeWindowSeasonDescription[] =
    "Time Window\r\n"
    "This is the present season.";

char const gText_TownMap_TimeWindowDateDescription[] =
    "Time Window\r\n"
    "This is today's date.";

char const gText_TownMap_TimeWindowDayDescription[] =
    "Time Window\r\n"
    "This is today's day.";

char const gText_TownMap_TimeWindowTimeDescription[] =
    "Time Window\r\n"
    "This is the current time.";

char const gText_TownMap_TimeWindowWeatherDescription[] =
    "Time Window\r\n"
    "This is today's weather.";

char const gText_TownMap_TimeWindowLabel[] =
    "Time Window";

char const gText_TownMap_BasilHouseLabel[] =
    "Basil's House";

char const gText_TownMap_MaryLibraryDescription[] =
    "Mary's Library \r\n"
    "There are many books.";

char const gText_TownMap_MaryLibraryHours[] =
    "Mary's Library\r\n"
    "Hours: 10AM-4PM\r\n"
    "Closed: Mondays";

char const gText_TownMap_EllenHouseLabel[] =
    "Ellen's House";

char const gText_TownMap_MayorHouseLabel[] =
    "Mayor's House";

char const gText_TownMap_SupermarketDescription[] =
    "Supermarket\r\n"
    "Has many things, including \r\n"
    "seeds and ingredients.";

char const gText_TownMap_SupermarketHours[] =
    "Supermarket\r\n"
    "Hours: 9AM-5PM\r\n"
    "Closed: Tuesdays, Sundays";

char const gText_TownMap_MineralClinicDescription[] =
    "Mineral Clinic\r\n"
    "Get examined or buy\r\n"
    "medicine.";

char const gText_TownMap_MineralClinicHours[] =
    "Mineral Clinic\r\n"
    "Hours: 9AM-4PM\r\n"
    "Closed: Wednesdays";

char const gText_TownMap_ChurchDescription[] =
    "Church\r\n"
    "Weddings, funerals and also\r\n"
    "confessionals are here.";

char const gText_TownMap_ChurchHours[] =
    "Church\r\n"
    "Time: 10AM-7PM";

char const gText_TownMap_AjaWineryDescription[] =
    "Aja Winery\r\n"
    "Duke and his wife sell \r\n"
    "both juice and wine.";

char const gText_TownMap_AjaWineryHours[] =
    "Aja Winery\r\n"
    "Hours: 10AM-Noon\r\n"
    "Closed: Saturdays";

char const gText_TownMap_DukeCellarLabel[] =
    "Duke's Cellar";

char const gText_TownMap_DougsInnDescription[] =
    "Doug's Inn. Doug serves food\r\n"
    "during the day and liquor at\r\n"
    "night. He also has a phone.";

char const gText_TownMap_DougsInnHours[] =
    "Doug's Inn\r\n"
    "Hours: 8AM-9PM\r\n"
    "Closed: Never";

char const gText_TownMap_HarvestSpritesHomeDescription[] =
    "Harvest Sprites' Home\r\n"
    "A small house behind the \r\n"
    "Church.";

char const gText_TownMap_HarvestSpritesHomeHours[] =
    "Harvest Sprites' House\r\n"
    "Time: 9AM-6PM";

char const gText_TownMap_ZackHouseDescription[] =
    "Zack's House\r\n"
    "The merchant Won also \r\n"
    "lives here.";

char const gText_TownMap_ZackHouseLabel[] =
    "Zack's House";

char const gText_TownMap_KaiSeasideLodgeDescription[] =
    "Kai's Seaside Lodge\r\n"
    "Open only in Summer";

char const gText_TownMap_KaiSeasideLodgeHours[] =
    "Kai's Seaside Lodge\r\n"
    "Hours: 11AM-1PM\r\n"
    "       5PM-7PM";

char const gText_TownMap_SaibaraBlacksmithDescription[] =
    "Saibara the Blacksmith\r\n"
    "Makes many things for you\r\n"
    "if you give him the Ore.";

char const gText_TownMap_SaibaraBlacksmithHours[] =
    "Saibara the Blacksmith\r\n"
    "Hours: 10AM-4PM\r\n"
    "Closed: Thursdays";

char const gText_TownMap_YodelFarmDescription[] =
    "Yodel Farm\r\n"
    "Sells Cows and Sheep.";

char const gText_TownMap_YodelFarmHours[] =
    "Yodel Farm\r\n"
    "Hours: 10AM-3PM\r\n"
    "Closed: Mondays";

char const gText_TownMap_PoultryFarmDescription[] =
    "Poultry Farm\r\n"
    "Sells Chickens.";

char const gText_TownMap_PoultryFarmHours[] =
    "Poultry Farm\r\n"
    "Hours: 11AM-4PM\r\n"
    "Closed: Sundays";

char const gText_TownMap_WoodcutterHouseDescription[] =
    "Woodcutter's House\r\n"
    "Sells Lumber, and can \r\n"
    "expand your house.";

char const gText_TownMap_WoodcutterHouseHours[] =
    "Woodcutter's House\r\n"
    "Hours: 11AM-4PM\r\n"
    "Closed: Saturdays";

char const gText_TownMap_LakeMineDescription[] =
    "Lake Mine\r\n"
    "You can mine many\r\n"
    "things here.";

char const gText_TownMap_LakeMineLabel[] =
    "Lake Mine";

char const gText_TownMap_SpringMineDescription[] =
    "Spring Mine\r\n"
    "You can mine many\r\n"
    "things here.";

char const gText_TownMap_SpringMineLabel[] =
    "Spring Mine";

char const gText_TownMap_HotSpringDescription[] =
    "Hot Spring\r\n"
    "Recuperate Stamina and\r\n"
    "Fatigue.";

char const gText_TownMap_HotSpringLabel[] =
    "Hot Spring";

char const gText_TownMap_Empty[] =
    "";

char const gText_TownMap_NorthMineralTownDescription[] =
    "North Side of Mineral Town\r\n"
    "Lots of shops and homes.";

char const gText_TownMap_NorthMineralTownLabel[] =
    "North Side of Mineral Town";

char const gText_TownMap_RearChurchDescription[] =
    "Rear of Church\r\n"
    "Harvest Sprites' home \r\n"
    "is here.";

char const gText_TownMap_RearChurchLabel[] =
    "Rear of Church";

char const gText_TownMap_RoseSquareDescription[] =
    "Rose Square\r\n"
    "Many events are held here.";

char const gText_TownMap_RoseSquareLabel[] =
    "Rose Square";

char const gText_TownMap_MineralBeachDescription[] =
    "Dock";

char const gText_TownMap_MineralBeachLabel[] =
    "Mineral Beach";

char const gText_TownMap_SouthMineralTownDescription[] =
    "South Side of Mineral Town\r\n"
    "Yodel Farm, Poultry Farm, \r\n"
    "and Blacksmith are here.";

char const gText_TownMap_SouthMineralTownLabel[] =
    "South Side of Mineral Town";

char const gText_TownMap_ForestDescription[] =
    "Forest\r\n"
    "The Woodcutter's House\r\n"
    "is here.";

char const gText_TownMap_ForestLabel[] =
    "Forest";

char const gText_TownMap_MothersHillPeakDescription[] =
    "Peak of Mother's Hill\r\n"
    "There's a great view\r\n"
    "from here.";

char const gText_TownMap_MothersHillPeakLabel[] =
    "Peak of Mother's Hill";

char const gText_TownMap_MothersHillDescription[] =
    "Mother's Hill\r\n"
    "The Harvest Goddess is said\r\n"
    "to live in the spring.";

char const gText_TownMap_MothersHillLabel[] =
    "Mother's Hill";
