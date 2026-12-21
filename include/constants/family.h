#ifndef GUARD_MFOMT_CONSTANTS_FAMILY_H
#define GUARD_MFOMT_CONSTANTS_FAMILY_H

/* Marriage-state values are shared by the ten standard spouse candidates and
 * the five rival couples. Each target's wedding dispatcher changes 0 to 1
 * immediately before entering or deferring the wedding script; that script
 * writes 2 after the ceremony completes. FoMT and MFoMT assign different IDs
 * to the rival couples, but US/JP preserve each game's order. MFoMT-US/JP
 * Ghidra VarGet tables independently confirm the five physical slots.
 *
 * 十位常规结婚候选人与五组竞争情侣共用的婚姻状态值。各目标版本的婚礼调度
 * 脚本会在进入或暂缓婚礼脚本前把 0 改为 1，婚礼完成后再写入 2。FoMT 与
 * MFoMT 为竞争情侣分配了不同编号，但各自 US/JP 的顺序一致；MFoMT-US/JP 的
 * Ghidra VarGet 表又分别确认了五个物理槽位。 */
enum MarriageState
{
    MARRIAGE_STATE_SINGLE = 0,
    MARRIAGE_STATE_WEDDING_IN_PROGRESS = 1,
    MARRIAGE_STATE_MARRIED = 2,
};

/* Proven pregnancy-counter thresholds shared by the applicable original
 * scripts. The counter begins after the pregnancy-discovery event and its
 * native daily update stops only when the stored value is exactly 60. Day 60
 * is the engine-level childbirth scheduling threshold. Day 59 is used both by
 * spouse dialogue and the MFoMT clinic for an imminent birth; day 40 begins
 * their common late-pregnancy dialogue range. Days 1 and 20 are MFoMT clinic
 * examination cutoffs, while day 9 only starts the second spouse-dialogue
 * range. Their names deliberately preserve those narrower uses.
 *
 * 已证实的孕期计数门槛。计数在怀孕发现事件后开始推进，原生每日更新仅在存储值
 * 恰好等于 60 时停止。第 60 天是引擎层面的分娩事件调度门槛；第 59 天同时用于
 * 配偶对白和 MFoMT 诊所的“即将出生”提示；第 40 天开始两者共用的孕晚期对白
 * 范围。第 1、20 天只用于 MFoMT 诊所检查分段，第 9 天只开始第二段配偶对白，
 * 因此名称有意保留这些较窄的用途，不把它们包装成通用生命周期状态。
 */
enum PregnancyDays
{
    PREGNANCY_DAYS_CLINIC_CONFIRMED_START = 1,
    PREGNANCY_DAYS_SPOUSE_DIALOGUE_SECOND_STAGE_START = 9,
    PREGNANCY_DAYS_CLINIC_VISIBLE_CHANGE_START = 20,
    PREGNANCY_DAYS_LATE_STAGE_START = 40,
    PREGNANCY_DAYS_BIRTH_IMMINENT_START = 59,
    PREGNANCY_DAYS_CHILDBIRTH_EVENT_START = 60,
};

/* Proven child-age day thresholds shared by all four targets. The child age is
 * initialized to zero at construction, incremented once by the native daily
 * update, and saturates at 255. At day 60 family/festival scenes begin placing
 * the child outside the infant-only presentation and the child-injury event
 * becomes eligible. At day 120 the daily event scheduler may start the
 * first-steps event. Intermediate dialogue-only cutoffs are intentionally not
 * listed here because they do not define a shared engine milestone.
 *
 * 四个目标版本共用且已经证实的孩子年龄天数门槛。孩子年龄在构造时初始化为
 * 零，由原生每日更新递增一次，并在 255 饱和。达到第 60 天后，家庭／节日场景
 * 开始把孩子放入非襁褓演出，孩子受伤事件也获得触发资格；达到第 120 天后，
 * 每日事件调度器可以启动学步事件。这里只收录共享的引擎里程碑，不把仅用于
 * 切换对白的中间数值包装成通用成长阶段。
 */
enum ChildAgeDays
{
    CHILD_AGE_DAYS_FAMILY_SCENE_AND_INJURY_EVENT_START = 60,
    CHILD_AGE_DAYS_FIRST_STEPS_EVENT_START = 120,
    CHILD_AGE_DAYS_SATURATED_MAXIMUM = 255,
};

/* Child walking-state values returned by VAR_CHILD_CAN_WALK. The child object
 * stores this as bit 0 of its milestone byte; all four ROMs use 0 before the
 * first-steps event and set it to 1 when that event completes.
 * VarSet is set-only here: zero does not clear the bit. A nonzero write sets
 * it only when a child exists and the bit is not already set.
 *
 * VAR_CHILD_CAN_WALK 返回的孩子学步状态。孩子对象把它保存在里程碑字节的
 * 第 0 位；四个 ROM 均在学步事件前使用 0，并在事件完成时写入 1。
 * 此变量的 VarSet 只能置位：写入 0 不会清除。非零写入仅在孩子存在且
 * 尚未置位时设置该位。
 */
enum ChildWalkingState
{
    CHILD_WALKING_NOT_YET = 0,
    CHILD_WALKING_CAN_WALK = 1,
};

#endif // GUARD_MFOMT_CONSTANTS_FAMILY_H
