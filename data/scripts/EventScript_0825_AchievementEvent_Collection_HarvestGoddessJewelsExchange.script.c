#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0825_AchievementEvent_Collection_HarvestGoddessJewelsExchange.h"

void EventScript_0825_AchievementEvent_Collection_HarvestGoddessJewelsExchange(void)
{
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
    if (X(GetEntityX(ENTITY_PLAYER)) > X(160))
    {
        SetEntityPosition(ENTITY_HARVEST_GODDESS, X(GetEntityX(ENTITY_PLAYER) - 16), Y(GetEntityY(ENTITY_PLAYER) - 32), FACING_DOWN);
    }
    else
    {
        SetEntityPosition(ENTITY_HARVEST_GODDESS, X(GetEntityX(ENTITY_PLAYER) + 16), Y(GetEntityY(ENTITY_PLAYER) - 32), FACING_DOWN);
    }
    SetEntityAnimation(ENTITY_HARVEST_GODDESS, ANIMATION_HARVEST_GODDESS_LEVITATE);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    MoveEntityYTo(ENTITY_HARVEST_GODDESS, Y(GetEntityY(ENTITY_PLAYER)), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_HARVEST_GODDESS);
    if (X(GetEntityX(ENTITY_PLAYER)) > X(160))
    {
        SetEntityFacing(ENTITY_HARVEST_GODDESS, FACING_RIGHT);
        WaitFrames(10);
        SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    }
    else
    {
        SetEntityFacing(ENTITY_HARVEST_GODDESS, FACING_LEFT);
        WaitFrames(10);
        SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
    SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
    ShowTalkMessage(gText_AchievementEvent_Collection_HarvestGoddessJewelsExchange_GoddessExchangesJewelsForGoddessGem);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_HARVEST_GODDESS, FACING_DOWN);
    MoveEntityYTo(ENTITY_HARVEST_GODDESS, Y(GetEntityY(ENTITY_PLAYER) - 100), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
    MoveEntityOffMap(ENTITY_HARVEST_GODDESS);
    UsePlayerHeldItem();
    RemoveAllOwnedArticles(ITEM_ARTICLE_HARVEST_GODDESS_JEWEL);
    FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
    ShowPlayerHoldingTool(ITEM_TOOL_GEM_GODDESS);
    WaitFrames(50);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    if (GetPlayerHeldToolStackCount() == NEG(-ITEM_TOOL_STACK_NOT_PRESENT))
    {
        SetPlayerHeldTool(ITEM_TOOL_GEM_GODDESS, 1);
    }
    else
    {
        AddToolToRucksack(ITEM_TOOL_GEM_GODDESS, 1);
    }
    VarSet(VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
