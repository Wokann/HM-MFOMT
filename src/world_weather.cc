#include "world_weather.hh"

extern char const gWorldWeatherBadAlloc[] = "bad_alloc";

// Q16.16 particle steps: two alternating directions for snow and rain.
extern "C" WorldWeatherMotion const gWorldWeatherParticleMotion[2][2] = {
    { { -0x3333, 0x10000 }, { 0x3333, 0x10000 } },
    { { -0x3333, 0x40000 }, { 0xCCCC, 0x40000 } },
};

extern char const gGameWorldBadAlloc[] = "bad_alloc";
