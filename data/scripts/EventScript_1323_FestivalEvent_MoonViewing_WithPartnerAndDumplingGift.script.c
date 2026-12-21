#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1323_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift.h"

void EventScript_1323_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift(void)
{
    int unused_0, var_1, var_2, var_3, var_4, var_5, var_6, var_7, var_8, var_9, var_10, var_11;
    switch (VarGet(VAR_FESTIVAL_MOON_VIEWING_PARTNER_INDEX))
    {
        case FESTIVAL_MOON_VIEWING_PARTNER_RICK:
            var_2 = ENTITY_RICK;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_CLIFF:
            var_2 = ENTITY_CLIFF;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_KAI:
            var_2 = ENTITY_KAI;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_GRAY:
            var_2 = ENTITY_GRAY;
            break;
        case FESTIVAL_MOON_VIEWING_PARTNER_DOCTOR:
            var_2 = ENTITY_DOCTOR;
            break;
    }
    switch (var_2)
    {
        case ENTITY_RICK:
            var_4 = TALK_PORTRAIT_RICK_HAPPY;
            var_5 = 2;
            var_6 = 3;
            var_7 = 4;
            var_9 = 6;
            var_10 = TALK_PORTRAIT_RICK_NORMAL;
            break;
        case ENTITY_CLIFF:
            var_4 = TALK_PORTRAIT_CLIFF_HAPPY;
            var_5 = 25;
            var_6 = 26;
            var_7 = 27;
            var_8 = 28;
            var_9 = 29;
            var_10 = TALK_PORTRAIT_CLIFF_NORMAL;
            break;
        case ENTITY_KAI:
            var_4 = TALK_PORTRAIT_KAI_HAPPY;
            var_5 = 155;
            var_6 = 156;
            var_7 = 157;
            var_9 = 159;
            var_10 = TALK_PORTRAIT_KAI_NORMAL;
            break;
        case ENTITY_GRAY:
            var_4 = TALK_PORTRAIT_GRAY_HAPPY;
            var_5 = 162;
            var_6 = 163;
            var_7 = 164;
            var_8 = 165;
            var_9 = 167;
            var_10 = TALK_PORTRAIT_GRAY_NORMAL;
            break;
        case ENTITY_DOCTOR:
            var_4 = TALK_PORTRAIT_DOCTOR_HAPPY;
            var_5 = 37;
            var_6 = 38;
            var_7 = 39;
            var_9 = 41;
            var_10 = TALK_PORTRAIT_DOCTOR_NORMAL;
            break;
    }
    switch (var_2)
    {
        case ENTITY_RICK:
            var_3 = ANIMATION_RICK_IDLE;
            break;
        case ENTITY_CLIFF:
            var_3 = ANIMATION_CLIFF_IDLE;
            break;
        case ENTITY_KAI:
            var_3 = ANIMATION_KAI_IDLE;
            break;
        case ENTITY_GRAY:
            var_3 = ANIMATION_GRAY_IDLE;
            break;
        case ENTITY_DOCTOR:
            var_3 = ANIMATION_DOCTOR_IDLE;
            break;
    }
    ChangeMap(MAP_MOTHERS_HILL_SUMMIT, X(238), Y(244));
    PlayBGM(AUDIO_START_WEAK, AUDIO_AMBIENCE_NIGHT);
    SetEntityPosition(ENTITY_PLAYER, X(230), Y(244), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(var_2, X(254), Y(244), FACING_UP);
    SetEntityAnimation(var_2, var_3);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(60 * 3);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    SetEntityFacing(var_2, FACING_LEFT);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(var_10);
    SetTalkNameplateCharacter(var_2);
    ShowTalkHeartIndicator(var_2);
    switch (var_2)
    {
        case ENTITY_RICK:
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_HowBeautiful);
            break;
        case ENTITY_CLIFF:
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_ItsPretty);
            break;
        case ENTITY_KAI:
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_ItsBreathtaking);
            break;
        case ENTITY_GRAY:
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_ItsAwesome);
            break;
        case ENTITY_DOCTOR:
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_TheMoonLooksBeautiful);
            break;
    }
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    SetEntityFacing(var_2, FACING_UP);
    WaitFrames(30);
    PanCameraTo(X(240), Y(128), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    WaitForCameraMovement();
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkNameplateCharacter(var_2);
    ShowTalkHeartIndicator(var_2);
    switch (var_2)
    {
        case ENTITY_RICK:
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_TheMoonSeemsSoCloseThis);
            break;
        case ENTITY_CLIFF:
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_IWonderManyPeopleInThe);
            break;
        case ENTITY_KAI:
            SetTalkPortrait(TALK_PORTRAIT_KAI_BLUSHING);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_ItsHugeSomePeopleSayYou);
            break;
        case ENTITY_GRAY:
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_TheFullMoonIsTheBest);
            break;
        case ENTITY_DOCTOR:
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_MysteriousItDoesntLookTheSame);
            break;
    }
    CloseTalkWindow();
    WaitFrames(60);
    PanCameraTo(X(238), Y(244), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    WaitForCameraMovement();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        if (FindFoodInRucksack(ITEM_FOOD_MOON_DUMPLINGS) == NEG(-RUCKSACK_SLOT_NOT_FOUND))
        {
            var_1 = MOON_DUMPLING_GIFT_UNAVAILABLE;
        }
        else
        {
            var_1 = MOON_DUMPLING_GIFT_FROM_RUCKSACK;
        }
    }
    else
    {
        if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_FOOD)
        {
            if (GetPlayerHeldFoodId() == ITEM_FOOD_MOON_DUMPLINGS)
            {
                var_1 = MOON_DUMPLING_GIFT_FROM_HELD_ITEM;
            }
            else
            {
                var_1 = MOON_DUMPLING_GIFT_UNAVAILABLE;
            }
        }
        else
        {
            var_1 = MOON_DUMPLING_GIFT_UNAVAILABLE;
        }
    }
    if (var_1 != MOON_DUMPLING_GIFT_UNAVAILABLE)
    {
        AddMarriageCandidateLove(var_2, 1000);
        SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
        SetEntityFacing(var_2, FACING_LEFT);
        WaitFrames(60);
        if (var_1 == MOON_DUMPLING_GIFT_FROM_RUCKSACK)
        {
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
            SetPlayerHeldFood(ITEM_FOOD_MOON_DUMPLINGS);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
            WaitFrames(60);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_THROW_ITEM);
            UsePlayerHeldItem();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
            var_11 = FindFoodInRucksack(ITEM_FOOD_MOON_DUMPLINGS);
            if (var_11 != NEG(-RUCKSACK_SLOT_NOT_FOUND))
            {
                ClearRucksackItemSlot(var_11);
            }
        }
        if (var_1 == MOON_DUMPLING_GIFT_FROM_HELD_ITEM)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_THROW_ITEM);
            UsePlayerHeldItem();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        }
        WaitFrames(30);
        OpenTalkWindow();
        SetTalkPortrait(var_4);
        SetTalkNameplateCharacter(var_2);
        ShowTalkHeartIndicator(var_2);
        switch (var_2)
        {
            case ENTITY_RICK:
                ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_WowMoonDumplingsForMeYeah);
                break;
            case ENTITY_CLIFF:
                ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_MoonDumplingsYouMadeThemFor);
                break;
            case ENTITY_KAI:
                ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_HuhForMeIWasWondering);
                break;
            case ENTITY_GRAY:
                ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_HuhMoonDumplingsYouMadeThem);
                break;
            case ENTITY_DOCTOR:
                ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_DoctorReceivesMoonDumplings);
                break;
        }
        CloseTalkWindow();
    }
    WaitFrames(60);
    SetEntityFacing(var_2, FACING_UP);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkNameplateCharacter(var_2);
    ShowTalkHeartIndicator(var_2);
    switch (var_2)
    {
        case ENTITY_RICK:
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_MyDadAndMomMustHave);
            break;
        case ENTITY_CLIFF:
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_TheMoonMakesMeFeelStrange);
            break;
        case ENTITY_KAI:
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_TheMoonIsBeautifulButSo);
            break;
        case ENTITY_GRAY:
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_ItsNiceToTakeABreak);
            break;
        case ENTITY_DOCTOR:
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_IDontGetTiredOfThis);
            break;
    }
    CloseTalkWindow();
    PanCameraTo(X(240), Y(128), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
    WaitForCameraMovement();
    WaitFrames(60 * 3);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_MoonViewing_WithPartnerAndDumplingGift_StayedUpTooLateNotGood);
    CloseTalkWindow();
    DisableScriptedNpcControl();
    ClearEntityEventScript(var_2);
    VarSet(VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
