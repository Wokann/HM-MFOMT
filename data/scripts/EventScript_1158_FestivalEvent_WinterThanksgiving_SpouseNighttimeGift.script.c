#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1158_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift.h"

void EventScript_1158_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift(void)
{
    PlayBGM(AUDIO_START_WEAK, AUDIO_AMBIENCE_NIGHT);
    if (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL) == FARMHOUSE_UPGRADE_ORIGINAL)
    {
        ChangeMap(MAP_FARMHOUSE, X(200), Y(48));
        SetEntityPosition(ENTITY_PLAYER, X(200), Y(NEG(46)), FACING_DOWN);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SLEEPING_IN_BED);
    }
    else
    {
        if (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL) == FARMHOUSE_UPGRADE_FIRST_EXTENSION)
        {
            ChangeMap(MAP_FARMHOUSE, X(320), Y(48));
            SetEntityPosition(ENTITY_PLAYER, X(320), Y(NEG(46)), FACING_DOWN);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SLEEPING_IN_BED);
        }
        else
        {
            if (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL) == FARMHOUSE_UPGRADE_SECOND_EXTENSION)
            {
                ChangeMap(MAP_FARMHOUSE, X(384), Y(48));
                SetEntityPosition(ENTITY_PLAYER, X(384), Y(NEG(46)), FACING_DOWN);
                SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SLEEPING_IN_BED);
            }
        }
    }
    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_RICK, X(440), Y(NEG(48)), FACING_DOWN);
        SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IN_BED);
    }
    else
    {
        if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetEntityPosition(ENTITY_KAI, X(440), Y(NEG(48)), FACING_DOWN);
            SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IN_BED);
        }
        else
        {
            if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
                SetEntityPosition(ENTITY_CLIFF, X(440), Y(NEG(48)), FACING_DOWN);
                SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IN_BED);
            }
            else
            {
                if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                {
                    SetEntityPosition(ENTITY_GRAY, X(440), Y(NEG(48)), FACING_DOWN);
                    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IN_BED);
                }
                else
                {
                    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                    {
                        SetEntityPosition(ENTITY_DOCTOR, X(440), Y(NEG(48)), FACING_DOWN);
                        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IN_BED);
                    }
                    else
                    {
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            SetEntityPosition(ENTITY_WON, X(440), Y(NEG(48)), FACING_DOWN);
                            SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IN_BED);
                        }
                        else
                        {
                            if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                            {
                                SetEntityPosition(ENTITY_GOURMET, X(440), Y(NEG(48)), FACING_DOWN);
                                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IN_BED);
                            }
                        }
                    }
                }
            }
        }
    }
    if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        SetEntityPosition(ENTITY_CHILD, X(416), Y(NEG(48)), FACING_DOWN);
        if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
        {
            SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_SLEEPING);
        }
        else
        {
            SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_INFANT_SLEEPING);
        }
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    VarSet(VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    WaitFrames(60 * 2);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        MarkNpcSpokenTo(ENTITY_RICK);
        SetTalkNameplateCharacter(ENTITY_RICK);
        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_RickRustling);
        CloseTalkWindow();
        if (GetFirstFreeRucksackItemSlot() == NEG(-RUCKSACK_SLOT_NOT_FOUND))
        {
            OpenTalkWindow();
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_RickRucksackFull);
            CloseTalkWindow();
        }
        else
        {
            OpenTalkWindow();
            SetTalkNameplateCharacter(ENTITY_RICK);
            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_RickLeavesGift);
            CloseTalkWindow();
            if (GetMarriageCandidateLove(ENTITY_RICK) >= LOVE_HEART_YELLOW_MIN)
            {
                AddFoodToRucksack(ITEM_FOOD_CHOCOLATE_COOKIES, 1);
            }
            else
            {
                if (GetMarriageCandidateLove(ENTITY_RICK) < LOVE_HEART_YELLOW_MIN)
                {
                    AddFoodToRucksack(ITEM_FOOD_COOKIES, 1);
                }
            }
            AddMarriageCandidateLove(ENTITY_RICK, 1000);
        }
    }
    else
    {
        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            MarkNpcSpokenTo(ENTITY_GRAY);
            SetTalkNameplateCharacter(ENTITY_GRAY);
            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_GrayRustling);
            CloseTalkWindow();
            if (GetFirstFreeRucksackItemSlot() == NEG(-RUCKSACK_SLOT_NOT_FOUND))
            {
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_GRAY);
                ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_GrayRucksackFull);
                CloseTalkWindow();
            }
            else
            {
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_GRAY);
                ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_GrayLeavesGift);
                CloseTalkWindow();
                if (GetMarriageCandidateLove(ENTITY_GRAY) >= LOVE_HEART_YELLOW_MIN)
                {
                    AddFoodToRucksack(ITEM_FOOD_CHOCOLATE_COOKIES, 1);
                }
                else
                {
                    if (GetMarriageCandidateLove(ENTITY_GRAY) < LOVE_HEART_YELLOW_MIN)
                    {
                        AddFoodToRucksack(ITEM_FOOD_COOKIES, 1);
                    }
                }
                AddMarriageCandidateLove(ENTITY_GRAY, 1000);
            }
        }
        else
        {
            if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
                MarkNpcSpokenTo(ENTITY_CLIFF);
                SetTalkNameplateCharacter(ENTITY_CLIFF);
                ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_CliffRustling);
                CloseTalkWindow();
                if (GetFirstFreeRucksackItemSlot() == NEG(-RUCKSACK_SLOT_NOT_FOUND))
                {
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_CliffRucksackFull);
                    CloseTalkWindow();
                }
                else
                {
                    OpenTalkWindow();
                    SetTalkNameplateCharacter(ENTITY_CLIFF);
                    ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_CliffLeavesGift);
                    CloseTalkWindow();
                    if (GetMarriageCandidateLove(ENTITY_CLIFF) >= LOVE_HEART_YELLOW_MIN)
                    {
                        AddFoodToRucksack(ITEM_FOOD_CHOCOLATE_COOKIES, 1);
                    }
                    else
                    {
                        if (GetMarriageCandidateLove(ENTITY_CLIFF) < LOVE_HEART_YELLOW_MIN)
                        {
                            AddFoodToRucksack(ITEM_FOOD_COOKIES, 1);
                        }
                    }
                    AddMarriageCandidateLove(ENTITY_CLIFF, 1000);
                }
            }
            else
            {
                if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                {
                    MarkNpcSpokenTo(ENTITY_KAI);
                    SetTalkNameplateCharacter(ENTITY_KAI);
                    ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_KaiFindsPlayerSleeping);
                    CloseTalkWindow();
                    if (GetFirstFreeRucksackItemSlot() == NEG(-RUCKSACK_SLOT_NOT_FOUND))
                    {
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_KAI);
                        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_KaiRucksackFull);
                        CloseTalkWindow();
                    }
                    else
                    {
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_KAI);
                        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_KaiLeavesGift);
                        CloseTalkWindow();
                        if (GetMarriageCandidateLove(ENTITY_KAI) >= LOVE_HEART_YELLOW_MIN)
                        {
                            AddFoodToRucksack(ITEM_FOOD_CHOCOLATE_COOKIES, 1);
                        }
                        else
                        {
                            if (GetMarriageCandidateLove(ENTITY_KAI) < LOVE_HEART_YELLOW_MIN)
                            {
                                AddFoodToRucksack(ITEM_FOOD_COOKIES, 1);
                            }
                        }
                        AddMarriageCandidateLove(ENTITY_KAI, 1000);
                    }
                }
                else
                {
                    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                    {
                        MarkNpcSpokenTo(ENTITY_DOCTOR);
                        SetTalkNameplateCharacter(ENTITY_DOCTOR);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_DoctorRustling);
#elif defined(REGION_US)
                        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_GrayRustling);
#endif
                        CloseTalkWindow();
                        if (GetFirstFreeRucksackItemSlot() == NEG(-RUCKSACK_SLOT_NOT_FOUND))
                        {
                            OpenTalkWindow();
                            SetTalkNameplateCharacter(ENTITY_DOCTOR);
                            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_DoctorRucksackFull);
                            CloseTalkWindow();
                        }
                        else
                        {
                            OpenTalkWindow();
                            SetTalkNameplateCharacter(ENTITY_DOCTOR);
                            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_DoctorLeavesGift);
                            CloseTalkWindow();
                            if (GetMarriageCandidateLove(ENTITY_DOCTOR) >= LOVE_HEART_YELLOW_MIN)
                            {
                                AddFoodToRucksack(ITEM_FOOD_CHOCOLATE_COOKIES, 1);
                            }
                            else
                            {
                                if (GetMarriageCandidateLove(ENTITY_DOCTOR) < LOVE_HEART_YELLOW_MIN)
                                {
                                    AddFoodToRucksack(ITEM_FOOD_COOKIES, 1);
                                }
                            }
                            AddMarriageCandidateLove(ENTITY_DOCTOR, 1000);
                        }
                    }
                    else
                    {
                        if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            MarkNpcSpokenTo(ENTITY_KAPPA);
                            SetTalkNameplateCharacter(ENTITY_KAPPA);
                            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_KappaFindsPlayerSleeping);
                            CloseTalkWindow();
                            if (GetFirstFreeRucksackItemSlot() == NEG(-RUCKSACK_SLOT_NOT_FOUND))
                            {
                                OpenTalkWindow();
                                SetTalkNameplateCharacter(ENTITY_KAPPA);
                                ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_KappaRucksackFull);
                                CloseTalkWindow();
                            }
                            else
                            {
                                OpenTalkWindow();
                                SetTalkNameplateCharacter(ENTITY_KAPPA);
                                ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_KappaLeavesCucumber);
                                CloseTalkWindow();
                                if (GetMarriageCandidateLove(ENTITY_KAPPA) >= LOVE_HEART_YELLOW_MIN)
                                {
                                    AddFoodToRucksack(ITEM_FOOD_CUCUMBER, 1);
                                }
                                else
                                {
                                    if (GetMarriageCandidateLove(ENTITY_KAPPA) < LOVE_HEART_YELLOW_MIN)
                                    {
                                        AddFoodToRucksack(ITEM_FOOD_CUCUMBER, 1);
                                    }
                                }
                                AddMarriageCandidateLove(ENTITY_KAPPA, 1000);
                            }
                        }
                        else
                        {
                            if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                            {
                                MarkNpcSpokenTo(ENTITY_WON);
                                SetTalkNameplateCharacter(ENTITY_WON);
                                ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_WonFindsPlayerSleeping);
                                CloseTalkWindow();
                                if (GetFirstFreeRucksackItemSlot() == NEG(-RUCKSACK_SLOT_NOT_FOUND))
                                {
                                    OpenTalkWindow();
                                    SetTalkNameplateCharacter(ENTITY_WON);
                                    ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_WonRucksackFull);
                                    CloseTalkWindow();
                                }
                                else
                                {
                                    OpenTalkWindow();
                                    SetTalkNameplateCharacter(ENTITY_WON);
                                    ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_WonLeavesGift);
                                    CloseTalkWindow();
                                    if (GetMarriageCandidateLove(ENTITY_WON) >= LOVE_HEART_YELLOW_MIN)
                                    {
                                        AddFoodToRucksack(ITEM_FOOD_CHOCOLATE_COOKIES, 1);
                                    }
                                    else
                                    {
                                        if (GetMarriageCandidateLove(ENTITY_WON) < LOVE_HEART_YELLOW_MIN)
                                        {
                                            AddFoodToRucksack(ITEM_FOOD_COOKIES, 1);
                                        }
                                    }
                                    AddMarriageCandidateLove(ENTITY_WON, 1000);
                                }
                            }
                            else
                            {
                                if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                                {
                                    MarkNpcSpokenTo(ENTITY_GOURMET);
                                    SetTalkNameplateCharacter(ENTITY_GOURMET);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                    ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_GourmetFindsPlayerSleeping);
#elif defined(REGION_US)
                                    ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_WonFindsPlayerSleeping);
#endif
                                    CloseTalkWindow();
                                    if (GetFirstFreeRucksackItemSlot() == NEG(-RUCKSACK_SLOT_NOT_FOUND))
                                    {
                                        OpenTalkWindow();
                                        SetTalkNameplateCharacter(ENTITY_GOURMET);
                                        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_GourmetRucksackFull);
                                        CloseTalkWindow();
                                    }
                                    else
                                    {
                                        OpenTalkWindow();
                                        SetTalkNameplateCharacter(ENTITY_GOURMET);
                                        ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_GourmetLeavesGift);
                                        CloseTalkWindow();
                                        if (GetMarriageCandidateLove(ENTITY_GOURMET) >= LOVE_HEART_YELLOW_MIN)
                                        {
                                            AddFoodToRucksack(ITEM_FOOD_CHOCOLATE_COOKIES, 1);
                                        }
                                        else
                                        {
                                            if (GetMarriageCandidateLove(ENTITY_GOURMET) < LOVE_HEART_YELLOW_MIN)
                                            {
                                                AddFoodToRucksack(ITEM_FOOD_COOKIES, 1);
                                            }
                                        }
                                        AddMarriageCandidateLove(ENTITY_GOURMET, 1000);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == FALSE)
    {
        VarSet(VAR_WINTER_THANKSGIVING_RING_OBTAINED, TRUE);
        if (VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == TRUE && VarGet(VAR_TEN_MILLION_STEPS_RING_OBTAINED) == TRUE && VarGet(VAR_BIRTHDAY_RING_OBTAINED) == TRUE && VarGet(VAR_WEDDING_RING_OBTAINED) == TRUE && VarGet(VAR_MAILBOX_RING_OBTAINED) == TRUE && VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == TRUE && VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == TRUE && VarGet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE) != TRUE)
        {
            FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
            OpenTalkWindow();
            SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
            SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_WinterThanksgiving_SpouseNighttimeGift_AllSevenRingsCollected);
            CloseTalkWindow();
            MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
            VarSet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, TRUE);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
        }
    }
    VarSet(VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
