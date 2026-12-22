#ifndef SHOP_CATALOG_ROWS_HH
#define SHOP_CATALOG_ROWS_HH

#include "shop_common.hh"
#include <iterator>

static inline void ClearShopCatalogRows(ShopScreenCore & shop)
{
    u32 * count_address = &shop.rows.count;
    // The zero high half of the narrowed catalog size keeps the row count
    // reload independent of the end iterator in agbcp.
    u32 const offset = static_cast<u16>(shop.catalog.Size()) >> 16;
    ShopScreenRow * first_row = shop.rows.Begin();
    ShopScreenRow * last_row = shop.rows.End();
    ShopScreenRow * const stop = last_row;
    ShopScreenRow * current = first_row;
    std::advance(count_address, offset);
    u32 const size = *count_address;
    do {
        ShopScreenRow * const entry = current;
        if (entry == stop)
            break;
        entry->~ShopScreenRow();
    } while (++current != stop);
    u32 removed = 0;
    std::distance(first_row, last_row, removed);
    *count_address = size - removed;
}

// Animal sales keep the save pointer live while the old rows are destroyed.
static inline void ClearAnimalSaleRows(ShopScreenCore & shop, GameStateSaveImage *& game)
{
    u32 * count_address = &shop.rows.count;
    ShopScreenRow * first_row = shop.rows.Begin();
    ShopScreenRow * last_row = shop.rows.End();
    ShopScreenRow * const stop = shop.rows.End();
    ShopScreenRow * current = shop.rows.Begin();
    // The narrowed count has a zero high half. Advancing by it lets agbcp
    // reload the count independently of the end iterator.
    std::advance(count_address, static_cast<u16>(*count_address) >> 16);
    u32 const size = *count_address;
    game = shop.save;
    do {
        ShopScreenRow * const entry = current;
        if (entry == stop)
            break;
        // A separate cursor keeps the loop back edge past the empty-range check.
        ShopScreenRow * next = entry;
        std::advance(next, 1);
        entry->~ShopScreenRow();
        current = next;
    } while (current != stop);
    u32 removed = 0;
    std::distance(first_row, last_row, removed);
    *count_address = size - removed;
}

#endif
