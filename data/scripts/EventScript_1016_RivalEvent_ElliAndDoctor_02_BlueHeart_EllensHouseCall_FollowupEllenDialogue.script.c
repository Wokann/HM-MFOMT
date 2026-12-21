#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_1016_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_FollowupEllenDialogue.h"

void EventScript_1016_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_FollowupEllenDialogue(void)
{
    SetEntityFacing(ENTITY_ELLEN, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_ELLEN_HAPPY);
    SetTalkNameplateCharacter(ENTITY_ELLEN);
    ShowTalkMessage(gText_RivalEvent_ElliAndDoctor_02_BlueHeart_EllensHouseCall_FollowupEllenDialogue_EllenIsGratefulToElliAndDoctor);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_ELLEN, FACING_DOWN);
    MarkNpcSpokenTo(ENTITY_ELLEN);
}
