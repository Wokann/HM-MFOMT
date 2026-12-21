#ifndef GUARD_MFOMT_CONSTANTS_MINES_H
#define GUARD_MFOMT_CONSTANTS_MINES_H

/* Map IDs use the engine's 10-bit map field. Spring Mine floors occupy
 * 0x0034-0x0133 and Lake Mine floors occupy 0x0134-0x0233; within either
 * range, the displayed floor number is added to the range base. The ranges
 * and representative floors are independently confirmed by the FoMT-US and
 * FoMT-JP cheat references. The 0x00-0x33 physical location order is confirmed
 * by the FoMT map-header table, FOMT Studio's map table, and matching entrance
 * and ChangeMap call sites in all four script sets. The preserved-location
 * scripts independently prove that the no-map sentinel is 0x0234 in FoMT and
 * 0x023A in MFoMT. Values 0x0234-0x0239 are not presented as MFoMT maps because
 * the current evidence proves the sentinel difference, not six extra maps.
 *
 * 地图 ID 使用引擎的 10 位地图字段。泉矿楼层占 0x0034-0x0133，湖矿楼层占
 * 0x0134-0x0233；两个范围内均以范围起点加显示楼层数。范围及代表楼层已经由
 * FoMT-US 与 FoMT-JP 金手指资料分别确认。0x00-0x33 的物理地点顺序又由 FoMT
 * 地图头表、FOMT Studio 地图表以及四套脚本中一致的入口与 ChangeMap 调用共同
 * 确认。保存位置相关脚本又分别证明：FoMT 的无地图哨兵为 0x0234，MFoMT 则为
 * 0x023A。当前证据只能证明哨兵差异，不能证明中间的 0x0234-0x0239 是六张额外
 * 地图，因此不为它们编造地图名称。 */
/* Mine families used by the procedural mine-floor generator. These values are
 * shared by all four targets and select which 256-floor map range and item
 * rules to use; the separate floor_index argument is zero-based.
 *
 * 程序化矿层生成器使用的矿场类别。四个目标版本共用这些值，用于选择对应的
 * 256 层地图范围及物品规则；配套的 floor_index 参数从 0 开始。 */
enum MineKind
{
    MINE_SPRING = 0,
    MINE_LAKE = 1,
};

#endif // GUARD_MFOMT_CONSTANTS_MINES_H
