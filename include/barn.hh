#ifndef BARN_HH
#define BARN_HH

#include "prelude.h"

struct Barn
{
    Barn();
    void DayUpdate();

    u32 unk_0000[0x3EC / sizeof(u32)];
};

#endif // BARN_HH
