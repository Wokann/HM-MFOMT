#include "mfomt_constants.h"
#include "mfomt_callables.h"
#include "mfomt_scripts.h"

#include "EventScript_0093_LocationInteraction_EnterHotSpring.h"

void EventScript_0093_LocationInteraction_EnterHotSpring(void)
{
    if (GetEntityFacing(ENTITY_PLAYER) == FACING_UP)
    {
        if (IsPlayerHoldingNothing() == TRUE)
        {
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_WALK_EMPTY_HANDED);
            MoveEntityXTo(ENTITY_PLAYER, X(856), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            PanCameraTo(X(912), Y(472), CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_OPEN_DOOR);
            OpenDoor(DOOR_HOT_SPRING_ENTRANCE);
            MoveEntityYTo(ENTITY_PLAYER, Y(472), ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_CLOSE_DOOR);
            CloseDoor(DOOR_HOT_SPRING_ENTRANCE);
            WaitFrames(30);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_ENTER_HOT_SPRING);
            SetEntityFacing(ENTITY_PLAYER, FACING_RIGHT);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_ENTER_OR_EXIT_HOT_SPRING);
            MoveEntityXTo(ENTITY_PLAYER, X(912), ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME);
            WaitForEntityMovement(ENTITY_PLAYER);
            SetEntityAnimation(ENTITY_PLAYER, ANIMATION_PLAYER_BATHE_IN_HOT_SPRING);
            PlaySoundSequence(AUDIO_START, AUDIO_SFX_THROWN_ITEM_LANDS);
            WaitForCameraMovement();
            EnterHotSpringBathingState();
        }
        else
        {
            OpenTalkWindow();
            ShowTalkMessage(gText_LocationInteraction_EnterHotSpring_CannotEnterWhileHoldingItem);
            CloseTalkWindow();
        }
    }
}
