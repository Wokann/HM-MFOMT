#ifndef GUARD_MFOMT_CONSTANTS_ANIMALS_H
#define GUARD_MFOMT_CONSTANTS_ANIMALS_H

/* Complete usable chicken-incubator capacity domain, derived solely from the
 * coop's upgrade bit: one before expansion and two after expansion. This is a
 * capacity, not an occupied-incubator count.
 *
 * 仅由鸡舍扩建位决定的可用孵化箱数量：扩建前为 1，扩建后为 2。它表示容量，
 * 不是已占用孵化箱数量。下列两项是完整的原生返回域。
 */
enum ChickenCoopIncubatorCapacity
{
    CHICKEN_COOP_INCUBATOR_CAPACITY_BASIC_COOP = 1,
    CHICKEN_COOP_INCUBATOR_CAPACITY_EXPANDED_COOP = 2,
};

/* Complete usable barn pregnancy-stall capacity domain, derived solely from
 * the barn's upgrade bit: one before expansion and two after expansion. This
 * is a capacity, not an occupied-stall count.
 *
 * 仅由畜棚扩建位决定的可用怀孕栏数量：扩建前为 1，扩建后为 2。它表示容量，
 * 不是已占用怀孕栏数量。下列两项是完整的原生返回域。
 */
enum BarnPregnancyStallCapacity
{
    BARN_PREGNANCY_STALL_CAPACITY_BASIC_BARN = 1,
    BARN_PREGNANCY_STALL_CAPACITY_EXPANDED_BARN = 2,
};

/* Complete physical chicken-coop feed-trough index domain. All four vanilla
 * script sets independently map the eight coop feed-box interactions to slots
 * 01-08 in this order. The native capacity accessor exposes slots 01-04 before
 * the coop upgrade and 01-08 afterwards; the callable validates an index
 * against that current capacity. Values remain the engine's zero-based indices.
 *
 * 完整的鸡舍饲料槽物理索引域。四套原版脚本均独立证明，八个鸡舍饲料箱
 * 交互依次对应槽位 01-08。原生容量读取在扩建前开放槽位 01-04，扩建后开放
 * 槽位 01-08；callable 会按当前容量校验索引。数值仍是引擎的从 0 开始索引。 */
enum ChickenCoopFeedTroughIndex
{
    CHICKEN_COOP_FEED_TROUGH_SLOT_01 = 0,
    CHICKEN_COOP_FEED_TROUGH_SLOT_02 = 1,
    CHICKEN_COOP_FEED_TROUGH_SLOT_03 = 2,
    CHICKEN_COOP_FEED_TROUGH_SLOT_04 = 3,
    CHICKEN_COOP_FEED_TROUGH_SLOT_05 = 4,
    CHICKEN_COOP_FEED_TROUGH_SLOT_06 = 5,
    CHICKEN_COOP_FEED_TROUGH_SLOT_07 = 6,
    CHICKEN_COOP_FEED_TROUGH_SLOT_08 = 7,
};

/* Complete physical chicken-incubator index domain. All four vanilla script
 * sets map value 0 to the south incubator and value 1 to the north incubator.
 * The native capacity is one incubator before the coop upgrade and two after.
 *
 * 完整的鸡舍孵化箱物理索引域。四套原版脚本均把数值 0 映射到南侧孵化箱，
 * 把数值 1 映射到北侧孵化箱。原生容量在扩建前为一个，扩建后为两个。 */
enum ChickenCoopIncubatorIndex
{
    CHICKEN_COOP_INCUBATOR_SOUTH = 0,
    CHICKEN_COOP_INCUBATOR_NORTH = 1,
};

/* Complete chicken-record slot domain shared by GetPlayerHeldChickenSlot and
 * chicken-selection interfaces. The native held-item getter accepts only kind
 * 3 and IDs 0-7; every other held-object state returns -1. Selection interfaces
 * use the same -1 value for no selection or cancellation, so the sentinel is
 * deliberately named ANIMAL_CHICKEN_SLOT_NONE rather than describing only one caller.
 * The numbered symbols are one-based for human readability, while their values
 * remain the engine's zero-based indices.
 *
 * GetPlayerHeldChickenSlot 与选鸡界面共用的完整鸡记录槽位域。原生手持物读取
 * 函数仅接受类别 3 及 ID 0-7；其他所有手持物状态均返回 -1。选择界面也以同一
 * -1 表示未选择或取消，因此哨兵有意命名为 ANIMAL_CHICKEN_SLOT_NONE，而不只描述某个
 * 调用者。符号为便于阅读采用从 1 开始的编号，实际值仍保持引擎使用的从 0
 * 开始索引。 */
enum AnimalChickenSlotIndex
{
    ANIMAL_CHICKEN_SLOT_NONE = -1,
    ANIMAL_CHICKEN_SLOT_1 = 0,
    ANIMAL_CHICKEN_SLOT_2 = 1,
    ANIMAL_CHICKEN_SLOT_3 = 2,
    ANIMAL_CHICKEN_SLOT_4 = 3,
    ANIMAL_CHICKEN_SLOT_5 = 4,
    ANIMAL_CHICKEN_SLOT_6 = 5,
    ANIMAL_CHICKEN_SLOT_7 = 6,
    ANIMAL_CHICKEN_SLOT_8 = 7,
};

/* Complete physical barn feed-trough selector domain. All four script sets
 * independently establish the physical layout: 0-3 are north-row slots 1-4,
 * 4-7 are south-row slots 1-4, 8-11 are north-row slots 5-8, and 12-15 are
 * south-row slots 5-8. Values 16-17 select the north and south pregnancy-stall
 * troughs through the handler's separate capacity-checked path.
 * The four ROMs also agree on their tile-patch origins: index 16 is (3, 8)
 * and index 17 is (3, 20), confirming north/south rather than east/west.
 * These are map-tile coordinates, not entity pixel coordinates.
 *
 * 完整的牛羊舍饲料槽选择域。四套脚本分别确认了物理布局：0-3 是北排 1-4，
 * 4-7 是南排 1-4，8-11 是北排 5-8，12-15 是南排 5-8。16-17 经处理函数中
 * 另一条容量检查路径分别选择北侧与南侧怀孕栏饲料槽。
 * 四个 ROM 的图块补丁起点也一致：16 为 (3, 8)，17 为 (3, 20)，确认是
 * 南北排列而非东西排列。这些是地图图块坐标，不是实体像素坐标。 */
enum BarnFeedTroughIndex
{
    BARN_FEED_TROUGH_NORTH_ROW_SLOT_01 = 0,
    BARN_FEED_TROUGH_NORTH_ROW_SLOT_02 = 1,
    BARN_FEED_TROUGH_NORTH_ROW_SLOT_03 = 2,
    BARN_FEED_TROUGH_NORTH_ROW_SLOT_04 = 3,
    BARN_FEED_TROUGH_SOUTH_ROW_SLOT_01 = 4,
    BARN_FEED_TROUGH_SOUTH_ROW_SLOT_02 = 5,
    BARN_FEED_TROUGH_SOUTH_ROW_SLOT_03 = 6,
    BARN_FEED_TROUGH_SOUTH_ROW_SLOT_04 = 7,
    BARN_FEED_TROUGH_NORTH_ROW_SLOT_05 = 8,
    BARN_FEED_TROUGH_NORTH_ROW_SLOT_06 = 9,
    BARN_FEED_TROUGH_NORTH_ROW_SLOT_07 = 10,
    BARN_FEED_TROUGH_NORTH_ROW_SLOT_08 = 11,
    BARN_FEED_TROUGH_SOUTH_ROW_SLOT_05 = 12,
    BARN_FEED_TROUGH_SOUTH_ROW_SLOT_06 = 13,
    BARN_FEED_TROUGH_SOUTH_ROW_SLOT_07 = 14,
    BARN_FEED_TROUGH_SOUTH_ROW_SLOT_08 = 15,
    BARN_PREGNANCY_FEED_TROUGH_NORTH = 16,
    BARN_PREGNANCY_FEED_TROUGH_SOUTH = 17,
};

/* Complete physical barn pregnancy-stall index domain. FoMT-US Barn's
 * method_0800D0C0 returns (32, 112 + 96 * index), and DayUpdate uses that
 * position for the animal linked to the selected pregnancy stall. Thus
 * value 0 is north and value 1 is south, consistent with the paired feed-box
 * interactions and the confirmed in-game layout. The native barn layout
 * exposes only the north stall before the upgrade and both afterwards.
 *
 * 完整的牛羊舍妊娠栏物理索引域。FoMT-US Barn 的 method_0800D0C0 返回
 * (32, 112 + 96 * 索引)，DayUpdate 将关联动物放到对应坐标。因此数值 0 为
 * 北侧，数值 1 为南侧，与配套饲料箱交互及已确认的游戏布局一致。扩建前只开放
 * 北侧栏，扩建后两栏均开放。 */
enum BarnPregnancyStallIndex
{
    BARN_PREGNANCY_STALL_NORTH = 0,
    BARN_PREGNANCY_STALL_SOUTH = 1,
};

/* Stable animal-family selectors confirmed by all four ROM script sets and
 * the corresponding livestock source structures.
 *
 * 四套 ROM 脚本及相应畜牧源码结构共同确认的稳定动物类别选择器。 */
enum AnimalKind
{
    ANIMAL_KIND_HORSE = 0,
    ANIMAL_KIND_COW = 1,
    ANIMAL_KIND_SHEEP = 2,
    ANIMAL_KIND_CHICKEN = 3,
    ANIMAL_KIND_DOG = 4,
};

/* Complete family-local animal-record slot domain. The shared barn has a
 * physical maximum of sixteen cow/sheep records and the coop uses the first
 * eight values for chickens. Horse and dog do not use this roster domain:
 * their native resolvers ignore the index argument. -1 is the native
 * no-selection/no-registered-animal sentinel returned by selector interfaces.
 * The animal family remains a separate AnimalKind argument.
 *
 * 完整的动物类别内记录槽位域。共享牛羊舍最多有十六个牛／羊记录，鸡舍使用
 * 前八个值。马与狗不使用此名册域，其原生解析器会忽略索引参数。-1 是选择界面
 * 及参赛登记读取函数返回的原生“未选择／未登记”哨兵；动物类别仍由独立的
 * AnimalKind 参数指定。 */
enum AnimalSlotIndex
{
    ANIMAL_SLOT_NOT_SELECTED = -1,
    ANIMAL_SLOT_1 = 0,
    ANIMAL_SLOT_2 = 1,
    ANIMAL_SLOT_3 = 2,
    ANIMAL_SLOT_4 = 3,
    ANIMAL_SLOT_5 = 4,
    ANIMAL_SLOT_6 = 5,
    ANIMAL_SLOT_7 = 6,
    ANIMAL_SLOT_8 = 7,
    ANIMAL_SLOT_9 = 8,
    ANIMAL_SLOT_10 = 9,
    ANIMAL_SLOT_11 = 10,
    ANIMAL_SLOT_12 = 11,
    ANIMAL_SLOT_13 = 12,
    ANIMAL_SLOT_14 = 13,
    ANIMAL_SLOT_15 = 14,
    ANIMAL_SLOT_16 = 15,
};

/* Canonical spellings for the otherwise ignored index argument of horse and
 * dog handlers. The native resolver does not inspect this value; zero and one
 * are both retained because vanilla scripts physically use both encodings.
 * Other authored integers remain legal and are deliberately printed as raw
 * numbers rather than being mistaken for livestock roster slots.
 *
 * 马与狗 handler 中实际会被忽略的索引参数之规范写法。原生解析器不读取该值；
 * 原版脚本实际同时使用 0 和 1，因此保留两种物理编码。其他手写整数仍然合法，
 * 但会故意保持为裸数字，避免被误解成家畜名册槽位。 */
enum AnimalIgnoredPetIndexArgument
{
    ANIMAL_PET_INDEX_ARGUMENT_IGNORED_ZERO = 0,
    ANIMAL_PET_INDEX_ARGUMENT_IGNORED_ONE = 1,
};

/* Livestock life-state values stored by the engine for cows, sheep, and
 * chickens. The daily-update code and the animal-death event independently
 * confirm 0 as alive, 1 as natural death, and 2 as death from neglect.
 *
 * 引擎为牛、羊、鸡保存的家畜生命状态。每日更新代码与动物死亡事件分别确认：
 * 0 为存活，1 为自然死亡，2 为照料不当导致的死亡。 */
enum LivestockLifeState
{
    LIVESTOCK_LIFE_STATE_ALIVE = 0,
    LIVESTOCK_LIFE_STATE_DIED_NATURALLY = 1,
    LIVESTOCK_LIFE_STATE_DIED_FROM_NEGLECT = 2,
};

/* Growth-stage values returned by the dog and horse growth variables and by
 * GetAnimalGrowthStage for those two pet kinds. FoMT source changes the dog
 * at age 60 days and the horse at age 120 days. MFoMT-US and MFoMT-JP native
 * accessors independently compare the stored age against 59 and 119 and
 * return the same 0/1 stages.
 *
 * 狗、马成长变量以及 GetAnimalGrowthStage 对这两类宠物返回的阶段值。FoMT
 * 源码分别在狗满 60 天、马满 120 天时切换阶段；MFoMT-US/JP 的原生 accessor
 * 又分别以 59、119 为比较上限，并返回相同的 0/1 阶段。
 */
enum AnimalPetGrowthStage
{
    ANIMAL_PET_GROWTH_STAGE_YOUNG = 0,
    ANIMAL_PET_GROWTH_STAGE_ADULT = 1,
};

/* Chicken growth stages. FoMT changes from chick to adult at age seven days;
 * the four script sets use stage 0 when handling a chick and stage 1 when
 * requiring an adult Chicken Festival entrant.
 *
 * 鸡的成长阶段。FoMT 在鸡龄达到七天时由小鸡切换为成年鸡；四套脚本在处理
 * 小鸡时使用阶段 0，在要求斗鸡节成年参赛鸡时使用阶段 1。 */
enum AnimalChickenGrowthStage
{
    ANIMAL_CHICKEN_GROWTH_STAGE_CHICK = 0,
    ANIMAL_CHICKEN_GROWTH_STAGE_ADULT = 1,
};

/* Cow growth stages. The native FoMT thresholds produce calf, young-cow,
 * and adult stages 0-2; only stage 2 can be milked, made pregnant, or entered
 * in the Cow Festival. The corresponding MFoMT and regional handlers preserve
 * the same three values.
 *
 * 牛的成长阶段。FoMT 原生门槛依次产生 0-2 的小牛、幼年牛与成年牛阶段；只有
 * 阶段 2 可以挤奶、怀孕或参加评牛节。MFoMT 及不同地区版的对应处理函数保持
 * 相同的三个值。 */
enum AnimalCowGrowthStage
{
    ANIMAL_COW_GROWTH_STAGE_CALF = 0,
    ANIMAL_COW_GROWTH_STAGE_YOUNG = 1,
    ANIMAL_COW_GROWTH_STAGE_ADULT = 2,
};

/* Sheep growth stages. FoMT changes from lamb to adult after the native
 * age/fed-day threshold; only stage 1 can be sheared, made pregnant, or enter
 * the Sheep Festival. All four targets use the same two values.
 *
 * 羊的成长阶段。FoMT 在原生年龄／喂养天数门槛后由羔羊切换为成年羊；只有
 * 阶段 1 可以剪毛、怀孕或参加评羊节。四个目标版本使用相同的两个值。 */
enum AnimalSheepGrowthStage
{
    ANIMAL_SHEEP_GROWTH_STAGE_LAMB = 0,
    ANIMAL_SHEEP_GROWTH_STAGE_ADULT = 1,
};

/* Horse creation presets are shared by all four targets. The native callable
 * converts these stage values to age in days by multiplying by 120.
 *
 * 四个目标版本共用的建马年龄预设。原生 callable 会把阶段值乘以 120，换算
 * 为年龄天数。
 */
enum AnimalHorseAgeStage
{
    ANIMAL_HORSE_AGE_STAGE_FOAL = 0,
    ANIMAL_HORSE_AGE_STAGE_ADULT = 1,
};

#endif // GUARD_MFOMT_CONSTANTS_ANIMALS_H
