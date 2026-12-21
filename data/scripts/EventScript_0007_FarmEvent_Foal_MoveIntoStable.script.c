#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0007_FarmEvent_Foal_MoveIntoStable.h"

void EventScript_0007_FarmEvent_Foal_MoveIntoStable(void)
{
    CreateFarmHorse(FALSE, ANIMAL_HORSE_AGE_STAGE_ADULT, MAP_FARM, X(196), Y(145));
    SetEntityPosition(ENTITY_PLAYER, X(228), Y(120), FACING_DOWN);
    if (IsPlayerHoldingNothing() == TRUE)
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_EMPTY_HANDED);
    }
    else
    {
        SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_IDLE_HOLDING_ITEM);
    }
    SetEntityPosition(ENTITY_BARLEY, X(228), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    SetEntityPosition(ENTITY_FARM_HORSE, X(196), Y(145), FACING_UP);
    SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_IDLE);
    FadeInScreen(SCREEN_FADE_STYLE_BLACK_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_FarmEvent_Foal_MoveIntoStable_Barley_ReprimandsHorseName);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_BARLEY, FACING_LEFT);
    WaitFrames(30);
    SetEntityFacing(ENTITY_BARLEY, FACING_UP);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_FarmEvent_Foal_MoveIntoStable_Barley_ExplainsFoalNeedsHome);
    CloseTalkWindow();
    FadeOutScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenNameEntry(NAME_ENTRY_HORSE, NAME_ENTRY_SINGLETON_SLOT);
    FadeInScreen(SCREEN_FADE_STYLE_WHITE_MOSAIC, SCREEN_FADE_SPEED_NORMAL);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_FarmEvent_Foal_MoveIntoStable_Barley_MovesFoalToStable);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_BARLEY, FACING_RIGHT);
    SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
    MoveEntityXTo(ENTITY_BARLEY, X(500), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    SetEntityFacing(ENTITY_FARM_HORSE, FACING_RIGHT);
    SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_WALK);
    MoveEntityXTo(ENTITY_FARM_HORSE, X(500), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    WaitForEntityMovement(ENTITY_FARM_HORSE);
    SetEntityAnimation(ENTITY_FARM_HORSE, ANIMATION_FARM_HORSE_IDLE);
    RelocateEntityToMap(ENTITY_FARM_HORSE, MAP_HORSE_STABLE, X(84), Y(124));
    SetEntityFacing(ENTITY_BARLEY, FACING_LEFT);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
    MoveEntityXTo(ENTITY_BARLEY, X(335), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    WaitFrames(30);
    OpenTalkWindow();
    SetTalkPortrait(TALK_PORTRAIT_BARLEY_NORMAL);
    SetTalkNameplateCharacter(ENTITY_BARLEY);
    ShowTalkMessage(gText_FarmEvent_Foal_MoveIntoStable_Barley_HorseCareReminder);
    CloseTalkWindow();
    SetEntityFacing(ENTITY_BARLEY, FACING_UP);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_WALK);
    MoveEntityYTo(ENTITY_BARLEY, Y(0), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_BARLEY);
    SetEntityAnimation(ENTITY_BARLEY, ANIMATION_BARLEY_IDLE);
    MoveEntityOffMap(ENTITY_BARLEY);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    VarSet(VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE, EVENT_LIFECYCLE_COMPLETED);
}
