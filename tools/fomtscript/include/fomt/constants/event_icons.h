#ifndef GUARD_CONSTANTS_EVENT_ICONS_H
#define GUARD_CONSTANTS_EVENT_ICONS_H

/* Each slot retains one icon until it is removed. 每个槽保存一个事件图标。 */
enum EventIconSlot
{
    EVENT_ICON_SLOT_0 = 0,
    EVENT_ICON_SLOT_1 = 1,
    EVENT_ICON_SLOT_2 = 2,
    EVENT_ICON_SLOT_3 = 3,
    EVENT_ICON_SLOT_4 = 4,
    EVENT_ICON_SLOT_5 = 5,
    EVENT_ICON_SLOT_COUNT,
};

/* Two-bit OBJ priority relative to backgrounds. 相对于背景的两位精灵优先级。 */
enum EventIconPriority
{
    EVENT_ICON_PRIORITY_HIGHEST = 0,
    EVENT_ICON_PRIORITY_HIGH = 1,
    EVENT_ICON_PRIORITY_LOW = 2,
    EVENT_ICON_PRIORITY_LOWEST = 3,
};

#endif // GUARD_CONSTANTS_EVENT_ICONS_H
