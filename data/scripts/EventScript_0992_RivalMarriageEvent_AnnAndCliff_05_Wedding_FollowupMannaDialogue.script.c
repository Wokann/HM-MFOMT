#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0992_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupMannaDialogue.h"

void EventScript_0992_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupMannaDialogue(void)
{
    if (HasMetNpc(ENTITY_MANNA) == FALSE)
    {
        MarkNpcSpokenTo(ENTITY_MANNA);
    }
    if (WasNpcSpokenToJustNow(ENTITY_MANNA) == FALSE)
    {
        SetEntityFacing(ENTITY_MANNA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_MANNA_NORMAL);
        SetTalkNameplateCharacter(ENTITY_MANNA);
#if defined(I18N) || defined(LANGUAGE_JP)
        ShowSlowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupMannaDialogue_MannaSaysCliffSettlingDownMeansHeCannotMarryAja);
#elif defined(LANGUAGE_US)
        ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupMannaDialogue_MannaSaysCliffSettlingDownMeansHeCannotMarryAja);
#endif
        SetTalkPortrait(TALK_PORTRAIT_MANNA_HAPPY);
        SetTalkNameplateCharacter(ENTITY_MANNA);
#if defined(I18N) || defined(LANGUAGE_JP)
        ShowSlowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupMannaDialogue_MannaRegardsCliffAndAnnAsHerChildren);
#elif defined(LANGUAGE_US)
        ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupMannaDialogue_MannaRegardsCliffAndAnnAsHerChildren);
#endif
        CloseTalkWindow();
        SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
        MarkNpcSpokenTo(ENTITY_MANNA);
    }
    else
    {
        SetEntityFacing(ENTITY_MANNA, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
        OpenTalkWindow();
        SetTalkPortrait(TALK_PORTRAIT_MANNA_AFRAID);
        SetTalkNameplateCharacter(ENTITY_MANNA);
#if defined(I18N) || defined(LANGUAGE_JP)
        ShowSlowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupMannaDialogue_MannaStillHopesAjaReturnsHome);
#elif defined(LANGUAGE_US)
        ShowTalkMessage(gText_RivalMarriageEvent_AnnAndCliff_05_Wedding_FollowupMannaDialogue_MannaStillHopesAjaReturnsHome);
#endif
        CloseTalkWindow();
        SetEntityFacing(ENTITY_MANNA, FACING_RIGHT);
        MarkNpcSpokenTo(ENTITY_MANNA);
    }
}
