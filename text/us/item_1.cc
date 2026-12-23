#include "item.hh"

// Default display text for invalid Item data.
static char const gBrokenToolName[] =
    "Broken Tool";

static char const gNoExplanation[] =
    "No Explanation";

static char const gBrokenFoodName[] =
    "Broken Food";

static char const gBrokenArticleName[] =
    "Broken Article";

static char const gBrokenShipmentName[] =
    "Broken Shipment";

char const gText_Item_Tool_IronSickle_Name[] =
    "Iron Sickle";

char const gText_Item_Tool_IronSickle_Description[] =
    "Sickle\r\n"
    "Good for cutting grass or\r\n"
    "weeds. Also cuts crops!";

char const gText_Item_Tool_CopperSickle_Name[] =
    "Copper Sickle";

char const gText_Item_Tool_CopperSickle_Description[] =
    "Copper Sickle\r\n"
    "Good for cutting grass or\r\n"
    "weeds. Also cuts crops!";

char const gText_Item_Tool_SilverSickle_Name[] =
    "Silver Sickle";

char const gText_Item_Tool_SilverSickle_Description[] =
    "Silver Sickle\r\n"
    "Good for cutting grass or\r\n"
    "weeds. Also cuts crops!";

char const gText_Item_Tool_GoldSickle_Name[] =
    "Gold Sickle";

char const gText_Item_Tool_GoldSickle_Description[] =
    "Gold Sickle\r\n"
    "Good for cutting grass or\r\n"
    "weeds. Also cuts crops!";

char const gText_Item_Tool_MystrileSickle_Name[] =
    "Mystrile Sickle";

char const gText_Item_Tool_MystrileSickle_Description[] =
    "Mystrile Sickle\r\n"
    "Good for cutting grass or\r\n"
    "weeds. Also cuts crops!";

char const gText_Item_Tool_CursedSickle_Name[] =
    "Cursed Sickle";

char const gText_Item_Tool_CursedSickle_Description[] =
    "Cursed Sickle\r\n"
    "Once equipped, go to church\r\n"
    "to remove it.";

char const gText_Item_Tool_BlessedSickle_Name[] =
    "Blessed Sickle";

char const gText_Item_Tool_BlessedSickle_Description[] =
    "Blessed Sickle\r\n"
    "A Sickle whose curse has\r\n"
    "been removed!";

char const gText_Item_Tool_MythicSickle_Name[] =
    "Mythic Sickle";

char const gText_Item_Tool_MythicSickle_Description[] =
    "Mythic Sickle\r\n"
    "Good for cutting grass or\r\n"
    "weeds. Also cuts crops!";

char const gText_Item_Tool_IronHoe_Name[] =
    "Iron Hoe";

char const gText_Item_Tool_IronHoe_Description[] =
    "Hoe\r\n"
    "Till earth, sown fields,\r\n"
    "or grass right after mown.";

char const gText_Item_Tool_CopperHoe_Name[] =
    "Copper Hoe";

char const gText_Item_Tool_CopperHoe_Description[] =
    "Copper Hoe\r\n"
    "Till earth, sown fields,\r\n"
    "or grass right after mown.";

char const gText_Item_Tool_SilverHoe_Name[] =
    "Silver Hoe";

char const gText_Item_Tool_SilverHoe_Description[] =
    "Silver Hoe\r\n"
    "Till earth, sown fields,\r\n"
    "or grass right after mown.";

char const gText_Item_Tool_GoldHoe_Name[] =
    "Gold Hoe";

char const gText_Item_Tool_GoldHoe_Description[] =
    "Gold Hoe\r\n"
    "Till earth, sown fields,\r\n"
    "or grass right after mown.";

char const gText_Item_Tool_MystrileHoe_Name[] =
    "Mystrile Hoe";

char const gText_Item_Tool_MystrileHoe_Description[] =
    "Mystrile Hoe\r\n"
    "Till earth, sown fields,\r\n"
    "or grass after mown.";

char const gText_Item_Tool_CursedHoe_Name[] =
    "Cursed Hoe";

char const gText_Item_Tool_CursedHoe_Description[] =
    "Cursed Hoe\r\n"
    "Once equipped, go to church\r\n"
    "to remove it.";

char const gText_Item_Tool_BlessedHoe_Name[] =
    "Blessed Hoe";

char const gText_Item_Tool_BlessedHoe_Description[] =
    "Blessed Hoe\r\n"
    "A Hoe whose curse has\r\n"
    "been removed!";

char const gText_Item_Tool_MythicHoe_Name[] =
    "Mythic Hoe";

char const gText_Item_Tool_MythicHoe_Description[] =
    "Mythic Hoe\r\n"
    "Till earth, sown fields,\r\n"
    "or grass after mown.";

char const gText_Item_Tool_IronAxe_Name[] =
    "Iron Axe";

char const gText_Item_Tool_IronAxe_Description[] =
    "Axe\r\n"
    "Chop Branches into Lumber.\r\n"
    "Can't break apart Stumps.";

char const gText_Item_Tool_CopperAxe_Name[] =
    "Copper Axe";

char const gText_Item_Tool_CopperAxe_Description[] =
    "Copper Axe\r\n"
    "Chop Branches\r\n"
    "or Stumps into Lumber.";

char const gText_Item_Tool_SilverAxe_Name[] =
    "Silver Axe";

char const gText_Item_Tool_SilverAxe_Description[] =
    "Silver Axe\r\n"
    "Chop Branches or Stumps \r\n"
    "into Lumber.";

char const gText_Item_Tool_GoldAxe_Name[] =
    "Gold Axe";

char const gText_Item_Tool_GoldAxe_Description[] =
    "Gold Axe\r\n"
    "Chop Branches or Stumps \r\n"
    "into Lumber.";

char const gText_Item_Tool_MystrileAxe_Name[] =
    "Mystrile Axe";

char const gText_Item_Tool_MystrileAxe_Description[] =
    "Mystrile Axe\r\n"
    "Chop Branches or Stumps \r\n"
    "into Lumber.";

char const gText_Item_Tool_CursedAxe_Name[] =
    "Cursed Axe";

char const gText_Item_Tool_CursedAxe_Description[] =
    "Cursed Axe\r\n"
    "Once equipped, go to church\r\n"
    "to remove it.";

char const gText_Item_Tool_BlessedAxe_Name[] =
    "Blessed Axe";

char const gText_Item_Tool_BlessedAxe_Description[] =
    "Blessed Axe\r\n"
    "An Axe whose curse has\r\n"
    "been removed!";

char const gText_Item_Tool_MythicAxe_Name[] =
    "Mythic Axe";

char const gText_Item_Tool_MythicAxe_Description[] =
    "Mythic Axe\r\n"
    "Chop Branches or Stumps \r\n"
    "into Lumber.";

char const gText_Item_Tool_IronHammer_Name[] =
    "Iron Hammer";

char const gText_Item_Tool_IronHammer_Description[] =
    "Hammer\r\n"
    "Smash Stones or fences.\r\n"
    "Prepare fields for tilling.";

char const gText_Item_Tool_CopperHammer_Name[] =
    "Copper Hammer";

char const gText_Item_Tool_CopperHammer_Description[] =
    "Copper Hammer\r\n"
    "Smash Stones, large Stones, \r\n"
    "or fences. Prepare  fields.";

char const gText_Item_Tool_SilverHammer_Name[] =
    "Silver Hammer";

char const gText_Item_Tool_SilverHammer_Description[] =
    "Silver Hammer\r\n"
    "Good for smashing small, \r\n"
    "large and huge Stones.";

char const gText_Item_Tool_GoldHammer_Name[] =
    "Gold Hammer";

char const gText_Item_Tool_GoldHammer_Description[] =
    "Gold Hammer\r\n"
    "Smash Stones of all sizes\r\n"
    "and fences. Prepare fields.";

char const gText_Item_Tool_MystrileHammer_Name[] =
    "Mystrile Hammer";

char const gText_Item_Tool_MystrileHammer_Description[] =
    "Mystrile Hammer\r\n"
    "Smash Stones of all sizes\r\n"
    "and fences. Prepare fields.";

char const gText_Item_Tool_CursedHammer_Name[] =
    "Cursed Hammer";

char const gText_Item_Tool_CursedHammer_Description[] =
    "Cursed Hammer\r\n"
    "Once equipped, go to Church\r\n"
    "to remove it.";

char const gText_Item_Tool_BlessedHammer_Name[] =
    "Blessed Hammer";

char const gText_Item_Tool_BlessedHammer_Description[] =
    "Blessed Hammer\r\n"
    "A Hammer whose curse \r\n"
    "has been removed!";

char const gText_Item_Tool_MythicHammer_Name[] =
    "Mythic Hammer";

char const gText_Item_Tool_MythicHammer_Description[] =
    "Mythic Hammer\r\n"
    "Smash Stones of all sizes\r\n"
    "and fences. Prepare fields.";

char const gText_Item_Tool_WateringCan_Name[] =
    "Watering Can";

char const gText_Item_Tool_WateringCan_Description[] =
    "Watering Can\r\n"
    "Water crops.\r\n"
    "";

char const gText_Item_Tool_CopperWateringCan_Name[] =
    "Copper Watering Can";

char const gText_Item_Tool_CopperWateringCan_Description[] =
    "Copper Watering Can\r\n"
    "Water crops.\r\n"
    "";

char const gText_Item_Tool_SilverWateringCan_Name[] =
    "Silver Watering Can";

char const gText_Item_Tool_SilverWateringCan_Description[] =
    "Silver Watering Can\r\n"
    "Water crops.\r\n"
    "";

char const gText_Item_Tool_GoldWateringCan_Name[] =
    "Gold Watering Can";

char const gText_Item_Tool_GoldWateringCan_Description[] =
    "Gold Watering Can\r\n"
    "Water crops.\r\n"
    "";

char const gText_Item_Tool_MystrileWateringCan_Name[] =
    "Mystrile Watering Can";

char const gText_Item_Tool_MystrileWateringCan_Description[] =
    "Mystrile Watering Can\r\n"
    "Water crops.\r\n"
    "";

char const gText_Item_Tool_CursedWateringCan_Name[] =
    "Cursed Watering Can";

char const gText_Item_Tool_CursedWateringCan_Description[] =
    "Cursed Watering Can\r\n"
    "Once equipped, go to Church\r\n"
    "to remove it.";

char const gText_Item_Tool_BlessedWateringCan_Name[] =
    "Blessed Watering Can";

char const gText_Item_Tool_BlessedWateringCan_Description[] =
    "Blessed Watering Can\r\n"
    "Curse has been removed!\r\n"
    "";

char const gText_Item_Tool_MythicWateringCan_Name[] =
    "Mythic Watering Can";

char const gText_Item_Tool_MythicWateringCan_Description[] =
    "Mythic Watering Can\r\n"
    "Water crops.\r\n"
    "";

char const gText_Item_Tool_FishingRod_Name[] =
    "Fishing Rod";

extern char const gText_Item_Tool_FishingRod_Description[] =
    "Fishing Rod\r\n"
    "For fishing.";

char const gText_Item_Tool_CopperFishingRod_Name[] =
    "Copper Fishing Rod";

char const gText_Item_Tool_CopperFishingRod_Description[] =
    "Copper Fishing Rod\r\n"
    "For fishing.\r\n"
    "";

char const gText_Item_Tool_SilverFishingRod_Name[] =
    "Silver Fishing Rod";

char const gText_Item_Tool_SilverFishingRod_Description[] =
    "Silver Fishing Rod\r\n"
    "For fishing.\r\n"
    "";

char const gText_Item_Tool_GoldFishingRod_Name[] =
    "Gold Fishing Rod";

char const gText_Item_Tool_GoldFishingRod_Description[] =
    "Gold Fishing Rod\r\n"
    "For fishing.\r\n"
    "";

char const gText_Item_Tool_MystrileFishingRod_Name[] =
    "Mystrile Fishing Rod";

char const gText_Item_Tool_MystrileFishingRod_Description[] =
    "Mystrile Fishing Rod\r\n"
    "For fishing.\r\n"
    "";

char const gText_Item_Tool_CursedFishingRod_Name[] =
    "Cursed Fishing Rod";

char const gText_Item_Tool_CursedFishingRod_Description[] =
    "Cursed Fishing Rod\r\n"
    "Once equipped, go to Church\r\n"
    "to remove it.";

char const gText_Item_Tool_BlessedFishingRod_Name[] =
    "Blessed Fishing Rod";

char const gText_Item_Tool_BlessedFishingRod_Description[] =
    "Blessed Fishing Rod\r\n"
    "A Fishing Rod whose curse \r\n"
    "has been removed!";

char const gText_Item_Tool_MythicFishingRod_Name[] =
    "Mythic Fishing Rod";

char const gText_Item_Tool_MythicFishingRod_Description[] =
    "Mythic Fishing Rod\r\n"
    "For fishing.\r\n"
    "";

char const gText_Item_Tool_CowMiraclePotion_Name[] =
    "Cow Miracle Potion";

char const gText_Item_Tool_CowMiraclePotion_Description[] =
    "Cow Miracle Potion\r\n"
    "Use to impregnate adult \r\n"
    "Cows.";

char const gText_Item_Tool_SheepMiraclePotion_Name[] =
    "Sheep Miracle Potion";

char const gText_Item_Tool_SheepMiraclePotion_Description[] =
    "Sheep Miracle Potion\r\n"
    "Use to impregnate adult \r\n"
    "Sheep.";

char const gText_Item_Tool_TurnipSeeds_Name[] =
    "Turnip Seeds";

char const gText_Item_Tool_TurnipSeeds_Description[] =
    "Turnip Seeds\r\n"
    "Plant in Spring.\r\n"
    "";

char const gText_Item_Tool_PotatoSeeds_Name[] =
    "Potato Seeds";

char const gText_Item_Tool_PotatoSeeds_Description[] =
    "Potato Seeds\r\n"
    "Plant in Spring.\r\n"
    "";

char const gText_Item_Tool_CucumberSeeds_Name[] =
    "Cucumber Seeds";

char const gText_Item_Tool_CucumberSeeds_Description[] =
    "Cucumber Seeds\r\n"
    "Plant in Spring.\r\n"
    "";

char const gText_Item_Tool_StrawberrySeeds_Name[] =
    "Strawberry Seeds";

char const gText_Item_Tool_StrawberrySeeds_Description[] =
    "Strawberry Seeds\r\n"
    "Plant in Spring.\r\n"
    "";

char const gText_Item_Tool_CabbageSeeds_Name[] =
    "Cabbage Seeds";

char const gText_Item_Tool_CabbageSeeds_Description[] =
    "Cabbage Seeds\r\n"
    "Plant in Spring.\r\n"
    "";

char const gText_Item_Tool_TomatoSeeds_Name[] =
    "Tomato Seeds";

char const gText_Item_Tool_TomatoSeeds_Description[] =
    "Tomato Seeds\r\n"
    "Plant in Summer.\r\n"
    "";

char const gText_Item_Tool_CornSeeds_Name[] =
    "Corn Seeds";

char const gText_Item_Tool_CornSeeds_Description[] =
    "Corn Seeds\r\n"
    "Plant in Summer.\r\n"
    "";

char const gText_Item_Tool_OnionSeeds_Name[] =
    "Onion Seeds";

char const gText_Item_Tool_OnionSeeds_Description[] =
    "Onion Seeds\r\n"
    "Plant in Summer.\r\n"
    "";

char const gText_Item_Tool_PumpkinSeeds_Name[] =
    "Pumpkin Seeds";

char const gText_Item_Tool_PumpkinSeeds_Description[] =
    "Pumpkin Seeds\r\n"
    "Plant in Summer.\r\n"
    "";

char const gText_Item_Tool_PineappleSeeds_Name[] =
    "Pineapple Seeds";

char const gText_Item_Tool_PineappleSeeds_Description[] =
    "Pineapple Seeds\r\n"
    "Plant in Summer.\r\n"
    "";

char const gText_Item_Tool_EggplantSeeds_Name[] =
    "Eggplant Seeds";

char const gText_Item_Tool_EggplantSeeds_Description[] =
    "Eggplant Seeds\r\n"
    "Plant in Fall.\r\n"
    "";

char const gText_Item_Tool_CarrotSeeds_Name[] =
    "Carrot Seeds";

char const gText_Item_Tool_CarrotSeeds_Description[] =
    "Carrot Seeds\r\n"
    "Plant in Fall.\r\n"
    "";

char const gText_Item_Tool_SweetPotatoSeeds_Name[] =
    "Sweet Potato Seeds";

char const gText_Item_Tool_SweetPotatoSeeds_Description[] =
    "Sweet Potato Seeds\r\n"
    "Plant in Fall.\r\n"
    "";

char const gText_Item_Tool_SpinachSeeds_Name[] =
    "Spinach Seeds";

char const gText_Item_Tool_SpinachSeeds_Description[] =
    "Spinach Seeds\r\n"
    "Plant in Fall.\r\n"
    "";

char const gText_Item_Tool_GreenPepperSeeds_Name[] =
    "Green Pepper Seeds";

char const gText_Item_Tool_GreenPepperSeeds_Description[] =
    "Green Pepper Seeds\r\n"
    "Plant in Fall.\r\n"
    "";

char const gText_Item_Tool_GrassSeeds_Name[] =
    "Grass Seeds";

char const gText_Item_Tool_GrassSeeds_Description[] =
    "Grass Seeds\r\n"
    "Plant any season but Winter.\r\n"
    "";

char const gText_Item_Tool_MoonDropSeeds_Name[] =
    "Moon Drop Seeds";

extern char const gText_Item_Tool_MoonDropSeeds_Description[] =
    "Moon Drop Seeds\r\n"
    "Plant in Spring.\r\n";

char const gText_Item_Tool_PinkCatSeeds_Name[] =
    "Pink Cat Seeds";

extern char const gText_Item_Tool_PinkCatSeeds_Description[] =
    "Pink Cat Seeds\r\n"
    "Plant in Summer.\r\n";

char const gText_Item_Tool_MagicSeeds_Name[] =
    "Magic Red Seeds";

char const gText_Item_Tool_MagicSeeds_Description[] =
    "Magic Red Seeds\r\n"
    "Plant in Fall.\r\n";

char const gText_Item_Tool_ToyFlowerSeeds_Name[] =
    "Toy Flower Seeds";

char const gText_Item_Tool_ToyFlowerSeeds_Description[] =
    "Toy Flower Seeds\r\n"
    "Plant in Spring.\r\n"
    "";

char const gText_Item_Tool_Brush_Name[] =
    "Brush";

char const gText_Item_Tool_Brush_Description[] =
    "Brush\r\n"
    "A Tool for brushing Cows, \r\n"
    "Sheep, or Horses.";

char const gText_Item_Tool_Milker_Name[] =
    "Milker";

char const gText_Item_Tool_Milker_Description[] =
    "Milker\r\n"
    "A Tool for milking cows.\r\n";

char const gText_Item_Tool_Clipper_Name[] =
    "Clipper";

char const gText_Item_Tool_Clipper_Description[] =
    "Clipperl\r\n"
    "A Tool for shearing Wool\r\n"
    "from adult Sheep.";

char const gText_Item_Tool_Bell_Name[] =
    "Bell";

char const gText_Item_Tool_Bell_Description[] =
    "Bell\r\n"
    "Ring the Bell to call Cows\r\n"
    "and Sheep to you.";

char const gText_Item_Tool_AnimalMedicine_Name[] =
    "Animal Medicine";

char const gText_Item_Tool_AnimalMedicine_Description[] =
    "Animal Medicine\r\n"
    "Use to cure sick livestock.\r\n"
    "";

char const gText_Item_Tool_BlueFeather_Name[] =
    "Blue Feather";

char const gText_Item_Tool_BlueFeather_Description[] =
    "Blue Feather\r\n"
    "Use it to propose to that\r\n"
    "special boy.";

char const gText_Item_Tool_Pedometer_Name[] =
    "Pedometer";

char const gText_Item_Tool_Pedometer_Description[] =
    "Pedometer\r\n"
    ""
    "";

char const gText_Item_Tool_TeleportStone_Name[] =
    "Teleport Stone";

char const gText_Item_Tool_TeleportStone_Description[] =
    "Teleport Stone\r\n"
    "Teleport to a location of\r\n"
    "your choice.";

char const gText_Item_Tool_GemOfTheGoddess_Name[] =
    "Gem of the Goddess";

char const gText_Item_Tool_GemOfTheGoddess_Description[] =
    "Gem of the Goddess\r\n"
    "Recuperate Stamina \r\n"
    "over time.";

char const gText_Item_Tool_GemOfTheKappa_Name[] =
    "Gem of the Kappa";

char const gText_Item_Tool_GemOfTheKappa_Description[] =
    "Gem of the Kappa\r\n"
    "Recuperate Fatigue \r\n"
    "over time.";

char const gText_Item_Tool_GemOfTruth_Name[] =
    "Gem of Truth";

char const gText_Item_Tool_GemOfTruth_Description[] =
    "Gem of Truth\r\n"
    "Displays your Stamina\r\n"
    "and Fatigue.";
