#include "scene_blacksmith_upgrade.hh"

char const gText_BlacksmithUpgrade_EmptyDescription[] =
    "";

char const gText_BlacksmithUpgrade_Tools[] =
    "装備";

char const gText_BlacksmithUpgrade_Items[] =
    "持ち物";

char const gText_BlacksmithUpgrade_SelectTool[] =
    "まず、改造させたい道具を選ぶ\r\n"
    "のだ。{Press}";

char const gText_BlacksmithUpgrade_CursedTool[] =
    "の…呪われているではないか！\r\n"
    "な…何を考えておる！！！{Press}";

char const gText_BlacksmithUpgrade_SelectOre[] =
    "次に、その道具を改造する鉱石\r\n"
    "を選ぶのだ。{Press}";

char const gText_BlacksmithUpgrade_CannotUpgradeTool[] =
    "それは改造できんぞ。{Press}";

char const gText_BlacksmithUpgrade_InvalidUpgradeOre[] =
    "それは道具の改造には使えない\r\n"
    "のだ。道具を改造するにはそれ\r\n"
    "なりの鉱石が必要なのだ。{Press}";

extern char const gText_SceneBlacksmithUpgrade_09[] =
    "女が一度決めたことは、\r\n"
    "そう変えるものではないぞ。{Press}";

char const gText_BlacksmithUpgrade_InsufficientExperience[] =
    "その道具を改造するには\r\n"
    "経験が足りないぞ。{Press}";

char const gText_BlacksmithUpgrade_AlreadyUpgradedWithOre[] =
    "その道具はすでに、同じ鉱石を\r\n"
    "使って強くしたものだ。{Press}";

char const gText_BlacksmithUpgrade_DowngradeConfirmation[] =
    "ふん…、それではかえって道具\r\n"
    "が悪くなってしまうぞ。\r\n"
    "いいのか？{Press}";

char const gText_BlacksmithUpgrade_WorkOrderPrefix[] =
    "その道具は、\r\n";

char const gText_BlacksmithUpgrade_WorkOrderGoldSuffix[] =
    "Ｇで";

char const gText_BlacksmithUpgrade_WorkOrderDaySuffix[] =
    "日かかるぞ。\r\n"
    "よろしいかな？{Press}";

char const gText_BlacksmithUpgrade_InsufficientGoldPageBreak[] =
    "\p";

char const gText_BlacksmithUpgrade_InsufficientGold[] =
    "…………………\r\n"
    "金が足りんぞ？\r\n"
    "その金額では受けられんな。{Press}";

char const gText_BlacksmithUpgrade_ResultYes[] =
    "はい";

char const gText_BlacksmithUpgrade_ResultNo[] =
    "いいえ";

extern char const gText_SceneBlacksmithUpgrade_BadAlloc[] =
    "bad_alloc";
