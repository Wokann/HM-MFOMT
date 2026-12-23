#ifndef GUARD_CONSTANTS_INVENTORY_H
#define GUARD_CONSTANTS_INVENTORY_H

/* A search returns a zero-based slot or -1. NEG(-RUCKSACK_SLOT_NOT_FOUND)
 * preserves the two instructions used when a script negates 1.
 * 槽位从 0 开始，查找失败返回 -1。脚本先压入 1 再取负时使用 NEG(-RUCKSACK_SLOT_NOT_FOUND)。 */
enum RucksackSlotIndex
{
    RUCKSACK_SLOT_NOT_FOUND = -1,
    RUCKSACK_SLOT_1 = 0,
    RUCKSACK_SLOT_2 = 1,
    RUCKSACK_SLOT_3 = 2,
    RUCKSACK_SLOT_4 = 3,
    RUCKSACK_SLOT_5 = 4,
    RUCKSACK_SLOT_6 = 5,
    RUCKSACK_SLOT_7 = 6,
    RUCKSACK_SLOT_8 = 7,
};

/* A held tool stack contains 1 to 99 tools. An empty hand returns -1.
 * 手持农具数量为 1 至 99，空手时返回 -1。 */
enum ItemToolStackCount
{
    ITEM_TOOL_STACK_NOT_PRESENT = -1,
};

/* Adding items returns the quantity left over. Invalid IDs leave the full amount.
 * 添加物品时返回未放入背包的数量，编号无效时返回请求的全部数量。 */
enum ItemUnaddedCount
{
    ITEM_UNADDED_COUNT_NONE = 0,
};

/* NONE is returned by GetPlayerHeldItemKind only when the hand is empty.
 * 空手时 GetPlayerHeldItemKind 返回 NONE，手持物本身只存储其余六种类别。 */
enum HeldItemKind
{
    HELD_ITEM_KIND_NONE = -1,
    HELD_ITEM_KIND_FOOD = 0,
    HELD_ITEM_KIND_ARTICLE = 1,
    HELD_ITEM_KIND_DOG = 2,
    HELD_ITEM_KIND_CHICKEN = 3,
    HELD_ITEM_KIND_BASKET = 4,
    HELD_ITEM_KIND_ACTOR_GRAPHIC = 5,
};

#endif // GUARD_CONSTANTS_INVENTORY_H
