#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1087_NPCEvent_Thomas_DialogueAndGiftResponses.h"

void EventScript_1087_NPCEvent_Thomas_DialogueAndGiftResponses(void)
{
    int var_0, var_1, var_2, var_3;
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    var_2 = GetEntityFacing(ENTITY_THOMAS);
    SetEntityFacing(ENTITY_THOMAS, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_02)
    {
        switch (GetEntityMapId(ENTITY_THOMAS))
        {
            case MAP_FARM:
                JumpToScript(EventScript_0748_NPCEvent_Thomas_RandomItemRequestDelivery);
                break;
        }
    }
    if (VarGet(VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_JEWELS_OF_TRUTH_REWARD_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
    {
        JumpToScript(EventScript_0829_AchievementEvent_Collection_JewelsOfTruthExchange);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    if (IsPlayerHoldingNothing() || (VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS) || (VarGet(VAR_KAREN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_MANNA_FLATTERS_JEFF_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS) || (VarGet(VAR_ANN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS))
    {
        var_0 = NPC_INTERACTION_NO_APPLICABLE_GIFT;
    }
    else
    {
        switch (GetPlayerHeldItemKind())
        {
            case HELD_ITEM_KIND_FOOD:
                switch (GetPlayerHeldFoodId())
                {
                    case ITEM_FOOD_QUEEN_OF_THE_NIGHT_OR_MYSTERY_FLOWER:
                        var_0 = NPC_INTERACTION_NO_APPLICABLE_GIFT;
                        break;
                    case ITEM_FOOD_WINE:
                    case ITEM_FOOD_BUCKWHEAT_FLOUR:
                    case ITEM_FOOD_WILD_GRAPE_JUICE:
                    case ITEM_FOOD_SWEET_POTATOES:
                    case ITEM_FOOD_CHEESE_FONDUE:
                    case ITEM_FOOD_APPLE_PIE:
                    case ITEM_FOOD_JAM_BUN:
                    case ITEM_FOOD_PIZZA:
                    case ITEM_FOOD_BUCKWHEAT_NOODLES:
                    case ITEM_FOOD_NOODLES_W_TEMPURA:
                    case ITEM_FOOD_RELAXATION_TEA:
                    case ITEM_FOOD_FRENCH_TOAST:
                    case ITEM_FOOD_CANDIED_POTATO:
                        var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                        break;
                    case ITEM_FOOD_TURNIP:
                    case ITEM_FOOD_POTATO:
                    case ITEM_FOOD_STRAWBERRY:
                    case ITEM_FOOD_PUMPKIN:
                    case ITEM_FOOD_PINEAPPLE:
                    case ITEM_FOOD_SWEET_POTATO:
                    case ITEM_FOOD_REGULAR_QUALITY_EGG:
                    case ITEM_FOOD_GOOD_QUALITY_EGG:
                    case ITEM_FOOD_HIGH_QUALITY_EGG:
                    case ITEM_FOOD_GOLDEN_EGG:
                    case ITEM_FOOD_P_EGG:
                    case ITEM_FOOD_X_EGG:
                    case ITEM_FOOD_SPA_BOILED_EGG:
                    case ITEM_FOOD_MILK_S:
                    case ITEM_FOOD_MILK_M:
                    case ITEM_FOOD_MILK_L:
                    case ITEM_FOOD_MILK_G:
                    case ITEM_FOOD_MILK_P:
                    case ITEM_FOOD_MILK_X:
                    case ITEM_FOOD_CHEESE_S:
                    case ITEM_FOOD_CHEESE_M:
                    case ITEM_FOOD_CHEESE_L:
                    case ITEM_FOOD_CHEESE_G:
                    case ITEM_FOOD_CHEESE_P:
                    case ITEM_FOOD_CHEESE_X:
                    case ITEM_FOOD_HONEY:
                    case ITEM_FOOD_BAMBOO_SHOOT:
                    case ITEM_FOOD_TRUFFLE:
                    case ITEM_FOOD_MISO_SOUP:
                    case ITEM_FOOD_PICKLED_TURNIP:
                    case ITEM_FOOD_PICKLES:
                    case ITEM_FOOD_PINEAPPLE_JUICE:
                    case ITEM_FOOD_PUMPKIN_STEW:
                    case ITEM_FOOD_HAPPY_EGGPLANT:
                    case ITEM_FOOD_HOT_MILK:
                    case ITEM_FOOD_TEMPURA_NOODLES:
                    case ITEM_FOOD_FRIED_NOODLES:
                    case ITEM_FOOD_BUCKWHEAT_CHIPS:
                    case ITEM_FOOD_TEMPURA:
                    case ITEM_FOOD_CAKE:
                    case ITEM_FOOD_MOUNTAIN_STEW:
                    case ITEM_FOOD_MOON_DUMPLINGS:
                    case ITEM_FOOD_RICE_CAKE:
                    case ITEM_FOOD_ROASTED_RICE_CAKE:
                    case ITEM_FOOD_ELLI_LEAVES:
                    case ITEM_FOOD_TEMPURA_RICE:
                    case ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL:
                    case ITEM_FOOD_PANCAKES:
                    case ITEM_FOOD_POTATO_PANCAKES_OR_CROQUETTE:
                        var_0 = NPC_INTERACTION_LIKED_GIFT;
                        break;
                    case ITEM_FOOD_CUCUMBER:
                    case ITEM_FOOD_CABBAGE:
                    case ITEM_FOOD_TOMATO:
                    case ITEM_FOOD_CORN:
                    case ITEM_FOOD_ONION:
                    case ITEM_FOOD_EGGPLANT:
                    case ITEM_FOOD_CARROT:
                    case ITEM_FOOD_SPINACH:
                    case ITEM_FOOD_GREEN_PEPPER:
                    case ITEM_FOOD_MAYONNAISE_S:
                    case ITEM_FOOD_MAYONNAISE_M:
                    case ITEM_FOOD_MAYONNAISE_L:
                    case ITEM_FOOD_MAYONNAISE_G:
                    case ITEM_FOOD_MAYONNAISE_P:
                    case ITEM_FOOD_MAYONNAISE_X:
                    case ITEM_FOOD_APPLE:
                    case ITEM_FOOD_WILD_GRAPES:
                    case ITEM_FOOD_MUSHROOM:
                    case ITEM_FOOD_POISONOUS_MUSHROOM:
                    case ITEM_FOOD_BODIGIZER:
                    case ITEM_FOOD_BODIGIZER_XL:
                    case ITEM_FOOD_TURBOJOLT:
                    case ITEM_FOOD_TURBOJOLT_XL:
                    case ITEM_FOOD_GRAPE_JUICE:
                    case ITEM_FOOD_RICE_BALL:
                    case ITEM_FOOD_BREAD:
                    case ITEM_FOOD_OIL:
                    case ITEM_FOOD_FLOUR:
                    case ITEM_FOOD_CURRY_POWDER:
                    case ITEM_FOOD_MUFFIN_MIX_OR_RICE_FLOUR:
                    case ITEM_FOOD_RELAX_TEA_LEAVES:
                    case ITEM_FOOD_SUGDW_APPLE:
                    case ITEM_FOOD_HMSGB_APPLE:
                    case ITEM_FOOD_AEPFE_APPLE:
                    case ITEM_FOOD_SALAD:
                    case ITEM_FOOD_CURRY_RICE:
                    case ITEM_FOOD_STEW:
                    case ITEM_FOOD_STIR_FRY:
                    case ITEM_FOOD_FRIED_RICE:
                    case ITEM_FOOD_SAVORY_PANCAKE:
                    case ITEM_FOOD_SANDWICH:
                    case ITEM_FOOD_FRUIT_JUICE:
                    case ITEM_FOOD_VEGETABLE_JUICE:
                    case ITEM_FOOD_MIXED_JUICE:
                    case ITEM_FOOD_FRUIT_LATTE:
                    case ITEM_FOOD_VEGETABLE_LATTE:
                    case ITEM_FOOD_MIXED_LATTE:
                    case ITEM_FOOD_STRAWBERRY_MILK:
                    case ITEM_FOOD_STRAWBERRY_JAM:
                    case ITEM_FOOD_TOMATO_JUICE:
                    case ITEM_FOOD_FRENCH_FRIES:
                    case ITEM_FOOD_KETCHUP:
                    case ITEM_FOOD_POPCORN:
                    case ITEM_FOOD_CORN_FLAKES:
                    case ITEM_FOOD_BAKED_CORN:
                    case ITEM_FOOD_PUMPKIN_PUDDING:
                    case ITEM_FOOD_BAKED_SWEET_POTATO:
                    case ITEM_FOOD_GREENS:
                    case ITEM_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET:
                    case ITEM_FOOD_OMELET:
                    case ITEM_FOOD_OMELET_RICE:
                    case ITEM_FOOD_BOILED_EGG:
                    case ITEM_FOOD_BUTTER:
                    case ITEM_FOOD_CHEESE_CAKE:
                    case ITEM_FOOD_APPLE_JAM:
                    case ITEM_FOOD_BAKED_APPLE:
                    case ITEM_FOOD_MUSHROOM_RICE:
                    case ITEM_FOOD_BAMBOO_RICE:
                    case ITEM_FOOD_TRUFFLE_RICE:
                    case ITEM_FOOD_DINNER_ROLL:
                    case ITEM_FOOD_RAISIN_BREAD:
                    case ITEM_FOOD_GRAPE_JAM:
                    case ITEM_FOOD_CURRY_BREAD:
                    case ITEM_FOOD_GRILLED_FISH:
                    case ITEM_FOOD_NOODLES:
                    case ITEM_FOOD_CURRY_NOODLES:
                    case ITEM_FOOD_FRIED_BUCKWHEAT_NOODLES:
                    case ITEM_FOOD_COOKIES:
                    case ITEM_FOOD_ICE_CREAM:
                    case ITEM_FOOD_TOAST:
                    case ITEM_FOOD_PUDDING:
                    case ITEM_FOOD_SMALL_FISH:
                    case ITEM_FOOD_MEDIUM_FISH:
                    case ITEM_FOOD_LARGE_FISH:
                    case ITEM_FOOD_TOASTED_RICE_BALL:
                    case ITEM_FOOD_RICE_GRUEL:
                    case ITEM_FOOD_FISH_STICKS:
                        var_0 = NPC_INTERACTION_NEUTRAL_GIFT;
                        break;
                    case ITEM_FOOD_BLUE_GRASS:
                    case ITEM_FOOD_GREEN_GRASS:
                    case ITEM_FOOD_RED_GRASS:
                    case ITEM_FOOD_YELLOW_GRASS:
                    case ITEM_FOOD_ORANGE_GRASS:
                    case ITEM_FOOD_PURPLE_GRASS:
                    case ITEM_FOOD_INDIGO_GRASS:
                    case ITEM_FOOD_BLACK_GRASS:
                    case ITEM_FOOD_WHITE_GRASS:
                    case ITEM_FOOD_SUSHI:
                    case ITEM_FOOD_SASHIMI:
                    case ITEM_FOOD_CHIRASHI_SUSHI:
                        var_0 = NPC_INTERACTION_DISLIKED_GIFT;
                        break;
                    case ITEM_FOOD_FAILED_DISH:
                    case ITEM_FOOD_FAILED_DRINK:
                    case ITEM_FOOD_FAILED_POT_DISH:
                    case ITEM_FOOD_FAILED_DESSERT:
                    case ITEM_FOOD_FAILED_BREAD:
                    case ITEM_FOOD_FAILED_NOODLES:
                        var_0 = NPC_INTERACTION_HATED_GIFT;
                        break;
                    case ITEM_FOOD_CHOCOLATE_CAKE:
                        if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14)
                        {
                            var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                        }
                        else
                        {
                            var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                        }
                        break;
                    case ITEM_FOOD_CHOCOLATE:
                    case ITEM_FOOD_CHOCOLATE_COOKIES:
                        if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14)
                        {
                            var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                        }
                        else
                        {
                            var_0 = NPC_INTERACTION_NEUTRAL_GIFT;
                        }
                        break;
                }
                break;
            case HELD_ITEM_KIND_ARTICLE:
                switch (GetPlayerHeldArticleId())
                {
                    case ITEM_ARTICLE_PINK_DIAMOND:
                    case ITEM_ARTICLE_DIAMOND:
                        var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                        break;
                    case ITEM_ARTICLE_FLOWER_MOON_DROP:
                    case ITEM_ARTICLE_FLOWER_PINK_CAT:
                    case ITEM_ARTICLE_FLOWER_MAGIC_BLUE:
                    case ITEM_ARTICLE_FLOWER_MAGIC_RED:
                    case ITEM_ARTICLE_FLOWER_TOY:
                    case ITEM_ARTICLE_WOOL_S:
                    case ITEM_ARTICLE_WOOL_M:
                    case ITEM_ARTICLE_WOOL_L:
                    case ITEM_ARTICLE_WOOL_G:
                    case ITEM_ARTICLE_WOOL_P:
                    case ITEM_ARTICLE_WOOL_X:
                    case ITEM_ARTICLE_YARN_S:
                    case ITEM_ARTICLE_YARN_M:
                    case ITEM_ARTICLE_YARN_L:
                    case ITEM_ARTICLE_YARN_G:
                    case ITEM_ARTICLE_YARN_P:
                    case ITEM_ARTICLE_YARN_X:
                    case ITEM_ARTICLE_SPRING_SUN:
                    case ITEM_ARTICLE_SUMMER_SUN:
                    case ITEM_ARTICLE_AUTUMN_SUN:
                    case ITEM_ARTICLE_WINTER_SUN:
                    case ITEM_ARTICLE_BALL:
                        var_0 = NPC_INTERACTION_NEUTRAL_GIFT;
                        break;
                    case ITEM_ARTICLE_JUNK_ORE:
                    case ITEM_ARTICLE_COPPER:
                    case ITEM_ARTICLE_SILVER:
                    case ITEM_ARTICLE_GOLD:
                    case ITEM_ARTICLE_MYSTRILE:
                    case ITEM_ARTICLE_ORICHALC:
                    case ITEM_ARTICLE_ADAMANTITE:
                    case ITEM_ARTICLE_MOON_STONE:
                    case ITEM_ARTICLE_SAND_ROSE:
                    case ITEM_ARTICLE_ALEXANDRITE:
                    case ITEM_ARTICLE_MYTHIC_STONE:
                    case ITEM_ARTICLE_EMERALD:
                    case ITEM_ARTICLE_RUBY:
                    case ITEM_ARTICLE_TOPAZ:
                    case ITEM_ARTICLE_PERIDOT:
                    case ITEM_ARTICLE_FLUORITE:
                    case ITEM_ARTICLE_AGATE:
                    case ITEM_ARTICLE_AMETHYST:
                    case ITEM_ARTICLE_LITHOGRAPH:
                    case ITEM_ARTICLE_MESSAGE_IN_A_BOTTLE:
                    case ITEM_ARTICLE_LUMBER:
                        var_0 = NPC_INTERACTION_DISLIKED_GIFT;
                        break;
                    case ITEM_ARTICLE_WEEDS:
                    case ITEM_ARTICLE_STONES:
                    case ITEM_ARTICLE_BRANCHES:
                    case ITEM_ARTICLE_PIRATE_TREASURE:
                    case ITEM_ARTICLE_FOSSIL_OF_FISH:
                    case ITEM_ARTICLE_EMPTY_CAN:
                    case ITEM_ARTICLE_BOOTS:
                    case ITEM_ARTICLE_FISH_BONES:
                    case ITEM_ARTICLE_GOLDEN_LUMBER:
                    case ITEM_ARTICLE_ANIMAL_FODDER:
                    case ITEM_ARTICLE_CHICKEN_FEED:
                        var_0 = NPC_INTERACTION_HATED_GIFT;
                        break;
                    case ITEM_ARTICLE_HARVEST_GODDESS_JEWEL:
                    case ITEM_ARTICLE_KAPPA_JEWEL:
                    case ITEM_ARTICLE_JEWEL_OF_TRUTH:
                    case ITEM_ARTICLE_VANS_FAVORITE:
                    case ITEM_ARTICLE_TV_CHANGER:
                    case ITEM_ARTICLE_SHOPPING_MASTER:
                    case ITEM_ARTICLE_RIDDLE_BOOK:
                    case ITEM_ARTICLE_GIFT_FROM_HARVEST_GODDESS:
                    case ITEM_ARTICLE_ALBUM_1:
                    case ITEM_ARTICLE_ALBUM_2:
                    case ITEM_ARTICLE_ALBUM_3:
                    case ITEM_ARTICLE_ALBUM_4:
                    case ITEM_ARTICLE_ALBUM_5:
                    case ITEM_ARTICLE_ALBUM_6:
                    case ITEM_ARTICLE_ALBUM_7:
                    case ITEM_ARTICLE_ALBUM_8:
                    case ITEM_ARTICLE_ALBUM_9:
                    case ITEM_ARTICLE_ALBUM_10:
                    case ITEM_ARTICLE_RPS_PRIZE_90_WINS:
                    case ITEM_ARTICLE_RPS_PRIZE_80_WINS:
                    case ITEM_ARTICLE_RPS_PRIZE_70_WINS:
                    case ITEM_ARTICLE_RPS_PRIZE_60_WINS:
                    case ITEM_ARTICLE_ALL_ABOUT_BGM:
                    case ITEM_ARTICLE_NEW_RECORD_1:
                    case ITEM_ARTICLE_NEW_RECORD_2:
                    case ITEM_ARTICLE_NEW_RECORD_3:
                    case ITEM_ARTICLE_NEW_RECORD_4:
                    case ITEM_ARTICLE_NEW_RECORD_5:
                    case ITEM_ARTICLE_NEXT_NUMBER:
                    case ITEM_ARTICLE_ALL_ABOUT_LETTERS:
                    case ITEM_ARTICLE_PHOTO:
                    case ITEM_ARTICLE_ALL_ABOUT_BOOKS:
                    case ITEM_ARTICLE_INVITATION:
                    case ITEM_ARTICLE_RPS_MASTER_QUALIFICATION:
                    case ITEM_ARTICLE_FRISBEE:
                    case ITEM_ARTICLE_RICKS_WATCH:
                    case ITEM_ARTICLE_KAIS_LUCKY_CHARM:
                    case ITEM_ARTICLE_CLIFFS_NECKLACE:
                    case ITEM_ARTICLE_GRAYS_BROOCH:
                    case ITEM_ARTICLE_DOCTORS_GOODIES:
                    case ITEM_ARTICLE_MYSTERY_TICKET:
                        var_0 = NPC_INTERACTION_NO_APPLICABLE_GIFT;
                        break;
                    case ITEM_ARTICLE_BRACELET:
                    case ITEM_ARTICLE_NECKLACE:
                    case ITEM_ARTICLE_EARRINGS:
                    case ITEM_ARTICLE_BROOCH:
                        var_0 = NPC_INTERACTION_ACCESSORY;
                        break;
                    case ITEM_ARTICLE_DRESS:
                    case ITEM_ARTICLE_FACIAL_PACK:
                    case ITEM_ARTICLE_SKIN_LOTION:
                    case ITEM_ARTICLE_SUNBLOCK:
                        var_0 = NPC_INTERACTION_COSMETIC;
                        break;
                    case ITEM_ARTICLE_PERFUME:
                        var_0 = NPC_INTERACTION_PERFUME;
                        break;
                }
                break;
            case HELD_ITEM_KIND_BASKET:
                var_0 = NPC_INTERACTION_NO_APPLICABLE_GIFT;
                break;
            case HELD_ITEM_KIND_DOG:
                var_0 = NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE;
                break;
            case HELD_ITEM_KIND_CHICKEN:
                var_0 = NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE;
                break;
        }
    }
    if (var_0 != NPC_INTERACTION_NO_APPLICABLE_GIFT)
    {
        if ((var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT) && IsCharacterBirthdayToday(ENTITY_THOMAS))
        {
            SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_BirthdayGiftAcknowledgement);
        }
        else
        {
            switch (var_0)
            {
                case NPC_INTERACTION_FAVORITE_GIFT:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_FavoriteGiftResponse);
                    break;
                case NPC_INTERACTION_LIKED_GIFT:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_LikedGiftResponse);
                    break;
                case NPC_INTERACTION_NEUTRAL_GIFT:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_NeutralGiftResponse);
                    break;
                case NPC_INTERACTION_DISLIKED_GIFT:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_DislikedGiftResponse);
                    break;
                case NPC_INTERACTION_HATED_GIFT:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_HatedGiftResponse);
                    break;
                case NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_FavorableAnimalResponse);
                    break;
                case NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_UnfavorableAnimalResponse);
                    break;
                case NPC_INTERACTION_ACCESSORY:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_AccessoryGiftResponse);
                    break;
                case NPC_INTERACTION_COSMETIC:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_CosmeticGiftResponse);
                    break;
                case NPC_INTERACTION_PERFUME:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_PerfumeGiftResponse);
                    break;
                case NPC_INTERACTION_THANKSGIVING_GIFT:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_ThanksgivingGiftResponse);
                    break;
            }
        }
        if (WasNpcGiftedToday(ENTITY_THOMAS) == FALSE)
        {
            switch (var_0)
            {
                case NPC_INTERACTION_FAVORITE_GIFT:
                    var_1 = 9;
                    break;
                case NPC_INTERACTION_LIKED_GIFT:
                    var_1 = 3;
                    break;
                case NPC_INTERACTION_NEUTRAL_GIFT:
                    var_1 = 1;
                    break;
                case NPC_INTERACTION_DISLIKED_GIFT:
                    var_1 = NEG(3);
                    break;
                case NPC_INTERACTION_HATED_GIFT:
                    var_1 = NEG(9);
                    break;
                case NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE:
                    var_1 = 1;
                    break;
                case NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE:
                    var_1 = NEG(3);
                    break;
                case NPC_INTERACTION_ACCESSORY:
                    var_1 = 9;
                    break;
                case NPC_INTERACTION_COSMETIC:
                    var_1 = 9;
                    break;
                case NPC_INTERACTION_PERFUME:
                    var_1 = 1;
                    break;
                case NPC_INTERACTION_THANKSGIVING_GIFT:
                    var_1 = 9;
                    break;
            }
        }
        else
        {
            switch (var_0)
            {
                case NPC_INTERACTION_FAVORITE_GIFT:
                    var_1 = 3;
                    break;
                case NPC_INTERACTION_LIKED_GIFT:
                    var_1 = 1;
                    break;
                case NPC_INTERACTION_NEUTRAL_GIFT:
                    var_1 = 0;
                    break;
                case NPC_INTERACTION_DISLIKED_GIFT:
                    var_1 = NEG(3);
                    break;
                case NPC_INTERACTION_HATED_GIFT:
                    var_1 = NEG(9);
                    break;
                case NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE:
                    var_1 = 0;
                    break;
                case NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE:
                    var_1 = NEG(3);
                    break;
                case NPC_INTERACTION_ACCESSORY:
                    var_1 = 3;
                    break;
                case NPC_INTERACTION_COSMETIC:
                    var_1 = 3;
                    break;
                case NPC_INTERACTION_PERFUME:
                    var_1 = 0;
                    break;
                case NPC_INTERACTION_THANKSGIVING_GIFT:
                    var_1 = 3;
                    break;
            }
        }
        if (IsCharacterBirthdayToday(ENTITY_THOMAS))
        {
            var_1 *= 5;
        }
        if (IsPlayerHeldItemWrapped())
        {
            var_1 = var_1 + var_1 / 4;
        }
        AddNpcFriendship(ENTITY_THOMAS, var_1);
        CloseTalkWindow();
        if (var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT || var_0 == NPC_INTERACTION_DISLIKED_GIFT || var_0 == NPC_INTERACTION_HATED_GIFT || var_0 == NPC_INTERACTION_ACCESSORY || var_0 == NPC_INTERACTION_COSMETIC || var_0 == NPC_INTERACTION_PERFUME || var_0 == NPC_INTERACTION_THANKSGIVING_GIFT)
        {
            UsePlayerHeldItem();
        }
        MarkNpcGifted(ENTITY_THOMAS);
    }
    else
    {
        if (IsPlayerHoldingTool())
        {
            switch (GetPlayerHeldToolId())
            {
                case ITEM_TOOL_BLUE_FEATHER:
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_CommentsOnBlueFeather);
                    break;
            }
        }
        else
        {
            if (VarGet(VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING) == TRUE)
            {
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeForgetMeNotValleyIntroduction);
                VarSet(VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING, FALSE);
            }
            else
            {
                if (GetNpcFriendship(ENTITY_THOMAS) > 250 && HasLocalLinkMilestone(LOCAL_LINK_MILESTONE_THOMAS_KANO_DIALOGUE) == FALSE)
                {
                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_LocalLinkKanoIntroduction);
                    SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_THOMAS_KANO_DIALOGUE);
                }
                else
                {
                    if (VarGet(VAR_COOKING_FESTIVAL_WINS) >= 10 && HasLocalLinkMilestone(LOCAL_LINK_MILESTONE_TEN_COOKING_FESTIVAL_WINS) == FALSE && VarGet(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE) == 0)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_TenCookingFestivalWinsAcknowledgement);
                        SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_TEN_COOKING_FESTIVAL_WINS);
                        VarSet(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE, VarGet(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE) + 1);
                    }
                    else
                    {
                        if (VarGet(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_PENDING) == TRUE && VarGet(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE) < 10)
                        {
                            switch (VarGet(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE))
                            {
                                case 1:
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordSharedStageIntroduction);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage01CookingRecognition);
                                    break;
                                case 2:
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordSharedStageIntroduction);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage02ProfessionalVictory);
                                    break;
                                case 3:
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordSharedStageIntroduction);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage03SecretChampionRumorPart01);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage03SecretChampionRumorPart02SilentPause);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage03SecretChampionRumorPart03);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage03SecretChampionRumorPart04);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage03SecretChampionRumorPart05Laughter);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage03SecretChampionRumorPart06);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage03SecretChampionRumorPart07);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage03SecretChampionRumorPart08);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage03SecretChampionRumorPart09);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage03SecretChampionRumorPart10);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage03SecretChampionRumorPart11);
                                    break;
                                case 4:
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordSharedStageIntroduction);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage04InternationalRecognitionPart01);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage04InternationalRecognitionPart02);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage04InternationalRecognitionPart03);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage04InternationalRecognitionPart04);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage04InternationalRecognitionPart05);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage04InternationalRecognitionPart06);
                                    break;
                                case 5:
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordSharedStageIntroduction);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage05LegendaryIngredientQuestPart01);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage05LegendaryIngredientQuestPart02);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage05LegendaryIngredientQuestPart03);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage05LegendaryIngredientQuestPart04);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage05LegendaryIngredientQuestPart05);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage05LegendaryIngredientQuestPart06);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage05LegendaryIngredientQuestPart07);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage05LegendaryIngredientQuestPart08);
                                    break;
                                case 6:
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordSharedStageIntroduction);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart01);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart02);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart03);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart04);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart05);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart06QuestionsIngredientValue);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart07);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart08);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart09);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart10);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart11);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage06CaveAdventurePart12);
                                    break;
                                case 7:
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordSharedStageIntroduction);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage07UltimateCookingTechniquePart01);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage07UltimateCookingTechniquePart02);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage07UltimateCookingTechniquePart03);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage07UltimateCookingTechniquePart04);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage07UltimateCookingTechniquePart05);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage07UltimateCookingTechniquePart06QuestionsTechniqueValue);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage07UltimateCookingTechniquePart07);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage07UltimateCookingTechniquePart08);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage07UltimateCookingTechniquePart09);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage07UltimateCookingTechniquePart10);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage07UltimateCookingTechniquePart11);
                                    break;
                                case 8:
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordSharedStageIntroduction);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage08AIJoeVictoryPart01);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage08AIJoeVictoryPart02);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage08AIJoeVictoryPart03);
                                    CloseTalkWindow();
                                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SHAKE_HEAD_NO);
                                    WaitFrames(60);
                                    if (IsPlayerHoldingNothing() == TRUE)
                                    {
                                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                                    }
                                    else
                                    {
                                        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
                                    }
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_THOMAS);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage08AIJoeVictoryPart04);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage08AIJoeVictoryPart05);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage08AIJoeVictoryPart06);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage08AIJoeVictoryPart07);
                                    break;
                                case 9:
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordSharedStageIntroduction);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09DarkKingVictoryPart01);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09DarkKingVictoryPart02);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09DarkKingVictoryPart03);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09DarkKingVictoryPart04);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09DarkKingVictoryPart05RoyalTitle);
                                    CloseTalkWindow();
                                    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_ANGRY, FALSE);
                                    WaitFrames(60);
                                    if (IsPlayerHoldingNothing() == TRUE)
                                    {
                                        var_3 = 0;
                                        do
                                        {
                                            OpenTalkWindow();
                                            SetTalkNameplateCharacter(ENTITY_THOMAS);
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                            if (var_3 == 0)
                                            {
                                                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09FirstGiftOffering);
                                            }
                                            else
                                            {
                                                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09RepeatGiftOffering);
                                            }
                                            CloseTalkWindow();
                                            switch (var_3)
                                            {
                                                case 0:
                                                    SetPlayerHeldArticle(ITEM_ARTICLE_JUNK_ORE);
                                                    break;
                                                case 1:
                                                    SetPlayerHeldArticle(ITEM_ARTICLE_NECKLACE);
                                                    break;
                                                case 2:
                                                    SetPlayerHeldArticle(ITEM_ARTICLE_PIRATE_TREASURE);
                                                    break;
                                                case 3:
                                                    SetPlayerHeldArticle(ITEM_ARTICLE_GOLDEN_LUMBER);
                                                    break;
                                                case 4:
                                                    SetPlayerHeldArticle(ITEM_ARTICLE_PERFUME);
                                                    break;
                                                case 5:
                                                    SetPlayerHeldArticle(ITEM_ARTICLE_PINK_DIAMOND);
                                                    break;
                                                case 6:
                                                    SetPlayerHeldArticle(ITEM_ARTICLE_DRESS);
                                                    break;
                                            }
                                            WaitFrames(60);
                                            PlaySoundSequence(AUDIO_START, AUDIO_SFX_THROW_ITEM);
                                            ThrowPlayerHeldItem();
                                            WaitFrames(60);
                                            ShowEntityEmote(ENTITY_THOMAS, ENTITY_EMOTE_THINKING, FALSE);
                                            WaitFrames(60);
                                            OpenTalkWindow();
                                            SetTalkNameplateCharacter(ENTITY_THOMAS);
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09GiftRejectedReaction);
                                            var_3 = var_3 + 1;
                                        }
                                        while (var_3 < 7);
                                    }
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09RoyalTitleRejectionPart01);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09RoyalTitleRejectionPart02);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09RoyalTitleRejectionPart03);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09RoyalTitleRejectionPart04);
                                    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_GameCubeCookingRecordStage09RoyalTitleRejectionPart05);
                                    CloseTalkWindow();
                                    FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_SLOW);
                                    RunStaffCredits();
                                    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_SLOW);
                                    break;
                            }
                            VarSet(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE, VarGet(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE) + 1);
                            SetLocalLinkMilestone(LOCAL_LINK_MILESTONE_TEN_COOKING_FESTIVAL_WINS);
                            VarSet(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_PENDING, FALSE);
                        }
                        else
                        {
                            switch (GetEntityMapId(ENTITY_THOMAS))
                            {
                                case MAP_NORTH_SIDE_TOWN:
                                    if (VarGet(VAR_HOUR) >= 16)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_NorthSideTownAfter16Conversation);
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_HOUR) >= 13 && VarGet(VAR_HOUR) < 16)
                                        {
                                            if (VarGet(VAR_WEATHER_TODAY) == WEATHER_SUNNY)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_NorthSideTown13To16SunnyConversationPart1);
                                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_NorthSideTown13To16SunnyConversationPart2);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_NorthSideTown13To16BadWeatherConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_HOUR) >= 10 && VarGet(VAR_HOUR) < 13)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_NorthSideTown10To13Conversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_NorthSideTownBefore10Conversation);
                                            }
                                        }
                                    }
                                    break;
                                case MAP_ELLEN_HOUSE:
                                case MAP_SUPERMARKET:
                                case MAP_MAYOR_HOUSE:
                                    if (GetNpcFriendship(ENTITY_THOMAS) <= 100)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_THOMAS) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_SharedEllenHouseSupermarketOrMayorHouseFriendshipUpTo100FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_SharedEllenHouseSupermarketOrMayorHouseFriendshipUpTo100RepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_THOMAS) > 100 && GetNpcFriendship(ENTITY_THOMAS) <= 200)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_THOMAS) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_SharedEllenHouseSupermarketOrMayorHouseFriendship101To200FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_SharedEllenHouseSupermarketOrMayorHouseFriendship101To200RepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_THOMAS) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_SharedEllenHouseSupermarketOrMayorHouseFriendshipAbove200FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_SharedEllenHouseSupermarketOrMayorHouseFriendshipAbove200RepeatConversation);
                                            }
                                        }
                                    }
                                    break;
                                case MAP_ROSE_SQUARE:
                                    if (GetNpcFriendship(ENTITY_THOMAS) <= 100)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_THOMAS) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_RoseSquareFriendshipUpTo100FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_RoseSquareFriendshipUpTo100RepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_THOMAS) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_RoseSquareFriendshipAbove100FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_RoseSquareFriendshipAbove100RepeatConversation);
                                        }
                                    }
                                    break;
                                case MAP_INN_1F:
                                    if (GetNpcFriendship(ENTITY_THOMAS) <= 100)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_THOMAS) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_Inn1FFriendshipUpTo100FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_Inn1FFriendshipUpTo100RepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_THOMAS) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                                            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_Inn1FFriendshipAbove100FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Thomas_DialogueAndGiftResponses_Inn1FFriendshipAbove100RepeatConversation);
                                        }
                                    }
                                    break;
                            }
                            MarkNpcSpokenTo(ENTITY_THOMAS);
                        }
                    }
                }
            }
        }
    }
    CloseTalkWindow();
    SetEntityFacing(ENTITY_THOMAS, var_2);
}
