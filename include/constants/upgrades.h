#ifndef GUARD_MFOMT_CONSTANTS_UPGRADES_H
#define GUARD_MFOMT_CONSTANTS_UPGRADES_H

/* Persistent farmhouse construction levels shared by all four targets.
 * Scripts and native accessors use 0 for the original house, 1 after the
 * first extension, and 2 after the second extension.
 *
 * 四个目标版本共用的永久住宅扩建等级。脚本及原生访问器以 0 表示初始住宅，
 * 1 表示第一次扩建完成，2 表示第二次扩建完成。 */
enum FarmhouseUpgradeLevel
{
    FARMHOUSE_UPGRADE_ORIGINAL = 0,
    FARMHOUSE_UPGRADE_FIRST_EXTENSION = 1,
    FARMHOUSE_UPGRADE_SECOND_EXTENSION = 2,
};

/* Rucksack capacity tiers shared by all four targets.
 *
 * 四个目标版本共用的背包容量等级。 */
enum RucksackUpgradeLevel
{
    RUCKSACK_UPGRADE_SMALL = 0,
    RUCKSACK_UPGRADE_MEDIUM = 1,
    RUCKSACK_UPGRADE_LARGE = 2,
};

/* Coop and barn construction levels. These are upgrade levels, not boolean
 * flags, even though each building currently has only two physical states.
 *
 * 鸡舍及牛羊棚的建筑等级。即使每种建筑当前只有两种物理状态，它们仍是升级
 * 等级而不是布尔标志。 */
enum FarmBuildingUpgradeLevel
{
    FARM_BUILDING_STANDARD = 0,
    FARM_BUILDING_UPGRADED = 1,
};

#endif // GUARD_MFOMT_CONSTANTS_UPGRADES_H
