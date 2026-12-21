#ifndef FARMER_TYPES_HH
#define FARMER_TYPES_HH

#include "utility/fixed_str.hh"

struct Farmer
{
    char const * GetName() const;

    // Only the name prefix has been identified here.
    FixedStr<12> name;
};

#endif
