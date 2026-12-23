#include "config.h"
#include "scene_blacksmith_upgrade.hh"

char const gText_BlacksmithUpgrade_EmptyDescription[] =
    "";

char const gText_BlacksmithUpgrade_Tools[] =
    "Tools ";

char const gText_BlacksmithUpgrade_Items[] =
    "Items ";

char const gText_BlacksmithUpgrade_SelectTool[] =
    "First, select a Tool to be\r\n"
    "upgraded.{Press}";

char const gText_BlacksmithUpgrade_CursedTool[] =
    "This is...c-cursed!\r\n"
    "What are you thinking!!{Press}";

char const gText_BlacksmithUpgrade_SelectOre[] =
    "Next, select an Ore to\r\n"
    "upgrade that Tool with.{Press}";

char const gText_BlacksmithUpgrade_CannotUpgradeTool[] =
    "That can't be upgraded.{Press}";

char const gText_BlacksmithUpgrade_InvalidUpgradeOre[] =
    "You can't use that to\r\n"
    "upgrade Tools. You need\r\n"
    "a better Ore instead.{Press}";

char const gText_BlacksmithUpgrade_CannotChangeMind[] =
    "A real woman doesn't change\r\n"
    "her mind, you know.{Press}";

char const gText_BlacksmithUpgrade_InsufficientExperience[] =
    "You don't have enough\r\n"
    "experience to upgrade\r\n"
    "that Tool.{Press}";

char const gText_BlacksmithUpgrade_AlreadyUpgradedWithOre[] =
    "That Tool has already been\r\n"
    "improved with the same Ore.{Press}";

char const gText_BlacksmithUpgrade_DowngradeConfirmation[] =
    "Hmmph! What are you\r\n"
    "trying to do, downgrade\r\n"
    "your Tools?!{Press}";

char const gText_BlacksmithUpgrade_WorkOrderPrefix[] =
    "That Tool is ";

char const gText_BlacksmithUpgrade_WorkOrderGoldSuffix[] =
#ifdef UNIFY_REGIONS
    "G.\r\n"
    "It will take ";
#else
    "G.\r\n";
#endif

#ifndef UNIFY_REGIONS
char const gText_BlacksmithUpgrade_WorkOrderDaysPrefix[] =
    "and it will take ";
#endif

char const gText_BlacksmithUpgrade_WorkOrderDaysSuffix[] =
#ifdef UNIFY_REGIONS
    " day(s).\r\n"
    "Is that okay?{Press}";
#else
    " day(s).\r\n";
#endif

#ifndef UNIFY_REGIONS
char const gText_BlacksmithUpgrade_WorkOrderConfirmation[] =
    "Is that okay?{Press}";
#endif

char const gText_BlacksmithUpgrade_InsufficientGoldPageBreak[] =
    "\p";

char const gText_BlacksmithUpgrade_InsufficientGold[] =
    "Hmm....You don't have\r\n"
    "enough money!\r\n"
    "I can't do it for that.{Press}";

char const gText_BlacksmithUpgrade_ResultYes[] =
    "Yes";

char const gText_BlacksmithUpgrade_ResultNo[] =
    "No";
