#include "constants/letters.h"
#include "furniture.hh"

FarmMailbox::FarmMailbox() {}

void FarmMailbox::DeliverLetter(u32 letter_id)
{
    u32 letter_index = letter_id - LETTER_NEW_YEAR_CLIFF_AT_WINERY;

    waiting_letters.Set(letter_index);
}

void FarmMailbox::MarkLetterRead(u32 letter_id)
{
    u32 letter_index = letter_id - LETTER_NEW_YEAR_CLIFF_AT_WINERY;

    waiting_letters.Clear(letter_index);
    read_letters.Set(letter_index);
}

bool FarmMailbox::IsLetterWaiting(u32 letter_id) const
{
    u32 letter_index = letter_id - LETTER_NEW_YEAR_CLIFF_AT_WINERY;

    return waiting_letters.Test(letter_index);
}

bool FarmMailbox::IsLetterRead(u32 letter_id) const
{
    u32 letter_index = letter_id - LETTER_NEW_YEAR_CLIFF_AT_WINERY;

    return read_letters.Test(letter_index);
}

u32 FarmMailbox::GetWaitingLetterCount() const
{
    return waiting_letters.Count();
}

u32 FarmMailbox::GetReadLetterCount() const
{
    return read_letters.Count();
}
