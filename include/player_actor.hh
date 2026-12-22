#ifndef PLAYER_ACTOR_HH
#define PLAYER_ACTOR_HH

#include "player_actor_lifetimes.hh"

struct AnimalActor;
typedef bool (AnimalActor::*AnimalInteractionPredicate)() const;

#pragma interface "player_actor.hh"

struct PlayerActor : PlayerActorBase {
    PlayerActor(GameObject * world, GameStateSaveImage * save);
    virtual ~PlayerActor();
    virtual void Update(EntityUpdateContext const & context);
    virtual Box GetBox() const;
    virtual EntityVisualController * CreateVisualController();
    virtual void vfunc_10();
    virtual void UpdateWhileSuspended(EntityUpdateContext const & context);
    virtual void SuspendNormalUpdates();
    virtual void ResumeNormalUpdates();

    /* vt+3C */ virtual u8 vfunc_3C() const;
    /* vt+40 */ virtual bool IsRidingHorse() const;
    /* vt+44 */ virtual bool IsHoldingTool();
    /* vt+48 */ virtual bool TryShipHeldItem();
    /* vt+4C */ virtual void ThrowHeldItem();
    /* vt+50 */ virtual void UseHeldItem();
    /* vt+54 */ virtual void ClearHeldItem();
    /* vt+58 */ virtual void EatFood(Food const & food);
    /* vt+5C */ virtual bool SetHeldItem(RucksackItem const & item, bool wrapped);
    /* vt+60 */ virtual bool GiveBasket();
    /* vt+64 */ virtual bool ChangeStaminaAndFatigue(i32 stamina_delta, i32 fatigue_delta);
    /* vt+68 */ virtual void BeginHoldingActorGraphic(u16 animation_id);
    // Paired player hooks prepare and restore direct script animation control.
    /* vt+6C */ virtual void PrepareForScriptedAnimation();
    /* vt+70 */ virtual void RestoreAfterScriptedAnimation();
    /* vt+74 */ virtual void ShowHoldingTool(i32 tool_id);
    /* vt+78 */ virtual i32 GetInteractingAnimalIndex();
    /* vt+7C */ virtual void ObtainMysticBerry();
    /* vt+80 */ virtual void ObtainPowerBerry();
    /* vt+84 */ virtual i32 GetPresentedItemKind();
    /* vt+88 */ virtual i32 GetPresentedItemId();
    /* vt+8C */ virtual i32 IsPresentedItemGiftWrapped();
    // The caller borrows the catch stored on the player.
    /* vt+90 */ virtual FishingCatchResult const * GetCaughtFish();
    // Native byte getter at +0xC1; its gameplay role remains unknown.
    /* vt+94 */ virtual u8 vfunc_94() const;
    // World clock guard, distinct from the player update-suspension byte.
    /* vt+98 */ virtual bool IsClockPausedByAction();
    /* vt+9C */ virtual void SetUpdateSuspended(u8 suspended);
    /* vt+A0 */ virtual u8 GetUpdateSuspended() const;
    /* vt+A4 */ virtual void vfunc_A4();
    /* vt+A8 */ virtual void EnterHotSpringBathingState();
    /* vt+AC */ virtual void ExitHotSpringBathingState();
};

struct PlayerToolActionParameters
{
    u16 animation;
    u16 sound;
    i8 stamina_delta;
    i8 cursed_stamina_delta;
    u8 unk_06;
    u8 unk_07;
};

extern "C" char const gText_NotAvailable[];
extern "C" u32 const gPlayerCollisionEntitySlots[];
extern "C" u32 const gRunningPlayerCollisionEntitySlots[];
extern "C" u16 const gPlayerToolChargeAnimations[6][7];
extern "C" PlayerToolActionParameters const gPlayerToolActionParameters[6][7];
extern "C" AnimalInteractionPredicate const gAnimalToolHitPredicate;
extern "C" u8 const gPlayerToolEffectReachByChargeLevel[];
extern "C" u8 const gPlayerFootstepIntervalsByMovementMode[];
extern "C" AnimalInteractionPredicate const gCowMiraclePotionPredicate;
extern "C" AnimalInteractionPredicate const gSheepMiraclePotionPredicate;
extern "C" AnimalInteractionPredicate const gAnimalBrushPredicate;
extern "C" AnimalInteractionPredicate const gAnimalMilkPredicate;
extern "C" AnimalInteractionPredicate const gAnimalShearPredicate;
extern "C" AnimalInteractionPredicate const gAnimalMedicinePredicate;
extern "C" u8 const gWateringCanCapacityByTier[];
extern "C" u32 const gSpringMineCollectionProducts[9];
extern "C" u32 const gLakeMineCollectionProducts[14];
extern "C" i32 const gPlayerSpritePaletteKinds[3];
extern "C" i32 const gFarmingTutorialPlayerSpritePaletteKinds[];
extern "C" u8 const gPlayerToolSpiralRanks[][15];

extern char const gCppRuntimeError_AnimalDataSecond[];

#endif // PLAYER_ACTOR_HH
