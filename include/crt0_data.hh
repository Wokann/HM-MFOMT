#ifndef CRT0_DATA_HH
#define CRT0_DATA_HH

#include "prelude.h"

EXTERN_C

// The constructor count is followed by three zero words.
extern u32 const init_array[];

EXTERN_C_END

#endif // CRT0_DATA_HH
