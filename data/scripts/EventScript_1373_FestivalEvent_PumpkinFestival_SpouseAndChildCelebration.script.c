#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1373_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration.h"

void EventScript_1373_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration(void)
{
    int unused_0, var_1;
    ChangeMap(MAP_FARMHOUSE, X(288), Y(148));
    SetEntityPosition(ENTITY_PLAYER, X(304), Y(208), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_RICK, X(288), Y(99), FACING_DOWN);
        SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
        var_1 = ENTITY_RICK;
    }
    if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_KAI, X(288), Y(99), FACING_DOWN);
        SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IDLE);
        var_1 = ENTITY_KAI;
    }
    if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_CLIFF, X(288), Y(99), FACING_DOWN);
        SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IDLE);
        var_1 = ENTITY_CLIFF;
    }
    if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_GRAY, X(288), Y(99), FACING_DOWN);
        SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IDLE);
        var_1 = ENTITY_GRAY;
    }
    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_DOCTOR, X(288), Y(99), FACING_DOWN);
        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
        var_1 = ENTITY_DOCTOR;
    }
    if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        SetEntityPosition(ENTITY_WON, X(288), Y(100), FACING_DOWN);
        SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IDLE);
        var_1 = ENTITY_WON;
    }
    if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        SetEntityPosition(ENTITY_GOURMET, X(288), Y(100), FACING_DOWN);
        SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IDLE);
        var_1 = ENTITY_GOURMET;
    }
    if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
        {
            SetEntityPosition(ENTITY_CHILD, X(304), Y(96), FACING_DOWN);
            if (VarGet(VAR_CHILD_CAN_WALK) == CHILD_WALKING_CAN_WALK)
            {
                SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_WALKING_IDLE);
            }
            else
            {
                SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_PRE_WALKING_IDLE);
            }
        }
    }
    CreateEventIcon(EVENT_ICON_SLOT_0, X(288), Y(120), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_CAKE));
    CreateEventIcon(EVENT_ICON_SLOT_1, X(304), Y(121), EVENT_ICON_LAYER_LOW_PRIORITY, GetFoodIconId(ITEM_FOOD_COOKIES));
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityYTo(ENTITY_PLAYER, Y(148), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    WaitForEntityMovement(ENTITY_PLAYER);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    MoveEntityXTo(ENTITY_PLAYER, X(295), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityFacing(ENTITY_PLAYER, FACING_UP);
    OpenTalkWindow();
    SetTalkNameplateCharacter(var_1);
    ShowTalkHeartIndicator(var_1);
    switch (var_1)
    {
        case ENTITY_RICK:
            SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
            if ((VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_RickIntroductionWithWalkingChild);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BABY_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CHILD);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildBabbles);
#elif defined(REGION_US)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildCallsMamaForRickKaiAndCliff);
#endif
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_RICK_NORMAL);
                SetTalkNameplateCharacter(ENTITY_RICK);
                ShowTalkHeartIndicator(ENTITY_RICK);
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_RickInvitesFamilyToEat);
            }
            else
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_RickIntroductionWithoutWalkingChild);
            }
            break;
        case ENTITY_KAI:
            SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
            if ((VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_KaiIntroductionWithWalkingChild);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BABY_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CHILD);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildBabbles);
#elif defined(REGION_US)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildCallsMamaForRickKaiAndCliff);
#endif
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_KAI_NORMAL);
                SetTalkNameplateCharacter(ENTITY_KAI);
                ShowTalkHeartIndicator(ENTITY_KAI);
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_KaiInvitesFamilyToEat);
            }
            else
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_KaiIntroductionWithoutWalkingChild);
            }
            break;
        case ENTITY_CLIFF:
            SetTalkPortrait(TALK_PORTRAIT_CLIFF_HAPPY);
            if ((VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_CliffIntroductionWithWalkingChild);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BABY_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CHILD);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildBabbles);
#elif defined(REGION_US)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildCallsMamaForRickKaiAndCliff);
#endif
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_CLIFF_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CLIFF);
                ShowTalkHeartIndicator(ENTITY_CLIFF);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_CliffInvitesFamilyToEat);
#elif defined(REGION_US)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_CliffAndGrayInviteFamilyToEat);
#endif
            }
            else
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_CliffIntroductionWithoutWalkingChild);
            }
            break;
        case ENTITY_GRAY:
            SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
            if ((VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_GrayIntroductionWithWalkingChild);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BABY_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CHILD);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildBabbles);
#elif defined(REGION_US)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildCallsMamaForGrayDoctorWonAndGourmet);
#endif
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_GRAY_NORMAL);
                SetTalkNameplateCharacter(ENTITY_GRAY);
                ShowTalkHeartIndicator(ENTITY_GRAY);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_GrayInvitesFamilyToEat);
#elif defined(REGION_US)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_CliffAndGrayInviteFamilyToEat);
#endif
            }
            else
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_GrayIntroductionWithoutWalkingChild);
            }
            break;
        case ENTITY_DOCTOR:
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
            if ((VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_DoctorIntroductionWithWalkingChild);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BABY_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CHILD);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildBabbles);
#elif defined(REGION_US)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildCallsMamaForGrayDoctorWonAndGourmet);
#endif
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
                SetTalkNameplateCharacter(ENTITY_DOCTOR);
                ShowTalkHeartIndicator(ENTITY_DOCTOR);
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_DoctorInvitesFamilyToEat);
            }
            else
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_DoctorIntroductionWithoutWalkingChild);
            }
            break;
        case ENTITY_WON:
            SetTalkPortrait(TALK_PORTRAIT_WON_HAPPY);
            if ((VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_WonIntroductionWithWalkingChild);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BABY_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CHILD);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildBabbles);
#elif defined(REGION_US)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildCallsMamaForGrayDoctorWonAndGourmet);
#endif
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_WON_NORMAL);
                SetTalkNameplateCharacter(ENTITY_WON);
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_WonInvitesFamilyToEat);
            }
            else
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_WonIntroductionWithoutWalkingChild);
            }
            break;
        case ENTITY_GOURMET:
            SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
            if ((VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_GourmetIntroductionWithWalkingChild);
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BABY_NORMAL);
                SetTalkNameplateCharacter(ENTITY_CHILD);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildBabbles);
#elif defined(REGION_US)
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_ChildCallsMamaForGrayDoctorWonAndGourmet);
#endif
                CloseTalkWindow();
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
                SetTalkNameplateCharacter(ENTITY_GOURMET);
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_GourmetInvitesFamilyToEat);
            }
            else
            {
                ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_GourmetIntroductionWithoutWalkingChild);
            }
            break;
    }
    CloseTalkWindow();
    if ((VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED) && VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
    {
        MarkNpcSpokenTo(ENTITY_CHILD);
    }
    MarkNpcSpokenTo(var_1);
    AddMarriageCandidateLove(var_1, 1000);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    RemoveEventIcon(EVENT_ICON_SLOT_0);
    RemoveEventIcon(EVENT_ICON_SLOT_1);
    OpenTalkWindow();
    ShowTalkMessage(gText_FestivalEvent_PumpkinFestival_SpouseAndChildCelebration_PlayerWorriesAboutCavities);
    CloseTalkWindow();
    VarSet(VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
}
