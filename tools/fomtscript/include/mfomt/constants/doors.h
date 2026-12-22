#ifndef GUARD_MFOMT_CONSTANTS_DOORS_H
#define GUARD_MFOMT_CONSTANTS_DOORS_H

/* Door IDs select fixed visual and terrain patches. OpenDoor and
 * CloseDoor apply the selected patch to the current map. The script ChangeMap
 * command clears the saved open-door flags.
 *
 * 门编号对应固定的图块和地形补丁。开门和关门把所选补丁应用到当前地图。
 * 脚本 ChangeMap 会清除存档中的开门标志。 */
enum DoorIndex
{
    DOOR_AJA_WINERY_MANNA_ROOM = 0,
    DOOR_INN_BACK_ROOM         = 1,
    DOOR_INN_DOUG_ROOM         = 2,
    DOOR_INN_ANN_ROOM          = 3,
    DOOR_INN_2F_EAST           = 4,
    DOOR_INN_2F_WEST           = 5,
    DOOR_CLINIC_ELLI_ROOM      = 6,
    DOOR_CLINIC_DOCTOR_ROOM    = 7,
    DOOR_SAIBARA_PRIVATE_ROOM  = 8,
    DOOR_SUPERMARKET_BACK_ROOM = 9,
    DOOR_CHURCH_BACK           = 10,
    DOOR_CHURCH_CONFESSIONAL   = 11,
    DOOR_FARMHOUSE_BATHROOM    = 12,
    DOOR_HOT_SPRING_ENTRANCE   = 13,
};

#endif // GUARD_MFOMT_CONSTANTS_DOORS_H
