#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0827_AchievementEvent_Collection_KappaJewelsExchange.h"

void EventScript_0827_AchievementEvent_Collection_KappaJewelsExchange(void)
{
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    if (X(GetEntityX(ENTITY_PLAYER)) > X(160))
    {
        SetEntityPosition(ENTITY_KAPPA, X(GetEntityX(ENTITY_PLAYER) - 16), Y(GetEntityY(ENTITY_PLAYER)), FACING_DOWN);
    }
    else
    {
        SetEntityPosition(ENTITY_KAPPA, X(GetEntityX(ENTITY_PLAYER) + 16), Y(GetEntityY(ENTITY_PLAYER)), FACING_DOWN);
    }
    SetEntityAnimation(ENTITY_KAPPA, ANIMATION_KAPPA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    if (X(GetEntityX(ENTITY_PLAYER)) > X(160))
    {
        SetEntityFacing(ENTITY_KAPPA, FACING_RIGHT);
        WaitFrames(10);
        SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    }
    else
    {
        SetEntityFacing(ENTITY_KAPPA, FACING_LEFT);
        WaitFrames(10);
        SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_KAPPA);
    SetTalkPortrait(TALK_PORTRAIT_KAPPA_NORMAL);
    ShowTalkMessage(gText_AchievementEvent_Collection_KappaJewelsExchange_KappaExchangesJewelsForKappaGem);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityOffMap(ENTITY_KAPPA);
    UsePlayerHeldItem();
    RemoveAllOwnedArticles(ITEM_ARTICLE_KAPPA_JEWEL);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
    ShowPlayerHoldingTool(ITEM_TOOL_GEM_KAPPA);
    WaitFrames(50);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    if (GetPlayerHeldToolStackCount() == NEG(-ITEM_TOOL_STACK_NOT_PRESENT))
    {
        SetPlayerHeldTool(ITEM_TOOL_GEM_KAPPA, 1);
    }
    else
    {
        AddToolToRucksack(ITEM_TOOL_GEM_KAPPA, 1);
    }
    VarSet(VAR_KAPPA_JEWEL_EXCHANGE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
