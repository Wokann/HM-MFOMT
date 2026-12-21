#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1088_NPCEvent_Elli_DialogueAndGiftResponses.h"

void EventScript_1088_NPCEvent_Elli_DialogueAndGiftResponses(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    var_4 = GetEntityFacing(ENTITY_ELLI);
    SetEntityFacing(ENTITY_ELLI, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_ELLI);
    if (HasMetNpc(ENTITY_ELLI) == FALSE)
    {
        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_Introduction);
        MarkNpcSpokenTo(ENTITY_ELLI);
    }
    else
    {
        if (IsPlayerHoldingNothing() || (VarGet(VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS) || (VarGet(VAR_KAREN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_MANNA_FLATTERS_JEFF_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS))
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
                        case ITEM_FOOD_HOT_MILK:
                        case ITEM_FOOD_MOON_DUMPLINGS:
                            var_0 = NPC_INTERACTION_SPECIAL_FAVORITE_GIFT;
                            break;
                        case ITEM_FOOD_STRAWBERRY:
                        case ITEM_FOOD_MILK_S:
                        case ITEM_FOOD_MILK_M:
                        case ITEM_FOOD_MILK_L:
                        case ITEM_FOOD_MILK_G:
                        case ITEM_FOOD_MILK_P:
                        case ITEM_FOOD_MILK_X:
                        case ITEM_FOOD_MUFFIN_MIX_OR_RICE_FLOUR:
                        case ITEM_FOOD_STRAWBERRY_MILK:
                        case ITEM_FOOD_ELLI_LEAVES:
                            var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                            break;
                        case ITEM_FOOD_BLUE_GRASS:
                        case ITEM_FOOD_PURPLE_GRASS:
                        case ITEM_FOOD_INDIGO_GRASS:
                        case ITEM_FOOD_BLACK_GRASS:
                        case ITEM_FOOD_WHITE_GRASS:
                        case ITEM_FOOD_GRAPE_JUICE:
                        case ITEM_FOOD_RELAX_TEA_LEAVES:
                        case ITEM_FOOD_SALAD:
                        case ITEM_FOOD_SANDWICH:
                        case ITEM_FOOD_VEGETABLE_JUICE:
                        case ITEM_FOOD_VEGETABLE_LATTE:
                        case ITEM_FOOD_MIXED_LATTE:
                        case ITEM_FOOD_STRAWBERRY_JAM:
                        case ITEM_FOOD_POPCORN:
                        case ITEM_FOOD_PUMPKIN_PUDDING:
                        case ITEM_FOOD_SWEET_POTATOES:
                        case ITEM_FOOD_GREENS:
                        case ITEM_FOOD_CHEESE_CAKE:
                        case ITEM_FOOD_APPLE_PIE:
                        case ITEM_FOOD_APPLE_JAM:
                        case ITEM_FOOD_GRAPE_JAM:
                        case ITEM_FOOD_SASHIMI:
                        case ITEM_FOOD_GRILLED_FISH:
                        case ITEM_FOOD_CHIRASHI_SUSHI:
                        case ITEM_FOOD_ICE_CREAM:
                        case ITEM_FOOD_CAKE:
                        case ITEM_FOOD_RELAXATION_TEA:
                        case ITEM_FOOD_FRENCH_TOAST:
                        case ITEM_FOOD_PUDDING:
                        case ITEM_FOOD_MOUNTAIN_STEW:
                        case ITEM_FOOD_RICE_CAKE:
                        case ITEM_FOOD_ROASTED_RICE_CAKE:
                        case ITEM_FOOD_SMALL_FISH:
                        case ITEM_FOOD_MEDIUM_FISH:
                        case ITEM_FOOD_LARGE_FISH:
                        case ITEM_FOOD_PANCAKES:
                        case ITEM_FOOD_FISH_STICKS:
                        case ITEM_FOOD_CANDIED_POTATO:
                            var_0 = NPC_INTERACTION_LIKED_GIFT;
                            break;
                        case ITEM_FOOD_TURNIP:
                        case ITEM_FOOD_POTATO:
                        case ITEM_FOOD_CUCUMBER:
                        case ITEM_FOOD_CABBAGE:
                        case ITEM_FOOD_TOMATO:
                        case ITEM_FOOD_PUMPKIN:
                        case ITEM_FOOD_PINEAPPLE:
                        case ITEM_FOOD_EGGPLANT:
                        case ITEM_FOOD_CARROT:
                        case ITEM_FOOD_SWEET_POTATO:
                        case ITEM_FOOD_SPINACH:
                        case ITEM_FOOD_REGULAR_QUALITY_EGG:
                        case ITEM_FOOD_GOOD_QUALITY_EGG:
                        case ITEM_FOOD_HIGH_QUALITY_EGG:
                        case ITEM_FOOD_GOLDEN_EGG:
                        case ITEM_FOOD_P_EGG:
                        case ITEM_FOOD_X_EGG:
                        case ITEM_FOOD_SPA_BOILED_EGG:
                        case ITEM_FOOD_MAYONNAISE_S:
                        case ITEM_FOOD_MAYONNAISE_M:
                        case ITEM_FOOD_MAYONNAISE_L:
                        case ITEM_FOOD_MAYONNAISE_G:
                        case ITEM_FOOD_MAYONNAISE_P:
                        case ITEM_FOOD_MAYONNAISE_X:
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
                        case ITEM_FOOD_TRUFFLE:
                        case ITEM_FOOD_GREEN_GRASS:
                        case ITEM_FOOD_RED_GRASS:
                        case ITEM_FOOD_ORANGE_GRASS:
                        case ITEM_FOOD_BODIGIZER:
                        case ITEM_FOOD_BODIGIZER_XL:
                        case ITEM_FOOD_TURBOJOLT:
                        case ITEM_FOOD_TURBOJOLT_XL:
                        case ITEM_FOOD_RICE_BALL:
                        case ITEM_FOOD_BREAD:
                        case ITEM_FOOD_OIL:
                        case ITEM_FOOD_FLOUR:
                        case ITEM_FOOD_CURRY_POWDER:
                        case ITEM_FOOD_SUGDW_APPLE:
                        case ITEM_FOOD_HMSGB_APPLE:
                        case ITEM_FOOD_AEPFE_APPLE:
                        case ITEM_FOOD_BUCKWHEAT_FLOUR:
                        case ITEM_FOOD_CURRY_RICE:
                        case ITEM_FOOD_STEW:
                        case ITEM_FOOD_MISO_SOUP:
                        case ITEM_FOOD_SAVORY_PANCAKE:
                        case ITEM_FOOD_FRUIT_JUICE:
                        case ITEM_FOOD_MIXED_JUICE:
                        case ITEM_FOOD_FRUIT_LATTE:
                        case ITEM_FOOD_PICKLED_TURNIP:
                        case ITEM_FOOD_FRENCH_FRIES:
                        case ITEM_FOOD_PICKLES:
                        case ITEM_FOOD_CORN_FLAKES:
                        case ITEM_FOOD_BAKED_CORN:
                        case ITEM_FOOD_PINEAPPLE_JUICE:
                        case ITEM_FOOD_PUMPKIN_STEW:
                        case ITEM_FOOD_HAPPY_EGGPLANT:
                        case ITEM_FOOD_BAKED_SWEET_POTATO:
                        case ITEM_FOOD_BOILED_EGG:
                        case ITEM_FOOD_BUTTER:
                        case ITEM_FOOD_CHEESE_FONDUE:
                        case ITEM_FOOD_APPLE_SOUFFLE:
                        case ITEM_FOOD_MUSHROOM_RICE:
                        case ITEM_FOOD_BAMBOO_RICE:
                        case ITEM_FOOD_TRUFFLE_RICE:
                        case ITEM_FOOD_SUSHI:
                        case ITEM_FOOD_JAM_BUN:
                        case ITEM_FOOD_DINNER_ROLL:
                        case ITEM_FOOD_RAISIN_BREAD:
                        case ITEM_FOOD_CURRY_BREAD:
                        case ITEM_FOOD_PIZZA:
                        case ITEM_FOOD_NOODLES:
                        case ITEM_FOOD_CURRY_NOODLES:
                        case ITEM_FOOD_TEMPURA_NOODLES:
                        case ITEM_FOOD_FRIED_NOODLES:
                        case ITEM_FOOD_BUCKWHEAT_NOODLES:
                        case ITEM_FOOD_NOODLES_W_TEMPURA:
                        case ITEM_FOOD_FRIED_BUCKWHEAT_NOODLES:
                        case ITEM_FOOD_BUCKWHEAT_CHIPS:
                        case ITEM_FOOD_TEMPURA:
                        case ITEM_FOOD_TOAST:
                        case ITEM_FOOD_TOASTED_RICE_BALL:
                        case ITEM_FOOD_TEMPURA_RICE:
                        case ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL:
                        case ITEM_FOOD_RICE_GRUEL:
                        case ITEM_FOOD_POTATO_PANCAKES_OR_CROQUETTE:
                            var_0 = NPC_INTERACTION_NEUTRAL_GIFT;
                            break;
                        case ITEM_FOOD_CORN:
                        case ITEM_FOOD_ONION:
                        case ITEM_FOOD_GREEN_PEPPER:
                        case ITEM_FOOD_YELLOW_GRASS:
                        case ITEM_FOOD_WINE:
                        case ITEM_FOOD_WILD_GRAPE_JUICE:
                        case ITEM_FOOD_STIR_FRY:
                        case ITEM_FOOD_FRIED_RICE:
                        case ITEM_FOOD_TOMATO_JUICE:
                        case ITEM_FOOD_KETCHUP:
                        case ITEM_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET:
                        case ITEM_FOOD_OMELET:
                        case ITEM_FOOD_OMELET_RICE:
                            var_0 = NPC_INTERACTION_DISLIKED_GIFT;
                            break;
                        case ITEM_FOOD_POISONOUS_MUSHROOM:
                        case ITEM_FOOD_FAILED_DISH:
                        case ITEM_FOOD_FAILED_DRINK:
                        case ITEM_FOOD_FAILED_POT_DISH:
                        case ITEM_FOOD_FAILED_DESSERT:
                        case ITEM_FOOD_FAILED_BREAD:
                        case ITEM_FOOD_FAILED_NOODLES:
                            var_0 = NPC_INTERACTION_HATED_GIFT;
                            break;
                        case ITEM_FOOD_COOKIES:
                            if (VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI) == FALSE)
                            {
                                var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                            }
                            else
                            {
                                var_0 = NPC_INTERACTION_LIKED_GIFT;
                            }
                            break;
                        case ITEM_FOOD_CHOCOLATE:
                        case ITEM_FOOD_CHOCOLATE_CAKE:
                            if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ELLI) == FALSE)
                            {
                                var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                            }
                            else
                            {
                                var_0 = NPC_INTERACTION_LIKED_GIFT;
                            }
                            break;
                        case ITEM_FOOD_CHOCOLATE_COOKIES:
                            if (VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI) == FALSE)
                            {
                                var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                            }
                            else
                            {
                                if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ELLI) == FALSE)
                                {
                                    var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                                }
                                else
                                {
                                    var_0 = NPC_INTERACTION_LIKED_GIFT;
                                }
                            }
                            break;
                    }
                    break;
                case HELD_ITEM_KIND_ARTICLE:
                    switch (GetPlayerHeldArticleId())
                    {
                        case ITEM_ARTICLE_FLOWER_MAGIC_RED:
                            var_0 = NPC_INTERACTION_SPECIAL_FAVORITE_GIFT;
                            break;
                        case ITEM_ARTICLE_FLOWER_PINK_CAT:
                        case ITEM_ARTICLE_FLOWER_MAGIC_BLUE:
                        case ITEM_ARTICLE_FLOWER_TOY:
                        case ITEM_ARTICLE_PINK_DIAMOND:
                        case ITEM_ARTICLE_DIAMOND:
                        case ITEM_ARTICLE_RECIPE_FRENCH_FRIES:
                        case ITEM_ARTICLE_RECIPE_KETCHUP:
                            var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                            break;
                        case ITEM_ARTICLE_EMERALD:
                        case ITEM_ARTICLE_RUBY:
                        case ITEM_ARTICLE_TOPAZ:
                        case ITEM_ARTICLE_AMETHYST:
                            var_0 = NPC_INTERACTION_LIKED_GIFT;
                            break;
                        case ITEM_ARTICLE_FLOWER_MOON_DROP:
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
                        case ITEM_ARTICLE_PERIDOT:
                        case ITEM_ARTICLE_FLUORITE:
                        case ITEM_ARTICLE_AGATE:
                        case ITEM_ARTICLE_SPRING_SUN:
                        case ITEM_ARTICLE_SUMMER_SUN:
                        case ITEM_ARTICLE_AUTUMN_SUN:
                        case ITEM_ARTICLE_WINTER_SUN:
                        case ITEM_ARTICLE_BALL:
                            var_0 = NPC_INTERACTION_NEUTRAL_GIFT;
                            break;
                        case ITEM_ARTICLE_JUNK_ORE:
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
                        case ITEM_ARTICLE_UNUSED_4A:
                        case ITEM_ARTICLE_UNUSED_4B:
                        case ITEM_ARTICLE_UNUSED_4C:
                        case ITEM_ARTICLE_UNUSED_4D:
                        case ITEM_ARTICLE_ALL_ABOUT_BGM:
                        case ITEM_ARTICLE_NEW_RECORD_1:
                        case ITEM_ARTICLE_NEW_RECORD_2:
                        case ITEM_ARTICLE_NEW_RECORD_3:
                        case ITEM_ARTICLE_NEW_RECORD_4:
                        case ITEM_ARTICLE_NEW_RECORD_5:
                        case ITEM_ARTICLE_NEXT_NUMBER:
                        case ITEM_ARTICLE_ALL_ABOUT_LETTERS:
                        case ITEM_ARTICLE_PICTURE:
                        case ITEM_ARTICLE_ALL_ABOUT_BOOKS:
                        case ITEM_ARTICLE_HARVEST_SPRITE_INVITATION:
                        case ITEM_ARTICLE_RPS_MASTER_QUALIFICATION:
                        case ITEM_ARTICLE_DOG_DISK:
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
            if ((var_0 == NPC_INTERACTION_SPECIAL_FAVORITE_GIFT || var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT) && IsCharacterBirthdayToday(ENTITY_ELLI))
            {
                SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_NonPlayerSpouseBirthdayGiftResponse);
            }
            else
            {
                if ((var_0 == NPC_INTERACTION_ACCESSORY || var_0 == NPC_INTERACTION_COSMETIC) && IsCharacterBirthdayToday(ENTITY_ELLI))
                {
                    if (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseAccessoryOrCosmeticBirthdayGiftResponse);
                    }
                    else
                    {
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedAccessoryOrCosmeticBirthdayGiftResponse);
                    }
                }
                else
                {
                    switch (var_0)
                    {
                        case NPC_INTERACTION_SPECIAL_FAVORITE_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_NonPlayerSpouseSpecialFavoriteGiftResponse);
                            break;
                        case NPC_INTERACTION_FAVORITE_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_NonPlayerSpouseFavoriteGiftResponse);
                            break;
                        case NPC_INTERACTION_LIKED_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_NonPlayerSpouseLikedGiftResponse);
                            break;
                        case NPC_INTERACTION_NEUTRAL_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_AnyMarriageStateNeutralGiftResponse);
                            break;
                        case NPC_INTERACTION_DISLIKED_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_NonPlayerSpouseDislikedGiftResponse);
                            break;
                        case NPC_INTERACTION_HATED_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ELLI_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_NonPlayerSpouseHatedGiftResponse);
                            break;
                        case NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE:
                            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_NonPlayerSpouseFavorableAnimalResponse);
                            break;
                        case NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE:
                            SetTalkPortrait(TALK_PORTRAIT_ELLI_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_NonPlayerSpouseUnfavorableAnimalResponse);
                            break;
                        case NPC_INTERACTION_ACCESSORY:
                            if (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseAccessoryGiftResponse);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedAccessoryGiftResponse);
                            }
                            break;
                        case NPC_INTERACTION_COSMETIC:
                            if (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseCosmeticGiftResponse);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedCosmeticGiftResponse);
                            }
                            break;
                        case NPC_INTERACTION_PERFUME:
                            if (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpousePerfumeGiftResponse);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedPerfumeGiftResponse);
                            }
                            break;
                        case NPC_INTERACTION_THANKSGIVING_GIFT:
                            if (VarGet(VAR_SEASON) == SEASON_SPRING)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SpringThanksgivingGiftResponse);
                                CloseTalkWindow();
                                VarSet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI, TRUE);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_WinterThanksgivingGiftResponse);
                                CloseTalkWindow();
                                VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ELLI, TRUE);
                            }
                            break;
                    }
                }
            }
            if (WasNpcGiftedToday(ENTITY_ELLI) == FALSE)
            {
                switch (var_0)
                {
                    case NPC_INTERACTION_SPECIAL_FAVORITE_GIFT:
                        var_1 = 9;
                        break;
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
                        var_1 = 9;
                        break;
                    case NPC_INTERACTION_THANKSGIVING_GIFT:
                        var_1 = 20;
                        break;
                }
            }
            else
            {
                switch (var_0)
                {
                    case NPC_INTERACTION_SPECIAL_FAVORITE_GIFT:
                        var_1 = 3;
                        break;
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
                        var_1 = 3;
                        break;
                    case NPC_INTERACTION_THANKSGIVING_GIFT:
                        var_1 = 20;
                        break;
                }
            }
            if (IsCharacterBirthdayToday(ENTITY_ELLI))
            {
                var_1 *= 5;
            }
            if (IsPlayerHeldItemWrapped())
            {
                var_1 = var_1 + var_1 / 4;
            }
            AddNpcFriendship(ENTITY_ELLI, var_1);
            AddMarriageCandidateLove(ENTITY_ELLI, var_2);
            CloseTalkWindow();
            if (var_0 == NPC_INTERACTION_SPECIAL_FAVORITE_GIFT || var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT || var_0 == NPC_INTERACTION_DISLIKED_GIFT || var_0 == NPC_INTERACTION_HATED_GIFT || var_0 == NPC_INTERACTION_ACCESSORY || var_0 == NPC_INTERACTION_COSMETIC || var_0 == NPC_INTERACTION_PERFUME || var_0 == NPC_INTERACTION_THANKSGIVING_GIFT || var_0 == NPC_INTERACTION_THANKSGIVING_GIFT)
            {
                UsePlayerHeldItem();
            }
            MarkNpcGifted(ENTITY_ELLI);
        }
        else
        {
            if (IsPlayerHoldingTool())
            {
                switch (GetPlayerHeldToolId())
                {
                    case ITEM_TOOL_BLUE_FEATHER:
                        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_CommentsOnBlueFeather);
                        break;
                }
            }
            else
            {
                if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_23 && (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)) && GetNpcFriendship(ENTITY_ELLI) >= 200 && VarGet(VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED) == FALSE && VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_NONE)
                {
                    SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_StarryNightInvitation);
                    var_3 = Show2TalkChoices(gText_NPCEvent_Elli_DialogueAndGiftResponses_StarryNightInvitationChoiceAccept, gText_NPCEvent_Elli_DialogueAndGiftResponses_StarryNightInvitationChoiceDecline);
                    switch (var_3)
                    {
                        case CHOICE_OPTION_1:
                            SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_StarryNightInvitationAccepted);
                            CloseTalkWindow();
                            VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_ELLI_HOUSEHOLD);
                            VarSet(VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED, TRUE);
                            break;
                        case CHOICE_OPTION_2:
                            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_StarryNightInvitationDeclined);
                            CloseTalkWindow();
                            VarSet(VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED, TRUE);
                            break;
                    }
                }
                else
                {
                    switch (GetEntityMapId(ENTITY_ELLI))
                    {
                        case MAP_MINERAL_CLINIC_1F:
                            if (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                if (GetNpcFriendship(ENTITY_ELLI) >= 0 && GetNpcFriendship(ENTITY_ELLI) < 25)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseSharedFriendship0To24Or50To149FirstConversation);
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseFriendship0To24RepeatConversation);
                                    }
                                }
                                else
                                {
                                    if (GetNpcFriendship(ENTITY_ELLI) >= 25 && GetNpcFriendship(ENTITY_ELLI) < 50)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseFriendship25To49FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseFriendship25To49RepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_ELLI) >= 50 && GetNpcFriendship(ENTITY_ELLI) < 75)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseSharedFriendship0To24Or50To149FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseFriendship50To74RepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (GetNpcFriendship(ENTITY_ELLI) >= 75 && GetNpcFriendship(ENTITY_ELLI) < 100)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseSharedFriendship0To24Or50To149FirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseFriendship75To99RepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (GetNpcFriendship(ENTITY_ELLI) >= 100 && GetNpcFriendship(ENTITY_ELLI) < 150)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseSharedFriendship0To24Or50To149FirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_ANGRY);
                                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseFriendship100To149RepeatConversation);
                                                    }
                                                }
                                                else
                                                {
                                                    if (GetNpcFriendship(ENTITY_ELLI) >= 150 && GetNpcFriendship(ENTITY_ELLI) < 200)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseFriendship150To199FirstConversation);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseFriendship150To199RepeatConversation);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (GetNpcFriendship(ENTITY_ELLI) >= 200)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseFriendshipAtLeast200FirstConversation);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_RivalSpouseFriendshipAtLeast200RepeatConversation);
                                                            }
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
                                if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                {
                                    if (GetNpcFriendship(ENTITY_ELLI) >= 0 && GetNpcFriendship(ENTITY_ELLI) < 100)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedDoctorFriendship0To99FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedDoctorFriendship0To99RepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_ELLI) >= 100 && GetNpcFriendship(ENTITY_ELLI) < 200)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedDoctorFriendship100To199FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedDoctorFriendship100To199RepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedDoctorFriendshipAtLeast200FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedDoctorFriendshipAtLeast200RepeatConversation);
                                            }
                                        }
                                    }
                                }
                                else
                                {
                                    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                                    {
                                        if (GetNpcFriendship(ENTITY_ELLI) >= 0 && GetNpcFriendship(ENTITY_ELLI) < 100)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedOtherFriendship0To99FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedOtherFriendship0To99RepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (GetNpcFriendship(ENTITY_ELLI) >= 100 && GetNpcFriendship(ENTITY_ELLI) < 200)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedOtherFriendship100To199FirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedOtherFriendship100To199RepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (GetNpcFriendship(ENTITY_ELLI) >= 200)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedOtherFriendshipAtLeast200FirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_PlayerMarriedOtherFriendshipAtLeast200RepeatConversation);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_ELLI) >= 0 && GetNpcFriendship(ENTITY_ELLI) < 100)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendship0To99FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendship0To99RepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (GetNpcFriendship(ENTITY_ELLI) >= 100 && GetNpcFriendship(ENTITY_ELLI) < 130)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicSharedFriendship100To159FirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendship100To129RepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (GetNpcFriendship(ENTITY_ELLI) >= 130 && GetNpcFriendship(ENTITY_ELLI) < 160)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicSharedFriendship100To159FirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendship130To159RepeatConversation);
                                                    }
                                                }
                                                else
                                                {
                                                    if (GetNpcFriendship(ENTITY_ELLI) >= 160 && GetNpcFriendship(ENTITY_ELLI) < 190)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendship160To189FirstConversation);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendship160To189RepeatConversation);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (GetNpcFriendship(ENTITY_ELLI) >= 190 && GetNpcFriendship(ENTITY_ELLI) < 220)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendship190To219FirstConversation);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendship190To219RepeatConversation);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (GetNpcFriendship(ENTITY_ELLI) >= 220 && GetNpcFriendship(ENTITY_ELLI) < 250)
                                                            {
                                                                if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                                                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendship220To249FirstConversation);
                                                                }
                                                                else
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                                                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendship220To249RepeatConversation);
                                                                }
                                                            }
                                                            else
                                                            {
                                                                if (GetNpcFriendship(ENTITY_ELLI) >= 250)
                                                                {
                                                                    if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                                                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendshipAtLeast250FirstConversation);
                                                                    }
                                                                    else
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                                                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_UnmarriedClinicFriendshipAtLeast250RepeatConversation);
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
                            }
                            break;
                        case MAP_NORTH_SIDE_TOWN:
                        case MAP_MINERAL_CLINIC_2F:
                            if (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 9)
                                {
                                    if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_WEDNESDAY)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FRivalSpouseWednesday6To9FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FRivalSpouseWednesday6To9RepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FRivalSpouseOtherDay6To9FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FRivalSpouseOtherDay6To9RepeatConversationPart1);
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FRivalSpouseOtherDay6To9RepeatConversationPart2);
                                        }
                                    }
                                }
                                else
                                {
                                    if (VarGet(VAR_HOUR) >= 9 && VarGet(VAR_HOUR) < 19)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FSharedRivalSpouse9To19OrNonRival13To16Conversation);
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_WEDNESDAY)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FRivalSpouseWednesdayOutside6To19FirstConversationPart1);
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_AFRAID);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FRivalSpouseWednesdayOutside6To19FirstConversationPart2);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FRivalSpouseWednesdayOutside6To19RepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FRivalSpouseOtherDayOutside6To19FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FRivalSpouseOtherDayOutside6To19RepeatConversation);
                                            }
                                        }
                                    }
                                }
                            }
                            else
                            {
                                if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 13 || VarGet(VAR_HOUR) >= 16 && VarGet(VAR_HOUR) <= 19)
                                {
                                    if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_WEDNESDAY)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FNonRivalWednesday6To13Or16To19FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FNonRivalWednesday6To13Or16To19RepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FNonRivalOtherDay6To13Or16To19FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FNonRivalOtherDay6To13Or16To19RepeatConversation);
                                        }
                                    }
                                }
                                else
                                {
                                    if (VarGet(VAR_HOUR) >= 13 && VarGet(VAR_HOUR) < 16)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FSharedRivalSpouse9To19OrNonRival13To16Conversation);
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_DAY_OF_WEEK) == DAY_OF_WEEK_WEDNESDAY)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FNonRivalWednesdayOutside6To19FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FNonRivalWednesdayOutside6To19RepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FNonRivalOtherDayOutside6To19FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SharedNorthSideTownOrClinic2FNonRivalOtherDayOutside6To19RepeatConversation);
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                        case MAP_ELLEN_HOUSE:
                            if (VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_EllenHouseRivalSpouseFirstConversation);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_BLUSHING);
                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_EllenHouseRivalSpouseRepeatConversation);
                                }
                            }
                            else
                            {
                                if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_EllenHouseNonRivalFirstConversation);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_EllenHouseNonRivalRepeatConversation);
                                }
                            }
                            break;
                        case MAP_SUPERMARKET:
                            if (WasNpcSpokenToJustNow(ENTITY_ELLI) == FALSE)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SupermarketFirstConversation);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Elli_DialogueAndGiftResponses_SupermarketRepeatConversation);
                            }
                            break;
                    }
                    MarkNpcSpokenTo(ENTITY_ELLI);
                }
            }
        }
    }
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ELLI, var_4);
}
