#ifndef PLAYER_ACTOR_LIFETIMES_HH
#define PLAYER_ACTOR_LIFETIMES_HH

#include "entity_actor.hh"
#include "utility/vec2.hh"

struct GameObject;
struct PlayerActor;
struct GameStateSaveImage;
struct RucksackItem;
struct Food;
struct FishingCatchResult;

#pragma interface "player_actor_lifetimes.hh"
// The native ordinary-player base adds 29 pure virtual operations to AActorEntity.
// Its constructor restores the saved actor location. Unknown byte flags retain
// their slot names until their gameplay meaning is established.
struct PlayerActorBase : AActorEntity {
    PlayerActorBase(GameObject * world, GameStateSaveImage * save);

    /* vt+3C */ virtual u8 vfunc_3C() const = 0;
    /* vt+40 */ virtual bool IsRidingHorse() const = 0;
    /* vt+44 */ virtual bool IsHoldingTool() = 0;
    /* vt+48 */ virtual bool TryShipHeldItem() = 0;
    /* vt+4C */ virtual void ThrowHeldItem() = 0;
    /* vt+50 */ virtual void UseHeldItem() = 0;
    /* vt+54 */ virtual void ClearHeldItem() = 0;
    /* vt+58 */ virtual void EatFood(Food const & food) = 0;
    /* vt+5C */ virtual bool SetHeldItem(RucksackItem const & item, bool wrapped) = 0;
    /* vt+60 */ virtual bool GiveBasket() = 0;
    /* vt+64 */ virtual bool ChangeStaminaAndFatigue(i32 stamina_delta, i32 fatigue_delta) = 0;
    /* vt+68 */ virtual void BeginHoldingActorGraphic(u16 animation_id) = 0;
    // Paired player hooks prepare and restore direct script animation control.
    /* vt+6C */ virtual void PrepareForScriptedAnimation() = 0;
    /* vt+70 */ virtual void RestoreAfterScriptedAnimation() = 0;
    /* vt+74 */ virtual void ShowHoldingTool(i32 tool_id) = 0;
    /* vt+78 */ virtual i32 GetInteractingAnimalIndex() = 0;
    /* vt+7C */ virtual void ObtainMysticBerry() = 0;
    /* vt+80 */ virtual void ObtainPowerBerry() = 0;
    /* vt+84 */ virtual i32 GetPresentedItemKind() = 0;
    /* vt+88 */ virtual i32 GetPresentedItemId() = 0;
    /* vt+8C */ virtual i32 IsPresentedItemGiftWrapped() = 0;
    /* vt+90 */ virtual FishingCatchResult const * GetCaughtFish() = 0;
    // Native byte getter at +0xC1; its gameplay role remains unknown.
    /* vt+94 */ virtual u8 vfunc_94() const = 0;
    // World clock guard, distinct from the player update-suspension byte.
    /* vt+98 */ virtual bool IsClockPausedByAction() = 0;
    /* vt+9C */ virtual void SetUpdateSuspended(u8 suspended) = 0;
    /* vt+A0 */ virtual u8 GetUpdateSuspended() const = 0;
    /* vt+A4 */ virtual void vfunc_A4() = 0;
    /* vt+A8 */ virtual void EnterHotSpringBathingState() = 0;
    /* vt+AC */ virtual void ExitHotSpringBathingState() = 0;
};

#endif // PLAYER_ACTOR_LIFETIMES_HH
