#ifndef GUARD_MFOMT_CONSTANTS_SHOPS_H
#define GUARD_MFOMT_CONSTANTS_SHOPS_H

/* FoMT-US and MFoMT-US display 0x86 and 0x89 with the same official localized
 * name, "Fried Noodles", and even reuse the same name/description pointers.
 * The JP tables distinguish 焼きうどん at 0x86 from 焼きそば at 0x89; the
 * physical recipe identity therefore uses the descriptive English symbol
 * ITEM_FOOD_FRIED_BUCKWHEAT_NOODLES.
 *
 * FoMT-US 与 MFoMT-US 把 0x86、0x89 都显示为官方本地化名称“Fried Noodles”，
 * 甚至复用同一组名称／说明指针。日版表则明确区分 0x86 的“焼きうどん”和
 * 0x89 的“焼きそば”，因此物理菜谱身份使用描述性的英文符号
 * ITEM_FOOD_FRIED_BUCKWHEAT_NOODLES。 */

/*
 * Ordered IDs used by the supermarket's staple-product quantity purchase
 * interface. Script calls and product dialogue confirm the same order in
 * FoMT-US, FoMT-JP, MFoMT-US, and MFoMT-JP.
 *
 * 杂货店常备商品数量购买界面使用的有序 ID。四个目标版本的脚本调用及商品
 * 对话共同确认了相同顺序。
 */
enum SupermarketItemId
{
    SUPERMARKET_ITEM_RICE_BALL = 0,
    SUPERMARKET_ITEM_BREAD = 1,
    SUPERMARKET_ITEM_OIL = 2,
    SUPERMARKET_ITEM_FLOUR = 3,
    SUPERMARKET_ITEM_CURRY_POWDER = 4,
    SUPERMARKET_ITEM_DUMPLING_POWDER = 5,
    SUPERMARKET_ITEM_CHOCOLATE = 6,
};

#endif // GUARD_MFOMT_CONSTANTS_SHOPS_H
