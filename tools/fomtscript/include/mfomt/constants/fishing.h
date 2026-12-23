#ifndef GUARD_MFOMT_CONSTANTS_FISHING_H
#define GUARD_MFOMT_CONSTANTS_FISHING_H

/* Complete fishing-record slot order. The FoMT-US save/RAM record published
 * for the original GBA release is a contiguous 59-entry array beginning with
 * eight non-fish catches, followed by 45 ordinary fish and six fish kings.
 * The independently audited MFoMT-US and MFoMT-JP native record getters use
 * the same 59-entry, eight-byte-per-entry layout and treat slots 53-58 as the
 * fish kings. Names reproduce the official US in-game spellings, including
 * `Fatminnow`, `Brown Hakeling`, and `Jp. Huchen`. Slots 22 and 37 are distinct
 * physical records that are both displayed as `Silver Carp`. Record 22 is
 * silver crucian carp (ginbuna), whereas record 37 is silver carp (hakuren).
 * Use these English fish names for identifiers without numeric suffixes.
 *
 * 完整的钓鱼纪录槽顺序。GBA 原版 FoMT-US 的存档／内存纪录是一组连续 59 项：
 * 前八项是非鱼类钓获物，随后是 45 种普通鱼及六种鱼王。独立审计的
 * MFoMT-US、MFoMT-JP 原生纪录 getter 使用相同的 59 项、每项八字节布局，
 * 并把 53-58 作为鱼王。名称保留 US 游戏实际显示拼写，包括 `Fatminnow`、
 * `Brown Hakeling` 和 `Jp. Huchen`。槽 22 与 37 是两个不同物理纪录，但画面
 * 都显示 `Silver Carp`。槽 22 实为银鲫（ギンブナ，silver crucian carp），
 * 槽 37 为鲢鱼（ハクレン，silver carp）。标识符采用英文鱼名，不附数字后缀。
 */
enum FishingRecordId
{
    FISHING_RECORD_PIRATE_FORTUNE = 0,
    FISHING_RECORD_FOSSIL_OF_FISH = 1,
    FISHING_RECORD_POWER_BERRY = 2,
    FISHING_RECORD_MESSAGE_BOTTLE = 3,
    FISHING_RECORD_EMPTY_CAN = 4,
    FISHING_RECORD_BRANCH = 5,
    FISHING_RECORD_FISH_BONES = 6,
    FISHING_RECORD_BOOTS = 7,
    FISHING_RECORD_ROCK_TROUT = 8,
    FISHING_RECORD_SCAD = 9,
    FISHING_RECORD_FATMINNOW = 10,
    FISHING_RECORD_CHERRY_SALMON = 11,
    FISHING_RECORD_PIGFISH = 12,
    FISHING_RECORD_SARDINE = 13,
    FISHING_RECORD_MOUNTAIN_TROUT = 14,
    FISHING_RECORD_WHITEFISH = 15,
    FISHING_RECORD_EEL = 16,
    FISHING_RECORD_BITTERLING = 17,
    FISHING_RECORD_BONITO = 18,
    FISHING_RECORD_FLUKE = 19,
    FISHING_RECORD_FILEFISH = 20,
    FISHING_RECORD_GOLDEN_CARP = 21,
    FISHING_RECORD_SILVER_CRUCIAN = 22,
    FISHING_RECORD_KELP_BASS = 23,
    FISHING_RECORD_BIGHEAD = 24,
    FISHING_RECORD_SALMON = 25,
    FISHING_RECORD_MACKEREL = 26,
    FISHING_RECORD_NEEDLEFISH = 27,
    FISHING_RECORD_SPANISH_MACKEREL = 28,
    FISHING_RECORD_SAURY_PIKE = 29,
    FISHING_RECORD_DORADO = 30,
    FISHING_RECORD_RED_SNAPPER = 31,
    FISHING_RECORD_COD = 32,
    FISHING_RECORD_ROACH = 33,
    FISHING_RECORD_BROWN_HAKELING = 34,
    FISHING_RECORD_RAINBOW_TROUT = 35,
    FISHING_RECORD_HERRING = 36,
    FISHING_RECORD_SILVER_CARP = 37,
    FISHING_RECORD_SANDFISH = 38,
    FISHING_RECORD_FLOUNDER = 39,
    FISHING_RECORD_BLOWFISH = 40,
    FISHING_RECORD_BLACK_BASS = 41,
    FISHING_RECORD_YELLOWTAIL = 42,
    FISHING_RECORD_BLUEGILL = 43,
    FISHING_RECORD_CRUCIAN_CARP = 44,
    FISHING_RECORD_GREENLING = 45,
    FISHING_RECORD_TUNA = 46,
    FISHING_RECORD_OCEAN_SUNFISH = 47,
    FISHING_RECORD_LIONFISH = 48,
    FISHING_RECORD_ROCKFISH = 49,
    FISHING_RECORD_LARGE_SALMON = 50,
    FISHING_RECORD_SNAKEHEAD = 51,
    FISHING_RECORD_LAKE_SMELT = 52,
    FISHING_RECORD_JAPANESE_HUCHEN = 53,
    FISHING_RECORD_MONKFISH = 54,
    FISHING_RECORD_CATFISH = 55,
    FISHING_RECORD_CARP = 56,
    FISHING_RECORD_COELACANTH = 57,
    FISHING_RECORD_SQUID = 58,
    FISHING_RECORD_COUNT = 59,
};

#endif // GUARD_MFOMT_CONSTANTS_FISHING_H
