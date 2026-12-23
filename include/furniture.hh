#ifndef FURNITURE_HH
#define FURNITURE_HH

#include "prelude.h"
#include "constants/letters.h"

#include "utility/bit_array.hh"
#include "item.hh"
#include "record_player.hh"

struct ToolChest
{
    // clang-format off

    enum { CAPACITY = 0x40 };

    // clang-format on

    ToolChest();

    ToolStack const * GetToolStackAt(u32 idx) const;
    u32 GetAvailableSpaceFor(u32 tool_id) const;
    u32 GetAmountOf(u32 tool_id) const;
    u32 GetFirstFreeSlot() const;
    u32 GetLastFreeSlot() const;
    u32 GetFirstSlotWith(u32 tool_id) const;
    ToolStack * GetToolStackAt(u32 idx);
    u32 AddAmountOf(u32 tool_id, u32 amount);

    /* +00 */ ToolStack contents[CAPACITY];
};

struct Fridge
{
    // clang-format off

    enum { CAPACITY = 0x40 };

    // clang-format on

    Fridge();

    FoodStack const * GetFoodStackAt(u32 idx) const;
    u32 GetAvailableSpaceFor(u32 food_id) const;
    u32 GetAmountOf(u32 food_id) const;
    u32 GetFirstFreeSlot() const;
    u32 GetLastFreeSlot() const;
    u32 GetFirstSlotWith(u32 food_id) const;
    FoodStack * GetFoodStackAt(u32 idx);
    u32 AddAmountOf(u32 food_id, u32 amount);

    /* +00 */ FoodStack contents[CAPACITY];
};

struct Shelf
{
    // clang-format off

    enum { CAPACITY = 0x40 };

    // clang-format on

    Shelf();

    ArticleStack const * GetArticleStackAt(u32 idx) const;
    u32 GetAvailableSpaceFor(u32 article_id) const;
    u32 GetAmountOf(u32 article_id) const;
    u32 GetFirstFreeSlot() const;
    u32 GetLastFreeSlot() const;
    u32 GetFirstSlotWith(u32 article_id) const;
    ArticleStack * GetArticleStackAt(u32 idx);
    u32 AddAmountOf(u32 article_id, u32 amount);

    /* +00 */ ArticleStack contents[CAPACITY];
};

struct FarmMailbox
{
    enum {
        FIRST_LETTER = LETTER_NEW_YEAR_CLIFF_AT_WINERY,
        LAST_LETTER = LETTER_USEFUL_CONTROLS,
        LETTER_COUNT = LAST_LETTER - FIRST_LETTER + 1
    };

    FarmMailbox();

    void DeliverLetter(u32 letter_id);
    void MarkLetterRead(u32 letter_id);
    bool IsLetterWaiting(u32 letter_id) const;
    bool IsLetterRead(u32 letter_id) const;
    u32 GetWaitingLetterCount() const;
    u32 GetReadLetterCount() const;

    /* +00 */ BitArray<LETTER_COUNT> waiting_letters;
    /* +10 */ BitArray<LETTER_COUNT> read_letters;
};

#endif // FURNITURE_HH
