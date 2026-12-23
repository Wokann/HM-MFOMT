#ifndef GUARD_CONSTANTS_NAME_ENTRY_H
#define GUARD_CONSTANTS_NAME_ENTRY_H

/* The nickname is how the spouse addresses the player.
 * 昵称是配偶对玩家的称呼。 */
enum NameEntryKind
{
    NAME_ENTRY_HORSE = 0,
    NAME_ENTRY_COW = 1,
    NAME_ENTRY_SHEEP = 2,
    NAME_ENTRY_CHICKEN = 3,
    NAME_ENTRY_CHILD = 4,
    NAME_ENTRY_PLAYER_NICKNAME = 5,
};

/* Only cows, sheep and chickens use the target index. Other calls pass zero.
 * 只有牛、羊和鸡需要按编号选择对象，其余调用均传入 0。 */
enum SingletonNameEntrySlot
{
    NAME_ENTRY_SINGLETON_SLOT = 0,
};

#endif // GUARD_CONSTANTS_NAME_ENTRY_H
