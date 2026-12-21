#ifndef GUARD_MFOMT_CONSTANTS_FESTIVALS_H
#define GUARD_MFOMT_CONSTANTS_FESTIVALS_H

/* Livestock-family selectors used specifically by the festival-entry screen.
 * This domain differs from AnimalKind: chicken is zero here, followed by
 * cow and sheep. All four ROM script sets use the same order.
 *
 * 祭典参赛选择界面专用的家畜类别。该编号域不同于 AnimalKind：鸡为 0，
 * 随后是牛和羊；四套 ROM 脚本使用相同顺序。 */
enum FestivalAnimalKind
{
    FESTIVAL_ANIMAL_CHICKEN = 0,
    FESTIVAL_ANIMAL_COW = 1,
    FESTIVAL_ANIMAL_SHEEP = 2,
};

/* Horse-race interface modes confirmed by the race-start and betting branches
 * in all four ROM script sets.
 *
 * 四套 ROM 的正式开赛与下注分支共同确认的赛马界面模式。 */
enum FestivalHorseRaceMode
{
    FESTIVAL_HORSE_RACE_MODE_BETTING = 0,
    FESTIVAL_HORSE_RACE_MODE_COMPETE = 1,
};

/* Results returned by the horse-race interface in both betting and player-
 * competition modes. All four event scripts dispatch the same four values:
 * -1 cancels the interface, 0 closes without a race result, 1 reports a player
 * victory, and 2 reports a player loss.
 *
 * 赛马界面在投注及玩家参赛模式下返回的结果。四个版本的事件脚本都分派相同的
 * 四个值：-1 表示取消界面，0 表示未产生比赛结果便关闭，1 表示玩家获胜，2 表示
 * 玩家落败。 */
enum FestivalHorseRaceInterfaceResult
{
    FESTIVAL_HORSE_RACE_INTERFACE_CANCELLED = -1,
    FESTIVAL_HORSE_RACE_INTERFACE_CLOSED_WITHOUT_RESULT = 0,
    FESTIVAL_HORSE_RACE_INTERFACE_PLAYER_WON = 1,
    FESTIVAL_HORSE_RACE_INTERFACE_PLAYER_LOST = 2,
};

/* Horse-race entry generation modes confirmed by the invitation choice and
 * daily race-state reset scripts in all four targets.
 *
 * 四个目标的参赛邀请选项及每日赛马状态重置脚本共同确认的参赛阵容生成模式。 */
enum FestivalHorseRaceEntryMode
{
    FESTIVAL_HORSE_RACE_ENTRIES_NPC_ONLY = 0,
    FESTIVAL_HORSE_RACE_ENTRIES_INCLUDE_PLAYER_HORSE = 1,
};

/* Dog-frisbee interface modes confirmed by the beach practice and festival
 * contest scripts in all four targets.
 *
 * 四个目标的海滩自由练习与祭典比赛脚本共同确认的爱犬飞盘界面模式。 */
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
    FESTIVAL_MOON_VIEWING_PARTNER_RICK = 0,
    FESTIVAL_MOON_VIEWING_PARTNER_CLIFF = 1,
    FESTIVAL_MOON_VIEWING_PARTNER_KAI = 2,
    FESTIVAL_MOON_VIEWING_PARTNER_GRAY = 3,
    FESTIVAL_MOON_VIEWING_PARTNER_DOCTOR = 4,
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
    FESTIVAL_FIREWORKS_PARTNER_RICK = 1,
    FESTIVAL_FIREWORKS_PARTNER_KAI = 2,
    FESTIVAL_FIREWORKS_PARTNER_CLIFF = 3,
    FESTIVAL_FIREWORKS_PARTNER_GRAY = 4,
    FESTIVAL_FIREWORKS_PARTNER_DOCTOR = 5,
};

/* Festival invitation variables use the same 0/1/2 lifecycle in all four
 * targets: the dispatcher writes 1 before calling the home invitation scene,
 * and that scene writes 2 after the visitor leaves regardless of whether the
 * player enters an animal. Animal-entry variables are separate booleans; 1
 * means the player's selected animal was registered for that contest.
 *
 * 四个目标版本的节日邀请变量都使用同一套 0/1/2 生命周期：派发器在调用上门
 * 邀请场景前写入 1，来访者离开后场景写入 2，与玩家是否报名动物无关。动物报名
 * 变量是独立布尔值；1 表示玩家选定的动物已经登记参加该项比赛。 */
enum FestivalInvitationState
{
    FESTIVAL_INVITATION_NOT_TRIGGERED = 0,
    FESTIVAL_INVITATION_IN_PROGRESS = 1,
    FESTIVAL_INVITATION_COMPLETED = 2,
};

/* Binary festival-entry selection state shared by all four targets. Festival
 * registration scripts clear it before selection and set it only after the
 * chosen animal has been registered successfully.
 *
 * 四个目标共用的二态节日报名选择状态。节日报名脚本会在选择前清零，并且只在
 * 所选动物成功登记后将其设为已选择。 */
enum FestivalEntrySelection
{
    FESTIVAL_PLAYER_ENTRY_NOT_SELECTED = 0,
    FESTIVAL_PLAYER_ENTRY_SELECTED = 1,
};

/* Horse-race result state shared by the spring and fall race fields. The
 * festival host writes 1 only for the winning result branch and clears the
 * field to 0 for every non-winning/reset branch in all four script sets.
 *
 * 春、秋赛马结果字段共用的状态。四套脚本中，节日主持人仅在获胜分支写入 1，
 * 所有未获胜及重置分支均写入 0。 */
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

/* Harvest Festival session phase shared by all four targets. The event starts
 * at zero and advances to one when judging begins.
 *
 * 四个目标共用的收获节会话阶段。事件以 0 开始，并在评审开始时推进到 1。 */
enum FestivalHarvestSessionPhase
{
    HARVEST_FESTIVAL_SESSION_BEFORE_JUDGING = 0,
    HARVEST_FESTIVAL_SESSION_JUDGING_STARTED = 1,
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

#endif // GUARD_MFOMT_CONSTANTS_FESTIVALS_H
