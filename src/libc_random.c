#include "config.h"
#include "libc_random.h"

u32 gRandomSeed SECTION(".data.iwram") = 1;

#ifdef NONMATCHING

// The original shares one literal pool after rand. Compiling both functions
// in C adds a separate word for &gRandomSeed after srand, shifting rand by 4 bytes.
void srand(unsigned int seed)
{
    gRandomSeed = seed;
}

int rand(void)
{
    gRandomSeed = gRandomSeed * 0x41C64E6Du + 12345u;
    return (gRandomSeed << 1) >> 1;
}

#else

NAKED void srand(unsigned int seed)
{
    asm_unified(
        "    ldr r1, sRandomConstants\n"
        "    str r0, [r1]\n"
        "    bx lr\n"
    );
}

NAKED int rand(void)
{
    asm_unified(
        "    adr r0, sRandomConstants\n"
        "    ldmia r0!, {r1, r2, r3}\n"
        "    ldr r0, [r1]\n"
        "    muls r0, r2, r0\n"
        "    adds r0, r0, r3\n"
        "    str r0, [r1]\n"
        "    lsls r0, r0, #1\n"
        "    lsrs r0, r0, #1\n"
        "    bx lr\n"
    );
}

asm_unified(
    ".align 2, 0\n"
    ".type sRandomConstants, %object\n"
    "sRandomConstants:\n"
    "    .word gRandomSeed\n"
    "    .word 0x41C64E6D\n"
    "    .word 12345\n"
    ".size sRandomConstants, . - sRandomConstants\n"
);

#endif
