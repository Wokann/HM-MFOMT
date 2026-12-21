#ifndef GUARD_MFOMT_CONSTANTS_TELEVISION_H
#define GUARD_MFOMT_CONSTANTS_TELEVISION_H

/* Ordered TV Shopping item IDs shared by all four targets. Delivery dispatch
 * in the engine maps 0-14 to farmhouse upgrades and 15 to the Power Berry;
 * the shopping state uses 16 as its no-selection/no-order sentinel.
 *
 * 四个目标版本共用的电视购物商品顺序 ID。引擎的送货分派将 0-14 映射到
 * 农舍设施与厨具，将 15 映射到力量果实；购物状态以 16 明确表示当前没有
 * 选择商品或等待送货的订单。 */
enum TVShoppingItemId
{
    TV_SHOPPING_ITEM_CLOCK = 0,
    TV_SHOPPING_ITEM_MIRROR = 1,
    TV_SHOPPING_ITEM_REFRIGERATOR = 2,
    TV_SHOPPING_ITEM_SHELF = 3,
    TV_SHOPPING_ITEM_KITCHEN = 4,
    TV_SHOPPING_ITEM_CARPET = 5,
    TV_SHOPPING_ITEM_LARGE_BED = 6,
    TV_SHOPPING_ITEM_KNIFE = 7,
    TV_SHOPPING_ITEM_FRYING_PAN = 8,
    TV_SHOPPING_ITEM_POT = 9,
    TV_SHOPPING_ITEM_MIXER = 10,
    TV_SHOPPING_ITEM_WHISK = 11,
    TV_SHOPPING_ITEM_ROLLING_PIN = 12,
    TV_SHOPPING_ITEM_OVEN = 13,
    TV_SHOPPING_ITEM_SEASONING_SET = 14,
    TV_SHOPPING_ITEM_POWER_BERRY = 15,
    TV_SHOPPING_ITEM_NONE = 16,
};

/* Final result of a TV Shopping phone purchase attempt. Every merchandise
 * branch in all four vanilla script sets assigns exactly these values, and
 * the common closing switch maps them to order confirmation, insufficient
 * funds, or the player's explicit refusal.
 *
 * 电视购物电话订单的最终结果。四套原版脚本中的每个商品分支都只赋予这三个
 * 值，公共结尾 switch 分别将其映射到确认订单、余额不足以及玩家主动放弃。 */
enum TVShoppingPhoneOrderOutcome
{
    TV_SHOPPING_PHONE_ORDER_PURCHASED = 0,
    TV_SHOPPING_PHONE_ORDER_INSUFFICIENT_FUNDS = 1,
    TV_SHOPPING_PHONE_ORDER_DECLINED = 2,
};

/* Television presentation slots shared by all four targets. These IDs select
 * the television frame, presenter, or weather image used by subsequent text;
 * they are not script IDs. The mapping is established by the complete channel
 * dispatchers, the program-transition test script, and matching US/JP calls in
 * both protagonist versions. HARVEST_THEATER is intentionally a presentation
 * family used by several drama programs. LATE_NIGHT and NO_SIGNAL describe
 * their proven scheduling roles without guessing the exact artwork.
 *
 * 四个目标版本共用的电视显示槽。这些 ID 选择后续文本使用的电视边框、主持人或
 * 天气画面，并不是脚本 ID。映射由完整频道分派脚本、节目切换测试脚本，以及
 * 男女版 US/JP 的一致调用共同确认。HARVEST_THEATER 刻意表示多个电视剧共用的
 * 显示族；LATE_NIGHT 与 NO_SIGNAL 只描述已证实的播放时段作用，不猜测具体图像。 */
enum TelevisionProgramId
{
    TELEVISION_PROGRAM_CARD_COLLECTOR_CHISATO = 0,
    TELEVISION_PROGRAM_LATE_NIGHT = 1,
    TELEVISION_PROGRAM_MY_DEAR_PRINCESS = 2,
    TELEVISION_PROGRAM_DUELING_CHEFS = 3,
    TELEVISION_PROGRAM_HARVEST_THEATER = 4,
    TELEVISION_PROGRAM_FISHING_HOUR = 5,
    TELEVISION_PROGRAM_F314M_GRAND_PRIX = 6,
    TELEVISION_PROGRAM_HARVEST_GODDESS_GAME = 7,
    TELEVISION_PROGRAM_LIFE_ON_THE_FARM_ADVANCED = 8,
    TELEVISION_PROGRAM_LIFE_ON_THE_FARM_BEGINNER = 9,
    TELEVISION_PROGRAM_AARON_CHANGES = 10,
    TELEVISION_PROGRAM_MECHABOT_ULTROR = 11,
    TELEVISION_PROGRAM_MECHABOT_ZERO = 12,
    TELEVISION_PROGRAM_MINERAL_TOWN_FRIENDS = 13,
    TELEVISION_PROGRAM_CALENDAR = 14,
    TELEVISION_PROGRAM_NEW_YEAR_SPRING_SPECIAL = 15,
    TELEVISION_PROGRAM_NO_SIGNAL = 16,
    TELEVISION_PROGRAM_STAR_LILY_BANDIT_GIRL = 17,
    TELEVISION_PROGRAM_ST_EMERALD_ACADEMY = 18,
    TELEVISION_PROGRAM_MINE_RESEARCH_GROUP = 19,
    TELEVISION_PROGRAM_TV_SHOPPING = 20,
    TELEVISION_PROGRAM_WEATHER_CLEAR = 21,
    TELEVISION_PROGRAM_WEATHER_RAIN = 22,
    TELEVISION_PROGRAM_WEATHER_SNOW = 23,
    TELEVISION_PROGRAM_WEATHER_TYPHOON = 24,
    TELEVISION_PROGRAM_WEATHER_SNOWSTORM = 25,
    TELEVISION_PROGRAM_NEW_YEAR_WINTER_SPECIAL = 26,
};

/* Input results returned by ShowTelevisionMessage. The four directional
 * values are confirmed by both the native television dispatcher and the
 * official English "Life on the Farm" tutorial: Up selects weather, Down
 * keeps the farming program, Right selects news, and Left selects variety.
 * A non-directional advance result continues/fast-forwards the text, while B
 * turns the television off.
 *
 * ShowTelevisionMessage 返回的输入结果。四个方向值已由原生电视分派脚本和
 * 官方英文版 "Life on the Farm" 教学共同确认：上键选择天气，下键保留农业
 * 教学节目，右键选择新闻，左键选择综艺。非方向键的继续结果用于继续／快进
 * 文本，B 键结果用于关闭电视。 */
enum TelevisionInput
{
    TELEVISION_INPUT_UP_WEATHER = 0,
    TELEVISION_INPUT_DOWN_FARM_PROGRAM = 1,
    TELEVISION_INPUT_RIGHT_NEWS = 2,
    TELEVISION_INPUT_LEFT_VARIETY = 3,
    TELEVISION_INPUT_ADVANCE_TEXT = 4,
    TELEVISION_INPUT_TURN_OFF = 5,
};

/* TV Shopping delivery-state values are shared by all sixteen products. The
 * FoMT and MFoMT tables are eight slots apart, while US and JP preserve the
 * same order within each game. All four sets of delivery scripts write 1 on
 * entering Thomas's delivery scene and 2 only after granting the corresponding
 * furnishing, utensil, or Power Berry.
 *
 * 电视购物十六种商品共用的配送状态。FoMT 与 MFoMT 的整张表相差八个槽位，
 * 同一游戏的 US/JP 顺序一致。四套配送脚本都在进入托马斯送货场景时写入 1，
 * 并且只在实际授予对应家具、厨具或力量果实后写入 2。 */
enum TVShoppingDeliveryState
{
    TV_SHOPPING_DELIVERY_NOT_STARTED = 0,
    TV_SHOPPING_DELIVERY_IN_PROGRESS = 1,
    TV_SHOPPING_DELIVERY_COMPLETED = 2,
};

#endif // GUARD_MFOMT_CONSTANTS_TELEVISION_H
