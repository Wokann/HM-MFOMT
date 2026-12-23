#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1053_FarmEvent_Livestock_DeathConsequences.h"

void EventScript_1053_FarmEvent_Livestock_DeathConsequences(void)
{
    int var_0, var_1, var_2, var_3, var_4, var_5, var_6, var_7, var_8;
    var_0 = CountLivestockByLifeState(ANIMAL_KIND_COW, LIVESTOCK_LIFE_STATE_DIED_NATURALLY);
    var_1 = CountLivestockByLifeState(ANIMAL_KIND_SHEEP, LIVESTOCK_LIFE_STATE_DIED_NATURALLY);
    var_2 = CountLivestockByLifeState(ANIMAL_KIND_CHICKEN, LIVESTOCK_LIFE_STATE_DIED_NATURALLY);
    var_3 = var_0 + var_1 + var_2;
    var_4 = CountLivestockByLifeState(ANIMAL_KIND_COW, LIVESTOCK_LIFE_STATE_DIED_FROM_NEGLECT);
    var_5 = CountLivestockByLifeState(ANIMAL_KIND_SHEEP, LIVESTOCK_LIFE_STATE_DIED_FROM_NEGLECT);
    var_6 = CountLivestockByLifeState(ANIMAL_KIND_CHICKEN, LIVESTOCK_LIFE_STATE_DIED_FROM_NEGLECT);
    var_7 = var_4 + var_5 + var_6;
    var_8 = var_3 + var_7;
    if (var_8 != 0)
    {
        ChangeMap(MAP_NORTH_SIDE_TOWN, X(1095), Y(163));
        PlayBGM(AUDIO_START_WEAK, AUDIO_BGM_SADNESS);
        SetEntityPosition(ENTITY_PLAYER, X(1095), Y(163), FACING_UP);
        PreparePlayerForScriptedAnimation();
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        SetEntityPosition(ENTITY_CARTER, X(1095), Y(140), FACING_DOWN);
        SetEntityAnimation(ENTITY_CARTER, ANIMATION_CARTER_IDLE);
        if (var_2 || var_6)
        {
            SetEntityPosition(ENTITY_RICK, X(1077), Y(163), FACING_UP);
            SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IDLE);
        }
        if (var_0 || var_4 || var_1 || var_5)
        {
            SetEntityPosition(ENTITY_BARLEY, X(1115), Y(163), FACING_UP);
            SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
        }
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        WaitFrames(30);
        if (var_7)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_AFRAID);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowLivestockNeglectDeathSummary();
            CloseTalkWindow();
            if (var_6)
            {
                SetEntityFacing(ENTITY_RICK, FACING_RIGHT);
                SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_RICK_ANGRY);
                SetTalkNameplateCharacter(ENTITY_RICK);
                if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                {
                    ShowTalkHeartIndicator(ENTITY_RICK);
                }
                if (VarGet(VAR_RICK_MARRIAGE_STATE) != MARRIAGE_STATE_MARRIED)
                {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    ShowTalkMessage(gText_FarmEvent_Livestock_DeathConsequences_RickChastisesPlayerByName);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_FarmEvent_Livestock_DeathConsequences_Shared_RickChastisesPlayerByNameOrNickname);
#endif
                }
                else
                {
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
                    ShowTalkMessage(gText_FarmEvent_Livestock_DeathConsequences_RickSpouseChastisesPlayerByNickname);
#elif defined(REGION_US)
                    ShowTalkMessage(gText_FarmEvent_Livestock_DeathConsequences_Shared_RickChastisesPlayerByNameOrNickname);
#endif
                }
                CloseTalkWindow();
                SetEntityFacing(ENTITY_RICK, FACING_UP);
                SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            }
            WaitFrames(30);
            if (var_4 || var_5)
            {
                SetEntityFacing(ENTITY_BARLEY, FACING_LEFT);
                SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
                SetTalkNameplateCharacter(ENTITY_BARLEY);
                ShowTalkMessage(gText_FarmEvent_Livestock_DeathConsequences_RickWarnsAnimalsDependOnPlayer);
                CloseTalkWindow();
                SetEntityFacing(ENTITY_BARLEY, FACING_UP);
                SetEntityFacing(ENTITY_PLAYER, FACING_UP);
            }
            RemoveLivestockDeadFromNeglect();
            AddNpcFriendship(ENTITY_LILLIA, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_RICK, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_POPURI, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_BARLEY, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_MAY, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_SAIBARA, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_GRAY, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_DUKE, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_MANNA, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_BASIL, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_ANNA, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_MARY, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_THOMAS, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_HARRIS, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_ELLEN, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_STU, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_JEFF, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_SASHA, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_KAREN, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_DOCTOR, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_ELLI, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_CARTER, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_CLIFF, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_DOUG, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_ANN, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_KAI, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_GOTZ, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_ZACK, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_WON, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_GOURMET, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_HARVEST_GODDESS, NEG(3) * var_7);
            if (VarGet(VAR_VAN_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                AddNpcFriendship(ENTITY_VAN, NEG(3) * var_7);
            }
            if (VarGet(VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
            {
                AddNpcFriendship(ENTITY_LOU_OR_RUBY, NEG(3) * var_7);
            }
            AddNpcFriendship(ENTITY_CHILD, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_STAID, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_NAPPY, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_BOLD, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_CHEF, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_AQUA, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_HOGGY, NEG(3) * var_7);
            AddNpcFriendship(ENTITY_TIMID, NEG(3) * var_7);
            AddMarriageCandidateLove(ENTITY_RICK, NEG(300) * var_7);
            AddMarriageCandidateLove(ENTITY_GRAY, NEG(300) * var_7);
            AddMarriageCandidateLove(ENTITY_DOCTOR, NEG(300) * var_7);
            AddMarriageCandidateLove(ENTITY_CLIFF, NEG(300) * var_7);
            AddMarriageCandidateLove(ENTITY_KAI, NEG(300) * var_7);
            AddMarriageCandidateLove(ENTITY_WON, NEG(300) * var_7);
            AddMarriageCandidateLove(ENTITY_GOURMET, NEG(300) * var_7);
            AddMarriageCandidateLove(ENTITY_KAPPA, NEG(300) * var_7);
        }
        if (var_3)
        {
            OpenTalkWindow();
            SetTalkPortrait(TALK_PORTRAIT_CARTER_AFRAID);
            SetTalkNameplateCharacter(ENTITY_CARTER);
            ShowNaturalLivestockDeathSummary();
            CloseTalkWindow();
            if (var_2)
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_RICK_AFRAID);
                SetTalkNameplateCharacter(ENTITY_RICK);
                if (!(VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED))
                {
                    ShowTalkHeartIndicator(ENTITY_RICK);
                }
                ShowTalkMessage(gText_FarmEvent_Livestock_DeathConsequences_CarterExplainsDeathIsInevitable);
                CloseTalkWindow();
            }
            WaitFrames(30);
            if (var_0 || var_1)
            {
                OpenTalkWindow();
                SetTalkPortrait(TALK_PORTRAIT_BARLEY_AFRAID);
                SetTalkNameplateCharacter(ENTITY_BARLEY);
                ShowTalkMessage(gText_FarmEvent_Livestock_DeathConsequences_CarterEncouragesPlayer);
                CloseTalkWindow();
            }
            RemoveNaturallyDeadLivestock();
        }
        WaitFrames(30);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
    JumpToScript(EventScript_1054_SystemEvent_SleepRecoveryAndCursedHammerSickleBlessing);
}
