#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0765_NPCEvent_Manna_AjasDepartureAdviceFromFriends.h"

void EventScript_0765_NPCEvent_Manna_AjasDepartureAdviceFromFriends(void)
{
    ChangeMap(MAP_ROSE_SQUARE, X(341), Y(114));
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_SASHA, X(328), Y(81), FACING_DOWN);
    SetEntityAnimation(ENTITY_SASHA, ANIMATION_SASHA_IDLE);
    SetEntityPosition(ENTITY_MANNA, X(328), Y(129), FACING_UP);
    SetEntityAnimation(ENTITY_MANNA, ANIMATION_MANNA_IDLE);
    SetEntityPosition(ENTITY_ANNA, X(359), Y(96), FACING_LEFT);
    SetEntityAnimation(ENTITY_ANNA, ANIMATION_ANNA_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_MannaRequestsAdviceAboutAja);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_SASHA, ENTITY_EMOTE_QUESTION, FALSE);
    ShowEntityEmote(ENTITY_ANNA, ENTITY_EMOTE_QUESTION, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_SashaAsksWhatTroublesManna);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_MannaNamesAjaAsConcern);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_AnnaSaysSheHasNeverMetAja);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_MANNA);
#if defined(UNIFY_REGIONS) || defined(REGION_JP)
    ShowSlowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_MannaExplainsAjaLeftAfterArgumentWithDuke);
#elif defined(REGION_US)
    ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_MannaExplainsAjaLeftAfterArgumentWithDuke);
#endif
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_AnnaReactsToAjasDeparture);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_SashaAsksWhetherAjaKeepsInTouch);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_AFRAID);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_MannaWantsAjaToReturnAndReconcile);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_NORMAL);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_SashaRespondsToMannasConcern);
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_SashaOffersToCallAja);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_AnnaSupportsSashasPlan);
    CloseTalkWindow();
    ShowEntityEmote(ENTITY_MANNA, ENTITY_EMOTE_HAPPY, FALSE);
    WaitFrames(60);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_MannaThanksFriendsForAdvice);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_SASHA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_SASHA);
    ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_SashaSaysFriendsHelpEachOther);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ANNA);
    ShowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_AnnaReassuresManna);
    CloseTalkWindow();
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
    SetTalkNameplateCharacter(ENTITY_MANNA);
    ShowSlowTalkMessage(gText_NPCEvent_Manna_AjasDepartureAdviceFromFriends_MannaThanksFriendsAgain);
    CloseTalkWindow();
    EnableScriptedNpcControl();
    PanCameraTo(X(220), Y(432), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    WaitForCameraMovement();
    VarSet(VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE, EVENT_LIFECYCLE_IN_PROGRESS);
    SetEntityEventScript(ENTITY_SASHA, EventScript_0766_NPCEvent_Manna_AjasDepartureAdviceFromFriends_FollowupSashaDialogue);
    SetEntityEventScript(ENTITY_ANNA, EventScript_0767_NPCEvent_Manna_AjasDepartureAdviceFromFriends_FollowupAnnaDialogue);
    SetEntityEventScript(ENTITY_MANNA, EventScript_0768_NPCEvent_Manna_AjasDepartureAdviceFromFriends_FollowupMannaDialogue);
}
