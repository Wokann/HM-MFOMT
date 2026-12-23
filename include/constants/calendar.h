#ifndef GUARD_CONSTANTS_CALENDAR_H
#define GUARD_CONSTANTS_CALENDAR_H

/* VAR_SEASON is the two-bit season in GameDate.
 * VAR_SEASON 对应 GameDate 的两位季节字段。 */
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

#define DAYS_PER_SEASON 30
#define DAYS_PER_YEAR   (NUM_SEASONS * DAYS_PER_SEASON)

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

#define DAYS_PER_WEEK 7

/* Festivals use a zero-based day of the year. NPC birthdays pack the season
 * in the low two bits and the one-based day above it.
 *
 * 节日使用从 0 开始的年内序号。人物生日的低两位存季节，高位存从 1 开始的日期。 */
#define DATE_FESTIVAL(season, day)    ((season) * DAYS_PER_SEASON + (day) - 1)
#define DATE_BIRTHDAY(season, day)    ((season) | ((day) << 2))

/* These reverse macros accept only festival-style annual indices.
 * 以下反向宏只接收节日格式的年内索引，不接收生日打包码。 */
#define SEASON_OF(date)  ((date) / DAYS_PER_SEASON)
#define DAY_OF(date)     ((date) % DAYS_PER_SEASON + 1)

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
#define DATE_THOMAS_STOCKING_GIFT   DATE_FESTIVAL(SEASON_WINTER, DAY_25)
#define DATE_YEAR_END_GATHERING     DATE_FESTIVAL(SEASON_WINTER, DAY_30)

/* Both games define all alternate dates. Only this game's marriage candidates
 * use them. The original US MFoMT table retains the female candidates' dates.
 *
 * 两版共用备用生日定义，查询时只检查本作的结婚候补。
 * 女孩美版原人物表仍保留女性结婚候补的备用生日。 */

/* Birthdays / 普通生日 */
#define BIRTHDAY_LILLIA                     DATE_BIRTHDAY(SEASON_SPRING, DAY_19)
#define BIRTHDAY_RICK                       DATE_BIRTHDAY(SEASON_FALL, DAY_27)
#define BIRTHDAY_POPURI                     DATE_BIRTHDAY(SEASON_SUMMER, DAY_03)
#define BIRTHDAY_BARLEY                     DATE_BIRTHDAY(SEASON_SPRING, DAY_17)
#define BIRTHDAY_MAY                        DATE_BIRTHDAY(SEASON_WINTER, DAY_26)
#define BIRTHDAY_SAIBARA                    DATE_BIRTHDAY(SEASON_SPRING, DAY_11)
#define BIRTHDAY_GRAY                       DATE_BIRTHDAY(SEASON_WINTER, DAY_06)
#define BIRTHDAY_DUKE                       DATE_BIRTHDAY(SEASON_WINTER, DAY_15)
#define BIRTHDAY_MANNA                      DATE_BIRTHDAY(SEASON_FALL, DAY_11)
#define BIRTHDAY_BASIL                      DATE_BIRTHDAY(SEASON_SUMMER, DAY_11)
#define BIRTHDAY_ANNA                       DATE_BIRTHDAY(SEASON_FALL, DAY_23)
#define BIRTHDAY_MARY                       DATE_BIRTHDAY(SEASON_WINTER, DAY_20)
#define BIRTHDAY_THOMAS                     DATE_BIRTHDAY(SEASON_SUMMER, DAY_25)
#define BIRTHDAY_HARRIS                     DATE_BIRTHDAY(SEASON_SUMMER, DAY_04)
#define BIRTHDAY_ELLEN                      DATE_BIRTHDAY(SEASON_WINTER, DAY_13)
#define BIRTHDAY_STU                        DATE_BIRTHDAY(SEASON_FALL, DAY_05)
#define BIRTHDAY_JEFF                       DATE_BIRTHDAY(SEASON_WINTER, DAY_29)
#define BIRTHDAY_SASHA                      DATE_BIRTHDAY(SEASON_SPRING, DAY_30)
#define BIRTHDAY_KAREN                      DATE_BIRTHDAY(SEASON_FALL, DAY_15)
#define BIRTHDAY_DOCTOR                     DATE_BIRTHDAY(SEASON_FALL, DAY_19)
#define BIRTHDAY_ELLI                       DATE_BIRTHDAY(SEASON_SPRING, DAY_16)
#define BIRTHDAY_CARTER                     DATE_BIRTHDAY(SEASON_FALL, DAY_20)
#define BIRTHDAY_CLIFF                      DATE_BIRTHDAY(SEASON_SUMMER, DAY_06)
#define BIRTHDAY_DOUG                       DATE_BIRTHDAY(SEASON_WINTER, DAY_11)
#define BIRTHDAY_ANN                        DATE_BIRTHDAY(SEASON_SUMMER, DAY_17)
#define BIRTHDAY_KAI                        DATE_BIRTHDAY(SEASON_SUMMER, DAY_22)
#define BIRTHDAY_GOTZ                       DATE_BIRTHDAY(SEASON_FALL, DAY_02)
#define BIRTHDAY_ZACK                       DATE_BIRTHDAY(SEASON_SUMMER, DAY_29)
#define BIRTHDAY_WON                        DATE_BIRTHDAY(SEASON_WINTER, DAY_19)
#define BIRTHDAY_GOURMET                    DATE_BIRTHDAY(SEASON_SPRING, DAY_21)
#define BIRTHDAY_HARVEST_GODDESS            DATE_BIRTHDAY(SEASON_SPRING, DAY_08)
#define BIRTHDAY_KAPPA                      DATE_BIRTHDAY(SEASON_SPRING, DAY_08)
#define BIRTHDAY_VAN                        DATE_BIRTHDAY(SEASON_SPRING, DAY_19)
#define BIRTHDAY_LOU_OR_RUBY                DATE_BIRTHDAY(SEASON_SPRING, DAY_19)
#define BIRTHDAY_STAID                      DATE_BIRTHDAY(SEASON_SPRING, DAY_15)
#define BIRTHDAY_NAPPY                      DATE_BIRTHDAY(SEASON_WINTER, DAY_22)
#define BIRTHDAY_BOLD                       DATE_BIRTHDAY(SEASON_SPRING, DAY_04)
#define BIRTHDAY_CHEF                       DATE_BIRTHDAY(SEASON_FALL, DAY_14)
#define BIRTHDAY_AQUA                       DATE_BIRTHDAY(SEASON_SPRING, DAY_26)
#define BIRTHDAY_HOGGY                      DATE_BIRTHDAY(SEASON_FALL, DAY_10)
#define BIRTHDAY_TIMID                      DATE_BIRTHDAY(SEASON_SUMMER, DAY_16)

/* Alternate birthdays for female candidates / 女性结婚候补的备用生日 */
#define BIRTHDAY_POPURI_ALTERNATE           DATE_BIRTHDAY(SEASON_SUMMER, DAY_10)
#define BIRTHDAY_MARY_ALTERNATE             DATE_BIRTHDAY(SEASON_WINTER, DAY_23)
#define BIRTHDAY_KAREN_ALTERNATE            DATE_BIRTHDAY(SEASON_FALL, DAY_23)
#define BIRTHDAY_ELLI_ALTERNATE             DATE_BIRTHDAY(SEASON_SPRING, DAY_20)
#define BIRTHDAY_ANN_ALTERNATE              DATE_BIRTHDAY(SEASON_SUMMER, DAY_22)
#define BIRTHDAY_HARVEST_GODDESS_ALTERNATE  DATE_BIRTHDAY(SEASON_SPRING, DAY_09)

/* Alternate birthdays for male candidates / 男性结婚候补的备用生日 */
#define BIRTHDAY_RICK_ALTERNATE             DATE_BIRTHDAY(SEASON_FALL, DAY_23)
#define BIRTHDAY_GRAY_ALTERNATE             DATE_BIRTHDAY(SEASON_WINTER, DAY_23)
#define BIRTHDAY_DOCTOR_ALTERNATE           DATE_BIRTHDAY(SEASON_FALL, DAY_25)
#define BIRTHDAY_CLIFF_ALTERNATE            DATE_BIRTHDAY(SEASON_SUMMER, DAY_10)
#define BIRTHDAY_KAI_ALTERNATE              DATE_BIRTHDAY(SEASON_SUMMER, DAY_17)
#define BIRTHDAY_WON_ALTERNATE              DATE_BIRTHDAY(SEASON_WINTER, DAY_21)
#define BIRTHDAY_GOURMET_ALTERNATE          DATE_BIRTHDAY(SEASON_SPRING, DAY_20)
#define BIRTHDAY_KAPPA_ALTERNATE            DATE_BIRTHDAY(SEASON_SPRING, DAY_09)

/* Original US birthday overrides / 美版原人物表的特殊生日 */
#define BIRTHDAY_GOURMET_US                 DATE_BIRTHDAY(SEASON_SPRING, DAY_19)
#define BIRTHDAY_KAPPA_US                   DATE_BIRTHDAY(SEASON_SPRING, DAY_19)

#endif // GUARD_CONSTANTS_CALENDAR_H
