/* CYGNUS LOCAL Embedded C++ placement allocation forms.
   Copyright (C) 1994, 96-97, 1998 Free Software Foundation.
   Split from <new> so placement construction does not require exception types. */
#ifndef __PLACEMENT_NEW_H
#define __PLACEMENT_NEW_H

#pragma interface "placement_new.h"
#include <stddef.h>

#ifdef __EMBEDDED_CXX__
#define __PLACEMENT_NEW_THROW
#else
#define __PLACEMENT_NEW_THROW throw()
#endif

extern "C++" {
inline void *operator new(size_t, void *place) __PLACEMENT_NEW_THROW { return place; }
inline void *operator new[](size_t, void *place) __PLACEMENT_NEW_THROW { return place; }
}

#undef __PLACEMENT_NEW_THROW
#endif
