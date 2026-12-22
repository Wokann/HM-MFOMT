#ifndef REFERENCE_GUIDE_HH
#define REFERENCE_GUIDE_HH

#include "prelude.h"

// The first row is the fixed title. The remaining rows scroll up to the null pointer.
typedef char const * const ReferenceGuide[];

extern char const * const * const gReferenceGuideTables[];

#endif
