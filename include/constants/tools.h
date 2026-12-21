#ifndef GUARD_MFOMT_CONSTANTS_TOOLS_H
#define GUARD_MFOMT_CONSTANTS_TOOLS_H

/* Tool categories used by MFoMT's tool-experience query. The public order is
 * sickle, hoe, axe, hammer, watering can, and fishing rod; the engine maps the
 * first two to its older internal hoe/sickle storage order.
 *
 * MFoMT 农具经验查询使用的农具类别。对外顺序依次为镰刀、锄头、斧头、
 * 锤子、洒水壶和钓竿；引擎会把前两项映射到较早的“锄头/镰刀”内部存储顺序。 */
enum ItemToolKind
{
    ITEM_TOOL_KIND_SICKLE = 0,
    ITEM_TOOL_KIND_HOE = 1,
    ITEM_TOOL_KIND_AXE = 2,
    ITEM_TOOL_KIND_HAMMER = 3,
    ITEM_TOOL_KIND_WATERING_CAN = 4,
    ITEM_TOOL_KIND_FISHING_ROD = 5,
};

/* Raw tool-experience requirements used by the blacksmith upgrade check in all
 * four targets. The selected upgrade material is an Article ID, while these
 * values are thresholds compared against the selected tool's unsigned 16-bit
 * experience. Mystrile and Mythic Stone both require the storage maximum.
 *
 * 四个版本铁匠升级判断使用的原始农具经验要求。升级材料使用 Article ID，
 * 下列数值则与所选农具的无符号16位经验比较。秘银与贤者之石均要求达到
 * 该字段的存储上限。 */
enum ItemToolExperienceRequirement
{
    ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_COPPER = 6000,
    ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_SILVER = 18000,
    ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_GOLD = 36000,
    ITEM_TOOL_EXPERIENCE_REQUIRED_FOR_MYSTRILE_OR_MYTHIC = 65535,
};

/* Tool IDs are kept in physical numeric order and currently treated as one
 * shared table across all four targets. ITEM_TOOL_NOT_PRESENT is the script-facing
 * -1 result returned by GetPlayerHeldToolId for an empty held-tool stack; it
 * is distinct from the physical ITEM_TOOL_NONE table member. The source tables, FoMT-US and FoMT-JP
 * cheat reference tables, and MFoMT-JP curse-removal flow provide independent
 * evidence for this layout; any later proven target difference should narrow
 * only the affected member.
 *
 * 工具 ID 按物理编号顺序排列，当前视为四个目标版本共用同一张表。
 * ITEM_TOOL_NOT_PRESENT 是 GetPlayerHeldToolId 在手持工具堆为空时返回给脚本的 -1，
 * 与物理表成员 ITEM_TOOL_NONE 不同。源码表、
 * FoMT-US/FoMT-JP 金手指资料以及 MFoMT-JP 解除诅咒流程分别为该布局提供了
 * 证据；后续若证实某目标存在差异，只对相应成员缩小定义范围。 */
enum ItemToolId
{
    ITEM_TOOL_NOT_PRESENT = -1,
    ITEM_TOOL_SICKLE_IRON = 0x00,
    ITEM_TOOL_SICKLE_COPPER = 0x01,
    ITEM_TOOL_SICKLE_SILVER = 0x02,
    ITEM_TOOL_SICKLE_GOLD = 0x03,
    ITEM_TOOL_SICKLE_MYSTRILE = 0x04,
    ITEM_TOOL_SICKLE_CURSED = 0x05,
    ITEM_TOOL_SICKLE_BLESSED = 0x06,
    ITEM_TOOL_SICKLE_MYTHIC = 0x07,
    ITEM_TOOL_HOE_IRON = 0x08,
    ITEM_TOOL_HOE_COPPER = 0x09,
    ITEM_TOOL_HOE_SILVER = 0x0A,
    ITEM_TOOL_HOE_GOLD = 0x0B,
    ITEM_TOOL_HOE_MYSTRILE = 0x0C,
    ITEM_TOOL_HOE_CURSED = 0x0D,
    ITEM_TOOL_HOE_BLESSED = 0x0E,
    ITEM_TOOL_HOE_MYTHIC = 0x0F,
    ITEM_TOOL_AXE_IRON = 0x10,
    ITEM_TOOL_AXE_COPPER = 0x11,
    ITEM_TOOL_AXE_SILVER = 0x12,
    ITEM_TOOL_AXE_GOLD = 0x13,
    ITEM_TOOL_AXE_MYSTRILE = 0x14,
    ITEM_TOOL_AXE_CURSED = 0x15,
    ITEM_TOOL_AXE_BLESSED = 0x16,
    ITEM_TOOL_AXE_MYTHIC = 0x17,
    ITEM_TOOL_HAMMER_IRON = 0x18,
    ITEM_TOOL_HAMMER_COPPER = 0x19,
    ITEM_TOOL_HAMMER_SILVER = 0x1A,
    ITEM_TOOL_HAMMER_GOLD = 0x1B,
    ITEM_TOOL_HAMMER_MYSTRILE = 0x1C,
    ITEM_TOOL_HAMMER_CURSED = 0x1D,
    ITEM_TOOL_HAMMER_BLESSED = 0x1E,
    ITEM_TOOL_HAMMER_MYTHIC = 0x1F,
    ITEM_TOOL_WATERING_CAN_IRON = 0x20,
    ITEM_TOOL_WATERING_CAN_COPPER = 0x21,
    ITEM_TOOL_WATERING_CAN_SILVER = 0x22,
    ITEM_TOOL_WATERING_CAN_GOLD = 0x23,
    ITEM_TOOL_WATERING_CAN_MYSTRILE = 0x24,
    ITEM_TOOL_WATERING_CAN_CURSED = 0x25,
    ITEM_TOOL_WATERING_CAN_BLESSED = 0x26,
    ITEM_TOOL_WATERING_CAN_MYTHIC = 0x27,
    ITEM_TOOL_FISHING_ROD_IRON = 0x28,
    ITEM_TOOL_FISHING_ROD_COPPER = 0x29,
    ITEM_TOOL_FISHING_ROD_SILVER = 0x2A,
    ITEM_TOOL_FISHING_ROD_GOLD = 0x2B,
    ITEM_TOOL_FISHING_ROD_MYSTRILE = 0x2C,
    ITEM_TOOL_FISHING_ROD_CURSED = 0x2D,
    ITEM_TOOL_FISHING_ROD_BLESSED = 0x2E,
    ITEM_TOOL_FISHING_ROD_MYTHIC = 0x2F,
    ITEM_TOOL_MIRACLE_POTION_COW = 0x30,
    ITEM_TOOL_MIRACLE_POTION_SHEEP = 0x31,
    ITEM_TOOL_SEEDS_TURNIP = 0x32,
    ITEM_TOOL_SEEDS_POTATO = 0x33,
    ITEM_TOOL_SEEDS_CUCUMBER = 0x34,
    ITEM_TOOL_SEEDS_STRAWBERRY = 0x35,
    ITEM_TOOL_SEEDS_CABBAGE = 0x36,
    ITEM_TOOL_SEEDS_TOMATO = 0x37,
    ITEM_TOOL_SEEDS_CORN = 0x38,
    ITEM_TOOL_SEEDS_ONION = 0x39,
    ITEM_TOOL_SEEDS_PUMPKIN = 0x3A,
    ITEM_TOOL_SEEDS_PINEAPPLE = 0x3B,
    ITEM_TOOL_SEEDS_EGGPLANT = 0x3C,
    ITEM_TOOL_SEEDS_CARROT = 0x3D,
    ITEM_TOOL_SEEDS_SWEET_POTATO = 0x3E,
    ITEM_TOOL_SEEDS_SPINACH = 0x3F,
    ITEM_TOOL_SEEDS_GREEN_PEPPER = 0x40,
    ITEM_TOOL_SEEDS_GRASS = 0x41,
    ITEM_TOOL_SEEDS_MOON_DROP = 0x42,
    ITEM_TOOL_SEEDS_PINK_CAT = 0x43,
    ITEM_TOOL_SEEDS_MAGIC = 0x44,
    ITEM_TOOL_SEEDS_TOY_FLOWER = 0x45,
    ITEM_TOOL_BRUSH = 0x46,
    ITEM_TOOL_MILKER = 0x47,
    ITEM_TOOL_CLIPPER_OR_CLIPPERS = 0x48,
    ITEM_TOOL_BELL = 0x49,
    ITEM_TOOL_ANIMAL_MEDICINE = 0x4A,
    ITEM_TOOL_BLUE_FEATHER = 0x4B,
    ITEM_TOOL_PEDOMETER = 0x4C,
    ITEM_TOOL_TELEPORT_STONE = 0x4D,
    ITEM_TOOL_GEM_GODDESS = 0x4E,
    ITEM_TOOL_GEM_KAPPA = 0x4F,
    ITEM_TOOL_GEM_TRUTH = 0x50,
    ITEM_TOOL_NONE = 0x51,
};

#endif // GUARD_MFOMT_CONSTANTS_TOOLS_H
