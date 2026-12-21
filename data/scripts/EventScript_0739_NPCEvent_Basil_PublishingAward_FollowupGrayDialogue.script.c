#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0739_NPCEvent_Basil_PublishingAward_FollowupGrayDialogue.h"

void EventScript_0739_NPCEvent_Basil_PublishingAward_FollowupGrayDialogue(void)
{
    SetEntityFacing(ENTITY_GRAY, GetOppositeFacing(GetEntityFacing(ENTITY_PLAYER)));
    OpenTalkWindow();
    SetTalkNameplateCharacter(ENTITY_GRAY);
    SetTalkPortrait(TALK_PORTRAIT_GRAY_HAPPY);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_FollowupGrayDialogue_GrayPraisesBasilsTalent);
    SetTalkPortrait(TALK_PORTRAIT_GRAY_BLUSHING);
    ShowTalkMessage(gText_NPCEvent_Basil_PublishingAward_FollowupGrayDialogue_GrayExpressesFamilyPride);
    CloseTalkWindow();
    MarkNpcSpokenTo(ENTITY_GRAY);
    SetEntityFacing(ENTITY_GRAY, FACING_UP);
    return;
}
