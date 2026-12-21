#ifndef MONEY_ACCOUNT_HH
#define MONEY_ACCOUNT_HH

#include "prelude.h"
#include <algorithm>
#include <memory>

#include "money_account_types.hh"

template <unsigned Capacity>
inline void MoneyAccountHistory<Capacity>::Erase(MoneyAccountRecord * first, MoneyAccountRecord * last)
{
    MoneyAccountRecord * new_end = std::copy(last, End(), first);
    MoneyAccountRecord * old_end = End();
    for (MoneyAccountRecord * record = new_end; record != old_end; ++record)
        record->~MoneyAccountRecord();
    count -= last - first;
}

static inline MoneyAccountRecord * FillActiveMoneyAccountRecords(
    MoneyAccountRecord * destination, u32 remaining, MoneyAccountRecord const & value)
{
    for (; remaining != 0; --remaining, ++destination)
        *destination = value;
    return destination;
}

template <unsigned Capacity>
inline void MoneyAccountHistory<Capacity>::Assign(u32 size, MoneyAccountRecord const & value)
{
    if (size > Size()) {
        std::fill(Begin(), End(), value);
        std::uninitialized_fill_n(End(), size - Size(), value);
        count = size;
    } else {
        MoneyAccountRecord * last = FillActiveMoneyAccountRecords(Begin(), size, value);
        MoneyAccountRecord * old_end = &(*this)[static_cast<u32 const volatile &>(count)];
        MoneyAccountRecord * limit = old_end;
        MoneyAccountRecord * current = last;
        u32 previous_count = count;
    check_tail:
        // Preserve the entry comparison until agbcp finishes its first CSE pass.
        bool const range_empty = current == limit;
        (void)range_empty;
        if (current == limit)
            goto finished;
        current->~MoneyAccountRecord();
        if (++current != limit)
            goto check_tail;
    finished:
        count = previous_count - (old_end - last);
    }
}

#endif // MONEY_ACCOUNT_HH
