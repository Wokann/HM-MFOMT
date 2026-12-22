#include "libc_random.h"

u32 gRandomSeed SECTION(".data.iwram") = 1;

struct RandomParameters {
    u32 multiplier;
    u32 increment;
};

void srand(unsigned int seed)
{
    // Both entry points read the seed address from one Thumb literal pool.
    u32 *seed_slot;
    __asm__("ldr %0, sRandomConstants" : "=l"(seed_slot));
    *seed_slot = seed;
}

// Keep rand and its PC-relative literal pool in the same executable section.
SECTION(".text") int rand(void)
{
    // LDM loads the seed address first, then the two consecutive parameter words.
    register u32 *seed_slot __asm__("r1");
    struct RandomParameters parameters;

    __asm__("adr r0, sRandomConstants\n\t"
        "ldmia r0!, {%0, %1, %H1}"
        : "=l"(seed_slot), "=l"(parameters)
        :
        : "r0");

    // Keep the full 32-bit seed and return only the low 31 bits.
    *seed_slot = *seed_slot * parameters.multiplier + parameters.increment;
    return (*seed_slot << 1) >> 1;
}

static const struct {
    u32 *seed_slot;
    struct RandomParameters parameters;
} sRandomConstants SECTION(".text") = {
    &gRandomSeed,
    { 0x41C64E6D, 12345 },
};
