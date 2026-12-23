#ifndef GUARD_CONSTANTS_DIALOGUE_H
#define GUARD_CONSTANTS_DIALOGUE_H

/* Both menus return one-based option numbers. A prompt leaves room for
 * up to four choices, while a standalone menu accepts up to six.
 *
 * 两种菜单的选项编号都从 1 开始。带提示时至多四项，独立菜单至多六项。 */
enum ChoiceResult
{
    CHOICE_OPTION_1 = 1,
    CHOICE_OPTION_2 = 2,
    CHOICE_OPTION_3 = 3,
    CHOICE_OPTION_4 = 4,
    CHOICE_OPTION_5 = 5,
    CHOICE_OPTION_6 = 6,
};

#endif // GUARD_CONSTANTS_DIALOGUE_H
