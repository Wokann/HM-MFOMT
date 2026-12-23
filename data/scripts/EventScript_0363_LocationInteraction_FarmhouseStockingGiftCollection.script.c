#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0363_LocationInteraction_FarmhouseStockingGiftCollection.h"

void EventScript_0363_LocationInteraction_FarmhouseStockingGiftCollection(void)
{
    if (VarGet(VAR_FARMHOUSE_HAS_STOCKING) == TRUE)
    {
        switch (VarGet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID))
        {
            case ITEM_ARTICLE_NONE:
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_NothingInStocking);
                CloseTalkWindow();
                break;
            case ITEM_ARTICLE_MYSTRILE:
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_PresentFoundInside);
                CloseTalkWindow();
                if (IsPlayerHoldingNothing())
                {
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                    SetPlayerHeldWrappedArticle(ITEM_ARTICLE_MYSTRILE);
                    WaitFrames(30);
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_ItsMystrile);
                    CloseTalkWindow();
                    VarSet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID, ITEM_ARTICLE_NONE);
                }
                else
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_MustEmptyHandsBeforeTakingGift);
                    CloseTalkWindow();
                }
                break;
            case ITEM_ARTICLE_ORICHALC:
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_PresentFoundInside);
                CloseTalkWindow();
                if (IsPlayerHoldingNothing())
                {
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                    SetPlayerHeldWrappedArticle(ITEM_ARTICLE_ORICHALC);
                    WaitFrames(30);
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_ItsOrichalc);
                    CloseTalkWindow();
                    VarSet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID, ITEM_ARTICLE_NONE);
                }
                else
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_MustEmptyHandsBeforeTakingGift);
                    CloseTalkWindow();
                }
                break;
            case ITEM_ARTICLE_MOON_STONE:
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_PresentFoundInside);
                CloseTalkWindow();
                if (IsPlayerHoldingNothing())
                {
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                    SetPlayerHeldWrappedArticle(ITEM_ARTICLE_MOON_STONE);
                    WaitFrames(30);
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_ItsAMoonStone);
                    CloseTalkWindow();
                    VarSet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID, ITEM_ARTICLE_NONE);
                }
                else
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_MustEmptyHandsBeforeTakingGift);
                    CloseTalkWindow();
                }
                break;
            case ITEM_ARTICLE_SAND_ROSE:
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_PresentFoundInside);
                CloseTalkWindow();
                if (IsPlayerHoldingNothing())
                {
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                    SetPlayerHeldWrappedArticle(ITEM_ARTICLE_SAND_ROSE);
                    WaitFrames(30);
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_ItsSandRose);
                    CloseTalkWindow();
                    VarSet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID, ITEM_ARTICLE_NONE);
                }
                else
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_MustEmptyHandsBeforeTakingGift);
                    CloseTalkWindow();
                }
                break;
            case ITEM_ARTICLE_ALEXANDRITE:
                OpenTalkWindow();
                ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_PresentFoundInside);
                CloseTalkWindow();
                if (IsPlayerHoldingNothing())
                {
                    PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
                    SetPlayerHeldWrappedArticle(ITEM_ARTICLE_ALEXANDRITE);
                    WaitFrames(30);
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_ItsAlexandrite);
                    CloseTalkWindow();
                    VarSet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID, ITEM_ARTICLE_NONE);
                }
                else
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_MustEmptyHandsBeforeTakingGift);
                    CloseTalkWindow();
                }
                break;
        }
    }
    else
    {
        OpenTalkWindow();
        ShowTalkMessage(gText_LocationInteraction_FarmhouseStockingGiftCollection_StockingHook);
        CloseTalkWindow();
    }
}
