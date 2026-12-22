#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1208_FestivalEvent_CookingFestival_Judging.h"

void EventScript_1208_FestivalEvent_CookingFestival_Judging(void)
{
    int unused_0, var_1;
    ChangeMap(MAP_ROSE_SQUARE, X(231), Y(142));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    SetEntityPosition(ENTITY_THOMAS, X(180), Y(102), FACING_DOWN);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    SetEntityPosition(ENTITY_GOURMET, X(231), Y(130), FACING_DOWN);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityPosition(ENTITY_KAREN, X(76), Y(174), FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityPosition(ENTITY_MANNA, X(76), Y(174), FACING_RIGHT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    SetEntityPosition(ENTITY_LILLIA, X(76), Y(174), FACING_RIGHT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityPosition(ENTITY_DOUG, X(76), Y(174), FACING_RIGHT);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    SetEntityPosition(ENTITY_ANN, X(76), Y(174), FACING_RIGHT);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    if (VarGet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED) == TRUE)
    {
        SetEntityPosition(ENTITY_PLAYER, X(76), Y(174), FACING_RIGHT);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        MoveEntityOffMap(ENTITY_PLAYER);
    }
    var_1 = VarGet(VAR_COOKING_FESTIVAL_DISH_CATEGORY);
    switch (var_1)
    {
        case FESTIVAL_COOKING_DISH_CATEGORY_JUICE:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(20 * 8 + 8), Y(18 * 8 + 8 + 4), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_MIXED_JUICE));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(23 * 8 + 8), Y(18 * 8 + 8 + 4), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_MIXED_LATTE));
            CreateEventIcon(EVENT_ICON_SLOT_2, X(26 * 8 + 8), Y(18 * 8 + 8 + 4), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_FRUIT_JUICE));
            CreateEventIcon(EVENT_ICON_SLOT_3, X(29 * 8 + 8), Y(18 * 8 + 8 + 4), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_VEGETABLE_LATTE));
            CreateEventIcon(EVENT_ICON_SLOT_4, X(32 * 8 + 8), Y(18 * 8 + 8 + 4), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_FAILED_DRINK));
            if (VarGet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED) == TRUE)
            {
                CreateEventIcon(EVENT_ICON_SLOT_5, X(35 * 8 + 8), Y(18 * 8 + 8 + 4), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(VarGet(VAR_COOKING_FESTIVAL_PLAYER_DISH_FOOD_ID)));
            }
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_DESSERT:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(20 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_PUDDING));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(23 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_CHOCOLATE_CAKE));
            CreateEventIcon(EVENT_ICON_SLOT_2, X(26 * 8 + 8), Y(18 * 8 + 8 + 1), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_CHEESE_CAKE));
            CreateEventIcon(EVENT_ICON_SLOT_3, X(29 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_ICE_CREAM));
            CreateEventIcon(EVENT_ICON_SLOT_4, X(32 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_FAILED_DESSERT));
            if (VarGet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED) == TRUE)
            {
                CreateEventIcon(EVENT_ICON_SLOT_5, X(35 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(VarGet(VAR_COOKING_FESTIVAL_PLAYER_DISH_FOOD_ID)));
            }
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_BREAD:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(20 * 8 + 8), Y(18 * 8 + 8 - 2), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_CURRY_BREAD));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(23 * 8 + 8), Y(18 * 8 + 8 - 2), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_DINNER_ROLL));
            CreateEventIcon(EVENT_ICON_SLOT_2, X(26 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_JAM_BUN));
            CreateEventIcon(EVENT_ICON_SLOT_3, X(29 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_JAM_BUN));
            CreateEventIcon(EVENT_ICON_SLOT_4, X(32 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_FAILED_BREAD));
            if (VarGet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED) == TRUE)
            {
                CreateEventIcon(EVENT_ICON_SLOT_5, X(35 * 8 + 8), Y(18 * 8 + 8 - 1), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(VarGet(VAR_COOKING_FESTIVAL_PLAYER_DISH_FOOD_ID)));
            }
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_NOODLES:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(20 * 8 + 8), Y(18 * 8 + 8 + 2), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_FRIED_NOODLES));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(23 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_TEMPURA_NOODLES));
            CreateEventIcon(EVENT_ICON_SLOT_2, X(26 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_CURRY_NOODLES));
            CreateEventIcon(EVENT_ICON_SLOT_3, X(29 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_NOODLES));
            CreateEventIcon(EVENT_ICON_SLOT_4, X(32 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_FAILED_NOODLES));
            if (VarGet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED) == TRUE)
            {
                CreateEventIcon(EVENT_ICON_SLOT_5, X(35 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(VarGet(VAR_COOKING_FESTIVAL_PLAYER_DISH_FOOD_ID)));
            }
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_RICE:
            CreateEventIcon(EVENT_ICON_SLOT_0, X(20 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_FRIED_RICE));
            CreateEventIcon(EVENT_ICON_SLOT_1, X(23 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_OMELET_RICE));
            CreateEventIcon(EVENT_ICON_SLOT_2, X(26 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_CURRY_RICE));
            CreateEventIcon(EVENT_ICON_SLOT_3, X(29 * 8 + 8), Y(18 * 8 + 8 + 4), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_BAMBOO_RICE));
            CreateEventIcon(EVENT_ICON_SLOT_4, X(32 * 8 + 8), Y(18 * 8 + 8 + 1), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_RICE_BALL));
            if (VarGet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED) == TRUE)
            {
                CreateEventIcon(EVENT_ICON_SLOT_5, X(35 * 8 + 8), Y(18 * 8 + 8), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(VarGet(VAR_COOKING_FESTIVAL_PLAYER_DISH_FOOD_ID)));
            }
            break;
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_WeWillNowStartTheTasting);
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_FirstContestantDoug);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_WALK);
    MoveEntityXTo(ENTITY_DOUG, X(167), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_DOUG);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    SetEntityFacing(ENTITY_DOUG, FACING_UP);
    SetEntityFacing(ENTITY_GOURMET, FACING_LEFT);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_WALK);
    MoveEntityXTo(ENTITY_GOURMET, X(167), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GOURMET);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_GOOD, FALSE);
    WaitFrames(60 * 4);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    switch (var_1)
    {
        case FESTIVAL_COOKING_DISH_CATEGORY_JUICE:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_YouveDoneAGoodJobOf);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_DESSERT:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_TheTextureOnTheTongueMixes);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_BREAD:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_TheBreadCombinesWithTheSpicy);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_NOODLES:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_TheseNoodlesAreSheerPerfectionSome);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_RICE:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_FriedRiceSeemsLikeASimple);
            break;
    }
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityFacing(ENTITY_DOUG, FACING_RIGHT);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_WALK);
    MoveEntityXTo(ENTITY_DOUG, X(372), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_DOUG);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    MoveEntityOffMap(ENTITY_DOUG);
    SetEntityFacing(ENTITY_GOURMET, FACING_RIGHT);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_WALK);
    MoveEntityXTo(ENTITY_GOURMET, X(191), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GOURMET);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_NextContestantAnn);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WALK);
    MoveEntityXTo(ENTITY_ANN, X(191), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ANN);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityFacing(ENTITY_ANN, FACING_UP);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_GOOD, FALSE);
    WaitFrames(60 * 4);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    switch (var_1)
    {
        case FESTIVAL_COOKING_DISH_CATEGORY_JUICE:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_HmmTheMilkPullsTheDiverse);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_DESSERT:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_ThisIsJustTheRightLevel);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_BREAD:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_TheWarmBreadMeltsTheButter);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_NOODLES:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_TheNoodlesAndTheTempuraOffset);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_RICE:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_VeryDeliciousTheEggsMixPerfectly);
            break;
    }
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityFacing(ENTITY_ANN, FACING_RIGHT);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_WALK);
    MoveEntityXTo(ENTITY_ANN, X(372), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_ANN);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    MoveEntityOffMap(ENTITY_ANN);
    SetEntityFacing(ENTITY_GOURMET, FACING_RIGHT);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_WALK);
    MoveEntityXTo(ENTITY_GOURMET, X(215), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GOURMET);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_NextContestantLillia);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_WALK);
    MoveEntityXTo(ENTITY_LILLIA, X(215), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_LILLIA);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityFacing(ENTITY_LILLIA, FACING_UP);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_GOOD, FALSE);
    WaitFrames(60 * 4);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    switch (var_1)
    {
        case FESTIVAL_COOKING_DISH_CATEGORY_JUICE:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_TheFruityFlavorOfThisDish);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_DESSERT:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_ThisCakeIsFluffyButRich);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_BREAD:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_TheBreadAndTheJamTaste);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_NOODLES:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_TheFlavorsOfTheCurryAnd);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_RICE:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_ThisIsSpicyButItAlso);
            break;
    }
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityFacing(ENTITY_LILLIA, FACING_RIGHT);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_WALK);
    MoveEntityXTo(ENTITY_LILLIA, X(372), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_LILLIA);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    MoveEntityOffMap(ENTITY_LILLIA);
    SetEntityFacing(ENTITY_GOURMET, FACING_RIGHT);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_WALK);
    MoveEntityXTo(ENTITY_GOURMET, X(239), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GOURMET);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_NextContestantManna);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_WALK);
    MoveEntityXTo(ENTITY_MANNA, X(239), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_MANNA);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    SetEntityFacing(ENTITY_MANNA, FACING_UP);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
    WaitFrames(60);
    ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_GOOD, FALSE);
    WaitFrames(60 * 4);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    switch (var_1)
    {
        case FESTIVAL_COOKING_DISH_CATEGORY_JUICE:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_TheIdeaOfMixingMilkWith);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_DESSERT:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_JustTheRightAmountOfSweetness);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_BREAD:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_TheFreshAppleJamBringsOut);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_NOODLES:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_ItsSimpleYetWithDepthDelicious);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_RICE:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_TheMushroomsAndTheRiceOffset);
            break;
    }
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_WALK);
    MoveEntityXTo(ENTITY_MANNA, X(372), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_MANNA);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    MoveEntityOffMap(ENTITY_MANNA);
    SetEntityFacing(ENTITY_GOURMET, FACING_RIGHT);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_WALK);
    MoveEntityXTo(ENTITY_GOURMET, X(263), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_GOURMET);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    if (VarGet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED) == FALSE)
    {
        ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_FinalContestantKaren);
    }
    else
    {
        ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_NextContestantKaren);
    }
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityXTo(ENTITY_KAREN, X(263), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityFacing(ENTITY_KAREN, FACING_UP);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
    WaitFrames(60);
    switch (var_1)
    {
        case FESTIVAL_COOKING_DISH_CATEGORY_JUICE:
        case FESTIVAL_COOKING_DISH_CATEGORY_DESSERT:
        case FESTIVAL_COOKING_DISH_CATEGORY_BREAD:
        case FESTIVAL_COOKING_DISH_CATEGORY_NOODLES:
            ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_BAD, FALSE);
            WaitFrames(60 * 4);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_RICE:
            WaitFrames(60 * 3);
            break;
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    switch (var_1)
    {
        case FESTIVAL_COOKING_DISH_CATEGORY_JUICE:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_AFRAID);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_IThinkIThinkIWill);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_DESSERT:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_IsThisSomeKindOfA);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_BREAD:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_AFRAID);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_GourmetCannotDescribeKarensDish);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_NOODLES:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_ItDoesntHaveAGoodTexture);
            break;
        case FESTIVAL_COOKING_DISH_CATEGORY_RICE:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_GourmetPraisesKarensRiceBalls);
            break;
    }
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityFacing(ENTITY_KAREN, FACING_RIGHT);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_WALK);
    MoveEntityXTo(ENTITY_KAREN, X(372), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_KAREN);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    MoveEntityOffMap(ENTITY_KAREN);
    if (VarGet(VAR_COOKING_FESTIVAL_PLAYER_ENTERED) == FALSE)
    {
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_MrGourmetHasTastedEverythingNow);
        CloseTalkWindow();
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        RemoveEventIcon(EVENT_ICON_SLOT_0);
        RemoveEventIcon(EVENT_ICON_SLOT_1);
        RemoveEventIcon(EVENT_ICON_SLOT_2);
        RemoveEventIcon(EVENT_ICON_SLOT_3);
        RemoveEventIcon(EVENT_ICON_SLOT_4);
        SetGameTime(18, 0);
        JumpToScript(EventScript_1209_FestivalEvent_CookingFestival_Results);
    }
    else
    {
        SetEntityFacing(ENTITY_GOURMET, FACING_RIGHT);
        SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_WALK);
        MoveEntityXTo(ENTITY_GOURMET, X(287), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_GOURMET);
        SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
        SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_FinallyPlayer);
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
        MoveEntityXTo(ENTITY_PLAYER, X(287), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_PLAYER);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        SetEntityFacing(ENTITY_PLAYER, FACING_UP);
        WaitFrames(60);
        SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
        WaitFrames(60);
        ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_THINKING, FALSE);
        WaitFrames(60);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_GOURMET);
        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
        ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_GourmetBeginsPlayerEvaluation);
        CloseTalkWindow();
        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        switch (VarGet(VAR_COOKING_FESTIVAL_PLAYER_DISH_RATING))
        {
            case FESTIVAL_COOKING_DISH_RATING_EXCELLENT:
                ChangeMap(MAP_MOTHERS_HILL_SUMMIT, X(236), Y(70));
                PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
                SetEntityPosition(ENTITY_GOURMET, X(236), Y(70), FACING_DOWN);
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                PlayStarSparkleEffect();
                ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_GOOD, FALSE);
                WaitFrames(60 * 4);
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_GOURMET);
                SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_ThisIsAmazinglyFabulousYouCan);
                CloseTalkWindow();
                HideEntityEmote(ENTITY_GOURMET);
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                break;
            case FESTIVAL_COOKING_DISH_RATING_GREAT:
                ChangeMap(MAP_MOTHERS_HILL_SUMMIT_RAIN, X(236), Y(326));
                PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
                SetEntityPosition(ENTITY_GOURMET, X(236), Y(326), FACING_DOWN);
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_GOOD, FALSE);
                WaitFrames(60 * 4);
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_GOURMET);
                SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_DeliciousYouCouldBecomeAProfessional);
                CloseTalkWindow();
                HideEntityEmote(ENTITY_GOURMET);
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                break;
            case FESTIVAL_COOKING_DISH_RATING_GOOD:
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
                WaitFrames(60);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_GOURMET);
                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_ThisIsTrulyHomemadeVeryGood);
                CloseTalkWindow();
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                break;
            case FESTIVAL_COOKING_DISH_RATING_FAIR:
                ChangeMap(MAP_MOTHERS_HILL_SUMMIT_SNOW, X(236), Y(326));
                PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
                SetEntityPosition(ENTITY_GOURMET, X(236), Y(326), FACING_DOWN);
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_THINKING, TRUE);
                WaitFrames(60);
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_GOURMET);
                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_MmmmSomethingIsMissingWhatCould);
                CloseTalkWindow();
                HideEntityEmote(ENTITY_GOURMET);
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                break;
            case FESTIVAL_COOKING_DISH_RATING_POOR:
                ChangeMap(MAP_MOTHERS_HILL_SUMMIT_WINTER, X(236), Y(326));
                PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
                SetEntityPosition(ENTITY_GOURMET, X(236), Y(326), FACING_DOWN);
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_BAD, FALSE);
                WaitFrames(60 * 4);
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_GOURMET);
                SetTalkPortrait(TALK_PORTRAIT_GOURMET_AFRAID);
                ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_AhIHaveNothingToSay);
                CloseTalkWindow();
                HideEntityEmote(ENTITY_GOURMET);
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                break;
            case FESTIVAL_COOKING_DISH_RATING_INELIGIBLE:
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
                WaitFrames(60);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_ANGRY, TRUE);
                WaitFrames(60);
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_GOURMET);
                SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_ThisIsAWrongThemeYoure);
                CloseTalkWindow();
                HideEntityEmote(ENTITY_GOURMET);
                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                break;
        }
        ChangeMap(MAP_ROSE_SQUARE, X(220), Y(142));
        PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
        SetEntityPosition(ENTITY_THOMAS, X(180), Y(102), FACING_DOWN);
        SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
        SetEntityPosition(ENTITY_GOURMET, X(287), Y(130), FACING_DOWN);
        SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
        SetEntityPosition(ENTITY_PLAYER, X(287), Y(174), FACING_UP);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        WaitFrames(60);
        SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
        MoveEntityXTo(ENTITY_PLAYER, X(372), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_PLAYER);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_NORMAL);
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        ShowTalkMessage(gText_FestivalEvent_CookingFestival_Judging_MrGourmetHasTastedEverythingNow);
        CloseTalkWindow();
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        RemoveEventIcon(EVENT_ICON_SLOT_0);
        RemoveEventIcon(EVENT_ICON_SLOT_1);
        RemoveEventIcon(EVENT_ICON_SLOT_2);
        RemoveEventIcon(EVENT_ICON_SLOT_3);
        RemoveEventIcon(EVENT_ICON_SLOT_4);
        RemoveEventIcon(EVENT_ICON_SLOT_5);
        SetGameTime(18, 0);
        JumpToScript(EventScript_1209_FestivalEvent_CookingFestival_Results);
    }
}
