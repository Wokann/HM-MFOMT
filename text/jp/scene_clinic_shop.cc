#include "scene_clinic_shop.hh"

char const gText_Clinic_InventoryFull[] =
    "あら、もう持ち物を持てないみ\r\n"
    "たいね。\r\n"
    "持ち物を減らしてきてくれる？{Press}";

char const gText_Clinic_BlankLinePair[] =
    "\r\n"
    "\r\n";

char const gText_Clinic_InsufficientGold[] =
    "お金が足りないみたいね。\r\n"
    "お薬を売る事が出来ないわ。\r\n"
    "ごめんなさい…{Press}";

char const gText_Clinic_NoAdditionalPurchase[] =
    "他に買わなくてもいいの？{Press}";

char const gText_Clinic_NoPurchaseRestAdvice[] =
    "何も買わないの？\r\n"
    "疲れているのなら無理しちゃダ\r\n"
    "メよ？{Press}";

char const gText_Clinic_PurchaseMorePrompt[] =
    "他に何か買うの？{Press}";

char const gText_Clinic_Delivery[] =
    "あら、もう持ち物を持てないみ\r\n"
    "たいね。\r\n"
    "後で家に届けておくわ。{Press}";

char const gText_Clinic_DeliveryPartial[] =
    "あら、何個か持ち物を持てない\r\n"
    "みたいね。\r\n"
    "残りは、後で届けておくわ。{Press}";

char const gText_Clinic_PurchaseComplete[] =
    "はい、これね。\r\n"
    "おだいじに。{Press}";

extern char const gText_SceneClinicShop_BadAlloc[] =
    "bad_alloc";

#include "scene_inn_shop_1.cc"
