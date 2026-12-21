#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0730_NPCEvent_Manna_FlattersJeff.h"

void EventScript_0730_NPCEvent_Manna_FlattersJeff(void)
{
    EnableScriptedNpcControl();
    ChangeMap(MAP_SUPERMARKET, X(228), Y(152));
    SetEntityPosition(ENTITY_PLAYER, X(228), Y(152), FACING_UP);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_JEFF, X(228), Y(112), FACING_DOWN);
    SetEntityAnimation(ENTITY_JEFF, ANIMATION_JEFF_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_JeffGreetsPlayerAtCounter);
    CloseTalkWindow();
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_LOWER_HEAD);
    WaitFrames(30);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_MANNA, X(144), Y(288), FACING_UP);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_WALK);
    MoveEntityYTo(ENTITY_MANNA, Y(208), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_MANNA);
    SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
    MoveEntityXTo(ENTITY_MANNA, X(208), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_MANNA);
    SetEntityFacing(ENTITY_MANNA, FACING_UP);
    MoveEntityYTo(ENTITY_MANNA, Y(152), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_MANNA);
    SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_MannaGreetsPlayer);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_MannaExplainsShoppingAndDinnerErrand);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_MANNA, FACING_UP);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_MannaOrdersRiceBallAndCurryPowder);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_NORMAL);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_JeffAsksMannaToWaitForHerOrder);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_MANNA, ENTITY_EMOTE_EXCLAMATION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_MannaComplimentsJeffsAppearance);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_ANGRY);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_JeffReactsInSurprise);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_MannaInsistsJeffLooksFit);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_JEFF, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_ANGRY);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_JeffAcceptsCompliment);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_MannaFlirtsAndAsksPrice);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_JeffOffersHalfPrice);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_MannaThanksJeffAndComparesDuke);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_JEFF_HAPPY);
    SetTalkNameplateCharacter(ENTITY_JEFF);
    ShowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_JeffIsFlatteredByMannasPraise);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_FlattersJeff_MannaRevealsFlatteryDiscountStrategy);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_PLAYER, ENTITY_EMOTE_THINKING, FALSE);
    WaitFrames(60);
    MarkNpcSpokenTo(ENTITY_MANNA);
    EnableScriptedNpcControl();
    VarSet(VAR_MANNA_FLATTERS_JEFF_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_MANNA, EventScript_0732_NPCEvent_Manna_FlattersJeff_FollowupMannaDialogue);
    SetEntityEventScript(ENTITY_JEFF, EventScript_0731_NPCEvent_Manna_FlattersJeff_FollowupJeffDialogue);
    return;
}
