#ifndef GUARD_CONSTANTS_CHARACTERS_H
#define GUARD_CONSTANTS_CHARACTERS_H

/* The portrait heart changes at these minimum love values.
 * 对话头像旁的心色按以下爱情度下限切换。 */
enum CharacterLoveValue
{
    LOVE_HEART_BLACK_MIN = 0,
    LOVE_HEART_PURPLE_MIN = 10000,
    LOVE_HEART_BLUE_MIN = 20000,
    LOVE_HEART_GREEN_MIN = 30000,
    LOVE_HEART_YELLOW_MIN = 40000,
    LOVE_HEART_ORANGE_MIN = 50000,
    LOVE_HEART_RED_MIN = 60000,
    LOVE_MAX = 65535,
};

/* Gift scripts assign these categories before choosing the response and point changes.
 * The special favorite category also applies to the five girls in MFoMT.
 * Cliff's photograph and Ellen's stocking yarn use the event item category.
 *
 * 送礼脚本按交互类别选择回应和数值变化。女孩版的五位女村民也使用最爱礼物档。
 * 克里夫的照片和艾莲织袜子用的毛线属于角色事件物品。 */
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

#endif // GUARD_CONSTANTS_CHARACTERS_H
