#include "byte_search.h"

namespace std {
template <>
u8 const * __lower_bound<u8 const *, u32, UnsignedByteLess, ptrdiff_t>(
    u8 const * first, u8 const * last, u32 const & value,
    UnsignedByteLess compare, ptrdiff_t *)
{
    // Single-iteration blocks preserve the original register allocation in agbcp.
    ptrdiff_t count = last - first;
    for (;;) {
        if (count > 0) {
            ptrdiff_t half = count >> 1;
            u8 const * middle = first + half;
            bool before_key;
            do {
                before_key = compare(*middle, value);
            } while (false);
            if (before_key)
                first = middle + 1;
            do {
                count = before_key ? count - half - 1 : half;
            } while (false);
        } else {
            break;
        }
    }
    return first;
}
}
