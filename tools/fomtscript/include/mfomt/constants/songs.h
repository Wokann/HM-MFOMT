#ifndef GUARD_CONSTANTS_SONGS_H
#define GUARD_CONSTANTS_SONGS_H

/* MusicPlayer start operations are shared by all four targets. Native
 * handlers in each ROM dispatch 0 to startSong, 1 to startSongWeak, and 2 to
 * startOrContinueSong before passing the sequence ID to the m4a player.
 * WEAK is not a volume setting: for the same sequence pointer it leaves an
 * active player unchanged, but starts it again when the stop bit is set.
 * OR_CONTINUE instead resumes the stopped same sequence. Both request a new
 * start when the sequence pointer differs; START always requests a start.
 * A start request still passes through m4a's player-ident and conditional
 * priority checks. START does not mean an unconditional priority override.
 * However, all five player-table entries in each vanilla ROM initialize the
 * priority-check enable field to zero, bypassing that priority restriction
 * by default. The conditional mechanism matters if runtime code enables it.
 *
 * 四个目标版本共用 MusicPlayer 启动操作。各 ROM 的原生处理函数均将 0 分派到
 * startSong、1 分派到 startSongWeak、2 分派到 startOrContinueSong，随后把
 * 序列 ID 交给 m4a 播放器。
 * WEAK 不是音量设置：序列指针相同且播放器未停止时保持现状，停止位已置位时
 * 则重新启动。OR_CONTINUE 对相同且已停止的序列执行继续播放。两者在序列指针
 * 不同时均请求启动新序列；START 则总是请求启动。
 * 启动请求仍需通过 m4a 的播放器标识检查和有条件的优先级检查。START 并不
 * 表示无条件覆盖优先级。不过四个原版 ROM 的五个播放器表项均将优先级检查
 * 开关初始化为零，默认绕过该优先级限制；运行时代码启用开关时才需考虑它。 */
enum AudioStartMode
{
    AUDIO_START = 0,
    AUDIO_START_WEAK = 1,
    AUDIO_START_OR_CONTINUE = 2,
};

/* Complete physical m4a sequence-ID domain. Each target independently has 211
 * consecutive SongEnt records: FoMT-US 0x0813ABF0-0x0813B288, FoMT-JP
 * 0x0813BD34-0x0813C3CC, MFoMT-US 0x08144FF4-0x0814568C, and MFoMT-JP
 * 0x08146A64-0x081470FC. Every table is followed by a null word, and every
 * entry's sequence pointer resolves inside its own ROM. Every slot is retained
 * even when no vanilla event script references it. Proven early BGM, ambience,
 * record, and minigame sequences use semantic names; all remaining numbered
 * names are deliberate evidence-neutral placeholders until a sequence's
 * official English identity is established. A numbered placeholder is not a
 * claim about whether that slot is music, ambience, or an effect.
 * RecordPlayer's native 15-entry table maps Album 1 through Album 15 directly
 * to sequence IDs 18 through 32. The official US item text calls the final
 * five only Album 11 through Album 15 and marks them unused; it provides no
 * song titles, so those five constants deliberately retain the album numbers.
 *
 * 完整的 m4a 物理序列 ID 域。四个目标各自独立具有 211 条连续 SongEnt：
 * FoMT-US 为 0x0813ABF0-0x0813B288，FoMT-JP 为
 * 0x0813BD34-0x0813C3CC，MFoMT-US 为 0x08144FF4-0x0814568C，
 * MFoMT-JP 为 0x08146A64-0x081470FC。每张表之后都是空字，且每条记录的
 * 序列指针都落在各自 ROM 内。即使四套原版事件脚本
 * 从未引用某个槽，也必须保留。已经证实的前段背景音乐、环境声、唱片和小游戏
 * 序列使用语义名称；其余编号名称是在序列的官方英文身份得到确认前采用的中性
 * 占位，不表示该槽究竟属于音乐、环境音还是音效。
 * RecordPlayer 的原生 15 项表将唱片 1 至 15 直接映射到序列 18 至 32。US 官方
 * 物品文本只把最后五项称为 Album 11 至 Album 15，并标明它们未使用，没有提供
 * 曲名，因此这五项常量有意保留唱片编号。
 */
enum AudioSequenceId
{
    AUDIO_UNUSED_SLOT_000 = 0,
    AUDIO_BGM_SPRING = 1,
    AUDIO_BGM_SUMMER = 2,
    AUDIO_BGM_AUTUMN = 3,
    AUDIO_BGM_WINTER = 4,
    AUDIO_BGM_SADNESS = 5,
    AUDIO_BGM_WEDDING = 6,
    AUDIO_BGM_FESTIVAL = 7,
    AUDIO_BGM_MUSIC_FESTIVAL = 8,
    AUDIO_BGM_ANIMAL_FESTIVAL = 9,
    AUDIO_AMBIENCE_RAIN = 10,
    AUDIO_AMBIENCE_STORM = 11,
    AUDIO_AMBIENCE_BEACH = 12,
    AUDIO_BGM_MINERAL_TOWN = 13,
    AUDIO_AMBIENCE_NIGHT = 14,
    AUDIO_BGM_MUSIC_FESTIVAL_PERFORMANCE = 15,
    AUDIO_BGM_RIVAL_EVENT = 16,
    AUDIO_BGM_LOVE_EVENT = 17,
    AUDIO_RECORD_SPRING_SONG = 18,
    AUDIO_RECORD_TOWN_SPIRIT = 19,
    AUDIO_RECORD_FLOWER_BUD_FALL = 20,
    AUDIO_RECORD_64_MEMORIES = 21,
    AUDIO_RECORD_MARINE_JAZZ = 22,
    AUDIO_RECORD_BUTTERFLY = 23,
    AUDIO_RECORD_SUMMER_MEMORIES = 24,
    AUDIO_RECORD_AUTUMN_JOY = 25,
    AUDIO_RECORD_QUIET_WINTER = 26,
    AUDIO_RECORD_GRIFFIN_BLUE = 27,
    AUDIO_RECORD_ALBUM_11 = 28,
    AUDIO_RECORD_ALBUM_12 = 29,
    AUDIO_RECORD_ALBUM_13 = 30,
    AUDIO_RECORD_ALBUM_14 = 31,
    AUDIO_RECORD_ALBUM_15 = 32,
    AUDIO_BGM_FESTIVAL_HORSE_RACE_MINIGAME = 33,
    AUDIO_BGM_HARVEST_SPRITE_MINIGAME = 34,
    AUDIO_BGM_TITLE_SCREEN = 35,
    AUDIO_BGM_CREDITS = 36,
    AUDIO_BGM_CHILDHOOD = 37,
    AUDIO_RECORD_NEW_RECORD_1 = 38,
    AUDIO_RECORD_NEW_RECORD_2 = 39,
    AUDIO_RECORD_NEW_RECORD_3 = 40,
    AUDIO_RECORD_NEW_RECORD_4 = 41,
    AUDIO_RECORD_NEW_RECORD_5 = 42,
    AUDIO_UNUSED_SLOT_043 = 43,
    AUDIO_UNUSED_SLOT_044 = 44,
    AUDIO_UNUSED_SLOT_045 = 45,
    AUDIO_UNUSED_SLOT_046 = 46,
    AUDIO_UNUSED_SLOT_047 = 47,
    AUDIO_UNUSED_SLOT_048 = 48,
    AUDIO_UNUSED_SLOT_049 = 49,
    AUDIO_UNUSED_SLOT_050 = 50,
    AUDIO_UNUSED_SLOT_051 = 51,
    AUDIO_UNUSED_SLOT_052 = 52,
    AUDIO_UNUSED_SLOT_053 = 53,
    AUDIO_UNUSED_SLOT_054 = 54,
    AUDIO_UNUSED_SLOT_055 = 55,
    AUDIO_UNUSED_SLOT_056 = 56,
    AUDIO_UNUSED_SLOT_057 = 57,
    AUDIO_UNUSED_SLOT_058 = 58,
    AUDIO_UNUSED_SLOT_059 = 59,
    AUDIO_UNUSED_SLOT_060 = 60,
    AUDIO_UNUSED_SLOT_061 = 61,
    AUDIO_UNUSED_SLOT_062 = 62,
    AUDIO_UNUSED_SLOT_063 = 63,
    AUDIO_UNUSED_SLOT_064 = 64,
    AUDIO_UNUSED_SLOT_065 = 65,
    AUDIO_UNUSED_SLOT_066 = 66,
    AUDIO_UNUSED_SLOT_067 = 67,
    AUDIO_UNUSED_SLOT_068 = 68,
    AUDIO_UNUSED_SLOT_069 = 69,
    AUDIO_UNUSED_SLOT_070 = 70,
    AUDIO_UNUSED_SLOT_071 = 71,
    AUDIO_UNUSED_SLOT_072 = 72,
    AUDIO_UNUSED_SLOT_073 = 73,
    AUDIO_UNUSED_SLOT_074 = 74,
    AUDIO_UNUSED_SLOT_075 = 75,
    AUDIO_UNUSED_SLOT_076 = 76,
    AUDIO_UNUSED_SLOT_077 = 77,
    AUDIO_UNUSED_SLOT_078 = 78,
    AUDIO_UNUSED_SLOT_079 = 79,
    AUDIO_UNUSED_SLOT_080 = 80,
    AUDIO_UNUSED_SLOT_081 = 81,
    AUDIO_UNUSED_SLOT_082 = 82,
    AUDIO_UNUSED_SLOT_083 = 83,
    AUDIO_UNUSED_SLOT_084 = 84,
    AUDIO_UNUSED_SLOT_085 = 85,
    AUDIO_UNUSED_SLOT_086 = 86,
    AUDIO_UNUSED_SLOT_087 = 87,
    AUDIO_UNUSED_SLOT_088 = 88,
    AUDIO_UNUSED_SLOT_089 = 89,
    AUDIO_UNUSED_SLOT_090 = 90,
    AUDIO_UNUSED_SLOT_091 = 91,
    AUDIO_UNUSED_SLOT_092 = 92,
    AUDIO_UNUSED_SLOT_093 = 93,
    AUDIO_UNUSED_SLOT_094 = 94,
    AUDIO_UNUSED_SLOT_095 = 95,
    AUDIO_UNUSED_SLOT_096 = 96,
    AUDIO_UNUSED_SLOT_097 = 97,
    AUDIO_UNUSED_SLOT_098 = 98,
    AUDIO_UNUSED_SLOT_099 = 99,
    AUDIO_UNUSED_SLOT_100 = 100,
    AUDIO_SFX_EAT = 101,
    AUDIO_SFX_DRINK = 102,
    AUDIO_SFX_PLAYER_WHISTLE = 103,
    AUDIO_SEQUENCE_104 = 104,
    AUDIO_SFX_ENTER_HOT_SPRING = 105,
    AUDIO_SFX_PICK_UP_ITEM = 106,
    AUDIO_SFX_RUCKSACK_ITEM_TRANSFER = 107,
    AUDIO_SFX_THROW_ITEM = 108,
    AUDIO_SFX_THROWN_ITEM_LANDS = 109,
    AUDIO_SFX_SHIPMENT_DEPOSIT = 110,
    AUDIO_SFX_SICKLE_CUT = 111,
    AUDIO_SFX_SICKLE_VARIANT_1 = 112,
    AUDIO_SFX_SICKLE_VARIANT_2 = 113,
    AUDIO_SFX_SICKLE_VARIANT_3 = 114,
    AUDIO_SFX_SICKLE_VARIANT_4 = 115,
    AUDIO_SFX_SICKLE_VARIANT_5 = 116,
    AUDIO_SFX_SICKLE_VARIANT_6 = 117,
    AUDIO_SFX_HOE_TILL = 118,
    AUDIO_SEQUENCE_119 = 119,
    AUDIO_SEQUENCE_120 = 120,
    AUDIO_SFX_LIGHT_FIREPLACE = 121,
    AUDIO_SEQUENCE_122 = 122,
    AUDIO_SEQUENCE_123 = 123,
    AUDIO_SFX_ADD_ITEM_TO_FIRE = 124,
    AUDIO_SFX_HAMMER_SMALL_STONE = 125,
    AUDIO_SFX_HAMMER_LARGE_STONE = 126,
    AUDIO_SFX_HAMMER_HUGE_STONE = 127,
    AUDIO_SFX_HAMMER_VARIANT_1 = 128,
    AUDIO_SFX_HAMMER_VARIANT_2 = 129,
    AUDIO_SFX_HAMMER_VARIANT_3 = 130,
    AUDIO_SFX_HAMMER_MAX_CHARGED_SWING = 131,
    AUDIO_SFX_AXE_BRANCH_CHOP = 132,
    AUDIO_SFX_AXE_STUMP_CHOP = 133,
    AUDIO_SFX_AXE_VARIANT_1 = 134,
    AUDIO_SFX_AXE_VARIANT_2 = 135,
    AUDIO_SFX_AXE_VARIANT_3 = 136,
    AUDIO_SFX_AXE_VARIANT_4 = 137,
    AUDIO_SFX_AXE_MAX_CHARGED_SWING = 138,
    AUDIO_SFX_WATERING_CAN_POUR = 139,
    AUDIO_SFX_WATERING_CAN_POUR_VARIANT_1 = 140,
    AUDIO_SFX_WATERING_CAN_POUR_VARIANT_2 = 141,
    AUDIO_SFX_WATERING_CAN_POUR_VARIANT_3 = 142,
    AUDIO_SFX_WATERING_CAN_POUR_VARIANT_4 = 143,
    AUDIO_SFX_WATERING_CAN_POUR_VARIANT_5 = 144,
    AUDIO_SFX_WATERING_CAN_MAX_CHARGED_POUR = 145,
    AUDIO_SFX_WATER_SPLASH = 146,
    AUDIO_SFX_BRUSH_LIVESTOCK = 147,
    AUDIO_SFX_SOW_SEEDS = 148,
    AUDIO_SFX_DOCTOR_EXAMINATION = 149,
    AUDIO_SEQUENCE_150 = 150,
    AUDIO_SEQUENCE_151 = 151,
    AUDIO_SEQUENCE_152 = 152,
    AUDIO_SEQUENCE_153 = 153,
    AUDIO_SEQUENCE_154 = 154,
    AUDIO_SEQUENCE_155 = 155,
    AUDIO_SFX_OPEN_DOOR = 156,
    AUDIO_SFX_HEAL_OR_PURIFY = 157,
    AUDIO_SFX_BELL = 158,
    AUDIO_SFX_MILK_COW = 159,
    AUDIO_SFX_SHEAR_SHEEP = 160,
    AUDIO_SFX_COW_MOO = 161,
    AUDIO_SFX_COW_DISTRESS = 162,
    AUDIO_SFX_SHEEP_BLEAT = 163,
    AUDIO_SFX_SHEEP_DISTRESS = 164,
    AUDIO_SFX_CHICK_CHIRP = 165,
    AUDIO_SFX_CHICKEN_SQUAWK = 166,
    AUDIO_SFX_FOAL_NEIGH = 167,
    AUDIO_SFX_HORSE_NEIGH = 168,
    AUDIO_SFX_DOG_BARK = 169,
    AUDIO_SFX_MENU_CANCEL_DUPLICATE = 170,
    AUDIO_SEQUENCE_171 = 171,
    AUDIO_SFX_BABY_CRY = 172,
    AUDIO_SFX_HARVEST_SPRITE_FUSION_FINISH = 173,
    AUDIO_SFX_HARVEST_SPRITE_FUSION_PULSE = 174,
    AUDIO_SFX_TIME_PASSES = 175,
    AUDIO_SFX_SUCCESS = 176,
    AUDIO_SFX_FIREWORK_LAUNCH = 177,
    AUDIO_SFX_FIREWORK_EXPLOSION = 178,
    AUDIO_SFX_CEREMONIAL_CHIME = 179,
    AUDIO_SFX_CHICKEN_FESTIVAL_ROUND = 180,
    AUDIO_SFX_VICTORY = 181,
    AUDIO_SFX_ITEM_OBTAINED = 182,
    AUDIO_SFX_MINIGAME_FAILURE = 183,
    AUDIO_SFX_ATTENTION_CHIME = 184,
    AUDIO_SFX_HORSE_RACE_START = 185,
    AUDIO_SFX_HORSE_RACE_MEDAL_PAYOUT = 186,
    AUDIO_SFX_MINIGAME_TIME_UP = 187,
    AUDIO_SFX_STAR_SPARKLE = 188,
    AUDIO_SFX_HARVEST_MINIGAME_ACTION = 189,
    AUDIO_SFX_HARVEST_GODDESS_APPEARS = 190,
    AUDIO_SFX_WATERING_SCORE_TICK = 191,
    AUDIO_SFX_QUESTION_EMOTE = 192,
    AUDIO_SFX_APPLAUSE = 193,
    AUDIO_UNUSED_SLOT_194 = 194,
    AUDIO_UNUSED_SLOT_195 = 195,
    AUDIO_UNUSED_SLOT_196 = 196,
    AUDIO_SFX_MENU_CONFIRM = 197,
    AUDIO_SFX_MENU_CANCEL = 198,
    AUDIO_SFX_INCORRECT_ANSWER = 199,
    AUDIO_SFX_KAPPA_SURPRISE = 200,
    AUDIO_SFX_TEXT_CHARACTER = 201,
    AUDIO_SFX_PAGE_ADVANCE = 202,
    AUDIO_SFX_MENU_CURSOR = 203,
    AUDIO_SFX_CHICKEN_CLUCK = 204,
    AUDIO_SFX_CLOSE_DOOR = 205,
    AUDIO_SEQUENCE_206 = 206,
    AUDIO_SEQUENCE_207 = 207,
    AUDIO_SFX_FOOTSTEP = 208,
    AUDIO_SFX_FOOTSTEP_SNOW = 209,
    AUDIO_SFX_DOG_INTERACTION = 210,
};

#endif // GUARD_CONSTANTS_SONGS_H
