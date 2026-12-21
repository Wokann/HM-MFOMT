#include "scene_carpenter_shop.hh"

char const gText_Carpenter_InitialPageBreak[] =
    "\p";

char const gText_Carpenter_RebuildRequirements[] =
    "これに建て替えるのに必要な物\r\n";

char const gText_Carpenter_InsufficientGold[] =
    "おい、金が足りねぇぞ。{Press}";

char const gText_Carpenter_LumberBinFull[] =
    "すでに資材置き場が、\r\n"
    "資材でいっぱいだ…{Press}";

char const gText_Carpenter_LumberHeader[] =
    "資材\r\n"
    "\r\n";

char const gText_Carpenter_EquipmentFull[] =
    "おい、\r\n"
    "これ以上持てねぇみたいだぞ。{Press}";

char const gText_Carpenter_GoldenLumberHeader[] =
    "黄金の資材\r\n"
    "\r\n";

char const gText_Carpenter_CannotAcceptAnotherJob[] =
    "受けた仕事を終わらさないと、\r\n"
    "次の仕事は受けねぇ。\r\n"
    "それがオレのやり方だ。{Press}";

char const gText_Carpenter_InsufficientLumber[] =
    "おい、資材が足りねぇぞ。{Press}";

char const gText_Carpenter_ThreeDayConfirmation[] =
    "そうだなぁ…\r\n"
    "完成までに３日かかるけどいい\r\n"
    "か？{Press}";

char const gText_Carpenter_NeedAnythingElse[] =
    "他にいるものはないのか？{Press}";

char const gText_Carpenter_AreYouSureNow[] =
    "どうした、いいのか？{Press}";

char const gText_Carpenter_SameCurrentShape[] =
    "それは、今の形と同じだぞ？{Press}";

char const gText_Carpenter_StoreLumber[] =
    "よし、じゃあ資材置き場に資材\r\n"
    "を入れておくからな。{Press}";

char const gText_Carpenter_DeliveryAll[] =
    "ありがとよ。{Press}\p"
    "もう持てねぇみたいだな。\r\n"
    "家の方に持っていっておいてや\r\n"
    "るよ。{Press}";

char const gText_Carpenter_DeliverySome[] =
    "ありがとよ。{Press}\p"
    "何個か持てねぇみたいだな。\r\n"
    "家の方に持っていっておいてや\r\n"
    "るよ。{Press}";

char const gText_Carpenter_PurchaseComplete[] =
    "ありがとよ。{Press}";

char const gText_Carpenter_Build[] =
    "建てる";

char const gText_Carpenter_DontBuild[] =
    "建てない";

char const gText_Carpenter_Upgrade[] =
    "増築する";

char const gText_Carpenter_DontUpgrade[] =
    "増築しない";

char const gText_Carpenter_StartUpgradeTomorrow[] =
    "それじゃあ、\r\n"
    "増築は明日から始めるからな。{Press}";

char const gText_Carpenter_NeedAnythingMore[] =
    "他に何かいるか？{Press}";

extern char const gText_SceneCarpenterShop2_BadAlloc[] =
    "bad_alloc";

#include "scene_yodel_ranch_shop_1.cc"
