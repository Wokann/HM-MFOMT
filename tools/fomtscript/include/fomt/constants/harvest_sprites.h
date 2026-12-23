#ifndef GUARD_CONSTANTS_HARVEST_SPRITES_H
#define GUARD_CONSTANTS_HARVEST_SPRITES_H

/* The hiring dialogue offers three durations. The save stores days remaining in three bits.
 * 雇佣对话提供三种时长，存档使用三位记录剩余工作天数。 */
enum HarvestSpriteWorkDays
{
    HARVEST_SPRITE_WORK_ONE_DAY = 1,
    HARVEST_SPRITE_WORK_THREE_DAYS = 3,
    HARVEST_SPRITE_WORK_ONE_WEEK = 7,
};

/* Harvest Sprite experience in one work category. Vanilla dialogue divides the
 * continuous value into four bands at 50, 100, and 150; values other than the
 * three proven boundaries remain numeric.
 *
 * 小矮人在一种工作类别中的经验值。原版对话以 50、100、150 为边界，将连续数值
 * 分成四档；除这三个已确认边界外，其他数值仍保持数字形式。
 */
enum HarvestSpriteTaskExperience
{
    HARVEST_SPRITE_TASK_EXPERIENCE_BEGINNER_MAX = 50,
    HARVEST_SPRITE_TASK_EXPERIENCE_IMPROVING_MAX = 100,
    HARVEST_SPRITE_TASK_EXPERIENCE_ENJOYING_MAX = 150,
};

/* The first three tasks index both experience arrays. NONE denotes an idle sprite.
 * 前三项用于索引工作和小游戏经验数组，NONE 表示未受雇。 */
enum HarvestSpriteTask
{
    HARVEST_SPRITE_TASK_HARVEST = 0,
    HARVEST_SPRITE_TASK_WATER = 1,
    HARVEST_SPRITE_TASK_ANIMALS = 2,
    HARVEST_SPRITE_TASK_NONE = 3,
};

/* Complete interaction-category domain built by each Harvest Sprite dialogue
 * script after inspecting the object held by the player. Values 1 through 5
 * are the five gift-preference bands and directly select both the response
 * text and the base friendship change. Value 6 is the no-applicable-gift
 * sentinel and continues into ordinary dialogue. Values 7 and 8 distinguish
 * a young animal from an adult animal; 9 through 11 group accessories,
 * cosmetics, and perfume. Value 12 is the tea-party invitation and enters the
 * separate season, location, time, and all-sprites-present validation path.
 * The seven sprite scripts in both FoMT and MFoMT use this same physical
 * domain; individual items assigned to preference bands differ by sprite.
 *
 * 各小矮人对话脚本在检查玩家手持物后构造的完整交互类别域。值 1～5 是五档
 * 礼物偏好，会直接选择回应文本和基础友好度变化；值 6 表示没有可处理的礼物，
 * 随后进入普通对话。值 7、8 分别表示幼年与成年动物；9～11 分别归类饰品、
 * 化妆品和香水；值 12 表示茶会邀请函，并进入独立的季节、地点、时间及七名
 * 小矮人是否全部在场的检查流程。FoMT 与 MFoMT 的七个小矮人脚本共用同一
 * 物理取值域，但每名小矮人划入各偏好档的具体物品不同。 */
enum HarvestSpriteInteractionCategory
{
    HARVEST_SPRITE_INTERACTION_FAVORITE_GIFT = 1,
    HARVEST_SPRITE_INTERACTION_LIKED_GIFT = 2,
    HARVEST_SPRITE_INTERACTION_NEUTRAL_GIFT = 3,
    HARVEST_SPRITE_INTERACTION_DISLIKED_GIFT = 4,
    HARVEST_SPRITE_INTERACTION_HATED_GIFT = 5,
    HARVEST_SPRITE_INTERACTION_NO_APPLICABLE_GIFT = 6,
    HARVEST_SPRITE_INTERACTION_YOUNG_ANIMAL = 7,
    HARVEST_SPRITE_INTERACTION_ADULT_ANIMAL = 8,
    HARVEST_SPRITE_INTERACTION_ACCESSORY = 9,
    HARVEST_SPRITE_INTERACTION_COSMETIC = 10,
    HARVEST_SPRITE_INTERACTION_PERFUME = 11,
    HARVEST_SPRITE_INTERACTION_TEA_PARTY_INVITATION = 12,
};

#endif // GUARD_CONSTANTS_HARVEST_SPRITES_H
