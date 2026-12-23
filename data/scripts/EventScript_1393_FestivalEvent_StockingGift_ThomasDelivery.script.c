#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1393_FestivalEvent_StockingGift_ThomasDelivery.h"

void EventScript_1393_FestivalEvent_StockingGift_ThomasDelivery(void)
{
    PlayBGM(AUDIO_START_WEAK, AUDIO_AMBIENCE_NIGHT);
    switch (VarGet(VAR_FARMHOUSE_UPGRADE_LEVEL))
    {
        case FARMHOUSE_UPGRADE_ORIGINAL:
            ChangeMap(MAP_FARMHOUSE, X(200), Y(48));
            SetEntityPosition(ENTITY_PLAYER, X(200), Y(NEG(46)), FACING_DOWN);
            break;
        case FARMHOUSE_UPGRADE_FIRST_EXTENSION:
            ChangeMap(MAP_FARMHOUSE, X(320), Y(48));
            SetEntityPosition(ENTITY_PLAYER, X(320), Y(NEG(46)), FACING_DOWN);
            break;
        case FARMHOUSE_UPGRADE_SECOND_EXTENSION:
            ChangeMap(MAP_FARMHOUSE, X(384), Y(48));
            SetEntityPosition(ENTITY_PLAYER, X(384), Y(NEG(46)), FACING_DOWN);
            break;
    }
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_SLEEPING_IN_BED);
    if (VarGet(VAR_RICK_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
    {
        SetEntityPosition(ENTITY_RICK, X(440), Y(NEG(48)), FACING_DOWN);
        SetEntityAnimation(ENTITY_RICK, ANIMATION_RICK_IN_BED);
    }
    else
    {
        if (VarGet(VAR_KAI_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
        {
            SetEntityPosition(ENTITY_KAI, X(440), Y(NEG(48)), FACING_DOWN);
            SetEntityAnimation(ENTITY_KAI, ANIMATION_KAI_IN_BED);
        }
        else
        {
            if (VarGet(VAR_CLIFF_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
            {
                SetEntityPosition(ENTITY_CLIFF, X(440), Y(NEG(48)), FACING_DOWN);
                SetEntityAnimation(ENTITY_CLIFF, ANIMATION_CLIFF_IN_BED);
            }
            else
            {
                if (VarGet(VAR_GRAY_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                {
                    SetEntityPosition(ENTITY_GRAY, X(440), Y(NEG(48)), FACING_DOWN);
                    SetEntityAnimation(ENTITY_GRAY, ANIMATION_GRAY_IN_BED);
                }
                else
                {
                    if (VarGet(VAR_DOCTOR_MARRIAGE_STATE) == MARRIAGE_STATE_MARRIED)
                    {
                        SetEntityPosition(ENTITY_DOCTOR, X(440), Y(NEG(48)), FACING_DOWN);
                        SetEntityAnimation(ENTITY_DOCTOR, ANIMATION_DOCTOR_IN_BED);
                    }
                    else
                    {
                        if (VarGet(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                        {
                            SetEntityPosition(ENTITY_WON, X(440), Y(NEG(48)), FACING_DOWN);
                            SetEntityAnimation(ENTITY_WON, ANIMATION_WON_IN_BED);
                        }
                        else
                        {
                            if (VarGet(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
                            {
                                SetEntityPosition(ENTITY_GOURMET, X(440), Y(NEG(48)), FACING_DOWN);
                                SetEntityAnimation(ENTITY_GOURMET, ANIMATION_GOURMET_IN_BED);
                            }
                        }
                    }
                }
            }
        }
    }
    if (VarGet(VAR_KAI_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_CLIFF_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_RICK_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GRAY_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_WON_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED || VarGet(VAR_KAPPA_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
    {
        if (VarGet(VAR_CHILD_AGE_DAYS) >= CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START)
        {
            SetEntityPosition(ENTITY_CHILD, X(416), Y(NEG(48)), FACING_DOWN);
            SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_SLEEPING);
        }
        else
        {
            SetEntityPosition(ENTITY_CHILD, X(416), Y(NEG(48)), FACING_DOWN);
            SetEntityAnimation(ENTITY_CHILD, ANIMATION_CHILD_INFANT_SLEEPING);
        }
    }
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    VarSet(VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    WaitFrames(60 * 2);
    FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    MarkNpcSpokenTo(ENTITY_THOMAS);
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_THOMAS);
    if (VarGet(VAR_FARMHOUSE_HAS_STOCKING) == FALSE)
    {
        ShowTalkMessage(gText_FestivalEvent_StockingGift_ThomasDelivery_NoStockingInstalled);
        CloseTalkWindow();
        VarSet(VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
        JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
    }
    else
    {
        if (VarGet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID) == ITEM_ARTICLE_NONE)
        {
            ShowTalkMessage(gText_FestivalEvent_StockingGift_ThomasDelivery_GiftPlacedInEmptyStocking);
            CloseTalkWindow();
            VarSet(VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
            switch (VarGet(VAR_THOMAS_STOCKING_GIFT_SELECTION))
            {
                case THOMAS_STOCKING_GIFT_NONE:
                case THOMAS_STOCKING_GIFT_MYSTRILE:
                    VarSet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID, ITEM_ARTICLE_MYSTRILE);
                    break;
                case THOMAS_STOCKING_GIFT_ORICHALC:
                    VarSet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID, ITEM_ARTICLE_ORICHALC);
                    break;
                case THOMAS_STOCKING_GIFT_MOON_STONE:
                    VarSet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID, ITEM_ARTICLE_MOON_STONE);
                    break;
                case THOMAS_STOCKING_GIFT_SAND_ROSE:
                    VarSet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID, ITEM_ARTICLE_SAND_ROSE);
                    break;
                case THOMAS_STOCKING_GIFT_ALEXANDRITE:
                    VarSet(VAR_FARMHOUSE_STOCKING_ARTICLE_ID, ITEM_ARTICLE_ALEXANDRITE);
                    break;
            }
            VarSet(VAR_THOMAS_STOCKING_GIFT_SELECTION, THOMAS_STOCKING_GIFT_NONE);
            AddNpcFriendship(ENTITY_THOMAS, 20);
            JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
        }
        else
        {
            ShowTalkMessage(gText_FestivalEvent_StockingGift_ThomasDelivery_ExistingGiftBlocksDelivery);
            CloseTalkWindow();
            VarSet(VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
            VarSet(VAR_THOMAS_STOCKING_GIFT_SELECTION, THOMAS_STOCKING_GIFT_NONE);
            JumpToScript(EventScript_1056_SystemEvent_PreserveLocationAndAdvanceToNextDay);
        }
    }
}
