#ifndef GUARD_MFOMT_CONSTANTS_H
#define GUARD_MFOMT_CONSTANTS_H

/* Fixed numeric ID domains used by FoMTScript C callable prototypes.
 *
 * Select REGION_US or REGION_JP before including this header.
 * This table contains MFoMT constants only; its internal conditions describe
 * localization differences between the US and JP releases.
 *
 * Symbolic and numeric forms are byte-identical; these definitions improve
 * readability and never introduce hidden conversion semantics.
 *
 * Symbol names use the official English terminology of the GBA releases for
 * characters, locations, items, tools, animals, festivals, and other game
 * concepts. Japanese romanization is only a documented fallback for a
 * JP-exclusive proper noun that has no official English counterpart; names
 * introduced by later remakes do not replace the terminology of these ROMs.
 *
 * FoMTScript C callable 原型使用的固定数字 ID 域。
 *
 * 引用本文件前必须选择 REGION_US 或 REGION_JP。本表只维护 MFoMT
 * 常量；内部条件仅表达美版与日版本地化差异。
 *
 * 符号形式与数字形式编译出的字节完全一致；这些定义只提高可读性，不引入
 * 隐藏转换语义。
 * 所有 编号和种类枚举 都只是编译期语义域；进入虚拟栈时仍会消除为
 * 同一个整数，不会改变 RIFF/ROM 数据中的宽度、布局或任何字节。
 *
 * 人物、地点、物品、农具、动物、节日及其他游戏概念的符号名，以 GBA 英文版
 * 官方术语为准。日文罗马音只作为“JP 独有且没有官方英文对应名”的明确后备，
 * 后续复刻版采用的新名称不会覆盖本项目四套 ROM 的 GBA 版术语。
 */

/* FoMTScript C consumes these declarations as compile-time type metadata. Native C
 * compilers erase them while retaining every standard typedef, enum, and
 * numeric constant in this header. */
#if !defined(FOMTSCRIPT)
#define script_typed_identity(value_type, wrapper_name)
#define script_var_type(variable_id, value_type)
#define script_return_type_when(callable, parameter_index, parameter_value, value_type)
#define script_return_type_when_callable(value_callable, discriminator_callable, discriminator_value, value_type)
#define script_parameter_type_when(callable, discriminator_parameter_index, discriminator_value, target_parameter_index, value_type)
#endif

#include "constants/animals.h"
#include "constants/animations.h"
#include "constants/articles.h"
#include "constants/blacksmith.h"
#include "constants/calendar.h"
#include "constants/characters.h"
#include "constants/dialogue.h"
#include "constants/display.h"
#include "constants/doors.h"
#include "constants/entities.h"
#include "constants/event_icons.h"
#include "constants/events.h"
#include "constants/family.h"
#include "constants/festivals.h"
#include "constants/field.h"
#include "constants/fishing.h"
#include "constants/food.h"
#include "constants/global.h"
#include "constants/harvest_sprites.h"
#include "constants/heart_events.h"
#include "constants/inventory.h"
#include "constants/letters.h"
#include "constants/link.h"
#include "constants/maps.h"
#include "constants/mines.h"
#include "constants/minigames.h"
#include "constants/name_entry.h"
#include "constants/portraits.h"
#include "constants/products.h"
#include "constants/reference_guide.h"
#include "constants/shops.h"
#include "constants/songs.h"
#include "constants/television.h"
#include "constants/tools.h"
#include "constants/tutorial.h"
#include "constants/upgrades.h"
#include "constants/vars.h"
#include "constants/weather.h"

/* Open signed map-space X coordinate shared by entity placement, map loading,
 * event-camera movement, relative entity offsets, and temporary event icons. X(value) is a typed
 * identity wrapper: it preserves the exact integer and emits no callable or runtime
 * operation. Negative coordinates therefore use ordinary C spelling such as
 * X(-122). The wrappers distinguish coordinate axes without pretending that
 * the open coordinate domain is a finite enum. The callable determines whether
 * the value is an absolute position or a displacement; X/Y only identify axes.
 *
 * 实体定位、地图加载、事件镜头移动、相对实体位移及临时事件图标共用的开放有符号地图空间 X 坐标。
 * X(value) 是带类型的恒等包装：它保留精确整数，不产生 callable
 * 或运行时操作。因此负坐标使用普通 C 写法，例如 X(-122)。该包装可以区分坐标
 * 轴，同时不会把开放坐标域伪装成有限枚举。值是绝对位置还是位移由 callable
 * 决定，X/Y 只标明坐标轴。 */
typedef int MapSpaceX;

/* Open signed map-space Y coordinate paired with MapSpaceX. Y(value) is
 * the corresponding typed identity wrapper and uses the same local-map pixel
 * space without implying a world-map coordinate.
 *
 * 与 MapSpaceX 配套的开放有符号地图空间 Y 坐标。Y(value) 是相应的带类型
 * 恒等包装，使用同一张局部地图的像素空间，不表示世界大地图坐标。 */
typedef int MapSpaceY;
script_typed_identity(MapSpaceX, X);
script_typed_identity(MapSpaceY, Y);

/* Tool experience value for one tool family; emitted as a plain integer.
 *
 * 一类农具的经验值；输出时保持普通整数。
 */
typedef int ItemToolExperienceValue;

/* Number of animals with festival-win records; emitted as a plain integer.
 *
 * 拥有祭典优胜记录的动物数量；输出时保持普通整数。
 */
typedef int FestivalWinningAnimalCount;

/* Values of this type come from mfomt_scripts.h. The ordered script table
 * supplies the actual symbols for the selected ROM target.
 *
 * 此类型的值来自 mfomt_scripts.h；有序脚本表为当前 ROM 目标提供实际符号。 */
typedef int ScriptId;

script_var_type(VAR_SPRING_FESTIVAL_HORSE_RACE_RESULT, FestivalHorseRaceResult);
script_var_type(VAR_FALL_FESTIVAL_HORSE_RACE_RESULT, FestivalHorseRaceResult);
script_var_type(VAR_SEASON, Season);
script_var_type(VAR_DAY, DayOfMonth);
script_var_type(VAR_DAY_OF_WEEK, DayOfWeek);
script_var_type(VAR_PLAYER_BIRTHDAY_DAY, DayOfMonth);
script_var_type(VAR_CHILD_BIRTHDAY_DAY, DayOfMonth);
script_var_type(VAR_WEDDING_DAY, DayOfMonth);
script_var_type(VAR_WEATHER_TODAY, Weather);
script_var_type(VAR_WEATHER_TOMORROW, Weather);
script_var_type(VAR_DAYS_SINCE_PREGNANCY_EVENT, PregnancyDays);
script_var_type(VAR_CHILD_AGE_DAYS, ChildAgeDays);
script_var_type(VAR_CHILD_CAN_WALK, ChildWalkingState);
script_var_type(VAR_DOG_GROWTH_STAGE, AnimalPetGrowthStage);
script_var_type(VAR_HORSE_GROWTH_STAGE, AnimalPetGrowthStage);
script_var_type(VAR_FESTIVAL_MOON_VIEWING_PARTNER_INDEX, FestivalMoonViewingPartner);
script_var_type(VAR_FIREWORKS_FESTIVAL_PARTNER, FestivalFireworksPartner);
script_var_type(VAR_THOMAS_STOCKING_GIFT_SELECTION, ThomasStockingGift);
script_var_type(VAR_ZACK_EMPTY_SHIPPING_BIN_ADVICE_CYCLE, ZackEmptyShippingBinAdvice);

/* Proven two-state fields shared by all four targets. Each field is only
 * written or tested as 0/1, and its native/script lifecycle identifies those
 * values as false/true rather than an ordered count.
 *
 * 四个目标版本共用且已经确认的二态字段。每个字段都只以 0/1 读写，并且其
 * 原生或脚本生命周期可确认二者表示假/真，而不是有序计数。 */
script_var_type(VAR_ANNA_COOKING_LESSONS_ACCEPTED, Bool);
script_var_type(VAR_CHURCH_CONFESSION_USED_TODAY, Bool);
script_var_type(VAR_ENTERED_FARMHOUSE_TODAY, Bool);
script_var_type(VAR_FRISBEE_TOURNAMENT_POWER_BERRY_OBTAINED, Bool);
script_var_type(VAR_GAMECUBE_LINK_ALL_CROPS_SHIPPED_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_FARM_ANIMAL_AFFECTION_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_ALL_FISH_SPECIES_CAUGHT_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_ALL_MINERALS_SHIPPED_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_VILLAGER_FRIENDSHIP_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_FIFTY_YEARS_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_GOLDEN_LUMBER_ON_FARM_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_MOUNTAIN_AND_SEASIDE_COTTAGES_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_MYTHIC_TOOL_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_ONE_MILLION_STEPS_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_TEN_THOUSAND_FISH_CAUGHT_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_UPDATE_IN_PROGRESS, Bool);
script_var_type(VAR_GAMECUBE_LINK_HUNDRED_MILLION_G_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_CHILD_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL, AwlProfileLevel);
script_var_type(VAR_GOLDEN_LUMBER_WAS_ON_FARM_AT_DAY_START, Bool);
script_var_type(VAR_GOTZ_WORK_SUSPENDED, Bool);
script_var_type(VAR_HARVEST_FESTIVAL_CONTRIBUTED_INGREDIENT_ACCEPTED, Bool);
/* Both MFoMT regions store slot 283 in byte 0x2195 bit 5: the reader extracts
 * one bit and the writer masks its input with 1. Ellen's yarn-gift branch
 * uses it as the same clear/non-clear prerequisite seen at FoMT slot 275.
 * No vanilla script writes it. Slot 284 is the adjacent, independently proven
 * two-bit scalar field, but no producer or value semantics are known. These
 * are the verified MFoMT counterparts of FoMT slots 275/276. Slot 283 uses the
 * same conservative blocking-behavior name without claiming a producer or
 * broader event identity; slot 284 deliberately has no FoMTScript C value type.
 *
 * 两个 MFoMT 地区版均将槽 283 存在字节 0x2195 的位 5：读取提取单个位，写入
 * 先与 1 相与。Ellen 的毛线送礼分支将其用作与 FoMT 槽 275 相同的清零／非清零
 * 前置条件。原版脚本没有写入它。槽 284 是相邻且已独立证实的两比特标量字段，
 * 但尚无生产者或数值语义证据。这是 FoMT 槽 275/276 的已验证 MFoMT 对应布局，
 * 槽 283 使用相同的保守阻止行为名称，但不声称其生产者或更广泛的事件身份；
 * 槽 284 有意不绑定 FoMTScript C 值类型。 */
script_var_type(VAR_ELLEN_STOCKING_YARN_SPECIAL_RESPONSE_BLOCKED, Bool);
/* MFoMT slots 86, 94, 96, and 115 are single-bit fields in both regional
 * ROMs. No vanilla event script reads or writes them. Slot 86 is read by two
 * native schedule selectors; when set, each selector returns the null schedule
 * at index zero. Their route-location sets match the complete Stu and May
 * dialogue location dispatches, while the native schedule manager places them
 * in roster-order objects 16 and 5 respectively. This independently proves the
 * conservative behavioral name VAR_STU_AND_MAY_SCHEDULES_DISABLED in both
 * regions. Its producer and story purpose remain unknown; the name deliberately
 * does not assign it to a guessed event. Slots 94, 96, and 115 remain unknown.
 *
 * MFoMT 的槽 86、94、96、115 在两个地区版 ROM 中均为单比特字段。原版事件脚本
 * 没有读写它们。槽 86 会被两个原生日程选择器读取；设为 1 时，两个选择器都返回
 * 索引 0 的空日程。两组路径地点分别与 Stu、May 的完整对话地点分派逐项吻合，
 * 原生日程管理器也分别把它们放入 roster 顺序中的第 16、5 个对象。这些相互独立的
 * 证据足以在两个地区采用保守行为名 VAR_STU_AND_MAY_SCHEDULES_DISABLED。其生产者和
 * 剧情目的仍未知，名称有意不把它归入猜测的事件；槽 94、96、115 继续保持未知。 */
script_var_type(VAR_STU_AND_MAY_SCHEDULES_DISABLED, Bool);
script_var_type(VAR_UNKNOWN_SLOT_094, Bool);
script_var_type(VAR_UNKNOWN_SLOT_096, Bool);
script_var_type(VAR_UNKNOWN_SLOT_115, Bool);
/* MFoMT slots 351 and 352 occupy save byte 0x21A7 bit 3 and bits 4-5 in both
 * regional ROMs. The only direct native reference to the same byte outside
 * the variable accessor cluster extracts bits 1-2 instead; that is the
 * independently named slot 350 shooting-star wish selector. Neither unknown
 * slot has a vanilla event-script consumer. Slot 351 has an exact boolean
 * domain; slot 352 deliberately remains an untyped two-bit value.
 *
 * MFoMT 槽 351、352 在两个地区版 ROM 中分别占用存档字节 0x21A7 的位 3 和
 * 位 4-5。变量访问器代码簇之外唯一直接引用同一字节的原生代码实际提取位 1-2；
 * 那是已独立命名的槽 350 流星愿望选择值。两个未知槽均没有原版事件脚本消费者；
 * 槽 351 具有精确布尔域，槽 352 则有意保持为无类型的两比特值。 */
script_var_type(VAR_UNKNOWN_016, Bool);
/* MFoMT slots 584 through 591 are the reserved tail of the GameCube-link
 * dialogue-pending range. The link-update script maps received milestone IDs
 * 39 through 60 one-to-one onto pending variables 562 through 583; the next
 * eight boolean slots therefore preserve the unused ID positions 61 through
 * 68 before Van's album notification at 592. No retail script reads or writes
 * these reserved positions, so no dialogue meaning is assigned to them.
 *
 * MFoMT 槽 584 至 591 是 GameCube 联动对话待显示区的保留尾段。联动更新脚本
 * 将收到的 milestone ID 39 至 60 一一映射到待显示变量 562 至 583；随后八个
 * 布尔槽因此保留未使用的 ID 位置 61 至 68，592 才是 Van 唱片通知。原版脚本
 * 不读写这些保留位置，故不为其虚构具体对话含义。 */
script_var_type(VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_61, Bool);
script_var_type(VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_62, Bool);
script_var_type(VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_63, Bool);
script_var_type(VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_64, Bool);
script_var_type(VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_65, Bool);
script_var_type(VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_66, Bool);
script_var_type(VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_67, Bool);
script_var_type(VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_68, Bool);
/* Slot 467 is the MFoMT daily-reset counterpart at the same relative festival
 * boundary. Neither regional script set exposes another read or write. Its
 * boolean domain is proven, but its event ownership is not.
 *
 * 槽 467 是 MFoMT 每日重置表中位于相同节日边界的对应槽。两个地区的脚本均未
 * 暴露其他读写点；其布尔取值域已经证实，但所属事件仍未证实。 */
script_var_type(VAR_UNKNOWN_022, Bool);
/* MFoMT slots 482, 484, 486, 488, and 490 are five independent two-bit
 * fields in both regional ROMs. Their getters extract exactly two bits and
 * their setters encode the low two input bits while preserving the surrounding
 * packed byte; the interleaved odd slots 483, 485, 487, 489,
 * and 491 are separate one-bit Winter Thanksgiving gift markers. No vanilla
 * event script reads or writes the five even slots, so neither their value
 * meanings nor their owning systems are established. They deliberately have
 * no FoMTScript C value type: a two-bit width alone does not prove the generic
 * event-lifecycle domain.
 *
 * MFoMT 槽 482、484、486、488、490 在两个地区版中均为五个相互独立的两比特
 * 字段。getter 精确提取两位，setter 编码输入的低两位并保留打包字节中的周围位；交错的奇数槽
 * 483、485、487、489、491 则是独立的冬季感恩节已送礼单比特标记。原版事件脚本
 * 均不读写五个偶数槽，其取值含义和所属系统都尚未证实。因此有意不为它们绑定
 * FoMTScript C 值类型：仅有两比特物理宽度不能证明它们属于通用事件生命周期域。 */
/* Both regions store slots 697 and 705 as single bits. Their event ownership
 * remains unknown; boolean typing does not assign an event meaning.
 *
 * 两个地区的 697、705 均存为单比特。所属事件仍未知，布尔类型绑定不代表
 * 已经确定其事件语义。 */
script_var_type(VAR_UNKNOWN_SLOT_697, Bool);
script_var_type(VAR_UNKNOWN_SLOT_705, Bool);
script_var_type(VAR_FESTIVAL_HORSE_RACE_POWER_BERRY_OBTAINED, Bool);
script_var_type(VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED, Bool);
script_var_type(VAR_ANN_AND_CLIFF_RIVAL_WEDDING_ROUTING_STATE, Bool);
script_var_type(VAR_ANN_CLIFF_WEDDING_ATTENDANCE_DEFERRED, Bool);
script_var_type(VAR_ANN_CLIFF_WEDDING_MISSED, Bool);
script_var_type(VAR_BEEHIVE_HONEY_AVAILABLE, Bool);
script_var_type(VAR_COOKING_FESTIVAL_PLAYER_ENTERED, Bool);
script_var_type(VAR_ELLI_AND_DOCTOR_RIVAL_WEDDING_ROUTING_STATE, Bool);
script_var_type(VAR_ELLI_DOCTOR_WEDDING_ATTENDANCE_DEFERRED, Bool);
script_var_type(VAR_ELLI_DOCTOR_WEDDING_MISSED, Bool);
script_var_type(VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED, Bool);
script_var_type(VAR_GAMECUBE_LINK_BARLEY_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_CARTER_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_ELLEN_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_GOTZ_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_JEFF_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_RICK_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_VAN_ALBUM_UNLOCK_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_VAN_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_VAN_INTRODUCTION_AVAILABLE, Bool);
script_var_type(VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY, Bool);
script_var_type(VAR_HAS_CARPET, Bool);
script_var_type(VAR_HAS_CLOCK, Bool);
script_var_type(VAR_HAS_HORSE, Bool);
script_var_type(VAR_HAS_KITCHEN, Bool);
script_var_type(VAR_HAS_KITCHEN_FRYING_PAN, Bool);
script_var_type(VAR_HAS_KITCHEN_KNIFE, Bool);
script_var_type(VAR_HAS_KITCHEN_MIXER, Bool);
script_var_type(VAR_HAS_KITCHEN_OVEN, Bool);
script_var_type(VAR_HAS_KITCHEN_POT, Bool);
script_var_type(VAR_HAS_KITCHEN_ROLLING_PIN, Bool);
script_var_type(VAR_HAS_KITCHEN_SEASONING_SET, Bool);
script_var_type(VAR_HAS_KITCHEN_WHISK, Bool);
script_var_type(VAR_HAS_LARGE_BED, Bool);
script_var_type(VAR_HAS_MIRROR, Bool);
script_var_type(VAR_HAS_MOUNTAIN_COTTAGE, Bool);
script_var_type(VAR_HAS_MYSTIC_BERRY, Bool);
script_var_type(VAR_HAS_RECORD_PLAYER, Bool);
script_var_type(VAR_HAS_REFRIGERATOR, Bool);
script_var_type(VAR_HAS_SEASIDE_COTTAGE, Bool);
script_var_type(VAR_HAS_SHELF, Bool);
script_var_type(VAR_HAS_STOCKING, Bool);
script_var_type(VAR_HAS_TOWN_COTTAGE, Bool);
script_var_type(VAR_HAS_VASE, Bool);
script_var_type(VAR_JEWEL_OF_TRUTH_FROM_BOOKSHELF_COLLECTED, Bool);
script_var_type(VAR_JEWEL_OF_TRUTH_FROM_CALENDAR_COLLECTED, Bool);
script_var_type(VAR_JEWEL_OF_TRUTH_FROM_DOG_HOUSE_COLLECTED, Bool);
script_var_type(VAR_JEWEL_OF_TRUTH_FROM_HARVEST_GODDESS_MATH_QUIZ_COLLECTED, Bool);
script_var_type(VAR_JEWEL_OF_TRUTH_FROM_REFRIGERATOR_COLLECTED, Bool);
script_var_type(VAR_JEWEL_OF_TRUTH_FROM_FESTIVAL_HORSE_RACE_PRIZE_EXCHANGE_COLLECTED, Bool);
script_var_type(VAR_JEWEL_OF_TRUTH_PURCHASED_FROM_WON, Bool);
script_var_type(VAR_JEWEL_OF_TRUTH_FROM_STREET_LAMP_COLLECTED, Bool);
script_var_type(VAR_JEWEL_OF_TRUTH_FROM_WATER_TANK_COLLECTED, Bool);
script_var_type(VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY, Bool);
script_var_type(VAR_MARY_AND_GRAY_RIVAL_WEDDING_ROUTING_STATE, Bool);
script_var_type(VAR_MARY_GRAY_WEDDING_ATTENDANCE_DEFERRED, Bool);
script_var_type(VAR_MARY_GRAY_WEDDING_MISSED, Bool);
script_var_type(VAR_NEW_YEAR_SUNRISE_SCENE_WRITE_MARKER, Bool);
script_var_type(VAR_POPURI_AND_KAI_RIVAL_WEDDING_ROUTING_STATE, Bool);
script_var_type(VAR_POPURI_KAI_WEDDING_ATTENDANCE_DEFERRED, Bool);
script_var_type(VAR_POPURI_KAI_WEDDING_MISSED, Bool);
script_var_type(VAR_RICK_AND_KAREN_RIVAL_WEDDING_ROUTING_STATE, Bool);
script_var_type(VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_STATE, Bool);
script_var_type(VAR_RICK_KAREN_WEDDING_ATTENDANCE_DEFERRED, Bool);
script_var_type(VAR_RICK_KAREN_WEDDING_MISSED, Bool);
script_var_type(VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED, Bool);
script_var_type(VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED, Bool);
script_var_type(VAR_STARRY_NIGHT_KAREN_INVITATION_HANDLED, Bool);
script_var_type(VAR_STARRY_NIGHT_MARY_INVITATION_HANDLED, Bool);
script_var_type(VAR_STARRY_NIGHT_POPURI_INVITATION_HANDLED, Bool);
script_var_type(VAR_TOLD_BASIL_ABOUT_GRAPE_HARVEST_JOB, Bool);
script_var_type(VAR_TOLD_CARTER_ABOUT_GRAPE_HARVEST_JOB, Bool);
script_var_type(VAR_TOLD_CLIFF_ABOUT_GRAPE_HARVEST_JOB, Bool);
script_var_type(VAR_TOLD_GRAY_ABOUT_GRAPE_HARVEST_JOB, Bool);
script_var_type(VAR_TOLD_JEFF_ABOUT_GRAPE_HARVEST_JOB, Bool);

script_var_type(VAR_RECIPE_LEARNED_FROM_BARLEY, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_BASIL, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_CARTER, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_CHEF, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_DOCTOR, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_DOUG, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_ELLEN, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_GOTZ, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_HARRIS, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_KAI, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_LILLIA, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_MANNA, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_SAIBARA, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_SASHA, Bool);
script_var_type(VAR_RECIPE_LEARNED_FROM_ZACK, Bool);

script_var_type(VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ANNA_COOKING_LESSON_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ANN_CLIFF_WEDDING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_BARLEY_FOAL_OFFER_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_BASIL_LETTER_ADVICE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_COLLECT_POWER_BERRY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DUKE_AND_MANNA_MISSING_JUICE_ARGUMENT_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ELLEN_KNITS_STOCKING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_FESTIVAL_DAY_ANNOUNCEMENT_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_HARVEST_GODDESS_TEN_OFFERINGS_MATCHMAKING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_RETURN_GREETING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_MANNA_FLATTERS_JEFF_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_MARY_GRAY_WEDDING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_NEW_YEAR_SUNRISE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_POPURI_KAI_WEDDING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_KAREN_WEDDING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_SHOOTING_STAR_WISH_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_VAN_INTRODUCTION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_APPLE_CHALLENGE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_INTRODUCTION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_VASE_PURCHASE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_PLAYER_BIRTHDAY_SEASON, Season);
script_var_type(VAR_CHILD_BIRTHDAY_SEASON, Season);
script_var_type(VAR_WEDDING_SEASON, Season);
script_var_type(VAR_STOCKING_ARTICLE_ID, ItemArticleId);
script_var_type(VAR_COOKING_FESTIVAL_PLAYER_DISH_FOOD_ID, ItemFoodId);
script_var_type(VAR_KAPPA_JEWEL_EXCHANGE_STATE, EventLifecycleState);
script_var_type(VAR_HARVEST_GODDESS_CHOSEN_AS_FAVORITE_VALUE, HiddenMarriageCandidatePreference);
script_var_type(VAR_HAS_BATHROOM, Bool);
script_var_type(VAR_CLIFF_WINERY_EMPLOYMENT_STATUS, CliffWineryEmploymentStatus);
script_var_type(VAR_THOMAS_RANDOM_ITEM_REQUESTED_ITEM_INDEX, ThomasRandomItemRequestItem);
script_var_type(VAR_GOLDEN_LUMBER_ANGER_DIALOGUE_VARIANT_STATE, GoldenLumberAngerDialoguePhase);
script_var_type(VAR_FESTIVAL_STARRY_NIGHT_HOST_INDEX, FestivalStarryNightHost);
script_var_type(VAR_CHICKEN_FESTIVAL_RESULT, FestivalContestResult);
script_var_type(VAR_FRISBEE_TOURNAMENT_RESULT, FestivalContestResult);
script_var_type(VAR_SHEEP_FESTIVAL_RESULT, FestivalContestResult);
script_var_type(VAR_HARVEST_FESTIVAL_SESSION_PHASE, FestivalHarvestSessionPhase);
script_var_type(VAR_COOKING_FESTIVAL_PLAYER_DISH_RATING, FestivalCookingDishRating);
script_var_type(VAR_THOMAS_RANDOM_ITEM_REQUEST_CHOICE, ThomasRandomItemRequestChoice);
script_var_type(VAR_BASIL_LETTER_ADVICE_CHOICE, BasilLetterAdviceChoice);
script_var_type(VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE, DougDukeArgumentChoice);
script_var_type(VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE, HarrisAjaLetterAdviceChoice);
script_var_type(VAR_FARMHOUSE_UPGRADE_LEVEL, FarmhouseUpgradeLevel);
script_var_type(VAR_RUCKSACK_UPGRADE_LEVEL, RucksackUpgradeLevel);
script_var_type(VAR_COOP_UPGRADE_LEVEL, FarmBuildingUpgradeLevel);
script_var_type(VAR_BARN_UPGRADE_LEVEL, FarmBuildingUpgradeLevel);
script_var_type(VAR_CHICKEN_FESTIVAL_ACTIVE, FestivalActivityPhase);
script_var_type(VAR_COOKING_FESTIVAL_ACTIVE, FestivalActivityPhase);
script_var_type(VAR_COOKING_FESTIVAL_COMPLETED, FestivalActivityPhase);
script_var_type(VAR_FALL_FESTIVAL_HORSE_RACE_FESTIVAL_ACTIVE, FestivalActivityPhase);
script_var_type(VAR_FIREWORKS_FESTIVAL_ACTIVE, FestivalActivityPhase);
script_var_type(VAR_HARVEST_FESTIVAL_ACTIVE, FestivalActivityPhase);
script_var_type(VAR_MUSIC_FESTIVAL_ACTIVE, FestivalActivityPhase);
script_var_type(VAR_SHEEP_FESTIVAL_ACTIVE, FestivalActivityPhase);
script_var_type(VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE, EventLifecycleState);
script_var_type(VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE, EventLifecycleState);
script_var_type(VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE, EventLifecycleState);
script_var_type(VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE, EventLifecycleState);
script_var_type(VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE, EventLifecycleState);
script_var_type(VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE, EventLifecycleState);
script_var_type(VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE, EventLifecycleState);
script_var_type(VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE, EventLifecycleState);
script_var_type(VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_STATE, EventLifecycleState);
script_var_type(VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE, EventLifecycleState);
script_var_type(VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_STATE, EventLifecycleState);
script_var_type(VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_STATE, EventLifecycleState);
script_var_type(VAR_HARVEST_GODDESS_TEN_OFFERINGS_POWER_BERRY_STATE, EventLifecycleState);
script_var_type(VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE, EventLifecycleState);
script_var_type(VAR_JEWELS_OF_TRUTH_REWARD_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_FIRST_CUCUMBER_OFFERING_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_MYSTIC_BERRY_REWARD_STATE, EventLifecycleState);
script_var_type(VAR_MARY_GRAY_RIVAL_EVENT_1_STATE, EventLifecycleState);
script_var_type(VAR_MARY_GRAY_RIVAL_EVENT_2_STATE, EventLifecycleState);
script_var_type(VAR_MARY_GRAY_RIVAL_EVENT_3_STATE, EventLifecycleState);
script_var_type(VAR_MARY_GRAY_RIVAL_EVENT_4_STATE, EventLifecycleState);
script_var_type(VAR_POPURI_KAI_RIVAL_EVENT_1_STATE, EventLifecycleState);
script_var_type(VAR_POPURI_KAI_RIVAL_EVENT_2_STATE, EventLifecycleState);
script_var_type(VAR_POPURI_KAI_RIVAL_EVENT_3_STATE, EventLifecycleState);
script_var_type(VAR_POPURI_KAI_RIVAL_EVENT_4_STATE, EventLifecycleState);
script_var_type(VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_STATE, EventLifecycleState);
script_var_type(VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_STATE, EventLifecycleState);
script_var_type(VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_KAREN_RIVAL_EVENT_1_STATE, EventLifecycleState);
script_var_type(VAR_RICK_KAREN_RIVAL_EVENT_2_STATE, EventLifecycleState);
script_var_type(VAR_RICK_KAREN_RIVAL_EVENT_3_STATE, EventLifecycleState);
script_var_type(VAR_RICK_KAREN_RIVAL_EVENT_4_STATE, EventLifecycleState);
script_var_type(VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE, EventLifecycleState);
script_var_type(VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE, EventLifecycleState);

script_var_type(VAR_COOKING_FESTIVAL_DISH_CATEGORY, FestivalCookingDishCategory);
script_var_type(VAR_COW_FESTIVAL_RESULT, FestivalContestResult);
script_var_type(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_GOURMET, EventLifecycleState);
script_var_type(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_KAI, EventLifecycleState);
script_var_type(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_WON, EventLifecycleState);
script_var_type(VAR_COW_FESTIVAL_ACTIVE, FestivalActivityPhase);
script_var_type(VAR_FRISBEE_TOURNAMENT_SESSION_STATE, FestivalActivityPhase);
script_var_type(VAR_FESTIVAL_HORSE_RACE_FESTIVAL_SESSION_STATE, FestivalActivityPhase);
script_var_type(VAR_CLIFF_ANNIVERSARY_MORNING_REMINDER_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_1_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_FAMILY_EVENT_CHILD_STAGE_2_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_ANNIVERSARY_MORNING_REMINDER_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_1_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_FAMILY_EVENT_CHILD_STAGE_2_STATE, EventLifecycleState);
script_var_type(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_1_STATE, EventLifecycleState);
script_var_type(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_2_STATE, EventLifecycleState);
script_var_type(VAR_GOURMET_FAMILY_EVENT_CHILD_STAGE_3_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_ANNIVERSARY_MORNING_REMINDER_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_1_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_FAMILY_EVENT_CHILD_STAGE_2_STATE, EventLifecycleState);
script_var_type(VAR_KAI_ANNIVERSARY_MORNING_REMINDER_STATE, EventLifecycleState);
script_var_type(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_1_STATE, EventLifecycleState);
script_var_type(VAR_KAI_FAMILY_EVENT_CHILD_STAGE_2_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_1_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_2_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_FAMILY_EVENT_CHILD_STAGE_3_STATE, EventLifecycleState);
script_var_type(VAR_RICK_ANNIVERSARY_MORNING_REMINDER_STATE, EventLifecycleState);
script_var_type(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_1_STATE, EventLifecycleState);
script_var_type(VAR_RICK_FAMILY_EVENT_CHILD_STAGE_2_STATE, EventLifecycleState);
script_var_type(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_CLIFF, EventLifecycleState);
script_var_type(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_DOCTOR, EventLifecycleState);
script_var_type(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_GRAY, EventLifecycleState);
script_var_type(VAR_THANKSGIVING_GIFT_INTERACTION_STATE_WITH_RICK, EventLifecycleState);
script_var_type(VAR_WON_FAMILY_EVENT_CHILD_STAGE_1_STATE, EventLifecycleState);
script_var_type(VAR_WON_FAMILY_EVENT_CHILD_STAGE_2_STATE, EventLifecycleState);
script_var_type(VAR_WON_FAMILY_EVENT_CHILD_STAGE_3_STATE, EventLifecycleState);
script_var_type(VAR_ANN_INTRODUCTION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_ANNIVERSARY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_BLACK_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_BLUE_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_CHILDBIRTH_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_CHILD_INJURY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_NICKNAME_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_PREGNANCY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_PROPOSAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_PURPLE_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_CLIFF_YELLOW_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_ANNIVERSARY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_BLACK_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_BLUE_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_CHILDBIRTH_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_CHILD_INJURY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_NICKNAME_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_PREGNANCY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_PROPOSAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_PURPLE_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_YELLOW_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_ELLI_INTRODUCTION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GOURMET_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GOURMET_CHILDBIRTH_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GOURMET_CHILD_INJURY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GOURMET_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GOURMET_PREGNANCY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GOURMET_PROPOSAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_ANNIVERSARY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_BLACK_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_BLUE_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_CHILDBIRTH_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_CHILD_INJURY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_NICKNAME_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_PREGNANCY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_PROPOSAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_PURPLE_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_GRAY_YELLOW_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_ANNIVERSARY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_BLACK_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_BLUE_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_CHILDBIRTH_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_CHILD_INJURY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_NICKNAME_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_PREGNANCY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_PROPOSAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_PURPLE_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAI_YELLOW_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_CHILDBIRTH_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_CHILD_INJURY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_PREGNANCY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_PROPOSAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_KAREN_INTRODUCTION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_MARY_INTRODUCTION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_POPURI_INTRODUCTION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_ANNIVERSARY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_BLACK_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_BLUE_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_CHILDBIRTH_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_CHILD_INJURY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_NICKNAME_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_PREGNANCY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_PROPOSAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_PURPLE_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_RICK_YELLOW_HEART_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_ANN_HOUSEHOLD_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_CLIFF_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_DOCTOR_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_ELLI_HOUSEHOLD_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_GRAY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_KAREN_HOUSEHOLD_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_KAI_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_MARY_HOUSEHOLD_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_POPURI_HOUSEHOLD_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_STARRY_NIGHT_RICK_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_ANNIVERSARY_AND_BIRTHDAY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_CHILDBIRTH_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_CHILD_INJURY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_PREGNANCY_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_PROPOSAL_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE, EventLifecycleState);
script_var_type(VAR_DOCTOR_BLACK_HEART_EVENT_CHOICE, DoctorBlackHeartResponse);
script_var_type(VAR_DOCTOR_YELLOW_HEART_EVENT_CHOICE, DoctorYellowHeartResponse);
script_var_type(VAR_GRAY_PURPLE_HEART_EVENT_CHOICE, GrayPurpleHeartResponse);
script_var_type(VAR_GRAY_YELLOW_HEART_EVENT_CHOICE, GrayYellowHeartResponse);
script_var_type(VAR_KAI_YELLOW_HEART_EVENT_CHOICE, KaiYellowHeartResponse);
script_var_type(VAR_CLIFF_YELLOW_HEART_EVENT_CHOICE, CliffYellowHeartDougFollowupState);
script_var_type(VAR_KAI_PURPLE_HEART_EVENT_CHOICE, KaiPurpleHeartChoice);
script_var_type(VAR_RICK_BLACK_HEART_EVENT_CHOICE, RickBlackHeartResponse);
script_var_type(VAR_RICK_BLUE_HEART_EVENT_CHOICE, RickBlueHeartResponse);
script_var_type(VAR_RICK_PURPLE_HEART_EVENT_CHOICE, RickPurpleHeartResponse);
script_var_type(VAR_ALL_SEVEN_RINGS_COMPLETION_STATE, Bool);
script_var_type(VAR_GOURMET_DINNER_VISIT_OCCURRED_THIS_MONTH, Bool);
script_var_type(VAR_GOURMET_LUNCH_VISIT_OCCURRED_THIS_MONTH, Bool);
script_var_type(VAR_HUNDRED_QUESTION_QUIZ_SCORE_REWARD_RECEIVED, Bool);
script_var_type(VAR_KAPPA_MARRIAGE_BLESSING_RECEIVED, Bool);
script_var_type(VAR_WON_APPLE_SHUFFLE_GAME_INTRODUCED, Bool);
script_var_type(VAR_ANNIVERSARY_RING_OBTAINED, Bool);
script_var_type(VAR_BIRTHDAY_RING_OBTAINED, Bool);
script_var_type(VAR_COOKED_EVERY_RECIPE_ACHIEVEMENT_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_BARLEY_LAND_TURTLE_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_BASIL_TARTAN_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_CARTER_STRANGE_FOREST_CREATURE_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_DOUG_GRIFFIN_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_HARRIS_MURREY_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_JEFF_CODY_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_LILLIA_CHIHUAHUA_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_MAY_MOVING_TEDDY_BEAR_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_LOU_OR_RUBY_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_LOU_OR_RUBY_INTRODUCTION_AVAILABLE, Bool);
script_var_type(VAR_GAMECUBE_LINK_SASHA_HUGH_TRACK_RECORD_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_STU_VALLEY_LIZARD_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_TEN_CHICKEN_FESTIVAL_WINS_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_TEN_COW_FESTIVAL_WINS_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_TEN_FRISBEE_WINS_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_TEN_FESTIVAL_HORSE_RACE_WINS_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_TEN_SHEEP_FESTIVAL_WINS_MILESTONE_RECORDED, Bool);
script_var_type(VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GAMECUBE_LINK_ZACK_TAKAKURA_DIALOGUE_PENDING, Bool);
script_var_type(VAR_GIRLS_SLEEP_OVER_EVENT_COMPLETED, Bool);
script_var_type(VAR_HARVEST_GODDESS_NUMBER_GUESSING_100_WIN_ACHIEVEMENT_RECORDED, Bool);
script_var_type(VAR_HARVEST_GODDESS_ROCK_PAPER_SCISSORS_100_WIN_ACHIEVEMENT_RECORDED, Bool);
script_var_type(VAR_MAILBOX_RING_OBTAINED, Bool);
script_var_type(VAR_SAVED_ONE_BILLION_G_ACHIEVEMENT_RECORDED, Bool);
script_var_type(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN, Bool);
script_var_type(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI, Bool);
script_var_type(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_KAREN, Bool);
script_var_type(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_MARY, Bool);
script_var_type(VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_POPURI, Bool);
script_var_type(VAR_STARRY_NIGHT_CLIFF_INVITATION_HANDLED, Bool);
script_var_type(VAR_STARRY_NIGHT_DOCTOR_INVITATION_HANDLED, Bool);
script_var_type(VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED, Bool);
script_var_type(VAR_STARRY_NIGHT_KAI_INVITATION_HANDLED, Bool);
script_var_type(VAR_STARRY_NIGHT_RICK_INVITATION_HANDLED, Bool);
script_var_type(VAR_STARRY_NIGHT_RING_OBTAINED, Bool);
script_var_type(VAR_TEN_MILLION_STEPS_RING_OBTAINED, Bool);
script_var_type(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_CLIFF, Bool);
script_var_type(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_DOCTOR, Bool);
script_var_type(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_GOURMET, Bool);
script_var_type(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_GRAY, Bool);
script_var_type(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_KAI, Bool);
script_var_type(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_RICK, Bool);
script_var_type(VAR_THANKSGIVING_GIFT_EXCHANGED_WITH_WON, Bool);
script_var_type(VAR_TV_AARON_CHANGES_COMPLETED, Bool);
script_var_type(VAR_TV_CARD_COLLECTOR_CHISATO_COMPLETED, Bool);
script_var_type(VAR_TV_FAIRY_AND_ME_HER_STORY_COMPLETED, Bool);
script_var_type(VAR_TV_FAIRY_AND_ME_HIS_STORY_COMPLETED, Bool);
script_var_type(VAR_TV_MECHABOT_GENESIS_COMPLETED, Bool);
script_var_type(VAR_TV_MECHABOT_ULTROR_COMPLETED, Bool);
script_var_type(VAR_TV_MY_DEAR_PRINCESS_COMPLETED, Bool);
script_var_type(VAR_TV_STAR_LILY_BANDIT_GIRL_COMPLETED, Bool);
script_var_type(VAR_TV_ST_EMERALD_ACADEMY_COMPLETED, Bool);
script_var_type(VAR_WEDDING_RING_OBTAINED, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ANN, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_CLIFF, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_DOCTOR, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ELLI, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GOURMET, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GRAY, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAI, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAREN, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_MARY, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_POPURI, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_RICK, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_WON, Bool);
script_var_type(VAR_WINTER_THANKSGIVING_RING_OBTAINED, Bool);
script_var_type(VAR_WON_PURPLE_HEART_APPLE_MIXUP_EVENT_COMPLETED, Bool);
script_var_type(VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED, Bool);

/* Unknown multi-bit slots intentionally have no script_var_type binding. A
 * comparison with one lifecycle constant in the global event-exclusion guard
 * proves only that one tested numeric value, not that the slot implements the
 * complete EventLifecycleState contract. Keeping raw numbers prevents a
 * plausible-looking but unproven state name from being emitted.
 *
 * 未知的多比特槽有意不绑定 script_var_type。全局事件互斥条件中与某一个生命
 * 周期常量的比较，只能证明被比较的那个数值，不能证明该槽实现了完整的
 * EventLifecycleState 契约。保留裸数字可避免反编译输出看似合理但未经
 * 证实的状态名。 */

script_var_type(VAR_RICK_MARRIAGE_STATE, MarriageState);
script_var_type(VAR_KAI_MARRIAGE_STATE, MarriageState);
script_var_type(VAR_CLIFF_MARRIAGE_STATE, MarriageState);
script_var_type(VAR_GRAY_MARRIAGE_STATE, MarriageState);
script_var_type(VAR_DOCTOR_MARRIAGE_STATE, MarriageState);
script_var_type(VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE, MarriageState);
script_var_type(VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE, MarriageState);
script_var_type(VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE, MarriageState);
script_var_type(VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE, MarriageState);
script_var_type(VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE, MarriageState);

script_var_type(VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_SHELF_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_CARPET_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_POT_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_MIXER_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_WHISK_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_OVEN_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE, TVShoppingDeliveryState);
script_var_type(VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE, ThomasRandomItemRequestDeliveryState);

script_var_type(VAR_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE, FestivalInvitationState);
script_var_type(VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE, FestivalInvitationState);
script_var_type(VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE, FestivalInvitationState);
script_var_type(VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE, FestivalInvitationState);
script_var_type(VAR_COW_FESTIVAL_INVITATION_EVENT_STATE, FestivalInvitationState);
script_var_type(VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE, FestivalInvitationState);
script_var_type(VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE, FestivalInvitationState);
script_var_type(VAR_FALL_FESTIVAL_HORSE_RACE_INVITATION_EVENT_STATE, FestivalInvitationState);
script_var_type(VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE, FestivalInvitationState);
script_var_type(VAR_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED, FestivalEntrySelection);
script_var_type(VAR_FALL_FESTIVAL_HORSE_RACE_PLAYER_ENTRY_SELECTED, FestivalEntrySelection);
script_var_type(VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED, FestivalEntrySelection);
script_var_type(VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED, FestivalEntrySelection);
script_var_type(VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED, FestivalEntrySelection);

script_var_type(VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE, AchievementEventState);
script_var_type(VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE, AchievementEventState);

script_var_type(VAR_POPURI_COOKING_REQUEST_STATE, GirlsCookingRequestState);
script_var_type(VAR_ANN_COOKING_REQUEST_STATE, GirlsCookingRequestState);
script_var_type(VAR_ELLI_COOKING_REQUEST_STATE, GirlsCookingRequestState);
script_var_type(VAR_KAREN_COOKING_REQUEST_STATE, GirlsCookingRequestState);
script_var_type(VAR_MARY_COOKING_REQUEST_STATE, GirlsCookingRequestState);

/* GetAnimalGrowthStage has a species-dependent result domain. These metadata
 * declarations affect only decompiler symbol selection; they compile to no
 * bytecode and leave the callable's physical integer result unchanged.
 *
 * GetAnimalGrowthStage 的返回域取决于动物类别。以下元数据只控制反编译时
 * 选择的符号类型，不生成任何字节码，也不改变 callable 的物理整数返回值。 */
script_return_type_when(GetAnimalGrowthStage, 0, ANIMAL_KIND_HORSE, AnimalPetGrowthStage);
script_return_type_when(GetAnimalGrowthStage, 0, ANIMAL_KIND_COW, AnimalCowGrowthStage);
script_return_type_when(GetAnimalGrowthStage, 0, ANIMAL_KIND_SHEEP, AnimalSheepGrowthStage);
script_return_type_when(GetAnimalGrowthStage, 0, ANIMAL_KIND_CHICKEN, AnimalChickenGrowthStage);
script_return_type_when(GetAnimalGrowthStage, 0, ANIMAL_KIND_DOG, AnimalPetGrowthStage);

/* GetPresentedItemId reads the player actor's captured presentation-ID cache.
 * The native producer writes that cache only for FOOD and ARTICLE; inside a
 * branch proven to be either kind, the saved result uses the corresponding
 * complete ID domain. Other presented kinds deliberately remain integer-valued:
 * their HeldItem storage is not proof that this separate cache contains an ID.
 *
 * GetPresentedItemId 读取玩家角色捕获的“提交物品 ID”缓存。原生生产者只在
 * FOOD 与 ARTICLE 流程中写入该缓存；在已证实为这两类之一的分支中，其保存
 * 结果分别使用对应的完整 ID 域。其他提交类别故意保持整数：HeldItem 自身的
 * 存储布局不能证明这项独立缓存中也保存了相应 ID。 */
script_return_type_when_callable(GetPresentedItemId, GetPresentedItemKind, HELD_ITEM_KIND_FOOD, ItemFoodId);
script_return_type_when_callable(GetPresentedItemId, GetPresentedItemKind, HELD_ITEM_KIND_ARTICLE, ItemArticleId);

/* OpenNameEntry's target index is interpreted by the selected naming mode.
 * Cow and sheep names address the shared barn-animal slots, chicken names
 * address the separate chicken slots, and the horse, child, and spouse modes
 * select their proven single vanilla target.
 * These declarations affect decompiler symbol selection only.
 *
 * OpenNameEntry 的目标索引由所选命名模式决定。牛、羊名称使用共用的大动物
 * 槽位，鸡名称使用独立的鸡槽位；马、孩子与配偶模式选择其已证实的原版唯一
 * 目标。以下声明仅影响反编译器选择符号。 */
script_parameter_type_when(OpenNameEntry, 0, NAME_ENTRY_HORSE, 1, SingletonNameEntrySlot);
script_parameter_type_when(OpenNameEntry, 0, NAME_ENTRY_COW, 1, AnimalSlotIndex);
script_parameter_type_when(OpenNameEntry, 0, NAME_ENTRY_SHEEP, 1, AnimalSlotIndex);
script_parameter_type_when(OpenNameEntry, 0, NAME_ENTRY_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(OpenNameEntry, 0, NAME_ENTRY_CHILD, 1, SingletonNameEntrySlot);
script_parameter_type_when(OpenNameEntry, 0, NAME_ENTRY_SPOUSE_NICKNAME, 1, SingletonNameEntrySlot);

/* The shared livestock handlers use a family-local index. Chicken records
 * occupy the eight-slot coop domain; cow and sheep records occupy the shared
 * sixteen-slot barn domain. The static declarations retain the barn domain as
 * their conservative default, while these metadata bindings recover chicken
 * slot symbols whenever the discriminator proves that family. Contest-entry
 * selectors use their separate FESTIVAL_ANIMAL_* discriminator order.
 *
 * 共用家畜处理函数使用类别内部索引。鸡记录属于八槽鸡舍域，牛羊记录属于共用
 * 的十六槽畜舍域。静态声明以畜舍域作为保守默认值；当判别参数能够证明类别为
 * 鸡时，以下元数据恢复鸡槽位符号。祭典参赛选择器使用另一套
 * FESTIVAL_ANIMAL_* 判别顺序。 */
script_parameter_type_when(DoesAnimalExist, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(SetTextVariableToAnimalName, 1, ANIMAL_KIND_CHICKEN, 2, AnimalChickenSlotIndex);
script_parameter_type_when(WasAnimalSpokenToToday, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(MarkAnimalSpokenTo, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(AddAnimalAffection, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(IsAnimalUnhappy, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(IsAnimalSick, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(IsAnimalPregnant, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(GetAnimalHealthyPregnancyDays, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(GetAnimalAge, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(GetAnimalAffection, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(GetAnimalGrowthStage, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(SetContestAnimal, 0, ANIMAL_KIND_CHICKEN, 1, AnimalChickenSlotIndex);
script_parameter_type_when(DoesAnimalExist, 0, ANIMAL_KIND_HORSE, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(DoesAnimalExist, 0, ANIMAL_KIND_DOG, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(WasAnimalSpokenToToday, 0, ANIMAL_KIND_HORSE, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(WasAnimalSpokenToToday, 0, ANIMAL_KIND_DOG, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(MarkAnimalSpokenTo, 0, ANIMAL_KIND_HORSE, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(MarkAnimalSpokenTo, 0, ANIMAL_KIND_DOG, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(SetTextVariableToAnimalName, 1, ANIMAL_KIND_HORSE, 2, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(SetTextVariableToAnimalName, 1, ANIMAL_KIND_DOG, 2, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(AddAnimalAffection, 0, ANIMAL_KIND_HORSE, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(AddAnimalAffection, 0, ANIMAL_KIND_DOG, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(IsAnimalUnhappy, 0, ANIMAL_KIND_HORSE, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(IsAnimalUnhappy, 0, ANIMAL_KIND_DOG, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(IsAnimalSick, 0, ANIMAL_KIND_HORSE, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(IsAnimalSick, 0, ANIMAL_KIND_DOG, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(IsAnimalPregnant, 0, ANIMAL_KIND_HORSE, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(IsAnimalPregnant, 0, ANIMAL_KIND_DOG, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(GetAnimalHealthyPregnancyDays, 0, ANIMAL_KIND_HORSE, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(GetAnimalHealthyPregnancyDays, 0, ANIMAL_KIND_DOG, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(GetAnimalAge, 0, ANIMAL_KIND_HORSE, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(GetAnimalAge, 0, ANIMAL_KIND_DOG, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(GetAnimalAffection, 0, ANIMAL_KIND_HORSE, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(GetAnimalAffection, 0, ANIMAL_KIND_DOG, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(GetAnimalGrowthStage, 0, ANIMAL_KIND_HORSE, 1, AnimalIgnoredPetIndexArgument);
script_parameter_type_when(GetAnimalGrowthStage, 0, ANIMAL_KIND_DOG, 1, AnimalIgnoredPetIndexArgument);
script_return_type_when(GetContestAnimalIndex, 0, ANIMAL_KIND_CHICKEN, AnimalChickenSlotIndex);
script_return_type_when(SelectFestivalAnimal, 0, FESTIVAL_ANIMAL_CHICKEN, AnimalChickenSlotIndex);

#if !defined(FOMTSCRIPT)
#undef script_typed_identity
#undef script_var_type
#undef script_return_type_when
#undef script_return_type_when_callable
#undef script_parameter_type_when
#endif

#endif // GUARD_MFOMT_CONSTANTS_H
