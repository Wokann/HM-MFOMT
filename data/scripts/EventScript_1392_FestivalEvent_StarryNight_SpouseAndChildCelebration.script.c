#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1392_FestivalEvent_StarryNight_SpouseAndChildCelebration.h"

void EventScript_1392_FestivalEvent_StarryNight_SpouseAndChildCelebration(void)
{
    ChangeMap(MAP_FARMHOUSE, X(288), Y(152));
    PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_FESTIVAL);
    if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        CreateEventIcon(EVENT_ICON_SLOT_0, X(288), Y(112), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_CUCUMBER));
        CreateEventIcon(EVENT_ICON_SLOT_1, X(304), Y(112), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_CUCUMBER));
    }
    else
    {
        CreateEventIcon(EVENT_ICON_SLOT_0, X(288), Y(112), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_CAKE));
        CreateEventIcon(EVENT_ICON_SLOT_1, X(304), Y(112), EVENT_ICON_LAYER_HIGH_PRIORITY, GetFoodIconId(ITEM_FOOD_WINE));
    }
    SetEntityPosition(ENTITY_PLAYER, X(304), Y(208), FACING_UP);
    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_RICK, X(288), Y(100), FACING_DOWN);
        SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
    }
    if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_KAI, X(288), Y(100), FACING_DOWN);
        SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
    }
    if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_CLIFF, X(288), Y(100), FACING_DOWN);
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
    }
    if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_GRAY, X(288), Y(100), FACING_DOWN);
        SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
    }
    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_DOCTOR, X(288), Y(100), FACING_DOWN);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    }
    if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        SetEntityPosition(ENTITY_KAPPA, X(288), Y(100), FACING_DOWN);
        SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
    }
    if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        SetEntityPosition(ENTITY_WON, X(288), Y(100), FACING_DOWN);
        SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
    }
    if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        SetEntityPosition(ENTITY_GOURMET, X(288), Y(100), FACING_DOWN);
        SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
    }
    if (VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_CAN_WALK)
    {
        SetEntityPosition(ENTITY_CHILD, X(304), Y(96), FACING_DOWN);
        SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_WALKING_IDLE);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(152), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    MoveEntityXTo(ENTITY_PLAYER, X(288), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    if (VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_NOT_YET)
    {
        if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_RICK);
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_RickDinnerBeforeChildCanWalk);
        }
        if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_KAI);
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_KaiDinnerBeforeChildCanWalk);
        }
        if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_CliffDinnerBeforeChildCanWalk);
#elif defined(REGION_US)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_SharedCliffAndGrayDinnerBeforeChildCanWalk);
#endif
        }
        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_GRAY);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_GrayDinnerBeforeChildCanWalk);
#elif defined(REGION_US)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_SharedCliffAndGrayDinnerBeforeChildCanWalk);
#endif
        }
        if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_DoctorDinnerBeforeChildCanWalk);
        }
        if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            ShowTalkHeartIndicator(ENTITY_KAPPA);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_KappaAnnouncesStarryNight);
        }
        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_WON);
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            ShowTalkHeartIndicator(ENTITY_WON);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_WonDinnerBeforeChildCanWalk);
        }
        if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkHeartIndicator(ENTITY_GOURMET);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_GourmetDinnerBeforeChildCanWalk);
#elif defined(REGION_US)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_GourmetDinnerBeforeAndAfterChildCanWalk);
#endif
        }
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(30);
    }
    else
    {
        if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_RICK);
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_RickDinnerWithWalkingChild);
        }
        if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_KAI);
            SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_KaiDinnerWithWalkingChild);
        }
        if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_CliffDinnerWithWalkingChild);
#elif defined(REGION_US)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_SharedCliffGrayDoctorDinnerWithWalkingChild);
#endif
        }
        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_GRAY);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_GrayDinnerWithWalkingChild);
#elif defined(REGION_US)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_SharedCliffGrayDoctorDinnerWithWalkingChild);
#endif
        }
        if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_DoctorDinnerWithWalkingChild);
#elif defined(REGION_US)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_SharedCliffGrayDoctorDinnerWithWalkingChild);
#endif
        }
        if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            ShowTalkHeartIndicator(ENTITY_KAPPA);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_KappaAnnouncesStarryNight);
        }
        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_WON);
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            ShowTalkHeartIndicator(ENTITY_WON);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_WonDinnerWithWalkingChild);
        }
        if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkHeartIndicator(ENTITY_GOURMET);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_GourmetDinnerWithWalkingChild);
#elif defined(REGION_US)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_GourmetDinnerBeforeAndAfterChildCanWalk);
#endif
        }
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_CHILD);
        SetTalkPortrait(TALK_PORTRAIT_BABY_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_Mama);
        CloseTalkWindow();
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        OpenTalkWindow();
        if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_RICK);
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_RickSummitInvitation);
        }
        if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_KAI);
            SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_KaiSummitInvitation);
        }
        if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_CliffSummitInvitation);
#elif defined(REGION_US)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_SharedCliffAndGourmetSummitInvitation);
#endif
        }
        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_GRAY);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_GraySummitInvitation);
        }
        if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_DoctorSummitInvitation);
        }
        if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            ShowTalkHeartIndicator(ENTITY_KAPPA);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_KappaSuggestsMountainSummit);
        }
        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_WON);
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            ShowTalkHeartIndicator(ENTITY_WON);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_WonSummitInvitation);
        }
        if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkHeartIndicator(ENTITY_GOURMET);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_GourmetSummitInvitation);
#elif defined(REGION_US)
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_SharedCliffAndGourmetSummitInvitation);
#endif
        }
        if (VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == FALSE)
        {
            if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_KappaRingGift);
            }
            else
            {
                if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_WonRingGift);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_SharedWonGourmetAndStandardSpouseRingGift);
#endif
                }
                else
                {
                    if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                    {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_GourmetRingGift);
#elif defined(REGION_US)
                        ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_SharedWonGourmetAndStandardSpouseRingGift);
#endif
                    }
                    else
                    {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                        ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_StandardSpouseRingGift);
#elif defined(REGION_US)
                        ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_SharedWonGourmetAndStandardSpouseRingGift);
#endif
                    }
                }
            }
            CloseTalkWindow();
            PreparePlayerForScriptedAnimation();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
            WaitFrames(60);
            OpenTalkWindow();
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_RingObtained);
            CloseTalkWindow();
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RAISE_ARMS);
            WaitFrames(60);
            RestorePlayerAfterScriptedAnimation();
            VarSet(VAR_STARRY_NIGHT_RING_OBTAINED, TRUE);
            if (VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == TRUE && VarGet(VAR_TEN_MILLION_STEPS_RING_OBTAINED) == TRUE && VarGet(VAR_BIRTHDAY_RING_OBTAINED) == TRUE && VarGet(VAR_WEDDING_RING_OBTAINED) == TRUE && VarGet(VAR_MAILBOX_RING_OBTAINED) == TRUE && VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == TRUE && VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == TRUE && VarGet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE) != TRUE)
            {
                FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                OpenTalkWindow();
                SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_AllSevenRingsCompletionAnnouncement);
                CloseTalkWindow();
                MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
                VarSet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, TRUE);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
            }
        }
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(30);
        FadeOutBGM();
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        SetGameTime(21, 0);
        PlayBGM(AUDIO_START_WEAK, AUDIO_AMBIENCE_NIGHT);
        ChangeMap(MAP_MOTHERS_HILL_SUMMIT, X(224), Y(256));
        SetEntityPosition(ENTITY_PLAYER, X(224), Y(256), FACING_RIGHT);
        if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetEntityPosition(ENTITY_RICK, X(240), Y(256), FACING_LEFT);
            SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
        }
        if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetEntityPosition(ENTITY_KAI, X(240), Y(256), FACING_LEFT);
            SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
        }
        if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetEntityPosition(ENTITY_CLIFF, X(240), Y(256), FACING_LEFT);
            SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
        }
        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetEntityPosition(ENTITY_GRAY, X(240), Y(256), FACING_LEFT);
            SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
        }
        if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetEntityPosition(ENTITY_DOCTOR, X(240), Y(256), FACING_LEFT);
            SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
        }
        if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetEntityPosition(ENTITY_KAPPA, X(240), Y(256), FACING_LEFT);
            SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
        }
        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetEntityPosition(ENTITY_WON, X(240), Y(256), FACING_LEFT);
            SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
        }
        if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetEntityPosition(ENTITY_GOURMET, X(240), Y(256), FACING_LEFT);
            SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
        }
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        OpenTalkWindow();
        if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_RICK);
            SetTalkPortrait(TALK_PORTRAIT_RICK_HAPPY);
            ShowTalkHeartIndicator(ENTITY_RICK);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_WowItsSoBeautifulIHope);
            SetEntityFacing(ENTITY_RICK, FACING_UP);
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_IWonderIfPopuriIsWatching);
        }
        if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_KAI);
            SetTalkPortrait(TALK_PORTRAIT_KAI_SURPRISED);
            ShowTalkHeartIndicator(ENTITY_KAI);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_ThisIsAwesomeThereAreSo);
            SetEntityFacing(ENTITY_KAI, FACING_UP);
            SetTalkPortrait(TALK_PORTRAIT_KAI_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_LetsComeBackNextYear);
        }
        if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_CLIFF);
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_ANGRY);
            ShowTalkHeartIndicator(ENTITY_CLIFF);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_ItsBeautifulINeverForgetThe);
            SetEntityFacing(ENTITY_CLIFF, FACING_UP);
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_ANGRY);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_IWishWeCouldStayLike);
        }
        if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_GRAY);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_AFRAID);
            ShowTalkHeartIndicator(ENTITY_GRAY);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_AwesomeItWasAGoodIdea);
            SetEntityFacing(ENTITY_GRAY, FACING_UP);
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_HowDoYouLikeTheStars);
        }
        if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_SURPRISED);
            ShowTalkHeartIndicator(ENTITY_DOCTOR);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_IWonderWhyTheStarsAre);
            SetEntityFacing(ENTITY_DOCTOR, FACING_UP);
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_AFRAID);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_ImHappyToBeHereI);
        }
        if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_KAPPA);
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            ShowTalkHeartIndicator(ENTITY_KAPPA);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_KappaSaysWeReachedMountainSummit);
            SetEntityFacing(ENTITY_KAPPA, FACING_UP);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_KappaCommentsOnMountainSummit);
        }
        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_WON);
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            ShowTalkHeartIndicator(ENTITY_WON);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_WonMarvelsAtStarrySky);
            SetEntityFacing(ENTITY_WON, FACING_UP);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_WonWishesStarsWereMoney);
        }
        if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            SetTalkNameplateCharacter(ENTITY_GOURMET);
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            ShowTalkHeartIndicator(ENTITY_GOURMET);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_GourmetSaysStarsAreBeautiful);
            SetEntityFacing(ENTITY_GOURMET, FACING_UP);
            ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_GourmetDismissesInedibleStars);
        }
        CloseTalkWindow();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
        WaitFrames(30);
        SetEntityFacing(ENTITY_PLAYER, FACING_UP);
        WaitFrames(30);
    }
    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        AddMarriageCandidateLove(ENTITY_RICK, 1000);
    }
    if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        AddMarriageCandidateLove(ENTITY_KAI, 1000);
    }
    if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        AddMarriageCandidateLove(ENTITY_CLIFF, 1000);
    }
    if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        AddMarriageCandidateLove(ENTITY_GRAY, 1000);
    }
    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        AddMarriageCandidateLove(ENTITY_DOCTOR, 1000);
    }
    if (VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        AddMarriageCandidateLove(ENTITY_KAPPA, 1000);
    }
    if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        AddMarriageCandidateLove(ENTITY_WON, 1000);
    }
    if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        AddMarriageCandidateLove(ENTITY_GOURMET, 1000);
    }
    if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        AddNpcFriendship(ENTITY_CHILD, 20);
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_StarryNight_SpouseAndChildCelebration_StarryNightFestivalWasFunGoodNight);
    CloseTalkWindow();
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    VarSet(VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
