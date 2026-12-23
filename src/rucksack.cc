#include "constants/articles.h"
#include "constants/food.h"
#include "constants/tools.h"
#include "rucksack.hh"
#include <algorithm>
#include <memory>

template <typename T>
Rucksack::Slots<T>::Slots(u32 size, T const & value)
    : m_size(0)
{
    std::uninitialized_fill_n(begin(), size, value);
    m_size = size;
}

Rucksack::Rucksack()
    : items(SMALL_CAPACITY, RucksackItem()), tools(SMALL_CAPACITY, ToolStack())
{
}

u32 Rucksack::GetUpgradeLevel() const
{
    u32 size = items.size();

    if (size < SMALL_CAPACITY)
        return RUCKSACK_UPGRADE_SMALL;

    if (size < MEDIUM_CAPACITY)
        return RUCKSACK_UPGRADE_SMALL;

    if (size < LARGE_CAPACITY)
        return RUCKSACK_UPGRADE_MEDIUM;

    return RUCKSACK_UPGRADE_LARGE;
}

u32 Rucksack::GetSize() const
{
    return items.size();
}

RucksackItem const & Rucksack::GetItemAt(u32 idx) const
{
    return items[idx];
}

bool Rucksack::HasNoItems() const
{
    RucksackItem const * begin = items.begin();
    RucksackItem const * end = items.end();

    for (RucksackItem const * it = begin; it != end; ++it)
    {
        if (!it->IsEmpty())
            return false;
    }

    return true;
}

u32 Rucksack::GetFirstFreeItemSlot() const
{
    u32 idx = 0;

    RucksackItem const * begin = items.begin();
    RucksackItem const * end = items.end();

    for (RucksackItem const * it = begin; it != end; ++it, ++idx)
    {
        if (it->IsEmpty())
            return idx;
    }

    return RUCKSACK_SLOT_NOT_FOUND;
}

u32 Rucksack::GetLastFreeItemSlot() const
{
    typedef Slots<RucksackItem>::const_reverse_iterator It;

    u32 idx = items.size() - 1;

    It end = items.rend();
    It it = items.rbegin();

    for (; it != end; ++it, --idx)
    {
        if (it->IsEmpty())
            return idx;
    }

    return RUCKSACK_SLOT_NOT_FOUND;
}

u32 Rucksack::GetFirstSlotWithFood(u32 food_id) const
{
    int idx = 0;

    RucksackItem const * begin = items.begin();
    RucksackItem const * end = items.end();

    for (RucksackItem const * it = begin; it != end; ++it, ++idx)
    {
        if (!it->IsEmpty() && it->GetKind() == RucksackItem::KIND_FOOD && it->GetFood().GetId() == food_id)
            return idx;
    }

    return RUCKSACK_SLOT_NOT_FOUND;
}

u32 Rucksack::GetFirstSlotWithArticle(u32 article_id) const
{
    u32 idx = 0;

    RucksackItem const * begin = items.begin();
    RucksackItem const * end = items.end();

    for (RucksackItem const * it = begin; it != end; ++it, ++idx)
    {
        if (!it->IsEmpty() && it->GetKind() == RucksackItem::KIND_ARTICLE && it->GetArticle().GetId() == article_id)
            return idx;
    }

    return RUCKSACK_SLOT_NOT_FOUND;
}

u32 Rucksack::GetEmptyItemSlotCount() const
{
    u32 count = 0;

    RucksackItem const * begin = items.begin();
    RucksackItem const * end = items.end();

    for (RucksackItem const * it = begin; it != end; ++it)
    {
        if (it->IsEmpty())
            count++;
    }

    return count;
}

u32 Rucksack::GetAmountOfFood(u32 food_id) const
{
    u32 count = 0;

    RucksackItem const * begin = items.begin();
    RucksackItem const * end = items.end();

    for (RucksackItem const * it = begin; it != end; ++it)
    {
        if (!it->IsEmpty() && it->GetKind() == RucksackItem::KIND_FOOD && it->GetFood().GetId() == food_id)
            count++;
    }

    return count;
}

u32 Rucksack::GetAmountOfArticles(u32 article_id) const
{
    u32 count = 0;

    RucksackItem const * begin = items.begin();
    RucksackItem const * end = items.end();

    for (RucksackItem const * it = begin; it != end; ++it)
    {
        if (!it->IsEmpty() && it->GetKind() == RucksackItem::KIND_ARTICLE && it->GetArticle().GetId() == article_id)
            count++;
    }

    return count;
}

ToolStack const & Rucksack::GetToolAt(u32 idx) const
{
    return tools[idx];
}

bool Rucksack::HasNoTools() const
{
    ToolStack const * begin = tools.begin();
    ToolStack const * end = tools.end();

    for (ToolStack const * it = begin; it != end; ++it)
    {
        if (!it->IsEmpty())
            return false;
    }

    return true;
}

u32 Rucksack::GetFirstFreeToolSlot() const
{
    u32 idx = 0;

    ToolStack const * begin = tools.begin();
    ToolStack const * end = tools.end();

    for (ToolStack const * it = begin; it != end; ++it, ++idx)
    {
        if (it->IsEmpty())
            return idx;
    }

    return RUCKSACK_SLOT_NOT_FOUND;
}

u32 Rucksack::GetLastFreeToolSlot() const
{
    typedef Slots<ToolStack>::const_reverse_iterator It;

    int idx = tools.size() - 1;

    It end = tools.rend();
    It it = tools.rbegin();

    for (; it != end; ++it, --idx)
    {
        if (it->IsEmpty())
            return idx;
    }

    return RUCKSACK_SLOT_NOT_FOUND;
}

u32 Rucksack::GetFirstSlotWithTool(u32 tool_id) const
{
    u32 idx = 0;

    ToolStack const * begin = tools.begin();
    ToolStack const * end = tools.end();

    for (ToolStack const * it = begin; it != end; ++it, ++idx)
    {
        if (!it->IsEmpty() && it->GetTool().GetId() == tool_id)
            return idx;
    }

    return RUCKSACK_SLOT_NOT_FOUND;
}

u32 Rucksack::GetAvailableSpaceForTool(u32 tool_id) const
{
    u32 available = 0;

    ToolStack const * begin = tools.begin();
    ToolStack const * end = tools.end();

    for (ToolStack const * it = begin; it != end; ++it)
    {
        if (it->IsEmpty())
        {
            available += ToolStack::MAX_AMOUNT;
        }
        else if (it->GetTool().GetId() == tool_id)
        {
            available += ToolStack::MAX_AMOUNT - it->GetAmount();
        }
    }

    return available;
}

u32 Rucksack::GetAmountOfTool(u32 tool_id) const
{
    u32 count = 0;

    ToolStack const * begin = tools.begin();
    ToolStack const * end = tools.end();

    for (ToolStack const * it = begin; it != end; ++it)
    {
        if (!it->IsEmpty() && it->GetTool().GetId() == tool_id)
        {
            count += it->GetAmount();
        }
    }

    return count;
}

template <typename T>
static inline void CopySlots(T * current, T * last, T * destination)
{
    for (; current != last; ++current, ++destination)
    {
        if (destination)
            new (destination) T(*current);
    }
}

template <typename T>
inline void Rucksack::Slots<T>::ResizeForUpgrade(u32 desired, T const & value)
{
    if (desired < m_size)
    {
        T * const first = begin() + desired;
        T * const last = end();
        // No slots follow a tail erase. The byte test keeps the size reload before destruction.
        u32 const has_surviving_slots = 0;
        T * finish = last;
        T * current = first;
        if (*reinterpret_cast<u8 const *>(&has_surviving_slots))
        {
            do
            {
                *current++ = *finish++;
            } while (current != first);
        }
        for (; current != finish; ++current)
            current->~T();
        current = first;
        finish = last;
        m_size -= finish - current;
    }
    else
    {
        u32 count = desired - m_size;
        T * const position = end();
        if (count != 0 && max_size() - m_size >= count)
        {
            u32 const remaining = m_size - (position - begin());
            T * const last = position;
            if (remaining > count)
            {
                T * const tail = last - count;
                CopySlots(tail, last, last);
                m_size += count;
                std::copy_backward(position, tail, last);
                T * slot = position;
                for (u32 left = count; left != 0; --left, ++slot)
                    *slot = value;
            }
            else
            {
                count -= remaining;
                std::uninitialized_fill_n(last, count, value);
                m_size += count;
                CopySlots(position, last, last + count);
                m_size += remaining;
                std::fill(position, last, value);
            }
        }
    }
}

void Rucksack::Upgrade()
{
    u32 const level = GetUpgradeLevel();
    if (level > RUCKSACK_UPGRADE_MEDIUM)
        return;

    u32 const new_size = SMALL_CAPACITY << (level + 1);
    items.ResizeForUpgrade(new_size, RucksackItem());
    tools.ResizeForUpgrade(new_size, ToolStack());
}

RucksackItem & Rucksack::GetItemAt(u32 idx)
{
    return items[idx];
}

RucksackItem Rucksack::ExtractItemAt(u32 idx)
{
    if (!items[idx].IsEmpty())
    {
        RucksackItem result(items[idx]);
        items[idx] = RucksackItem();
        return result;
    }

    return RucksackItem();
}

RucksackItem Rucksack::CycleItemBack(RucksackItem item)
{
    return items.push_back(item);
}

RucksackItem Rucksack::CycleItemFront(RucksackItem item)
{
    return items.push_front(item);
}

u32 Rucksack::AddAmountOfFood(u32 food_id, u32 amount)
{
    typedef Slots<RucksackItem>::iterator It;

    if ((int)food_id >= ITEM_FOOD_NONE)
        return amount;

    It begin = items.begin();
    It end = items.end();

    for (It it = begin; amount > 0 && it != end; ++it)
    {
        if (it->IsEmpty())
        {
            *it = RucksackItem(Food(food_id));
            amount--;
        }
    }

    return amount;
}

u32 Rucksack::AddAmountOfArticle(u32 article_id, u32 amount)
{
    typedef Slots<RucksackItem>::iterator It;

    if ((int)article_id >= ITEM_ARTICLE_NONE)
        return amount;

    It begin = items.begin();
    It end = items.end();

    for (It it = begin; amount > 0 && it != end; ++it)
    {
        if (it->IsEmpty())
        {
            *it = RucksackItem(Article(article_id));
            amount--;
        }
    }

    return amount;
}

ToolStack & Rucksack::GetToolAt(u32 idx)
{
    return tools[idx];
}

ToolStack Rucksack::ExtractToolAt(u32 idx)
{
    if (!tools[idx].IsEmpty())
    {
        ToolStack result(tools[idx]);
        tools[idx] = ToolStack();
        return result;
    }

    return ToolStack();
}

ToolStack Rucksack::CycleToolBack(ToolStack tool_stack)
{
    return tools.push_back(tool_stack);
}

ToolStack Rucksack::CycleToolFront(ToolStack tool_stack)
{
    return tools.push_front(tool_stack);
}

u32 Rucksack::AddAmountOfTool(u32 tool_id, u32 amount)
{
    typedef Slots<ToolStack>::iterator It;

    if ((int)tool_id >= ITEM_TOOL_NONE)
        return amount;

    It begin = tools.begin();
    It end = tools.end();

    for (ToolStack * it = begin; amount > 0 && it != end; ++it)
    {
        if (it->IsEmpty())
        {
            u32 added = std::min<u32>(amount, ToolStack::MAX_AMOUNT);
            *it = ToolStack(Tool(tool_id), added);
            amount -= added;
        }
        else if (it->GetTool().GetId() == tool_id)
        {
            u32 added = std::min<u32>(amount, ToolStack::MAX_AMOUNT - it->GetAmount());
            it->AddAmount(added);
            amount -= added;
        }
    }

    return amount;
}
