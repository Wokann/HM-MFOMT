#ifndef GUARD_MFOMT_CONSTANTS_HARVEST_SPRITES_H
#define GUARD_MFOMT_CONSTANTS_HARVEST_SPRITES_H

/* Harvest Sprite work-contract duration in days. Vanilla hiring dialogue offers
 * one day, three days, or one week. The engine stores a numeric day count, so
 * other integer durations remain valid and are emitted numerically.
 *
 * 小矮人工作委托的天数。原版雇佣对话提供一天、三天或一周；引擎实际保存数字
 * 天数，因此其他整数时长仍然有效，并保持数字形式输出。
 */
enum HarvestSpriteWorkDays
{
    HARVEST_SPRITE_WORK_DAYS_ONE_DAY = 1,
    HARVEST_SPRITE_WORK_DAYS_THREE_DAYS = 3,
    HARVEST_SPRITE_WORK_DAYS_ONE_WEEK = 7,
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

/* Entity slots 70-73 form a reusable four-slot visual-effect group. MFoMT
 * uses all four for the farmhouse mirror transformation, the opening-event
 * transformation and a New Year's nightmare; FoMT also reuses slot 70 for
 * Harvest Goddess appearance effects. Their stable meaning is therefore the
 * script-local effect slot, not any one event or character.
 *
 * 实体槽 70-73 构成可复用的四槽视觉特效组。MFoMT 在农舍镜子换装、开场事件
 * 变身以及新年噩梦中都会使用全部四槽；FoMT 还会把槽 70 用于女神出现特效。
 * 因而其稳定语义是“脚本局部特效槽”，不能绑定到某个单独事件或人物。 */

/* Slots 94-97 are private actors of the crop and animal-care tutorials in all
 * four ROMs. Slot 94 consistently uses player animations; slots 95 and 96 are
 * the two adult chicken/cow/sheep demonstrations, and slot 97 is the
 * chick/calf/lamb demonstration. The animal names therefore describe the
 * slots' roles rather than one species.
 *
 * 四套 ROM 的种植及动物照料教程均把 94-97 用作教程私有演员。槽 94 始终使用
 * 主角动画；槽 95、96 分别演示两只成年鸡／牛／羊，槽 97 演示雏鸡／牛犊／
 * 羔羊。因此动物槽名称表示其教程角色，而不是绑定某一种动物。 */

/* Runtime entity 75 is the persistent ball actor. Across all four targets it
 * can occupy arbitrary maps, contributes an occupied rectangle when carried
 * into a generated mine floor, and is moved beside the basket and farm dog
 * when a festival reuses the current map. This behavior uniquely matches the
 * movable ITEM_ARTICLE_BALL in the complete article domain.
 *
 * 运行时实体 75 是持久化的球实体。四个目标中它都能位于任意地图；被带进矿层
 * 时会向随机矿层生成器提供占用矩形；节日复用当前地图时又会被移到篮子和农场狗
 * 旁边。该行为在完整物品域中唯一对应可移动的 ITEM_ARTICLE_BALL。 */

/* Harvest Sprite task values are shared by all four targets. The order is
 * confirmed by the engine Task enum and by each ROM's hiring dialogue.
 *
 * 四个目标版本共用的小矮人工作类型。其顺序已经由引擎 Task 枚举和各 ROM 的
 * 雇佣对话共同确认。 */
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

#endif // GUARD_MFOMT_CONSTANTS_HARVEST_SPRITES_H
