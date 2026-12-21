#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0748_NPCEvent_Thomas_RandomItemRequestDelivery.h"

void EventScript_0748_NPCEvent_Thomas_RandomItemRequestDelivery(void)
{
    int unused_0, var_1;
    VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_CHECKING_ITEM);
    var_1 = THOMAS_RANDOM_ITEM_DELIVERY_UNRELATED_ITEM;
    SetEntityFacing(ENTITY_THOMAS, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (IsPlayerHoldingNothing() == TRUE)
    {
        OpenTalkWindow();
        VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasAsksToSeeRequestedItem);
        CloseTalkWindow();
        return;
    }
    else
    {
        switch (VarGet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX))
        {
            case THOMAS_RANDOM_ITEM_REQUEST_DIAMOND:
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                {
                    if (GetPlayerHeldArticleId() == ITEM_ARTICLE_DIAMOND)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH;
                    }
                    if (GetPlayerHeldArticleId() == ITEM_ARTICLE_PINK_DIAMOND)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_PINK_DIAMOND;
                    }
                }
                break;
            case THOMAS_RANDOM_ITEM_REQUEST_BRACELET:
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                {
                    if (GetPlayerHeldArticleId() == ITEM_ARTICLE_BRACELET)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH;
                    }
                    if (GetPlayerHeldArticleId() == ITEM_ARTICLE_NECKLACE || GetPlayerHeldArticleId() == ITEM_ARTICLE_EARRINGS || GetPlayerHeldArticleId() == ITEM_ARTICLE_BROOCH)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_OTHER_JEWELRY;
                    }
                }
                break;
            case THOMAS_RANDOM_ITEM_REQUEST_GREEN_PEPPER:
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD)
                {
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_GREEN_PEPPER)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH;
                    }
                }
                break;
            case THOMAS_RANDOM_ITEM_REQUEST_GOLDEN_EGG:
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD)
                {
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_GOLDEN_EGG)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH;
                    }
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_REGULAR_QUALITY_EGG || GetPlayerHeldFoodId() == ITEM_FOOD_GOOD_QUALITY_EGG || GetPlayerHeldFoodId() == ITEM_FOOD_HIGH_QUALITY_EGG || GetPlayerHeldFoodId() == ITEM_FOOD_P_EGG || GetPlayerHeldFoodId() == ITEM_FOOD_X_EGG)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_NON_GOLDEN_EGG;
                    }
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_SPA_BOILED_EGG || GetPlayerHeldFoodId() == ITEM_FOOD_SCRAMBLED_EGGS_OR_JAPANESE_OMELET || GetPlayerHeldFoodId() == ITEM_FOOD_OMELET || GetPlayerHeldFoodId() == ITEM_FOOD_OMELET_RICE || GetPlayerHeldFoodId() == ITEM_FOOD_BOILED_EGG || GetPlayerHeldFoodId() == ITEM_FOOD_EGG_OVER_RICE_OR_EGG_BOWL)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_EGG_DISH;
                    }
                }
                break;
            case THOMAS_RANDOM_ITEM_REQUEST_BLACK_GRASS:
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD)
                {
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_BLACK_GRASS)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH;
                    }
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_BLUE_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_GREEN_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_RED_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_YELLOW_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_ORANGE_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_PURPLE_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_INDIGO_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_WHITE_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_ELLI_LEAVES)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_WRONG_GRASS;
                    }
                }
                break;
            case THOMAS_RANDOM_ITEM_REQUEST_WHITE_GRASS:
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD)
                {
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_WHITE_GRASS)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH;
                    }
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_BLUE_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_GREEN_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_RED_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_YELLOW_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_ORANGE_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_PURPLE_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_INDIGO_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_BLACK_GRASS || GetPlayerHeldFoodId() == ITEM_FOOD_ELLI_LEAVES)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_WRONG_GRASS;
                    }
                }
                break;
            case THOMAS_RANDOM_ITEM_REQUEST_TRUFFLE:
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD)
                {
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_TRUFFLE)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH;
                    }
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_TRUFFLE_RICE)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_TRUFFLE_RICE;
                    }
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_MUSHROOM || GetPlayerHeldFoodId() == ITEM_FOOD_POISONOUS_MUSHROOM)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_MUSHROOM;
                    }
                }
                break;
            case THOMAS_RANDOM_ITEM_REQUEST_MOON_STONE:
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
                {
                    if (GetPlayerHeldArticleId() == ITEM_ARTICLE_MOON_STONE)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH;
                    }
                }
                break;
            case THOMAS_RANDOM_ITEM_REQUEST_AEPFE_APPLE:
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD)
                {
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_AEPFE_APPLE)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH;
                    }
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_APPLE)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_REGULAR_APPLE;
                    }
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_SUGDW_APPLE || GetPlayerHeldFoodId() == ITEM_FOOD_HMSGB_APPLE)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_OTHER_SPECIAL_APPLE;
                    }
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_APPLE_PIE || GetPlayerHeldFoodId() == ITEM_FOOD_APPLE_JAM || GetPlayerHeldFoodId() == ITEM_FOOD_APPLE_SOUFFLE)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_COOKED_APPLE;
                    }
                }
                break;
            case THOMAS_RANDOM_ITEM_REQUEST_RICE_CAKE:
                if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD)
                {
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_RICE_CAKE)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH;
                    }
                    if (GetPlayerHeldFoodId() == ITEM_FOOD_ROASTED_RICE_CAKE)
                    {
                        var_1 = THOMAS_RANDOM_ITEM_DELIVERY_ROASTED_RICE_CAKE;
                    }
                }
                break;
        }
        switch (var_1)
        {
            case THOMAS_RANDOM_ITEM_DELIVERY_UNRELATED_ITEM:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsUnrelatedItem);
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                switch (VarGet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX))
                {
                    case THOMAS_RANDOM_ITEM_REQUEST_DIAMOND:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsDiamondRequest);
                        break;
                    case THOMAS_RANDOM_ITEM_REQUEST_BRACELET:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsBraceletRequest);
                        break;
                    case THOMAS_RANDOM_ITEM_REQUEST_GREEN_PEPPER:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsGreenPepperRequest);
                        break;
                    case THOMAS_RANDOM_ITEM_REQUEST_GOLDEN_EGG:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsGoldenEggRequest);
                        break;
                    case THOMAS_RANDOM_ITEM_REQUEST_BLACK_GRASS:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsBlackGrassRequest);
                        break;
                    case THOMAS_RANDOM_ITEM_REQUEST_WHITE_GRASS:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsWhiteGrassRequest);
                        break;
                    case THOMAS_RANDOM_ITEM_REQUEST_TRUFFLE:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsTruffleRequest);
                        break;
                    case THOMAS_RANDOM_ITEM_REQUEST_MOON_STONE:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsMoonStoneRequest);
                        break;
                    case THOMAS_RANDOM_ITEM_REQUEST_AEPFE_APPLE:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsAEPFEAppleRequest);
                        break;
                    case THOMAS_RANDOM_ITEM_REQUEST_RICE_CAKE:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsRiceCakeRequest);
                        break;
                }
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH:
                UsePlayerHeldItem();
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasAcceptsItemAndPreparesToShowNeighboringMayor);
                CloseTalkWindow();
                SetPlayerHeldArticle(ITEM_ARTICLE_GOLDEN_LUMBER);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasExplainsGoldenLumberRewardAndWarning);
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasThanksPlayerAgain);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                AddNpcFriendship(ENTITY_THOMAS, 30);
                if (X(GetEntityX(ENTITY_THOMAS)) != X(340))
                {
                    SetEntityFacing(ENTITY_THOMAS, FACING_RIGHT);
                    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_WALK);
                    MoveEntityXTo(ENTITY_THOMAS, X(340), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                    WaitForEntityMovement(ENTITY_THOMAS);
                    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
                }
                SetEntityFacing(ENTITY_THOMAS, FACING_UP);
                SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_WALK);
                MoveEntityYTo(ENTITY_THOMAS, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
                WaitForEntityMovement(ENTITY_THOMAS);
                SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
                MoveEntityOffMap(ENTITY_THOMAS);
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_COMPLETED);
                RefreshAllNpcSchedules();
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_PINK_DIAMOND:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsPinkDiamond);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_OTHER_JEWELRY:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsOtherJewelry);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_NON_GOLDEN_EGG:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsOrdinaryEgg);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_EGG_DISH:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsEggDish);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_WRONG_GRASS:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsWrongGrass);
                switch (VarGet(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX))
                {
                    case THOMAS_RANDOM_ITEM_REQUEST_BLACK_GRASS:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsBlackGrassRequestAfterWrongGrass);
                        break;
                    case THOMAS_RANDOM_ITEM_REQUEST_WHITE_GRASS:
                        ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRepeatsWhiteGrassRequestAfterWrongGrass);
                        break;
                }
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_TRUFFLE_RICE:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsTruffleRice);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_MUSHROOM:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsMushroomForTruffle);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_REGULAR_APPLE:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsRegularAppleForAEPFEApple);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_OTHER_SPECIAL_APPLE:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsSUGDWOrHMSGBAppleForAEPFEApple);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_COOKED_APPLE:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_ANGRY);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsCookedAppleForAEPFEApple);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
            case THOMAS_RANDOM_ITEM_DELIVERY_ROASTED_RICE_CAKE:
                VarSet(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
                SetTalkNameplateCharacter(ENTITY_THOMAS);
                ShowTalkMessage(gText_NPCEvent_Thomas_RandomItemRequestDelivery_ThomasRejectsRoastedRiceCake);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_THOMAS, FACING_DOWN);
                break;
        }
    }
    return;
}
