#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0823_NPCEvent_LouOrRuby_Introduction.h"

void EventScript_0823_NPCEvent_LouOrRuby_Introduction(void)
{
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_LOU_OR_RUBY, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_LOU_OR_RUBY, ANIMATION_LOU_OR_RUBY_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_LOU_OR_RUBY_HAPPY);
    SetTalkNameplateCharacter(ENTITY_LOU_OR_RUBY);
    ShowTalkMessage(gText_NPCEvent_LouOrRuby_Introduction_LouOrRubyIntroducesWeeklyFoodBuyingVisitAtInn);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_LOU_OR_RUBY, FACING_RIGHT);
    SetEntityAnimation(ENTITY_LOU_OR_RUBY, ANIMATION_LOU_OR_RUBY_WALK);
    MoveEntityXTo(ENTITY_LOU_OR_RUBY, X(319), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_LOU_OR_RUBY);
    SetEntityFacing(ENTITY_LOU_OR_RUBY, FACING_UP);
    MoveEntityYTo(ENTITY_LOU_OR_RUBY, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_LOU_OR_RUBY);
    MoveEntityOffMap(ENTITY_LOU_OR_RUBY);
    MarkNpcSpokenTo(ENTITY_LOU_OR_RUBY);
    VarSet(VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
    return;
}
