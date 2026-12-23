#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1096_NPCEvent_Gray_DialogueAndGiftResponses.h"

void EventScript_1096_NPCEvent_Gray_DialogueAndGiftResponses(void)
{
    int var_0, var_1, var_2, var_3, var_4;
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    var_4 = GetEntityFacing(ENTITY_GRAY);
    SetEntityFacing(ENTITY_GRAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_14)
    {
        switch (GetEntityMapId(ENTITY_GRAY))
        {
            case MAP_FARM:
                JumpToScript(EventScript_1157_FestivalEvent_WinterThanksgiving_GiftVisit_Gray);
                break;
        }
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GRAY);
    if (HasMetNpc(ENTITY_GRAY) == FALSE)
    {
        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
        {
            ShowTalkHeartIndicator(ENTITY_GRAY);
        }
        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_Introduction);
        MarkNpcSpokenTo(ENTITY_GRAY);
    }
    else
    {
        if (IsPlayerHoldingNothing() || VarGet(VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_MARY_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || (VarGet(VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_ANNA_COOKING_LESSON_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS) || VarGet(VAR_BASIL_LETTER_ADVICE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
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
                        case ITEM_FOOD_BAKED_CORN:
                            var_0 = NPC_INTERACTION_SPECIAL_FAVORITE_GIFT;
                            break;
                        case ITEM_FOOD_BODIGIZER_XL:
                        case ITEM_FOOD_TURBOJOLT_XL:
                        case ITEM_FOOD_CURRY_RICE:
                        case ITEM_FOOD_FRIED_RICE:
                        case ITEM_FOOD_SAVORY_PANCAKE:
                        case ITEM_FOOD_FRENCH_FRIES:
                        case ITEM_FOOD_SWEET_POTATOES:
                        case ITEM_FOOD_BAKED_SWEET_POTATO:
                        case ITEM_FOOD_OMELET_RICE:
                        case ITEM_FOOD_CHEESE_CAKE:
                        case ITEM_FOOD_APPLE_PIE:
                        case ITEM_FOOD_CURRY_BREAD:
                        case ITEM_FOOD_FRIED_NOODLES:
                        case ITEM_FOOD_ICE_CREAM:
                        case ITEM_FOOD_CAKE:
                        case ITEM_FOOD_PUDDING:
                        case ITEM_FOOD_PANCAKES:
                        case ITEM_FOOD_CANDIED_POTATO:
                            var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                            break;
                        case ITEM_FOOD_POTATO:
                        case ITEM_FOOD_TOMATO:
                        case ITEM_FOOD_CORN:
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
                        case ITEM_FOOD_CHEESE_S:
                        case ITEM_FOOD_CHEESE_M:
                        case ITEM_FOOD_CHEESE_L:
                        case ITEM_FOOD_CHEESE_G:
                        case ITEM_FOOD_CHEESE_P:
                        case ITEM_FOOD_CHEESE_X:
                        case ITEM_FOOD_WINE:
                        case ITEM_FOOD_BREAD:
                        case ITEM_FOOD_WILD_GRAPE_JUICE:
                        case ITEM_FOOD_STEW:
                        case ITEM_FOOD_KETCHUP:
                        case ITEM_FOOD_POPCORN:
                        case ITEM_FOOD_CORN_FLAKES:
                        case ITEM_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET:
                        case ITEM_FOOD_CHEESE_FONDUE:
                        case ITEM_FOOD_DINNER_ROLL:
                        case ITEM_FOOD_PIZZA:
                        case ITEM_FOOD_CURRY_NOODLES:
                        case ITEM_FOOD_FRIED_BUCKWHEAT_NOODLES:
                        case ITEM_FOOD_TOAST:
                        case ITEM_FOOD_MOON_DUMPLINGS:
                        case ITEM_FOOD_RICE_CAKE:
                        case ITEM_FOOD_ROASTED_RICE_CAKE:
                        case ITEM_FOOD_LARGE_FISH:
                        case ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL:
                        case ITEM_FOOD_POTATO_PANCAKES_OR_CROQUETTE:
                            var_0 = NPC_INTERACTION_LIKED_GIFT;
                            break;
                        case ITEM_FOOD_CUCUMBER:
                        case ITEM_FOOD_STRAWBERRY:
                        case ITEM_FOOD_CABBAGE:
                        case ITEM_FOOD_ONION:
                        case ITEM_FOOD_PUMPKIN:
                        case ITEM_FOOD_PINEAPPLE:
                        case ITEM_FOOD_EGGPLANT:
                        case ITEM_FOOD_SWEET_POTATO:
                        case ITEM_FOOD_SPINACH:
                        case ITEM_FOOD_MILK_S:
                        case ITEM_FOOD_MILK_M:
                        case ITEM_FOOD_MILK_L:
                        case ITEM_FOOD_MILK_G:
                        case ITEM_FOOD_MILK_P:
                        case ITEM_FOOD_MILK_X:
                        case ITEM_FOOD_APPLE:
                        case ITEM_FOOD_HONEY:
                        case ITEM_FOOD_WILD_GRAPES:
                        case ITEM_FOOD_MUSHROOM:
                        case ITEM_FOOD_TRUFFLE:
                        case ITEM_FOOD_BLUE_GRASS:
                        case ITEM_FOOD_GREEN_GRASS:
                        case ITEM_FOOD_ORANGE_GRASS:
                        case ITEM_FOOD_PURPLE_GRASS:
                        case ITEM_FOOD_INDIGO_GRASS:
                        case ITEM_FOOD_BLACK_GRASS:
                        case ITEM_FOOD_WHITE_GRASS:
                        case ITEM_FOOD_BODIGIZER:
                        case ITEM_FOOD_TURBOJOLT:
                        case ITEM_FOOD_GRAPE_JUICE:
                        case ITEM_FOOD_RICE_BALL:
                        case ITEM_FOOD_OIL:
                        case ITEM_FOOD_FLOUR:
                        case ITEM_FOOD_CURRY_POWDER:
                        case ITEM_FOOD_RELAX_TEA_LEAVES:
                        case ITEM_FOOD_SUGDW_APPLE:
                        case ITEM_FOOD_HMSGB_APPLE:
                        case ITEM_FOOD_AEPFE_APPLE:
                        case ITEM_FOOD_SALAD:
                        case ITEM_FOOD_MISO_SOUP:
                        case ITEM_FOOD_STIR_FRY:
                        case ITEM_FOOD_SANDWICH:
                        case ITEM_FOOD_FRUIT_JUICE:
                        case ITEM_FOOD_VEGETABLE_JUICE:
                        case ITEM_FOOD_MIXED_JUICE:
                        case ITEM_FOOD_FRUIT_LATTE:
                        case ITEM_FOOD_VEGETABLE_LATTE:
                        case ITEM_FOOD_MIXED_LATTE:
                        case ITEM_FOOD_STRAWBERRY_MILK:
                        case ITEM_FOOD_STRAWBERRY_JAM:
                        case ITEM_FOOD_PINEAPPLE_JUICE:
                        case ITEM_FOOD_PUMPKIN_PUDDING:
                        case ITEM_FOOD_PUMPKIN_STEW:
                        case ITEM_FOOD_OMELET:
                        case ITEM_FOOD_BOILED_EGG:
                        case ITEM_FOOD_HOT_MILK:
                        case ITEM_FOOD_BUTTER:
                        case ITEM_FOOD_APPLE_JAM:
                        case ITEM_FOOD_BAKED_APPLE:
                        case ITEM_FOOD_MUSHROOM_RICE:
                        case ITEM_FOOD_TRUFFLE_RICE:
                        case ITEM_FOOD_SUSHI:
                        case ITEM_FOOD_JAM_BUN:
                        case ITEM_FOOD_RAISIN_BREAD:
                        case ITEM_FOOD_GRAPE_JAM:
                        case ITEM_FOOD_SASHIMI:
                        case ITEM_FOOD_GRILLED_FISH:
                        case ITEM_FOOD_CHIRASHI_SUSHI:
                        case ITEM_FOOD_NOODLES:
                        case ITEM_FOOD_TEMPURA_NOODLES:
                        case ITEM_FOOD_BUCKWHEAT_NOODLES:
                        case ITEM_FOOD_NOODLES_W_TEMPURA:
                        case ITEM_FOOD_TEMPURA:
                        case ITEM_FOOD_RELAXATION_TEA:
                        case ITEM_FOOD_FRENCH_TOAST:
                        case ITEM_FOOD_ELLI_LEAVES:
                        case ITEM_FOOD_SMALL_FISH:
                        case ITEM_FOOD_MEDIUM_FISH:
                        case ITEM_FOOD_TOASTED_RICE_BALL:
                        case ITEM_FOOD_TEMPURA_RICE:
                        case ITEM_FOOD_RICE_GRUEL:
                        case ITEM_FOOD_FISH_STICKS:
                            var_0 = NPC_INTERACTION_NEUTRAL_GIFT;
                            break;
                        case ITEM_FOOD_TURNIP:
                        case ITEM_FOOD_CARROT:
                        case ITEM_FOOD_GREEN_PEPPER:
                        case ITEM_FOOD_SPA_BOILED_EGG:
                        case ITEM_FOOD_BAMBOO_SHOOT:
                        case ITEM_FOOD_YELLOW_GRASS:
                        case ITEM_FOOD_MUFFIN_MIX_OR_RICE_FLOUR:
                        case ITEM_FOOD_BUCKWHEAT_FLOUR:
                        case ITEM_FOOD_TOMATO_JUICE:
                        case ITEM_FOOD_BAMBOO_RICE:
                        case ITEM_FOOD_BUCKWHEAT_CHIPS:
                        case ITEM_FOOD_MOUNTAIN_STEW:
                            var_0 = NPC_INTERACTION_DISLIKED_GIFT;
                            break;
                        case ITEM_FOOD_POISONOUS_MUSHROOM:
                        case ITEM_FOOD_RED_GRASS:
                        case ITEM_FOOD_PICKLED_TURNIP:
                        case ITEM_FOOD_PICKLES:
                        case ITEM_FOOD_HAPPY_EGGPLANT:
                        case ITEM_FOOD_GREENS:
                        case ITEM_FOOD_FAILED_DISH:
                        case ITEM_FOOD_FAILED_DRINK:
                        case ITEM_FOOD_FAILED_POT_DISH:
                        case ITEM_FOOD_FAILED_DESSERT:
                        case ITEM_FOOD_FAILED_BREAD:
                        case ITEM_FOOD_FAILED_NOODLES:
                            var_0 = NPC_INTERACTION_HATED_GIFT;
                            break;
                        case ITEM_FOOD_COOKIES:
                            if (VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_GRAY) == FALSE)
                            {
                                var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                            }
                            else
                            {
                                var_0 = NPC_INTERACTION_NEUTRAL_GIFT;
                            }
                            break;
                        case ITEM_FOOD_CHOCOLATE:
                        case ITEM_FOOD_CHOCOLATE_CAKE:
                            if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GRAY) == FALSE)
                            {
                                var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                            }
                            else
                            {
                                var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                            }
                            break;
                        case ITEM_FOOD_CHOCOLATE_COOKIES:
                            if (VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_GRAY) == FALSE)
                            {
                                var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                            }
                            else
                            {
                                if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GRAY) == FALSE)
                                {
                                    var_0 = NPC_INTERACTION_THANKSGIVING_GIFT;
                                }
                                else
                                {
                                    var_0 = NPC_INTERACTION_NEUTRAL_GIFT;
                                }
                            }
                            break;
                    }
                    break;
                case HELD_ITEM_KIND_ARTICLE:
                    switch (GetPlayerHeldArticleId())
                    {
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
                        case ITEM_ARTICLE_DIAMOND:
                        case ITEM_ARTICLE_EMERALD:
                        case ITEM_ARTICLE_RUBY:
                        case ITEM_ARTICLE_TOPAZ:
                        case ITEM_ARTICLE_PERIDOT:
                        case ITEM_ARTICLE_FLUORITE:
                        case ITEM_ARTICLE_AGATE:
                        case ITEM_ARTICLE_AMETHYST:
                            var_0 = NPC_INTERACTION_FAVORITE_GIFT;
                            break;
                        case ITEM_ARTICLE_BRANCHES:
                        case ITEM_ARTICLE_BALL:
                        case ITEM_ARTICLE_LUMBER:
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
                        case ITEM_ARTICLE_SPRING_SUN:
                        case ITEM_ARTICLE_SUMMER_SUN:
                        case ITEM_ARTICLE_AUTUMN_SUN:
                        case ITEM_ARTICLE_WINTER_SUN:
                        case ITEM_ARTICLE_LITHOGRAPH:
                            var_0 = NPC_INTERACTION_NEUTRAL_GIFT;
                            break;
                        case ITEM_ARTICLE_JUNK_ORE:
                        case ITEM_ARTICLE_MYTHIC_STONE:
                            var_0 = NPC_INTERACTION_DISLIKED_GIFT;
                            break;
                        case ITEM_ARTICLE_WEEDS:
                        case ITEM_ARTICLE_STONES:
                        case ITEM_ARTICLE_MESSAGE_IN_A_BOTTLE:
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
                    var_0 = NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE;
                    break;
                case HELD_ITEM_KIND_CHICKEN:
                    var_0 = NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE;
                    break;
            }
        }
        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
        {
            ShowTalkHeartIndicator(ENTITY_GRAY);
        }
        if (var_0 != NPC_INTERACTION_NO_APPLICABLE_GIFT)
        {
            if ((var_0 == NPC_INTERACTION_SPECIAL_FAVORITE_GIFT || var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT) && IsCharacterBirthdayToday(ENTITY_GRAY))
            {
                SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
                if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                {
                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_PlayerSpouseBirthdayGiftResponse);
                }
                else
                {
                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpouseBirthdayGiftResponse);
                }
            }
            else
            {
                switch (var_0)
                {
                    case NPC_INTERACTION_SPECIAL_FAVORITE_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_AnyMarriageStateSpecialFavoriteGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_AnyMarriageStateSpecialFavoriteGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_FAVORITE_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_PlayerSpouseFavoriteGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpouseFavoriteGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_LIKED_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_LikedOrNeutralGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpouseLikedGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_NEUTRAL_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_PlayerSpouseNeutralGiftResponse);
#elif defined(REGION_US)
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_LikedOrNeutralGiftResponse);
#endif
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpouseNeutralGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_DISLIKED_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_PlayerSpouseDislikedGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpouseDislikedGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_HATED_GIFT:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_ANGRY);
                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_PlayerSpouseHatedGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpouseHatedGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_PlayerSpouseFavorableAnimalResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpouseFavorableAnimalResponse);
                        }
                        break;
                    case NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_PlayerSpouseUnfavorableAnimalResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpouseUnfavorableAnimalResponse);
                        }
                        break;
                    case NPC_INTERACTION_ACCESSORY:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_PlayerSpouseAccessoryGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpouseAccessoryGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_COSMETIC:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_PlayerSpouseCosmeticGiftResponse);
                        }
                        else
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpouseCosmeticGiftResponse);
                        }
                        break;
                    case NPC_INTERACTION_PERFUME:
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                        {
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_PlayerSpousePerfumeGiftResponse);
                        }
                        else
                        {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpouseCosmeticGiftResponse);
#elif defined(REGION_US)
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_NonPlayerSpousePerfumeGiftResponse);
#endif
                        }
                        break;
                    case NPC_INTERACTION_THANKSGIVING_GIFT:
                        if (VarGet(VAR_SEASON) == SEASON_SPRING && VarGet(VAR_DAY) == DAY_14)
                        {
                            SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                            if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SpringThanksgivingPlayerSpouseGiftResponse);
                            }
                            else
                            {
                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SpringThanksgivingNonPlayerSpouseGiftResponse);
                            }
                            CloseTalkWindow();
                            VarSet(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_GRAY, TRUE);
                        }
                        else
                        {
                            if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_WinterThanksgivingRivalSpouseGiftResponse);
                            }
                            else
                            {
                                if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_WinterThanksgivingPlayerSpouseGiftResponse);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                    if (VarGet(VAR_THANKSGIVING_GRAY_GIFT_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                    {
                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_WinterThanksgivingWithoutPriorSpringGiftResponse);
                                    }
                                    else
                                    {
                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_WinterThanksgivingAfterPriorSpringGiftResponse);
                                        CloseTalkWindow();
                                        VarSet(VAR_THANKSGIVING_GRAY_GIFT_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
                                    }
                                }
                            }
                            CloseTalkWindow();
                            VarSet(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GRAY, TRUE);
                        }
                        break;
                }
            }
            if (WasNpcGiftedToday(ENTITY_GRAY) == FALSE)
            {
                switch (var_0)
                {
                    case NPC_INTERACTION_SPECIAL_FAVORITE_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            var_2 = 800;
                        }
                        var_1 = 9;
                        break;
                    case NPC_INTERACTION_FAVORITE_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            var_2 = 500;
                        }
                        var_1 = 9;
                        break;
                    case NPC_INTERACTION_LIKED_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            var_2 = 300;
                        }
                        var_1 = 3;
                        break;
                    case NPC_INTERACTION_NEUTRAL_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            var_2 = 100;
                        }
                        var_1 = 1;
                        break;
                    case NPC_INTERACTION_DISLIKED_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            var_2 = NEG(500);
                        }
                        var_1 = NEG(3);
                        break;
                    case NPC_INTERACTION_HATED_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            var_2 = NEG(800);
                        }
                        var_1 = NEG(9);
                        break;
                    case NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            var_2 = 100;
                        }
                        var_1 = 1;
                        break;
                    case NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            var_2 = NEG(500);
                        }
                        var_1 = NEG(3);
                        break;
                    case NPC_INTERACTION_ACCESSORY:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            var_2 = 500;
                        }
                        var_1 = 9;
                        break;
                    case NPC_INTERACTION_COSMETIC:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            var_2 = 500;
                        }
                        var_1 = 9;
                        break;
                    case NPC_INTERACTION_PERFUME:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                        {
                            var_2 = 300;
                        }
                        var_1 = 3;
                        break;
                    case NPC_INTERACTION_THANKSGIVING_GIFT:
                        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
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
                    case NPC_INTERACTION_SPECIAL_FAVORITE_GIFT:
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
            if (IsCharacterBirthdayToday(ENTITY_GRAY))
            {
                if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                {
                    var_2 *= 5;
                }
                var_1 *= 5;
            }
            if (IsPlayerHeldItemWrapped())
            {
                if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                {
                    var_2 = var_2 + var_2 / 4;
                }
                var_1 = var_1 + var_1 / 4;
            }
            AddNpcFriendship(ENTITY_GRAY, var_1);
            AddMarriageCandidateLove(ENTITY_GRAY, var_2);
            CloseTalkWindow();
            if (var_0 == NPC_INTERACTION_SPECIAL_FAVORITE_GIFT || var_0 == NPC_INTERACTION_FAVORITE_GIFT || var_0 == NPC_INTERACTION_LIKED_GIFT || var_0 == NPC_INTERACTION_NEUTRAL_GIFT || var_0 == NPC_INTERACTION_DISLIKED_GIFT || var_0 == NPC_INTERACTION_HATED_GIFT || var_0 == NPC_INTERACTION_ACCESSORY || var_0 == NPC_INTERACTION_COSMETIC || var_0 == NPC_INTERACTION_PERFUME || var_0 == NPC_INTERACTION_THANKSGIVING_GIFT)
            {
                UsePlayerHeldItem();
            }
            MarkNpcGifted(ENTITY_GRAY);
        }
        else
        {
            if (IsPlayerHoldingTool())
            {
                switch (GetPlayerHeldToolId())
                {
                    case ITEM_TOOL_BLUE_FEATHER:
                        if (VarGet(VAR_GRAY_YELLOW_HEART_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_RICK_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAI_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_CLIFF_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_DOCTOR_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_WON_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_FARMHOUSE_HAS_LARGE_BED) == TRUE && GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_RED_MIN)
                        {
                            SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlueFeatherProposalAcceptedReaction);
                            CloseTalkWindow();
                            FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                            VarSet(VAR_GRAY_PROPOSAL_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
                            JumpToScript(EventScript_0057_LoveEvent_Gray_ProposalAccepted);
                        }
                        else
                        {
                            if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlueFeatherRefusalAfterMaryMarriage);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlueFeatherOrdinaryRefusal);
                            }
                        }
                        break;
                }
            }
            else
            {
                if (VarGet(VAR_YEAR) == 1 && VarGet(VAR_SEASON) == SEASON_FALL && VarGet(VAR_DAY) == DAY_14 && VarGet(VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GRAPE_HARVEST_JOB_TOLD_GRAY) == FALSE && VarGet(VAR_GRAPE_HARVEST_JOB_TOLD_CLIFF) == FALSE)
                {
                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_GrapeHarvestJobAdvicePrompt);
                    var_3 = Show2TalkChoices(gText_NPCEvent_Gray_DialogueAndGiftResponses_GrapeHarvestJobAdviceTellChoice, gText_NPCEvent_Gray_DialogueAndGiftResponses_GrapeHarvestJobAdviceDoNotTellChoice);
                    switch (var_3)
                    {
                        case CHOICE_OPTION_1:
                            SetTalkPortrait(TALK_PORTRAIT_GRAY_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_GrapeHarvestJobAdviceAcceptedResponse);
                            CloseTalkWindow();
                            VarSet(VAR_GRAPE_HARVEST_JOB_TOLD_GRAY, TRUE);
                            break;
                        case CHOICE_OPTION_2:
                            break;
                    }
                }
                else
                {
                    if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_23 && (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)) && GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_GREEN_MIN && VarGet(VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED) == FALSE && VarGet(VAR_STARRY_NIGHT_HOST) == STARRY_NIGHT_HOST_NONE)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_StarryNightInvitationPrompt);
                        var_3 = Show2TalkChoices(gText_NPCEvent_Gray_DialogueAndGiftResponses_StarryNightInvitationIncludeSaibaraChoice, gText_NPCEvent_Gray_DialogueAndGiftResponses_StarryNightInvitationRejectChoice);
                        switch (var_3)
                        {
                            case CHOICE_OPTION_1:
                                SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                ShowTalkHeartIndicator(ENTITY_GRAY);
                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_StarryNightInvitationAcceptedReactionToSaibara);
                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_StarryNightInvitationAcceptedMeetingTime);
                                CloseTalkWindow();
                                VarSet(VAR_STARRY_NIGHT_HOST, STARRY_NIGHT_HOST_GRAY);
                                VarSet(VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED, TRUE);
                                break;
                            case CHOICE_OPTION_2:
                                SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                ShowTalkHeartIndicator(ENTITY_GRAY);
                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_StarryNightInvitationRejectedResponse);
                                CloseTalkWindow();
                                VarSet(VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED, TRUE);
                                break;
                        }
                    }
                    else
                    {
                        switch (GetEntityMapId(ENTITY_GRAY))
                        {
                            case MAP_FARMHOUSE:
                                if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_23)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseStarryNightFestivalReminder);
                                }
                                else
                                {
                                    if (VarGet(VAR_GRAY_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                    {
                                        if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= 0 && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) < PREGNANCY_DAYS_SPOUSE_DIALOGUE_SECOND_STAGE_START)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePregnancyEarlyFirstConversation);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePregnancyEarlyRepeatConversation);
                                            }
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_SPOUSE_DIALOGUE_SECOND_STAGE_START && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) < PREGNANCY_DAYS_LATE_STAGE_START)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePregnancyMiddleFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePregnancyMiddleRepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_LATE_STAGE_START && VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) < PREGNANCY_DAYS_BIRTH_IMMINENT_START)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePregnancyLateFirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePregnancyLateRepeatConversation);
                                                    }
                                                }
                                                else
                                                {
                                                    if (VarGet(VAR_DAYS_SINCE_PREGNANCY_EVENT) >= PREGNANCY_DAYS_BIRTH_IMMINENT_START)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePregnancyBirthImminentFirstConversation);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePregnancyBirthImminentRepeatConversation);
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                                        {
                                            if (VarGet(VAR_CHILD_AGE_DAYS) >= 0 && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_PRE_WALKING_STAGE_START)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseInfantStageFirstConversation);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseInfantStageRepeatConversation);
                                                }
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_PRE_WALKING_STAGE_START && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_SPOUSE_FIRST_STEPS_DIALOGUE_START)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePreCrawlingChildStageFirstConversation);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePreCrawlingChildStageRepeatConversation);
                                                    }
                                                }
                                                else
                                                {
                                                    if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_SPOUSE_FIRST_STEPS_DIALOGUE_START && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START || VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_NOT_YET)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePreWalkingChildStageFirstConversation);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhousePreWalkingChildStageRepeatConversation);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START && VarGet(VAR_CHILD_AGE_DAYS) < CHILD_AGE_DAYS_SPOUSE_OLDER_CHILD_DIALOGUE_START && VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_CAN_WALK)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseEarlyWalkingChildStageFirstConversation);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseEarlyWalkingChildStageRepeatConversation);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_SPOUSE_OLDER_CHILD_DIALOGUE_START && VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_CAN_WALK)
                                                            {
                                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseOlderChildStageFirstConversation);
                                                                }
                                                                else
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseOlderChildStageRepeatConversationPlansJewelryGift);
                                                                }
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                        else
                                        {
                                            if (GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_GREEN_MIN)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseLoveBelowGreenFirstConversationSilentPause);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_ANGRY);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseLoveBelowGreenRepeatConversationQuestionsPlayersCare);
                                                }
                                            }
                                            else
                                            {
                                                if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_GREEN_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_YELLOW_MIN)
                                                {
                                                    if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseMorningGreenHeartFirstConversationDoesNotUnderstandPlayer);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseMorningGreenHeartRepeatConversationAcknowledgesFarmWork);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseAfternoonGreenHeartFirstConversationFearsPlayerNoLongerLikesHim);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseAfternoonGreenHeartRepeatConversationLamentsLittleTimeTogether);
                                                        }
                                                    }
                                                }
                                                else
                                                {
                                                    if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_YELLOW_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_ORANGE_MIN)
                                                    {
                                                        if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseMorningYellowHeartFirstConversationGreeting);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseMorningYellowHeartRepeatConversationDiscussesEarlyRising);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseAfternoonYellowHeartFirstConversationAsksIfWorkIsFinished);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseAfternoonYellowHeartRepeatConversationAsksAboutFarm);
                                                            }
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_ORANGE_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_RED_MIN)
                                                        {
                                                            if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                            {
                                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseMorningOrangeHeartFirstConversationWishesPlayerGoodDay);
                                                                }
                                                                else
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseMorningOrangeHeartRepeatConversationDiscussesTraining);
                                                                }
                                                            }
                                                            else
                                                            {
                                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseAfternoonOrangeHeartFirstConversationAsksIfWorkIsFinished);
                                                                }
                                                                else
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseAfternoonOrangeHeartRepeatConversationWarnsPlayerToBeCareful);
                                                                }
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_RED_MIN)
                                                            {
                                                                if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                                {
                                                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseMorningRedHeartFirstConversationGreeting);
                                                                    }
                                                                    else
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseMorningRedHeartRepeatConversationValuesLifeTogether);
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseAfternoonRedHeartFirstConversationChecksPlayersWork);
                                                                    }
                                                                    else
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_FarmhouseAfternoonRedHeartRepeatConversationPromisesSupport);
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
                            case MAP_ROSE_SQUARE:
                            case MAP_SOUTH_SIDE_TOWN:
                            case MAP_INN_2F:
                                if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownSpouseFirstConversationAsksAboutErrands);
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownSpouseRepeatConversationRemindsPlayerToReturnHome);
                                    }
                                }
                                else
                                {
                                    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                                    {
                                        if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                            {
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownBeforeMaryGrayRivalEvent01FirstConversationDislikesCountryLife);
                                            }
                                            else
                                            {
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownBeforeMaryGrayRivalEvent01RepeatConversationMissesCityLife);
                                            }
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_1_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_MARY_GRAY_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMaryGrayRivalEvent01CompletedFirstConversationAsksAboutLibraryGirl);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMaryGrayRivalEvent01CompletedRepeatConversationVisitsLibrary);
                                                }
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_2_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_MARY_GRAY_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMaryGrayRivalEvent02CompletedFirstConversationDiscoversBooks);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMaryGrayRivalEvent02CompletedRepeatConversationDiscussesMarysNovels);
                                                    }
                                                }
                                                else
                                                {
                                                    if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_3_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_MARY_GRAY_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMaryGrayRivalEvent03CompletedFirstConversationGreetsWorkingPlayer);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMaryGrayRivalEvent03CompletedRepeatConversationGettingAlongWithMary);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMaryGrayRivalEvent04CompletedBeforeMarriageFirstConversationWantsMarysApproval);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMaryGrayRivalEvent04CompletedBeforeMarriageRepeatConversationEnjoysWorkAndReading);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                                            {
                                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMarriedToMaryFirstConversationDiscussesBasilsStories);
                                                                }
                                                                else
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedMarriedToMaryTownOrLibraryRepeatBlacksmithCommitment);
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
                                        if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMarriedToMaryFirstConversationDiscussesBasilsStories);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedMarriedToMaryTownOrLibraryRepeatBlacksmithCommitment);
                                            }
                                        }
                                        else
                                        {
                                            if (VarGet(VAR_MARY_GRAY_RIVAL_EVENT_4_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMaryGrayRivalEvent04CompletedBeforeMarriageFirstConversationWantsMarysApproval);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownMaryGrayRivalEvent04CompletedBeforeMarriageRepeatConversationEnjoysWorkAndReading);
                                                }
                                            }
                                            else
                                            {
                                                if (VarGet(VAR_GRAY_PROPOSAL_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownAfterProposalFirstConversationAnticipatesWedding);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownAfterProposalRepeatConversationCannotBelieveUpcomingMarriage);
                                                    }
                                                }
                                                else
                                                {
                                                    if (VarGet(VAR_HOUR) >= 6 && VarGet(VAR_HOUR) < 12)
                                                    {
                                                        if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_BLACK_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_PURPLE_MIN)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningBlackHeartFirstConversationGreeting);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningBlackHeartRepeatConversationDescribesDemandingWork);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_PURPLE_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_BLUE_MIN)
                                                            {
                                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningPurpleHeartFirstConversationAsksAboutFarm);
                                                                }
                                                                else
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningPurpleHeartRepeatConversationReportsSteadyProgress);
                                                                }
                                                            }
                                                            else
                                                            {
                                                                if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_BLUE_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_GREEN_MIN)
                                                                {
                                                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningBlueHeartFirstConversationAsksAboutTools);
                                                                    }
                                                                    else
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningBlueHeartRepeatConversationInvitesPlayerToBlacksmith);
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_GREEN_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_YELLOW_MIN)
                                                                    {
                                                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                        {
                                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningGreenHeartFirstConversationNotesPlayerLivesAlone);
                                                                        }
                                                                        else
                                                                        {
                                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningGreenHeartRepeatConversationAdmiresPlayersIndependence);
                                                                        }
                                                                    }
                                                                    else
                                                                    {
                                                                        if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_YELLOW_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_ORANGE_MIN)
                                                                        {
                                                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                            {
                                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningYellowHeartFirstConversationAsksAboutFarmWork);
                                                                            }
                                                                            else
                                                                            {
                                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningYellowHeartRepeatConversationEnjoysLearningFromSaibara);
                                                                            }
                                                                        }
                                                                        else
                                                                        {
                                                                            if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_ORANGE_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_RED_MIN)
                                                                            {
                                                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                                {
                                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningOrangeHeartFirstConversationCreditsPlayerAsInspiration);
                                                                                }
                                                                                else
                                                                                {
                                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningOrangeHeartRepeatConversationComparesFarmingAndBlacksmithing);
                                                                                }
                                                                            }
                                                                            else
                                                                            {
                                                                                if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_RED_MIN)
                                                                                {
                                                                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                                    {
                                                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningRedHeartFirstConversationAdmiresPlayersHardWork);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningRedHeartRepeatConversationCallsPlayerSpecial);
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
                                                        if (VarGet(VAR_HOUR) >= 12 && VarGet(VAR_HOUR) < 17)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                            {
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownAfternoonFirstConversationComplainsAboutSaibara);
                                                            }
                                                            else
                                                            {
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownAfternoonRepeatConversationWondersAboutSaibarasAge);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownEveningFirstConversationGreeting);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_TownEveningRepeatConversationTellsPlayerToReturnToFarm);
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                                break;
                            case MAP_BASIL_HOUSE_1F:
                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BasilHouseFirstConversationPraisesMarysParents);
                                }
                                else
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BasilHouseRepeatConversationNoticesSaibaraHasLessEnergy);
                                }
                                break;
                            case MAP_BLACKSMITH:
                                if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                {
                                    if (VarGet(VAR_GRAY_PREGNANCY_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpousePregnancyFirstConversationAnticipatesFatherhood);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpousePregnancyRepeatConversationWarnsPlayerNotToOverwork);
                                        }
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseAfterChildbirthFirstConversationChecksOnPlayer);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseAfterChildbirthRepeatConversationAsksAboutChild);
                                            }
                                        }
                                        else
                                        {
                                            if (GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_GREEN_MIN)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseBelowGreenHeartFirstConversationGreeting);
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_ANGRY);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseBelowGreenHeartRepeatConversationNeedsToConcentrate);
                                                }
                                            }
                                            else
                                            {
                                                if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_GREEN_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_YELLOW_MIN)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseGreenHeartFirstConversationGreeting);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseGreenHeartRepeatConversationAsksForSpaceToWork);
                                                    }
                                                }
                                                else
                                                {
                                                    if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_YELLOW_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_ORANGE_MIN)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseYellowHeartFirstConversationChecksPlayersCondition);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseYellowHeartRepeatConversationDefersConversationUntilAfterWork);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_ORANGE_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_RED_MIN)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseOrangeHeartFirstConversationAsksAboutFarm);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseOrangeHeartRepeatConversationRelatesTheirDemandingJobs);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_RED_MIN)
                                                            {
                                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseRedHeartFirstConversationChecksOnPlayer);
                                                                }
                                                                else
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSpouseRedHeartRepeatConversationExpressesMarriageHappiness);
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
                                    if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                    {
                                        if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithAfterMaryMarriageAndPlayerMarriageFirstConversationAsksAboutFarm);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithAfterMaryMarriageAndPlayerMarriageRepeatConversationAsksAboutMarriedLife);
                                            }
                                        }
                                        else
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_ANGRY);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithAfterMaryMarriageAndPlayerSingleFirstConversationMentionsSaibarasDisapproval);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithAfterMaryMarriageAndPlayerSingleRepeatConversationPlansJewelryForMary);
                                            }
                                        }
                                    }
                                    else
                                    {
                                        if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                                        {
                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithAfterPlayerMarriesAnotherCandidateFirstConversationGreeting);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithAfterPlayerMarriesAnotherCandidateRepeatConversationAsksAboutWork);
                                            }
                                        }
                                        else
                                        {
                                            if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_BLACK_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_PURPLE_MIN)
                                            {
                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleBlackHeartFirstConversationGreeting);
#elif defined(REGION_US)
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedTownMorningBlackHeartFirstConversationGreeting);
#endif
                                                }
                                                else
                                                {
                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleBlackHeartRepeatConversationAdmiresPlayersWork);
                                                }
                                            }
                                            else
                                            {
                                                if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_PURPLE_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_BLUE_MIN)
                                                {
                                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSinglePurpleHeartFirstConversationGreeting);
                                                    }
                                                    else
                                                    {
                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSinglePurpleHeartRepeatConversationCreditsPlayerAsInspiration);
                                                    }
                                                }
                                                else
                                                {
                                                    if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_BLUE_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_GREEN_MIN)
                                                    {
                                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleBlueHeartFirstConversationGreeting);
                                                        }
                                                        else
                                                        {
                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleBlueHeartRepeatConversationAimsToImprove);
                                                        }
                                                    }
                                                    else
                                                    {
                                                        if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_GREEN_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_YELLOW_MIN)
                                                        {
                                                            if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleGreenHeartFirstConversationGreeting);
                                                            }
                                                            else
                                                            {
                                                                SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleGreenHeartRepeatConversationComparesFarmAndBlacksmithWork);
                                                            }
                                                        }
                                                        else
                                                        {
                                                            if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_YELLOW_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_ORANGE_MIN)
                                                            {
                                                                if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleYellowHeartFirstConversationAsksAboutFarm);
                                                                }
                                                                else
                                                                {
                                                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                                                    ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleYellowHeartRepeatConversationAdmiresPlayerRunningFarmAlone);
                                                                }
                                                            }
                                                            else
                                                            {
                                                                if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_ORANGE_MIN && GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_RED_MIN)
                                                                {
                                                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleOrangeHeartFirstConversationChecksOnPlayer);
                                                                    }
                                                                    else
                                                                    {
                                                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_SHY);
                                                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleOrangeHeartRepeatConversationRecognizesDemandingFarmWork);
                                                                    }
                                                                }
                                                                else
                                                                {
                                                                    if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_RED_MIN)
                                                                    {
                                                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                                                        {
                                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleRedHeartFirstConversationChecksOnPlayer);
                                                                        }
                                                                        else
                                                                        {
                                                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_BlacksmithSingleRedHeartRepeatConversationHopesPlayerBuysHisWork);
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
                            case MAP_LIBRARY_1F:
                                if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_LibrarySpouseFirstConversationWelcomesPlayerToRead);
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_LibrarySpouseRepeatConversationOffersBookRecommendations);
                                    }
                                }
                                else
                                {
                                    if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_LibraryMarriedToMaryFirstConversationDiscussesBasilsStories);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_MarriedToMaryLibraryRepeatBlacksmithCommitment);
#elif defined(REGION_US)
                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_SharedMarriedToMaryTownOrLibraryRepeatBlacksmithCommitment);
#endif
                                        }
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                        {
                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_LibraryBeforeMaryMarriageFirstConversationEnjoysBooks);
                                        }
                                        else
                                        {
                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_LibraryBeforeMaryMarriageRepeatConversationPraisesMarysRecommendations);
                                        }
                                    }
                                }
                                break;
                            case MAP_MOTHERS_HILL_SUMMIT:
                                if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                {
                                    if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_MothersHillSummitSpouseFirstConversationAsksWhyPlayerCame);
                                    }
                                    else
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_MothersHillSummitSpouseRepeatConversationTrainsForPlayer);
                                    }
                                }
                                else
                                {
                                    if (VarGet(VAR_MARY_GRAY_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_MothersHillSummitAfterMaryMarriageFirstConversationReflectsOnFormerImpatience);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_MothersHillSummitAfterMaryMarriageRepeatConversationExplainsNeedToRelax);
                                        }
                                    }
                                    else
                                    {
                                        if (WasNpcSpokenToJustNow(ENTITY_GRAY) == FALSE)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_MothersHillSummitBeforeMaryMarriageFirstConversationExplainsSaibarasTraining);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Gray_DialogueAndGiftResponses_MothersHillSummitBeforeMaryMarriageRepeatConversationPracticesConcentration);
                                        }
                                    }
                                }
                                break;
                        }
                        MarkNpcSpokenTo(ENTITY_GRAY);
                    }
                }
            }
        }
    }
    CloseTalkWindow();
    SetEntityFacing(ENTITY_GRAY, var_4);
}
