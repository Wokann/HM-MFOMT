#ifndef GUARD_CONSTANTS_ENTITIES_H
#define GUARD_CONSTANTS_ENTITIES_H

/* Runtime entity facing values are shared by all four targets. The mapping is
 * confirmed by entrance, bed, and scripted-movement call sites: 0 faces down,
 * 1 up, 2 left, and 3 right.
 *
 * 四个目标版本共用运行时实体朝向值。入口、床铺及脚本移动调用点共同确认：
 * 0 向下、1 向上、2 向左、3 向右。 */
enum FacingDirection
{
    FACING_DOWN = 0,
    FACING_UP = 1,
    FACING_LEFT = 2,
    FACING_RIGHT = 3,
};

/* Open integer movement-speed domain used by MoveEntityXTo and MoveEntityYTo.
 * The native wrappers convert the argument to signed Q16.16, so these names
 * express exact pixels per frame rather than invented slow/normal/fast modes.
 * Vanilla scripts use 1, 2, 3, and 5; 4 is included because the physical
 * domain is continuous. Other integer speeds remain valid as original values.
 *
 * MoveEntityXTo 与 MoveEntityYTo 使用的开放整数移动速度域。原生包装函数会把
 * 参数转换成有符号 Q16.16，因此这些名称表达精确的每帧像素数，而不是虚构的
 * 慢／普通／快三档。原版脚本使用 1、2、3、5；由于物理域连续，这里也列出 4。
 * 其他整数速度仍可直接使用原始数值。 */
enum EntityMoveSpeed
{
    ENTITY_MOVE_SPEED_1_PIXEL_PER_FRAME = 1,
    ENTITY_MOVE_SPEED_2_PIXELS_PER_FRAME = 2,
    ENTITY_MOVE_SPEED_3_PIXELS_PER_FRAME = 3,
    ENTITY_MOVE_SPEED_4_PIXELS_PER_FRAME = 4,
    ENTITY_MOVE_SPEED_5_PIXELS_PER_FRAME = 5,
};

/* Open signed Q16.16 movement-speed domain used by the Raw movement
 * callables. The half-pixel value is used by all four vanilla script sets;
 * the whole-pixel values document the exact fixed-point equivalents and may
 * be used without changing emitted bytes. Other Q16.16 values remain valid.
 *
 * Raw 移动 callable 使用的开放有符号 Q16.16 速度域。四套原版脚本均使用每帧
 * 半像素；整像素常量记录其精确的定点等价值，使用后不会改变编译字节。其他
 * Q16.16 数值仍然有效。 */
enum EntityMoveSpeedQ16
{
    ENTITY_MOVE_SPEED_Q16_HALF_PIXEL_PER_FRAME = 0x00008000,
    ENTITY_MOVE_SPEED_Q16_1_PIXEL_PER_FRAME = 0x00010000,
    ENTITY_MOVE_SPEED_Q16_2_PIXELS_PER_FRAME = 0x00020000,
    ENTITY_MOVE_SPEED_Q16_3_PIXELS_PER_FRAME = 0x00030000,
    ENTITY_MOVE_SPEED_Q16_4_PIXELS_PER_FRAME = 0x00040000,
    ENTITY_MOVE_SPEED_Q16_5_PIXELS_PER_FRAME = 0x00050000,
};

/* Camera-pan speed values observed across all four retail script sets. The
 * native field controller consumes this as an integer movement quantity, not
 * as an ordinal slow/normal/fast selector. Values 1, 2, and 5 are named here
 * because they are physically present; the compiler preserves unlisted
 * integers, but this does not establish safe native behavior for every value.
 * The controller divides integer distance by speed to obtain an update count,
 * then derives Q16.16 axis increments; rounding prevents an exact constant
 * pixels-per-update guarantee. Zero uses one. Names retain numeric magnitude
 * rather than implying visual speed presets or an exact displacement.
 *
 * 四套原版脚本中实际出现的镜头平移速度值。原生场景控制器把它作为整数移动量
 * 使用，而不是慢／普通／快三档的序号选择器。这里为物理出现的 1、2、5 建立
 * 名称；编译器保留未列出的整数，但这不代表所有值的原生行为均已确认安全。
 * 控制器以整数距离除以速度求出更新次数，再计算 Q16.16 轴向增量；取整使其
 * 无法保证每次更新精确移动固定像素数。0 按 1 处理。名称保留数值大小，不将其
 * 描述为视觉速度档位，也不承诺精确位移。 */
enum CameraMoveSpeed
{
    CAMERA_MOVE_SPEED_NOMINAL_1_PIXEL_PER_UPDATE = 1,
    CAMERA_MOVE_SPEED_NOMINAL_2_PIXELS_PER_UPDATE = 2,
    CAMERA_MOVE_SPEED_NOMINAL_5_PIXELS_PER_UPDATE = 5,
};

/* Default entity OBJ priorities, not seating-state values. The actor renderer
 * reads byte +0x21, masks it with 3 and repeats the pair four times before
 * passing it to the shared OBJ renderer. Verified read paths: FoMT-US
 * 0x080327D4, FoMT-JP 0x08032568, MFoMT-US 0x08032B90, MFoMT-JP 0x08032A04.
 * Lower values have higher priority relative to backgrounds. The semantic
 * HIGHEST/HIGH/LOW/LOWEST names describe this four-value hardware ordering;
 * replaced numbered semantic spellings are not accepted.
 * Visual-controller modes 1/2 can replace this with mappings 0x19/0x1A. Tea-party use of 1/2 is
 * occlusion control, not evidence of a general seated/released state machine.
 *
 * 实体默认 OBJ 显示优先级，不是就座状态。绘制端读取角色 +0x21 字节，与 3
 * 相与后将该两位值重复四次，交给共享 OBJ 绘制函数。四版读取入口分别为
 * FoMT-US 0x080327D4、FoMT-JP 0x08032568、MFoMT-US 0x08032B90、
 * MFoMT-JP 0x08032A04。数值越小，相对背景的优先级越高；
 * HIGHEST/HIGH/LOW/LOWEST 表示这四级硬件顺序；已替换的编号语义名不再接受。
 * 视觉控制器模式 1/2 可以用 0x19/0x1A 映射覆盖此值。茶会使用 1/2 是遮挡控制，
 * 并非通用就座状态机。 */
enum EntitySpritePriority
{
    ENTITY_SPRITE_PRIORITY_HIGHEST = 0,
    ENTITY_SPRITE_PRIORITY_HIGH = 1,
    ENTITY_SPRITE_PRIORITY_LOW = 2,
    ENTITY_SPRITE_PRIORITY_LOWEST = 3,
};

/* Auxiliary render-component profiles assigned to temporary event entities.
 * The native renderer maps values 0, 1, and 2 to visual-controller components
 * 0, 1, and 2; value 3 skips the auxiliary render call. Native constructors
 * establish profile 1 as the default. Across all four retail script sets,
 * profile 0 is used only for chickens and dogs, profile 2 only for cows,
 * sheep, and horses, and profile 3 only for human or Harvest Goddess actors.
 * These animal labels describe proven script usage, while the enum name keeps
 * the underlying rendering effect explicit.
 *
 * 临时事件实体使用的辅助渲染组件配置。原生渲染器把值 0、1、2 分别映射到
 * 视觉控制器组件 0、1、2，值 3 则跳过辅助渲染调用；原生构造器证明配置 1 是
 * 默认配置。四套原版脚本中，配置 0 只用于鸡和狗，配置 2 只用于牛、羊和马，
 * 配置 3 只用于人物或女神角色。这些动物名称描述的是已经证实的脚本用途，
 * 枚举类型名则明确保留该字段真实的渲染作用。 */
enum EntityAuxRenderProfile
{
    ENTITY_AUX_RENDER_SMALL_ANIMAL = 0,
    ENTITY_AUX_RENDER_DEFAULT = 1,
    ENTITY_AUX_RENDER_LIVESTOCK = 2,
    ENTITY_AUX_RENDER_DISABLED = 3,
};

enum EntityEffectOffsetKind
{
    ENTITY_EFFECT_OFFSET_SMALL_ANIMAL = 6,
    ENTITY_EFFECT_OFFSET_CHICKEN = 7,
    ENTITY_EFFECT_OFFSET_DOG = 8,
    ENTITY_EFFECT_OFFSET_CALF = 9,
    ENTITY_EFFECT_OFFSET_LAMB = 10,
    ENTITY_EFFECT_OFFSET_YOUNG_COW = 11,
    ENTITY_EFFECT_OFFSET_COW = 12,
    ENTITY_EFFECT_OFFSET_SHEEP = 13,
    ENTITY_EFFECT_OFFSET_FOAL = 14,
    ENTITY_EFFECT_OFFSET_HORSE = 15,
};

/* Entity emote-bubble animation IDs shared by all four targets. Callable
 * 0x011 forwards this value unchanged to the entity's emote DefinedSprite;
 * FOMT-DOC identifies that resource, and equivalent US/JP scripts in both game
 * families establish the meanings used below. Although ID 8 is unused by all
 * four vanilla script sets, its physical animation is now independently bound
 * and decoded in every ROM: animation 8 uses frames 23, 20, 21, 22, 21, 20,
 * whose identical graphics show a blank lead-in followed by one, two and three
 * `Z` sleep marks. This confirms SLEEP without relying on the community label.
 * HEART corrects the source
 * catalog's `Hearth` typo, with the heart-event call sites as the primary
 * evidence for the corrected meaning.
 *
 * 四个目标版本共用的实体表情气泡动画 ID。callable 0x011 会把该值原样交给
 * 实体的 emote DefinedSprite；FOMT-DOC 确认资源身份，男女版 US/JP 的对应脚本
 * 则证实下列已命名成员的含义。ID 8 虽未被四套原版脚本使用，但现已在每套 ROM
 * 中独立绑定并解码其物理动画：动画 8 依次使用帧 23、20、21、22、21、20，
 * 四版一致的图形从空白引入帧逐步显示一、二、三个 `Z` 睡眠符号。因此 SLEEP
 * 不再依赖社区标签。HEART 修正来源目录中的 `Hearth` 拼写错误，
 * 其主要依据是实际爱心事件调用点。 */
enum EntityEmoteId
{
    ENTITY_EMOTE_ANGRY = 0,
    ENTITY_EMOTE_HEART = 1,
    ENTITY_EMOTE_EXCLAMATION = 2,
    ENTITY_EMOTE_QUESTION = 3,
    ENTITY_EMOTE_AFRAID = 4,
    ENTITY_EMOTE_HAPPY = 5,
    ENTITY_EMOTE_THINKING = 6,
    ENTITY_EMOTE_SKULL = 7,
    ENTITY_EMOTE_SLEEP = 8,
    ENTITY_EMOTE_GOOD = 9,
    ENTITY_EMOTE_BAD = 10,
};

/* Entity slots 70-73 form a reusable four-slot visual-effect group. MFoMT
 * uses all four for the farmhouse mirror transformation, the opening-event
 * transformation and a New Year's nightmare; FoMT also reuses slot 70 for
 * Harvest Goddess appearance effects. Their stable meaning is therefore the
 * script-local effect slot, not any one event or character.
 *
 * 实体槽 70-73 构成可复用的四槽视觉特效组。MFoMT 在农舍镜子换装、开场事件
 * 变身以及新年噩梦中都会使用全部四槽；FoMT 还会把槽 70 用于女神出现特效。
 * 因而其稳定语义是“脚本局部特效槽”，不能绑定到某个单独事件或人物。 */

/* Slots 94-97 are private actors of the crop and animal-care tutorials in all
 * four ROMs. Slot 94 consistently uses player animations; slots 95 and 96 are
 * the two adult chicken/cow/sheep demonstrations, and slot 97 is the
 * chick/calf/lamb demonstration. The animal names therefore describe the
 * slots' roles rather than one species.
 *
 * 四套 ROM 的种植及动物照料教程均把 94-97 用作教程私有演员。槽 94 始终使用
 * 主角动画；槽 95、96 分别演示两只成年鸡／牛／羊，槽 97 演示雏鸡／牛犊／
 * 羔羊。因此动物槽名称表示其教程角色，而不是绑定某一种动物。 */

/* Runtime entity 75 is the persistent ball actor. Across all four targets it
 * can occupy arbitrary maps, contributes an occupied rectangle when carried
 * into a generated mine floor, and is moved beside the basket and farm dog
 * when a festival reuses the current map. This behavior uniquely matches the
 * movable ITEM_ARTICLE_BALL in the complete article domain.
 *
 * 运行时实体 75 是持久化的球实体。四个目标中它都能位于任意地图；被带进矿层
 * 时会向随机矿层生成器提供占用矩形；节日复用当前地图时又会被移到篮子和农场狗
 * 旁边。该行为在完整物品域中唯一对应可移动的 ITEM_ARTICLE_BALL。 */

/* NPCs use the same IDs for their scene objects and character records.
 * Slot 34 names the visiting cook Lou (Ruby in the earlier English link games). */
enum EntityId
{
    ENTITY_PLAYER = 0,

    ENTITY_LILLIA = 1,
    ENTITY_RICK = 2,
    ENTITY_POPURI = 3,
    ENTITY_BARLEY = 4,
    ENTITY_MAY = 5,
    ENTITY_SAIBARA = 6,
    ENTITY_GRAY = 7,
    ENTITY_DUKE = 8,
    ENTITY_MANNA = 9,
    ENTITY_BASIL = 10,
    ENTITY_ANNA = 11,
    ENTITY_MARY = 12,
    ENTITY_THOMAS = 13,
    ENTITY_HARRIS = 14,
    ENTITY_ELLEN = 15,
    ENTITY_STU = 16,
    ENTITY_JEFF = 17,
    ENTITY_SASHA = 18,
    ENTITY_KAREN = 19,
    ENTITY_DOCTOR = 20,
    ENTITY_ELLI = 21,
    ENTITY_CARTER = 22,
    ENTITY_CLIFF = 23,
    ENTITY_DOUG = 24,
    ENTITY_ANN = 25,
    ENTITY_KAI = 26,
    ENTITY_GOTZ = 27,
    ENTITY_ZACK = 28,
    ENTITY_WON = 29,
    ENTITY_GOURMET = 30,
    ENTITY_HARVEST_GODDESS = 31,
    ENTITY_KAPPA = 32,
    ENTITY_VAN = 33,
    ENTITY_LOU_OR_RUBY = 34,
    ENTITY_CHILD = 35,
    ENTITY_STAID = 36,
    ENTITY_NAPPY = 37,
    ENTITY_BOLD = 38,
    ENTITY_CHEF = 39,
    ENTITY_AQUA = 40,
    ENTITY_HOGGY = 41,
    ENTITY_TIMID = 42,

    ENTITY_FARM_DOG = 43,
    ENTITY_FARM_HORSE = 44,
    ENTITY_WILD_DOG = 45,
    ENTITY_ANIMAL_CHICKEN_SLOT_1 = 46,
    ENTITY_ANIMAL_CHICKEN_SLOT_2 = 47,
    ENTITY_ANIMAL_CHICKEN_SLOT_3 = 48,
    ENTITY_ANIMAL_CHICKEN_SLOT_4 = 49,
    ENTITY_ANIMAL_CHICKEN_SLOT_5 = 50,
    ENTITY_ANIMAL_CHICKEN_SLOT_6 = 51,
    ENTITY_ANIMAL_CHICKEN_SLOT_7 = 52,
    ENTITY_ANIMAL_CHICKEN_SLOT_8 = 53,
    ENTITY_BARN_ANIMAL_SLOT_1 = 54,
    ENTITY_BARN_ANIMAL_SLOT_2 = 55,
    ENTITY_BARN_ANIMAL_SLOT_3 = 56,
    ENTITY_BARN_ANIMAL_SLOT_4 = 57,
    ENTITY_BARN_ANIMAL_SLOT_5 = 58,
    ENTITY_BARN_ANIMAL_SLOT_6 = 59,
    ENTITY_BARN_ANIMAL_SLOT_7 = 60,
    ENTITY_BARN_ANIMAL_SLOT_8 = 61,
    ENTITY_BARN_ANIMAL_SLOT_9 = 62,
    ENTITY_BARN_ANIMAL_SLOT_10 = 63,
    ENTITY_BARN_ANIMAL_SLOT_11 = 64,
    ENTITY_BARN_ANIMAL_SLOT_12 = 65,
    ENTITY_BARN_ANIMAL_SLOT_13 = 66,
    ENTITY_BARN_ANIMAL_SLOT_14 = 67,
    ENTITY_BARN_ANIMAL_SLOT_15 = 68,
    ENTITY_BARN_ANIMAL_SLOT_16 = 69,
    ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_0 = 70,
    ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_1 = 71,
    ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_2 = 72,
    ENTITY_SCRIPT_VISUAL_EFFECT_SLOT_3 = 73,
    ENTITY_BASKET = 74,
    ENTITY_BALL = 75,
    ENTITY_COOP_EGG_SLOT_1 = 76,
    ENTITY_COOP_EGG_SLOT_2 = 77,
    ENTITY_COOP_EGG_SLOT_3 = 78,
    ENTITY_COOP_EGG_SLOT_4 = 79,
    ENTITY_COOP_EGG_SLOT_5 = 80,
    ENTITY_COOP_EGG_SLOT_6 = 81,
    ENTITY_COOP_EGG_SLOT_7 = 82,
    ENTITY_COOP_EGG_SLOT_8 = 83,
    ENTITY_AMBIENT = 84,
    ENTITY_SOUTH_TOWN_ROAMER_1_SLOT_1 = 85,
    ENTITY_SOUTH_TOWN_ROAMER_1_SLOT_2 = 86,
    ENTITY_SOUTH_TOWN_ROAMER_1_SLOT_3 = 87,
    ENTITY_SOUTH_TOWN_ROAMER_2_SLOT_1 = 88,
    ENTITY_SOUTH_TOWN_ROAMER_2_SLOT_2 = 89,
    ENTITY_SOUTH_TOWN_ROAMER_2_SLOT_3 = 90,
    ENTITY_YODEL_RANCH_HOUSE_VISITOR = 91,
    ENTITY_INN_SECOND_FLOOR_VISITOR = 92,
    ENTITY_EVENT_EFFECT_HOST = 93,
    ENTITY_TUTORIAL_PLAYER = 94,
    ENTITY_TUTORIAL_ADULT_ANIMAL_SLOT_1 = 95,
    ENTITY_TUTORIAL_ADULT_ANIMAL_SLOT_2 = 96,
    ENTITY_TUTORIAL_YOUNG_ANIMAL = 97,
    ENTITY_TUTORIAL_EGG_SLOT_1 = 98,
    ENTITY_TUTORIAL_EGG_SLOT_2 = 99,
};

#endif // GUARD_CONSTANTS_ENTITIES_H
