#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0934_ShopEvent_Won_ItemSellingChoice.h"

void EventScript_0934_ShopEvent_Won_ItemSellingChoice(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    MarkNpcSpokenTo(ENTITY_WON);
    if (VarGet(VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED) == FALSE)
    {
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        SetEntityFacing(ENTITY_WON, FACING_DOWN);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_WON);
        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
        ShowTalkMessage(gText_ShopEvent_Won_ServiceUnlockedIntroduction);
        CloseTalkWindow();
        SetEntityFacing(ENTITY_WON, FACING_LEFT);
        VarSet(VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED, TRUE);
        return;
    }
    if (IsPlayerHoldingNothing())
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_WON);
        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
        ShowTalkMessage(gText_ShopEvent_Won_AskPlayerToPresentItem);
        CloseTalkWindow();
        return;
    }
    else
    {
        switch (GetPlayerHeldItemKind())
        {
            case HELD_ITEM_KIND_FOOD:
                switch (GetPlayerHeldFoodId())
                {
                    case ITEM_FOOD_TURNIP:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Turnip);
                        var_1 = 60;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT;
                        break;
                    case ITEM_FOOD_POTATO:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Potato);
                        var_1 = 80;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT;
                        break;
                    case ITEM_FOOD_CUCUMBER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Cucumber);
                        var_1 = 60;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT;
                        break;
                    case ITEM_FOOD_STRAWBERRY:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Strawberry);
                        var_1 = 30;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT;
                        break;
                    case ITEM_FOOD_CABBAGE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Cabbage);
                        var_1 = 250;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT;
                        break;
                    case ITEM_FOOD_TOMATO:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Tomato);
                        var_1 = 60;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT;
                        break;
                    case ITEM_FOOD_CORN:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Corn);
                        var_1 = 100;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT;
                        break;
                    case ITEM_FOOD_ONION:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Onion);
                        var_1 = 80;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT;
                        break;
                    case ITEM_FOOD_PUMPKIN:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Pumpkin);
                        var_1 = 250;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT;
                        break;
                    case ITEM_FOOD_PINEAPPLE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Pineapple);
                        var_1 = 500;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT;
                        break;
                    case ITEM_FOOD_EGGPLANT:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Eggplant);
                        var_1 = 80;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_FOOD_CARROT:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Carrot);
                        var_1 = 120;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_FOOD_SWEET_POTATO:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_SweetPotato);
                        var_1 = 120;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_FOOD_SPINACH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Spinach);
                        var_1 = 80;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_FOOD_GREEN_PEPPER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_GreenPepper);
                        var_1 = 40;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_FOOD_REGULAR_QUALITY_EGG:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RegularQualityEgg);
                        var_1 = 50;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_TUESDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_GOOD_QUALITY_EGG:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_GoodQualityEgg);
                        var_1 = 60;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_TUESDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_HIGH_QUALITY_EGG:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_HighQualityEgg);
                        var_1 = 80;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_TUESDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_GOLDEN_EGG:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_GoldenEgg);
                        var_1 = 100;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_TUESDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_P_EGG:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_PEgg);
                        var_1 = 180;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_TUESDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_X_EGG:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_XEgg);
                        var_1 = 350;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_TUESDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_SPA_BOILED_EGG:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_SpaBoiledEgg);
                        var_1 = 80;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_TUESDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MAYONNAISE_S:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MayonnaiseS);
                        var_1 = 100;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FRIDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MAYONNAISE_M:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MayonnaiseM);
                        var_1 = 150;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FRIDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MAYONNAISE_L:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MayonnaiseL);
                        var_1 = 200;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FRIDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MAYONNAISE_G:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MayonnaiseG);
                        var_1 = 300;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FRIDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MAYONNAISE_P:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MayonnaiseP);
                        var_1 = 450;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FRIDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MAYONNAISE_X:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MayonnaiseX);
                        var_1 = 800;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FRIDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MILK_S:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MilkS);
                        var_1 = 100;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_MONDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MILK_M:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MilkM);
                        var_1 = 150;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_MONDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MILK_L:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MilkL);
                        var_1 = 200;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_MONDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MILK_G:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MilkG);
                        var_1 = 300;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_MONDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MILK_P:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MilkP);
                        var_1 = 500;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_MONDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MILK_X:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MilkX);
                        var_1 = 800;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_MONDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_CHEESE_S:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CheeseS);
                        var_1 = 300;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_THURSDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_CHEESE_M:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CheeseM);
                        var_1 = 400;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_THURSDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_CHEESE_L:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CheeseL);
                        var_1 = 500;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_THURSDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_CHEESE_G:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CheeseG);
                        var_1 = 600;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_THURSDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_CHEESE_P:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CheeseP);
                        var_1 = 750;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_THURSDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_CHEESE_X:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CheeseX);
                        var_1 = 1500;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_THURSDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_APPLE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Apple);
                        var_1 = 50;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_FOOD_HONEY:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Honey);
                        var_1 = 50;
                        break;
                    case ITEM_FOOD_BAMBOO_SHOOT:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_BambooShoot);
                        var_1 = 50;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT;
                        break;
                    case ITEM_FOOD_WILD_GRAPES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_WildGrapes);
                        var_1 = 50;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT;
                        break;
                    case ITEM_FOOD_MUSHROOM:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Mushroom);
                        var_1 = 70;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_FOOD_POISONOUS_MUSHROOM:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_PoisonousMushroom);
                        var_1 = 100;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_FOOD_TRUFFLE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Truffle);
                        var_1 = 500;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_FOOD_BLUE_GRASS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_BlueGrass);
                        var_1 = 100;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT;
                        break;
                    case ITEM_FOOD_GREEN_GRASS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_GreenGrass);
                        var_1 = 100;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT;
                        break;
                    case ITEM_FOOD_RED_GRASS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RedGrass);
                        var_1 = 110;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT;
                        break;
                    case ITEM_FOOD_YELLOW_GRASS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_YellowGrass);
                        var_1 = 120;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT;
                        break;
                    case ITEM_FOOD_ORANGE_GRASS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_OrangeGrass);
                        var_1 = 100;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT;
                        break;
                    case ITEM_FOOD_PURPLE_GRASS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_PurpleGrass);
                        var_1 = 120;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT;
                        break;
                    case ITEM_FOOD_INDIGO_GRASS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_IndigoGrass);
                        var_1 = 100;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_FOOD_BLACK_GRASS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_BlackGrass);
                        var_1 = 10;
                        break;
                    case ITEM_FOOD_WHITE_GRASS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_WhiteGrass);
                        var_1 = 150;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_WINTER_PRODUCT;
                        break;
                    case ITEM_FOOD_QUEEN_OF_THE_NIGHT_OR_MYSTERY_FLOWER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MysteryFlower);
                        var_1 = 80000;
                        break;
                    case ITEM_FOOD_BODIGIZER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Bodigizer);
                        var_1 = 250;
                        break;
                    case ITEM_FOOD_BODIGIZER_XL:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_BodigizerXL);
                        var_1 = 500;
                        break;
                    case ITEM_FOOD_TURBOJOLT:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Turbojolt);
                        var_1 = 500;
                        break;
                    case ITEM_FOOD_TURBOJOLT_XL:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_TurbojoltXL);
                        var_1 = 1000;
                        break;
                    case ITEM_FOOD_WINE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Wine);
                        var_1 = 150;
                        break;
                    case ITEM_FOOD_GRAPE_JUICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_GrapeJuice);
                        var_1 = 100;
                        break;
                    case ITEM_FOOD_RICE_BALL:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RiceBall);
                        var_1 = 50;
                        break;
                    case ITEM_FOOD_BREAD:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Bread);
                        var_1 = 50;
                        break;
                    case ITEM_FOOD_OIL:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Oil);
                        var_1 = 25;
                        break;
                    case ITEM_FOOD_FLOUR:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Flour);
                        var_1 = 25;
                        break;
                    case ITEM_FOOD_CURRY_POWDER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CurryPowder);
                        var_1 = 25;
                        break;
                    case ITEM_FOOD_MUFFIN_MIX_OR_RICE_FLOUR:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RiceFlour);
                        var_1 = 50;
                        break;
                    case ITEM_FOOD_CHOCOLATE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Chocolate);
                        var_1 = 50;
                        break;
                    case ITEM_FOOD_RELAX_TEA_LEAVES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RelaxTeaLeaves);
                        var_1 = 1000;
                        break;
                    case ITEM_FOOD_SUGDW_APPLE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_SugdwApple);
                        var_1 = 50;
                        break;
                    case ITEM_FOOD_HMSGB_APPLE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_HmsgbApple);
                        var_1 = 50;
                        break;
                    case ITEM_FOOD_AEPFE_APPLE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_AepfeApple);
                        var_1 = 50;
                        break;
                    case ITEM_FOOD_BUCKWHEAT_FLOUR:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_BuckwheatFlour);
                        var_1 = 200;
                        break;
                    case ITEM_FOOD_WILD_GRAPE_JUICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_WildGrapeJuice);
                        var_1 = 250;
                        break;
                    case ITEM_FOOD_SALAD:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Salad);
                        var_1 = 100;
                        break;
                    case ITEM_FOOD_CURRY_RICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CurryRice);
                        var_1 = 150;
                        break;
                    case ITEM_FOOD_STEW:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Stew);
                        var_1 = 150;
                        break;
                    case ITEM_FOOD_MISO_SOUP:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MisoSoup);
                        var_1 = 100;
                        break;
                    case ITEM_FOOD_STIR_FRY:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_StirFry);
                        var_1 = 120;
                        break;
                    case ITEM_FOOD_FRIED_RICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FriedRice);
                        var_1 = 120;
                        break;
                    case ITEM_FOOD_SAVORY_PANCAKE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_SavoryPancake);
                        var_1 = 120;
                        break;
                    case ITEM_FOOD_SANDWICH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Sandwich);
                        var_1 = 120;
                        break;
                    case ITEM_FOOD_FRUIT_JUICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FruitJuice);
                        var_1 = 100;
                        break;
                    case ITEM_FOOD_VEGETABLE_JUICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_VegetableJuice);
                        var_1 = 100;
                        break;
                    case ITEM_FOOD_MIXED_JUICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MixedJuice);
                        var_1 = 180;
                        break;
                    case ITEM_FOOD_FRUIT_LATTE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FruitLatte);
                        var_1 = 300;
                        break;
                    case ITEM_FOOD_VEGETABLE_LATTE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_VegetableLatte);
                        var_1 = 300;
                        break;
                    case ITEM_FOOD_MIXED_LATTE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MixedLatte);
                        var_1 = 620;
                        break;
                    case ITEM_FOOD_STRAWBERRY_MILK:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_StrawberryMilk);
                        var_1 = 250;
                        break;
                    case ITEM_FOOD_STRAWBERRY_JAM:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_StrawberryJam);
                        var_1 = 200;
                        break;
                    case ITEM_FOOD_TOMATO_JUICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_TomatoJuice);
                        var_1 = 100;
                        break;
                    case ITEM_FOOD_PICKLED_TURNIP:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_PickledTurnip);
                        var_1 = 100;
                        break;
                    case ITEM_FOOD_FRENCH_FRIES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FrenchFries);
                        var_1 = 150;
                        break;
                    case ITEM_FOOD_PICKLES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Pickles);
                        var_1 = 100;
                        break;
                    case ITEM_FOOD_KETCHUP:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Ketchup);
                        var_1 = 220;
                        break;
                    case ITEM_FOOD_POPCORN:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Popcorn);
                        var_1 = 180;
                        break;
                    case ITEM_FOOD_CORN_FLAKES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CornFlakes);
                        var_1 = 190;
                        break;
                    case ITEM_FOOD_BAKED_CORN:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_BakedCorn);
                        var_1 = 175;
                        break;
                    case ITEM_FOOD_PINEAPPLE_JUICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_PineappleJuice);
                        var_1 = 700;
                        break;
                    case ITEM_FOOD_PUMPKIN_PUDDING:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_PumpkinPudding);
                        var_1 = 650;
                        break;
                    case ITEM_FOOD_PUMPKIN_STEW:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_PumpkinStew);
                        var_1 = 400;
                        break;
                    case ITEM_FOOD_HAPPY_EGGPLANT:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_HappyEggplant);
                        var_1 = 200;
                        break;
                    case ITEM_FOOD_SWEET_POTATOES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_SweetPotatoes);
                        var_1 = 250;
                        break;
                    case ITEM_FOOD_BAKED_SWEET_POTATO:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_BakedSweetPotato);
                        var_1 = 180;
                        break;
                    case ITEM_FOOD_GREENS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Greens);
                        var_1 = 120;
                        break;
                    case ITEM_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_JapaneseOmelet);
                        var_1 = 180;
                        break;
                    case ITEM_FOOD_OMELET:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Omelet);
                        var_1 = 250;
                        break;
                    case ITEM_FOOD_OMELET_RICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_OmeletRice);
                        var_1 = 400;
                        break;
                    case ITEM_FOOD_BOILED_EGG:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_BoiledEgg);
                        var_1 = 100;
                        break;
                    case ITEM_FOOD_HOT_MILK:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_HotMilk);
                        var_1 = 150;
                        break;
                    case ITEM_FOOD_BUTTER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Butter);
                        var_1 = 150;
                        break;
                    case ITEM_FOOD_CHEESE_CAKE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CheeseCake);
                        var_1 = 800;
                        break;
                    case ITEM_FOOD_CHEESE_FONDUE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CheeseFondue);
                        var_1 = 600;
                        break;
                    case ITEM_FOOD_APPLE_PIE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_ApplePie);
                        var_1 = 450;
                        break;
                    case ITEM_FOOD_APPLE_JAM:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_AppleJam);
                        var_1 = 90;
                        break;
                    case ITEM_FOOD_BAKED_APPLE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_AppleSouffle);
                        var_1 = 80;
                        break;
                    case ITEM_FOOD_MUSHROOM_RICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MushroomRice);
                        var_1 = 250;
                        break;
                    case ITEM_FOOD_BAMBOO_RICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_BambooRice);
                        var_1 = 230;
                        break;
                    case ITEM_FOOD_TRUFFLE_RICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_TruffleRice);
                        var_1 = 700;
                        break;
                    case ITEM_FOOD_SUSHI:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Sushi);
                        var_1 = 420;
                        break;
                    case ITEM_FOOD_JAM_BUN:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_JamBun);
                        var_1 = 250;
                        break;
                    case ITEM_FOOD_DINNER_ROLL:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_DinnerRoll);
                        var_1 = 300;
                        break;
                    case ITEM_FOOD_RAISIN_BREAD:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RaisinBread);
                        var_1 = 200;
                        break;
                    case ITEM_FOOD_GRAPE_JAM:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_GrapeJam);
                        var_1 = 90;
                        break;
                    case ITEM_FOOD_CURRY_BREAD:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CurryBread);
                        var_1 = 350;
                        break;
                    case ITEM_FOOD_SASHIMI:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Sashimi);
                        var_1 = 230;
                        break;
                    case ITEM_FOOD_GRILLED_FISH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_GrilledFish);
                        var_1 = 230;
                        break;
                    case ITEM_FOOD_CHIRASHI_SUSHI:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_ChirashiSushi);
                        var_1 = 700;
                        break;
                    case ITEM_FOOD_PIZZA:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Pizza);
                        var_1 = 700;
                        break;
                    case ITEM_FOOD_NOODLES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Noodles);
                        var_1 = 120;
                        break;
                    case ITEM_FOOD_CURRY_NOODLES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CurryNoodles);
                        var_1 = 200;
                        break;
                    case ITEM_FOOD_TEMPURA_NOODLES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_TempuraNoodles);
                        var_1 = 420;
                        break;
                    case ITEM_FOOD_FRIED_NOODLES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FriedNoodles);
                        var_1 = 200;
                        break;
                    case ITEM_FOOD_BUCKWHEAT_NOODLES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_BuckwheatNoodles);
                        var_1 = 300;
                        break;
                    case ITEM_FOOD_NOODLES_W_TEMPURA:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_NoodlesWTempura);
                        var_1 = 600;
                        break;
                    case ITEM_FOOD_FRIED_BUCKWHEAT_NOODLES:
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FriedNoodles2);
#elif defined(REGION_US)
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FriedNoodles);
#endif
                        var_1 = 380;
                        break;
                    case ITEM_FOOD_BUCKWHEAT_CHIPS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_BuckwheatChips);
                        var_1 = 300;
                        break;
                    case ITEM_FOOD_COOKIES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Cookies);
                        var_1 = 300;
                        break;
                    case ITEM_FOOD_CHOCOLATE_COOKIES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_ChocolateCookies);
                        var_1 = 500;
                        break;
                    case ITEM_FOOD_TEMPURA:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Tempura);
                        var_1 = 300;
                        break;
                    case ITEM_FOOD_ICE_CREAM:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_IceCream);
                        var_1 = 300;
                        break;
                    case ITEM_FOOD_CAKE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Cake);
                        var_1 = 500;
                        break;
                    case ITEM_FOOD_CHOCOLATE_CAKE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_ChocolateCake);
                        var_1 = 650;
                        break;
                    case ITEM_FOOD_RELAXATION_TEA:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RelaxationTea);
                        var_1 = 1500;
                        break;
                    case ITEM_FOOD_TOAST:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Toast);
                        var_1 = 150;
                        break;
                    case ITEM_FOOD_FRENCH_TOAST:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FrenchToast);
                        var_1 = 350;
                        break;
                    case ITEM_FOOD_PUDDING:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Pudding);
                        var_1 = 200;
                        break;
                    case ITEM_FOOD_MOUNTAIN_STEW:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MountainStew);
                        var_1 = 320;
                        break;
                    case ITEM_FOOD_MOON_DUMPLINGS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MoonDumplings);
                        var_1 = 150;
                        break;
                    case ITEM_FOOD_RICE_CAKE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RiceCake);
                        var_1 = 201;
                        break;
                    case ITEM_FOOD_ROASTED_RICE_CAKE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RoastedRiceCake);
                        var_1 = 250;
                        break;
                    case ITEM_FOOD_ELLI_LEAVES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_ElliLeaves);
                        var_1 = 5000;
                        break;
                    case ITEM_FOOD_FAILED_DISH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FailedDish);
                        var_1 = 0;
                        break;
                    case ITEM_FOOD_FAILED_DRINK:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FailedDish);
                        var_1 = 0;
                        break;
                    case ITEM_FOOD_FAILED_POT_DISH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FailedDish);
                        var_1 = 0;
                        break;
                    case ITEM_FOOD_FAILED_DESSERT:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FailedDish);
                        var_1 = 0;
                        break;
                    case ITEM_FOOD_FAILED_BREAD:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FailedDish);
                        var_1 = 0;
                        break;
                    case ITEM_FOOD_FAILED_NOODLES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FailedDish);
                        var_1 = 0;
                        break;
                    case ITEM_FOOD_SMALL_FISH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_SmallFish);
                        var_1 = 50;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUNDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_MEDIUM_FISH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MediumFish);
                        var_1 = 120;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUNDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_LARGE_FISH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_LargeFish);
                        var_1 = 200;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUNDAY_PRODUCT;
                        break;
                    case ITEM_FOOD_TOASTED_RICE_BALL:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_ToastedRiceBall);
                        var_1 = 150;
                        break;
                    case ITEM_FOOD_TEMPURA_RICE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_TempuraRice);
                        var_1 = 600;
                        break;
                    case ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_EggBowl);
                        var_1 = 300;
                        break;
                    case ITEM_FOOD_RICE_GRUEL:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RiceGruel);
                        var_1 = 200;
                        break;
                    case ITEM_FOOD_PANCAKES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Pancakes);
                        var_1 = 550;
                        break;
                    case ITEM_FOOD_FISH_STICKS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FishSticks);
                        var_1 = 230;
                        break;
                    case ITEM_FOOD_CANDIED_POTATO:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CandiedPotato);
                        var_1 = 300;
                        break;
                    case ITEM_FOOD_POTATO_PANCAKES_OR_CROQUETTE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Croquette);
                        var_1 = 500;
                        break;
                }
                break;
            case HELD_ITEM_KIND_ARTICLE:
                switch (GetPlayerHeldArticleId())
                {
                    case ITEM_ARTICLE_FLOWER_MOON_DROP:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FlowerMoonDrop);
                        var_1 = 120;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT;
                        break;
                    case ITEM_ARTICLE_FLOWER_PINK_CAT:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FlowerPinkCat);
                        var_1 = 75;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT;
                        break;
                    case ITEM_ARTICLE_FLOWER_MAGIC_BLUE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FlowerMagicBlue);
                        var_1 = 150;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_ARTICLE_FLOWER_MAGIC_RED:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FlowerMagicRed);
                        var_1 = 200;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT;
                        break;
                    case ITEM_ARTICLE_FLOWER_TOY:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FlowerToy);
                        var_1 = 101;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT;
                        break;
                    case ITEM_ARTICLE_WOOL_S:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_WoolS);
                        var_1 = 100;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_WEDNESDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_WOOL_M:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_WoolM);
                        var_1 = 400;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_WEDNESDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_WOOL_L:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_WoolL);
                        var_1 = 500;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_WEDNESDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_WOOL_G:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_WoolG);
                        var_1 = 600;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_WEDNESDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_WOOL_P:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_WoolP);
                        var_1 = 1000;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_WEDNESDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_WOOL_X:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_WoolX);
                        var_1 = 2000;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_WEDNESDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_YARN_S:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_YarnS);
                        var_1 = 300;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SATURDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_YARN_M:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_YarnM);
                        var_1 = 700;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SATURDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_YARN_L:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_YarnL);
                        var_1 = 800;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SATURDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_YARN_G:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_YarnG);
                        var_1 = 1000;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SATURDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_YARN_P:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_YarnP);
                        var_1 = 1500;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SATURDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_YARN_X:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_YarnX);
                        var_1 = 4000;
                        var_3 = WON_SELLING_PRICE_SCHEDULE_SATURDAY_PRODUCT;
                        break;
                    case ITEM_ARTICLE_JUNK_ORE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_JunkOre);
                        var_1 = 1;
                        break;
                    case ITEM_ARTICLE_COPPER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Copper);
                        var_1 = 15;
                        break;
                    case ITEM_ARTICLE_SILVER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Silver);
                        var_1 = 20;
                        break;
                    case ITEM_ARTICLE_GOLD:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Gold);
                        var_1 = 25;
                        break;
                    case ITEM_ARTICLE_MYSTRILE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Mystrile);
                        var_1 = 40;
                        break;
                    case ITEM_ARTICLE_ORICHALC:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Orichalc);
                        var_1 = 50;
                        break;
                    case ITEM_ARTICLE_ADAMANTITE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Adamantite);
                        var_1 = 50;
                        break;
                    case ITEM_ARTICLE_MOON_STONE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MoonStone);
                        var_1 = 55;
                        break;
                    case ITEM_ARTICLE_SAND_ROSE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_SandRose);
                        var_1 = 60;
                        break;
                    case ITEM_ARTICLE_PINK_DIAMOND:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_PinkDiamond);
                        var_1 = 10000;
                        break;
                    case ITEM_ARTICLE_ALEXANDRITE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Alexandrite);
                        var_1 = 10000;
                        break;
                    case ITEM_ARTICLE_MYTHIC_STONE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_MythicStone);
                        var_1 = 20000;
                        break;
                    case ITEM_ARTICLE_DIAMOND:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Diamond);
                        var_1 = 100;
                        break;
                    case ITEM_ARTICLE_EMERALD:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Emerald);
                        var_1 = 80;
                        break;
                    case ITEM_ARTICLE_RUBY:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Ruby);
                        var_1 = 75;
                        break;
                    case ITEM_ARTICLE_TOPAZ:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Topaz);
                        var_1 = 70;
                        break;
                    case ITEM_ARTICLE_PERIDOT:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Peridot);
                        var_1 = 68;
                        break;
                    case ITEM_ARTICLE_FLUORITE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Fluorite);
                        var_1 = 65;
                        break;
                    case ITEM_ARTICLE_AGATE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Agate);
                        var_1 = 62;
                        break;
                    case ITEM_ARTICLE_AMETHYST:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Amethyst);
                        var_1 = 60;
                        break;
                    case ITEM_ARTICLE_HARVEST_GODDESS_JEWEL:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_HarvestGoddessJewel);
                        var_4 = TRUE;
                        break;
                    case ITEM_ARTICLE_KAPPA_JEWEL:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_KappaJewel);
                        var_4 = TRUE;
                        break;
                    case ITEM_ARTICLE_JEWEL_OF_TRUTH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_JewelOfTruth);
                        var_4 = TRUE;
                        break;
                    case ITEM_ARTICLE_SPRING_SUN:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_UnusedItem);
                        var_1 = 3000;
                        break;
                    case ITEM_ARTICLE_SUMMER_SUN:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_UnusedItem);
                        var_1 = 20000;
                        break;
                    case ITEM_ARTICLE_AUTUMN_SUN:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_UnusedItem);
                        var_1 = 30000;
                        break;
                    case ITEM_ARTICLE_WINTER_SUN:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_UnusedItem);
                        var_1 = 100000;
                        break;
                    case ITEM_ARTICLE_BRACELET:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Bracelet);
                        var_1 = 2000;
                        break;
                    case ITEM_ARTICLE_NECKLACE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Necklace);
                        var_1 = 2000;
                        break;
                    case ITEM_ARTICLE_EARRINGS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Earrings);
                        var_1 = 2000;
                        break;
                    case ITEM_ARTICLE_BROOCH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Brooch);
                        var_1 = 2000;
                        break;
                    case ITEM_ARTICLE_WEEDS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Weeds);
                        var_1 = 0;
                        break;
                    case ITEM_ARTICLE_STONES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Stones);
                        var_1 = 0;
                        break;
                    case ITEM_ARTICLE_BRANCHES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Branches);
                        var_1 = 0;
                        break;
                    case ITEM_ARTICLE_LITHOGRAPH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RecipeFrenchFries);
                        SetTextVariableToString(TEXT_VARIABLE_3, gText_ShopEvent_Won_ItemDescriptor_RecipeFrenchFries);
                        var_1 = 70000;
                        break;
                    case ITEM_ARTICLE_MESSAGE_IN_A_BOTTLE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RecipeKetchup);
                        var_1 = 60000;
                        break;
                    case ITEM_ARTICLE_BALL:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Ball);
                        var_1 = 50;
                        break;
                    case ITEM_ARTICLE_PIRATE_TREASURE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_PirateTreasure);
                        var_1 = 10000;
                        break;
                    case ITEM_ARTICLE_FOSSIL_OF_FISH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FossilOfFish);
                        var_1 = 5000;
                        break;
                    case ITEM_ARTICLE_EMPTY_CAN:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_EmptyCan);
                        var_1 = 0;
                        break;
                    case ITEM_ARTICLE_BOOTS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Boots);
                        var_1 = 0;
                        break;
                    case ITEM_ARTICLE_FISH_BONES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FishBones);
                        var_1 = 0;
                        break;
                    case ITEM_ARTICLE_VANS_FAVORITE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_VansFavorite);
                        var_1 = 50000;
                        break;
                    case ITEM_ARTICLE_TV_CHANGER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_TVChanger);
                        SetTextVariableToString(TEXT_VARIABLE_3, gText_ShopEvent_Won_ItemDescriptor_TVChanger);
                        var_1 = 50000000;
                        break;
                    case ITEM_ARTICLE_SHOPPING_MASTER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_ShoppingMaster);
                        var_1 = 99999999;
                        break;
                    case ITEM_ARTICLE_RIDDLE_BOOK:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RiddleBook);
                        var_1 = 500000;
                        break;
                    case ITEM_ARTICLE_GIFT_FROM_HARVEST_GODDESS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_GiftFromHarvestGoddess);
                        SetTextVariableToString(TEXT_VARIABLE_3, gText_ShopEvent_Won_ItemDescriptor_GiftFromHarvestGoddess);
                        var_1 = 1000000;
                        break;
                    case ITEM_ARTICLE_ALBUM_1:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Album1);
                        var_1 = 200;
                        break;
                    case ITEM_ARTICLE_ALBUM_2:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Album2);
                        var_1 = 300;
                        break;
                    case ITEM_ARTICLE_ALBUM_3:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Album3);
                        var_1 = 300;
                        break;
                    case ITEM_ARTICLE_ALBUM_4:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Album4);
                        var_1 = 400;
                        break;
                    case ITEM_ARTICLE_ALBUM_5:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Album5);
                        var_1 = 400;
                        break;
                    case ITEM_ARTICLE_ALBUM_6:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Album6);
                        var_1 = 500;
                        break;
                    case ITEM_ARTICLE_ALBUM_7:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Album7);
                        var_1 = 500;
                        break;
                    case ITEM_ARTICLE_ALBUM_8:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Album8);
                        var_1 = 600;
                        break;
                    case ITEM_ARTICLE_ALBUM_9:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Album9);
                        var_1 = 600;
                        break;
                    case ITEM_ARTICLE_ALBUM_10:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Album10);
                        var_1 = 700;
                        break;
                    case ITEM_ARTICLE_RPS_PRIZE_90_WINS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_UnusedItem);
                        var_1 = 900000;
                        break;
                    case ITEM_ARTICLE_RPS_PRIZE_80_WINS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_UnusedItem);
                        var_1 = 800000;
                        break;
                    case ITEM_ARTICLE_RPS_PRIZE_70_WINS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_UnusedItem);
                        var_1 = 700000;
                        break;
                    case ITEM_ARTICLE_RPS_PRIZE_60_WINS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_UnusedItem);
                        var_1 = 600000;
                        break;
                    case ITEM_ARTICLE_ALL_ABOUT_BGM:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_AllAboutBGM);
                        var_1 = 500000;
                        break;
                    case ITEM_ARTICLE_NEW_RECORD_1:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_NewRecord);
                        var_1 = 100000;
                        break;
                    case ITEM_ARTICLE_NEW_RECORD_2:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_NewRecord);
                        var_1 = 100000;
                        break;
                    case ITEM_ARTICLE_NEW_RECORD_3:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_NewRecord);
                        var_1 = 100000;
                        break;
                    case ITEM_ARTICLE_NEW_RECORD_4:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_NewRecord);
                        var_1 = 100000;
                        break;
                    case ITEM_ARTICLE_NEW_RECORD_5:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_NewRecord);
                        var_1 = 100000;
                        break;
                    case ITEM_ARTICLE_NEXT_NUMBER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_NextNumber);
                        var_1 = 1000000;
                        break;
                    case ITEM_ARTICLE_ALL_ABOUT_LETTERS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_AllAboutLetters);
                        var_1 = 50000000;
                        break;
                    case ITEM_ARTICLE_PERFUME:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Perfume);
                        var_1 = 6000;
                        break;
                    case ITEM_ARTICLE_PHOTO:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Picture);
                        var_4 = TRUE;
                        break;
                    case ITEM_ARTICLE_ALL_ABOUT_BOOKS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_AllAboutBooks);
                        var_1 = 50000000;
                        break;
                    case ITEM_ARTICLE_INVITATION:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_HarvestSpriteInvitation);
                        var_1 = 7000;
                        break;
                    case ITEM_ARTICLE_DRESS:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Dress);
                        var_1 = 12000;
                        break;
                    case ITEM_ARTICLE_FACIAL_PACK:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_FacialPack);
                        var_1 = 2000;
                        break;
                    case ITEM_ARTICLE_SKIN_LOTION:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_SkinLotion);
                        var_1 = 1700;
                        break;
                    case ITEM_ARTICLE_SUNBLOCK:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Sunblock);
                        var_1 = 1500;
                        break;
                    case ITEM_ARTICLE_LUMBER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_Lumber);
                        var_1 = 25;
                        break;
                    case ITEM_ARTICLE_GOLDEN_LUMBER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_GoldenLumber);
                        var_1 = 50000;
                        break;
                    case ITEM_ARTICLE_ANIMAL_FODDER:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_AnimalFodder);
                        var_1 = 10;
                        break;
                    case ITEM_ARTICLE_CHICKEN_FEED:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_ChickenFeed);
                        var_1 = 5;
                        break;
                    case ITEM_ARTICLE_RPS_MASTER_QUALIFICATION:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RPSMasterQualification);
                        SetTextVariableToString(TEXT_VARIABLE_3, gText_ShopEvent_Won_ItemDescriptor_RPSMasterQualification);
                        var_1 = 1000000;
                        break;
                    case ITEM_ARTICLE_FRISBEE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_DogDisk);
                        var_4 = TRUE;
                        break;
                    case ITEM_ARTICLE_RICKS_WATCH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_RicksWatch);
                        var_4 = TRUE;
                        break;
                    case ITEM_ARTICLE_KAIS_LUCKY_CHARM:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_KaisLuckyCharm);
                        var_4 = TRUE;
                        break;
                    case ITEM_ARTICLE_CLIFFS_NECKLACE:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_CliffsNecklace);
                        var_4 = TRUE;
                        break;
                    case ITEM_ARTICLE_GRAYS_BROOCH:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_GraysBrooch);
                        var_4 = TRUE;
                        break;
                    case ITEM_ARTICLE_DOCTORS_GOODIES:
                        SetTextVariableToString(TEXT_VARIABLE_1, gText_ShopEvent_Won_ItemName_DoctorsGoodies);
                        var_4 = TRUE;
                        break;
                }
                break;
            case HELD_ITEM_KIND_DOG:
            case HELD_ITEM_KIND_CHICKEN:
            case HELD_ITEM_KIND_BASKET:
                var_4 = TRUE;
                break;
        }
    }
    if (var_1 == 0)
    {
        var_2 = 0;
    }
    else
    {
        if (var_1 == 1)
        {
            var_2 = 0;
        }
        else
        {
            if (var_1 == 99999999)
            {
                var_2 = 0;
            }
            else
            {
                if (var_1 % 1000000 == 0)
                {
                    var_2 = 0;
                }
                else
                {
                    if (var_1 % 100000 == 0)
                    {
                        var_2 = 10000;
                    }
                    else
                    {
                        if (var_1 % 10000 == 0)
                        {
                            var_2 = 1000;
                        }
                        else
                        {
                            if (var_1 % 1000 == 0)
                            {
                                var_2 = 100;
                            }
                            else
                            {
                                if (var_1 % 100 == 0)
                                {
                                    var_2 = 10;
                                }
                                else
                                {
                                    var_2 = 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    switch (RandomIntInclusive(0, 9))
    {
        case 1:
            var_1 = var_1 + var_2;
            break;
        case 2:
            var_1 = var_1 + var_2 * 2;
            break;
        case 3:
            var_1 = var_1 + var_2 * 3;
            break;
        case 4:
            var_1 = var_1 + var_2 * 4;
            break;
        case 5:
            var_1 = var_1 + var_2 * 5;
            break;
        case 6:
            var_1 = var_1 + var_2 * 6;
            break;
        case 7:
            var_1 = var_1 + var_2 * 7;
            break;
        case 8:
            var_1 = var_1 + var_2 * NEG(1);
            break;
        case 9:
            var_1 = var_1 + var_2 * NEG(2);
            break;
    }
    switch (var_3)
    {
        case WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT:
            switch (VarGet(VAR_SEASON))
            {
                case SEASON_SPRING:
                    var_1 = var_1;
                    break;
                case SEASON_SUMMER:
                    var_1 = var_1 + var_1 / 20;
                    break;
                case SEASON_FALL:
                    var_1 = var_1 + var_1 / 10;
                    break;
                case SEASON_WINTER:
                    var_1 = var_1 + var_1 / 5;
                    break;
            }
            break;
        case WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT:
            switch (VarGet(VAR_SEASON))
            {
                case SEASON_SPRING:
                    var_1 = var_1 + var_1 / 5;
                    break;
                case SEASON_SUMMER:
                    var_1 = var_1;
                    break;
                case SEASON_FALL:
                    var_1 = var_1 + var_1 / 20;
                    break;
                case SEASON_WINTER:
                    var_1 = var_1 + var_1 / 10;
                    break;
            }
            break;
        case WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT:
            switch (VarGet(VAR_SEASON))
            {
                case SEASON_SPRING:
                    var_1 = var_1 + var_1 / 8;
                    break;
                case SEASON_SUMMER:
                    var_1 = var_1 + var_1 / 10;
                    break;
                case SEASON_FALL:
                    var_1 = var_1;
                    break;
                case SEASON_WINTER:
                    var_1 = var_1 + var_1 / 10;
                    break;
            }
            break;
        case WON_SELLING_PRICE_SCHEDULE_WINTER_PRODUCT:
            switch (VarGet(VAR_SEASON))
            {
                case SEASON_SPRING:
                    var_1 = var_1 + var_1 / 20;
                    break;
                case SEASON_SUMMER:
                    var_1 = var_1 + var_1 / 10;
                    break;
                case SEASON_FALL:
                    var_1 = var_1 + var_1 / 5;
                    break;
                case SEASON_WINTER:
                    var_1 = var_1;
                    break;
            }
            break;
        case WON_SELLING_PRICE_SCHEDULE_SUNDAY_PRODUCT:
            if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_SUNDAY)
            {
                var_1 = var_1 + var_1 / 20;
            }
            break;
        case WON_SELLING_PRICE_SCHEDULE_MONDAY_PRODUCT:
            if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_MONDAY)
            {
                var_1 = var_1 + var_1 / 20;
            }
            break;
        case WON_SELLING_PRICE_SCHEDULE_TUESDAY_PRODUCT:
            if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_TUESDAY)
            {
                var_1 = var_1 + var_1 / 20;
            }
            break;
        case WON_SELLING_PRICE_SCHEDULE_WEDNESDAY_PRODUCT:
            if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_WEDNESDAY)
            {
                var_1 = var_1 + var_1 / 20;
            }
            break;
        case WON_SELLING_PRICE_SCHEDULE_THURSDAY_PRODUCT:
            if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_THURSDAY)
            {
                var_1 = var_1 + var_1 / 20;
            }
            break;
        case WON_SELLING_PRICE_SCHEDULE_FRIDAY_PRODUCT:
            if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_FRIDAY)
            {
                var_1 = var_1 + var_1 / 20;
            }
            break;
        case WON_SELLING_PRICE_SCHEDULE_SATURDAY_PRODUCT:
            if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_SATURDAY)
            {
                var_1 = var_1 + var_1 / 20;
            }
            break;
    }
    SetTextVariableToNumber(TEXT_VARIABLE_2, var_1);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_WON);
    if (var_4 == TRUE)
    {
        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
        ShowTalkMessage(gText_ShopEvent_Won_ItemNotPurchased);
    }
    else
    {
        if (var_1 <= 0)
        {
            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
            ShowTalkMessage(gText_ShopEvent_Won_ItemHasNoValue);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && GetPlayerHeldArticleId() == ITEM_ARTICLE_LITHOGRAPH || GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && GetPlayerHeldArticleId() == ITEM_ARTICLE_TV_CHANGER || GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && GetPlayerHeldArticleId() == ITEM_ARTICLE_GIFT_FROM_HARVEST_GODDESS || GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE && GetPlayerHeldArticleId() == ITEM_ARTICLE_RPS_MASTER_QUALIFICATION)
            {
                ShowTalkMessage(gText_ShopEvent_Won_OfferPriceWithItemDescriptor);
            }
            else
            {
                ShowTalkMessage(gText_ShopEvent_Won_OfferPrice);
            }
            var_0 = Show2TalkChoices(gText_ShopEvent_Won_ChoiceSell, gText_ShopEvent_Won_ChoiceKeepItem);
            switch (var_0)
            {
                case CHOICE_OPTION_1:
                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                    ShowTalkMessage(gText_ShopEvent_Won_SaleCompleted);
                    CloseTalkWindow();
                    UsePlayerHeldItem();
                    AddMoney(var_1);
                    AddMarriageCandidateLove(ENTITY_WON, 10);
                    break;
                case CHOICE_OPTION_2:
                    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                    ShowTalkMessage(gText_ShopEvent_Won_SaleDeclinedWarning);
                    break;
            }
        }
    }
    CloseTalkWindow();
}
