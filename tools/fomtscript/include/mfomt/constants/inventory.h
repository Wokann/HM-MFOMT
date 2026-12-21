#ifndef GUARD_MFOMT_CONSTANTS_INVENTORY_H
#define GUARD_MFOMT_CONSTANTS_INVENTORY_H

/* Complete rucksack slot/result domain shared by all four targets. Successful
 * results are zero-based indices in the currently unlocked range; the native
 * upgrade routine proves an eight-slot physical maximum. -1 means that no
 * matching item or free slot exists. FoMT source returns unsigned -1 from all
 * four lookup helpers, and the MFoMT-US/JP native loops independently use the
 * same sentinel. Use NEG(-RUCKSACK_SLOT_NOT_FOUND) when the script pushes
 * 1 and then negates it. A literal -1 uses a single push instruction.
 *
 * 四个目标版本共用的完整背包槽／查找结果域。成功时返回当前已解锁背包范围内
 * 从零开始的槽位编号；原生升级函数确认物理上限为八槽。-1 表示没有匹配物品
 * 或空闲槽。FoMT 源码的四个查找函数均返回无符号 -1，MFoMT-US/JP 的原生循环
 * 也分别确认使用相同哨兵值。原脚本先压入 1 再取负时，写作
 * NEG(-RUCKSACK_SLOT_NOT_FOUND)。直接写 -1 只生成一条压栈指令。 */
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

/* Result domain for the held tool-stack count. Positive values are ordinary
 * quantities (1-99) and intentionally remain numeric; -1 is the distinct
 * state in which no valid held tool stack exists. Use
 * NEG(-ITEM_TOOL_STACK_NOT_PRESENT) to preserve a push of 1 followed by Neg.
 *
 * 手持农具堆数量的返回域。正数 1-99 是普通数量，故意保留数字形式；-1 是
 * 当前不存在有效手持农具堆的独立状态。使用 NEG(-ITEM_TOOL_STACK_NOT_PRESENT)
 * 保留“压入 1 后取负”的指令结构。 */
enum ItemToolStackCount
{
    ITEM_TOOL_STACK_NOT_PRESENT = -1,
};

/* Result domain for AddArticleToRucksack, AddFoodToRucksack, and
 * AddToolToRucksack. The native result is the unsigned remainder of the
 * original request. Positive values are the ordinary number of copies that did
 * not fit; zero is the semantic state in which the complete request was added.
 * Invalid item IDs return the request unchanged. A negative requested_count is
 * reinterpreted as unsigned, so its returned remainder must not be treated as
 * an ordinary small positive count.
 *
 * AddArticleToRucksack、AddFoodToRucksack 与 AddToolToRucksack 的返回域。
 * 原生返回值是原请求的无符号余量。正数是未能装入的普通剩余数量；0 表示
 * 请求数量已全部加入。无效物品 ID 会原样返回请求数量；负的 requested_count
 * 会被重新解释为无符号数，其返回余量不能当作普通的小正数。 */
enum ItemUnaddedCount
{
    ITEM_UNADDED_COUNT_NONE = 0,
};

/* Confirmed from the FoMT HeldItem implementation and its entity-pickup call
 * sites: entity 0x2B is the farm dog, entities 0x2E through 0x35 are the eight
 * coop chicken slots, and the unique entity 0x4A path carries the basket.
 * Kind 5 stores the actor-graphic ID installed by BeginHoldingActorGraphic.
 * GetPlayerHeldItemKind returns the separate -1 sentinel when no object is
 * held. The corresponding MFoMT-US/JP native handlers preserve the same six
 * object values and the same sentinel.
 *
 * 已由 FoMT HeldItem 实现及实体拾取调用链确认：实体 0x2B 为农场狗，
 * 0x2E～0x35 为鸡舍的八个鸡槽，唯一的 0x4A 路径为篮子。类别 5
 * 保存 BeginHoldingActorGraphic 安装的角色图形 ID。GetPlayerHeldItemKind 在
 * 未手持对象时返回独立的 -1 哨兵。MFoMT-US/JP 的对应原生 handler 保持相同
 * 六种对象值及同一哨兵。 */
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

#endif // GUARD_MFOMT_CONSTANTS_INVENTORY_H
