#ifndef GUARD_MFOMT_CONSTANTS_CALENDAR_H
#define GUARD_MFOMT_CONSTANTS_CALENDAR_H

/* VAR_SEASON values are shared by all four targets. The FoMT engine Season
 * enum and each ROM's calendar-formatting script independently use this
 * order.
 *
 * 四个目标版本共用 VAR_SEASON 的取值。FoMT 引擎 Season 枚举和各 ROM 的
 * 日历格式化脚本分别确认了这一顺序。 */
enum Season
{
    SEASON_SPRING = 0,
    SEASON_SUMMER = 1,
    SEASON_FALL = 2,
    SEASON_WINTER = 3,
};

/* Keep the count outside Season: saved season fields are only two bits wide.
 * 计数不纳入 Season 枚举，存档季节字段只有两位。 */
#define NUM_SEASONS 4u

/* VAR_DAY is the one-based day within the current 30-day season. In this
 * game each season is also the calendar equivalent of a month; there is no
 * separate January-through-December value domain.
 *
 * VAR_DAY 表示当前 30 天季节内从 1 开始的日期。本作每个季节同时相当于一个
 * 月份，并不存在一月至十二月的独立月份取值域。 */
enum DayOfMonth
{
    DAY_01 = 1,
    DAY_02 = 2,
    DAY_03 = 3,
    DAY_04 = 4,
    DAY_05 = 5,
    DAY_06 = 6,
    DAY_07 = 7,
    DAY_08 = 8,
    DAY_09 = 9,
    DAY_10 = 10,
    DAY_11 = 11,
    DAY_12 = 12,
    DAY_13 = 13,
    DAY_14 = 14,
    DAY_15 = 15,
    DAY_16 = 16,
    DAY_17 = 17,
    DAY_18 = 18,
    DAY_19 = 19,
    DAY_20 = 20,
    DAY_21 = 21,
    DAY_22 = 22,
    DAY_23 = 23,
    DAY_24 = 24,
    DAY_25 = 25,
    DAY_26 = 26,
    DAY_27 = 27,
    DAY_28 = 28,
    DAY_29 = 29,
    DAY_30 = 30,
};

/* VAR_DAY_OF_WEEK values are shared by all four targets. Calendar scripts
 * map every value directly to the corresponding localized weekday text.
 *
 * 四个目标版本共用 VAR_DAY_OF_WEEK 的取值。日历脚本把每个数值直接映射到
 * 对应的本地化星期文本。 */
enum DayOfWeek
{
    DAY_OF_WEEK_SUNDAY = 0,
    DAY_OF_WEEK_MONDAY = 1,
    DAY_OF_WEEK_TUESDAY = 2,
    DAY_OF_WEEK_WEDNESDAY = 3,
    DAY_OF_WEEK_THURSDAY = 4,
    DAY_OF_WEEK_FRIDAY = 5,
    DAY_OF_WEEK_SATURDAY = 6,
};

#define DATE_FESTIVAL(season, day)    ((season) * 30 + (day) - 1)

#define DATE_NEW_YEAR_FESTIVAL      DATE_FESTIVAL(SEASON_SPRING, DAY_01)
#define DATE_SPRING_THANKSGIVING    DATE_FESTIVAL(SEASON_SPRING, DAY_14)
#define DATE_SPRING_HORSE_RACE      DATE_FESTIVAL(SEASON_SPRING, DAY_18)
#define DATE_COOKING_FESTIVAL       DATE_FESTIVAL(SEASON_SPRING, DAY_22)
#define DATE_BEACH_DAY              DATE_FESTIVAL(SEASON_SUMMER, DAY_01)
#define DATE_CHICKEN_FESTIVAL       DATE_FESTIVAL(SEASON_SUMMER, DAY_07)
#define DATE_COW_FESTIVAL           DATE_FESTIVAL(SEASON_SUMMER, DAY_20)
#define DATE_FIREWORKS_FESTIVAL     DATE_FESTIVAL(SEASON_SUMMER, DAY_24)
#define DATE_MUSIC_FESTIVAL         DATE_FESTIVAL(SEASON_FALL, DAY_03)
#define DATE_HARVEST_FESTIVAL       DATE_FESTIVAL(SEASON_FALL, DAY_09)
#define DATE_FULL_MOON_FESTIVAL     DATE_FESTIVAL(SEASON_FALL, DAY_13)
#define DATE_FALL_HORSE_RACE        DATE_FESTIVAL(SEASON_FALL, DAY_18)
#define DATE_SHEEP_FESTIVAL         DATE_FESTIVAL(SEASON_FALL, DAY_21)
#define DATE_PUMPKIN_FESTIVAL       DATE_FESTIVAL(SEASON_FALL, DAY_30)
#define DATE_WINTER_THANKSGIVING    DATE_FESTIVAL(SEASON_WINTER, DAY_14)
#define DATE_STARRY_NIGHT_FESTIVAL  DATE_FESTIVAL(SEASON_WINTER, DAY_24)
#define DATE_YEAR_END_GATHERING     DATE_FESTIVAL(SEASON_WINTER, DAY_30)

#endif // GUARD_MFOMT_CONSTANTS_CALENDAR_H
