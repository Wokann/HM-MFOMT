#ifndef GUARD_MFOMT_CONSTANTS_GLOBAL_H
#define GUARD_MFOMT_CONSTANTS_GLOBAL_H

/* Canonical boolean values used by predicate callables and two-state game
 * variables. They remain ordinary VM integers and therefore preserve the
 * original bytes exactly.
 *
 * 谓词 callable 与二态游戏变量使用的统一布尔值。它们仍是普通 VM 整数，
 * 因而会精确保留原始字节。 */
enum Bool
{
    FALSE = 0,
    TRUE = 1,
};

#endif // GUARD_MFOMT_CONSTANTS_GLOBAL_H
