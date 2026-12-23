#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0804_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe.h"

void EventScript_0804_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe(void)
{
    VarSet(VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    MoveEntityOffMap(ENTITY_KAI);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_KAI, X(112), Y(88), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    PanCameraTo(X(132), Y(88), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(144), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    MoveEntityXTo(ENTITY_PLAYER, X(136), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    MoveEntityYTo(ENTITY_PLAYER, Y(88), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    MoveEntityXTo(ENTITY_PLAYER, X(132), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_KAI, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_KAI);
    }
    if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiSpouseGreetsPlayerByNickname);
    }
    else
    {
        ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiGreetsPlayerByName);
    }
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(30);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_KAI);
    }
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiNotesCafeIsUsuallyEmpty);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_AFRAID, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_KAI);
    }
#if defined(BUGFIX) || defined(REGION_JP)
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiAcceptsLowCustomerCount);
#elif defined(REGION_US)
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiAcceptsLowCustomerCountAndDefendsCooking);
#endif
    SetTalkPortrait(TALK_PORTRAIT_KAI_AFRAID);
#if defined(BUGFIX) || defined(REGION_JP)
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiSaysHisCookingTastesFine);
#endif
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_PopuriCallsKai);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_KAI, FACING_DOWN);
    MoveEntityYTo(ENTITY_KAI, Y(84), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    ShowEntityEmote(ENTITY_KAI, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    MoveEntityYTo(ENTITY_KAI, Y(88), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityPosition(ENTITY_POPURI, X(112), Y(200), FACING_UP);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_WALK);
    MoveEntityYTo(ENTITY_POPURI, Y(128), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_POPURI);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiAsksWhyPopuriCame);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_PopuriSaysSheBroughtCustomers);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_KAI, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiReactsToCustomers);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_POPURI, FACING_DOWN);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_PopuriInvitesTheCustomersInside);
    CloseTalkWindow();
    SetEntityPosition(ENTITY_BARLEY, X(128), Y(200), FACING_UP);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
    SetEntityPosition(ENTITY_CARTER, X(112), Y(220), FACING_UP);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_WALK);
    SetEntityPosition(ENTITY_HARRIS, X(128), Y(220), FACING_UP);
    SetEntityAnimation(ENTITY_HARRIS, ANIMATION_HARRIS_WALK);
    MoveEntityYTo(ENTITY_BARLEY, Y(136), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_CARTER, Y(156), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_HARRIS, Y(156), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    SetEntityFacing(ENTITY_BARLEY, FACING_RIGHT);
    SetEntityFacing(ENTITY_CARTER, FACING_LEFT);
    SetEntityFacing(ENTITY_HARRIS, FACING_RIGHT);
    MoveEntityXTo(ENTITY_BARLEY, X(192), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityXTo(ENTITY_CARTER, X(80), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityXTo(ENTITY_HARRIS, X(160), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_CARTER);
    SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
    SetEntityAnimation(ENTITY_HARRIS, ANIMATION_HARRIS_IDLE);
    WaitForEntityMovement(ENTITY_BARLEY);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    SetEntityFacing(ENTITY_BARLEY, FACING_DOWN);
    SetEntityFacing(ENTITY_POPURI, FACING_UP);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_PopuriSaysMoreCustomersAreComing);
    CloseTalkWindow();
    SetEntityPosition(ENTITY_GOURMET, X(128), Y(200), FACING_UP);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_WALK);
    SetEntityPosition(ENTITY_THOMAS, X(112), Y(200), FACING_UP);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_WALK);
    MoveEntityYTo(ENTITY_GOURMET, Y(156), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    MoveEntityYTo(ENTITY_THOMAS, Y(156), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_THOMAS);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    ShowEntityEmote(ENTITY_KAI, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiSaysPopuriInvitedTooManyCustomers);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_KAI, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_BLUSHING);
    SetTalkNameplateCharacter(ENTITY_KAI);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_KAI);
    }
    if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiSpouseRequestsHelpByNickname);
    }
    else
    {
        ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiAsksPlayerToHelpCook);
    }
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(30);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_PLAYER, X(112), Y(88), FACING_DOWN);
    SetEntityPosition(ENTITY_KAI, X(32), Y(80), FACING_UP);
    SetEntityPosition(ENTITY_GOURMET, X(192), Y(64), FACING_DOWN);
    SetEntityPosition(ENTITY_THOMAS, X(48), Y(136), FACING_DOWN);
    SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_TASTE_FOOD);
    SetEntityAnimation(ENTITY_THOMAS, ANIMATION_THOMAS_IDLE);
    ShowEntityEmote(ENTITY_GOURMET, ENTITY_EMOTE_GOOD, TRUE);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(184), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_TURBOJOLT));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(200), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_BAKED_CORN));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_THOMAS);
    MoveEntityOffMap(ENTITY_BARLEY);
    MoveEntityOffMap(ENTITY_CARTER);
    MoveEntityOffMap(ENTITY_HARRIS);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    SetEntityPosition(ENTITY_PLAYER, X(192), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_KAI, X(32), Y(80), FACING_UP);
    SetEntityPosition(ENTITY_POPURI, X(104), Y(72), FACING_UP);
    SetEntityPosition(ENTITY_RICK, X(40), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_LILLIA, X(60), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_ZACK, X(80), Y(152), FACING_LEFT);
    SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    SetEntityAnimation(ENTITY_LILLIA, ANIMATION_LILLIA_IDLE);
    SetEntityAnimation(ENTITY_ZACK, ANIMATION_ZACK_IDLE);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(184), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_TURBOJOLT));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(200), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_PIZZA));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(120);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_RICK);
    MoveEntityOffMap(ENTITY_LILLIA);
    MoveEntityOffMap(ENTITY_ZACK);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    SetEntityPosition(ENTITY_PLAYER, X(32), Y(128), FACING_UP);
    SetEntityPosition(ENTITY_KAI, X(32), Y(80), FACING_UP);
    SetEntityPosition(ENTITY_POPURI, X(108), Y(88), FACING_DOWN);
    SetEntityPosition(ENTITY_DOCTOR, X(80), Y(160), FACING_LEFT);
    SetEntityPosition(ENTITY_ELLEN, X(48), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_ELLI, X(16), Y(160), FACING_RIGHT);
    SetEntityPosition(ENTITY_STU, X(108), Y(128), FACING_UP);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_MOVE_ANIMAL);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    SetEntityAnimation(ENTITY_ELLEN, ANIMATION_ELLEN_IDLE);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityAnimation(ENTITY_STU, ANIMATION_STU_IDLE);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(184), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_TURBOJOLT));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(200), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_PIZZA));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(120);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_DOCTOR);
    MoveEntityOffMap(ENTITY_ELLEN);
    MoveEntityOffMap(ENTITY_ELLI);
    MoveEntityOffMap(ENTITY_STU);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    SetEntityPosition(ENTITY_PLAYER, X(76), Y(80), FACING_UP);
    SetEntityPosition(ENTITY_KAI, X(32), Y(80), FACING_UP);
    SetEntityPosition(ENTITY_POPURI, X(108), Y(88), FACING_DOWN);
    SetEntityPosition(ENTITY_JEFF, X(80), Y(160), FACING_LEFT);
    SetEntityPosition(ENTITY_KAREN, X(48), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_SASHA, X(16), Y(160), FACING_RIGHT);
    SetEntityPosition(ENTITY_WON, X(192), Y(136), FACING_DOWN);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_USE_MILKER);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    SetEntityAnimation(ENTITY_KAREN, ANIMATION_KAREN_IDLE);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(184), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_TURBOJOLT));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(200), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_BAKED_CORN));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(120);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_JEFF);
    MoveEntityOffMap(ENTITY_KAREN);
    MoveEntityOffMap(ENTITY_SASHA);
    MoveEntityOffMap(ENTITY_WON);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    SetEntityPosition(ENTITY_PLAYER, X(16), Y(80), FACING_UP);
    SetEntityPosition(ENTITY_KAI, X(32), Y(80), FACING_UP);
    SetEntityPosition(ENTITY_POPURI, X(108), Y(88), FACING_DOWN);
    SetEntityPosition(ENTITY_DOUG, X(80), Y(160), FACING_LEFT);
    SetEntityPosition(ENTITY_ANN, X(48), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_VAN, X(192), Y(136), FACING_DOWN);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_USE_SHEEP_MIRACLE_POTION);
    SetEntityAnimation(ENTITY_DOUG, ANIMATION_DOUG_IDLE);
    SetEntityAnimation(ENTITY_ANN, ANIMATION_ANN_IDLE);
    SetEntityAnimation(ENTITY_VAN, ANIMATION_VAN_IDLE);
    if (VarGet(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB) == TRUE)
    {
        SetEntityPosition(ENTITY_CLIFF, X(16), Y(160), FACING_RIGHT);
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(120);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_DOUG);
    MoveEntityOffMap(ENTITY_ANN);
    MoveEntityOffMap(ENTITY_CLIFF);
    MoveEntityOffMap(ENTITY_VAN);
    SetEntityPosition(ENTITY_PLAYER, X(168), Y(112), FACING_DOWN);
    SetEntityPosition(ENTITY_KAI, X(32), Y(80), FACING_UP);
    SetEntityPosition(ENTITY_POPURI, X(168), Y(136), FACING_RIGHT);
    SetEntityPosition(ENTITY_BASIL, X(80), Y(160), FACING_LEFT);
    SetEntityPosition(ENTITY_MARY, X(48), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_ANNA, X(16), Y(160), FACING_RIGHT);
    SetEntityPosition(ENTITY_LOU_OR_RUBY, X(192), Y(136), FACING_DOWN);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    SetEntityAnimation(ENTITY_BASIL, ANIMATION_BASIL_IDLE);
    SetEntityAnimation(ENTITY_MARY, ANIMATION_MARY_IDLE);
    SetEntityAnimation(ENTITY_ANNA, ANIMATION_ANNA_IDLE);
    SetEntityAnimation(ENTITY_LOU_OR_RUBY, ANIMATION_LOU_OR_RUBY_IDLE);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(184), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_TURBOJOLT));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(200), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_PIZZA));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(120);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_BASIL);
    MoveEntityOffMap(ENTITY_MARY);
    MoveEntityOffMap(ENTITY_ANNA);
    MoveEntityOffMap(ENTITY_LOU_OR_RUBY);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    SetEntityPosition(ENTITY_PLAYER, X(160), Y(152), FACING_RIGHT);
    SetEntityPosition(ENTITY_KAI, X(32), Y(80), FACING_UP);
    SetEntityPosition(ENTITY_POPURI, X(16), Y(168), FACING_DOWN);
    SetEntityPosition(ENTITY_DUKE, X(80), Y(160), FACING_LEFT);
    SetEntityPosition(ENTITY_MANNA, X(48), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_GOTZ, X(204), Y(136), FACING_LEFT);
    SetEntityPosition(ENTITY_MAY, X(184), Y(136), FACING_DOWN);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_USE_MILKER);
    SetEntityAnimation(ENTITY_DUKE, ANIMATION_DUKE_IDLE);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    SetEntityAnimation(ENTITY_GOTZ, ANIMATION_GOTZ_IDLE);
    SetEntityAnimation(ENTITY_MAY, ANIMATION_MAY_IDLE);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(184), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_TURBOJOLT));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(200), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_BAKED_CORN));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(120);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_DUKE);
    MoveEntityOffMap(ENTITY_MANNA);
    MoveEntityOffMap(ENTITY_GOTZ);
    MoveEntityOffMap(ENTITY_MAY);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    SetEntityPosition(ENTITY_PLAYER, X(172), Y(136), FACING_RIGHT);
    SetEntityPosition(ENTITY_KAI, X(32), Y(80), FACING_UP);
    SetEntityPosition(ENTITY_POPURI, X(16), Y(168), FACING_DOWN);
    SetEntityPosition(ENTITY_GRAY, X(80), Y(160), FACING_LEFT);
    SetEntityPosition(ENTITY_SAIBARA, X(48), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_KAPPA, X(192), Y(136), FACING_DOWN);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    SetEntityAnimation(ENTITY_SAIBARA, ANIMATION_SAIBARA_IDLE);
    SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
    CreateEventIcon(EVENT_ICON_SLOT_0, X(184), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_TURBOJOLT));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(200), Y(80), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_PIZZA));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(120);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_GRAY);
    MoveEntityOffMap(ENTITY_SAIBARA);
    MoveEntityOffMap(ENTITY_KAPPA);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    SetEntityPosition(ENTITY_PLAYER, X(152), Y(128), FACING_DOWN);
    SetEntityPosition(ENTITY_KAI, X(32), Y(80), FACING_UP);
    SetEntityPosition(ENTITY_POPURI, X(16), Y(168), FACING_DOWN);
    SetEntityPosition(ENTITY_STAID, X(88), Y(128), FACING_UP);
    SetEntityPosition(ENTITY_NAPPY, X(224), Y(160), FACING_LEFT);
    SetEntityPosition(ENTITY_BOLD, X(112), Y(192), FACING_LEFT);
    SetEntityPosition(ENTITY_CHEF, X(32), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_AQUA, X(48), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_HOGGY, X(64), Y(136), FACING_DOWN);
    SetEntityPosition(ENTITY_TIMID, X(152), Y(144), FACING_LEFT);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_FISHING_ROD_CHARGE_STAGE_7);
    SetEntityAnimation(ENTITY_STAID, ANIMATION_STAID_IDLE);
    SetEntityAnimation(ENTITY_NAPPY, ANIMATION_NAPPY_IDLE);
    SetEntityAnimation(ENTITY_BOLD, ANIMATION_BOLD_IDLE);
    SetEntityAnimation(ENTITY_CHEF, ANIMATION_CHEF_IDLE);
    SetEntityAnimation(ENTITY_AQUA, ANIMATION_AQUA_SINGING);
    SetEntityAnimation(ENTITY_HOGGY, ANIMATION_HOGGY_IDLE);
    SetEntityAnimation(ENTITY_TIMID, ANIMATION_TIMID_SLEEPING);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(120);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_GRAY);
    MoveEntityOffMap(ENTITY_STAID);
    MoveEntityOffMap(ENTITY_NAPPY);
    MoveEntityOffMap(ENTITY_BOLD);
    MoveEntityOffMap(ENTITY_CHEF);
    MoveEntityOffMap(ENTITY_AQUA);
    MoveEntityOffMap(ENTITY_HOGGY);
    MoveEntityOffMap(ENTITY_TIMID);
    ChangeMap(MAP_KAI_RESTAURANT, X(124), Y(72));
    WaitFrames(30);
    SetEntityPosition(ENTITY_KAI, X(104), Y(72), FACING_DOWN);
    SetEntityPosition(ENTITY_POPURI, X(88), Y(88), FACING_RIGHT);
    SetEntityPosition(ENTITY_PLAYER, X(124), Y(72), FACING_DOWN);
    SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    SetEntityAnimation(ENTITY_POPURI, ANIMATION_POPURI_IDLE);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_SLOW);
    WaitFrames(30);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SWEAT);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiExhaustedAfterServingCrowd);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_POPURI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_POPURI);
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_PopuriApologizesForOverdoingFavor);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_KAI_AFRAID);
    SetTalkNameplateCharacter(ENTITY_KAI);
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiConcludesFewCustomersMayBeBetter);
    SetEntityFacing(ENTITY_KAI, FACING_RIGHT);
    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_KAI);
    }
    if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiSpouseThanksPlayerByNickname);
    }
    else
    {
        ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_KaiThanksPlayerForHelping);
    }
    CloseTalkWindow();
    AddNpcFriendship(ENTITY_KAI, 20);
    MarkNpcSpokenTo(ENTITY_KAI);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe_PlayerReturnsHomeExhausted);
    CloseTalkWindow();
    VarSet(VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
    return;
}
