#ifndef GUARD_MFOMT_CONSTANTS_LINK_H
#define GUARD_MFOMT_CONSTANTS_LINK_H

/* Terminal results returned by the Game Boy Advance/GameCube communication
 * task. The FoMT-US native state machine establishes these values directly:
 * 0 follows the "Communication complete" path; 1 is the shared unsuccessful
 * or canceled path; 2 is emitted for the incompatible-save-data path whose
 * message says the two games' data do not work together; 3 is the VM wrapper's
 * fallback when no completed communication task is available. FoMT-JP and
 * both MFoMT ROMs use structurally equivalent wrappers and state machines.
 *
 * GBA/GameCube 通信任务返回的终态结果。FoMT-US 原生状态机可直接确认：
 * 0 走“通信完成”路径；1 是共用的未成功或取消路径；2 用于存档数据
 * 不兼容路径，对应“两个游戏的数据无法配合”的提示；3 是没有可用的
 * 已结束通信任务时，VM 包装层使用的后备值。FoMT-JP 及 MFoMT 两版的
 * 包装层与状态机结构等价。 */
enum GameCubeLinkResult
{
    GAMECUBE_LINK_RESULT_SUCCESS = 0,
    GAMECUBE_LINK_RESULT_CANCELED_OR_FAILED = 1,
    GAMECUBE_LINK_RESULT_INCOMPATIBLE_SAVE_DATA = 2,
    GAMECUBE_LINK_RESULT_UNAVAILABLE = 3,
};

/* Complete A Wonderful Life character-profile progress domain shared by all
 * four targets. Each received profile-progress milestone increments the
 * corresponding field while its value is at most LEVEL_2, so the persistent
 * range is 0-3. The bookshelf menu treats only zero as unavailable and opens
 * the character's reference page for levels 1-3. The numbered unlocked tiers
 * are intentional: scripts prove their order and bounds, but do not expose
 * distinct official English labels for the three page-content levels.
 *
 * 四个目标版本共用的《A Wonderful Life》人物资料进度完整取值域。收到对应的
 * 资料进度里程碑时，只要当前值不高于 LEVEL_2，脚本就会将字段加一，因此持久
 * 范围为 0-3。书架菜单只把 0 视为不可用，等级 1-3 均会打开对应人物资料页。
 * 三个已解锁等级有意保留编号：脚本能够证明其顺序和边界，但没有提供三档页面
 * 内容各自的官方英文名称。 */
enum AwlProfileLevel
{
    AWL_PROFILE_LOCKED = 0,
    AWL_PROFILE_LEVEL_1 = 1,
    AWL_PROFILE_LEVEL_2 = 2,
    AWL_PROFILE_LEVEL_3 = 3,
};

/* Complete local GBA-to-GameCube milestone bit domain. The shipped FoMT
 * dispatcher enumerates slots 0-21; MFoMT extends the same physical domain
 * through slot 27. Slots 0-9 are proven by their sole dialogue writers and
 * consumers. Slots 10-26 are paired directly with named completion predicates
 * and persistent "milestone recorded" variables in both regions; slot 27 is
 * the MFoMT-only ten-cooking-festival-wins record handled by Thomas.
 *
 * 完整的 GBA→GameCube 本地里程碑位域。FoMT 原版派发脚本枚举 0-21；
 * MFoMT 把相同物理域扩展到 27。槽 0-9 由其唯一的对话写入者和消费者确认；
 * 10-26 在两个地区版本中都直接与具名完成条件及持久化“已记录里程碑”变量配对；
 * 27 是 MFoMT 独有、由 Thomas 处理的料理节十胜记录。
 */
enum LocalLinkMilestoneId
{
    LOCAL_LINK_MILESTONE_VAN_ALBUM_PROGRESS = 0,
    LOCAL_LINK_MILESTONE_LOU_OR_RUBY_RECIPE_PROGRESS = 1,
    LOCAL_LINK_MILESTONE_DOCTOR_FORGET_ME_NOT_VALLEY_DIALOGUE = 2,
    LOCAL_LINK_MILESTONE_MANNA_AJA_UPDATE_DIALOGUE = 3,
    LOCAL_LINK_MILESTONE_LILLIA_ROD_LETTER_DIALOGUE = 4,
    LOCAL_LINK_MILESTONE_ZACK_FISHING_ROD_DIALOGUE = 5,
    LOCAL_LINK_MILESTONE_THOMAS_KANO_DIALOGUE = 6,
    LOCAL_LINK_MILESTONE_GOTZ_LOUIS_DIALOGUE = 7,
    LOCAL_LINK_MILESTONE_MAY_JOANNA_PHONE_UPDATE_DIALOGUE = 8,
    LOCAL_LINK_MILESTONE_DOUG_GOURMET_DIALOGUE = 9,
    LOCAL_LINK_MILESTONE_HUNDRED_MILLION_G = 10,
    LOCAL_LINK_MILESTONE_VILLAGER_FRIENDSHIP = 11,
    LOCAL_LINK_MILESTONE_ALL_CROPS_SHIPPED = 12,
    LOCAL_LINK_MILESTONE_FARM_ANIMAL_AFFECTION = 13,
    LOCAL_LINK_MILESTONE_ALL_MINERALS_SHIPPED = 14,
    LOCAL_LINK_MILESTONE_ALL_FISH_SPECIES_CAUGHT = 15,
    LOCAL_LINK_MILESTONE_ONE_MILLION_STEPS = 16,
    LOCAL_LINK_MILESTONE_FIFTY_YEARS_PLAYED = 17,
    LOCAL_LINK_MILESTONE_TEN_THOUSAND_FISH_CAUGHT = 18,
    LOCAL_LINK_MILESTONE_GOLDEN_LUMBER_ON_FARM = 19,
    LOCAL_LINK_MILESTONE_MOUNTAIN_AND_SEASIDE_COTTAGES_BUILT = 20,
    LOCAL_LINK_MILESTONE_MYTHIC_TOOL_OBTAINED = 21,
    LOCAL_LINK_MILESTONE_TEN_FRISBEE_TOURNAMENT_WINS = 22,
    LOCAL_LINK_MILESTONE_TEN_FESTIVAL_HORSE_RACE_WINS = 23,
    LOCAL_LINK_MILESTONE_TEN_CHICKEN_FESTIVAL_WINS = 24,
    LOCAL_LINK_MILESTONE_TEN_COW_FESTIVAL_WINS = 25,
    LOCAL_LINK_MILESTONE_TEN_SHEEP_FESTIVAL_WINS = 26,
    LOCAL_LINK_MILESTONE_TEN_COOKING_FESTIVAL_WINS = 27,
};

/* Complete GameCube-to-GBA received-milestone bit domain. The four shipped
 * dispatchers prove slots 0-2 and 4-38 from the exact profile or unlock state
 * each bit advances, and slots 39 onward from the exact one-shot dialogue flag
 * each bit sets. Slot 3 is present in the transferred bit layout but none of
 * the four GBA dispatchers consumes it, so it remains explicitly reserved.
 * FoMT handles slots 0-48; MFoMT extends the same ordered domain through 60.
 * This is intentionally a different type from local milestones because equal
 * numeric IDs in the two directions do not imply equal meaning.
 *
 * 完整的 GameCube→GBA 接收里程碑位域。四套原版派发脚本通过每一位推进的
 * 具体人物资料或解锁状态，直接确认了槽 0-2 与 4-38；槽 39 以后则由每一位
 * 设置的具体一次性对话标志确认。槽 3 存在于传输位布局中，但四套 GBA 派发
 * 脚本均不消费它，因此明确保留为保留槽。FoMT 处理 0-48，MFoMT 将相同有序
 * 域扩展到 60。它有意与本地里程碑使用不同类型，因为两个方向中相同的数字
 * ID 并不表示相同语义。
 */
enum ReceivedLinkMilestoneId
{
    RECEIVED_LINK_MILESTONE_VAN_INTRODUCTION_AND_ALBUM_PROGRESS = 0,
    RECEIVED_LINK_MILESTONE_LOU_OR_RUBY_INTRODUCTION_AND_RECIPE_PROGRESS = 1,
    RECEIVED_LINK_MILESTONE_AWL_PLAYER_PROFILE_PROGRESS = 2,
    RECEIVED_LINK_MILESTONE_RESERVED_03 = 3,
    RECEIVED_LINK_MILESTONE_AWL_TAKAKURA_PROFILE_PROGRESS = 4,
    RECEIVED_LINK_MILESTONE_AWL_ROMANA_PROFILE_PROGRESS = 5,
    RECEIVED_LINK_MILESTONE_AWL_LUMINA_PROFILE_PROGRESS = 6,
    RECEIVED_LINK_MILESTONE_AWL_SEBASTIAN_PROFILE_PROGRESS = 7,
    RECEIVED_LINK_MILESTONE_AWL_WALLY_PROFILE_PROGRESS = 8,
    RECEIVED_LINK_MILESTONE_AWL_CHRIS_PROFILE_PROGRESS = 9,
    RECEIVED_LINK_MILESTONE_AWL_HUGH_PROFILE_PROGRESS = 10,
    RECEIVED_LINK_MILESTONE_AWL_GRANT_PROFILE_PROGRESS = 11,
    RECEIVED_LINK_MILESTONE_AWL_SAMANTHA_PROFILE_PROGRESS = 12,
    RECEIVED_LINK_MILESTONE_AWL_KATE_PROFILE_PROGRESS = 13,
    RECEIVED_LINK_MILESTONE_AWL_GALEN_PROFILE_PROGRESS = 14,
    RECEIVED_LINK_MILESTONE_AWL_NINA_PROFILE_PROGRESS = 15,
    RECEIVED_LINK_MILESTONE_AWL_DARYL_PROFILE_PROGRESS = 16,
    RECEIVED_LINK_MILESTONE_AWL_GUSTAFA_PROFILE_PROGRESS = 17,
    RECEIVED_LINK_MILESTONE_AWL_CODY_PROFILE_PROGRESS = 18,
    RECEIVED_LINK_MILESTONE_AWL_KASSEY_PROFILE_PROGRESS = 19,
    RECEIVED_LINK_MILESTONE_AWL_PATRICK_PROFILE_PROGRESS = 20,
    RECEIVED_LINK_MILESTONE_AWL_MURREY_PROFILE_PROGRESS = 21,
    RECEIVED_LINK_MILESTONE_AWL_TIM_PROFILE_PROGRESS = 22,
    RECEIVED_LINK_MILESTONE_AWL_LOU_OR_RUBY_PROFILE_PROGRESS = 23,
    RECEIVED_LINK_MILESTONE_AWL_NAMI_PROFILE_PROGRESS = 24,
    RECEIVED_LINK_MILESTONE_AWL_ROCK_PROFILE_PROGRESS = 25,
    RECEIVED_LINK_MILESTONE_AWL_GRIFFIN_PROFILE_PROGRESS = 26,
    RECEIVED_LINK_MILESTONE_AWL_MUFFY_PROFILE_PROGRESS = 27,
    RECEIVED_LINK_MILESTONE_AWL_CARTER_PROFILE_PROGRESS = 28,
    RECEIVED_LINK_MILESTONE_AWL_FLORA_PROFILE_PROGRESS = 29,
    RECEIVED_LINK_MILESTONE_AWL_VESTA_PROFILE_PROGRESS = 30,
    RECEIVED_LINK_MILESTONE_AWL_MARLIN_PROFILE_PROGRESS = 31,
    RECEIVED_LINK_MILESTONE_AWL_CELIA_PROFILE_PROGRESS = 32,
    RECEIVED_LINK_MILESTONE_AWL_HARDY_PROFILE_PROGRESS = 33,
    RECEIVED_LINK_MILESTONE_AWL_VAN_PROFILE_PROGRESS = 34,
    RECEIVED_LINK_MILESTONE_AWL_MOOKY_PROFILE_PROGRESS = 35,
    RECEIVED_LINK_MILESTONE_AWL_NAK_PROFILE_PROGRESS = 36,
    RECEIVED_LINK_MILESTONE_AWL_NIC_PROFILE_PROGRESS = 37,
    RECEIVED_LINK_MILESTONE_AWL_FLAK_PROFILE_PROGRESS = 38,
    RECEIVED_LINK_MILESTONE_VAN_DIALOGUE_UPDATE = 39,
    RECEIVED_LINK_MILESTONE_LOU_OR_RUBY_DIALOGUE_UPDATE = 40,
    RECEIVED_LINK_MILESTONE_ELLEN_DIALOGUE_UPDATE = 41,
    RECEIVED_LINK_MILESTONE_BARLEY_DIALOGUE_UPDATE = 42,
    RECEIVED_LINK_MILESTONE_RICK_DIALOGUE_UPDATE = 43,
    RECEIVED_LINK_MILESTONE_THOMAS_DIALOGUE_UPDATE = 44,
    RECEIVED_LINK_MILESTONE_JEFF_DIALOGUE_UPDATE = 45,
    RECEIVED_LINK_MILESTONE_CARTER_DIALOGUE_UPDATE = 46,
    RECEIVED_LINK_MILESTONE_GOTZ_DIALOGUE_UPDATE = 47,
    RECEIVED_LINK_MILESTONE_HARVEST_SPRITES_DIALOGUE_UPDATE = 48,
    RECEIVED_LINK_MILESTONE_THOMAS_COOKING_RECORD_DIALOGUE = 49,
    RECEIVED_LINK_MILESTONE_HARRIS_MURREY_DIALOGUE = 50,
    RECEIVED_LINK_MILESTONE_CARTER_STRANGE_FOREST_CREATURE_DIALOGUE = 51,
    RECEIVED_LINK_MILESTONE_STU_VALLEY_LIZARD_DIALOGUE = 52,
    RECEIVED_LINK_MILESTONE_BASIL_TARTAN_DIALOGUE = 53,
    RECEIVED_LINK_MILESTONE_SASHA_HUGH_TRACK_RECORD_DIALOGUE = 54,
    RECEIVED_LINK_MILESTONE_ZACK_TAKAKURA_DIALOGUE = 55,
    RECEIVED_LINK_MILESTONE_JEFF_CODY_DIALOGUE = 56,
    RECEIVED_LINK_MILESTONE_BARLEY_LAND_TURTLE_DIALOGUE = 57,
    RECEIVED_LINK_MILESTONE_LILLIA_CHIHUAHUA_DIALOGUE = 58,
    RECEIVED_LINK_MILESTONE_DOUG_GRIFFIN_DIALOGUE = 59,
    RECEIVED_LINK_MILESTONE_MAY_MOVING_TEDDY_BEAR_DIALOGUE = 60,
};

/* Control result of the GameCube-link AWL character-profile menu. Page changes
 * leave the menu in browsing state; successfully displaying a profile exits
 * the loop, while selecting a locked profile shows the unavailable message and
 * is then reset to browsing.
 *
 * GameCube 联动 AWL 人物资料菜单的控制结果。翻页会保持浏览状态；成功显示资料
 * 后退出循环；选择尚未解锁的资料时先显示不可用提示，再重置为浏览状态。 */
enum AwlProfileMenuResult
{
    AWL_PROFILE_MENU_CONTINUE_BROWSING = 0,
    AWL_PROFILE_MENU_PROFILE_DISPLAYED = 1,
    AWL_PROFILE_MENU_PROFILE_LOCKED = 2,
};

#endif // GUARD_MFOMT_CONSTANTS_LINK_H
