#ifndef GUARD_MFOMT_CONSTANTS_PRODUCTS_H
#define GUARD_MFOMT_CONSTANTS_PRODUCTS_H

/* Complete shipping-product ID table. This domain is distinct from
 * ItemFoodId and ItemArticleId: it indexes the ShippingBin statistics array.
 * FoMT data/item/product.def defines 103 contiguous entries, and all four ROM
 * handlers index matching 0x00-0x66 arrays directly. The complete packed
 * product records were checked at ROM
 * offsets FoMT-US 0x0F0348, FoMT-JP 0x0EFBAC, MFoMT-US 0x0F8B40, and
 * MFoMT-JP 0x0F8B1C. Every type/item pair agrees; FoMT-JP only changes the
 * prices of product slots 0x3D and 0x3F. Symbols therefore follow the physical
 * product semantics independently verified from each ROM rather than relying
 * on labels from an unverified external source tree.
 *
 * 完整的出货产品 ID 表。该编号域不同于 ItemFoodId 和 ItemArticleId，它直接
 * 索引 ShippingBin 的统计数组。FoMT 的 data/item/product.def 定义了 103 个
 * 连续项目；四个 ROM 的处理函数也直接索引相应的 0x00-0x66 数组。完整压缩
 * 产品记录已在 FoMT-US 0x0F0348、FoMT-JP
 * 0x0EFBAC、MFoMT-US 0x0F8B40、MFoMT-JP 0x0F8B1C 处逐项核对；所有类型/物品
 * 配对一致，只有 FoMT-JP 调整了产品槽 0x3D 与 0x3F 的价格。因此符号以四个 ROM
 * 分别验证的物理产品语义为准，不依赖尚未确认身份的外部源码树标签。 */
enum ProductId
{
    PRODUCT_TURNIP = 0x00,
    PRODUCT_POTATO = 0x01,
    PRODUCT_CUCUMBER = 0x02,
    PRODUCT_CABBAGE = 0x03,
    PRODUCT_STRAWBERRY = 0x04,
    PRODUCT_TOMATO = 0x05,
    PRODUCT_CORN = 0x06,
    PRODUCT_ONION = 0x07,
    PRODUCT_PINEAPPLE = 0x08,
    PRODUCT_PUMPKIN = 0x09,
    PRODUCT_EGGPLANT = 0x0A,
    PRODUCT_CARROT = 0x0B,
    PRODUCT_SWEET_POTATO = 0x0C,
    PRODUCT_GREEN_PEPPER = 0x0D,
    PRODUCT_SPINACH = 0x0E,
    PRODUCT_REGULAR_QUALITY_EGG = 0x0F,
    PRODUCT_GOOD_QUALITY_EGG = 0x10,
    PRODUCT_HIGH_QUALITY_EGG = 0x11,
    PRODUCT_GOLDEN_EGG = 0x12,
    PRODUCT_P_EGG = 0x13,
    PRODUCT_X_EGG = 0x14,
    PRODUCT_SPA_BOILED_EGG = 0x15,
    PRODUCT_MAYONNAISE_S = 0x16,
    PRODUCT_MAYONNAISE_M = 0x17,
    PRODUCT_MAYONNAISE_L = 0x18,
    PRODUCT_MAYONNAISE_G = 0x19,
    PRODUCT_MAYONNAISE_P = 0x1A,
    PRODUCT_MAYONNAISE_X = 0x1B,
    PRODUCT_MILK_S = 0x1C,
    PRODUCT_MILK_M = 0x1D,
    PRODUCT_MILK_L = 0x1E,
    PRODUCT_MILK_G = 0x1F,
    PRODUCT_MILK_P = 0x20,
    PRODUCT_MILK_X = 0x21,
    PRODUCT_CHEESE_S = 0x22,
    PRODUCT_CHEESE_M = 0x23,
    PRODUCT_CHEESE_L = 0x24,
    PRODUCT_CHEESE_G = 0x25,
    PRODUCT_CHEESE_P = 0x26,
    PRODUCT_CHEESE_X = 0x27,
    PRODUCT_APPLE = 0x28,
    PRODUCT_SUGDW_APPLE = 0x29,
    PRODUCT_HMSGB_APPLE = 0x2A,
    PRODUCT_AEPFE_APPLE = 0x2B,
    PRODUCT_HONEY = 0x2C,
    PRODUCT_BAMBOO_SHOOT = 0x2D,
    PRODUCT_WILD_GRAPES = 0x2E,
    PRODUCT_MUSHROOM = 0x2F,
    PRODUCT_POISONOUS_MUSHROOM = 0x30,
    PRODUCT_TRUFFLE = 0x31,
    PRODUCT_BLUE_GRASS = 0x32,
    PRODUCT_GREEN_GRASS = 0x33,
    PRODUCT_RED_GRASS = 0x34,
    PRODUCT_YELLOW_GRASS = 0x35,
    PRODUCT_ORANGE_GRASS = 0x36,
    PRODUCT_PURPLE_GRASS = 0x37,
    PRODUCT_INDIGO_GRASS = 0x38,
    PRODUCT_BLACK_GRASS = 0x39,
    PRODUCT_WHITE_GRASS = 0x3A,
    PRODUCT_CHOCOLATE = 0x3B,
    PRODUCT_RELAX_TEA_LEAVES = 0x3C,
    PRODUCT_SMALL_FISH = 0x3D,
    PRODUCT_MEDIUM_FISH = 0x3E,
    PRODUCT_LARGE_FISH = 0x3F,
    PRODUCT_PIRATE_TREASURE = 0x40,
    PRODUCT_FOSSIL_OF_FISH = 0x41,
    PRODUCT_RED_MAGIC_GRASS = 0x42,
    PRODUCT_WOOL_S = 0x43,
    PRODUCT_WOOL_M = 0x44,
    PRODUCT_WOOL_L = 0x45,
    PRODUCT_WOOL_G = 0x46,
    PRODUCT_WOOL_P = 0x47,
    PRODUCT_WOOL_X = 0x48,
    PRODUCT_YARN_S = 0x49,
    PRODUCT_YARN_M = 0x4A,
    PRODUCT_YARN_L = 0x4B,
    PRODUCT_YARN_G = 0x4C,
    PRODUCT_YARN_P = 0x4D,
    PRODUCT_YARN_X = 0x4E,
    PRODUCT_BRACELET = 0x4F,
    PRODUCT_NECKLACE = 0x50,
    PRODUCT_EARRINGS = 0x51,
    PRODUCT_BROOCH = 0x52,
    PRODUCT_JUNK_ORE = 0x53,
    PRODUCT_COPPER = 0x54,
    PRODUCT_SILVER = 0x55,
    PRODUCT_GOLD = 0x56,
    PRODUCT_MYSTRILE = 0x57,
    PRODUCT_ORICHALC = 0x58,
    PRODUCT_ADAMANTITE = 0x59,
    PRODUCT_MYTHIC_STONE = 0x5A,
    PRODUCT_PINK_DIAMOND = 0x5B,
    PRODUCT_ALEXANDRITE = 0x5C,
    PRODUCT_MOON_STONE = 0x5D,
    PRODUCT_SAND_ROSE = 0x5E,
    PRODUCT_DIAMOND = 0x5F,
    PRODUCT_EMERALD = 0x60,
    PRODUCT_RUBY = 0x61,
    PRODUCT_TOPAZ = 0x62,
    PRODUCT_PERIDOT = 0x63,
    PRODUCT_FLUORITE = 0x64,
    PRODUCT_AGATE = 0x65,
    PRODUCT_AMETHYST = 0x66,
    PRODUCT_NONE = 0x67,
};

/* Number of physical product records, excluding the sentinel. 不含哨兵的产品记录数。 */
enum ProductCount
{
    NUM_PRODUCTS = 0x67,
};

#endif // GUARD_MFOMT_CONSTANTS_PRODUCTS_H
