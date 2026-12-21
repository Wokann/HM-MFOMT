#ifndef GUARD_MFOMT_CONSTANTS_CHARACTERS_H
#define GUARD_MFOMT_CONSTANTS_CHARACTERS_H

/* Absolute romantic-love value and the seven visible heart-colour lower
 * bounds. The game stores a continuous 0-65535 value, so arbitrary numeric
 * values remain valid; these named members are the exact boundaries used by
 * romance and rival-event dispatchers. A comparison against the next colour's
 * lower bound expresses the upper edge of the current colour, for example
 * `love < LOVE_HEART_PURPLE_MIN` means a black heart.
 *
 * 爱情度的绝对值，以及七种可见心色的下界。游戏实际保存的是
 * 0--65535 连续数值，因此仍允许任意数字；下列名称是恋爱与情敌事件
 * 分派器实际使用的精确边界。与下一心色下界比较即表示当前心色的
 * 上界，例如 `love < LOVE_HEART_PURPLE_MIN` 表示黑心。
 */
enum CharacterLoveValue
{
    LOVE_HEART_BLACK_MIN = 0,
    LOVE_HEART_PURPLE_MIN = 10000,
    LOVE_HEART_BLUE_MIN = 20000,
    LOVE_HEART_GREEN_MIN = 30000,
    LOVE_HEART_YELLOW_MIN = 40000,
    LOVE_HEART_ORANGE_MIN = 50000,
    LOVE_HEART_RED_MIN = 60000,
};

/* Complete held-item interaction category used by the ordinary NPC dialogue
 * and gift-response scripts. Each script constructs this value from the
 * concrete food, article, animal, and current event state, then consumes it
 * in response selection, friendship/love adjustment, and item-consumption
 * branches. Category 0 is the additional highest preference band used by
 * marriage candidates. Categories 1-5 are the common gift bands; 6 bypasses
 * gift handling; 7 and 8 select favorable and unfavorable animal reactions.
 * Categories 9-11 are the shared accessory, cosmetic, and perfume groups.
 * Category 12 is present in the contiguous physical value domain but is never
 * produced or consumed by any of the four complete retail script sets, so it
 * remains an explicit unused value instead of borrowing a neighboring meaning.
 * Category 13 is reserved for a character-specific event item (for example
 * Cliff's photograph or Ellen's stocking-event yarn), so its name remains
 * intentionally generic. Category 14 is selected only by the Spring or
 * Winter Thanksgiving gift-exchange paths. The physical domain is shared by
 * FoMT and MFoMT, while individual item classification remains script- and
 * target-specific.
 *
 * 普通 NPC 对话及礼物回应脚本使用的完整手持物交互类别。每个脚本根据具体食品、
 * 物品、动物及当前事件状态构造该值，再用它选择回应、调整友好度／爱情度并判断
 * 是否消耗手持物。类别 0 是婚恋候选额外使用的最高偏好档；1～5 是通用五档
 * 礼物偏好；6 跳过礼物处理；7、8 分别选择正面和负面的动物回应；9～11 分别
 * 表示饰品、化妆品和香水。类别 12 位于连续物理取值域中，但四套完整零售脚本
 * 均未产生或消费该值，因此显式保留为未使用项，不套用相邻类别的含义。类别 13
 * 专用于人物各自的事件物品（例如 Cliff 的
 * 照片或 Ellen 织袜事件所需的毛线），因此有意保留通用名称；类别 14 只由春季
 * 或冬季感恩节礼物交换路径设置。FoMT 与 MFoMT 共用该物理域，但具体物品归类
 * 仍由各脚本及目标版本独立决定。 */
enum NpcHeldItemInteractionCategory
{
    NPC_INTERACTION_SPECIAL_FAVORITE_GIFT = 0,
    NPC_INTERACTION_FAVORITE_GIFT = 1,
    NPC_INTERACTION_LIKED_GIFT = 2,
    NPC_INTERACTION_NEUTRAL_GIFT = 3,
    NPC_INTERACTION_DISLIKED_GIFT = 4,
    NPC_INTERACTION_HATED_GIFT = 5,
    NPC_INTERACTION_NO_APPLICABLE_GIFT = 6,
    NPC_INTERACTION_FAVORABLE_ANIMAL_RESPONSE = 7,
    NPC_INTERACTION_UNFAVORABLE_ANIMAL_RESPONSE = 8,
    NPC_INTERACTION_ACCESSORY = 9,
    NPC_INTERACTION_COSMETIC = 10,
    NPC_INTERACTION_PERFUME = 11,
    NPC_INTERACTION_UNUSED_12 = 12,
    NPC_INTERACTION_CHARACTER_EVENT_ITEM = 13,
    NPC_INTERACTION_THANKSGIVING_GIFT = 14,
};

/* Complete female-protagonist outfit-color domain. MFoMT-US and MFoMT-JP use
 * the same six-value order. The native getter extracts the saved state's low
 * three bits; the setter accepts only 0 through 5 and ignores 6 and 7.
 *
 * 完整的女主角服装颜色域。MFoMT-US 与 MFoMT-JP 使用相同的六值顺序。原生
 * getter 提取存档状态的低三位；setter 只接受 0 到 5，并忽略 6 和 7。 */
enum OutfitColor
{
    OUTFIT_COLOR_BLUE = 0,
    OUTFIT_COLOR_PINK = 1,
    OUTFIT_COLOR_GREEN = 2,
    OUTFIT_COLOR_ORANGE = 3,
    OUTFIT_COLOR_WHITE = 4,
    OUTFIT_COLOR_RED = 5,
};

#endif // GUARD_MFOMT_CONSTANTS_CHARACTERS_H
