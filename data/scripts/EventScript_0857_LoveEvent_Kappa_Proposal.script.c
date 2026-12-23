#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0857_LoveEvent_Kappa_Proposal.h"

void EventScript_0857_LoveEvent_Kappa_Proposal(void)
{
    if (GetEntityMapId(ENTITY_PLAYER) == MAP_MOTHERS_HILL_MIDDLE)
    {
        VarSet(VAR_KAPPA_PROPOSAL_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
        switch (GetEntityFacing(ENTITY_PLAYER))
        {
            case FACING_UP:
                FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
                FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
                SetEntityPosition(ENTITY_KAPPA, X(GetEntityX(ENTITY_PLAYER)), Y(GetEntityY(ENTITY_PLAYER) - 16), FACING_DOWN);
                FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
                break;
            case FACING_DOWN:
                FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
                FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
                SetEntityPosition(ENTITY_KAPPA, X(GetEntityX(ENTITY_PLAYER)), Y(GetEntityY(ENTITY_PLAYER) + 16), FACING_UP);
                FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
                break;
            case FACING_LEFT:
                FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
                FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
                SetEntityPosition(ENTITY_KAPPA, X(GetEntityX(ENTITY_PLAYER) - 16), Y(GetEntityY(ENTITY_PLAYER)), FACING_RIGHT);
                FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
                break;
            case FACING_RIGHT:
                FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
                FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
                FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
                SetEntityPosition(ENTITY_KAPPA, X(GetEntityX(ENTITY_PLAYER) + 16), Y(GetEntityY(ENTITY_PLAYER)), FACING_LEFT);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                break;
        }
        SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
        WaitFrames(60);
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_KAPPA);
        if (VarGet(VAR_YEAR) >= 5 && GetMarriageCandidateLove(ENTITY_KAPPA) >= LOVE_HEART_RED_MIN && VarGet(VAR_KAPPA_MARRIAGE_BLESSING_RECEIVED) == TRUE && VarGet(VAR_HIDDEN_MARRIAGE_CANDIDATE_PREFERENCE) == HIDDEN_MARRIAGE_CANDIDATE_KAPPA && VarGet(VAR_KAPPA_JEWEL_EXCHANGE_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED && VarGet(VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE) == ACHIEVEMENT_EVENT_COMPLETED && VarGet(VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE) == ACHIEVEMENT_EVENT_COMPLETED && VarGet(VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE) == ACHIEVEMENT_EVENT_COMPLETED && VarGet(VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE) == ACHIEVEMENT_EVENT_COMPLETED && VarGet(VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE) == TV_SHOPPING_DELIVERY_COMPLETED)
        {
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Kappa_Proposal_AcceptsProposalAndTellsPlayerNotToReturn);
            CloseTalkWindow();
            MarkNpcSpokenTo(ENTITY_KAPPA);
            AddMarriageCandidateLove(ENTITY_KAPPA, 3000);
            ClearPlayerHeldTool();
            VarSet(VAR_KAPPA_PROPOSAL_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        }
        else
        {
            SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
            ShowTalkMessage(gText_LoveEvent_Kappa_Proposal_RejectsProposalWhenRequirementsUnmet);
            CloseTalkWindow();
            MarkNpcSpokenTo(ENTITY_KAPPA);
            VarSet(VAR_KAPPA_PROPOSAL_EVENT_STATE, EVENT_LIFECYCLE_NOT_STARTED);
        }
        WaitFrames(60);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
        MoveEntityOffMap(ENTITY_KAPPA);
        WaitFrames(30);
        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    }
}
