#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1086_NPCEvent_Won_DialogueAndGiftResponses.h"

void EventScript_1086_NPCEvent_Won_DialogueAndGiftResponses(void)
{
    int var_0, var_1, var_2, unused_3, var_4;
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
    var_4 = GetEntityFacing(ENTITY_WON);
    SetEntityFacing(ENTITY_WON, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_WON);
    if (HasMetNpc(ENTITY_WON) == FALSE)
    {
        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_Introduction);
        MarkNpcSpokenTo(ENTITY_WON);
    }
    else
    {
        if (IsPlayerHoldingNothing() || VarGet(VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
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
                        case ITEM_FOOD_GOLDEN_EGG:
                            var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                            break;
                        case ITEM_FOOD_APPLE:
                        case ITEM_FOOD_SUGDW_APPLE:
                        case ITEM_FOOD_HMSGB_APPLE:
                        case ITEM_FOOD_AEPFE_APPLE:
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
                        case ITEM_FOOD_P_EGG:
                        case ITEM_FOOD_X_EGG:
                        case ITEM_FOOD_SPA_BOILED_EGG:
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
                        case ITEM_FOOD_HONEY:
                        case ITEM_FOOD_BAMBOO_SHOOT:
                        case ITEM_FOOD_WILD_GRAPES:
                        case ITEM_FOOD_MUSHROOM:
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
                        case ITEM_FOOD_BODIGIZER:
                        case ITEM_FOOD_BODIGIZER_XL:
                        case ITEM_FOOD_TURBOJOLT:
                        case ITEM_FOOD_TURBOJOLT_XL:
                        case ITEM_FOOD_WINE:
                        case ITEM_FOOD_GRAPE_JUICE:
                        case ITEM_FOOD_RICE_BALL:
                        case ITEM_FOOD_BREAD:
                        case ITEM_FOOD_OIL:
                        case ITEM_FOOD_FLOUR:
                        case ITEM_FOOD_CURRY_POWDER:
                        case ITEM_FOOD_MUFFIN_MIX_OR_RICE_FLOUR:
                        case ITEM_FOOD_RELAX_TEA_LEAVES:
                        case ITEM_FOOD_BUCKWHEAT_FLOUR:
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
                        case ITEM_FOOD_RICE_CAKE:
                        case ITEM_FOOD_ROASTED_RICE_CAKE:
                        case ITEM_FOOD_ELLI_LEAVES:
                        case ITEM_FOOD_SMALL_FISH:
                        case ITEM_FOOD_MEDIUM_FISH:
                        case ITEM_FOOD_LARGE_FISH:
                        case ITEM_FOOD_TOASTED_RICE_BALL:
                        case ITEM_FOOD_TEMPURA_RICE:
                        case ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL:
                        case ITEM_FOOD_RICE_GRUEL:
                        case ITEM_FOOD_PANCAKES:
                        case ITEM_FOOD_FISH_STICKS:
                        case ITEM_FOOD_CANDIED_POTATO:
                        case ITEM_FOOD_POTATO_PANCAKES_OR_CROQUETTE:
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
                        case ITEM_FOOD_POISONOUS_MUSHROOM:
                            var_0 = NPC_INTERACTION_HATED_GIFT;
                            break;
                        case ITEM_FOOD_CHOCOLATE:
                        case ITEM_FOOD_CHOCOLATE_COOKIES:
                        case ITEM_FOOD_CHOCOLATE_CAKE:
                            if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_WON) == FALSE)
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
                        case ITEM_ARTICLE_PIRATE_TREASURE:
                        case ITEM_ARTICLE_FOSSIL_OF_FISH:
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
                        case ITEM_ARTICLE_FLUORITE:
                        case ITEM_ARTICLE_AGATE:
                        case ITEM_ARTICLE_AMETHYST:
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
                            var_0 = NPC_INTERACTION_DISLIKED_GIFT;
                            break;
                        case ITEM_ARTICLE_WEEDS:
                        case ITEM_ARTICLE_STONES:
                        case ITEM_ARTICLE_BRANCHES:
                        case ITEM_ARTICLE_LITHOGRAPH:
                        case ITEM_ARTICLE_MESSAGE_IN_A_BOTTLE:
                        case ITEM_ARTICLE_EMPTY_CAN:
                        case ITEM_ARTICLE_BOOTS:
                        case ITEM_ARTICLE_FISH_BONES:
                        case ITEM_ARTICLE_LUMBER:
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
                    var_0 = NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE;
                    break;
                case HELD_ITEM_KIND_CHICKEN:
                    var_0 = NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE;
                    break;
            }
        }
        if (var_0 != NPC_INTERACTION_NO_APPLICABLE_GIFT)
        {
            if ((var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT) && IsCharacterBirthdayToday(ENTITY_WON))
            {
                SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                {
                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseBirthdayGiftAcknowledgement);
                }
                else
                {
                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseBirthdayGiftAcknowledgement);
                }
            }
            else
            {
                switch (var_0)
                {
                    case NPC_INTERACTION_FAVORITE_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFavoriteGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseFavoriteGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_LIKED_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseLikedGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseLikedGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_NEUTRAL_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseNeutralGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseNeutralGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_DISLIKED_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseDislikedGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseDislikedGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_HATED_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseHatedGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseHatedGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE:
                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFavorableAnimalResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseFavorableAnimalResponse);
                        }
                        break;
                    case NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE:
                        SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseUnfavorableAnimalResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseUnfavorableAnimalResponse);
                        }
                        break;
                    case NPC_INTERACTION_ACCESSORY:
                        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseAccessoryGiftResponsePart1);
                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseAccessoryGiftResponsePart2);
                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseAccessoryGiftResponsePart3);
                        }
                        else
                        {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseAccessoryGiftResponse);
#elif defined(REGION_US)
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseAccessoryOrCosmeticGiftResponse);
#endif
                        }
                        break;
                    case NPC_INTERACTION_COSMETIC:
                        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseCosmeticGiftResponse);
                        }
                        else
                        {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseCosmeticGiftResponse);
#elif defined(REGION_US)
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpouseAccessoryOrCosmeticGiftResponse);
#endif
                        }
                        break;
                    case NPC_INTERACTION_PERFUME:
                        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpousePerfumeGiftResponsePart1);
                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpousePerfumeGiftResponsePart2);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_NonPlayerSpousePerfumeGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_THANKSGIVING_GIFT:
                        if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14)
                        {
                            if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_WinterThanksgivingPlayerSpouseGiftResponse);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                if (VarGet(VAR_THANKSGIVING_WON_GIFT_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                {
                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_WinterThanksgivingWithoutPriorSpringGiftResponse);
                                }
                                else
                                {
                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_WinterThanksgivingAfterPriorSpringGiftResponse);
                                    CloseTalkWindow();
                                    VarSet(VAR_THANKSGIVING_WON_GIFT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
                                }
                                CloseTalkWindow();
                            }
                            VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_WON, TRUE);
                        }
                        else
                        {
                        }
                        break;
                }
            }
            if (WasNpcGiftedToday(ENTITY_WON) == FALSE)
            {
                script_switch_compact (var_0)
                {
                    case NPC_INTERACTION_FAVORITE_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 500;
                        }
                        var_1 = 9;
                        break;
                    case NPC_INTERACTION_LIKED_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 300;
                        }
                        var_1 = 3;
                        break;
                    case NPC_INTERACTION_NEUTRAL_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 100;
                        }
                        var_1 = 1;
                        break;
                    case NPC_INTERACTION_DISLIKED_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = NEG(500);
                        }
                        var_1 = NEG(3);
                        break;
                    case NPC_INTERACTION_HATED_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = NEG(800);
                        }
                        var_1 = NEG(9);
                        break;
                    case NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 100;
                        }
                        var_1 = 1;
                        break;
                    case NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = NEG(500);
                        }
                        var_1 = NEG(3);
                        break;
                    case NPC_INTERACTION_ACCESSORY:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 500;
                        }
                        var_1 = 9;
                        break;
                    case NPC_INTERACTION_COSMETIC:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 500;
                        }
                        var_1 = 9;
                        break;
                    case NPC_INTERACTION_PERFUME:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                        {
                            var_2 = 300;
                        }
                        var_1 = 3;
                        break;
                    case NPC_INTERACTION_THANKSGIVING_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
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
                        var_1 = NEG(3);
                        break;
                    case NPC_INTERACTION_ACCESSORY:
                        var_1 = 3;
                        break;
                    case NPC_INTERACTION_COSMETIC:
                        var_1 = 3;
                        break;
                    case NPC_INTERACTION_PERFUME:
                        var_1 = 1;
                        break;
                    case NPC_INTERACTION_THANKSGIVING_GIFT:
                        var_1 = 20;
                        break;
                }
            }
            if (IsCharacterBirthdayToday(ENTITY_WON))
            {
                if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                {
                    var_2 *= 5;
                }
                var_1 *= 5;
            }
            if (IsPlayerHeldItemWrapped())
            {
                if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                {
                    var_2 = var_2 + var_2 / 4;
                }
                var_1 = var_1 + var_1 / 4;
            }
            AddNpcFriendship(ENTITY_WON, var_1);
            AddMarriageCandidateLove(ENTITY_WON, var_2);
            CloseTalkWindow();
            if (var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT || var_0 == NPC_INTERACTION_DISLIKED_GIFT || var_0 == NPC_INTERACTION_HATED_GIFT || var_0 == NPC_INTERACTION_ACCESSORY || var_0 == NPC_INTERACTION_COSMETIC || var_0 == NPC_INTERACTION_PERFUME || var_0 == NPC_INTERACTION_THANKSGIVING_GIFT)
            {
                UsePlayerHeldItem();
            }
            MarkNpcGifted(ENTITY_WON);
        }
        else
        {
            if (IsPlayerHoldingTool())
            {
                switch (GetPlayerHeldToolId())
                {
                    case ITEM_TOOL_BLUE_FEATHER:
                        if (VarGet(VAR_FARMHOUSE_HAS_VASE) == TRUE && VarGet(VAR_WON_PURPLE_HEART_APPLE_MIXUP_EVENT_COMPLETED) == TRUE && VarGet(VAR_WON_APPLE_SHUFFLE_GAME_INTRODUCED) == TRUE && VarGet(VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED) == TRUE && VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_FARMHOUSE_HAS_LARGE_BED) == TRUE && GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_RED_MIN)
                        {
                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_BlueFeatherProposalAccepted);
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            VarSet(VAR_WON_PROPOSAL_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                            JumpToScript(EventScript_0858_LoveEvent_Won_Proposal);
                        }
                        else
                        {
                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_BlueFeatherProposalRequirementsNotMetResponse);
                        }
                        break;
                }
            }
            else
            {
                switch (GetEntityMapId(ENTITY_WON))
                {
                    case MAP_FARMHOUSE:
                        if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_23)
                        {
                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseStarryNightEveReminder);
                        }
                        else
                        {
                            if (VarGet(VAR_WON_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                            {
                                if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= 0 && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) < PREGNANCY_DAYS_SPOUSE_DIALOGUE_SECOND_STAGE_START)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpousePregnancyStage1FirstConversation);
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpousePregnancyStage1RepeatConversation);
                                    }
                                }
                                else
                                {
                                    if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_SPOUSE_DIALOGUE_SECOND_STAGE_START && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) < PREGNANCY_DAYS_LATE_STAGE_START)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpousePregnancyStage2FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpousePregnancyStage2RepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_LATE_STAGE_START && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) < PREGNANCY_DAYS_BIRTH_IMMINENT_START)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpousePregnancyStage3FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpousePregnancyStage3RepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_BIRTH_IMMINENT_START)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpousePregnancyStage4BirthImminentFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpousePregnancyStage4BirthImminentRepeatConversation);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            else
                            {
                                if (VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                                {
                                    if (VarGet(VAR_CHILD_AGE_DAYS) >= 0 && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_PRE_WALKING_STAGE_START)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseChildNewbornFirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseChildNewbornRepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_PRE_WALKING_STAGE_START && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_SPOUSE_FIRST_STEPS_DIALOGUE_START)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseChildGrowingFirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseChildGrowingRepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_SPOUSE_FIRST_STEPS_DIALOGUE_START && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START || VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_NOT_YET)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseChildBeforeFirstStepsFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseChildBeforeFirstStepsRepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_SPOUSE_OLDER_CHILD_DIALOGUE_START && VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_CAN_WALK)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseChildWalkingEarlyFirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseChildWalkingEarlyRepeatConversation);
                                                    }
                                                }
                                                else
                                                {
                                                    if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_SPOUSE_OLDER_CHILD_DIALOGUE_START && VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_CAN_WALK)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseChildWalkingLaterFirstConversation);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseChildWalkingLaterRepeatConversation);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                else
                                {
                                    if (GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_GREEN_MIN)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseBelowGreenHeartFirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseBelowGreenHeartRepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_GREEN_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_YELLOW_MIN)
                                        {
                                            if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseGreenHeartMorningFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseGreenHeartMorningRepeatConversation);
#elif defined(REGION_US)
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSharedFarmhouseGreenHeartMorningRepeatOrSouthSideTownAboveGreenBelowYellowHeartFirstConversation);
#endif
                                                }
                                            }
                                            else
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseGreenHeartAfternoonFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseGreenHeartAfternoonRepeatConversation);
                                                }
                                            }
                                        }
                                        else
                                        {
                                            if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_YELLOW_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_ORANGE_MIN)
                                            {
                                                if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseYellowHeartMorningFirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseYellowHeartMorningRepeatConversation);
                                                    }
                                                }
                                                else
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseYellowHeartAfternoonFirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseYellowHeartAfternoonRepeatConversation);
                                                    }
                                                }
                                            }
                                            else
                                            {
                                                if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_ORANGE_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_RED_MIN)
                                                {
                                                    if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseOrangeHeartMorningFirstConversation);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseOrangeHeartMorningRepeatConversation);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseOrangeHeartAfternoonFirstConversation);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseOrangeHeartAfternoonRepeatConversation);
                                                        }
                                                    }
                                                }
                                                else
                                                {
                                                    if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_RED_MIN)
                                                    {
                                                        if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseRedHeartMorningFirstConversation);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseRedHeartMorningRepeatConversation);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseRedHeartAfternoonFirstConversation);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseFarmhouseRedHeartAfternoonRepeatConversation);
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
                    case MAP_ZACK_HOUSE:
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            if (GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_PURPLE_MIN)
                            {
                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseBlackHeartFirstConversation);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseBlackHeartRepeatConversation);
                                }
                            }
                            else
                            {
                                if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_PURPLE_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_BLUE_MIN)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHousePurpleHeartFirstConversation);
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHousePurpleHeartRepeatConversation);
                                    }
                                }
                                else
                                {
                                    if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_BLUE_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_GREEN_MIN)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseBlueHeartFirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseBlueHeartRepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_GREEN_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_YELLOW_MIN)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseGreenHeartFirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseGreenHeartRepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_YELLOW_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_ORANGE_MIN)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseYellowHeartFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseYellowHeartRepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_ORANGE_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_RED_MIN)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseOrangeHeartFirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseOrangeHeartRepeatConversation);
                                                    }
                                                }
                                                else
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseRedHeartFirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseZackHouseRedHeartRepeatConversation);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        else
                        {
                            if (GetNpcFriendship(ENTITY_WON) <= 100)
                            {
                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_ZackHouseFriendshipUpTo100FirstConversation);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_ZackHouseFriendshipUpTo100RepeatConversation);
                                }
                            }
                            else
                            {
                                if (GetNpcFriendship(ENTITY_WON) > 100 && GetNpcFriendship(ENTITY_WON) <= 200)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                    if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                    {
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_ZackHouseFriendship101To200FirstConversation);
                                    }
                                    else
                                    {
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_ZackHouseFriendship101To200RepeatConversation);
                                    }
                                }
                                else
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_ZackHouseFriendshipAbove200FirstConversation);
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_ZackHouseFriendshipAbove200RepeatConversation);
                                    }
                                }
                            }
                        }
                        break;
                    case MAP_MINERAL_BEACH:
                        if (VarGet(VAR_WON_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                        {
                            if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachPregnancyFirstConversation);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachPregnancyRepeatConversation);
                            }
                        }
                        else
                        {
                            if (VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                            {
                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachAfterChildbirthFirstConversation);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachAfterChildbirthRepeatConversation);
                                }
                            }
                            else
                            {
                                if (GetMarriageCandidateLove(ENTITY_WON) <= LOVE_HEART_GREEN_MIN)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSharedMineralBeachOrSouthSideTownAtOrBelowGreenHeartFirstConversation);
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachAtOrBelowGreenHeartRepeatConversation);
                                    }
                                }
                                else
                                {
                                    if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_GREEN_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_YELLOW_MIN)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachAboveGreenBelowYellowHeartFirstConversation);
#elif defined(REGION_US)
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachAboveGreenBelowYellowHeartSharedFirstOrRepeatConversation);
#endif
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachAboveGreenBelowYellowHeartRepeatConversation);
#elif defined(REGION_US)
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachAboveGreenBelowYellowHeartSharedFirstOrRepeatConversation);
#endif
                                        }
                                    }
                                    else
                                    {
                                        if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_YELLOW_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_ORANGE_MIN)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachYellowHeartFirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachYellowHeartRepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_ORANGE_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_RED_MIN)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachOrangeHeartFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachOrangeHeartRepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachRedHeartFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseMineralBeachRedHeartRepeatConversation);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    case MAP_SOUTH_SIDE_TOWN:
                        if (VarGet(VAR_WON_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                        {
                            if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownPregnancyFirstConversation);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownPregnancyRepeatConversation);
                            }
                        }
                        else
                        {
                            if (VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                            {
                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownAfterChildbirthFirstConversation);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownAfterChildbirthRepeatConversation);
                                }
                            }
                            else
                            {
                                if (GetMarriageCandidateLove(ENTITY_WON) <= LOVE_HEART_GREEN_MIN)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSharedMineralBeachOrSouthSideTownAtOrBelowGreenHeartFirstConversation);
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                        ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownAtOrBelowGreenHeartRepeatConversation);
                                    }
                                }
                                else
                                {
                                    if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_GREEN_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_YELLOW_MIN)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownAboveGreenBelowYellowHeartFirstConversation);
#elif defined(REGION_US)
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSharedFarmhouseGreenHeartMorningRepeatOrSouthSideTownAboveGreenBelowYellowHeartFirstConversation);
#endif
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                            ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownAboveGreenBelowYellowHeartRepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_YELLOW_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_ORANGE_MIN)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownYellowHeartFirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownYellowHeartRepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_ORANGE_MIN && GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_RED_MIN)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownOrangeHeartFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownOrangeHeartRepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_WON) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownRedHeartFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Won_DialogueAndGiftResponses_PlayerSpouseSouthSideTownRedHeartRepeatConversation);
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        break;
                }
                MarkNpcSpokenTo(ENTITY_WON);
            }
        }
    }
    CloseTalkWindow();
    SetEntityFacing(ENTITY_WON, var_4);
}
