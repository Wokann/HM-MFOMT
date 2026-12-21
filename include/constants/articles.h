#ifndef GUARD_MFOMT_CONSTANTS_ARTICLES_H
#define GUARD_MFOMT_CONSTANTS_ARTICLES_H

/* Article IDs 0x00-0x32 are shared by both game families. FoMT continues with
 * its romance keepsakes and fifteen albums through 0x5F. MFoMT instead uses
 * 0x33-0x69 for recipe sheets, GameCube-link collectibles, ten albums, beauty
 * items, farm supplies, the five bachelor keepsakes, and Won's Mystery Ticket;
 * 0x6A is the physical empty sentinel. ITEM_ARTICLE_NOT_PRESENT is the separate
 * script-facing -1 result produced by wrappers such as GetVaseArticleId when
 * that physical empty value is observed. The family-specific
 * tail is confirmed by the official US item text selected by Won's complete
 * held-article switch; the JP script has the identical case layout.
 *
 * 两个游戏族共用 0x00-0x32 的物品 ID。FoMT 随后排列恋爱纪念品和十五张唱片，
 * 直到 0x5F；MFoMT 的 0x33-0x69 则改为菜谱纸、GameCube 联动物品、十张唱片、
 * 美容用品、农场物资、五位男性候选人的纪念品及 Won 的 Mystery Ticket；
 * 0x6A 是物理空值哨兵；ITEM_ARTICLE_NOT_PRESENT 是 GetVaseArticleId 等包装器
 * 发现该物理空值后向脚本返回的另一种 -1 结果。女孩版的专属尾表已经由 Won
 * 完整手持物品分支所选择的官方 US 物品文本确认，JP 脚本也使用完全相同的 case
 * 布局。 */
enum ItemArticleId
{
    ITEM_ARTICLE_NOT_PRESENT = -1,
    ITEM_ARTICLE_FLOWER_MOON_DROP = 0x00,
    ITEM_ARTICLE_FLOWER_PINK_CAT = 0x01,
    ITEM_ARTICLE_FLOWER_MAGIC_BLUE = 0x02,
    ITEM_ARTICLE_FLOWER_MAGIC_RED = 0x03,
    ITEM_ARTICLE_FLOWER_TOY = 0x04,
    ITEM_ARTICLE_WOOL_S = 0x05,
    ITEM_ARTICLE_WOOL_M = 0x06,
    ITEM_ARTICLE_WOOL_L = 0x07,
    ITEM_ARTICLE_WOOL_G = 0x08,
    /*
     * Wool P and Wool X are distinct physical article IDs in all four targets.
     * FoMT-US alone reuses Wool P's display-name and description pointers for
     * Wool X, even though its icon and shipping value remain those of Wool X.
     * MFoMT-US and both JP targets keep independent Wool X text. The symbolic
     * ID therefore follows the article identity rather than that FoMT-US data
     * error.
     *
     * 羊毛 P 与羊毛 X 在四个目标中都是不同的物理物品 ID。只有 FoMT-US
     * 为羊毛 X 错误复用了羊毛 P 的显示名与说明指针，但其图标和出货价格仍然
     * 属于羊毛 X；MFoMT-US 与两个日版均保留独立的羊毛 X 文本。因此符号 ID
     * 按物品的真实身份命名，而不沿用 FoMT-US 的数据错误。
     */
    ITEM_ARTICLE_WOOL_P = 0x09,
    ITEM_ARTICLE_WOOL_X = 0x0A,
    ITEM_ARTICLE_YARN_S = 0x0B,
    ITEM_ARTICLE_YARN_M = 0x0C,
    ITEM_ARTICLE_YARN_L = 0x0D,
    ITEM_ARTICLE_YARN_G = 0x0E,
    ITEM_ARTICLE_YARN_P = 0x0F,
    ITEM_ARTICLE_YARN_X = 0x10,
    ITEM_ARTICLE_JUNK_ORE = 0x11,
    ITEM_ARTICLE_COPPER = 0x12,
    ITEM_ARTICLE_SILVER = 0x13,
    ITEM_ARTICLE_GOLD = 0x14,
    ITEM_ARTICLE_MYSTRILE = 0x15,
    ITEM_ARTICLE_ORICHALC = 0x16,
    ITEM_ARTICLE_ADAMANTITE = 0x17,
    ITEM_ARTICLE_MOON_STONE = 0x18,
    ITEM_ARTICLE_SAND_ROSE = 0x19,
    ITEM_ARTICLE_PINK_DIAMOND = 0x1A,
    ITEM_ARTICLE_ALEXANDRITE = 0x1B,
    ITEM_ARTICLE_MYTHIC_STONE = 0x1C,
    ITEM_ARTICLE_DIAMOND = 0x1D,
    ITEM_ARTICLE_EMERALD = 0x1E,
    ITEM_ARTICLE_RUBY = 0x1F,
    ITEM_ARTICLE_TOPAZ = 0x20,
    ITEM_ARTICLE_PERIDOT = 0x21,
    ITEM_ARTICLE_FLUORITE = 0x22,
    ITEM_ARTICLE_AGATE = 0x23,
    ITEM_ARTICLE_AMETHYST = 0x24,
    ITEM_ARTICLE_HARVEST_GODDESS_JEWEL = 0x25,
    ITEM_ARTICLE_KAPPA_JEWEL = 0x26,
    ITEM_ARTICLE_JEWEL_OF_TRUTH = 0x27,
    ITEM_ARTICLE_SPRING_SUN = 0x28,
    ITEM_ARTICLE_SUMMER_SUN = 0x29,
    ITEM_ARTICLE_AUTUMN_SUN = 0x2A,
    ITEM_ARTICLE_WINTER_SUN = 0x2B,
    ITEM_ARTICLE_BRACELET = 0x2C,
    ITEM_ARTICLE_NECKLACE = 0x2D,
    ITEM_ARTICLE_EARRINGS = 0x2E,
    ITEM_ARTICLE_BROOCH = 0x2F,
    ITEM_ARTICLE_WEEDS = 0x30,
    ITEM_ARTICLE_STONES = 0x31,
    ITEM_ARTICLE_BRANCHES = 0x32,
        ITEM_ARTICLE_RECIPE_FRENCH_FRIES = 0x33,
        ITEM_ARTICLE_RECIPE_KETCHUP = 0x34,
        ITEM_ARTICLE_BALL = 0x35,
        ITEM_ARTICLE_PIRATE_TREASURE = 0x36,
        ITEM_ARTICLE_FOSSIL_OF_FISH = 0x37,
        ITEM_ARTICLE_EMPTY_CAN = 0x38,
        ITEM_ARTICLE_BOOTS = 0x39,
        ITEM_ARTICLE_FISH_BONES = 0x3A,
        ITEM_ARTICLE_VANS_FAVORITE = 0x3B,
        ITEM_ARTICLE_TV_CHANGER = 0x3C,
        ITEM_ARTICLE_SHOPPING_MASTER = 0x3D,
        ITEM_ARTICLE_RIDDLE_BOOK = 0x3E,
        ITEM_ARTICLE_GIFT_FROM_HARVEST_GODDESS = 0x3F,
        ITEM_ARTICLE_ALBUM_1 = 0x40,
        ITEM_ARTICLE_ALBUM_2 = 0x41,
        ITEM_ARTICLE_ALBUM_3 = 0x42,
        ITEM_ARTICLE_ALBUM_4 = 0x43,
        ITEM_ARTICLE_ALBUM_5 = 0x44,
        ITEM_ARTICLE_ALBUM_6 = 0x45,
        ITEM_ARTICLE_ALBUM_7 = 0x46,
        ITEM_ARTICLE_ALBUM_8 = 0x47,
        ITEM_ARTICLE_ALBUM_9 = 0x48,
        ITEM_ARTICLE_ALBUM_10 = 0x49,
        ITEM_ARTICLE_UNUSED_4A = 0x4A,
        ITEM_ARTICLE_UNUSED_4B = 0x4B,
        ITEM_ARTICLE_UNUSED_4C = 0x4C,
        ITEM_ARTICLE_UNUSED_4D = 0x4D,
        ITEM_ARTICLE_ALL_ABOUT_BGM = 0x4E,
        ITEM_ARTICLE_NEW_RECORD_1 = 0x4F,
        ITEM_ARTICLE_NEW_RECORD_2 = 0x50,
        ITEM_ARTICLE_NEW_RECORD_3 = 0x51,
        ITEM_ARTICLE_NEW_RECORD_4 = 0x52,
        ITEM_ARTICLE_NEW_RECORD_5 = 0x53,
        ITEM_ARTICLE_NEXT_NUMBER = 0x54,
        ITEM_ARTICLE_ALL_ABOUT_LETTERS = 0x55,
        ITEM_ARTICLE_PERFUME = 0x56,
        ITEM_ARTICLE_PICTURE = 0x57,
        ITEM_ARTICLE_ALL_ABOUT_BOOKS = 0x58,
        ITEM_ARTICLE_HARVEST_SPRITE_INVITATION = 0x59,
        ITEM_ARTICLE_DRESS = 0x5A,
        ITEM_ARTICLE_FACIAL_PACK = 0x5B,
        ITEM_ARTICLE_SKIN_LOTION = 0x5C,
        ITEM_ARTICLE_SUNBLOCK = 0x5D,
        ITEM_ARTICLE_LUMBER = 0x5E,
        ITEM_ARTICLE_GOLDEN_LUMBER = 0x5F,
        ITEM_ARTICLE_ANIMAL_FODDER = 0x60,
        ITEM_ARTICLE_CHICKEN_FEED = 0x61,
        ITEM_ARTICLE_RPS_MASTER_QUALIFICATION = 0x62,
        ITEM_ARTICLE_DOG_DISK = 0x63,
        ITEM_ARTICLE_RICKS_WATCH = 0x64,
        ITEM_ARTICLE_KAIS_LUCKY_CHARM = 0x65,
        ITEM_ARTICLE_CLIFFS_NECKLACE = 0x66,
        ITEM_ARTICLE_GRAYS_BROOCH = 0x67,
        ITEM_ARTICLE_DOCTORS_GOODIES = 0x68,
        ITEM_ARTICLE_MYSTERY_TICKET = 0x69,
        ITEM_ARTICLE_NONE = 0x6A,
};

#endif // GUARD_MFOMT_CONSTANTS_ARTICLES_H
