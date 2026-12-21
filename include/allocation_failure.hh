#ifndef ALLOCATION_FAILURE_HH
#define ALLOCATION_FAILURE_HH

#include "prelude.h"
#include <stdlib.h>

EXTERN_C

// This handler belongs to the original runtime's allocation-failure path,
// independently of the __new_handler used by the early new operators.
// This native callback has no dependency on the standard new header.
extern void (*gAllocationFailureHandler)();
void * RetryMemoryAllocation(size_t size);

EXTERN_C_END

#ifdef __cplusplus
inline void * AllocateBytesWithRetry(size_t bytes)
{
    void * result = malloc(bytes);
    if (result == nullptr)
        result = RetryMemoryAllocation(bytes);
    return result;
}

// Reserve storage only. Each container constructs its own active range.
template<class T>
inline T * AllocateArrayStorage(u32 count)
{
    return count != 0
        ? static_cast<T *>(AllocateBytesWithRetry(count * sizeof(T)))
        : nullptr;
}
#endif

#endif // ALLOCATION_FAILURE_HH
