#ifndef GUARD_MFOMT_CONSTANTS_DIALOGUE_H
#define GUARD_MFOMT_CONSTANTS_DIALOGUE_H

/* One-based result domain returned by ShowTalkPromptWith2Choices through
 * ShowTalkPromptWith4Choices. The native menu builder stores ordinal values 1 through
 * N in the visible menu entries; selecting an entry returns that stored value,
 * rather than exposing the cursor's zero-based array index. These handlers
 * combine a prompt with the choices and return 1 for the first visible option,
 * up to 4 for the fourth. Forced UI teardown is not a visible menu choice and
 * is outside this successful-selection domain.
 *
 * ShowTalkPromptWith2Choices 至 ShowTalkPromptWith4Choices 返回的从 1 开始结果域。这组处理
 * 函数会把提示与选项组合显示；原生菜单构造器把 1 至 N 的序号值存入各可见
 * 菜单项，选择时返回该项携带的值，而不是暴露光标的从 0 开始数组下标。因此
 * 1 表示第一项，依次到 4 表示第四项。强制销毁 UI 不属于可见菜单选项，也不在
 * 此成功选择结果域内。 */
enum PromptChoiceResult
{
    PROMPT_CHOICE_OPTION_1 = 1,
    PROMPT_CHOICE_OPTION_2 = 2,
    PROMPT_CHOICE_OPTION_3 = 3,
    PROMPT_CHOICE_OPTION_4 = 4,
};

/* One-based result domain returned by Show2TalkChoices through Show6TalkChoices.
 * The native menu builder stores ordinals 1 through N in its visible entries,
 * and the four vanilla script sets consistently branch on 1 for the first
 * visible option, up to 6 for the sixth. No direct choice dispatch treats
 * zero as the first option. Forced UI teardown is outside this successful
 * selection domain.
 *
 * Show2TalkChoices 至 Show6TalkChoices 返回的从 1 开始结果域。原生菜单构造器把 1 至 N
 * 的序号存入可见菜单项，四套原版脚本也稳定以 1 表示第一项、依次到 6 表示
 * 第六项；没有直接选项分派把 0 作为第一项。强制销毁 UI 不属于此成功选择
 * 结果域。 */
enum ChoiceResult
{
    CHOICE_OPTION_1 = 1,
    CHOICE_OPTION_2 = 2,
    CHOICE_OPTION_3 = 3,
    CHOICE_OPTION_4 = 4,
    CHOICE_OPTION_5 = 5,
    CHOICE_OPTION_6 = 6,
};

#endif // GUARD_MFOMT_CONSTANTS_DIALOGUE_H
