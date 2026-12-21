#include "town_map.hh"

char const gText_TownMap_PlayerFarmNameSuffix[] =
    "牧場\r\n";

char const gText_TownMap_PlayerFarmDescription[] =
    "ここは自分の家。";

char const gText_TownMap_PlayerFarmLabel[] =
    "牧場";

char const gText_TownMap_MountainCottageLabel[] =
    "山の別荘";

char const gText_TownMap_SeasideCottageLabel[] =
    "海の別荘";

char const gText_TownMap_TownCottageLabel[] =
    "街の別荘";

char const gText_TownMap_TimeWindowSeasonDescription[] =
    "時間ウインドウ\r\n"
    "現在の季節はこれ。";

char const gText_TownMap_TimeWindowDateDescription[] =
    "時間ウインドウ\r\n"
    "今日の日付はこれ。";

char const gText_TownMap_TimeWindowDayDescription[] =
    "時間ウインドウ\r\n"
    "今日の曜日はこれ。";

char const gText_TownMap_TimeWindowTimeDescription[] =
    "時間ウインドウ\r\n"
    "現在の時間はこれ。";

char const gText_TownMap_TimeWindowWeatherDescription[] =
    "時間ウインドウ\r\n"
    "今日の天気はこれ。";

char const gText_TownMap_TimeWindowLabel[] =
    "時間ウインドウ";

char const gText_TownMap_BasilHouseLabel[] =
    "バジルさんの家";

char const gText_TownMap_MaryLibraryDescription[] =
    "マリーの図書館\r\n"
    "本がたくさん置いてある。";

char const gText_TownMap_MaryLibraryHours[] =
    "マリーの図書館\r\n"
    "時間…午前１０時～午後　４時\r\n"
    "休日…月曜日";

char const gText_TownMap_EllenHouseLabel[] =
    "エレンさんの家";

char const gText_TownMap_MayorHouseLabel[] =
    "町長さんの家";

char const gText_TownMap_SupermarketDescription[] =
    "ザっか屋\r\n"
    "作物の種や料理材料など、\r\n"
    "色々な物を売っている。";

char const gText_TownMap_SupermarketHours[] =
    "ザっか屋\r\n"
    "時間…午前　９時～午後　５時\r\n"
    "休日…火、日曜日";

char const gText_TownMap_MineralClinicDescription[] =
    "ミネラル医院\r\n"
    "診察してもらえたり、\r\n"
    "薬を売っている。";

char const gText_TownMap_MineralClinicHours[] =
    "ミネラル医院\r\n"
    "時間…午前　９時～午後　４時\r\n"
    "休日…水曜日";

char const gText_TownMap_ChurchDescription[] =
    "教会\r\n"
    "結婚式、お葬式のほかにも\r\n"
    "ざんげ室でざんげができる。";

char const gText_TownMap_ChurchHours[] =
    "教会\r\n"
    "時間…午前１０時～午後　７時";

char const gText_TownMap_AjaWineryDescription[] =
    "アージュワイナリー\r\n"
    "デュークさんの家。ジュースや\r\n"
    "ワインを売っている。";

char const gText_TownMap_AjaWineryHours[] =
    "アージュワイナリー\r\n"
    "時間…午前１０時～正午\r\n"
    "休日…土曜日";

char const gText_TownMap_DukeCellarLabel[] =
    "デュークさんの家の貯蔵庫";

char const gText_TownMap_DougsInnDescription[] =
    "ダッドの店\r\n"
    "昼は食べ物、夜は飲み物を\r\n"
    "売っている。電話はここ。";

char const gText_TownMap_DougsInnHours[] =
    "ダッドの店\r\n"
    "時間…午前　８時～午後　９時\r\n"
    "休日…無し";

char const gText_TownMap_HarvestSpritesHomeDescription[] =
    "コロボックルの家\r\n"
    "教会の奥にある小さな家。";

char const gText_TownMap_HarvestSpritesHomeHours[] =
    "コロボックルの家\r\n"
    "時間…午前　９時～午後　６時";

char const gText_TownMap_ZackHouseDescription[] =
    "ザクさんの家\r\n"
    "行商人のホアンさんもここで\r\n"
    "お店を出している。";

char const gText_TownMap_ZackHouseLabel[] =
    "ザクさんの家";

char const gText_TownMap_KaiSeasideLodgeDescription[] =
    "カイの海の家\r\n"
    "夏の間だけ開店している。";

char const gText_TownMap_KaiSeasideLodgeHours[] =
    "カイの海の家\r\n"
    "時間…午前１１時～午後　１時\r\n"
    "　　　午後　５時～午後　７時";

char const gText_TownMap_SaibaraBlacksmithDescription[] =
    "鍛冶屋サイバラ\r\n"
    "鉱石をわたせば色々な物を\r\n"
    "作ってもらえる。";

char const gText_TownMap_SaibaraBlacksmithHours[] =
    "鍛冶屋サイバラ\r\n"
    "時間…午前１０時～午後　４時\r\n"
    "休日…木曜日";

char const gText_TownMap_YodelFarmDescription[] =
    "ヨーデル牧場\r\n"
    "牛、羊を売っている。";

char const gText_TownMap_YodelFarmHours[] =
    "ヨーデル牧場\r\n"
    "時間…午前１０時～午後　３時\r\n"
    "休日…月曜日";

char const gText_TownMap_PoultryFarmDescription[] =
    "にわとりりあ\r\n"
    "鶏を売っている。";

char const gText_TownMap_PoultryFarmHours[] =
    "にわとりりあ\r\n"
    "時間…午前１１時～午後　４時\r\n"
    "休日…日曜日";

char const gText_TownMap_WoodcutterHouseDescription[] =
    "木こりの家\r\n"
    "資材を売っている。\r\n"
    "増築もたのめる。";

char const gText_TownMap_WoodcutterHouseHours[] =
    "木こりの家\r\n"
    "時間…午前１１時～午後　４時\r\n"
    "休日…土曜日";

char const gText_TownMap_LakeMineDescription[] =
    "湖の鉱石場\r\n"
    "色々なものが掘り出せる。";

char const gText_TownMap_LakeMineLabel[] =
    "湖の鉱石場";

char const gText_TownMap_SpringMineDescription[] =
    "泉の鉱石場\r\n"
    "色々なものが掘り出せる。";

char const gText_TownMap_SpringMineLabel[] =
    "泉の鉱石場";

char const gText_TownMap_HotSpringDescription[] =
    "温泉\r\n"
    "体力、疲労が回復する。";

char const gText_TownMap_HotSpringLabel[] =
    "温泉";

char const gText_TownMap_Empty[] =
    "";

char const gText_TownMap_NorthMineralTownDescription[] =
    "ミネラルタウン北側\r\n"
    "色々な店や住人の家がある。";

char const gText_TownMap_NorthMineralTownLabel[] =
    "ミネラルタウン北側";

char const gText_TownMap_RearChurchDescription[] =
    "教会裏\r\n"
    "コロボックルの家がある。";

char const gText_TownMap_RearChurchLabel[] =
    "教会裏";

char const gText_TownMap_RoseSquareDescription[] =
    "ローズ広場\r\n"
    "お祭りなどはここで行われる。";

char const gText_TownMap_RoseSquareLabel[] =
    "ローズ広場";

char const gText_TownMap_MineralBeachDescription[] =
    "ミネラルビーチ\r\n"
    "カイの海の家が開いている。\r\n"
    "ザクさんの家もここにある。";

char const gText_TownMap_MineralBeachLabel[] =
    "ミネラルビーチ";

char const gText_TownMap_SouthMineralTownDescription[] =
    "ミネラルタウン南側\r\n"
    "ヨーデル牧場、養鶏場、鍛冶屋\r\n"
    "がある。";

char const gText_TownMap_SouthMineralTownLabel[] =
    "ミネラルタウン南側";

char const gText_TownMap_ForestDescription[] =
    "森\r\n"
    "木こりの家がある。";

char const gText_TownMap_ForestLabel[] =
    "森";

char const gText_TownMap_MothersHillPeakDescription[] =
    "マザーズヒル山頂\r\n"
    "ここからながめる景色が綺麗。";

char const gText_TownMap_MothersHillPeakLabel[] =
    "マザーズヒル山頂";

char const gText_TownMap_MothersHillDescription[] =
    "マザーズヒル\r\n"
    "泉には女神さまが住んでいる\r\n"
    "らしい。";

char const gText_TownMap_MothersHillLabel[] =
    "マザーズヒル";
