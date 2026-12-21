#ifndef GUARD_MFOMT_CONSTANTS_EVENTS_H
#define GUARD_MFOMT_CONSTANTS_EVENTS_H

/* Tool selected while the MFoMT protagonist repeatedly attacks Thomas during
 * the opening farm-offer scene. This is not ItemToolKind: its one-based values
 * are a private dialogue-state domain used to select Thomas's matching reply,
 * and the menu order places the hoe before the sickle.
 *
 * MFoMT 开场农场转让事件中，主角反复攻击 Thomas 时所选的工具。它不是
 * ItemToolKind：这里从 1 开始的数值是脚本私有的对话状态域，用于选择 Thomas
 * 对应的制止台词，而且菜单顺序是锄头先于镰刀。 */
enum MFoMTOpeningAttackTool
{
    MFOMT_OPENING_ATTACK_TOOL_HOE = 1,
    MFOMT_OPENING_ATTACK_TOOL_SICKLE = 2,
    MFOMT_OPENING_ATTACK_TOOL_AXE = 3,
    MFOMT_OPENING_ATTACK_TOOL_HAMMER = 4,
    MFOMT_OPENING_ATTACK_TOOL_WATERING_CAN = 5,
};

/* MFoMT's five girls' cooking requests share one state encoding. Zero means
 * that no dish has been selected. Values 1 and 2 are deliberately named as
 * recipe-selection seeds rather than dishes: each script combines the seed
 * with the current minute modulo five to select its requested recipe. Value 3
 * means that the requested dish was delivered; once all five fields reach 3,
 * the event clears all five back to zero.
 *
 * MFoMT 五位女孩的料理请求共用同一套状态编码。0 表示尚未选择菜品；1、2
 * 有意命名为配方选择种子，而不是某道固定料理，因为各脚本会把该值与当前分钟
 * 对 5 取模后共同决定请求内容。3 表示已经交付请求的料理；五个字段全部达到 3
 * 后，事件会把它们一起清零。 */
enum GirlsCookingRequestState
{
    GIRLS_COOKING_REQUEST_STATE_INACTIVE = 0,
    GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_1 = 1,
    GIRLS_COOKING_REQUEST_STATE_RECIPE_SEED_2 = 2,
    GIRLS_COOKING_REQUEST_STATE_COMPLETED = 3,
};

/* Temporary response state used by each of MFoMT's five individual cooking-
 * request scripts. Zero is the initialization state before the player answers;
 * one follows choice option 1 and keeps the request active, while two follows
 * choice option 2 and immediately runs the shared cancellation cleanup.
 *
 * MFoMT 五个独立料理请求脚本共用的临时回答状态。0 是玩家回答前的初始化
 * 状态；1 对应选项一并保留请求，2 对应选项二并立即执行整组请求的取消清理。 */
enum GirlsCookingRequestResponse
{
    GIRLS_COOKING_REQUEST_RESPONSE_PENDING = 0,
    GIRLS_COOKING_REQUEST_RESPONSE_ACCEPTED = 1,
    GIRLS_COOKING_REQUEST_RESPONSE_DECLINED = 2,
};

/* Popuri's recipe indices in MFoMT's five-girl cooking request. Her order
 * script derives one index from its saved recipe seed and the current minute.
 *
 * MFoMT 五位女孩料理委托中 Popuri 的配方索引。她的点餐脚本根据已保存的
 * 配方种子与当前分钟计算出其中一个索引。 */
enum PopuriCookingRequestDish
{
    POPURI_COOKING_REQUEST_DISH_JAPANESE_OMELET = 0,
    POPURI_COOKING_REQUEST_DISH_OMELET = 1,
    POPURI_COOKING_REQUEST_DISH_OMELET_RICE = 2,
    POPURI_COOKING_REQUEST_DISH_BOILED_EGG = 3,
    POPURI_COOKING_REQUEST_DISH_EGG_BOWL = 4,
};

/* Karen's separate recipe-index domain. Its numeric values must not be
 * interpreted through another girl's dish list.
 *
 * Karen 的独立配方索引域；其中的数字不能按照其他女孩的料理列表解释。 */
enum KarenCookingRequestDish
{
    KAREN_COOKING_REQUEST_DISH_FRENCH_FRIES = 0,
    KAREN_COOKING_REQUEST_DISH_POPCORN = 1,
    KAREN_COOKING_REQUEST_DISH_PIZZA = 2,
    KAREN_COOKING_REQUEST_DISH_SASHIMI = 3,
    KAREN_COOKING_REQUEST_DISH_TEMPURA = 4,
};

/* Ann's separate recipe-index domain. The selected index is compared with the
 * food held by the player before her request is accepted.
 *
 * Ann 的独立配方索引域；接受她的委托前，所选索引会与玩家手持料理核对。 */
enum AnnCookingRequestDish
{
    ANN_COOKING_REQUEST_DISH_CHEESE_FONDUE = 0,
    ANN_COOKING_REQUEST_DISH_TRUFFLE_RICE = 1,
    ANN_COOKING_REQUEST_DISH_CAKE = 2,
    ANN_COOKING_REQUEST_DISH_PANCAKES = 3,
    ANN_COOKING_REQUEST_DISH_STEW = 4,
};

/* Mary's separate recipe-index domain. These five values describe only Mary's
 * requested dishes in this event.
 *
 * Mary 的独立配方索引域；这五个值只描述本事件中 Mary 请求的料理。 */
enum MaryCookingRequestDish
{
    MARY_COOKING_REQUEST_DISH_VEGGIE_JUICE = 0,
    MARY_COOKING_REQUEST_DISH_RELAX_TEA = 1,
    MARY_COOKING_REQUEST_DISH_RAISIN_BREAD = 2,
    MARY_COOKING_REQUEST_DISH_CHOCOLATE_CAKE = 3,
    MARY_COOKING_REQUEST_DISH_VEGGIE_LATTE = 4,
};

/* Elli's separate recipe-index domain. Sharing the numeric range zero through
 * four with the other girls does not make their dish meanings interchangeable.
 *
 * Elli 的独立配方索引域。虽然同样使用 0 至 4，但不能与其他女孩的料理含义互换。 */
enum ElliCookingRequestDish
{
    ELLI_COOKING_REQUEST_DISH_HOT_MILK = 0,
    ELLI_COOKING_REQUEST_DISH_MOON_DUMPLINGS = 1,
    ELLI_COOKING_REQUEST_DISH_STRAWBERRY_MILK = 2,
    ELLI_COOKING_REQUEST_DISH_SALAD = 3,
    ELLI_COOKING_REQUEST_DISH_SANDWICH = 4,
};

/* Source of the Moon Dumplings given to the selected partner in MFoMT's Moon
 * Viewing event. Zero means that no gift can be made; one makes the script lift
 * and consume a matching rucksack entry, while two consumes the matching food
 * that the player was already holding. Both nonzero paths grant the same love
 * increase and partner response.
 *
 * MFoMT 月见节向所选伴侣赠送赏月丸子时使用的来源状态。0 表示无法赠送；1 会
 * 从背包找到对应食物、举起后消耗该格；2 则直接消耗玩家已经手持的对应食物。
 * 两个非零分支都会增加相同爱情度并进入伴侣回应。 */
enum MoonDumplingGiftSource
{
    MOON_DUMPLING_GIFT_UNAVAILABLE = 0,
    MOON_DUMPLING_GIFT_FROM_RUCKSACK = 1,
    MOON_DUMPLING_GIFT_FROM_HELD_ITEM = 2,
};

/* Six examination results computed by the clinic script from the player's
 * stamina percentage and fatigue. Results 0-2 cover stamina at or above 50
 * percent; results 3-5 cover stamina below 50 percent. Result 1 combines two
 * paths: stamina at 50-69 percent with fatigue below 70, or stamina at least
 * 70 percent with fatigue from 50 through 69. It is therefore a health-state
 * classification rather than a fatigue-only grade or a disease diagnosis.
 * Results 4 and 5 currently display the same final recommendation, but remain
 * distinct because they represent moderate and high fatigue respectively.
 *
 * 诊所脚本根据玩家体力百分比与疲劳值计算六种检查结果。0-2 对应
 * 不低于 50% 的体力，3-5 对应低于 50% 的体力。结果 1 合并了两条
 * 路径：体力 50%-69% 且疲劳低于 70，或体力不低于 70% 且疲劳为
 * 50-69。因此它是综合健康状态分类，不是纯疲劳等级或疾病诊断。结果 4
 * 与 5 目前显示相同的最终建议，但分别代表中等疲劳与高疲劳，必须保持为两个物理值。 */
enum ClinicExaminationResult
{
    CLINIC_EXAM_RESULT_HEALTHY = 0,
    CLINIC_EXAM_RESULT_MODERATE_STAMINA_OR_FATIGUE = 1,
    CLINIC_EXAM_RESULT_HIGH_FATIGUE = 2,
    CLINIC_EXAM_RESULT_LOW_STAMINA = 3,
    CLINIC_EXAM_RESULT_LOW_STAMINA_AND_MODERATE_FATIGUE = 4,
    CLINIC_EXAM_RESULT_LOW_STAMINA_AND_HIGH_FATIGUE = 5,
};

/* Thomas's winter request interaction uses the same three transient values in
 * all four targets. The script sets 1 while examining the held item, returns
 * to 0 after every rejected item, and writes 2 only after accepting the exact
 * requested item. FoMT stores it at 266 and MFoMT at 274. MFoMT-US/JP Ghidra
 * VarGet dispatch independently resolves slot 274 to the same physical field.
 *
 * 托马斯冬季委托交付在四个目标版本中使用相同的三种临时状态。脚本检查手持
 * 物品时写入 1；任何错误物品都会恢复为 0；只有接受正确委托物品后才写入 2。
 * FoMT 使用槽 266，MFoMT 使用槽 274；MFoMT-US/JP 的 Ghidra VarGet 分发表
 * 又分别确认槽 274 指向相同的物理字段。 */
enum ThomasRandomItemRequestDeliveryState
{
    THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_IDLE = 0,
    THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_CHECKING_ITEM = 1,
    THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_COMPLETED = 2,
};

/* Thomas chooses one of five mineral gifts for the Winter 25 stocking event.
 * Zero is the cleared/inactive value; the native selector returns 1-5 and the
 * event script maps each value directly to the corresponding article. The
 * exact native outcome counts out of 256 are 126, 43, 43, 43 and 1 in the
 * declaration order below.
 *
 * Thomas 会为冬 25 日袜子事件选择五种矿石礼物之一。零表示已清除／未激活；
 * 原生选择函数返回 1-5，事件脚本会把每个值直接映射到对应物品。按照下列声明
 * 顺序，五种结果在 256 种原生随机输入中精确占 126、43、43、43、1 种。 */
enum ThomasStockingGift
{
    THOMAS_STOCKING_GIFT_NONE = 0,
    THOMAS_STOCKING_GIFT_MYSTRILE = 1,
    THOMAS_STOCKING_GIFT_ORICHALC = 2,
    THOMAS_STOCKING_GIFT_MOON_STONE = 3,
    THOMAS_STOCKING_GIFT_SAND_ROSE = 4,
    THOMAS_STOCKING_GIFT_ALEXANDRITE = 5,
};

/* Achievement event variables use a common three-state lifecycle in all four
 * targets. The threshold check starts only from 0, writes 1 before the Harvest
 * Goddess presentation begins, and writes 2 after the dialogue and reward-side
 * effects finish. This applies to the pedometer, shipping, fishing, and mine
 * achievement variables named above.
 *
 * 四个目标版本的成就事件变量共用三阶段生命周期。阈值检查只从 0 状态触发，
 * 女神演出开始前写入 1，对话及奖励副作用结束后写入 2。该状态适用于上方已
 * 命名的计步、出货、钓鱼与矿场成就变量。 */
enum AchievementEventState
{
    ACHIEVEMENT_EVENT_NOT_REACHED = 0,
    ACHIEVEMENT_EVENT_PRESENTING = 1,
    ACHIEVEMENT_EVENT_COMPLETED = 2,
};

/* Cliff's winery employment status. Value 1 is used while he has the
 * temporary grape-harvest job; the permanent-job event writes value 2.
 *
 * Cliff 的酒庄就业状态。1 表示葡萄收获期间的临时工作，永久雇佣事件写入 2。 */
enum CliffWineryEmploymentStatus
{
    CLIFF_WINERY_NOT_EMPLOYED = 0,
    CLIFF_WINERY_TEMPORARY_HARVEST_WORKER = 1,
    CLIFF_WINERY_PERMANENT_EMPLOYEE = 2,
};

/* Requested-item indices for Thomas's wager errand with the mayor of the
 * neighboring town. All four targets select the same ten items in the same
 * order and later dispatch item validation and reminder dialogue through this
 * stored index.
 *
 * Thomas 与邻镇镇长打赌后委托玩家寻找物品时使用的索引。四个目标版本以相同
 * 顺序选择同一组十件物品，之后据此分派物品验证和提醒对话。 */
enum ThomasRandomItemRequestItem
{
    THOMAS_RANDOM_ITEM_REQUEST_DIAMOND = 0,
    THOMAS_RANDOM_ITEM_REQUEST_BRACELET = 1,
    THOMAS_RANDOM_ITEM_REQUEST_GREEN_PEPPER = 2,
    THOMAS_RANDOM_ITEM_REQUEST_GOLDEN_EGG = 3,
    THOMAS_RANDOM_ITEM_REQUEST_BLACK_GRASS = 4,
    THOMAS_RANDOM_ITEM_REQUEST_WHITE_GRASS = 5,
    THOMAS_RANDOM_ITEM_REQUEST_TRUFFLE = 6,
    THOMAS_RANDOM_ITEM_REQUEST_MOON_STONE = 7,
    THOMAS_RANDOM_ITEM_REQUEST_AEPFE_APPLE = 8,
    THOMAS_RANDOM_ITEM_REQUEST_RICE_CAKE = 9,
};

/* Classification produced while Thomas checks the player's held item against
 * his random request. Zero is an unrelated item, one is an exact match, and
 * the remaining values identify deliberately handled near-misses that select
 * a more specific rejection dialogue. The four script sets use the same
 * physical values, including the non-sequential mushroom value 12.
 *
 * Thomas 核对玩家手持物与随机委托时产生的分类。0 表示无关物品，1 表示完全
 * 匹配，其余值表示会触发专用拒绝对话的易混淆物品。四套脚本使用相同物理值，
 * 其中蘑菇类别特意使用不连续的数值 12。 */
enum ThomasRandomItemDeliveryMatchResult
{
    THOMAS_RANDOM_ITEM_DELIVERY_UNRELATED_ITEM = 0,
    THOMAS_RANDOM_ITEM_DELIVERY_EXACT_MATCH = 1,
    THOMAS_RANDOM_ITEM_DELIVERY_PINK_DIAMOND = 2,
    THOMAS_RANDOM_ITEM_DELIVERY_OTHER_JEWELRY = 3,
    THOMAS_RANDOM_ITEM_DELIVERY_NON_GOLDEN_EGG = 4,
    THOMAS_RANDOM_ITEM_DELIVERY_EGG_DISH = 5,
    THOMAS_RANDOM_ITEM_DELIVERY_WRONG_GRASS = 6,
    THOMAS_RANDOM_ITEM_DELIVERY_TRUFFLE_RICE = 7,
    THOMAS_RANDOM_ITEM_DELIVERY_REGULAR_APPLE = 8,
    THOMAS_RANDOM_ITEM_DELIVERY_OTHER_SPECIAL_APPLE = 9,
    THOMAS_RANDOM_ITEM_DELIVERY_COOKED_APPLE = 10,
    THOMAS_RANDOM_ITEM_DELIVERY_ROASTED_RICE_CAKE = 11,
    THOMAS_RANDOM_ITEM_DELIVERY_MUSHROOM = 12,
};

/* Alternating phases of the town's Golden Lumber anger sequence. The event
 * dispatcher enters phase 1, the first dialogue sequence advances it to 2,
 * and the second sequence resets it to 0.
 *
 * 全镇居民因黄金木材发怒事件的交替阶段。调度器进入阶段 1，第一段对话推进到
 * 阶段 2，第二段对话再重置为 0。 */
enum GoldenLumberAngerDialoguePhase
{
    GOLDEN_LUMBER_ANGER_DIALOGUE_INACTIVE = 0,
    GOLDEN_LUMBER_ANGER_DIALOGUE_FIRST_SEQUENCE = 1,
    GOLDEN_LUMBER_ANGER_DIALOGUE_SECOND_SEQUENCE = 2,
};

/* Ordered accept/decline result of Thomas's random-item request. The two
 * values follow the physical dialogue-choice order in both game families.
 *
 * Thomas 随机物品委托的有序接受／拒绝结果；两个值遵循男女两版的物理对话
 * 选择顺序。 */
enum ThomasRandomItemRequestChoice
{
    THOMAS_RANDOM_ITEM_REQUEST_ACCEPTED = 0,
    THOMAS_RANDOM_ITEM_REQUEST_DECLINED = 1,
};

/* Ordered advice choices in Basil's letter event, confirmed by the paired
 * dialogue branches in both regions of the applicable game.
 *
 * Basil 信件事件中的有序建议选项；由对应游戏两个地区版本的配套对话分支确认。 */
enum BasilLetterAdviceChoice
{
    BASIL_LETTER_ADVICE_APOLOGIZE = 0,
    BASIL_LETTER_ADVICE_EXPLAIN_ERROR = 1,
};

/* Ordered intervention choices in Doug and Duke's argument event, confirmed
 * by the paired dialogue branches in both regions.
 *
 * Doug 与 Duke 争执事件中的有序介入选项；由两个地区版本的配套对话分支确认。 */
enum DougDukeArgumentChoice
{
    DOUG_DUKE_ARGUMENT_STOP_FIGHT = 0,
    DOUG_DUKE_ARGUMENT_DO_NOT_INTERVENE = 1,
};

/* Ordered advice choices in Harris's Aja letter event, confirmed by the paired
 * dialogue branches in both regions of the applicable game.
 *
 * Harris 的 Aja 信件事件中的有序建议选项；由对应游戏两个地区版本的配套对话
 * 分支确认。 */
enum HarrisAjaLetterAdviceChoice
{
    HARRIS_AJA_LETTER_ADVICE_TELL_HER_FEELINGS = 0,
    HARRIS_AJA_LETTER_ADVICE_THINK_FOR_YOURSELF = 1,
};

/* Ordered advice selected after Zack finds the shipping bin empty. The
 * complete eight-value cycle is written and dispatched directly by the same
 * script in all four original targets, then wraps from fishing back to
 * chickens.
 *
 * Zack 发现出货箱为空后依次给出的建议。四套原版脚本都直接写入并分派同一套
 * 八值完整循环，钓鱼建议之后会回到养鸡建议。 */
enum ZackEmptyShippingBinAdvice
{
    ZACK_EMPTY_SHIPPING_BIN_ADVICE_RAISE_CHICKENS_FOR_EGGS = 0,
    ZACK_EMPTY_SHIPPING_BIN_ADVICE_RAISE_COWS_FOR_MILK = 1,
    ZACK_EMPTY_SHIPPING_BIN_ADVICE_RAISE_SHEEP_FOR_WOOL = 2,
    ZACK_EMPTY_SHIPPING_BIN_ADVICE_MINE_ORE = 3,
    ZACK_EMPTY_SHIPPING_BIN_ADVICE_WINTER_LAKE_MINE_GEMS = 4,
    ZACK_EMPTY_SHIPPING_BIN_ADVICE_FORAGE_MOUNTAINS_AND_FORESTS = 5,
    ZACK_EMPTY_SHIPPING_BIN_ADVICE_GROW_CROPS = 6,
    ZACK_EMPTY_SHIPPING_BIN_ADVICE_CATCH_FISH = 7,
};

/* Persistent marker written only when the player names the hidden marriage
 * candidate in the Harvest Goddess's ten-offering matchmaking question. The
 * menu's sixth entry is stored as zero-based marker 5. FoMT's hidden choice is
 * the Harvest Goddess; MFoMT's is Kappa.
 *
 * 女神十次供奉牵线问题中，玩家选择隐藏结婚候选人时写入的持久标记。菜单第六项
 * 以从零计数的标记 5 保存；FoMT 对应女神，MFoMT 对应河童。 */
enum HiddenMarriageCandidatePreference
{
    HIDDEN_MARRIAGE_CANDIDATE_NOT_SELECTED = 0,
    HIDDEN_MARRIAGE_CANDIDATE_KAPPA = 5,
};

/* General event-script lifecycle used by ordinary story and system events.
 * The verified dispatchers initialize these fields to 0, write 1 when an
 * event is scheduled or running, and write 2 after its final side effects.
 * Recurring events may later reset COMPLETED to NOT_STARTED. Domains with
 * more specific meanings keep their dedicated enum types instead.
 *
 * 普通剧情与系统事件使用的通用脚本生命周期。已核实的调度器以 0 初始化，
 * 在事件已调度或正在执行时写入 1，并在最终副作用完成后写入 2。可重复事件
 * 之后可能将 COMPLETED 重置为 NOT_STARTED；具有更具体含义的值域继续使用
 * 各自的专用枚举。 */
enum EventLifecycleState
{
    EVENT_LIFECYCLE_NOT_STARTED = 0,
    EVENT_LIFECYCLE_IN_PROGRESS = 1,
    EVENT_LIFECYCLE_COMPLETED = 2,
};

#endif // GUARD_MFOMT_CONSTANTS_EVENTS_H
