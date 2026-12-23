#ifndef GUARD_CONSTANTS_FESTIVALS_H
#define GUARD_CONSTANTS_FESTIVALS_H

/* The entry screen numbers chickens first, independently of AnimalKind. 报名界面单独编号，鸡排在首位。 */
enum FestivalAnimalKind
{
    FESTIVAL_ANIMAL_CHICKEN = 0,
    FESTIVAL_ANIMAL_COW = 1,
    FESTIVAL_ANIMAL_SHEEP = 2,
};

/* Betting and competing use the same race screen. 投注和参赛共用赛马界面。 */
enum FestivalHorseRaceMode
{
    FESTIVAL_HORSE_RACE_MODE_BETTING = 0,
    FESTIVAL_HORSE_RACE_MODE_COMPETE = 1,
};

/* Both race modes return these values to the host script. 两种赛马模式都将以下结果返回给主持人脚本。 */
enum FestivalHorseRaceInterfaceResult
{
    FESTIVAL_HORSE_RACE_INTERFACE_CANCELLED = -1,
    FESTIVAL_HORSE_RACE_INTERFACE_CLOSED_WITHOUT_RESULT = 0,
    FESTIVAL_HORSE_RACE_INTERFACE_PLAYER_WON = 1,
    FESTIVAL_HORSE_RACE_INTERFACE_PLAYER_LOST = 2,
};

/* The invitation determines whether to include the player's horse. 邀请结果决定参赛名单是否包含玩家的马。 */
enum FestivalHorseRaceEntryMode
{
    FESTIVAL_HORSE_RACE_ENTRIES_NPC_ONLY = 0,
    FESTIVAL_HORSE_RACE_ENTRIES_INCLUDE_PLAYER_HORSE = 1,
};

/* Beach practice and the festival contest share the frisbee game. 海滩练习和飞盘大赛共用同一个小游戏。 */
enum FestivalFrisbeeMode
{
    FESTIVAL_FRISBEE_MODE_PRACTICE = 0,
    FESTIVAL_FRISBEE_MODE_CONTEST = 1,
};

/* Cooking Festival dish-rating results. The native evaluator first checks the
 * current year's dish category, then grades stamina gain minus fatigue gain
 * against that category's thresholds. Event dialogue confirms the five graded
 * tiers; 5 is returned for an invalid or off-theme dish.
 *
 * 料理祭菜品评价结果。原生评价器先检查当年料理类别，再以“体力恢复减疲劳变化”
 * 对照该类别阈值评分。事件对话确认五个评价等级；无效或不合主题的料理返回 5。 */
enum FestivalCookingDishRating
{
    FESTIVAL_COOKING_DISH_RATING_EXCELLENT = 0,
    FESTIVAL_COOKING_DISH_RATING_GREAT = 1,
    FESTIVAL_COOKING_DISH_RATING_GOOD = 2,
    FESTIVAL_COOKING_DISH_RATING_FAIR = 3,
    FESTIVAL_COOKING_DISH_RATING_POOR = 4,
    FESTIVAL_COOKING_DISH_RATING_INELIGIBLE = 5,
};

/* Candidate indices selected for the Moon-Viewing Festival. The engine uses
 * the same numeric range in both games, but each index names a bachelorette
 * in FoMT and a bachelor in MFoMT. These are returned indices, not the native
 * character IDs or the selector's internal scan order. See
 * SelectMoonViewingPartner for its marriage, eligibility, threshold, tie and
 * fallback rules.
 *
 * 赏月节同行候选人的索引。两款游戏使用相同的数字范围，但 FoMT 的每个索引
 * 对应女性候选人，MFoMT 则对应男性候选人。这些值是函数返回索引，不是原生
 * 人物 ID，也不是选择器内部扫描顺序。结婚、资格、门槛、同分及回退规则参见
 * SelectMoonViewingPartner。 */
enum FestivalMoonViewingPartner
{
    FESTIVAL_MOON_VIEWING_PARTNER_KAREN = 0,
    FESTIVAL_MOON_VIEWING_PARTNER_ANN = 1,
    FESTIVAL_MOON_VIEWING_PARTNER_POPURI = 2,
    FESTIVAL_MOON_VIEWING_PARTNER_MARY = 3,
    FESTIVAL_MOON_VIEWING_PARTNER_ELLI = 4,
};

/* Fireworks Festival partner-selection values. Zero means no invitation was
 * accepted; values 1-5 identify the accepted standard spouse candidate. The
 * numeric order differs from FestivalMoonViewingPartner and is gender-specific.
 *
 * 烟火大会同行对象选择值。0 表示尚未接受任何邀请，1-5 表示已接受邀请的常规
 * 结婚候选人。其编号顺序不同于 FestivalMoonViewingPartner，并且男女版分别定义。 */
enum FestivalFireworksPartner
{
    FESTIVAL_FIREWORKS_PARTNER_NONE = 0,
    FESTIVAL_FIREWORKS_PARTNER_KAREN = 1,
    FESTIVAL_FIREWORKS_PARTNER_POPURI = 2,
    FESTIVAL_FIREWORKS_PARTNER_MARY = 3,
    FESTIVAL_FIREWORKS_PARTNER_ELLI = 4,
    FESTIVAL_FIREWORKS_PARTNER_ANN = 5,
};

/* The visit ends even if the player declines to enter. 玩家拒绝报名时，来访事件也会结束。 */
enum FestivalInvitationState
{
    FESTIVAL_INVITATION_NOT_TRIGGERED = 0,
    FESTIVAL_INVITATION_IN_PROGRESS = 1,
    FESTIVAL_INVITATION_COMPLETED = 2,
};

/* Registration sets this flag after an animal is selected. 报名时选定参赛动物后置位。 */
enum FestivalEntrySelection
{
    FESTIVAL_PLAYER_ENTRY_NOT_SELECTED = 0,
    FESTIVAL_PLAYER_ENTRY_SELECTED = 1,
};

/* Both seasons record only whether the player won. 春秋赛马只记录玩家是否获胜。 */
enum FestivalHorseRaceResult
{
    FESTIVAL_HORSE_RACE_RESULT_NOT_WON = 0,
    FESTIVAL_HORSE_RACE_RESULT_WON = 1,
};

/* Accepted Starry Night Festival invitation host. FoMT uses values 1-5;
 * MFoMT retains those household values and adds the five bachelors at 6-10.
 * Value 0 means no accepted invitation or that the event has been cleared.
 *
 * 已接受的星夜祭邀请对象。FoMT 使用 1-5；MFoMT 保留这些家庭编号，并在
 * 6-10 添加五位男性候选。0 表示尚未接受邀请或事件已经清除。 */
enum FestivalStarryNightHost
{
    STARRY_NIGHT_HOST_NONE = 0,
    STARRY_NIGHT_HOST_POPURI_HOUSEHOLD = 1,
    STARRY_NIGHT_HOST_ANN_HOUSEHOLD = 2,
    STARRY_NIGHT_HOST_ELLI_HOUSEHOLD = 3,
    STARRY_NIGHT_HOST_KAREN_HOUSEHOLD = 4,
    STARRY_NIGHT_HOST_MARY_HOUSEHOLD = 5,
    STARRY_NIGHT_HOST_RICK = 6,
    STARRY_NIGHT_HOST_KAI = 7,
    STARRY_NIGHT_HOST_CLIFF = 8,
    STARRY_NIGHT_HOST_GRAY = 9,
    STARRY_NIGHT_HOST_DOCTOR = 10,
};

/* Cooking Festival theme category, not the player's contest outcome.
 * Both families use VAR_COOKING_FESTIVAL_DISH_CATEGORY, with their own IDs.
 * Native getters read bits 1..3 at save offsets 0x219B (FoMT) / 0x21BC
 * (MFoMT). The five supported themes are shared; raw values 5..7 are not
 * additional themes and are rejected by the dish-rating handler.
 *
 * 料理祭主题类别，并不是玩家的比赛胜负。男女版均使用
 * VAR_COOKING_FESTIVAL_DISH_CATEGORY，但保留各自 ID。原生读取器提取存档偏移 0x219B
 * （FoMT）／0x21BC（MFoMT）的第 1..3 位。支持的五类主题共用同一枚举；
 * 原始值 5..7 不是额外主题，料理评分处理器会判为不合格。 */
enum FestivalCookingDishCategory
{
    FESTIVAL_COOKING_DISH_CATEGORY_JUICE = 0,
    FESTIVAL_COOKING_DISH_CATEGORY_DESSERT = 1,
    FESTIVAL_COOKING_DISH_CATEGORY_BREAD = 2,
    FESTIVAL_COOKING_DISH_CATEGORY_NOODLES = 3,
    FESTIVAL_COOKING_DISH_CATEGORY_RICE = 4,
};

/* Binary contest result shared by animal and minigame festivals. Native
 * contest functions return the same 0/1 convention used by script-written
 * cow and sheep results: 1 selects winner dialogue and reward paths.
 *
 * 动物比赛及小游戏节日共用的二态赛果。原生比赛函数与脚本写入的牛羊比赛
 * 使用相同的 0/1 约定：1 选择获胜对话及奖励路径。 */
enum FestivalContestResult
{
    FESTIVAL_CONTEST_RESULT_NOT_WON = 0,
    FESTIVAL_CONTEST_RESULT_WON = 1,
};

/* The cooking sequence switches to the after-meal scene once the player eats.
 * 玩家吃完炖菜后，收获祭切换到餐后对话。 */
enum FestivalHarvestSessionPhase
{
    HARVEST_FESTIVAL_SESSION_BEFORE_MEAL = 0,
    HARVEST_FESTIVAL_SESSION_AFTER_MEAL = 1,
};

/* Runtime phase fields used while a festival is being dispatched. Value 0
 * is the inactive/reset state, 1 is the initial active phase, and 2 is the
 * later phase reached after the festival's principal interaction advances.
 * The exact activity represented by phase 2 varies by festival, so the shared
 * names deliberately describe phase order rather than claiming "completed".
 *
 * 节日调度期间使用的运行阶段字段。0 为未激活或已重置，1 为初始活动阶段，
 * 2 为主要交互推进后的后续阶段。不同节日的第 2 阶段具体活动不同，因此共用
 * 名称只描述阶段顺序，不将其误称为“已完成”。 */
enum FestivalActivityPhase
{
    FESTIVAL_PHASE_INACTIVE = 0,
    FESTIVAL_PHASE_INITIAL = 1,
    FESTIVAL_PHASE_ADVANCED = 2,
};

#endif // GUARD_CONSTANTS_FESTIVALS_H
