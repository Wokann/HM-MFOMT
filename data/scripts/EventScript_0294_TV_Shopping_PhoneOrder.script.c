#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0294_TV_Shopping_PhoneOrder.h"

void EventScript_0294_TV_Shopping_PhoneOrder(void)
{
    int var_0, var_1;
    OpenTalkWindow();
    if (GetPendingTVShoppingItem() != TV_SHOPPING_ITEM_NONE)
    {
        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_PendingOrderAwaitingDelivery);
        CloseTalkWindow();
        return;
    }
    else
    {
        if (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL) == FARMHOUSE_UPGRADE_ORIGINAL && VarGet(VAR_FARMHOUSE_HAS_MIRROR) == TRUE && VarGet(VAR_FARMHOUSE_HAS_CLOCK) == TRUE || VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL) == FARMHOUSE_UPGRADE_FIRST_EXTENSION && VarGet(VAR_FARMHOUSE_HAS_MIRROR) == TRUE && VarGet(VAR_FARMHOUSE_HAS_CLOCK) == TRUE && VarGet(VAR_FARMHOUSE_HAS_REFRIGERATOR) == TRUE && VarGet(VAR_FARMHOUSE_HAS_SHELF) == TRUE && VarGet(VAR_FARMHOUSE_HAS_KITCHEN) == TRUE && VarGet(VAR_KITCHEN_HAS_KNIFE) == TRUE && VarGet(VAR_KITCHEN_HAS_FRYING_PAN) == TRUE && VarGet(VAR_KITCHEN_HAS_POT) == TRUE && VarGet(VAR_KITCHEN_HAS_MIXER) == TRUE && VarGet(VAR_KITCHEN_HAS_WHISK) == TRUE && VarGet(VAR_KITCHEN_HAS_ROLLING_PIN) == TRUE && VarGet(VAR_KITCHEN_HAS_OVEN) == TRUE && VarGet(VAR_KITCHEN_HAS_SEASONING_SET) == TRUE)
        {
            ShowTalkMessage(gText_TV_Shopping_PhoneOrder_PhoneInspection);
            CloseTalkWindow();
            return;
        }
        else
        {
            if (GetTVShoppingSelection() == TV_SHOPPING_ITEM_NONE)
            {
                ShowTalkMessage(gText_TV_Shopping_PhoneOrder_PhoneInspection);
                CloseTalkWindow();
                return;
            }
            else
            {
                var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_PhoneCallCostPrompt, gText_TV_Shopping_PhoneOrder_ChoiceMakePhoneCall, gText_TV_Shopping_PhoneOrder_ChoiceCancelPhoneCall);
                switch (var_0)
                {
                    case PROMPT_CHOICE_OPTION_1:
                        if (GetMoney() >= 10)
                        {
                            SubtractMoney(10);
                        }
                        else
                        {
                            ShowTalkMessage(gText_TV_Shopping_PhoneOrder_InsufficientFundsForPhoneCall);
                            CloseTalkWindow();
                            return;
                        }
                        break;
                    case PROMPT_CHOICE_OPTION_2:
                        CloseTalkWindow();
                        return;
                    script_dead_jump:
                }
                ShowTalkMessage(gText_TV_Shopping_PhoneOrder_TVShoppingNetworkGreeting);
                switch (GetTVShoppingSelection())
                {
                    case TV_SHOPPING_ITEM_CLOCK:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_ClockPriceAndPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_ClockMenuEntry, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 2000)
                                {
                                    SubtractMoney(2000);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_MIRROR:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_MirrorPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_MirrorPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 1000)
                                {
                                    SubtractMoney(1000);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_REFRIGERATOR:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_RefrigeratorPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_RefrigeratorPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 2500)
                                {
                                    SubtractMoney(2500);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_SHELF:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_ShelfPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_ShelfPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 2500)
                                {
                                    SubtractMoney(2500);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_KITCHEN:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_KitchenPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_KitchenPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 4000)
                                {
                                    SubtractMoney(4000);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_CARPET:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_CarpetPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_CarpetPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 5000)
                                {
                                    SubtractMoney(5000);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_LARGE_BED:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_BigBedPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_BigBedPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 10000)
                                {
                                    SubtractMoney(10000);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_KNIFE:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_KnifePurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_KnifePurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 1500)
                                {
                                    SubtractMoney(1500);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_FRYING_PAN:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_FryingPanPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_FryingPanPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 1200)
                                {
                                    SubtractMoney(1200);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_POT:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_PotPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_PotPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 1000)
                                {
                                    SubtractMoney(1000);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_MIXER:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_MixerPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_MixerPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 1200)
                                {
                                    SubtractMoney(1200);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_WHISK:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_WhiskPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_WhiskPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 500)
                                {
                                    SubtractMoney(500);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_ROLLING_PIN:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_RollingPinPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_RollingPinPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 750)
                                {
                                    SubtractMoney(750);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_OVEN:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_OvenPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_OvenPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 2500)
                                {
                                    SubtractMoney(2500);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_SEASONING_SET:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_SeasoningSetPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_SeasoningSetPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 2500)
                                {
                                    SubtractMoney(2500);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_POWER_BERRY:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_PowerBerryPurchasePrompt);
                        var_0 = ShowTalkPromptWith2Choices(gText_TV_Shopping_PhoneOrder_PowerBerryPurchaseOption, gText_TV_Shopping_PhoneOrder_ChoiceBuyItem, gText_TV_Shopping_PhoneOrder_ChoiceDeclinePurchase);
                        switch (var_0)
                        {
                            case PROMPT_CHOICE_OPTION_1:
                                if (GetMoney() >= 10000)
                                {
                                    SubtractMoney(10000);
                                    var_1 = TV_SHOPPING_PHONE_ORDER_PURCHASED;
                                }
                                else
                                {
                                    var_1 = TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS;
                                }
                                break;
                            case PROMPT_CHOICE_OPTION_2:
                                var_1 = TV_SHOPPING_PHONE_ORDER_DECLINED;
                                break;
                        }
                        break;
                    case TV_SHOPPING_ITEM_NONE:
                        ShowTalkMessage(gText_TV_Shopping_PhoneOrder_NoItemAvailableForSale);
                        CloseTalkWindow();
                        return;
                    script_dead_jump:
                }
            }
        }
    }
    OpenTalkWindow();
    switch (var_1)
    {
        case TV_SHOPPING_PHONE_ORDER_PURCHASED:
            ShowTalkMessage(gText_TV_Shopping_PhoneOrder_PurchaseConfirmedDeliveryInTwoToThreeDays);
            ConfirmTVShoppingOrder();
            if (VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) >= 100)
            {
                VarSet(VAR_SHOP_PURCHASE_COUNT_CYCLIC, 0);
            }
            else
            {
                VarSet(VAR_SHOP_PURCHASE_COUNT_CYCLIC, VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) + 1);
            }
            break;
        case TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS:
            ShowTalkMessage(gText_TV_Shopping_PhoneOrder_InsufficientFundsForPurchase);
            break;
        case TV_SHOPPING_PHONE_ORDER_DECLINED:
            ShowTalkMessage(gText_TV_Shopping_PhoneOrder_PurchaseDeclinedCallAgainLater);
            break;
    }
    CloseTalkWindow();
    return;
}
