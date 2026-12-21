#include "constants/maps.h"
#include "shipping_basket_contents.hh"

#include <new>

ShippingBasketContents::ShippingBasketContents() : count(0), location(MAP_NONE, 0, 0)
{
}

u32 ShippingBasketContents::GetSize() const
{
    return count;
}

u8 * ShippingBasketContents::Begin()
{
    return product_ids;
}

u8 * ShippingBasketContents::End()
{
    return product_ids + count;
}

Location ShippingBasketContents::GetLocation() const
{
    return location;
}

void ShippingBasketContents::PushBack(u32 product_id)
{
    if (count < ARRAY_COUNT(product_ids))
    {
        u8 * destination = &product_ids[count];
        new (destination) u8(product_id);
        count++;
    }
}

void ShippingBasketContents::SetLocation(Location const & value)
{
    location = value;
}

void ShippingBasketContents::Clear()
{
    u8 * const first = product_ids;
    u8 * const last = product_ids + static_cast<u32 const volatile &>(count);
    u8 * const range_end = last;
    u8 * current = first;
    u32 const previous_size = count;
    do {
        u8 * const entry = current;
        if (entry == range_end)
            break;
        entry->~u8();
    } while (++current != range_end);
    count = previous_size - (last - first);
}
