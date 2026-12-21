#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1081_NPCEvent_Ann_DialogueAndGiftResponses.h"

void EventScript_1081_NPCEvent_Ann_DialogueAndGiftResponses(void)
{
    int var_0, var_1, var_2, var_3, unused_4, var_5;
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    var_5 = GetEntityFacing(ENTITY_ANN);
    SetEntityFacing(ENTITY_ANN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_ANN);
    if (HasMetNpc(ENTITY_ANN) == FALSE)
    {
        SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_Introduction);
        MarkNpcSpokenTo(ENTITY_ANN);
    }
    else
    {
        if (IsPlayerHoldingNothing() || (VarGet(VAR_ANN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS))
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
                        case ITEM_FOOD_CHEESE_FONDUE:
                        case ITEM_FOOD_TRUFFLE_RICE:
                        case ITEM_FOOD_CAKE:
                        case ITEM_FOOD_PANCAKES:
                            var_0 = NPC_INTERACTION_SPECIAL_FAVORITE_GIFT;
                            break;
                        case ITEM_FOOD_SPA_BOILED_EGG:
                        case ITEM_FOOD_SALAD:
                        case ITEM_FOOD_CURRY_RICE:
                        case ITEM_FOOD_STEW:
                        case ITEM_FOOD_STIR_FRY:
                        case ITEM_FOOD_FRIED_RICE:
                        case ITEM_FOOD_SAVORY_PANCAKE:
                        case ITEM_FOOD_SANDWICH:
                        case ITEM_FOOD_STRAWBERRY_MILK:
                        case ITEM_FOOD_PUMPKIN_PUDDING:
                        case ITEM_FOOD_BAKED_SWEET_POTATO:
                        case ITEM_FOOD_OMELET:
                        case ITEM_FOOD_OMELET_RICE:
                        case ITEM_FOOD_CHEESE_CAKE:
                        case ITEM_FOOD_APPLE_PIE:
                        case ITEM_FOOD_MUSHROOM_RICE:
                        case ITEM_FOOD_BAMBOO_RICE:
                        case ITEM_FOOD_SUSHI:
                        case ITEM_FOOD_CURRY_BREAD:
                        case ITEM_FOOD_TEMPURA_NOODLES:
                        case ITEM_FOOD_FRIED_NOODLES:
                        case ITEM_FOOD_BUCKWHEAT_NOODLES:
                        case ITEM_FOOD_NOODLES_W_TEMPURA:
                        case ITEM_FOOD_ICE_CREAM:
                        case ITEM_FOOD_PUDDING:
                        case ITEM_FOOD_RICE_CAKE:
                        case ITEM_FOOD_ROASTED_RICE_CAKE:
                            var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                            break;
                        case ITEM_FOOD_STRAWBERRY:
                        case ITEM_FOOD_TOMATO:
                        case ITEM_FOOD_PINEAPPLE:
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
                        case ITEM_FOOD_WILD_GRAPES:
                        case ITEM_FOOD_GRAPE_JUICE:
                        case ITEM_FOOD_RICE_BALL:
                        case ITEM_FOOD_BREAD:
                        case ITEM_FOOD_MUFFIN_MIX_OR_RICE_FLOUR:
                        case ITEM_FOOD_SUGDW_APPLE:
                        case ITEM_FOOD_HMSGB_APPLE:
                        case ITEM_FOOD_AEPFE_APPLE:
                        case ITEM_FOOD_BUCKWHEAT_FLOUR:
                        case ITEM_FOOD_MISO_SOUP:
                        case ITEM_FOOD_FRUIT_JUICE:
                        case ITEM_FOOD_VEGETABLE_JUICE:
                        case ITEM_FOOD_MIXED_JUICE:
                        case ITEM_FOOD_VEGETABLE_LATTE:
                        case ITEM_FOOD_MIXED_LATTE:
                        case ITEM_FOOD_STRAWBERRY_JAM:
                        case ITEM_FOOD_TOMATO_JUICE:
                        case ITEM_FOOD_PICKLED_TURNIP:
                        case ITEM_FOOD_FRENCH_FRIES:
                        case ITEM_FOOD_PICKLES:
                        case ITEM_FOOD_POPCORN:
                        case ITEM_FOOD_CORN_FLAKES:
                        case ITEM_FOOD_PINEAPPLE_JUICE:
                        case ITEM_FOOD_HAPPY_EGGPLANT:
                        case ITEM_FOOD_SWEET_POTATOES:
                        case ITEM_FOOD_GREENS:
                        case ITEM_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET:
                        case ITEM_FOOD_BOILED_EGG:
                        case ITEM_FOOD_APPLE_SOUFFLE:
                        case ITEM_FOOD_JAM_BUN:
                        case ITEM_FOOD_DINNER_ROLL:
                        case ITEM_FOOD_RAISIN_BREAD:
                        case ITEM_FOOD_SASHIMI:
                        case ITEM_FOOD_CHIRASHI_SUSHI:
                        case ITEM_FOOD_PIZZA:
                        case ITEM_FOOD_NOODLES:
                        case ITEM_FOOD_CURRY_NOODLES:
                        case ITEM_FOOD_FRIED_BUCKWHEAT_NOODLES:
                        case ITEM_FOOD_BUCKWHEAT_CHIPS:
                        case ITEM_FOOD_TEMPURA:
                        case ITEM_FOOD_RELAXATION_TEA:
                        case ITEM_FOOD_TOAST:
                        case ITEM_FOOD_FRENCH_TOAST:
                        case ITEM_FOOD_MOUNTAIN_STEW:
                        case ITEM_FOOD_LARGE_FISH:
                        case ITEM_FOOD_TOASTED_RICE_BALL:
                        case ITEM_FOOD_TEMPURA_RICE:
                        case ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL:
                        case ITEM_FOOD_RICE_GRUEL:
                        case ITEM_FOOD_CANDIED_POTATO:
                            var_0 = NPC_INTERACTION_LIKED_GIFT;
                            break;
                        case ITEM_FOOD_TURNIP:
                        case ITEM_FOOD_POTATO:
                        case ITEM_FOOD_CUCUMBER:
                        case ITEM_FOOD_CABBAGE:
                        case ITEM_FOOD_CORN:
                        case ITEM_FOOD_ONION:
                        case ITEM_FOOD_PUMPKIN:
                        case ITEM_FOOD_EGGPLANT:
                        case ITEM_FOOD_CARROT:
                        case ITEM_FOOD_SWEET_POTATO:
                        case ITEM_FOOD_SPINACH:
                        case ITEM_FOOD_GREEN_PEPPER:
                        case ITEM_FOOD_HONEY:
                        case ITEM_FOOD_BAMBOO_SHOOT:
                        case ITEM_FOOD_MUSHROOM:
                        case ITEM_FOOD_TRUFFLE:
                        case ITEM_FOOD_WINE:
                        case ITEM_FOOD_OIL:
                        case ITEM_FOOD_FLOUR:
                        case ITEM_FOOD_CURRY_POWDER:
                        case ITEM_FOOD_RELAX_TEA_LEAVES:
                        case ITEM_FOOD_WILD_GRAPE_JUICE:
                        case ITEM_FOOD_FRUIT_LATTE:
                        case ITEM_FOOD_KETCHUP:
                        case ITEM_FOOD_BAKED_CORN:
                        case ITEM_FOOD_PUMPKIN_STEW:
                        case ITEM_FOOD_HOT_MILK:
                        case ITEM_FOOD_BUTTER:
                        case ITEM_FOOD_APPLE_JAM:
                        case ITEM_FOOD_GRAPE_JAM:
                        case ITEM_FOOD_GRILLED_FISH:
                        case ITEM_FOOD_MOON_DUMPLINGS:
                        case ITEM_FOOD_ELLI_LEAVES:
                        case ITEM_FOOD_SMALL_FISH:
                        case ITEM_FOOD_MEDIUM_FISH:
                        case ITEM_FOOD_FISH_STICKS:
                        case ITEM_FOOD_POTATO_PANCAKES_OR_CROQUETTE:
                            var_0 = NPC_INTERACTION_NEUTRAL_GIFT;
                            break;
                        case ITEM_FOOD_BLUE_GRASS:
                        case ITEM_FOOD_GREEN_GRASS:
                        case ITEM_FOOD_ORANGE_GRASS:
                        case ITEM_FOOD_PURPLE_GRASS:
                        case ITEM_FOOD_INDIGO_GRASS:
                        case ITEM_FOOD_BLACK_GRASS:
                        case ITEM_FOOD_WHITE_GRASS:
                        case ITEM_FOOD_BODIGIZER:
                        case ITEM_FOOD_BODIGIZER_XL:
                        case ITEM_FOOD_TURBOJOLT:
                        case ITEM_FOOD_TURBOJOLT_XL:
                        case ITEM_FOOD_FAILED_DISH:
                        case ITEM_FOOD_FAILED_DRINK:
                        case ITEM_FOOD_FAILED_POT_DISH:
                        case ITEM_FOOD_FAILED_DESSERT:
                        case ITEM_FOOD_FAILED_BREAD:
                        case ITEM_FOOD_FAILED_NOODLES:
                            var_0 = NPC_INTERACTION_DISLIKED_GIFT;
                            break;
                        case ITEM_FOOD_POISONOUS_MUSHROOM:
                        case ITEM_FOOD_RED_GRASS:
                        case ITEM_FOOD_YELLOW_GRASS:
                            var_0 = NPC_INTERACTION_HATED_GIFT;
                            break;
                        case ITEM_FOOD_COOKIES:
                            if (VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN) == FALSE)
                            {
                                var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                            }
                            else
                            {
                                var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                            }
                            break;
                        case ITEM_FOOD_CHOCOLATE:
                        case ITEM_FOOD_CHOCOLATE_CAKE:
                            if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ANN) == FALSE)
                            {
                                var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                            }
                            else
                            {
                                var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                            }
                            break;
                        case ITEM_FOOD_CHOCOLATE_COOKIES:
                            if (VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN) == FALSE)
                            {
                                var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                            }
                            else
                            {
                                if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ANN) == FALSE)
                                {
                                    var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                                }
                                else
                                {
                                    var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                                }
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
                        case ITEM_ARTICLE_EMERALD:
                        case ITEM_ARTICLE_RUBY:
                        case ITEM_ARTICLE_TOPAZ:
                        case ITEM_ARTICLE_AMETHYST:
                        case ITEM_ARTICLE_RECIPE_FRENCH_FRIES:
                        case ITEM_ARTICLE_RECIPE_KETCHUP:
                            var_0 = NPC_INTERACTION_LIKED_GIFT;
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
                        case ITEM_ARTICLE_PERIDOT:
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
                        case ITEM_ARTICLE_FLUORITE:
                        case ITEM_ARTICLE_AGATE:
                        case ITEM_ARTICLE_WEEDS:
                        case ITEM_ARTICLE_STONES:
                        case ITEM_ARTICLE_BRANCHES:
                        case ITEM_ARTICLE_PIRATE_TREASURE:
                        case ITEM_ARTICLE_FOSSIL_OF_FISH:
                        case ITEM_ARTICLE_EMPTY_CAN:
                        case ITEM_ARTICLE_BOOTS:
                        case ITEM_ARTICLE_FISH_BONES:
                        case ITEM_ARTICLE_NEXT_NUMBER:
                        case ITEM_ARTICLE_ALL_ABOUT_BOOKS:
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
                        case ITEM_ARTICLE_ALL_ABOUT_LETTERS:
                        case ITEM_ARTICLE_PICTURE:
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
            if ((var_0 == NPC_INTERACTION_SPECIAL_FAVORITE_GIFT || var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT) && IsCharacterBirthdayToday(ENTITY_ANN))
            {
                SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_BirthdayGiftAcknowledgement);
            }
            else
            {
                if ((var_0 == NPC_INTERACTION_ACCESSORY || var_0 == NPC_INTERACTION_COSMETIC) && IsCharacterBirthdayToday(ENTITY_ANN))
                {
                    if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseBirthdayAccessoryOrCosmeticGiftResponse);
                    }
                    else
                    {
                        SetTalkPortrait(TALK_PORTRAIT_ANN_BLUSHING);
                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_UnmarriedBirthdayAccessoryOrCosmeticGiftResponse);
                    }
                }
                else
                {
                    switch (var_0)
                    {
                        case NPC_INTERACTION_SPECIAL_FAVORITE_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NonPlayerSpouseSpecialFavoriteGiftResponse);
                            break;
                        case NPC_INTERACTION_FAVORITE_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NonPlayerSpouseFavoriteGiftResponse);
                            break;
                        case NPC_INTERACTION_LIKED_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NonPlayerSpouseLikedGiftResponse);
                            break;
                        case NPC_INTERACTION_NEUTRAL_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_AnyMarriageStateNeutralGiftResponse);
                            break;
                        case NPC_INTERACTION_DISLIKED_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NonPlayerSpouseDislikedGiftResponse);
                            break;
                        case NPC_INTERACTION_HATED_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NonPlayerSpouseHatedGiftResponse);
                            break;
                        case NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE:
                            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NonPlayerSpouseFavorableAnimalResponse);
                            break;
                        case NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE:
                            SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NonPlayerSpouseUnfavorableAnimalResponse);
                            break;
                        case NPC_INTERACTION_ACCESSORY:
                            if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseAccessoryGiftResponse);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_UnmarriedAccessoryGiftResponse);
                            }
                            break;
                        case NPC_INTERACTION_COSMETIC:
                            if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseCosmeticGiftResponse);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_UnmarriedCosmeticGiftResponse);
                            }
                            break;
                        case NPC_INTERACTION_PERFUME:
                            if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpousePerfumeGiftResponse);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_UnmarriedPerfumeGiftResponsePart1);
                                SetTalkPortrait(TALK_PORTRAIT_ANN_BLUSHING);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_UnmarriedPerfumeGiftResponsePart2);
                            }
                            break;
                        case NPC_INTERACTION_THANKSGIVING_GIFT:
                            if (VarGet(VAR_SEASON) == SEASON_SPRING)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_SpringThanksgivingGiftResponsePart1);
                                SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_SpringThanksgivingGiftResponsePart2);
                                CloseTalkWindow();
                                VarSet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN, TRUE);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_WinterThanksgivingGiftResponse);
                                CloseTalkWindow();
                                VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ANN, TRUE);
                            }
                            break;
                    }
                }
            }
            if (WasNpcGiftedToday(ENTITY_ANN) == FALSE)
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
                        var_1 = 3;
                        break;
                    case NPC_INTERACTION_COSMETIC:
                        var_1 = 3;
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
                        var_1 = 1;
                        break;
                    case NPC_INTERACTION_COSMETIC:
                        var_1 = 1;
                        break;
                    case NPC_INTERACTION_PERFUME:
                        var_1 = 3;
                        break;
                    case NPC_INTERACTION_THANKSGIVING_GIFT:
                        var_1 = 20;
                        break;
                }
            }
            if (IsCharacterBirthdayToday(ENTITY_ANN))
            {
                var_1 *= 5;
            }
            if (IsPlayerHeldItemWrapped())
            {
                var_1 = var_1 + var_1 / 4;
            }
            AddNpcFriendship(ENTITY_ANN, var_1);
            AddMarriageCandidateLove(ENTITY_ANN, var_2);
            CloseTalkWindow();
            if (var_0 == NPC_INTERACTION_SPECIAL_FAVORITE_GIFT || var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT || var_0 == NPC_INTERACTION_DISLIKED_GIFT || var_0 == NPC_INTERACTION_HATED_GIFT || var_0 == NPC_INTERACTION_ACCESSORY || var_0 == NPC_INTERACTION_COSMETIC || var_0 == NPC_INTERACTION_PERFUME || var_0 == NPC_INTERACTION_THANKSGIVING_GIFT || var_0 == NPC_INTERACTION_THANKSGIVING_GIFT)
            {
                UsePlayerHeldItem();
            }
            MarkNpcGifted(ENTITY_ANN);
        }
        else
        {
            if (IsPlayerHoldingTool())
            {
                switch (GetPlayerHeldToolId())
                {
                    case ITEM_TOOL_BLUE_FEATHER:
                        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseBlueFeatherResponse);
                        break;
                }
            }
            else
            {
                if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_23 && (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)) && GetNpcFriendship(ENTITY_ANN) >= 200 && VarGet(VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED) == FALSE && VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_NONE)
                {
                    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_StarryNightInvitation);
                    var_3 = Show2TalkChoices(gText_NPCEvent_Ann_DialogueAndGiftResponses_StarryNightAcceptChoice, gText_NPCEvent_Ann_DialogueAndGiftResponses_StarryNightDeclineChoice);
                    switch (var_3)
                    {
                        case CHOICE_OPTION_1:
                            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_StarryNightAcceptanceResponse);
                            CloseTalkWindow();
                            VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_ANN_HOUSEHOLD);
                            VarSet(VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED, TRUE);
                            break;
                        case CHOICE_OPTION_2:
                            SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_StarryNightDeclineResponse);
                            CloseTalkWindow();
                            VarSet(VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED, TRUE);
                            break;
                    }
                }
                else
                {
                    switch (GetEntityMapId(ENTITY_ANN))
                    {
                        case MAP_INN_1F:
                            if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                if (VarGet(VAR_SEASON) == SEASON_FALL && VarGet(VAR_DAY) == DAY_05)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
#if defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseSharedInn1FOr2FMothersDeathAnniversaryFirstConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInn1FMothersDeathAnniversaryFirstConversation);
#endif
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
#if defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseSharedInn1FOr2FMothersDeathAnniversaryRepeatConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInn1FMothersDeathAnniversaryRepeatConversation);
#endif
                                    }
                                }
                                else
                                {
                                    if (GetNpcFriendship(ENTITY_ANN) >= 0 && GetNpcFriendship(ENTITY_ANN) < 25)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship0To24FirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship0To24RepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_ANN) >= 25 && GetNpcFriendship(ENTITY_ANN) < 50)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship25To49FirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship25To49RepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (GetNpcFriendship(ENTITY_ANN) >= 50 && GetNpcFriendship(ENTITY_ANN) < 75)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship50To74FirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ANN_AFRAID);
                                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship50To74RepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (GetNpcFriendship(ENTITY_ANN) >= 75 && GetNpcFriendship(ENTITY_ANN) < 100)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship75To199FirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
                                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship75To99RepeatConversation);
                                                    }
                                                }
                                                else
                                                {
                                                    if (GetNpcFriendship(ENTITY_ANN) >= 100 && GetNpcFriendship(ENTITY_ANN) < 150)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship75To199FirstConversation);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_ANN_BLUSHING);
                                                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship100To149RepeatConversation);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (GetNpcFriendship(ENTITY_ANN) >= 150 && GetNpcFriendship(ENTITY_ANN) < 200)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship75To199FirstConversation);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
                                                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship150To199RepeatConversation);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (GetNpcFriendship(ENTITY_ANN) >= 200)
                                                            {
                                                                if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship200OrMoreFirstConversation);
                                                                }
                                                                else
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnFriendship200OrMoreRepeatConversation);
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
                            else
                            {
                                if (VarGet(VAR_SEASON) == SEASON_FALL && VarGet(VAR_DAY) == DAY_05)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
#if defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseSharedInn1FOr2FMothersDeathAnniversaryFirstConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseInn1FMothersDeathAnniversaryFirstConversation);
#endif
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
#if defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseSharedInn1FOr2FMothersDeathAnniversaryRepeatConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseInn1FMothersDeathAnniversaryRepeatConversation);
#endif
                                    }
                                }
                                else
                                {
                                    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                                    {
                                        if (GetNpcFriendship(ENTITY_ANN) >= 0 && GetNpcFriendship(ENTITY_ANN) < 100)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_PlayerMarriedOtherInnLowFriendshipFirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_PlayerMarriedOtherInnLowFriendshipRepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (GetNpcFriendship(ENTITY_ANN) >= 100 && GetNpcFriendship(ENTITY_ANN) < 200)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_PlayerMarriedOtherInnMediumFriendshipFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_PlayerMarriedOtherInnMediumFriendshipRepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (GetNpcFriendship(ENTITY_ANN) >= 200)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_PlayerMarriedOtherInnHighFriendshipFirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_PlayerMarriedOtherInnHighFriendshipRepeatConversation);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_ANN) >= 0 && GetNpcFriendship(ENTITY_ANN) < 100)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
#if defined(REGION_JP)
                                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship0To99Greeting);
#elif defined(REGION_US)
                                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_SharedInnFriendship0To129Greeting);
#endif
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship0To99RepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (GetNpcFriendship(ENTITY_ANN) >= 100 && GetNpcFriendship(ENTITY_ANN) < 130)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
#if defined(REGION_JP)
                                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship100To129Greeting);
#elif defined(REGION_US)
                                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_SharedInnFriendship0To129Greeting);
#endif
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship100To129RepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (GetNpcFriendship(ENTITY_ANN) >= 130 && GetNpcFriendship(ENTITY_ANN) < 160)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship130To159FirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship130To159RepeatConversation);
                                                    }
                                                }
                                                else
                                                {
                                                    if (GetNpcFriendship(ENTITY_ANN) >= 160 && GetNpcFriendship(ENTITY_ANN) < 190)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship160To189FirstConversation);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship160To189RepeatConversation);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (GetNpcFriendship(ENTITY_ANN) >= 190 && GetNpcFriendship(ENTITY_ANN) < 220)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship190To219FirstConversation);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship190To219RepeatConversation);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (GetNpcFriendship(ENTITY_ANN) >= 220 && GetNpcFriendship(ENTITY_ANN) < 250)
                                                            {
                                                                if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                                                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship220To249DistractedGreeting);
                                                                }
                                                                else
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                                                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship220To249RepeatConversation);
                                                                }
                                                            }
                                                            else
                                                            {
                                                                if (GetNpcFriendship(ENTITY_ANN) >= 250)
                                                                {
                                                                    if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_ANN_BLUSHING);
                                                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship250OrMoreFirstConversationSilence);
                                                                    }
                                                                    else
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                                                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_InnFriendship250OrMoreRepeatConversation);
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
                        case MAP_INN_BACK_ROOM:
                            if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnBackRoomFirstConversation);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInnBackRoomRepeatConversation);
                                }
                            }
                            else
                            {
                                if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseInnBackRoomFirstConversation);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseInnBackRoomRepeatConversation);
                                }
                            }
                            break;
                        case MAP_INN_2F:
                            if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                if (VarGet(VAR_SEASON) == SEASON_FALL && VarGet(VAR_DAY) == DAY_05)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
#if defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseSharedInn1FOr2FMothersDeathAnniversaryFirstConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInn2FMothersDeathAnniversaryFirstConversation);
#endif
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
#if defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseSharedInn1FOr2FMothersDeathAnniversaryRepeatConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInn2FMothersDeathAnniversaryRepeatConversation);
#endif
                                    }
                                }
                                else
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInn2FRegularFirstConversation);
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ANN_SURPRISED);
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseInn2FRegularRepeatConversation);
                                    }
                                }
                            }
                            else
                            {
                                if (VarGet(VAR_SEASON) == SEASON_FALL && VarGet(VAR_DAY) == DAY_05)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ANN_ANGRY);
#if defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseSharedInn1FOr2FMothersDeathAnniversaryFirstConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseInn2FMothersDeathAnniversaryFirstConversation);
#endif
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
#if defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseSharedInn1FOr2FMothersDeathAnniversaryRepeatConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseInn2FMothersDeathAnniversaryRepeatConversation);
#endif
                                    }
                                }
                                else
                                {
                                    if (VarGet(VAR_HOUR) >= 10 && VarGet(VAR_HOUR) < 13)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseInn2FLateMorningFirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseInn2FLateMorningRepeatConversation);
                                        }
                                    }
                                    else
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseInn2FOtherTimeFirstConversation);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseInn2FOtherTimeRepeatConversation);
                                        }
                                    }
                                }
                            }
                            break;
                        case MAP_NORTH_SIDE_TOWN:
                            if (VarGet(VAR_HOUR) >= 7 && VarGet(VAR_HOUR) < 10)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NorthSideTownMorningConversation);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NorthSideTownDaytimeConversation);
                            }
                            break;
                        case MAP_MOTHERS_HILL_MIDDLE:
                            if (VarGet(VAR_ANN_CLIFF_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseMothersHillFirstConversation);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_RivalSpouseMothersHillRepeatConversation);
                                }
                            }
                            else
                            {
                                if (WasNpcSpokenToJustNow(ENTITY_ANN) == FALSE)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ANN_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseMothersHillFirstConversation);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_ANN_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Ann_DialogueAndGiftResponses_NotRivalSpouseMothersHillRepeatConversation);
                                }
                            }
                            break;
                    }
                    MarkNpcSpokenTo(ENTITY_ANN);
                }
            }
        }
    }
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ANN, var_5);
}
