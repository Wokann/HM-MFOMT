#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0352_NPCEvent_Spouse_BedtimeDialogue.h"

void EventScript_0352_NPCEvent_Spouse_BedtimeDialogue(void)
{
    int var_0, var_1, var_2, var_3;
    if (GetEntityMapId(ENTITY_RICK) == MAP_FARMHOUSE && X(GetEntityX(ENTITY_RICK)) == X(440) && Y(GetEntityY(ENTITY_RICK)) == Y(NEG(48)))
    {
        var_0 = ENTITY_RICK;
        var_1 = ANIMATION_RICK_IN_BED_AWAKE;
        var_2 = ANIMATION_RICK_SETTLE_IN_BED;
        var_3 = 2;
    }
    else
    {
        if (GetEntityMapId(ENTITY_KAI) == MAP_FARMHOUSE && X(GetEntityX(ENTITY_KAI)) == X(440) && Y(GetEntityY(ENTITY_KAI)) == Y(NEG(48)))
        {
            var_0 = ENTITY_KAI;
            var_1 = ANIMATION_KAI_IN_BED_AWAKE;
            var_2 = ANIMATION_KAI_SETTLE_IN_BED;
            var_3 = 26;
        }
        else
        {
            if (GetEntityMapId(ENTITY_CLIFF) == MAP_FARMHOUSE && X(GetEntityX(ENTITY_CLIFF)) == X(440) && Y(GetEntityY(ENTITY_CLIFF)) == Y(NEG(48)))
            {
                var_0 = ENTITY_CLIFF;
                var_1 = ANIMATION_CLIFF_IN_BED_AWAKE;
                var_2 = ANIMATION_CLIFF_SETTLE_IN_BED;
                var_3 = 23;
            }
            else
            {
                if (GetEntityMapId(ENTITY_GRAY) == MAP_FARMHOUSE && X(GetEntityX(ENTITY_GRAY)) == X(440) && Y(GetEntityY(ENTITY_GRAY)) == Y(NEG(48)))
                {
                    var_0 = ENTITY_GRAY;
                    var_1 = ANIMATION_GRAY_IN_BED_AWAKE;
                    var_2 = ANIMATION_GRAY_SETTLE_IN_BED;
                    var_3 = 7;
                }
                else
                {
                    if (GetEntityMapId(ENTITY_DOCTOR) == MAP_FARMHOUSE && X(GetEntityX(ENTITY_DOCTOR)) == X(440) && Y(GetEntityY(ENTITY_DOCTOR)) == Y(NEG(48)))
                    {
                        var_0 = ENTITY_DOCTOR;
                        var_1 = ANIMATION_DOCTOR_IN_BED_AWAKE;
                        var_2 = ANIMATION_DOCTOR_SETTLE_IN_BED;
                        var_3 = 20;
                    }
                    else
                    {
                        if (GetEntityMapId(ENTITY_WON) == MAP_FARMHOUSE && X(GetEntityX(ENTITY_WON)) == X(440) && Y(GetEntityY(ENTITY_WON)) == Y(NEG(48)))
                        {
                            var_0 = ENTITY_WON;
                            var_1 = ANIMATION_WON_IN_BED_AWAKE;
                            var_2 = ANIMATION_WON_SETTLE_IN_BED;
                            var_3 = 29;
                        }
                        else
                        {
                            if (GetEntityMapId(ENTITY_GOURMET) == MAP_FARMHOUSE && X(GetEntityX(ENTITY_GOURMET)) == X(440) && Y(GetEntityY(ENTITY_GOURMET)) == Y(NEG(48)))
                            {
                                var_0 = ENTITY_GOURMET;
                                var_1 = ANIMATION_GOURMET_IN_BED_AWAKE;
                                var_2 = ANIMATION_GOURMET_SETTLE_IN_BED;
                                var_3 = 30;
                            }
                            else
                            {
                                var_3 = 0;
                            }
                        }
                    }
                }
            }
        }
    }
    if (VarGet(VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS || VarGet(VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE) == EVENT_LIFECYCLE_IN_PROGRESS)
    {
        var_3 = 0;
    }
    if (VarGet(VAR_HOUR) < 6)
    {
        var_3 = 0;
    }
    else
    {
        if (var_3 != 0)
        {
            SetEntityAnimation(var_0, var_1);
            WaitFrames(15);
            OpenTalkWindow();
            ShowTalkHeartIndicator(var_0);
            SetTalkNameplateCharacter(var_0);
            if (GetMarriageCandidateLove(var_0) < LOVE_HEART_GREEN_MIN)
            {
                if (WasNpcSpokenToJustNow(var_0) == FALSE)
                {
                    switch (var_3)
                    {
                        case 2:
                            SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_SorryIDontFeelLikeTalking);
                            break;
                        case 26:
                            SetTalkPortrait(TALK_PORTRAIT_KAI_AFRAID);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_SorryImKindOfTiredToday);
                            break;
                        case 23:
                            SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_ImSleepy);
                            break;
                        case 7:
                            SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_ImGoingToBedSoPlease);
                            break;
                        case 20:
                            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_AFRAID);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_WillYouLetMeGoTo);
                            break;
                        case 29:
                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_WonBelow30000_FirstConversation);
#elif defined(REGION_US)
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_WonBelow30000_Cliff30000To39999_FirstConversation_Gray40000To49999_RepeatConversation);
#endif
                            break;
                        case 30:
                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_ImGoingToBedDontWake);
                            break;
                    }
                }
                else
                {
                    switch (var_3)
                    {
                        case 2:
                            SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_PleaseLetMeGoToBed);
                            break;
                        case 26:
                            SetTalkPortrait(TALK_PORTRAIT_KAI_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_ManWhatIsIt);
                            break;
                        case 23:
                            SetTalkPortrait(TALK_PORTRAIT_CLIFF_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_WhatDoYouWant);
                            break;
                        case 7:
                            SetTalkPortrait(TALK_PORTRAIT_GRAY_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_ImSleepyNow);
                            break;
                        case 20:
                            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_DontInterruptMySleep);
                            break;
                        case 29:
                            SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_WhatIsItWhatDoYou);
                            break;
                        case 30:
                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_ANGRY);
                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_SilentPause);
                            break;
                    }
                }
            }
            else
            {
                if (GetMarriageCandidateLove(var_0) < LOVE_HEART_YELLOW_MIN)
                {
                    if (WasNpcSpokenToJustNow(var_0) == FALSE)
                    {
                        switch (var_3)
                        {
                            case 2:
                                SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_IHaveToGoToBed);
                                break;
                            case 26:
                                SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_PhewImTiredLetsGoTo);
                                break;
                            case 23:
                                SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Cliff30000To39999_FirstConversation);
#elif defined(REGION_US)
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_WonBelow30000_Cliff30000To39999_FirstConversation_Gray40000To49999_RepeatConversation);
#endif
                                break;
                            case 7:
                                SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GoodNightImGoingToBed);
                                break;
                            case 20:
                                SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_YouNeedToSleepToReenergize);
                                break;
                            case 29:
                                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GoodNightItWasAHard);
                                break;
                            case 30:
                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GoodNight);
                                break;
                        }
                    }
                    else
                    {
                        switch (var_3)
                        {
                            case 2:
                                SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GoodNightSweetDreams);
                                break;
                            case 26:
                                SetTalkPortrait(TALK_PORTRAIT_KAI_AFRAID);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_WhatIsItImSleepy);
                                break;
                            case 23:
                                SetTalkPortrait(TALK_PORTRAIT_CLIFF_AFRAID);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_LetsTalkTomorrow);
                                break;
                            case 7:
                                SetTalkPortrait(TALK_PORTRAIT_GRAY_SURPRISED);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_MmmImSleepy);
                                break;
                            case 20:
                                SetTalkPortrait(TALK_PORTRAIT_DOCTOR_SURPRISED);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_IfYouHaveToWorkGo);
                                break;
                            case 29:
                                SetTalkPortrait(TALK_PORTRAIT_WON_ANGRY);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_NickNameArentYouGoingToBed);
                                break;
                            case 30:
                                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_ISaidGoodNightDidYou);
                                break;
                        }
                    }
                }
                else
                {
                    if (GetMarriageCandidateLove(var_0) < LOVE_HEART_ORANGE_MIN)
                    {
                        if (WasNpcSpokenToJustNow(var_0) == FALSE)
                        {
                            switch (var_3)
                            {
                                case 2:
                                    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_NickNameAreYouGoingToBed);
                                    break;
                                case 26:
                                    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Kai40000To49999_FirstConversation);
#elif defined(REGION_US)
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_Kai40000To49999_Won50000To59999_FirstConversation);
#endif
                                    break;
                                case 23:
                                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GoodNightNickNamePhewImTired);
                                    break;
                                case 7:
                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GoodNightImTried);
                                    break;
                                case 20:
                                    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_ImGoingToBedGoodNight);
                                    break;
                                case 29:
                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Won40000To59999_FirstConversation);
#elif defined(REGION_US)
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Won40000To49999_FirstConversation);
#endif
                                    break;
                                case 30:
                                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GoodNightYouMustBeTired);
                                    break;
                            }
                        }
                        else
                        {
                            switch (var_3)
                            {
                                case 2:
                                    SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_IHopeTheWeatherWillBe);
                                    break;
                                case 26:
                                    SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_NickNameYouNeedToGetSome);
                                    break;
                                case 23:
                                    SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_IFeelGoodAfterWorkingHard);
                                    break;
                                case 7:
                                    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Gray40000To49999_RepeatConversation);
#elif defined(REGION_US)
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_WonBelow30000_Cliff30000To39999_FirstConversation_Gray40000To49999_RepeatConversation);
#endif
                                    break;
                                case 20:
                                    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_DontStayUpLate);
                                    break;
                                case 29:
                                    SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_ImGoingToBedNowYou);
                                    break;
                                case 30:
                                    SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                    ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_WeCanTalkTomorrowImToo);
                                    break;
                            }
                        }
                    }
                    else
                    {
                        if (GetMarriageCandidateLove(var_0) < LOVE_HEART_RED_MIN)
                        {
                            if (WasNpcSpokenToJustNow(var_0) == FALSE)
                            {
                                switch (var_3)
                                {
                                    case 2:
                                        SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_RickAndDoctor50000To59999_GrayAtLeast60000_FirstConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_RickKaiGrayDoctor50000To59999_FirstConversation);
#endif
                                        break;
                                    case 26:
                                        SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Kai50000To59999_FirstConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_RickKaiGrayDoctor50000To59999_FirstConversation);
#endif
                                        break;
                                    case 23:
                                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GoodNightILoveYouSweet);
                                        break;
                                    case 7:
                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Gray50000To59999_FirstConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_RickKaiGrayDoctor50000To59999_FirstConversation);
#endif
                                        break;
                                    case 20:
                                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_RickAndDoctor50000To59999_GrayAtLeast60000_FirstConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_RickKaiGrayDoctor50000To59999_FirstConversation);
#endif
                                        break;
                                    case 29:
                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Won40000To59999_FirstConversation);
#elif defined(REGION_US)
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_Kai40000To49999_Won50000To59999_FirstConversation);
#endif
                                        break;
                                    case 30:
                                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GoodNightGoodWorkToday);
                                        break;
                                }
                            }
                            else
                            {
                                switch (var_3)
                                {
                                    case 2:
                                        SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_NickNameYouStayUpTooLate);
                                        break;
                                    case 26:
                                        SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_ImHappyToSeeYouEvery);
                                        break;
                                    case 23:
                                        SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_AreYouStillWorkingAtThis);
                                        break;
                                    case 7:
                                        SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_ImHappyYoureMyWifeI);
                                        break;
                                    case 20:
                                        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_SleepWellForYourBeautyAnd);
                                        break;
                                    case 29:
                                        SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_NickNameYoureSuchAHardWorker);
                                        break;
                                    case 30:
                                        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                                        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_IllWorkHardTomorrowToFind);
                                        break;
                                }
                            }
                        }
                        else
                        {
                            if (GetMarriageCandidateLove(var_0) >= LOVE_HEART_RED_MIN)
                            {
                                if (WasNpcSpokenToJustNow(var_0) == FALSE)
                                {
                                    switch (var_3)
                                    {
                                        case 2:
                                            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GoodNightSweetDreamsNickNameI);
                                            break;
                                        case 26:
                                            SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_KaiAtLeast60000_FirstConversation);
#elif defined(REGION_US)
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_KaiAndCliffAtLeast60000_FirstConversation);
#endif
                                            break;
                                        case 23:
                                            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_CliffAtLeast60000_FirstConversation);
#elif defined(REGION_US)
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_KaiAndCliffAtLeast60000_FirstConversation);
#endif
                                            break;
                                        case 7:
                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_Shared_RickAndDoctor50000To59999_GrayAtLeast60000_FirstConversation);
#elif defined(REGION_US)
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GrayAtLeast60000_FirstConversation);
#endif
                                            break;
                                        case 20:
                                            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GoodNightNickNameDontWorkToo);
                                            break;
                                        case 29:
                                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_NickNameGoodNightSleepTight);
                                            break;
                                        case 30:
                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GourmetAtLeast60000_FirstConversation);
                                            break;
                                    }
                                }
                                else
                                {
                                    switch (var_3)
                                    {
                                        case 2:
                                            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_NickNameYouMakeMeHappyEveryday);
                                            break;
                                        case 26:
                                            SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_TheFarmIsPeacefulTheAir);
                                            break;
                                        case 23:
                                            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_JustBeingWithYouMakesMy);
                                            break;
                                        case 7:
                                            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_ILearnALotFromThis);
                                            break;
                                        case 20:
                                            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_DoctorSaysGetEnoughSleep);
                                            break;
                                        case 29:
                                            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_WonReflectsOnLivingAloneInBigHouse);
                                            break;
                                        case 30:
                                            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
                                            ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_GourmetEncouragesYourWork);
                                            break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            CloseTalkWindow();
            MarkNpcSpokenTo(var_0);
            SetEntityAnimation(var_0, var_2);
            WaitFrames(15);
        }
    }
    if (var_3 == 0)
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_NPCEvent_Spouse_BedtimeDialogue_BigBed);
        CloseTalkWindow();
    }
}
