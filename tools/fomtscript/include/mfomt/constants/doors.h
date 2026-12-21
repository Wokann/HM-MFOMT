#ifndef GUARD_MFOMT_CONSTANTS_DOORS_H
#define GUARD_MFOMT_CONSTANTS_DOORS_H

/* A door slot is local to the currently loaded map. The same slot selects a
 * different door on another map, so these names deliberately identify only
 * the physical local index and never claim a global location. All four retail
 * script sets use the complete observed domain 0 through 13. The native open
 * and close dispatchers do not validate the index; values outside this proven
 * script domain remain unsupported even though the VM operand is an integer.
 *
 * 门槽只在当前加载的地图内有效，同一槽位在另一地图会选择不同的门。因此这些
 * 名称只表示物理局部索引，不声称对应某个全局地点。四套原版脚本合计使用了已观察
 * 到的完整范围 0～13。原生开门／关门分派器不会检查索引；虽然 VM 操作数是整数，
 * 但现有证据不支持使用该范围之外的值。 */
enum DoorIndex
{
    DOOR_SLOT_0 = 0,
    DOOR_SLOT_1 = 1,
    DOOR_SLOT_2 = 2,
    DOOR_SLOT_3 = 3,
    DOOR_SLOT_4 = 4,
    DOOR_SLOT_5 = 5,
    DOOR_SLOT_6 = 6,
    DOOR_SLOT_7 = 7,
    DOOR_SLOT_8 = 8,
    DOOR_SLOT_9 = 9,
    DOOR_SLOT_10 = 10,
    DOOR_SLOT_11 = 11,
    DOOR_SLOT_12 = 12,
    DOOR_SLOT_13 = 13,
};

#endif // GUARD_MFOMT_CONSTANTS_DOORS_H
