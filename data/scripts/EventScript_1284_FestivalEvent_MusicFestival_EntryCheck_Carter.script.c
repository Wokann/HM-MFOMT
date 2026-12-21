#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1284_FestivalEvent_MusicFestival_EntryCheck_Carter.h"

void EventScript_1284_FestivalEvent_MusicFestival_EntryCheck_Carter(void)
{
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_CARTER);
    if (IsPlayerHoldingNothing())
    {
        SetTalkPortrait(TALK_PORTRAIT_CARTER_HAPPY);
        ShowTalkMessage(gText_FestivalEvent_MusicFestival_EntryCheck_Carter_IveBeenWaitingForYouEverybody);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_CARTER);
        FadeOutScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
        VarSet(VAR_MUSIC_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INITIAL);
        JumpToScript(EventScript_1285_FestivalEvent_MusicFestival_Opening);
    }
    else
    {
        SetTalkPortrait(TALK_PORTRAIT_CARTER_NORMAL);
        ShowTalkMessage(gText_FestivalEvent_MusicFestival_EntryCheck_Carter_ImSorryButYouCantBring);
        CloseTalkWindow();
        MarkNpcSpokenTo(ENTITY_CARTER);
        VarSet(VAR_MUSIC_FESTIVAL_ACTIVE, FESTIVAL_PHASE_INACTIVE);
    }
}
