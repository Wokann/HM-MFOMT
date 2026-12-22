#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

void EventScript_0094_LocationTransition_ExitHotSpringBathingRoute(void)
{
    ExitHotSpringBathingState();
    PanCameraTo(X(856), Y(536), CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE);
    SetEntityFacing(ENTITY_PLAYER, FACING_LEFT);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_THROWN_ITEM_LANDS);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_ENTER_OR_EXIT_HOT_SPRING);
    MoveEntityXTo(ENTITY_PLAYER, X(856), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    WaitFrames(30);
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
    OpenDoor(DOOR_HOT_SPRING_ENTRANCE);
    SetEntityFacing(ENTITY_PLAYER, FACING_DOWN);
    SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
    MoveEntityYTo(ENTITY_PLAYER, Y(536), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
    WaitForEntityMovement(ENTITY_PLAYER);
    WaitForCameraMovement();
    PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
    CloseDoor(DOOR_HOT_SPRING_ENTRANCE);
}
