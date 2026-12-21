#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0829_AchievementEvent_Collection_JewelsOfTruthExchange.h"

void EventScript_0829_AchievementEvent_Collection_JewelsOfTruthExchange(void)
{
    SetEntityFacing(ENTITY_THOMAS, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    WaitFrames(10);
    if (VarGet(VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE) != EVENT_LIFECYCLE_COMPLETED)
    {
        OpenTalkWindow();
        SetTalkNameplateCharacter(ENTITY_THOMAS);
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
        ShowTalkMessage(gText_AchievementEvent_Collection_JewelsOfTruthExchange_ThomasRecognizesFinalJewelAndLeadsPlayer);
        CloseTalkWindow();
        PanCameraTo(X(120), Y(88), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
        SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_HOLDING_ITEM);
        MoveEntityXTo(ENTITY_PLAYER, X(120), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_PLAYER);
        SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
        MoveEntityYTo(ENTITY_PLAYER, Y(88), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
        WaitForEntityMovement(ENTITY_PLAYER);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    SetTalkPortrait(TALK_PORTRAIT_THOMAS_HAPPY);
    ShowTalkMessage(gText_AchievementEvent_Collection_JewelsOfTruthExchange_ThomasOffersGemOfTruthExchange);
    if (GetPlayerHeldToolStackCount() != NEG(-ITEM_TOOL_STACK_NOT_PRESENT) && GetFirstFreeRucksackToolSlot() == NEG(-RUCKSACK_SLOT_NOT_FOUND))
    {
        SetTalkPortrait(TALK_PORTRAIT_THOMAS_AFRAID);
        ShowTalkMessage(gText_AchievementEvent_Collection_JewelsOfTruthExchange_ThomasDefersExchangeUntilToolSlotAvailable);
        CloseTalkWindow();
        VarSet(VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE, EVENT_LIFECYCLE_COMPLETED);
    }
    else
    {
        CloseTalkWindow();
        if (IsPlayerHoldingNothing() == FALSE)
        {
            if (GetPlayerHeldItemKind() == HELD_ITEM_KIND_ARTICLE)
            {
                if (GetPlayerHeldArticleId() == ITEM_ARTICLE_JEWEL_OF_TRUTH)
                {
                    UsePlayerHeldItem();
                }
            }
        }
        RemoveAllOwnedArticles(ITEM_ARTICLE_JEWEL_OF_TRUTH);
        if (IsPlayerHoldingNothing() == TRUE)
        {
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_ITEM_OBTAINED);
            ShowPlayerHoldingTool(ITEM_TOOL_GEM_TRUTH);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
        }
        if (GetPlayerHeldToolStackCount() == NEG(-ITEM_TOOL_STACK_NOT_PRESENT))
        {
            SetPlayerHeldTool(ITEM_TOOL_GEM_TRUTH, 1);
        }
        else
        {
            AddToolToRucksack(ITEM_TOOL_GEM_TRUTH, 1);
        }
        VarSet(VAR_JEWELS_OF_TRUTH_REWARD_STATE, EVENT_LIFECYCLE_COMPLETED);
    }
}
