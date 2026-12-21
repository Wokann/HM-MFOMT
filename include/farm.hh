#ifndef FARM_HH
#define FARM_HH

#include "utility/fixed_str.hh"

struct Farm
{
    char const * GetName() const;

    // Only the name prefix has been identified here.
    FixedStr<12> name;
};

#endif
