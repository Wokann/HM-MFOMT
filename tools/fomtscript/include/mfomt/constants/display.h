#ifndef GUARD_MFOMT_CONSTANTS_DISPLAY_H
#define GUARD_MFOMT_CONSTANTS_DISPLAY_H

/* Complete screen-transition selector domains shared by all four targets.
 * The native dispatcher maps styles 0-4 to GBA BLDCNT brightness decrease
 * (black), brightness increase (white), either brightness mode combined with
 * all four MOSAIC size fields, or mosaic alone. Speed selectors 0-2 use
 * 16-bit progress steps 0x1112, 0x0889, and 0x0444, completing in about 15,
 * 30, and 60 frames respectively. All four vanilla script sets collectively
 * use every style and speed.
 *
 * 四个目标版本共用的完整屏幕过渡选择域。原生分派器把样式 0-4 分别映射到
 * GBA BLDCNT 的亮度降低（黑场）、亮度提高（白场）、两种亮度模式与四项
 * MOSAIC 尺寸的组合，以及纯马赛克。速度 0-2 使用 16 位进度步长 0x1112、
 * 0x0889、0x0444，约在 15、30、60 帧完成。四套原版脚本合计使用了全部样式
 * 与速度。 */
enum ScreenFadeStyle
{
    SCREEN_FADE_STYLE_BLACK = 0,
    SCREEN_FADE_STYLE_WHITE = 1,
    SCREEN_FADE_STYLE_BLACK_MOSAIC = 2,
    SCREEN_FADE_STYLE_WHITE_MOSAIC = 3,
    SCREEN_FADE_STYLE_MOSAIC = 4,
};

/* Screen-fade timing presets shared by all four targets. Native progress steps
 * 0x1112, 0x0889, and 0x0444 complete in approximately 15, 30, and 60 frames.
 *
 * 四个目标共用的屏幕渐变速度预设。原生进度步长 0x1112、0x0889、0x0444
 * 分别约在 15、30、60 帧完成。 */
enum ScreenFadeSpeed
{
    SCREEN_FADE_SPEED_FAST = 0,
    SCREEN_FADE_SPEED_NORMAL = 1,
    SCREEN_FADE_SPEED_SLOW = 2,
};

/* Complete zero-based text-substitution slot domain shared by all targets.
 * The character maps expose exactly four physical control codes, {Var1}
 * through {Var4}; callable indices 0 through 3 address those slots directly.
 *
 * 四个目标共用的完整文本替换槽域，从 0 开始编号。码表恰好提供四个物理控制码
 * {Var1} 至 {Var4}；callable 参数 0 至 3 会直接访问这些槽。 */
enum TextVariableSlot
{
    TEXT_VARIABLE_1 = 0,
    TEXT_VARIABLE_2 = 1,
    TEXT_VARIABLE_3 = 2,
    TEXT_VARIABLE_4 = 3,
};

#endif // GUARD_MFOMT_CONSTANTS_DISPLAY_H
