#include "constants/animals.h"
#include "constants/articles.h"
#include "constants/food.h"
#include "coop.hh"
#include "held_item.hh"

HeldItem::HeldItem()
{
    kind = HELD_ITEM_KIND_ACTOR_GRAPHIC;
    wrapped = 0;
    inner.actor_graphic_index = UINT16_MAX;
}

EC bool IsHeldItemEmpty(HeldItem const * self)
{
    switch (self->kind)
    {
        default:
            return true;

        case HELD_ITEM_KIND_FOOD:
            return self->inner.food.id >= ITEM_FOOD_NONE;

        case HELD_ITEM_KIND_ARTICLE:
            return self->inner.article.id >= ITEM_ARTICLE_NONE;

        case HELD_ITEM_KIND_DOG:
            return false;

        case HELD_ITEM_KIND_CHICKEN:
            return self->inner.chicken.slot >= Coop::MAX_CAPACITY;

        case HELD_ITEM_KIND_BASKET:
            return false;

        case HELD_ITEM_KIND_ACTOR_GRAPHIC:
            return self->inner.actor_graphic_index == 0xFFFF;
    }
}

HeldItemKind HeldItem::GetKind() const
{
    return static_cast<HeldItemKind>(kind);
}

EC Food GetHeldFood(HeldItem const * self)
{
    if (self->kind == HELD_ITEM_KIND_FOOD && self->inner.food.id < ITEM_FOOD_NONE)
    {
        Food food(self->inner.food.id);

        food.AddBonuses(self->inner.food.stamina_bonus, self->inner.food.fatigue_bonus);

        return food;
    }

    return Food(ITEM_FOOD_NONE);
}

Article HeldItem::GetArticle() const
{
    if (kind == HELD_ITEM_KIND_ARTICLE && inner.article.id < ITEM_ARTICLE_NONE)
    {
        return Article(inner.article.id);
    }

    return Article(ITEM_ARTICLE_NONE);
}

EC RucksackItem MakeRucksackItemFromHeldItem(HeldItem const * self)
{
    if (self->kind == HELD_ITEM_KIND_FOOD && self->inner.food.id < ITEM_FOOD_NONE)
    {
        Food food(self->inner.food.id);

        food.AddBonuses(self->inner.food.stamina_bonus, self->inner.food.fatigue_bonus);

        RucksackItem rucksack_item(food);

        if (self->wrapped)
        {
            rucksack_item.TryWrap();
        }

        return rucksack_item;
    }

    if (self->kind == HELD_ITEM_KIND_ARTICLE && self->inner.food.id < ITEM_ARTICLE_NONE)
    {
        Article article(self->inner.article.id);

        RucksackItem rucksack_item(article);

        if (self->wrapped)
        {
            rucksack_item.TryWrap();
        }

        return rucksack_item;
    }

    return RucksackItem();
}

EC int GetHeldChickenSlot(HeldItem const * self)
{
    if (self->kind == HELD_ITEM_KIND_CHICKEN && self->inner.chicken.slot < Coop::MAX_CAPACITY)
        return self->inner.chicken.slot;

    return ANIMAL_CHICKEN_SLOT_NONE;
}

EC int GetHeldActorGraphicIndex(HeldItem const * self)
{
    if (self->kind == HELD_ITEM_KIND_ACTOR_GRAPHIC && self->inner.actor_graphic_index < 0xFFFF)
        return self->inner.actor_graphic_index;

    return -1;
}

EC bool IsHeldItemWrapped(HeldItem const * self)
{
    return self->wrapped;
}

EC void ClearHeldItem(HeldItem * self)
{
    self->kind = HELD_ITEM_KIND_ACTOR_GRAPHIC;
    self->wrapped = 0;
    self->inner.actor_graphic_index = UINT16_MAX;
}

EC void SetHeldFood(HeldItem * self, Food food)
{
    self->kind = HELD_ITEM_KIND_FOOD;
    self->wrapped = 0;
    self->inner.food.id = food.GetId();
    self->inner.food.stamina_bonus = food.GetStaminaBonus();
    self->inner.food.fatigue_bonus = food.GetFatigueBonus();
}

EC void SetHeldArticle(HeldItem * self, Article article)
{
    self->kind = HELD_ITEM_KIND_ARTICLE;
    self->wrapped = 0;
    self->inner.food.id = article.GetId();
}

EC void SetHeldItemFromRucksack(HeldItem * self, RucksackItem rucksack_item)
{
    switch (rucksack_item.GetKind())
    {
        default:
            self->wrapped = false;
            break;

        case RucksackItem::KIND_FOOD:
        {
            self->kind = HELD_ITEM_KIND_FOOD;
            self->wrapped = rucksack_item.IsWrapped();
            Food food = rucksack_item.GetFood();
            self->inner.food.id = food.GetId();
            self->inner.food.stamina_bonus = food.GetStaminaBonus();
            self->inner.food.fatigue_bonus = food.GetFatigueBonus();
            break;
        }

        case RucksackItem::KIND_ARTICLE:
        {
            self->kind = HELD_ITEM_KIND_ARTICLE;
            self->wrapped = rucksack_item.IsWrapped();
            Article article = rucksack_item.GetArticle();
            self->inner.food.id = article.GetId();
            break;
        }
    }
}

EC void SetHeldDog(HeldItem * self)
{
    self->kind = HELD_ITEM_KIND_DOG;
    self->wrapped = 0;
}

EC void SetHeldBasket(HeldItem * self)
{
    self->kind = HELD_ITEM_KIND_BASKET;
    self->wrapped = 0;
}

EC void SetHeldChickenSlot(HeldItem * self, fu8 slot)
{
    self->kind = HELD_ITEM_KIND_CHICKEN;
    self->wrapped = 0;
    self->inner.chicken.slot = slot % Coop::MAX_CAPACITY;
}

EC void SetHeldActorGraphicIndex(HeldItem * self, int graphic_index)
{
    self->kind = HELD_ITEM_KIND_ACTOR_GRAPHIC;
    self->wrapped = 0;
    self->inner.actor_graphic_index = graphic_index;
}

EC bool TryWrapHeldItem(HeldItem * self)
{
    bool can_be_wrapped = false;

    switch (self->kind)
    {
        case HELD_ITEM_KIND_FOOD:
            can_be_wrapped = true;
            break;

        case HELD_ITEM_KIND_ARTICLE:
            can_be_wrapped = Article(self->inner.article.id).CanBeDiscarded();
            break;

        default:
            break;
    }

    self->wrapped = can_be_wrapped;
    return can_be_wrapped;
}
