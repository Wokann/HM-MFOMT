#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0581_NPCEvent_Kappa_CucumberOfferingAndStarryNightFestival.h"

void EventScript_0581_NPCEvent_Kappa_CucumberOfferingAndStarryNightFestival(void)
{
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    switch (GetEntityFacing(ENTITY_PLAYER))
    {
        case FACING_UP:
            SetEntityPosition(ENTITY_KAPPA, X(GetEntityX(ENTITY_PLAYER)), Y(GetEntityY(ENTITY_PLAYER) - 24), FACING_DOWN);
            break;
        case FACING_DOWN:
            SetEntityPosition(ENTITY_KAPPA, X(GetEntityX(ENTITY_PLAYER)), Y(GetEntityY(ENTITY_PLAYER) + 24), FACING_UP);
            break;
        case FACING_LEFT:
            SetEntityPosition(ENTITY_KAPPA, X(GetEntityX(ENTITY_PLAYER) - 24), Y(GetEntityY(ENTITY_PLAYER)), FACING_RIGHT);
            break;
        case FACING_RIGHT:
            SetEntityPosition(ENTITY_KAPPA, X(GetEntityX(ENTITY_PLAYER) + 24), Y(GetEntityY(ENTITY_PLAYER)), FACING_LEFT);
            break;
    }
    SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    if (VarGet(VAR_KAPPA_FIRST_CUCUMBER_OFFERING_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED)
    {
        ShowTalkMessage(gText_NPCEvent_Kappa_CucumberOfferingAndStarryNightFestival_SilentPause);
        CloseTalkWindow();
        VarSet(VAR_KAPPA_FIRST_CUCUMBER_OFFERING_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    }
    else
    {
        if (VarGet(VAR_SEASON) == SEASON_WINTER && VarGet(VAR_DAY) == DAY_24 && VarGet(VAR_HOUR) >= 6 && (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_SINGLE && VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED && VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_NOT_STARTED) && GetMarriageCandidateLove(ENTITY_KAPPA) >= LOVE_HEART_GREEN_MIN && VarGet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX) == STARRY_NIGHT_HOST_NONE)
        {
            if (VarGet(VAR_HOUR) >= 18)
            {
                ShowTalkMessage(gText_NPCEvent_Kappa_CucumberOfferingAndStarryNightFestival_StarryNightFestivalLookStarsDont);
                CloseTalkWindow();
                AddMarriageCandidateLove(ENTITY_KAPPA, 2000);
                AddNpcFriendship(ENTITY_KAPPA, 30);
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                OpenTalkWindow();
                ShowTalkMessage(gText_NPCEvent_Kappa_CucumberOfferingAndStarryNightFestival_CelebratedTheFestivalWithTheKappa);
                CloseTalkWindow();
                VarSet(VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY, TRUE);
                VarSet(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, STARRY_NIGHT_HOST_NONE);
                JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
            }
            else
            {
                ShowTalkMessage(gText_NPCEvent_Kappa_CucumberOfferingAndStarryNightFestival_Tonight6PMTo12AMStarryNight);
                CloseTalkWindow();
                VarSet(VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY, TRUE);
            }
        }
        else
        {
            if (VarGet(VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE) == 10 && VarGet(VAR_KAPPA_MYSTIC_BERRY_REWARD_EVENT_STATE) != EVENT_LIFECYCLE_COMPLETED)
            {
                ShowTalkMessage(gText_NPCEvent_Kappa_CucumberOfferingAndStarryNightFestival_HereYouGoDontComeBack);
                CloseTalkWindow();
                SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_HANDS_TOGETHER);
                WaitFrames(30);
                SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
                PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
                ObtainMysticBerry();
                VarSet(VAR_KAPPA_MYSTIC_BERRY_REWARD_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
                VarSet(VAR_PLAYER_HAS_MYSTIC_BERRY, TRUE);
                if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                {
                    AddMarriageCandidateLove(ENTITY_KAPPA, 2500);
                }
            }
            else
            {
                ShowTalkMessage(gText_NPCEvent_Kappa_CucumberOfferingAndStarryNightFestival_YoureAnnoyingDontComeBack);
                CloseTalkWindow();
                if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
                {
                    AddMarriageCandidateLove(ENTITY_KAPPA, 500);
                }
            }
        }
    }
    if (VarGet(VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY) != TRUE)
    {
        if (VarGet(VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE) == 10)
        {
            VarSet(VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE, 0);
        }
        else
        {
            VarSet(VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE, VarGet(VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE) + 1);
        }
        VarSet(VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY, TRUE);
        if (!(VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED || VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED))
        {
            AddMarriageCandidateLove(ENTITY_KAPPA, 500);
        }
        AddNpcFriendship(ENTITY_KAPPA, 9);
    }
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_KAPPA);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
}
