#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0166_LocationInteraction_CheckMailboxAndReceiveLetters.h"

void EventScript_0166_LocationInteraction_CheckMailboxAndReceiveLetters(void)
{
    int var_0;
    if (IsPlayerRidingHorse())
    {
        return;
    }
    if (GetWaitingLetterCount() == 0)
    {
        if (IsPlayerHoldingNothing() == TRUE)
        {
            if (VarGet(VAR_SHOP_PURCHASE_COUNT_CYCLIC) == 35)
            {
                if (VarGet(VAR_MAILBOX_RING_OBTAINED) == FALSE)
                {
                    OpenTalkWindow();
                    ShowInstantTalkMessage(gText_LocationInteraction_CheckMailboxAndReceiveLetters_HuhThereIsARingIn);
                    CloseTalkWindow();
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_CheckMailboxAndReceiveLetters_RingObtained);
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RAISE_ARMS);
                    WaitFrames(60);
                    RestorePlayerAfterScriptedAnimation();
                    VarSet(VAR_MAILBOX_RING_OBTAINED, TRUE);
                    if (VarGet(VAR_ANNIVERSARY_RING_OBTAINED) == TRUE && VarGet(VAR_TEN_MILLION_STEPS_RING_OBTAINED) == TRUE && VarGet(VAR_BIRTHDAY_RING_OBTAINED) == TRUE && VarGet(VAR_WEDDING_RING_OBTAINED) == TRUE && VarGet(VAR_MAILBOX_RING_OBTAINED) == TRUE && VarGet(VAR_STARRY_NIGHT_RING_OBTAINED) == TRUE && VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == TRUE && VarGet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE) != TRUE)
                    {
                        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                        FadeInScreenWithoutSceneHook(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_FAST);
                        FadeOutScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                        PlaySoundSequence(AUDIO_START, AUDIO_SFX_HARVEST_GODDESS_APPEARS);
                        OpenTalkWindow();
                        SetTalkNameplateCharacter(ENTITY_HARVEST_GODDESS);
                        SetTalkPortrait(TALK_PORTRAIT_HARVEST_GODDESS_HAPPY);
                        ShowTalkMessage(gText_LocationInteraction_CheckMailboxAndReceiveLetters_AllSevenRingsCompletionAnnouncement);
                        CloseTalkWindow();
                        MarkNpcSpokenTo(ENTITY_HARVEST_GODDESS);
                        VarSet(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, TRUE);
                        FadeInScreen(SCREEN_FADE_STYLE_WHITE, SCREEN_FADE_SPEED_NORMAL);
                    }
                    return;
                }
            }
        }
        OpenTalkWindow();
        ShowInstantTalkMessage(gText_LocationInteraction_CheckMailboxAndReceiveLetters_NoLetterInside);
        CloseTalkWindow();
    }
    else
    {
        for (var_0 = 77; var_0 <= 179; ++var_0)
        {
            if (IsLetterWaiting(var_0) == TRUE)
            {
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                ShowReferencePage(var_0);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                MarkLetterRead(var_0);
            }
        }
        if (IsLetterWaiting(LETTER_STAFF_CREDITS) == TRUE)
        {
            FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            ShowReferencePage(REFERENCE_PAGE_STAFF_CREDITS);
            FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
            MarkLetterRead(LETTER_STAFF_CREDITS);
        }
        if (IsPlayerHoldingNothing() == TRUE)
        {
            if (IsLetterWaiting(LETTER_HARVEST_SPRITE_TEA_PARTY_INVITATION) == TRUE)
            {
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                ShowReferencePage(REFERENCE_PAGE_HARVEST_SPRITE_TEA_PARTY_INVITATION);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                MarkLetterRead(LETTER_HARVEST_SPRITE_TEA_PARTY_INVITATION);
                SetPlayerHeldArticle(ITEM_ARTICLE_HARVEST_SPRITE_INVITATION);
            }
        }
        if (IsPlayerHoldingNothing() == TRUE)
        {
            if (IsLetterWaiting(LETTER_DRAWING_PRIZE) == TRUE)
            {
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                ShowReferencePage(REFERENCE_PAGE_DRAWING_PRIZE);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                MarkLetterRead(LETTER_DRAWING_PRIZE);
                SetPlayerHeldArticle(ITEM_ARTICLE_VANS_FAVORITE);
            }
        }
        if (IsPlayerHoldingNothing() == TRUE)
        {
            if (IsLetterWaiting(LETTER_GIFT_FROM_KAI) == TRUE)
            {
                FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                ShowReferencePage(REFERENCE_PAGE_GIFT_FROM_KAI);
                FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
                MarkLetterRead(LETTER_GIFT_FROM_KAI);
                if (VarGet(VAR_WINTER_THANKSGIVING_RING_OBTAINED) == FALSE)
                {
                    OpenTalkWindow();
                    ShowTalkMessage(gText_LocationInteraction_CheckMailboxAndReceiveLetters_WinterThanksgivingRingIncluded);
                    CloseTalkWindow();
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_RAISE_ARMS);
                    WaitFrames(60);
                    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
                    VarSet(VAR_WINTER_THANKSGIVING_RING_OBTAINED, TRUE);
                }
                SetPlayerHeldFood(ITEM_FOOD_COOKIES);
            }
        }
    }
}
