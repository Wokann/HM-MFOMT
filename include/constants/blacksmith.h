#ifndef GUARD_MFOMT_CONSTANTS_BLACKSMITH_H
#define GUARD_MFOMT_CONSTANTS_BLACKSMITH_H

/* Blacksmith order IDs shared by all four targets. The complete 1-37 order
 * sequence is confirmed independently by each target's order-collection
 * script and by the engine dispatcher; zero is the no-order state.
 *
 * 四个目标版本共用的锻冶屋订单 ID。完整的 1-37 顺序已由每个目标版本的
 * 订单领取脚本及引擎分派逻辑分别确认；0 表示当前没有订单。 */
enum BlacksmithOrderId
{
    BLACKSMITH_ORDER_NONE = 0,
    BLACKSMITH_ORDER_SICKLE_COPPER = 1,
    BLACKSMITH_ORDER_SICKLE_SILVER = 2,
    BLACKSMITH_ORDER_SICKLE_GOLD = 3,
    BLACKSMITH_ORDER_SICKLE_MYSTRILE = 4,
    BLACKSMITH_ORDER_SICKLE_MYTHIC = 5,
    BLACKSMITH_ORDER_HOE_COPPER = 6,
    BLACKSMITH_ORDER_HOE_SILVER = 7,
    BLACKSMITH_ORDER_HOE_GOLD = 8,
    BLACKSMITH_ORDER_HOE_MYSTRILE = 9,
    BLACKSMITH_ORDER_HOE_MYTHIC = 10,
    BLACKSMITH_ORDER_AXE_COPPER = 11,
    BLACKSMITH_ORDER_AXE_SILVER = 12,
    BLACKSMITH_ORDER_AXE_GOLD = 13,
    BLACKSMITH_ORDER_AXE_MYSTRILE = 14,
    BLACKSMITH_ORDER_AXE_MYTHIC = 15,
    BLACKSMITH_ORDER_HAMMER_COPPER = 16,
    BLACKSMITH_ORDER_HAMMER_SILVER = 17,
    BLACKSMITH_ORDER_HAMMER_GOLD = 18,
    BLACKSMITH_ORDER_HAMMER_MYSTRILE = 19,
    BLACKSMITH_ORDER_HAMMER_MYTHIC = 20,
    BLACKSMITH_ORDER_WATERING_CAN_COPPER = 21,
    BLACKSMITH_ORDER_WATERING_CAN_SILVER = 22,
    BLACKSMITH_ORDER_WATERING_CAN_GOLD = 23,
    BLACKSMITH_ORDER_WATERING_CAN_MYSTRILE = 24,
    BLACKSMITH_ORDER_WATERING_CAN_MYTHIC = 25,
    BLACKSMITH_ORDER_FISHING_ROD_COPPER = 26,
    BLACKSMITH_ORDER_FISHING_ROD_SILVER = 27,
    BLACKSMITH_ORDER_FISHING_ROD_GOLD = 28,
    BLACKSMITH_ORDER_FISHING_ROD_MYSTRILE = 29,
    BLACKSMITH_ORDER_FISHING_ROD_MYTHIC = 30,
    BLACKSMITH_ORDER_BRACELET = 31,
    BLACKSMITH_ORDER_NECKLACE = 32,
    BLACKSMITH_ORDER_EARRINGS = 33,
    BLACKSMITH_ORDER_BROOCH = 34,
    BLACKSMITH_ORDER_MAYONNAISE_MAKER = 35,
    BLACKSMITH_ORDER_CHEESE_MAKER = 36,
    BLACKSMITH_ORDER_YARN_MAKER = 37,
};

/* Product family selected from a completed blacksmith order. All four
 * targets classify orders 1-30 as tools, 31-34 as accessories, and 35-37 as
 * makers before dispatching the family-specific pickup dialogue and action.
 *
 * 已完成锻冶屋订单的成品类别。四个目标版本都会先将订单 1-30 归为农具、
 * 31-34 归为饰品、35-37 归为加工机，再据此分派对应的领取对话与动作。 */
enum BlacksmithProductCategory
{
    BLACKSMITH_PRODUCT_CATEGORY_TOOL = 0,
    BLACKSMITH_PRODUCT_CATEGORY_ACCESSORY = 1,
    BLACKSMITH_PRODUCT_CATEGORY_MAKER = 2,
};

/* Results returned while placing a completed blacksmith order. The same
 * values cover tools, accessories, and makers in all four targets.
 *
 * 领取锻冶屋成品时返回的放置结果。四个目标版本的农具、饰品和加工机均使用
 * 同一组值。 */
enum BlacksmithCollectionResult
{
    BLACKSMITH_COLLECTION_HELD = 0,
    BLACKSMITH_COLLECTION_RUCKSACK = 1,
    BLACKSMITH_COLLECTION_STORAGE = 2,
    BLACKSMITH_COLLECTION_NO_SPACE = 3,
};

#endif // GUARD_MFOMT_CONSTANTS_BLACKSMITH_H
