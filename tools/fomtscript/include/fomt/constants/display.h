#ifndef GUARD_CONSTANTS_DISPLAY_H
#define GUARD_CONSTANTS_DISPLAY_H

/* Brightness and mosaic effects. 屏幕亮度与马赛克效果。 */
enum ScreenFadeStyle
{
    SCREEN_FADE_STYLE_BLACK = 0,
    SCREEN_FADE_STYLE_WHITE = 1,
    SCREEN_FADE_STYLE_BLACK_MOSAIC = 2,
    SCREEN_FADE_STYLE_WHITE_MOSAIC = 3,
    SCREEN_FADE_STYLE_MOSAIC = 4,
};

/* Approximate durations: 15, 30 and 60 frames. 渐变时长约为 15、30、60 帧。 */
enum ScreenFadeSpeed
{
    SCREEN_FADE_SPEED_FAST = 0,
    SCREEN_FADE_SPEED_NORMAL = 1,
    SCREEN_FADE_SPEED_SLOW = 2,
};

/* Slots 0–3 correspond to {Var1}–{Var4}. 槽位 0 到 3 对应 {Var1} 到 {Var4}。 */
enum TextVariableSlot
{
    TEXT_VARIABLE_1 = 0,
    TEXT_VARIABLE_2 = 1,
    TEXT_VARIABLE_3 = 2,
    TEXT_VARIABLE_4 = 3,
};

#endif // GUARD_CONSTANTS_DISPLAY_H
