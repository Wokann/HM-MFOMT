#ifndef GUARD_MFOMT_CONSTANTS_NAME_ENTRY_H
#define GUARD_MFOMT_CONSTANTS_NAME_ENTRY_H

/*
 * Name-entry target kinds shared by all four targets. MFoMT-JP independently
 * uses 1 for newborn cows, 2 for newborn sheep, 3 for newborn chickens, and
 * 4 for childbirth naming; its native callable at raw slot 0x0A6 enters the
 * same name-entry task used by the other three ROMs.
 *
 * 四个目标版本共用的命名输入目标类型。MFoMT-JP 原始脚本分别以 1 命名新生
 * 牛、2 命名新生羊、3 命名新生鸡、4 命名孩子；其原始槽 0x0A6 的 native
 * callable 也进入与另外三版相同的命名任务。
 */
enum NameEntryKind
{
    NAME_ENTRY_HORSE = 0,
    NAME_ENTRY_COW = 1,
    NAME_ENTRY_SHEEP = 2,
    NAME_ENTRY_CHICKEN = 3,
    NAME_ENTRY_CHILD = 4,
    NAME_ENTRY_SPOUSE_NICKNAME = 5,
};

/* The original games have exactly one horse-name target, one child-name
 * target, and one custom spouse-nickname target. All four vanilla script sets
 * select slot zero for those three modes. This symbol describes that proven
 * vanilla singleton slot; it does not claim that native code validates or
 * rejects nonzero injected values.
 *
 * 原版游戏的马名、孩子名及自定义配偶昵称都各自只有一个目标，四套原版脚本在
 * 这三种模式下均选择槽 0。该符号只描述已证实的原版单目标槽，不表示原生代码会
 * 校验或拒绝人为注入的非零值。 */
enum SingletonNameEntrySlot
{
    NAME_ENTRY_SINGLETON_SLOT = 0,
};

#endif // GUARD_MFOMT_CONSTANTS_NAME_ENTRY_H
