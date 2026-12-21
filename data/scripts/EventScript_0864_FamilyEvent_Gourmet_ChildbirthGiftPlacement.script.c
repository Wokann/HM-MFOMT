#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0864_FamilyEvent_Gourmet_ChildbirthGiftPlacement.h"

void EventScript_0864_FamilyEvent_Gourmet_ChildbirthGiftPlacement(void)
{
    SetEntityFacing(ENTITY_GOURMET, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GOURMET);
    if (IsPlayerHoldingNothing())
    {
        SetTalkPortrait(TALK_PORTRAIT_GOURMET_HAPPY);
        ShowTalkMessage(gText_FamilyEvent_Gourmet_ChildbirthGiftPlacement_ItsDelicious);
        CloseTalkWindow();
        WaitFrames(30);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_PREPARE_TO_HOLD_ITEM);
        PlaySoundSequence(AUDIO_START, AUDIO_SFX_PICK_UP_ITEM);
        SetPlayerHeldFood(ITEM_FOOD_RELAXATION_TEA);
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
        DisableScriptedNpcControl();
        ClearEntityEventScript(ENTITY_GOURMET);
        if (VarGet(VAR_GOURMET_CHILDBIRTH_EVENT_STATE) == EVENT_LIFECYCLE_COMPLETED)
        {
            ClearEntityEventScript(ENTITY_CHILD);
        }
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        ChangeMap(MAP_FARMHOUSE, X(327), Y(112));
        SetEntityPosition(ENTITY_PLAYER, X(327), Y(112), FACING_LEFT);
        FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_GOURMET_NORMAL);
        ShowTalkMessage(gText_FamilyEvent_Gourmet_ChildbirthGiftPlacement_IAskedYouToPutThat);
        CloseTalkWindow();
    }
    MarkNpcSpokenTo(ENTITY_GOURMET);
    SetEntityFacing(ENTITY_GOURMET, FACING_DOWN);
}
