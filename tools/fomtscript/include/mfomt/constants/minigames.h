#ifndef GUARD_MFOMT_CONSTANTS_MINIGAMES_H
#define GUARD_MFOMT_CONSTANTS_MINIGAMES_H

/* Complete six-way result domain computed by MFoMT's Won lottery. Values 1-3
 * distinguish which pair of digits matches because each branch draws prizes
 * from a different seed pool; four is a three-digit ascending or descending
 * sequence, and five is three identical digits. Only zero grants no prize.
 *
 * MFoMT Won 抽奖计算出的完整六态结果。1-3 必须区分具体哪一对数字相同，因为
 * 三个分支从不同种子奖池抽奖；4 表示三个数字按升序或降序连续，5 表示三位数字
 * 完全相同。只有 0 不发放奖品。 */
enum WonLotteryResult
{
    WON_LOTTERY_RESULT_NO_MATCH = 0,
    WON_LOTTERY_RESULT_SECOND_AND_THIRD_MATCH = 1,
    WON_LOTTERY_RESULT_FIRST_AND_THIRD_MATCH = 2,
    WON_LOTTERY_RESULT_FIRST_AND_SECOND_MATCH = 3,
    WON_LOTTERY_RESULT_SEQUENTIAL_DIGITS = 4,
    WON_LOTTERY_RESULT_THREE_MATCHING_DIGITS = 5,
};

/* Three drawing stages used by MFoMT's Won lottery animation. Each pass locks
 * one more digit: all digits spin first, then only the last two, and finally
 * only the third digit before the prize result is evaluated.
 *
 * MFoMT Won 抽奖动画使用的三个抽取阶段。每轮会多锁定一位数字：先三位全部
 * 滚动，随后只滚动后两位，最后只滚动第三位，然后计算奖项。 */
enum WonLotteryDrawStage
{
    WON_LOTTERY_DRAW_STAGE_ALL_DIGITS_SPINNING = 0,
    WON_LOTTERY_DRAW_STAGE_FIRST_DIGIT_LOCKED = 1,
    WON_LOTTERY_DRAW_STAGE_FIRST_TWO_DIGITS_LOCKED = 2,
};

/* Seasonal and weekday bonus schedules applied by MFoMT's Won item-selling
 * service. Values 1-4 identify the item's native season and increase its offer
 * outside that season. Values 10-16 identify one weekday that receives a five
 * percent bonus. Zero means that neither schedule applies and is intentionally
 * left as the local variable's default rather than a switch branch.
 *
 * MFoMT Won 物品出售服务采用的季节及星期加价计划。1-4 表示商品所属季节，并在
 * 非该季节出售时提高报价；10-16 表示获得 5% 加价的星期。0 表示不采用任何计划，
 * 有意作为局部变量默认值存在，而不是显式 switch 分支。 */
enum WonSellingPriceSchedule
{
    WON_SELLING_PRICE_SCHEDULE_NONE = 0,
    WON_SELLING_PRICE_SCHEDULE_SPRING_PRODUCT = 1,
    WON_SELLING_PRICE_SCHEDULE_SUMMER_PRODUCT = 2,
    WON_SELLING_PRICE_SCHEDULE_FALL_PRODUCT = 3,
    WON_SELLING_PRICE_SCHEDULE_WINTER_PRODUCT = 4,
    WON_SELLING_PRICE_SCHEDULE_SUNDAY_PRODUCT = 10,
    WON_SELLING_PRICE_SCHEDULE_MONDAY_PRODUCT = 11,
    WON_SELLING_PRICE_SCHEDULE_TUESDAY_PRODUCT = 12,
    WON_SELLING_PRICE_SCHEDULE_WEDNESDAY_PRODUCT = 13,
    WON_SELLING_PRICE_SCHEDULE_THURSDAY_PRODUCT = 14,
    WON_SELLING_PRICE_SCHEDULE_FRIDAY_PRODUCT = 15,
    WON_SELLING_PRICE_SCHEDULE_SATURDAY_PRODUCT = 16,
};

/* Shared round-result encoding used by both Harvest Goddess television games.
 * In Rock-Paper-Scissors, zero is a player win, one a draw, and two a loss. In
 * Number Guessing, the same values mean a correct directional guess, an equal
 * number (replay), and an incorrect guess. Both scripts continue on zero or
 * one and terminate the round on two.
 *
 * 两个女神电视小游戏共用的回合结果编码。猜拳中 0/1/2 分别表示玩家胜／平／负；
 * 猜数字中相同数值分别表示方向猜对、数字相等而重来、方向猜错。两个脚本都会在
 * 0 或 1 时继续，并在 2 时结束该轮。 */
enum HarvestGoddessGameRoundResult
{
    HARVEST_GODDESS_GAME_ROUND_WIN = 0,
    HARVEST_GODDESS_GAME_ROUND_DRAW = 1,
    HARVEST_GODDESS_GAME_ROUND_LOSS = 2,
};

/* Apple identity selected by Won after shuffling. These values identify the
 * Super, Hyper, and Angel apples and are deliberately separate from the
 * numerically identical screen-position domain below.
 *
 * Won 洗牌后要求玩家寻找的苹果身份。三个数值分别标识 Super、Hyper、Angel
 * Apple；它们与下方数值相同的画面位置域含义不同，故意使用独立类型。 */
enum AppleShuffleApple
{
    APPLE_SHUFFLE_APPLE_SUPER = 1,
    APPLE_SHUFFLE_APPLE_HYPER = 2,
    APPLE_SHUFFLE_APPLE_ANGEL = 3,
};

/* Current screen position of each named apple during Won's shuffle game.
 * The shuffle permutations update three independent locals with this domain;
 * the player's three-choice answer is then compared with the selected apple's
 * position.
 *
 * Won 洗苹果游戏中每个命名苹果当前所在的画面位置。洗牌排列会用此类型更新三个
 * 独立局部变量，随后把玩家的三选一回答与目标苹果的位置进行比较。 */
enum AppleShufflePosition
{
    APPLE_SHUFFLE_POSITION_LEFT = 1,
    APPLE_SHUFFLE_POSITION_CENTER = 2,
    APPLE_SHUFFLE_POSITION_RIGHT = 3,
};

/* One of the six position transformations randomly applied during each round
 * of Won's apple shuffle. The values cover the identity, all three pairwise
 * swaps, and both three-position rotations.
 *
 * Won 苹果洗牌每回合随机采用的六种位置变换。取值完整覆盖保持原位、三种两两
 * 交换以及两个方向的三位置轮转。 */
enum AppleShuffleTransformation
{
    APPLE_SHUFFLE_TRANSFORMATION_KEEP_POSITIONS = 0,
    APPLE_SHUFFLE_TRANSFORMATION_SWAP_CENTER_RIGHT = 1,
    APPLE_SHUFFLE_TRANSFORMATION_SWAP_LEFT_CENTER = 2,
    APPLE_SHUFFLE_TRANSFORMATION_ROTATE_RIGHT = 3,
    APPLE_SHUFFLE_TRANSFORMATION_ROTATE_LEFT = 4,
    APPLE_SHUFFLE_TRANSFORMATION_SWAP_LEFT_RIGHT = 5,
};

#endif // GUARD_MFOMT_CONSTANTS_MINIGAMES_H
