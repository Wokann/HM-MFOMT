#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1075_NPCEvent_Gourmet_DialogueAndGiftResponses.h"

void EventScript_1075_NPCEvent_Gourmet_DialogueAndGiftResponses(void)
{
    int var_0, var_1, var_2, unused_3, var_4;
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    var_4 = GetEntityFacing(ENTITY_GOURMET);
    SetEntityFacing(ENTITY_GOURMET, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    if (HasMetNpc(ENTITY_GOURMET) == FALSE)
    {
        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_Introduction);
        MarkNpcSpokenTo(ENTITY_GOURMET);
    }
    else
    {
        if (IsPlayerHoldingNothing())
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
                        case ITEM_FOOD_ELLI_LEAVES:
                            var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                            break;
                        case ITEM_FOOD_SPA_BOILED_EGG:
                        case ITEM_FOOD_WILD_GRAPE_JUICE:
                        case ITEM_FOOD_SALAD:
                        case ITEM_FOOD_CURRY_RICE:
                        case ITEM_FOOD_STEW:
                        case ITEM_FOOD_MISO_SOUP:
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
                        case ITEM_FOOD_PICKLED_TURNIP:
                        case ITEM_FOOD_FRENCH_FRIES:
                        case ITEM_FOOD_PICKLES:
                        case ITEM_FOOD_KETCHUP:
                        case ITEM_FOOD_POPCORN:
                        case ITEM_FOOD_CORN_FLAKES:
                        case ITEM_FOOD_BAKED_CORN:
                        case ITEM_FOOD_PINEAPPLE_JUICE:
                        case ITEM_FOOD_PUMPKIN_PUDDING:
                        case ITEM_FOOD_PUMPKIN_STEW:
                        case ITEM_FOOD_HAPPY_EGGPLANT:
                        case ITEM_FOOD_SWEET_POTATOES:
                        case ITEM_FOOD_BAKED_SWEET_POTATO:
                        case ITEM_FOOD_GREENS:
                        case ITEM_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET:
                        case ITEM_FOOD_OMELET:
                        case ITEM_FOOD_OMELET_RICE:
                        case ITEM_FOOD_BOILED_EGG:
                        case ITEM_FOOD_HOT_MILK:
                        case ITEM_FOOD_BUTTER:
                        case ITEM_FOOD_CHEESE_CAKE:
                        case ITEM_FOOD_CHEESE_FONDUE:
                        case ITEM_FOOD_APPLE_PIE:
                        case ITEM_FOOD_APPLE_JAM:
                        case ITEM_FOOD_BAKED_APPLE:
                        case ITEM_FOOD_MUSHROOM_RICE:
                        case ITEM_FOOD_BAMBOO_RICE:
                        case ITEM_FOOD_TRUFFLE_RICE:
                        case ITEM_FOOD_SUSHI:
                        case ITEM_FOOD_JAM_BUN:
                        case ITEM_FOOD_DINNER_ROLL:
                        case ITEM_FOOD_RAISIN_BREAD:
                        case ITEM_FOOD_GRAPE_JAM:
                        case ITEM_FOOD_CURRY_BREAD:
                        case ITEM_FOOD_SASHIMI:
                        case ITEM_FOOD_GRILLED_FISH:
                        case ITEM_FOOD_CHIRASHI_SUSHI:
                        case ITEM_FOOD_PIZZA:
                        case ITEM_FOOD_NOODLES:
                        case ITEM_FOOD_CURRY_NOODLES:
                        case ITEM_FOOD_TEMPURA_NOODLES:
                        case ITEM_FOOD_FRIED_NOODLES:
                        case ITEM_FOOD_BUCKWHEAT_NOODLES:
                        case ITEM_FOOD_NOODLES_W_TEMPURA:
                        case ITEM_FOOD_FRIED_BUCKWHEAT_NOODLES:
                        case ITEM_FOOD_BUCKWHEAT_CHIPS:
                        case ITEM_FOOD_COOKIES:
                        case ITEM_FOOD_TEMPURA:
                        case ITEM_FOOD_ICE_CREAM:
                        case ITEM_FOOD_CAKE:
                        case ITEM_FOOD_RELAXATION_TEA:
                        case ITEM_FOOD_TOAST:
                        case ITEM_FOOD_FRENCH_TOAST:
                        case ITEM_FOOD_PUDDING:
                        case ITEM_FOOD_MOUNTAIN_STEW:
                        case ITEM_FOOD_MOON_DUMPLINGS:
                        case ITEM_FOOD_ROASTED_RICE_CAKE:
                        case ITEM_FOOD_TOASTED_RICE_BALL:
                        case ITEM_FOOD_TEMPURA_RICE:
                        case ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL:
                        case ITEM_FOOD_RICE_GRUEL:
                        case ITEM_FOOD_PANCAKES:
                        case ITEM_FOOD_FISH_STICKS:
                        case ITEM_FOOD_CANDIED_POTATO:
                        case ITEM_FOOD_POTATO_PANCAKES_OR_CROQUETTE:
                            var_0 = NPC_INTERACTION_LIKED_GIFT;
                            break;
                        case ITEM_FOOD_TURNIP:
                        case ITEM_FOOD_POTATO:
                        case ITEM_FOOD_CUCUMBER:
                        case ITEM_FOOD_STRAWBERRY:
                        case ITEM_FOOD_CABBAGE:
                        case ITEM_FOOD_TOMATO:
                        case ITEM_FOOD_CORN:
                        case ITEM_FOOD_ONION:
                        case ITEM_FOOD_PUMPKIN:
                        case ITEM_FOOD_PINEAPPLE:
                        case ITEM_FOOD_EGGPLANT:
                        case ITEM_FOOD_CARROT:
                        case ITEM_FOOD_SWEET_POTATO:
                        case ITEM_FOOD_SPINACH:
                        case ITEM_FOOD_GREEN_PEPPER:
                        case ITEM_FOOD_REGULAR_QUALITY_EGG:
                        case ITEM_FOOD_GOOD_QUALITY_EGG:
                        case ITEM_FOOD_HIGH_QUALITY_EGG:
                        case ITEM_FOOD_GOLDEN_EGG:
                        case ITEM_FOOD_P_EGG:
                        case ITEM_FOOD_X_EGG:
                        case ITEM_FOOD_MAYONNAISE_S:
                        case ITEM_FOOD_MAYONNAISE_M:
                        case ITEM_FOOD_MAYONNAISE_L:
                        case ITEM_FOOD_MAYONNAISE_G:
                        case ITEM_FOOD_MAYONNAISE_P:
                        case ITEM_FOOD_MAYONNAISE_X:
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
                        case ITEM_FOOD_APPLE:
                        case ITEM_FOOD_HONEY:
                        case ITEM_FOOD_BAMBOO_SHOOT:
                        case ITEM_FOOD_WILD_GRAPES:
                        case ITEM_FOOD_MUSHROOM:
                        case ITEM_FOOD_POISONOUS_MUSHROOM:
                        case ITEM_FOOD_TRUFFLE:
                        case ITEM_FOOD_BLUE_GRASS:
                        case ITEM_FOOD_GREEN_GRASS:
                        case ITEM_FOOD_RED_GRASS:
                        case ITEM_FOOD_YELLOW_GRASS:
                        case ITEM_FOOD_ORANGE_GRASS:
                        case ITEM_FOOD_PURPLE_GRASS:
                        case ITEM_FOOD_INDIGO_GRASS:
                        case ITEM_FOOD_BLACK_GRASS:
                        case ITEM_FOOD_WHITE_GRASS:
                        case ITEM_FOOD_WINE:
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
                        case ITEM_FOOD_BUCKWHEAT_FLOUR:
                        case ITEM_FOOD_RICE_CAKE:
                        case ITEM_FOOD_SMALL_FISH:
                        case ITEM_FOOD_MEDIUM_FISH:
                        case ITEM_FOOD_LARGE_FISH:
                            var_0 = NPC_INTERACTION_NEUTRAL_GIFT;
                            break;
                        case ITEM_FOOD_FAILED_DISH:
                        case ITEM_FOOD_FAILED_DRINK:
                        case ITEM_FOOD_FAILED_POT_DISH:
                        case ITEM_FOOD_FAILED_DESSERT:
                        case ITEM_FOOD_FAILED_BREAD:
                        case ITEM_FOOD_FAILED_NOODLES:
                            var_0 = NPC_INTERACTION_DISLIKED_GIFT;
                            break;
                        case ITEM_FOOD_BODIGIZER:
                        case ITEM_FOOD_BODIGIZER_XL:
                        case ITEM_FOOD_TURBOJOLT:
                        case ITEM_FOOD_TURBOJOLT_XL:
                            var_0 = NPC_INTERACTION_HATED_GIFT;
                            break;
                        case ITEM_FOOD_CHOCOLATE_COOKIES:
                        case ITEM_FOOD_CHOCOLATE_CAKE:
                            if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GOURMET) == FALSE)
                            {
                                var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                            }
                            else
                            {
                                var_0 = NPC_INTERACTION_LIKED_GIFT;
                            }
                            break;
                        case ITEM_FOOD_CHOCOLATE:
                            if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GOURMET) == FALSE)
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
                        case ITEM_ARTICLE_JUNK_ORE:
                        case ITEM_ARTICLE_COPPER:
                        case ITEM_ARTICLE_SILVER:
                        case ITEM_ARTICLE_GOLD:
                        case ITEM_ARTICLE_MYSTRILE:
                        case ITEM_ARTICLE_ORICHALC:
                        case ITEM_ARTICLE_ADAMANTITE:
                        case ITEM_ARTICLE_MOON_STONE:
                        case ITEM_ARTICLE_SAND_ROSE:
                        case ITEM_ARTICLE_PINK_DIAMOND:
                        case ITEM_ARTICLE_ALEXANDRITE:
                        case ITEM_ARTICLE_MYTHIC_STONE:
                        case ITEM_ARTICLE_DIAMOND:
                        case ITEM_ARTICLE_EMERALD:
                        case ITEM_ARTICLE_RUBY:
                        case ITEM_ARTICLE_TOPAZ:
                        case ITEM_ARTICLE_PERIDOT:
                        case ITEM_ARTICLE_FLUORITE:
                        case ITEM_ARTICLE_AGATE:
                        case ITEM_ARTICLE_AMETHYST:
                        case ITEM_ARTICLE_SPRING_SUN:
                        case ITEM_ARTICLE_SUMMER_SUN:
                        case ITEM_ARTICLE_AUTUMN_SUN:
                        case ITEM_ARTICLE_WINTER_SUN:
                        case ITEM_ARTICLE_WEEDS:
                        case ITEM_ARTICLE_STONES:
                        case ITEM_ARTICLE_BRANCHES:
                        case ITEM_ARTICLE_LITHOGRAPH:
                        case ITEM_ARTICLE_MESSAGE_IN_A_BOTTLE:
                        case ITEM_ARTICLE_BALL:
                        case ITEM_ARTICLE_PIRATE_TREASURE:
                        case ITEM_ARTICLE_FOSSIL_OF_FISH:
                        case ITEM_ARTICLE_EMPTY_CAN:
                        case ITEM_ARTICLE_BOOTS:
                        case ITEM_ARTICLE_FISH_BONES:
                        case ITEM_ARTICLE_LUMBER:
                        case ITEM_ARTICLE_GOLDEN_LUMBER:
                        case ITEM_ARTICLE_ANIMAL_FODDER:
                        case ITEM_ARTICLE_CHICKEN_FEED:
                            var_0 = NPC_INTERACTION_ACCESSORY;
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
                    var_0 = NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE;
                    break;
            }
        }
        if (var_0 != NPC_INTERACTION_NO_APPLICABLE_GIFT)
        {
            if ((var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT) && IsCharacterBirthdayToday(ENTITY_GOURMET))
            {
                SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_BirthdayGiftResponse);
            }
            else
            {
                switch (var_0)
                {
                    case NPC_INTERACTION_FAVORITE_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_FavoriteGiftResponse);
#elif defined(REGION_US)
                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_FavoriteOrLikedGiftResponse);
#endif
                        break;
                    case NPC_INTERACTION_LIKED_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_LikedGiftResponse);
#elif defined(REGION_US)
                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_FavoriteOrLikedGiftResponse);
#endif
                        break;
                    case NPC_INTERACTION_NEUTRAL_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_NeutralGiftResponse);
                        break;
                    case NPC_INTERACTION_DISLIKED_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_DislikedGiftResponse);
                        break;
                    case NPC_INTERACTION_HATED_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_HatedGiftResponse);
                        break;
                    case NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE:
                    case NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_NonFoodPresentationResponse);
                        break;
                    case NPC_INTERACTION_ACCESSORY:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_NonFoodPresentationResponse);
                        break;
                    case NPC_INTERACTION_COSMETIC:
                    case NPC_INTERACTION_PERFUME:
                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_NonFoodPresentationResponse);
                        break;
                    case NPC_INTERACTION_THANKSGIVING_GIFT:
                        if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14)
                        {
                            VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GOURMET, TRUE);
                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_WinterThanksgivingGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_ThanksgivingOutOfSeasonFallbackResponse);
                        }
                        break;
                }
            }
            if (WasNpcGiftedToday(ENTITY_GOURMET) == FALSE)
            {
                script_switch_compact (var_0)
                {
                    case NPC_INTERACTION_FAVORITE_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 500;
                        }
                        var_1 = 9;
                        break;
                    case NPC_INTERACTION_LIKED_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 300;
                        }
                        var_1 = 3;
                        break;
                    case NPC_INTERACTION_NEUTRAL_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 100;
                        }
                        var_1 = 1;
                        break;
                    case NPC_INTERACTION_DISLIKED_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = NEG(500);
                        }
                        var_1 = NEG(3);
                        break;
                    case NPC_INTERACTION_HATED_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = NEG(800);
                        }
                        var_1 = NEG(9);
                        break;
                    case NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 100;
                        }
                        var_1 = 1;
                        break;
                    case NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = NEG(800);
                        }
                        var_1 = NEG(9);
                        break;
                    case NPC_INTERACTION_ACCESSORY:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = NEG(800);
                        }
                        var_1 = NEG(9);
                        break;
                    case NPC_INTERACTION_COSMETIC:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = NEG(800);
                        }
                        var_1 = NEG(9);
                        break;
                    case NPC_INTERACTION_PERFUME:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = NEG(800);
                        }
                        var_1 = NEG(9);
                        break;
                    case NPC_INTERACTION_THANKSGIVING_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 1000;
                        }
                        var_1 = 20;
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
                        var_1 = NEG(9);
                        break;
                    case NPC_INTERACTION_ACCESSORY:
                        var_1 = NEG(9);
                        break;
                    case NPC_INTERACTION_COSMETIC:
                        var_1 = NEG(9);
                        break;
                    case NPC_INTERACTION_PERFUME:
                        var_1 = NEG(9);
                        break;
                    case NPC_INTERACTION_THANKSGIVING_GIFT:
                        var_1 = 20;
                        break;
                }
            }
            if (IsCharacterBirthdayToday(ENTITY_GOURMET))
            {
                if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                {
                    var_2 *= 5;
                }
                var_1 *= 5;
            }
            if (IsPlayerHeldItemWrapped())
            {
                if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                {
                    var_2 = var_2 + var_2 / 4;
                }
                var_1 = var_1 + var_1 / 4;
            }
            AddNpcFriendship(ENTITY_GOURMET, var_1);
            AddMarriageCandidateLove(ENTITY_GOURMET, var_2);
            CloseTalkWindow();
            if (var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT || var_0 == NPC_INTERACTION_DISLIKED_GIFT || var_0 == NPC_INTERACTION_HATED_GIFT || var_0 == NPC_INTERACTION_ACCESSORY || var_0 == NPC_INTERACTION_COSMETIC || var_0 == NPC_INTERACTION_PERFUME || var_0 == NPC_INTERACTION_THANKSGIVING_GIFT)
            {
                UsePlayerHeldItem();
            }
            MarkNpcGifted(ENTITY_GOURMET);
        }
        else
        {
            if (IsPlayerHoldingTool())
            {
                switch (GetPlayerHeldToolId())
                {
                    case ITEM_TOOL_BLUE_FEATHER:
                        if (VarGet(VAR_ALL_RECIPES_LEARNED) == TRUE && VarGet(VAR_COOKING_FESTIVAL_WINS) >= 5 && VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_FARMHOUSE_HAS_LARGE_BED) == TRUE && GetMarriageCandidateLove(ENTITY_GOURMET) >= LOVE_HEART_RED_MIN)
                        {
                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_ProposalAcceptedResponse);
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            VarSet(VAR_GOURMET_PROPOSAL_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                            JumpToScript(EventScript_0856_LoveEvent_Gourmet_Proposal);
                        }
                        else
                        {
                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_BlueFeatherIneligibleResponse);
                            if (VarGet(VAR_ALL_RECIPES_LEARNED) == FALSE)
                            {
                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_ProposalRejectedAllRecipesRequirement);
                            }
                            else
                            {
                                if (VarGet(VAR_COOKING_FESTIVAL_WINS) == 0)
                                {
                                    ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_ProposalRejectedNoCookingFestivalWins);
                                }
                                else
                                {
                                    if (VarGet(VAR_COOKING_FESTIVAL_WINS) < 5)
                                    {
                                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_ProposalRejectedFewerThanFiveCookingFestivalWins);
                                    }
                                }
                            }
                        }
                        break;
                }
            }
            else
            {
                switch (GetEntityMapId(ENTITY_GOURMET))
                {
                    case MAP_ROSE_SQUARE:
                        if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_CookingFestivalDepartureFirstConversation);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_CookingFestivalDepartureRepeatConversation);
                            }
                        }
                        else
                        {
                            if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_CookingFestivalDepartureFirstConversation);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_CookingFestivalDepartureRepeatConversation);
                            }
                        }
                        break;
                    case MAP_FARMHOUSE:
                        if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_23)
                        {
                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_StarryNightFestivalInvitation);
                        }
                        else
                        {
                            if (VarGet(VAR_GOURMET_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                            {
                                if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= 0 && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) < PREGNANCY_DAYS_SPOUSE_DIALOGUE_SECOND_STAGE_START)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_PregnancyEarlyStageFirstConversation);
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_PregnancyEarlyStageRepeatConversation);
                                    }
                                }
                                else
                                {
                                    if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_SPOUSE_DIALOGUE_SECOND_STAGE_START && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) < PREGNANCY_DAYS_LATE_STAGE_START)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_PregnancyMiddleStageFirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_PregnancyMiddleStageRepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_LATE_STAGE_START && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) < PREGNANCY_DAYS_BIRTH_IMMINENT_START)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_PregnancyLateStageFirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_PregnancyLateStageRepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_BIRTH_IMMINENT_START)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_PregnancyBirthImminentFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_PregnancyBirthImminentRepeatConversation);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            else
                            {
                                if (VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                                {
                                    if (VarGet(VAR_CHILD_AGE_DAYS) >= 0 && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_PRE_WALKING_STAGE_START)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_MorningGreeting);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_InfantFirstStageRepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_PRE_WALKING_STAGE_START && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_SPOUSE_FIRST_STEPS_DIALOGUE_START)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_InfantSecondStageFirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_InfantSecondStageRepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_SPOUSE_FIRST_STEPS_DIALOGUE_START && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START || VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_NOT_YET)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_YoungChildBeforeWalkingFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_YoungChildBeforeWalkingRepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_SPOUSE_OLDER_CHILD_DIALOGUE_START && VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_CAN_WALK)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_YoungChildWalkingFirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_YoungChildWalkingRepeatConversation);
                                                    }
                                                }
                                                else
                                                {
                                                    if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_SPOUSE_OLDER_CHILD_DIALOGUE_START && VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_CAN_WALK)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_OlderChildFirstConversation);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_OlderChildRepeatConversation);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                else
                                {
                                    if (GetMarriageCandidateLove(ENTITY_GOURMET) < LOVE_HEART_GREEN_MIN)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_BelowGreenHeartAffectionStatusFirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_BelowGreenHeartAffectionStatusRepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (GetMarriageCandidateLove(ENTITY_GOURMET) >= LOVE_HEART_GREEN_MIN && GetMarriageCandidateLove(ENTITY_GOURMET) < LOVE_HEART_YELLOW_MIN)
                                        {
                                            if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_MorningGreeting);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_GreenHeartAffectionStatusFirstConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                                                    ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_GreenHeartAffectionStatusFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                                                    ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_GreenHeartAffectionStatusRepeatConversation);
                                                }
                                            }
                                        }
                                        else
                                        {
                                            if (GetMarriageCandidateLove(ENTITY_GOURMET) >= LOVE_HEART_YELLOW_MIN && GetMarriageCandidateLove(ENTITY_GOURMET) < LOVE_HEART_ORANGE_MIN)
                                            {
                                                if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_MorningGreeting);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_YellowHeartAffectionStatusFirstConversation);
                                                    }
                                                }
                                                else
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_YellowHeartAffectionStatusFirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_YellowHeartAffectionStatusRepeatConversation);
                                                    }
                                                }
                                            }
                                            else
                                            {
                                                if (GetMarriageCandidateLove(ENTITY_GOURMET) >= LOVE_HEART_ORANGE_MIN && GetMarriageCandidateLove(ENTITY_GOURMET) < LOVE_HEART_RED_MIN)
                                                {
                                                    if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_MorningGreeting);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_OrangeHeartAffectionStatusFirstConversation);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_OrangeHeartAffectionStatusFirstConversation);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_OrangeHeartAffectionStatusRepeatConversation);
                                                        }
                                                    }
                                                }
                                                else
                                                {
                                                    if (GetMarriageCandidateLove(ENTITY_GOURMET) >= LOVE_HEART_RED_MIN)
                                                    {
                                                        if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_MorningGreeting);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_RedHeartAffectionStatusFirstConversation);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_GOURMET) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_RedHeartAffectionStatusFirstConversation);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Gourmet_DialogueAndGiftResponses_RedHeartAffectionStatusRepeatConversation);
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        break;
                }
                MarkNpcSpokenTo(ENTITY_GOURMET);
            }
        }
    }
    CloseTalkWindow();
    SetEntityFacing(ENTITY_GOURMET, var_4);
}
