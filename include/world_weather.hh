#ifndef WORLD_WEATHER_HH
#define WORLD_WEATHER_HH

#include "prelude.h"

struct WorldWeatherMotion {
    i32 x_q16;
    i32 y_q16;
};

extern "C" WorldWeatherMotion const gWorldWeatherParticleMotion[2][2];

#endif // WORLD_WEATHER_HH
