#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1070_NPCEvent_Nappy_DialogueAndWorkChoices.h"

void EventScript_1070_NPCEvent_Nappy_DialogueAndWorkChoices(void)
{
    int var_0, var_1, unused_2, var_3, var_4, var_5, var_6;
    SetEntityAnimation(ENTITY_NAPPY, ANIMATION_NAPPY_IDLE);
    HideEntityEmote(ENTITY_NAPPY);
    var_5 = GetEntityFacing(ENTITY_NAPPY);
    SetEntityFacing(ENTITY_NAPPY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_NAPPY);
    if (HasMetNpc(ENTITY_NAPPY) == FALSE)
    {
        SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_Introduction);
        MarkNpcSpokenTo(ENTITY_NAPPY);
    }
    else
    {
        if (IsPlayerHoldingNothing())
        {
            var_0 = HARVEST_SPRITE_INTERACTION_NO_APPLICABLE_GIFT;
        }
        else
        {
            switch (GetPlayerHeldItemKind())
            {
                case HELD_ITEM_KIND_FOOD:
                    switch (GetPlayerHeldFoodId())
                    {
                        case ITEM_FOOD_QUEEN_OF_THE_NIGHT_OR_MYSTERY_FLOWER:
                            var_0 = HARVEST_SPRITE_INTERACTION_NO_APPLICABLE_GIFT;
                            break;
                        case ITEM_FOOD_STRAWBERRY:
                        case ITEM_FOOD_PINEAPPLE:
                        case ITEM_FOOD_APPLE:
                        case ITEM_FOOD_HONEY:
                        case ITEM_FOOD_WILD_GRAPES:
                        case ITEM_FOOD_ORANGE_GRASS:
                        case ITEM_FOOD_BODIGIZER:
                        case ITEM_FOOD_BODIGIZER_XL:
                        case ITEM_FOOD_TURBOJOLT:
                        case ITEM_FOOD_TURBOJOLT_XL:
                        case ITEM_FOOD_WINE:
                        case ITEM_FOOD_GRAPE_JUICE:
                        case ITEM_FOOD_BREAD:
                        case ITEM_FOOD_FLOUR:
                        case ITEM_FOOD_RELAX_TEA_LEAVES:
                        case ITEM_FOOD_WILD_GRAPE_JUICE:
                        case ITEM_FOOD_FRUIT_JUICE:
                        case ITEM_FOOD_MIXED_JUICE:
                        case ITEM_FOOD_FRUIT_LATTE:
                        case ITEM_FOOD_STRAWBERRY_MILK:
                        case ITEM_FOOD_STRAWBERRY_JAM:
                        case ITEM_FOOD_PINEAPPLE_JUICE:
                        case ITEM_FOOD_SWEET_POTATOES:
                        case ITEM_FOOD_HOT_MILK:
                        case ITEM_FOOD_BUTTER:
                        case ITEM_FOOD_CHEESE_CAKE:
                        case ITEM_FOOD_CHEESE_FONDUE:
                        case ITEM_FOOD_APPLE_PIE:
                        case ITEM_FOOD_APPLE_JAM:
                        case ITEM_FOOD_BAKED_APPLE:
                        case ITEM_FOOD_JAM_BUN:
                        case ITEM_FOOD_RAISIN_BREAD:
                        case ITEM_FOOD_GRAPE_JAM:
                        case ITEM_FOOD_COOKIES:
                        case ITEM_FOOD_CAKE:
                        case ITEM_FOOD_RELAXATION_TEA:
                        case ITEM_FOOD_TOAST:
                        case ITEM_FOOD_ELLI_LEAVES:
                        case ITEM_FOOD_PANCAKES:
                        case ITEM_FOOD_CANDIED_POTATO:
                            var_0 = HARVEST_SPRITE_INTERACTION_FAVORITE_GIFT;
                            break;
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
                        case ITEM_FOOD_TRUFFLE:
                        case ITEM_FOOD_BLUE_GRASS:
                        case ITEM_FOOD_GREEN_GRASS:
                        case ITEM_FOOD_RED_GRASS:
                        case ITEM_FOOD_YELLOW_GRASS:
                        case ITEM_FOOD_PURPLE_GRASS:
                        case ITEM_FOOD_INDIGO_GRASS:
                        case ITEM_FOOD_SUGDW_APPLE:
                        case ITEM_FOOD_HMSGB_APPLE:
                        case ITEM_FOOD_AEPFE_APPLE:
                        case ITEM_FOOD_SALAD:
                        case ITEM_FOOD_MIXED_LATTE:
                        case ITEM_FOOD_PUMPKIN_PUDDING:
                        case ITEM_FOOD_PIZZA:
                        case ITEM_FOOD_ICE_CREAM:
                        case ITEM_FOOD_RICE_CAKE:
                        case ITEM_FOOD_ROASTED_RICE_CAKE:
                            var_0 = HARVEST_SPRITE_INTERACTION_LIKED_GIFT;
                            break;
                        case ITEM_FOOD_TURNIP:
                        case ITEM_FOOD_POTATO:
                        case ITEM_FOOD_CUCUMBER:
                        case ITEM_FOOD_CABBAGE:
                        case ITEM_FOOD_TOMATO:
                        case ITEM_FOOD_CORN:
                        case ITEM_FOOD_ONION:
                        case ITEM_FOOD_PUMPKIN:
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
                        case ITEM_FOOD_SPA_BOILED_EGG:
                        case ITEM_FOOD_MAYONNAISE_S:
                        case ITEM_FOOD_MAYONNAISE_M:
                        case ITEM_FOOD_MAYONNAISE_L:
                        case ITEM_FOOD_MAYONNAISE_G:
                        case ITEM_FOOD_MAYONNAISE_P:
                        case ITEM_FOOD_MAYONNAISE_X:
                        case ITEM_FOOD_BAMBOO_SHOOT:
                        case ITEM_FOOD_WHITE_GRASS:
                        case ITEM_FOOD_RICE_BALL:
                        case ITEM_FOOD_OIL:
                        case ITEM_FOOD_MUFFIN_MIX_OR_RICE_FLOUR:
                        case ITEM_FOOD_BUCKWHEAT_FLOUR:
                        case ITEM_FOOD_CURRY_RICE:
                        case ITEM_FOOD_STEW:
                        case ITEM_FOOD_MISO_SOUP:
                        case ITEM_FOOD_STIR_FRY:
                        case ITEM_FOOD_FRIED_RICE:
                        case ITEM_FOOD_SAVORY_PANCAKE:
                        case ITEM_FOOD_SANDWICH:
                        case ITEM_FOOD_VEGETABLE_JUICE:
                        case ITEM_FOOD_VEGETABLE_LATTE:
                        case ITEM_FOOD_TOMATO_JUICE:
                        case ITEM_FOOD_FRENCH_FRIES:
                        case ITEM_FOOD_KETCHUP:
                        case ITEM_FOOD_POPCORN:
                        case ITEM_FOOD_CORN_FLAKES:
                        case ITEM_FOOD_PUMPKIN_STEW:
                        case ITEM_FOOD_BAKED_SWEET_POTATO:
                        case ITEM_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET:
                        case ITEM_FOOD_OMELET:
                        case ITEM_FOOD_OMELET_RICE:
                        case ITEM_FOOD_BOILED_EGG:
                        case ITEM_FOOD_BAMBOO_RICE:
                        case ITEM_FOOD_TRUFFLE_RICE:
                        case ITEM_FOOD_DINNER_ROLL:
                        case ITEM_FOOD_NOODLES:
                        case ITEM_FOOD_CURRY_NOODLES:
                        case ITEM_FOOD_FRIED_NOODLES:
                        case ITEM_FOOD_BUCKWHEAT_NOODLES:
                        case ITEM_FOOD_FRIED_BUCKWHEAT_NOODLES:
                        case ITEM_FOOD_BUCKWHEAT_CHIPS:
                        case ITEM_FOOD_FRENCH_TOAST:
                        case ITEM_FOOD_PUDDING:
                        case ITEM_FOOD_MOUNTAIN_STEW:
                        case ITEM_FOOD_MOON_DUMPLINGS:
                        case ITEM_FOOD_TOASTED_RICE_BALL:
                        case ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL:
                        case ITEM_FOOD_RICE_GRUEL:
                        case ITEM_FOOD_POTATO_PANCAKES_OR_CROQUETTE:
                            var_0 = HARVEST_SPRITE_INTERACTION_NEUTRAL_GIFT;
                            break;
                        case ITEM_FOOD_MUSHROOM:
                        case ITEM_FOOD_BLACK_GRASS:
                        case ITEM_FOOD_CURRY_POWDER:
                        case ITEM_FOOD_CHOCOLATE:
                        case ITEM_FOOD_PICKLED_TURNIP:
                        case ITEM_FOOD_PICKLES:
                        case ITEM_FOOD_BAKED_CORN:
                        case ITEM_FOOD_HAPPY_EGGPLANT:
                        case ITEM_FOOD_GREENS:
                        case ITEM_FOOD_MUSHROOM_RICE:
                        case ITEM_FOOD_SUSHI:
                        case ITEM_FOOD_CURRY_BREAD:
                        case ITEM_FOOD_SASHIMI:
                        case ITEM_FOOD_GRILLED_FISH:
                        case ITEM_FOOD_CHIRASHI_SUSHI:
                        case ITEM_FOOD_TEMPURA_NOODLES:
                        case ITEM_FOOD_NOODLES_W_TEMPURA:
                        case ITEM_FOOD_CHOCOLATE_COOKIES:
                        case ITEM_FOOD_TEMPURA:
                        case ITEM_FOOD_CHOCOLATE_CAKE:
                        case ITEM_FOOD_FAILED_DISH:
                        case ITEM_FOOD_FAILED_DRINK:
                        case ITEM_FOOD_FAILED_POT_DISH:
                        case ITEM_FOOD_FAILED_DESSERT:
                        case ITEM_FOOD_FAILED_BREAD:
                        case ITEM_FOOD_FAILED_NOODLES:
                        case ITEM_FOOD_SMALL_FISH:
                        case ITEM_FOOD_MEDIUM_FISH:
                        case ITEM_FOOD_LARGE_FISH:
                        case ITEM_FOOD_TEMPURA_RICE:
                        case ITEM_FOOD_FISH_STICKS:
                            var_0 = HARVEST_SPRITE_INTERACTION_DISLIKED_GIFT;
                            break;
                        case ITEM_FOOD_POISONOUS_MUSHROOM:
                            var_0 = HARVEST_SPRITE_INTERACTION_HATED_GIFT;
                            break;
                    }
                    break;
                case HELD_ITEM_KIND_ARTICLE:
                    switch (GetPlayerHeldArticleId())
                    {
                        case ITEM_ARTICLE_ORICHALC:
                            var_0 = HARVEST_SPRITE_INTERACTION_FAVORITE_GIFT;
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
                            var_0 = HARVEST_SPRITE_INTERACTION_LIKED_GIFT;
                            break;
                        case ITEM_ARTICLE_MYTHIC_STONE:
                        case ITEM_ARTICLE_SPRING_SUN:
                        case ITEM_ARTICLE_SUMMER_SUN:
                        case ITEM_ARTICLE_AUTUMN_SUN:
                        case ITEM_ARTICLE_WINTER_SUN:
                        case ITEM_ARTICLE_LITHOGRAPH:
                        case ITEM_ARTICLE_BALL:
                        case ITEM_ARTICLE_LUMBER:
                            var_0 = HARVEST_SPRITE_INTERACTION_NEUTRAL_GIFT;
                            break;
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
                            var_0 = HARVEST_SPRITE_INTERACTION_DISLIKED_GIFT;
                            break;
                        case ITEM_ARTICLE_JUNK_ORE:
                        case ITEM_ARTICLE_COPPER:
                        case ITEM_ARTICLE_SILVER:
                        case ITEM_ARTICLE_GOLD:
                        case ITEM_ARTICLE_MYSTRILE:
                        case ITEM_ARTICLE_ADAMANTITE:
                        case ITEM_ARTICLE_WEEDS:
                        case ITEM_ARTICLE_STONES:
                        case ITEM_ARTICLE_BRANCHES:
                        case ITEM_ARTICLE_MESSAGE_IN_A_BOTTLE:
                        case ITEM_ARTICLE_PIRATE_TREASURE:
                        case ITEM_ARTICLE_FOSSIL_OF_FISH:
                        case ITEM_ARTICLE_EMPTY_CAN:
                        case ITEM_ARTICLE_BOOTS:
                        case ITEM_ARTICLE_FISH_BONES:
                        case ITEM_ARTICLE_GOLDEN_LUMBER:
                        case ITEM_ARTICLE_ANIMAL_FODDER:
                        case ITEM_ARTICLE_CHICKEN_FEED:
                            var_0 = HARVEST_SPRITE_INTERACTION_HATED_GIFT;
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
                        case ITEM_ARTICLE_RPS_MASTER_QUALIFICATION:
                        case ITEM_ARTICLE_FRISBEE:
                        case ITEM_ARTICLE_RICKS_WATCH:
                        case ITEM_ARTICLE_KAIS_LUCKY_CHARM:
                        case ITEM_ARTICLE_CLIFFS_NECKLACE:
                        case ITEM_ARTICLE_GRAYS_BROOCH:
                        case ITEM_ARTICLE_DOCTORS_GOODIES:
                        case ITEM_ARTICLE_MYSTERY_TICKET:
                            var_0 = HARVEST_SPRITE_INTERACTION_NO_APPLICABLE_GIFT;
                            break;
                        case ITEM_ARTICLE_INVITATION:
                            var_0 = HARVEST_SPRITE_INTERACTION_TEA_PARTY_INVITATION;
                            break;
                        case ITEM_ARTICLE_BRACELET:
                        case ITEM_ARTICLE_NECKLACE:
                        case ITEM_ARTICLE_EARRINGS:
                        case ITEM_ARTICLE_BROOCH:
                            var_0 = HARVEST_SPRITE_INTERACTION_ACCESSORY;
                            break;
                        case ITEM_ARTICLE_DRESS:
                        case ITEM_ARTICLE_FACIAL_PACK:
                        case ITEM_ARTICLE_SKIN_LOTION:
                        case ITEM_ARTICLE_SUNBLOCK:
                            var_0 = HARVEST_SPRITE_INTERACTION_COSMETIC;
                            break;
                        case ITEM_ARTICLE_PERFUME:
                            var_0 = HARVEST_SPRITE_INTERACTION_PERFUME;
                            break;
                    }
                    break;
                case HELD_ITEM_KIND_BASKET:
                    var_0 = HARVEST_SPRITE_INTERACTION_NO_APPLICABLE_GIFT;
                    break;
                case HELD_ITEM_KIND_DOG:
                    if (VarGet(VAR_DOG_GROWTH_STAGE) == ANIMAL_PET_GROWTH_STAGE_YOUNG)
                    {
                        var_0 = HARVEST_SPRITE_INTERACTION_YOUNG_ANIMAL;
                    }
                    else
                    {
                        var_0 = HARVEST_SPRITE_INTERACTION_ADULT_ANIMAL;
                    }
                    break;
                case HELD_ITEM_KIND_CHICKEN:
                    var_6 = GetPlayerHeldChickenSlot();
                    if (GetAnimalGrowthStage(ANIMAL_KIND_CHICKEN, var_6) == ANIMAL_CHICKEN_GROWTH_STAGE_CHICK)
                    {
                        var_0 = HARVEST_SPRITE_INTERACTION_YOUNG_ANIMAL;
                    }
                    else
                    {
                        var_0 = HARVEST_SPRITE_INTERACTION_ADULT_ANIMAL;
                    }
                    break;
            }
        }
        if (var_0 != HARVEST_SPRITE_INTERACTION_NO_APPLICABLE_GIFT)
        {
            if (var_0 == HARVEST_SPRITE_INTERACTION_TEA_PARTY_INVITATION)
            {
                if (VarGet(VAR_SEASON) != SEASON_SPRING)
                {
                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TeaPartyUnavailableOutsideSpring);
                }
                else
                {
                    if (GetEntityMapId(ENTITY_NAPPY) == MAP_HARVEST_SPRITES_HUT)
                    {
                        if (VarGet(VAR_HOUR) >= 10 && VarGet(VAR_HOUR) < 17)
                        {
                            if (GetEntityMapId(ENTITY_STAID) == MAP_HARVEST_SPRITES_HUT && GetEntityMapId(ENTITY_BOLD) == MAP_HARVEST_SPRITES_HUT && GetEntityMapId(ENTITY_CHEF) == MAP_HARVEST_SPRITES_HUT && GetEntityMapId(ENTITY_AQUA) == MAP_HARVEST_SPRITES_HUT && GetEntityMapId(ENTITY_HOGGY) == MAP_HARVEST_SPRITES_HUT && GetEntityMapId(ENTITY_TIMID) == MAP_HARVEST_SPRITES_HUT)
                            {
                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TeaPartyStartsWithInvitation);
                                CloseTalkWindow();
                                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                UsePlayerHeldItem();
                                JumpToScript(EventScript_0824_FestivalEvent_HarvestSpriteTeaParty);
                            }
                            else
                            {
                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TeaPartyUnavailableMissingSprites);
                            }
                        }
                        else
                        {
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TeaPartyUnavailableOutside10To17);
                        }
                    }
                    else
                    {
                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TeaPartyUnavailableOutsideHut);
                    }
                }
            }
            else
            {
                if ((var_0 == HARVEST_SPRITE_INTERACTION_FAVORITE_GIFT || var_0 == HARVEST_SPRITE_INTERACTION_LIKED_GIFT || var_0 == HARVEST_SPRITE_INTERACTION_NEUTRAL_GIFT) && IsCharacterBirthdayToday(ENTITY_NAPPY))
                {
                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_BirthdayGiftResponse);
                }
                else
                {
                    switch (var_0)
                    {
                        case HARVEST_SPRITE_INTERACTION_FAVORITE_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_FavoriteGiftResponse);
                            break;
                        case HARVEST_SPRITE_INTERACTION_LIKED_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_LikedGiftResponse);
                            break;
                        case HARVEST_SPRITE_INTERACTION_NEUTRAL_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_NeutralGiftResponse);
                            break;
                        case HARVEST_SPRITE_INTERACTION_DISLIKED_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_DislikedGiftResponse);
                            break;
                        case HARVEST_SPRITE_INTERACTION_HATED_GIFT:
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_HatedGiftResponse);
                            break;
                        case HARVEST_SPRITE_INTERACTION_YOUNG_ANIMAL:
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_YoungAnimalResponse);
                            break;
                        case HARVEST_SPRITE_INTERACTION_ADULT_ANIMAL:
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AdultAnimalResponse);
                            break;
                        case HARVEST_SPRITE_INTERACTION_ACCESSORY:
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AccessoryGiftResponse);
                            break;
                        case HARVEST_SPRITE_INTERACTION_COSMETIC:
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_CosmeticGiftResponse);
                            break;
                        case HARVEST_SPRITE_INTERACTION_PERFUME:
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_PerfumeGiftResponse);
                            break;
                    }
                }
            }
            if (WasNpcGiftedToday(ENTITY_NAPPY) == FALSE)
            {
                switch (var_0)
                {
                    case HARVEST_SPRITE_INTERACTION_FAVORITE_GIFT:
                        var_1 = 9;
                        break;
                    case HARVEST_SPRITE_INTERACTION_LIKED_GIFT:
                        var_1 = 3;
                        break;
                    case HARVEST_SPRITE_INTERACTION_NEUTRAL_GIFT:
                        var_1 = 1;
                        break;
                    case HARVEST_SPRITE_INTERACTION_DISLIKED_GIFT:
                        var_1 = NEG(3);
                        break;
                    case HARVEST_SPRITE_INTERACTION_HATED_GIFT:
                        var_1 = NEG(9);
                        break;
                    case HARVEST_SPRITE_INTERACTION_YOUNG_ANIMAL:
                        var_1 = 1;
                        break;
                    case HARVEST_SPRITE_INTERACTION_ADULT_ANIMAL:
                        var_1 = NEG(3);
                        break;
                    case HARVEST_SPRITE_INTERACTION_ACCESSORY:
                        var_1 = 9;
                        break;
                    case HARVEST_SPRITE_INTERACTION_COSMETIC:
                        var_1 = 9;
                        break;
                    case HARVEST_SPRITE_INTERACTION_PERFUME:
                        var_1 = 1;
                        break;
                }
            }
            else
            {
                switch (var_0)
                {
                    case HARVEST_SPRITE_INTERACTION_FAVORITE_GIFT:
                        var_1 = 3;
                        break;
                    case HARVEST_SPRITE_INTERACTION_LIKED_GIFT:
                        var_1 = 1;
                        break;
                    case HARVEST_SPRITE_INTERACTION_NEUTRAL_GIFT:
                        var_1 = 0;
                        break;
                    case HARVEST_SPRITE_INTERACTION_DISLIKED_GIFT:
                        var_1 = NEG(3);
                        break;
                    case HARVEST_SPRITE_INTERACTION_HATED_GIFT:
                        var_1 = NEG(9);
                        break;
                    case HARVEST_SPRITE_INTERACTION_YOUNG_ANIMAL:
                        var_1 = 0;
                        break;
                    case HARVEST_SPRITE_INTERACTION_ADULT_ANIMAL:
                        var_1 = NEG(3);
                        break;
                    case HARVEST_SPRITE_INTERACTION_ACCESSORY:
                        var_1 = 3;
                        break;
                    case HARVEST_SPRITE_INTERACTION_COSMETIC:
                        var_1 = 3;
                        break;
                    case HARVEST_SPRITE_INTERACTION_PERFUME:
                        var_1 = 0;
                        break;
                }
            }
            if (IsCharacterBirthdayToday(ENTITY_NAPPY))
            {
                var_1 *= 5;
            }
            if (IsPlayerHeldItemWrapped())
            {
                var_1 = var_1 + var_1 / 4;
            }
            AddNpcFriendship(ENTITY_NAPPY, var_1);
            CloseTalkWindow();
            if (var_0 == HARVEST_SPRITE_INTERACTION_FAVORITE_GIFT || var_0 == HARVEST_SPRITE_INTERACTION_LIKED_GIFT || var_0 == HARVEST_SPRITE_INTERACTION_NEUTRAL_GIFT || var_0 == HARVEST_SPRITE_INTERACTION_DISLIKED_GIFT || var_0 == HARVEST_SPRITE_INTERACTION_HATED_GIFT || var_0 == HARVEST_SPRITE_INTERACTION_ACCESSORY || var_0 == HARVEST_SPRITE_INTERACTION_COSMETIC || var_0 == HARVEST_SPRITE_INTERACTION_PERFUME)
            {
                UsePlayerHeldItem();
            }
            MarkNpcGifted(ENTITY_NAPPY);
        }
        else
        {
            if (IsPlayerHoldingTool())
            {
                switch (GetPlayerHeldToolId())
                {
                    case ITEM_TOOL_BLUE_FEATHER:
                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_BlueFeatherResponse);
                        break;
                }
            }
            else
            {
                if (GetEntityMapId(ENTITY_NAPPY) == MAP_HARVEST_SPRITES_HUT)
                {
                    if (VarGet(VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING) == TRUE)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_GameCubeLinkForgetMeNotValleyHarvestSpritesDialogue);
                        CloseTalkWindow();
                        VarSet(VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING, FALSE);
                    }
                    else
                    {
                        if (VarGet(VAR_SEASON) == SEASON_SPRING)
                        {
                            if (WasNpcSpokenToJustNow(ENTITY_NAPPY) == FALSE)
                            {
                                if (GetNpcFriendship(ENTITY_NAPPY) <= 50)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_SpringFriendship000To050FirstConversationAnticipatesTeaParty);
                                }
                                else
                                {
                                    if (GetNpcFriendship(ENTITY_NAPPY) <= 100)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_SpringFriendship051To100FirstConversationExplainsTeaPartyWithFriends);
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_NAPPY) <= 150)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_SpringFriendship101To150FirstConversationAsksIfPlayerAnticipatesTeaParty);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_SpringFriendship151PlusFirstConversationHappyPlayerWillAttendTeaParty);
                                        }
                                    }
                                }
                            }
                            else
                            {
                                if (GetNpcFriendship(ENTITY_NAPPY) <= 50)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_SpringFriendship000To050RepeatConversationAnticipatesTeaParty);
                                }
                                else
                                {
                                    if (GetNpcFriendship(ENTITY_NAPPY) <= 100)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_SpringFriendship051To100RepeatConversationExplainsTeaPartyInvitations);
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_NAPPY) <= 150)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_SpringFriendship101To150RepeatConversationDescribesDecorationRole);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_SpringFriendship151PlusRepeatConversationWishesForYearRoundSpring);
                                        }
                                    }
                                }
                            }
                        }
                        else
                        {
                            if (WasNpcSpokenToJustNow(ENTITY_NAPPY) == FALSE)
                            {
                                if (GetNpcFriendship(ENTITY_NAPPY) <= 50)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_NonSpringFriendship000To050FirstConversationWelcomesPlayer);
                                }
                                else
                                {
                                    if (GetNpcFriendship(ENTITY_NAPPY) <= 100)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_NonSpringFriendship051To100FirstConversationWelcomesPlayerWhileBored);
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_NAPPY) <= 150)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_NonSpringFriendship101To150FirstConversationInvitesPlayerToPlay);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_NonSpringFriendship151PlusFirstConversationHappyPlayerVisited);
                                        }
                                    }
                                }
                            }
                            else
                            {
                                if (GetNpcFriendship(ENTITY_NAPPY) <= 50)
                                {
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_NonSpringFriendship000To050RepeatConversationDislikesUnfriendlyPeople);
                                }
                                else
                                {
                                    if (GetNpcFriendship(ENTITY_NAPPY) <= 100)
                                    {
                                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_NonSpringFriendship051To100RepeatConversationPrefersPlayingToWorking);
                                    }
                                    else
                                    {
                                        if (GetNpcFriendship(ENTITY_NAPPY) <= 150)
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_NonSpringFriendship101To150RepeatConversationAsksWhatToPlay);
                                        }
                                        else
                                        {
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_NonSpringFriendship151PlusRepeatConversationCallsPlayerFavoritePlayPartner);
                                        }
                                    }
                                }
                            }
                        }
                    }
                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_InteractionPrompt);
                    CloseTalkWindow();
                    OpenTalkWindow();
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    var_3 = Show3TalkChoices(gText_NPCEvent_Nappy_DialogueAndWorkChoices_RequestHelpChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_PlayMinigameChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_NoRequestChoice);
#elif defined(REGION_US)
                    var_3 = Show3TalkChoices(gText_NPCEvent_Nappy_DialogueAndWorkChoices_RequestHelpChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_PlayMinigameChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_NoRequestOrExitTaskSelectionChoice);
#endif
                    switch (var_3)
                    {
                        case CHOICE_OPTION_1:
                            if (GetHarvestSpriteWorkDaysLeft(ENTITY_NAPPY) != 0)
                            {
                                CloseTalkWindow();
                                OpenTalkWindow();
                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                SetTalkNameplateCharacter(ENTITY_NAPPY);
                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AcceptTaskStartsTomorrow);
                            }
                            else
                            {
                                if (GetNpcFriendship(ENTITY_NAPPY) <= 74)
                                {
                                    CloseTalkWindow();
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_Friendship0To74InsufficientForTask);
                                }
                                else
                                {
                                    CloseTalkWindow();
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskSelectionPrompt);
                                    CloseTalkWindow();
                                    OpenTalkWindow();
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                    var_3 = Show4TalkChoices(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_HarvestingTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_AnimalCareTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_ExitTaskSelectionChoice);
#elif defined(REGION_US)
                                    var_3 = Show4TalkChoices(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_HarvestingTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_AnimalCareTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_NoRequestOrExitTaskSelectionChoice);
#endif
                                    switch (var_3)
                                    {
                                        case CHOICE_OPTION_1:
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringDurationPrompt);
                                            CloseTalkWindow();
                                            OpenTalkWindow();
                                            var_3 = Show3TalkChoices(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskDuration1DayChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskDuration3DaysChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskDuration1WeekChoice);
                                            switch (var_3)
                                            {
                                                case CHOICE_OPTION_1:
                                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AcceptWateringFor1Day);
                                                    StartHarvestSpriteTask(ENTITY_NAPPY, HARVEST_SPRITE_TASK_WATER, HARVEST_SPRITE_WORK_DAYS_ONE_DAY);
                                                    break;
                                                case CHOICE_OPTION_2:
                                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AcceptWateringFor3Days);
                                                    StartHarvestSpriteTask(ENTITY_NAPPY, HARVEST_SPRITE_TASK_WATER, HARVEST_SPRITE_WORK_DAYS_THREE_DAYS);
                                                    break;
                                                case CHOICE_OPTION_3:
                                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AcceptWateringFor1Week);
                                                    StartHarvestSpriteTask(ENTITY_NAPPY, HARVEST_SPRITE_TASK_WATER, HARVEST_SPRITE_WORK_DAYS_ONE_WEEK);
                                                    break;
                                            }
                                            break;
                                        case CHOICE_OPTION_2:
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_HarvestDurationPrompt);
                                            CloseTalkWindow();
                                            OpenTalkWindow();
                                            var_3 = Show3TalkChoices(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskDuration1DayChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskDuration3DaysChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskDuration1WeekChoice);
                                            switch (var_3)
                                            {
                                                case CHOICE_OPTION_1:
                                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AcceptHarvestingFor1Day);
                                                    StartHarvestSpriteTask(ENTITY_NAPPY, HARVEST_SPRITE_TASK_HARVEST, HARVEST_SPRITE_WORK_DAYS_ONE_DAY);
                                                    break;
                                                case CHOICE_OPTION_2:
                                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AcceptHarvestingFor3Days);
                                                    StartHarvestSpriteTask(ENTITY_NAPPY, HARVEST_SPRITE_TASK_HARVEST, HARVEST_SPRITE_WORK_DAYS_THREE_DAYS);
                                                    break;
                                                case CHOICE_OPTION_3:
                                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AcceptHarvestingFor1Week);
                                                    StartHarvestSpriteTask(ENTITY_NAPPY, HARVEST_SPRITE_TASK_HARVEST, HARVEST_SPRITE_WORK_DAYS_ONE_WEEK);
                                                    break;
                                            }
                                            break;
                                        case CHOICE_OPTION_3:
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AnimalCareDurationPrompt);
#elif defined(REGION_US)
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_HarvestDurationPrompt);
#endif
                                            CloseTalkWindow();
                                            OpenTalkWindow();
                                            var_3 = Show3TalkChoices(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskDuration1DayChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskDuration3DaysChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskDuration1WeekChoice);
                                            switch (var_3)
                                            {
                                                case CHOICE_OPTION_1:
                                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AcceptAnimalCareFor1Day);
                                                    StartHarvestSpriteTask(ENTITY_NAPPY, HARVEST_SPRITE_TASK_ANIMALS, HARVEST_SPRITE_WORK_DAYS_ONE_DAY);
                                                    break;
                                                case CHOICE_OPTION_2:
                                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AcceptAnimalCareFor3Days);
                                                    StartHarvestSpriteTask(ENTITY_NAPPY, HARVEST_SPRITE_TASK_ANIMALS, HARVEST_SPRITE_WORK_DAYS_THREE_DAYS);
                                                    break;
                                                case CHOICE_OPTION_3:
                                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AcceptAnimalCareFor1Week);
                                                    StartHarvestSpriteTask(ENTITY_NAPPY, HARVEST_SPRITE_TASK_ANIMALS, HARVEST_SPRITE_WORK_DAYS_ONE_WEEK);
                                                    break;
                                            }
                                            break;
                                        case CHOICE_OPTION_4:
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_DeclineTaskResponse);
                                            break;
                                    }
                                }
                            }
                            break;
                        case CHOICE_OPTION_2:
                            if (HasHarvestSpritePlayedMinigameToday(ENTITY_NAPPY) == TRUE)
                            {
                                CloseTalkWindow();
                                OpenTalkWindow();
                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                SetTalkNameplateCharacter(ENTITY_NAPPY);
                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_MinigameAlreadyPlayedToday);
                            }
                            else
                            {
                                if (GetNpcFriendship(ENTITY_NAPPY) <= 74)
                                {
                                    CloseTalkWindow();
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_Friendship0To74InsufficientForMinigame);
                                }
                                else
                                {
                                    CloseTalkWindow();
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_MinigameSelectionPrompt);
                                    CloseTalkWindow();
                                    OpenTalkWindow();
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                    var_3 = Show4TalkChoices(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_HarvestingTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_AnimalCareTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_ExitTaskSelectionChoice);
#elif defined(REGION_US)
                                    var_3 = Show4TalkChoices(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_HarvestingTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_AnimalCareTaskChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_NoRequestOrExitTaskSelectionChoice);
#endif
                                    switch (var_3)
                                    {
                                        case CHOICE_OPTION_1:
                                            CloseTalkWindow();
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringMinigameIntroduction);
                                            CloseTalkWindow();
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            var_4 = RunHarvestSpriteWateringMinigame(ENTITY_NAPPY);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            OpenTalkWindow();
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            if (var_4)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringMinigameWinImprovement);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringMinigameLossConcern);
                                            }
                                            CloseTalkWindow();
                                            break;
                                        case CHOICE_OPTION_2:
                                            CloseTalkWindow();
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_HarvestingMinigameIntroduction);
                                            CloseTalkWindow();
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            var_4 = RunHarvestSpriteHarvestingMinigame(ENTITY_NAPPY);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            OpenTalkWindow();
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            if (var_4)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_HarvestingMinigameWinImprovement);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_HarvestingMinigameLossConcern);
                                            }
                                            CloseTalkWindow();
                                            break;
                                        case CHOICE_OPTION_3:
                                            CloseTalkWindow();
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AnimalCareMinigameIntroduction);
                                            CloseTalkWindow();
                                            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            var_4 = RunHarvestSpriteAnimalCareMinigame(ENTITY_NAPPY);
                                            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                                            OpenTalkWindow();
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            if (var_4)
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AnimalCareMinigameWinImprovement);
                                            }
                                            else
                                            {
                                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AnimalCareMinigameLossConcern);
                                            }
                                            CloseTalkWindow();
                                            break;
                                        case CHOICE_OPTION_4:
                                            CloseTalkWindow();
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_DeclineMinigame);
                                            break;
                                    }
                                }
                            }
                            break;
                        case CHOICE_OPTION_3:
                            CloseTalkWindow();
                            OpenTalkWindow();
                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_NoRequestResponse);
                            break;
                    }
                }
                else
                {
                    if (IsHarvestSpriteDailyWorkComplete(ENTITY_NAPPY) == TRUE)
                    {
                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                        SetTalkNameplateCharacter(ENTITY_NAPPY);
                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_DailyWorkAlreadyCompleted);
                    }
                    else
                    {
                        switch (GetHarvestSpriteCurrentTask(ENTITY_NAPPY))
                        {
                            case HARVEST_SPRITE_TASK_HARVEST:
                                if (GetHarvestSpriteTaskExperience(ENTITY_NAPPY, HARVEST_SPRITE_TASK_HARVEST) <= HARVEST_SPRITE_TASK_EXPERIENCE_BEGINNER_MAX)
                                {
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_SCARED);
                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskExperience0To50Beginner);
                                }
                                else
                                {
                                    if (GetHarvestSpriteTaskExperience(ENTITY_NAPPY, HARVEST_SPRITE_TASK_HARVEST) <= HARVEST_SPRITE_TASK_EXPERIENCE_IMPROVING_MAX)
                                    {
                                        OpenTalkWindow();
                                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                        SetTalkNameplateCharacter(ENTITY_NAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskExperience51To100Improving);
                                    }
                                    else
                                    {
                                        if (GetHarvestSpriteTaskExperience(ENTITY_NAPPY, HARVEST_SPRITE_TASK_HARVEST) <= HARVEST_SPRITE_TASK_EXPERIENCE_ENJOYING_MAX)
                                        {
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_HarvestingExperience101To150Enjoying);
                                        }
                                        else
                                        {
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_HarvestingExperience151PlusExpert);
                                        }
                                    }
                                }
                                break;
                            case HARVEST_SPRITE_TASK_WATER:
                                if (GetHarvestSpriteTaskExperience(ENTITY_NAPPY, HARVEST_SPRITE_TASK_WATER) <= HARVEST_SPRITE_TASK_EXPERIENCE_BEGINNER_MAX)
                                {
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskExperience0To50Beginner);
                                }
                                else
                                {
                                    if (GetHarvestSpriteTaskExperience(ENTITY_NAPPY, HARVEST_SPRITE_TASK_WATER) <= HARVEST_SPRITE_TASK_EXPERIENCE_IMPROVING_MAX)
                                    {
                                        OpenTalkWindow();
                                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                        SetTalkNameplateCharacter(ENTITY_NAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskExperience51To100Improving);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringOrAnimalCareExperience51To100Improving);
#endif
                                    }
                                    else
                                    {
                                        if (GetHarvestSpriteTaskExperience(ENTITY_NAPPY, HARVEST_SPRITE_TASK_WATER) <= HARVEST_SPRITE_TASK_EXPERIENCE_ENJOYING_MAX)
                                        {
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringExperience101To150Enjoying);
                                        }
                                        else
                                        {
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringExperience151PlusExpert);
                                        }
                                    }
                                }
                                break;
                            case HARVEST_SPRITE_TASK_ANIMALS:
                                if (GetHarvestSpriteTaskExperience(ENTITY_NAPPY, HARVEST_SPRITE_TASK_ANIMALS) <= HARVEST_SPRITE_TASK_EXPERIENCE_BEGINNER_MAX)
                                {
                                    OpenTalkWindow();
                                    SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                    SetTalkNameplateCharacter(ENTITY_NAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskExperience0To50Beginner);
                                }
                                else
                                {
                                    if (GetHarvestSpriteTaskExperience(ENTITY_NAPPY, HARVEST_SPRITE_TASK_ANIMALS) <= HARVEST_SPRITE_TASK_EXPERIENCE_IMPROVING_MAX)
                                    {
                                        OpenTalkWindow();
                                        SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                        SetTalkNameplateCharacter(ENTITY_NAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_TaskExperience51To100Improving);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_WateringOrAnimalCareExperience51To100Improving);
#endif
                                    }
                                    else
                                    {
                                        if (GetHarvestSpriteTaskExperience(ENTITY_NAPPY, HARVEST_SPRITE_TASK_ANIMALS) <= HARVEST_SPRITE_TASK_EXPERIENCE_ENJOYING_MAX)
                                        {
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AnimalCareExperience101To150Enjoying);
                                        }
                                        else
                                        {
                                            OpenTalkWindow();
                                            SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                            SetTalkNameplateCharacter(ENTITY_NAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_AnimalCareExperience151PlusExpert);
                                        }
                                    }
                                }
                                break;
                        }
                    }
                    if (GetHarvestSpriteWorkDaysLeft(ENTITY_NAPPY) > HARVEST_SPRITE_WORK_DAYS_ONE_DAY)
                    {
                        CloseTalkWindow();
                        OpenTalkWindow();
                        var_3 = Show2TalkChoices(gText_NPCEvent_Nappy_DialogueAndWorkChoices_ContinueWorkChoice, gText_NPCEvent_Nappy_DialogueAndWorkChoices_EndWorkAfterTodayChoice);
                        switch (var_3)
                        {
                            case CHOICE_OPTION_1:
                                CloseTalkWindow();
                                OpenTalkWindow();
                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                SetTalkNameplateCharacter(ENTITY_NAPPY);
                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_ConfirmContinueWork);
                                break;
                            case CHOICE_OPTION_2:
                                CloseTalkWindow();
                                OpenTalkWindow();
                                SetTalkPortrait(TALK_PORTRAIT_NAPPY_NORMAL);
                                SetTalkNameplateCharacter(ENTITY_NAPPY);
                                ShowTalkMessage(gText_NPCEvent_Nappy_DialogueAndWorkChoices_ConfirmEndWorkAfterToday);
                                EndHarvestSpriteTaskAfterToday(ENTITY_NAPPY);
                                break;
                        }
                    }
                }
                MarkNpcSpokenTo(ENTITY_NAPPY);
            }
        }
    }
    CloseTalkWindow();
    SetEntityFacing(ENTITY_NAPPY, var_5);
}
