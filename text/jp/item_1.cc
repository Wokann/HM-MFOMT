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
    "鉄のカマ";

char const gText_Item_Tool_IronSickle_Description[] =
    "カマ\r\n"
    "牧草、雑草を刈り取れる。\r\n"
    "作物も刈ってしまうので注意！";

char const gText_Item_Tool_CopperSickle_Name[] =
    "銅のカマ";

char const gText_Item_Tool_CopperSickle_Description[] =
    "銅のカマ\r\n"
    "牧草、雑草を刈り取れる。\r\n"
    "作物も刈ってしまうので注意！";

char const gText_Item_Tool_SilverSickle_Name[] =
    "銀のカマ";

char const gText_Item_Tool_SilverSickle_Description[] =
    "銀のカマ\r\n"
    "牧草、雑草を刈り取れる。\r\n"
    "作物も刈ってしまうので注意！";

char const gText_Item_Tool_GoldSickle_Name[] =
    "金のカマ";

char const gText_Item_Tool_GoldSickle_Description[] =
    "金のカマ\r\n"
    "牧草、雑草を刈り取れる。\r\n"
    "作物も刈ってしまうので注意！";

char const gText_Item_Tool_MystrileSickle_Name[] =
    "ミスリルのカマ";

char const gText_Item_Tool_MystrileSickle_Description[] =
    "ミスリルのカマ\r\n"
    "牧草、雑草を刈り取れる。\r\n"
    "作物も刈ってしまうので注意！";

char const gText_Item_Tool_CursedSickle_Name[] =
    "呪われたカマ";

char const gText_Item_Tool_CursedSickle_Description[] =
    "呪われたカマ\r\n"
    "装備すると外せなくなる！\r\n"
    "教会に行けば外してもらえる。";

char const gText_Item_Tool_BlessedSickle_Name[] =
    "祝福のカマ";

char const gText_Item_Tool_BlessedSickle_Description[] =
    "祝福のカマ\r\n"
    "呪いがとけたカマ！\r\n"
    "";

char const gText_Item_Tool_MythicSickle_Name[] =
    "賢者のカマ";

char const gText_Item_Tool_MythicSickle_Description[] =
    "賢者のカマ\r\n"
    "牧草、雑草を刈り取れる。\r\n"
    "作物も刈ってしまうので注意！";

char const gText_Item_Tool_IronHoe_Name[] =
    "鉄のクワ";

char const gText_Item_Tool_IronHoe_Description[] =
    "クワ\r\n"
    "土地を耕す。種の地面や、刈り\r\n"
    "取り直後の牧草地も耕せる。";

char const gText_Item_Tool_CopperHoe_Name[] =
    "銅のクワ";

char const gText_Item_Tool_CopperHoe_Description[] =
    "銅のクワ\r\n"
    "土地を耕す。種の地面や、刈り\r\n"
    "取り直後の牧草地も耕せる。";

char const gText_Item_Tool_SilverHoe_Name[] =
    "銀のクワ";

char const gText_Item_Tool_SilverHoe_Description[] =
    "銀のクワ\r\n"
    "土地を耕す。種の地面や、刈り\r\n"
    "取り直後の牧草地も耕せる。";

char const gText_Item_Tool_GoldHoe_Name[] =
    "金のクワ";

char const gText_Item_Tool_GoldHoe_Description[] =
    "金のクワ\r\n"
    "土地を耕す。種の地面や、刈り\r\n"
    "取り直後の牧草地も耕せる。";

char const gText_Item_Tool_MystrileHoe_Name[] =
    "ミスリルのクワ";

char const gText_Item_Tool_MystrileHoe_Description[] =
    "ミスリルのクワ\r\n"
    "土地を耕す。種の地面や、刈り\r\n"
    "取り直後の牧草地も耕せる。";

char const gText_Item_Tool_CursedHoe_Name[] =
    "呪われたクワ";

char const gText_Item_Tool_CursedHoe_Description[] =
    "呪われたクワ\r\n"
    "装備すると外せなくなる！\r\n"
    "教会に行けば外してもらえる。";

char const gText_Item_Tool_BlessedHoe_Name[] =
    "祝福のクワ";

char const gText_Item_Tool_BlessedHoe_Description[] =
    "祝福のクワ\r\n"
    "呪いがとけたクワ！\r\n"
    "";

char const gText_Item_Tool_MythicHoe_Name[] =
    "賢者のクワ";

char const gText_Item_Tool_MythicHoe_Description[] =
    "賢者のクワ\r\n"
    "土地を耕す。種の地面や、刈り\r\n"
    "取り直後の牧草地も耕せる。";

char const gText_Item_Tool_IronAxe_Name[] =
    "鉄のオノ";

char const gText_Item_Tool_IronAxe_Description[] =
    "オノ\r\n"
    "枝を割って資材にできる。\r\n"
    "切り株は壊せない。";

char const gText_Item_Tool_CopperAxe_Name[] =
    "銅のオノ";

char const gText_Item_Tool_CopperAxe_Description[] =
    "銅のオノ\r\n"
    "枝や切り株を割って資材に\r\n"
    "できる。";

char const gText_Item_Tool_SilverAxe_Name[] =
    "銀のオノ";

char const gText_Item_Tool_SilverAxe_Description[] =
    "銀のオノ\r\n"
    "枝や切り株を割って資材に\r\n"
    "できる。";

char const gText_Item_Tool_GoldAxe_Name[] =
    "金のオノ";

char const gText_Item_Tool_GoldAxe_Description[] =
    "金のオノ\r\n"
    "枝や切り株を割って資材に\r\n"
    "できる。";

char const gText_Item_Tool_MystrileAxe_Name[] =
    "ミスリルのオノ";

char const gText_Item_Tool_MystrileAxe_Description[] =
    "ミスリルのオノ\r\n"
    "枝や切り株を割って資材に\r\n"
    "できる。";

char const gText_Item_Tool_CursedAxe_Name[] =
    "呪われたオノ";

char const gText_Item_Tool_CursedAxe_Description[] =
    "呪われたオノ\r\n"
    "装備すると外せなくなる！\r\n"
    "教会に行けば外してもらえる。";

char const gText_Item_Tool_BlessedAxe_Name[] =
    "祝福のオノ";

char const gText_Item_Tool_BlessedAxe_Description[] =
    "祝福のオノ\r\n"
    "呪いがとけたオノ！\r\n"
    "";

char const gText_Item_Tool_MythicAxe_Name[] =
    "賢者のオノ";

char const gText_Item_Tool_MythicAxe_Description[] =
    "賢者のオノ\r\n"
    "枝や切り株を割って資材に\r\n"
    "できる。";

char const gText_Item_Tool_IronHammer_Name[] =
    "鉄のハンマー";

char const gText_Item_Tool_IronHammer_Description[] =
    "ハンマー\r\n"
    "石、柵、を壊せる。大石、岩は\r\n"
    "だめ。耕した地面を整地する。";

char const gText_Item_Tool_CopperHammer_Name[] =
    "銅のハンマー";

char const gText_Item_Tool_CopperHammer_Description[] =
    "銅のハンマー\r\n"
    "石、大石、柵、を壊せる。岩は\r\n"
    "だめ。耕した地面を整地する。";

char const gText_Item_Tool_SilverHammer_Name[] =
    "銀のハンマー";

char const gText_Item_Tool_SilverHammer_Description[] =
    "銀のハンマー\r\n"
    "石、大石、柵、岩を壊せる。\r\n"
    "耕した地面を整地する。";

char const gText_Item_Tool_GoldHammer_Name[] =
    "金のハンマー";

char const gText_Item_Tool_GoldHammer_Description[] =
    "金のハンマー\r\n"
    "石、大石、柵、岩を壊せる。\r\n"
    "耕した地面を整地する。";

char const gText_Item_Tool_MystrileHammer_Name[] =
    "ミスリルのハンマー";

char const gText_Item_Tool_MystrileHammer_Description[] =
    "ミスリルのハンマー\r\n"
    "石、大石、柵、岩を壊せる。\r\n"
    "耕した地面を整地する。";

char const gText_Item_Tool_CursedHammer_Name[] =
    "呪われたハンマー";

char const gText_Item_Tool_CursedHammer_Description[] =
    "呪われたハンマー\r\n"
    "装備すると外せなくなる！\r\n"
    "教会に行けば外してもらえる。";

char const gText_Item_Tool_BlessedHammer_Name[] =
    "祝福のハンマー";

char const gText_Item_Tool_BlessedHammer_Description[] =
    "祝福のハンマー\r\n"
    "呪いがとけたハンマー！\r\n"
    "";

char const gText_Item_Tool_MythicHammer_Name[] =
    "賢者のハンマー";

char const gText_Item_Tool_MythicHammer_Description[] =
    "賢者のハンマー\r\n"
    "石、大石、柵、岩を壊せる。\r\n"
    "耕した地面を整地する。";

char const gText_Item_Tool_WateringCan_Name[] =
    "じょうろ";

char const gText_Item_Tool_WateringCan_Description[] =
    "じょうろ\r\n"
    "水をまく。\r\n"
    "";

char const gText_Item_Tool_CopperWateringCan_Name[] =
    "銅のじょうろ";

char const gText_Item_Tool_CopperWateringCan_Description[] =
    "銅のじょうろ\r\n"
    "水をまく。\r\n"
    "";

char const gText_Item_Tool_SilverWateringCan_Name[] =
    "銀のじょうろ";

char const gText_Item_Tool_SilverWateringCan_Description[] =
    "銀のじょうろ\r\n"
    "水をまく。\r\n"
    "";

char const gText_Item_Tool_GoldWateringCan_Name[] =
    "金のじょうろ";

char const gText_Item_Tool_GoldWateringCan_Description[] =
    "金のじょうろ\r\n"
    "水をまく。\r\n"
    "";

char const gText_Item_Tool_MystrileWateringCan_Name[] =
    "ミスリルのじょうろ";

char const gText_Item_Tool_MystrileWateringCan_Description[] =
    "ミスリルのじょうろ\r\n"
    "水をまく。\r\n"
    "";

char const gText_Item_Tool_CursedWateringCan_Name[] =
    "呪われたじょうろ";

char const gText_Item_Tool_CursedWateringCan_Description[] =
    "呪われたじょうろ\r\n"
    "装備すると外せなくなる！\r\n"
    "教会に行けば外してもらえる。";

char const gText_Item_Tool_BlessedWateringCan_Name[] =
    "祝福のじょうろ";

char const gText_Item_Tool_BlessedWateringCan_Description[] =
    "祝福のじょうろ\r\n"
    "呪いがとけたじょうろ！\r\n"
    "";

char const gText_Item_Tool_MythicWateringCan_Name[] =
    "賢者のじょうろ";

char const gText_Item_Tool_MythicWateringCan_Description[] =
    "賢者のじょうろ\r\n"
    "水をまく。\r\n"
    "";

char const gText_Item_Tool_FishingRod_Name[] =
    "釣り竿";

char const gText_Item_Tool_FishingRod_Description[] =
    "釣り竿\r\n"
    "魚を釣る道具。"
    "";

char const gText_Item_Tool_CopperFishingRod_Name[] =
    "銅の釣り竿";

char const gText_Item_Tool_CopperFishingRod_Description[] =
    "銅の釣り竿\r\n"
    "魚を釣る道具。\r\n"
    "";

char const gText_Item_Tool_SilverFishingRod_Name[] =
    "銀の釣り竿";

char const gText_Item_Tool_SilverFishingRod_Description[] =
    "銀の釣り竿\r\n"
    "魚を釣る道具。\r\n"
    "";

char const gText_Item_Tool_GoldFishingRod_Name[] =
    "金の釣り竿";

char const gText_Item_Tool_GoldFishingRod_Description[] =
    "金の釣り竿\r\n"
    "魚を釣る道具。\r\n"
    "";

char const gText_Item_Tool_MystrileFishingRod_Name[] =
    "ミスリルの釣り竿";

char const gText_Item_Tool_MystrileFishingRod_Description[] =
    "ミスリルの釣り竿\r\n"
    "魚を釣る道具。\r\n"
    "";

char const gText_Item_Tool_CursedFishingRod_Name[] =
    "呪われた釣り竿";

char const gText_Item_Tool_CursedFishingRod_Description[] =
    "呪われた釣り竿\r\n"
    "装備すると外せなくなる！\r\n"
    "教会に行けば外してもらえる。";

char const gText_Item_Tool_BlessedFishingRod_Name[] =
    "祝福の釣り竿";

char const gText_Item_Tool_BlessedFishingRod_Description[] =
    "祝福の釣り竿\r\n"
    "呪いがとけた釣り竿！\r\n"
    "";

char const gText_Item_Tool_MythicFishingRod_Name[] =
    "賢者の釣り竿";

char const gText_Item_Tool_MythicFishingRod_Description[] =
    "賢者の釣り竿\r\n"
    "魚を釣る道具。\r\n"
    "";

char const gText_Item_Tool_CowMiraclePotion_Name[] =
    "牛のタネ";

char const gText_Item_Tool_CowMiraclePotion_Description[] =
    "牛のタネ\r\n"
    "大きくなった牛を妊娠させる\r\n"
    "ための道具。";

char const gText_Item_Tool_SheepMiraclePotion_Name[] =
    "羊のタネ";

char const gText_Item_Tool_SheepMiraclePotion_Description[] =
    "羊のタネ\r\n"
    "大きくなった羊を妊娠させる\r\n"
    "ための道具。";

char const gText_Item_Tool_TurnipSeeds_Name[] =
    "かぶの種";

char const gText_Item_Tool_TurnipSeeds_Description[] =
    "かぶの種\r\n"
    "春、畑にまく。\r\n"
    "";

char const gText_Item_Tool_PotatoSeeds_Name[] =
    "じゃがいもの種";

char const gText_Item_Tool_PotatoSeeds_Description[] =
    "じゃがいもの種\r\n"
    "春、畑にまく。\r\n"
    "";

char const gText_Item_Tool_CucumberSeeds_Name[] =
    "きゅうりの種";

char const gText_Item_Tool_CucumberSeeds_Description[] =
    "きゅうりの種\r\n"
    "春、畑にまく。\r\n"
    "";

char const gText_Item_Tool_StrawberrySeeds_Name[] =
    "いちごの種";

char const gText_Item_Tool_StrawberrySeeds_Description[] =
    "いちごの種\r\n"
    "春、畑にまく。\r\n"
    "";

char const gText_Item_Tool_CabbageSeeds_Name[] =
    "きゃべつの種";

char const gText_Item_Tool_CabbageSeeds_Description[] =
    "きゃべつの種\r\n"
    "春、畑にまく。\r\n";

char const gText_Item_Tool_TomatoSeeds_Name[] =
    "トマトの種";

char const gText_Item_Tool_TomatoSeeds_Description[] =
    "トマトの種\r\n"
    "夏、畑にまく。\r\n"
    "";

char const gText_Item_Tool_CornSeeds_Name[] =
    "とうもろこしの種";

char const gText_Item_Tool_CornSeeds_Description[] =
    "とうもろこしの種\r\n"
    "夏、畑にまく。\r\n"
    "";

char const gText_Item_Tool_OnionSeeds_Name[] =
    "たまねぎの種";

char const gText_Item_Tool_OnionSeeds_Description[] =
    "たまねぎの種\r\n"
    "夏、畑にまく。\r\n"
    "";

char const gText_Item_Tool_PumpkinSeeds_Name[] =
    "かぼちゃの種";

char const gText_Item_Tool_PumpkinSeeds_Description[] =
    "かぼちゃの種\r\n"
    "夏、畑にまく。\r\n"
    "";

char const gText_Item_Tool_PineappleSeeds_Name[] =
    "パイナップルの種";

char const gText_Item_Tool_PineappleSeeds_Description[] =
    "パイナップルの種\r\n"
    "夏、畑にまく。\r\n"
    "";

char const gText_Item_Tool_EggplantSeeds_Name[] =
    "なすの種";

char const gText_Item_Tool_EggplantSeeds_Description[] =
    "なすの種\r\n"
    "秋、畑にまく。\r\n"
    "";

char const gText_Item_Tool_CarrotSeeds_Name[] =
    "にんじんの種";

char const gText_Item_Tool_CarrotSeeds_Description[] =
    "にんじんの種\r\n"
    "秋、畑にまく。\r\n"
    "";

char const gText_Item_Tool_SweetPotatoSeeds_Name[] =
    "さつまいもの種";

char const gText_Item_Tool_SweetPotatoSeeds_Description[] =
    "さつまいもの種\r\n"
    "秋、畑にまく。\r\n"
    "";

char const gText_Item_Tool_SpinachSeeds_Name[] =
    "ほうれんそうの種";

char const gText_Item_Tool_SpinachSeeds_Description[] =
    "ほうれんそうの種\r\n"
    "秋、畑にまく。\r\n"
    "";

char const gText_Item_Tool_GreenPepperSeeds_Name[] =
    "ピーマンの種";

char const gText_Item_Tool_GreenPepperSeeds_Description[] =
    "ピーマンの種\r\n"
    "秋、畑にまく。\r\n"
    "";

char const gText_Item_Tool_GrassSeeds_Name[] =
    "牧草の種";

char const gText_Item_Tool_GrassSeeds_Description[] =
    "牧草の種\r\n"
    "冬以外の季節に畑にまく。\r\n"
    "";

char const gText_Item_Tool_MoonDropSeeds_Name[] =
    "ムーンドロップの種";

char const gText_Item_Tool_MoonDropSeeds_Description[] =
    "ムーンドロップの種\r\n"
    "春、畑にまく。\r\n"
    "";

char const gText_Item_Tool_PinkCatSeeds_Name[] =
    "ピンクキャットの種";

char const gText_Item_Tool_PinkCatSeeds_Description[] =
    "ピンクキャットの種\r\n"
    "夏、畑にまく。\r\n"
    "";

char const gText_Item_Tool_MagicSeeds_Name[] =
    "マジックレッドの種";

char const gText_Item_Tool_MagicSeeds_Description[] =
    "マジックレッドの種\r\n"
    "秋、畑にまく。\r\n"
    "";

char const gText_Item_Tool_ToyFlowerSeeds_Name[] =
    "トイフラワーの種";

char const gText_Item_Tool_ToyFlowerSeeds_Description[] =
    "トイフラワーの種\r\n"
    "春、畑にまく。\r\n"
    "";

char const gText_Item_Tool_Brush_Name[] =
    "ブラシ";

char const gText_Item_Tool_Brush_Description[] =
    "ブラシ\r\n"
    "牛や羊、馬の毛並みを\r\n"
    "ブラッシングするための道具。";

char const gText_Item_Tool_Milker_Name[] =
    "乳しぼり器";

char const gText_Item_Tool_Milker_Description[] =
    "乳しぼり器\r\n"
    "大きくなった牛から牛乳を\r\n"
    "しぼるための道具。";

char const gText_Item_Tool_Clipper_Name[] =
    "毛がりばさみ";

char const gText_Item_Tool_Clipper_Description[] =
    "毛がりばさみ\r\n"
    "毛がふさふさの大きい羊から\r\n"
    "羊毛を刈るための道具。";

char const gText_Item_Tool_Bell_Name[] =
    "ベル";

char const gText_Item_Tool_Bell_Description[] =
    "ベル\r\n"
    "ならすと牛、羊が集まって\r\n"
    "くる。";

char const gText_Item_Tool_AnimalMedicine_Name[] =
    "動物の薬";

char const gText_Item_Tool_AnimalMedicine_Description[] =
    "動物の薬\r\n"
    "動物の病気をなおせる。\r\n"
    "";

char const gText_Item_Tool_BlueFeather_Name[] =
    "青い羽根";

char const gText_Item_Tool_BlueFeather_Description[] =
    "青い羽根\r\n"
    "好きな相手にプロポーズする\r\n"
    "時にわたす。";

char const gText_Item_Tool_Pedometer_Name[] =
    "万歩計";

char const gText_Item_Tool_Pedometer_Description[] =
    "万歩計\r\n"
    "\r\n"
    "";

char const gText_Item_Tool_TeleportStone_Name[] =
    "飛行石";

char const gText_Item_Tool_TeleportStone_Description[] =
    "飛行石\r\n"
    "行きたいマップに一瞬で移動\r\n"
    "できる。";

char const gText_Item_Tool_GemOfTheGoddess_Name[] =
    "女神の秘宝";

char const gText_Item_Tool_GemOfTheGoddess_Description[] =
    "女神の秘宝\r\n"
    "装備していると、時間で体力が\r\n"
    "回復する。";

char const gText_Item_Tool_GemOfTheKappa_Name[] =
    "かっぱの秘宝";

char const gText_Item_Tool_GemOfTheKappa_Description[] =
    "かっぱの秘宝\r\n"
    "装備していると、時間で疲労が\r\n"
    "回復する。";

char const gText_Item_Tool_GemOfTruth_Name[] =
    "真実の秘宝";

char const gText_Item_Tool_GemOfTruth_Description[] =
    "真実の秘宝\r\n"
    "装備すると、\r\n"
    "現在の体力と疲労度がわかる。";
