#ifndef GUARD_MFOMT_CONSTANTS_HEART_EVENTS_H
#define GUARD_MFOMT_CONSTANTS_HEART_EVENTS_H

/* Rick's blue-heart event stores the literal answer to whether his story was
 * boring. Value 0 is
 * the hurtful answer (-2000 love) and value 1 is the supportive answer
 * (+3000 love), so the values are named after the answers themselves.
 *
 * Rick 蓝心事件保存玩家对“故事是否无聊”的实际回答。它与通用二选一爱情
 * 事件变量不同：值 0 是伤人的回答（爱情度 -2000），值 1 是支持性的回答
 *（爱情度 +3000），因此数值直接按实际回答命名。 */
enum RickBlueHeartResponse
{
    RICK_BLUE_HEART_RESPONSE_BORED = 0,
    RICK_BLUE_HEART_RESPONSE_NOT_BORED = 1,
};

/* Gray's purple-heart event stores the literal wording selected by the player.
 * Assuming that Gray will eventually become a master is value 0 and loses
 * 2000 love; praising him as a master already is value 1 and gains 3000 love.
 * The values are therefore named after the answers rather than reward polarity.
 *
 * Gray 紫心事件保存玩家选择的实际回答。认为 Gray 将来会成为大师对应值 0，
 * 爱情度减少 2000；称赞他现在已经很出色对应值 1，爱情度增加 3000。
 * 因此数值按回答本身命名，而不按奖励的正负命名。 */
enum GrayPurpleHeartResponse
{
    GRAY_PURPLE_HEART_RESPONSE_FUTURE_MASTER = 0,
    GRAY_PURPLE_HEART_RESPONSE_ALREADY_GREAT = 1,
};

/* Mary's purple-heart event stores whether the player agreed to help find her
 * missing book. These values follow the two ordered dialogue branches in both
 * FoMT regions.
 *
 * Mary 紫心事件保存玩家是否答应帮助寻找遗失的书。这两个值与 FoMT 两个
 * 地区版本中有序的对话分支一致。 */
enum MaryPurpleHeartResponse
{
    MARY_PURPLE_HEART_RESPONSE_HELP_FIND_BOOK = 0,
    MARY_PURPLE_HEART_RESPONSE_REFUSE_TO_HELP = 1,
};

/* Ann's blue-heart event stores the literal selected answer, not a universal
 * favorable/unfavorable polarity. Values follow the ordered Show2TalkChoices
 * branches confirmed in both FoMT regions.
 *
 * Ann 蓝心事件保存玩家选择的实际回答，而不是统一的有利／不利极性。数值顺序
 * 已由 FoMT 的 US/JP 两版 Show2TalkChoices 分支共同确认。 */
enum AnnBlueHeartResponse
{
    ANN_BLUE_HEART_RESPONSE_TAKE_TO_CLINIC = 0,
    ANN_BLUE_HEART_RESPONSE_DO_NOT_KNOW = 1,
};

/* Ordered answers stored by Ann's purple-heart event in both FoMT regions.
 * The values preserve the physical two-choice branch order.
 *
 * FoMT 两个地区版本的 Ann 紫心事件保存的有序回答；数值保持物理二选一
 * 分支顺序。 */
enum AnnPurpleHeartResponse
{
    ANN_PURPLE_HEART_RESPONSE_LIKE_CLEANING = 0,
    ANN_PURPLE_HEART_RESPONSE_HATE_CLEANING = 1,
};

/* Ordered answers stored by Ann's yellow-heart event in both FoMT regions.
 * The values preserve the physical two-choice branch order.
 *
 * FoMT 两个地区版本的 Ann 黄心事件保存的有序回答；数值保持物理二选一
 * 分支顺序。 */
enum AnnYellowHeartResponse
{
    ANN_YELLOW_HEART_RESPONSE_LIKE_ANN = 0,
    ANN_YELLOW_HEART_RESPONSE_ONLY_FRIENDS = 1,
};

/* Ordered answers stored by Elli's blue-heart event in both FoMT regions.
 * The values preserve the physical two-choice branch order.
 *
 * FoMT 两个地区版本的 Elli 蓝心事件保存的有序回答；数值保持物理二选一
 * 分支顺序。 */
enum ElliBlueHeartResponse
{
    ELLI_BLUE_HEART_RESPONSE_REFUSE_TO_SEARCH = 0,
    ELLI_BLUE_HEART_RESPONSE_HELP_FIND_STU = 1,
};

/* Ordered seed choices stored by Karen's purple-heart event in both FoMT
 * regions. Values follow the physical menu order.
 *
 * FoMT 两个地区版本的 Karen 紫心事件保存的有序种子选择；数值遵循物理菜单
 * 顺序。 */
enum KarenPurpleHeartResponse
{
    KAREN_PURPLE_HEART_RESPONSE_MOONDROP_SEEDS = 0,
    KAREN_PURPLE_HEART_RESPONSE_PINK_CAT_SEEDS = 1,
};

/* Ordered activity choices stored by Popuri's blue-heart event in both FoMT
 * regions. Values follow the physical dialogue branch order.
 *
 * FoMT 两个地区版本的 Popuri 蓝心事件保存的有序行动选择；数值遵循物理对话
 * 分支顺序。 */
enum PopuriBlueHeartResponse
{
    POPURI_BLUE_HEART_RESPONSE_PLAY_WITH_CHILDREN = 0,
    POPURI_BLUE_HEART_RESPONSE_RETURN_TO_WORK = 1,
};

/* Ordered medicine answers stored by Doctor's black-heart event in both
 * MFoMT regions. Values follow the physical dialogue branch order.
 *
 * MFoMT 两个地区版本的 Doctor 黑心事件保存的有序药物回答；数值遵循物理对话
 * 分支顺序。 */
enum DoctorBlackHeartResponse
{
    DOCTOR_BLACK_HEART_RESPONSE_REFUSE_MEDICINE = 0,
    DOCTOR_BLACK_HEART_RESPONSE_TRY_MEDICINE = 1,
};

/* Ordered advice answers stored by Doctor's yellow-heart event in both MFoMT
 * regions. Values follow the physical dialogue branch order.
 *
 * MFoMT 两个地区版本的 Doctor 黄心事件保存的有序建议回答；数值遵循物理对话
 * 分支顺序。 */
enum DoctorYellowHeartResponse
{
    DOCTOR_YELLOW_HEART_RESPONSE_OPEN_YOUR_HEART = 0,
    DOCTOR_YELLOW_HEART_RESPONSE_SAY_DOCTOR_IS_FINE = 1,
};

/* Ordered answers stored by Gray's yellow-heart event in both MFoMT regions.
 * Values follow the physical dialogue branch order.
 *
 * MFoMT 两个地区版本的 Gray 黄心事件保存的有序回答；数值遵循物理对话分支
 * 顺序。 */
enum GrayYellowHeartResponse
{
    GRAY_YELLOW_HEART_RESPONSE_BELIEVE_HE_WILL_STAY = 0,
    GRAY_YELLOW_HEART_RESPONSE_EXPRESS_UNCERTAINTY = 1,
};

/* Ordered answers stored by Kai's yellow-heart event in both MFoMT regions.
 * Values follow the physical dialogue branch order.
 *
 * MFoMT 两个地区版本的 Kai 黄心事件保存的有序回答；数值遵循物理对话分支
 * 顺序。 */
enum KaiYellowHeartResponse
{
    KAI_YELLOW_HEART_RESPONSE_FORGET_ABOUT_PAST = 0,
    KAI_YELLOW_HEART_RESPONSE_SUGGEST_CHANGING = 1,
};

/* Ordered food-preference answers stored by Rick's black-heart event in both
 * MFoMT regions. Values follow the physical dialogue branch order.
 *
 * MFoMT 两个地区版本的 Rick 黑心事件保存的有序食物偏好回答；数值遵循物理
 * 对话分支顺序。 */
enum RickBlackHeartResponse
{
    RICK_BLACK_HEART_RESPONSE_LOVE_SPA_BOILED_EGGS = 0,
    RICK_BLACK_HEART_RESPONSE_DISLIKE_SPA_BOILED_EGGS = 1,
};

/* Ordered time estimates stored by Rick's purple-heart event in both MFoMT
 * regions. Values follow the physical dialogue branch order.
 *
 * MFoMT 两个地区版本的 Rick 紫心事件保存的有序时间估计；数值遵循物理对话
 * 分支顺序。 */
enum RickPurpleHeartResponse
{
    RICK_PURPLE_HEART_RESPONSE_THREE_DAYS = 0,
    RICK_PURPLE_HEART_RESPONSE_ONE_WEEK = 1,
};

/* This MFoMT slot is never written by any script in either region. Its only
 * observed use selects Doug's inherited Ann-related line at value 0 and his
 * normal meal invitation otherwise, so the enum describes behavior rather
 * than claiming an unobserved player choice.
 *
 * 此 MFoMT 槽位在两个地区版本的全部脚本中均没有写入点。唯一可观察用途是：
 * 值 0 显示 Doug 沿用的 Ann 相关台词，其他值显示普通用餐邀请，因此枚举按
 * 实际行为命名，不把它伪称为未经观察的玩家选择。 */
enum CliffYellowHeartDougFollowupState
{
    CLIFF_YELLOW_HEART_DOUG_FOLLOWUP_ASK_CARE_FOR_ANN = 0,
    CLIFF_YELLOW_HEART_DOUG_FOLLOWUP_OFFER_MEAL = 1,
};

/* Popuri's yellow-heart event stores which side the player chose during the
 * family argument. The three values come directly from the ordered Show3TalkChoices
 * branches and their subsequent dialogue in both FoMT regions.
 *
 * Popuri 黄心事件保存玩家在家庭争执中支持的一方。三个值直接来自 FoMT
 * 两个地区版本中 Show3TalkChoices 的选项顺序及其后续对话。 */
enum PopuriYellowHeartChoice
{
    POPURI_YELLOW_HEART_CHOICE_SUPPORT_POPURI = 0,
    POPURI_YELLOW_HEART_CHOICE_SUPPORT_RICK = 1,
    POPURI_YELLOW_HEART_CHOICE_SYMPATHIZE_WITH_LILLIA = 2,
};

/* Kai's purple-heart event stores the player's answer about current crops.
 * The values match the ordered Show3TalkChoices branches in both MFoMT regions.
 *
 * Kai 紫心事件保存玩家对当前种植作物的回答。各值对应 MFoMT 两个地区版本
 * 中 Show3TalkChoices 的选项顺序。 */
enum KaiPurpleHeartChoice
{
    KAI_PURPLE_HEART_CHOICE_PINK_CAT_FLOWERS = 0,
    KAI_PURPLE_HEART_CHOICE_MANY_PINEAPPLES = 1,
    KAI_PURPLE_HEART_CHOICE_NOTHING_YET = 2,
};

#endif // GUARD_MFOMT_CONSTANTS_HEART_EVENTS_H
