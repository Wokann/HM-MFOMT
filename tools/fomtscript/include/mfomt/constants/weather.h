#ifndef GUARD_MFOMT_CONSTANTS_WEATHER_H
#define GUARD_MFOMT_CONSTANTS_WEATHER_H

/* Weather values used by both current- and next-day weather variables. The
 * order is confirmed by the forecast branches in all four ROMs.
 *
 * 今日与明日天气变量共用的天气值；顺序已经由四套 ROM 的天气预报分支确认。 */
enum Weather
{
    WEATHER_SUNNY = 0,
    WEATHER_RAIN = 1,
    WEATHER_SNOW = 2,
    WEATHER_TYPHOON = 3,
    WEATHER_SNOWSTORM = 4,
};

#endif // GUARD_MFOMT_CONSTANTS_WEATHER_H
