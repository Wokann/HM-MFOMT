#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0011_FarmEvent_Cow_DoingWellMessage.h"

void EventScript_0011_FarmEvent_Cow_DoingWellMessage(void)
{
    OpenTalkWindow();
    ShowTalkMessage(gText_FarmEvent_Cow_DoingWellMessage);
    CloseTalkWindow();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_COW_MOO);
}
