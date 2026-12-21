#ifndef GUARD_MFOMT_CONSTANTS_EVENT_ICONS_H
#define GUARD_MFOMT_CONSTANTS_EVENT_ICONS_H

/* Event-local handle used to create and later remove one temporary scene
 * icon. Slot meaning belongs to the current script, not to a global icon.
 * The four vanilla script sets use slots 0 through 5. The FoMT-US constructor
 * initializes six handles (0x080176E8), and the restore, draw, and map-change
 * cleanup loops likewise stop at six (0x08017964, 0x080197AA, 0x08019C62).
 * The same six-record drawing loop is independently present in FoMT-JP at
 * 0x0801953E, MFoMT-US at 0x0801992E, and MFoMT-JP at 0x080197A2.
 * Creation/removal still index the arrays without a range check; do not treat
 * slots beyond 5 as supported merely because the wrapper accepts an integer.
 *
 * 创建并随后删除临时场景图标时使用的事件局部句柄。槽位含义属于当前脚本，
 * 并非全局图标编号。四套原版脚本使用 0～5；FoMT-US 构造函数初始化六个句柄
 * （0x080176E8），恢复、绘制及换图清理循环也都以六个为界（0x08017964、
 * 0x080197AA、0x08019C62）。其余三版也独立确认存在六条记录的绘制循环：
 * FoMT-JP 0x0801953E、MFoMT-US 0x0801992E、MFoMT-JP 0x080197A2。
 * 创建／删除仍直接索引数组，没有范围检查；
 * 不能因为包装函数接受整数，就认为 5 以外的槽位也受支持。 */
enum EventIconSlot
{
    EVENT_ICON_SLOT_0 = 0,
    EVENT_ICON_SLOT_1 = 1,
    EVENT_ICON_SLOT_2 = 2,
    EVENT_ICON_SLOT_3 = 3,
    EVENT_ICON_SLOT_4 = 4,
    EVENT_ICON_SLOT_5 = 5,
};

/* Complete two-bit stored layer domain for temporary event icons. Headless
 * disassembly of all four native creation routines confirms layer & 3 is
 * stored in bits 2-3 of the icon record's first byte: FoMT-US 0x0801C550,
 * FoMT-JP 0x0801C2E4, MFoMT-US 0x0801C6D4, MFoMT-JP 0x0801C548.
 * Vanilla scripts use 1 and 2, but 0 and 3 are also representable. This is
 * truncation, not argument validation: out-of-domain source integers must
 * remain unchanged to preserve their original bytecode. In FoMT-US, callable
 * 0x139 (handler 0x08045054) passes this operand unchanged through
 * func_08016EC4 to the scene object's virtual entry at offset 0x160.
 * The concrete FoMT-US game-object table at 0x080E5EC4 contains the Thumb
 * pointer 0x0801C551 at that offset (native entry 0x0801C550); removal uses
 * the following entry, 0x0801C69C. These addresses are US-only evidence.
 * The read path at 0x0801969E expands the layer to layer * 0x55 and supplies
 * it to the IWRAM sprite renderer at 0x030004DC (ROM 0x0875BA44). That routine
 * writes the selected two bits into OBJ attr2 bits 10-11. The corresponding
 * caller blocks in JP/MFoMT differ only in BL relocations; the 0x238-byte
 * renderer is byte-identical at ROM addresses 0x0877F65C / 0x089D90C8 /
 * 0x089E02B0, respectively. Thus this is OBJ priority, not a map-layer ID.
 * Lower values have higher display priority relative to backgrounds; equal
 * priorities still depend on sprite ordering, so do not call 0 "always front".
 * The semantic names expose this four-level hardware order; replaced numbered
 * semantic spellings are not accepted.
 * Hardware bit interpretation: https://gbadev.net/tonc/regobj.html#attribute-2
 *
 * 临时事件图标的完整两位存储域。四版原生创建入口的 Headless 反汇编均确认：
 * layer & 3 写入图标记录首字节的第 2～3 位。入口分别为 FoMT-US 0x0801C550、
 * FoMT-JP 0x0801C2E4、MFoMT-US 0x0801C6D4、MFoMT-JP 0x0801C548。
 * 原版脚本使用 1、2，但存储也能表达 0、3。这是截断而非参数校验；域外源码整数
 * 必须原样保留，以免改变原始字节码。FoMT-US 参考代码中，callable
 * 0x139（处理入口 0x08045054）经 func_08016EC4 将此参数原样传给场景对象
 * 虚表偏移 0x160 的入口。FoMT-US 的具体游戏对象虚表位于 0x080E5EC4，
 * 此偏移保存 Thumb 指针 0x0801C551（原生入口 0x0801C550）；后一项删除入口
 * 为 0x0801C69C。这些地址仅作为 US 版证据，不套用于其他版本。
 * 读取端 0x0801969E 将层级展开为 layer * 0x55，再传入 IWRAM 精灵绘制函数
 * 0x030004DC（ROM 0x0875BA44），后者将两位值写入 OBJ attr2 第 10～11 位。
 * 其余三版对应调用片段仅 BL 重定位不同；位于 ROM 0x0877F65C、0x089D90C8、
 * 0x089E02B0 的 0x238 字节底层绘制函数完全一致。因此这是 OBJ 显示优先级，
 * 不是地图层 ID。数值越小，相对背景的优先级越高；同级精灵还受排列顺序影响，
 * 不应把 0 称为“永远在最前”。语义名表达四级硬件顺序，旧编号写法保留为兼容
 * 别名。硬件位定义见上面的 Tonc 文档链接。 */
enum EventIconLayer
{
    EVENT_ICON_LAYER_HIGHEST_PRIORITY = 0,
    EVENT_ICON_LAYER_HIGH_PRIORITY = 1,
    EVENT_ICON_LAYER_LOW_PRIORITY = 2,
    EVENT_ICON_LAYER_LOWEST_PRIORITY = 3,
};

#endif // GUARD_MFOMT_CONSTANTS_EVENT_ICONS_H
