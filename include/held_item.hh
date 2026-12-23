#ifndef HELD_ITEM_HH
#define HELD_ITEM_HH

#include "prelude.h"
#include "constants/inventory.h"

#include "rucksack_item.hh"

struct HeldItem
{
    HeldItem();

    HeldItemKind GetKind() const;
    Article GetArticle() const;

    union PACKED Inner
    {
        struct
        {
            u8 id;
            i8 stamina_bonus;
            i8 fatigue_bonus;
        } food;

        struct
        {
            u8 id;
        } article;

        struct
        {
            u8 slot;
        } chicken;

        u16 actor_graphic_index;
    };

    // HELD_ITEM_KIND_NONE is a script result, never a stored kind.
    u32 kind : 3;
    bool wrapped : 1;
    STRUCT_PAD(0x01, 0x02);
    Inner inner;
};


EC bool IsHeldItemEmpty(HeldItem const * self);
EC Food GetHeldFood(HeldItem const * self);
EC RucksackItem MakeRucksackItemFromHeldItem(HeldItem const * self);
EC bool IsHeldItemWrapped(HeldItem const * self);
EC bool TryWrapHeldItem(HeldItem * self);
EC void ClearHeldItem(HeldItem * self);
EC void SetHeldFood(HeldItem * self, Food food);
EC void SetHeldArticle(HeldItem * self, Article article);
// A missing, wrong-kind or out-of-range chicken slot returns -1.
EC int GetHeldChickenSlot(HeldItem const * self);
EC int GetHeldActorGraphicIndex(HeldItem const * self);
EC void SetHeldDog(HeldItem * self);
EC void SetHeldBasket(HeldItem * self);
// Preserve the native modulo-eight selection, rather than clamping the slot.
EC void SetHeldChickenSlot(HeldItem * self, fu8 slot);
EC void SetHeldItemFromRucksack(HeldItem * self, RucksackItem rucksack_item);
EC void SetHeldActorGraphicIndex(HeldItem * self, int graphic_index);

#endif // HELD_ITEM_HH
