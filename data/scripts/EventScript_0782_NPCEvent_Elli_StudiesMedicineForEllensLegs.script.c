#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0782_NPCEvent_Elli_StudiesMedicineForEllensLegs.h"

void EventScript_0782_NPCEvent_Elli_StudiesMedicineForEllensLegs(void)
{
    int var_0;
    ChangeMap(MAP_MINERAL_CLINIC_1F, X(264), Y(137));
    SetEntityPosition(ENTITY_ELLI, X(233), Y(124), FACING_RIGHT);
    SetEntityAnimation(ENTITY_ELLI, ANIMATION_ELLI_IDLE);
    SetEntityPosition(ENTITY_DOCTOR, X(260), Y(124), FACING_LEFT);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    SetEntityPosition(ENTITY_PLAYER, X(220), Y(260), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_ElliAsksDoctorAboutStudyMaterial);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_DoctorExplainsStudyMaterial);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_ELLI, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_ElliThanksDoctorForExplanation);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_HAPPY);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_DoctorOffersFurtherHelp);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_ElliPraisesDoctorsKindness);
    CloseTalkWindow();
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
    }
    MoveEntityYTo(ENTITY_PLAYER, Y(151), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(30);
    SetEntityFacing(ENTITY_ELLI, FACING_DOWN);
    SetEntityFacing(ENTITY_DOCTOR, FACING_DOWN);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_DOCTOR);
    }
    ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_DoctorGreetsPlayer);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_ElliGreetsPlayer);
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
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLI_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ELLI);
    ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_ElliExplainsStudyingMedicineToHealEllen);
    CloseTalkWindow();
    OpenTalkWindow();
    var_0 = Show2TalkChoices(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_ChoiceEncourageElli, gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_ChoiceSuggestLargeHospital);
    switch (var_0)
    {
        case CHOICE_OPTION_1:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_ElliVowsNeverToGiveUp);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_DOCTOR, FACING_LEFT);
            WaitFrames(30);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_DoctorExpressesConfidenceInElli);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_ELLI, FACING_RIGHT);
            WaitFrames(30);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_ElliThanksForSupport);
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_ELLI, 20);
            AddNpcFriendship(ENTITY_DOCTOR, 20);
            break;
        case CHOICE_OPTION_2:
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_SURPRISED);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_ElliRefusesHospitalBecauseEllenWantsToStay);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_DOCTOR, FACING_LEFT);
            WaitFrames(30);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
            SetTalkNameplateCharacter(ENTITY_DOCTOR);
            ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_DoctorReassuresElliThereIsNoNeedToRush);
            CloseTalkWindow();
            SetEntityFacing(ENTITY_ELLI, FACING_RIGHT);
            WaitFrames(30);
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_ELLI_HAPPY);
            SetTalkNameplateCharacter(ENTITY_ELLI);
            ShowTalkMessage(gText_NPCEvent_Elli_StudiesMedicineForEllensLegs_ElliThanksForSupport);
            CloseTalkWindow();
            AddNpcFriendship(ENTITY_ELLI, NEG(10));
            AddNpcFriendship(ENTITY_DOCTOR, NEG(10));
            break;
    }
    MarkNpcSpokenTo(ENTITY_DOCTOR);
    MarkNpcSpokenTo(ENTITY_ELLI);
    EnableScriptedNpcControl();
    PanCameraTo(X(220), Y(151), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    VarSet(VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_DOCTOR, EventScript_0783_NPCEvent_Elli_StudiesMedicineForEllensLegs_FollowupDoctorDialogue);
    SetEntityEventScript(ENTITY_ELLI, EventScript_0784_NPCEvent_Elli_StudiesMedicineForEllensLegs_FollowupElliDialogue);
}
