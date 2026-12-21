#ifndef COOP_HH
#define COOP_HH

#include "prelude.h"

struct Coop
{
    Coop();
    void DayUpdate();

    u32 unk_0000[0x1E0 / sizeof(u32)];
};

#endif // COOP_HH
