#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0923_FarmEvent_Dog_SicknessFromNeglect.h"

void EventScript_0923_FarmEvent_Dog_SicknessFromNeglect(void)
{
    OpenTalkWindow();
    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        ShowTalkMessage(gText_FarmEvent_Dog_SicknessFromNeglect_PlayerDiscoversDogIllnessWithDoctorSpouse);
        CloseTalkWindow();
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
        SetTalkNameplateCharacter(ENTITY_DOCTOR);
        ShowTalkHeartIndicator(ENTITY_DOCTOR);
        ShowTalkMessage(gText_FarmEvent_Dog_SicknessFromNeglect_DoctorSpouseRequestsTakingDogToClinic);
    }
    else
    {
        ShowTalkMessage(gText_FarmEvent_Dog_SicknessFromNeglect_PlayerDiscoversDogIllnessAndDecidesClinicVisit);
    }
    CloseTalkWindow();
    ChangeMap(MAP_MINERAL_CLINIC_1F, X(248), Y(124));
    SetEntityPosition(ENTITY_PLAYER, X(248), Y(124), FACING_UP);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    PreparePlayerForScriptedAnimation();
    SetEntityPosition(ENTITY_FARM_DOG, X(262), Y(124), FACING_RIGHT);
    SetEntityAnimation(ENTITY_FARM_DOG, ANIMATION_FARM_DOG_SICK_IDLE);
    SetEntityPosition(ENTITY_DOCTOR, X(248), Y(88), FACING_DOWN);
    SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    WaitFrames(30);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_DOG_BARK);
    ShowEntityEmote(ENTITY_FARM_DOG, ENTITY_EMOTE_HEART, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_NORMAL);
    SetTalkNameplateCharacter(ENTITY_DOCTOR);
    if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
    {
        ShowTalkHeartIndicator(ENTITY_DOCTOR);
    }
    ShowTalkMessage(gText_FarmEvent_Dog_SicknessFromNeglect_DoctorConfirmsDogRecovered);
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_ANGRY);
    ShowTalkMessage(gText_FarmEvent_Dog_SicknessFromNeglect_DoctorWarnsOfUnderlyingNeglect);
    SetTalkPortrait(TALK_PORTRAIT_DOCTOR_AFRAID);
    ShowTalkMessage(gText_FarmEvent_Dog_SicknessFromNeglect_DoctorExplainsLowAffectionCausedIllnessAndUrgesCare);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(60);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    AddAnimalAffection(ANIMAL_KIND_DOG, ANIMAL_PET_INDEX_ARGUMENT_IGNORED_ONE, 10);
    OpenTalkWindow();
    ShowTalkMessage(gText_FarmEvent_Dog_SicknessFromNeglect_PlayerApologizesForNeglectingDog);
    CloseTalkWindow();
    ChangeMap(MAP_FARMHOUSE, X(0), Y(0));
    switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
    {
        case FARMHOUSE_UPGRADE_ORIGINAL:
            SetEntityPosition(ENTITY_FARM_DOG, X(176), Y(112), FACING_LEFT);
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            SetEntityPosition(ENTITY_FARM_DOG, X(296), Y(112), FACING_LEFT);
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            SetEntityPosition(ENTITY_FARM_DOG, X(360), Y(112), FACING_LEFT);
            break;
    }
    SetEntityAnimation(ENTITY_FARM_DOG, ANIMATION_FARM_DOG_SICK_IDLE);
    JumpToScript(EventScript_1054_SystemEvent_SleepRecoveryAndCursedHammerSickleBlessing);
    return;
}
