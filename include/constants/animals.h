#ifndef GUARD_CONSTANTS_ANIMALS_H
#define GUARD_CONSTANTS_ANIMALS_H

/* Incubator capacity depends on the coop upgrade, regardless of occupancy.
 * 孵化箱容量由鸡舍扩建状态决定，与占用数量无关。 */
enum ChickenCoopIncubatorCapacity
{
    COOP_INCUBATOR_CAPACITY_BASIC = 1,
    COOP_INCUBATOR_CAPACITY_EXPANDED = 2,
};

/* Pregnancy stall capacity depends on the barn upgrade, regardless of occupancy.
 * 妊娠栏容量由畜棚扩建状态决定，与占用数量无关。 */
enum BarnPregnancyStallCapacity
{
    BARN_PREGNANCY_STALL_CAPACITY_BASIC = 1,
    BARN_PREGNANCY_STALL_CAPACITY_EXPANDED = 2,
};

/* Feed troughs use zero-based indices even though their labels start at one.
 * 饲料槽名称从 1 开始编号，实际索引从 0 开始。 */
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

/* The north incubator becomes available after the coop upgrade.
 * 扩建鸡舍后开放北侧孵化箱。 */
enum ChickenCoopIncubatorIndex
{
    CHICKEN_COOP_INCUBATOR_SOUTH = 0,
    CHICKEN_COOP_INCUBATOR_NORTH = 1,
};

/* GetPlayerHeldChickenSlot and chicken selection use -1 for no chicken.
 * 手持鸡槽位查询和选鸡界面都用 -1 表示没有选中鸡。 */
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

/* Each section has four north troughs followed by four south troughs.
 * Pregnancy troughs follow both sections and use separate occupancy bits.
 * 每区先排北侧四槽，再排南侧四槽。两区之后的妊娠栏饲料槽单独记录占用位。 */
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

/* Barn::GetPregnancyStallPosition places the north stall first.
 * The south stall becomes available after expansion.
 * Barn::GetPregnancyStallPosition 按从北到南排列，扩建后开放南侧妊娠栏。 */
enum BarnPregnancyStallIndex
{
    BARN_PREGNANCY_STALL_NORTH = 0,
    BARN_PREGNANCY_STALL_SOUTH = 1,
};

/* GetScriptAnimal uses the kind to select the roster or pet.
 * GetScriptAnimal 根据动物种类选择对应的栏位表或宠物。 */
enum AnimalKind
{
    ANIMAL_KIND_HORSE = 0,
    ANIMAL_KIND_COW = 1,
    ANIMAL_KIND_SHEEP = 2,
    ANIMAL_KIND_CHICKEN = 3,
    ANIMAL_KIND_DOG = 4,
};

/* Cows and sheep share the barn roster. Chickens use the first eight indices
 * in a separate roster. Selection and contest registration use -1 for no animal.
 * 牛羊共用畜棚栏位表，鸡舍独立使用前八个索引。未选中或未登记参赛动物时返回 -1。 */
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

/* GetScriptAnimal ignores the index for the dog and horse.
 * Scripts use both encodings.
 * GetScriptAnimal 查询狗和马时忽略索引，脚本中两种参数值均有使用。 */
enum AnimalIgnoredPetIndexArgument
{
    ANIMAL_PET_INDEX_ARGUMENT_IGNORED_ZERO = 0,
    ANIMAL_PET_INDEX_ARGUMENT_IGNORED_ONE = 1,
};

/* The daily update checks death from illness before natural death.
 * 每日更新先判定生病期间的死亡，再判定自然死亡。 */
enum LivestockLifeState
{
    LIVESTOCK_LIFE_STATE_ALIVE = 0,
    LIVESTOCK_LIFE_STATE_DIED_NATURALLY = 1,
    LIVESTOCK_LIFE_STATE_DIED_FROM_NEGLECT = 2,
};

/* Dogs and horses return the same stages at different ages.
 * 狗和马共用成长阶段编号，成年日龄不同。 */
enum AnimalPetGrowthStage
{
    ANIMAL_PET_GROWTH_STAGE_YOUNG = 0,
    ANIMAL_PET_GROWTH_STAGE_ADULT = 1,
};

/* Chicken growth depends on age alone.
 * 鸡的成长阶段仅取决于日龄。 */
enum AnimalChickenGrowthStage
{
    ANIMAL_CHICKEN_GROWTH_STAGE_CHICK = 0,
    ANIMAL_CHICKEN_GROWTH_STAGE_ADULT = 1,
};

/* A cow advances when either its feeding or age threshold is reached.
 * 牛的喂养天数或日龄达到任一门槛就进入下一阶段。 */
enum AnimalCowGrowthStage
{
    ANIMAL_COW_GROWTH_STAGE_CALF = 0,
    ANIMAL_COW_GROWTH_STAGE_YOUNG = 1,
    ANIMAL_COW_GROWTH_STAGE_ADULT = 2,
};

/* A sheep matures when either its feeding or age threshold is reached.
 * 羊的喂养天数或日龄达到任一门槛就会成年。 */
enum AnimalSheepGrowthStage
{
    ANIMAL_SHEEP_GROWTH_STAGE_LAMB = 0,
    ANIMAL_SHEEP_GROWTH_STAGE_ADULT = 1,
};

/* CreateFarmHorse multiplies the preset by the adult age in days.
 * CreateFarmHorse 将预设值乘以马的成年日龄，得到初始日龄。 */
enum AnimalHorseAgeStage
{
    ANIMAL_HORSE_AGE_STAGE_FOAL = 0,
    ANIMAL_HORSE_AGE_STAGE_ADULT = 1,
};

#endif // GUARD_CONSTANTS_ANIMALS_H
