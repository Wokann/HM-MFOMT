#ifndef GUARD_MFOMT_CONSTANTS_PORTRAITS_H
#define GUARD_MFOMT_CONSTANTS_PORTRAITS_H

/* Dialogue portrait IDs are ordered identically by physical portrait slot in
 * all four targets. Each ROM's portrait table independently declares 0xB8
 * entries; its program references resolve to A4NJ:0x2B3AE0,
 * A4NE:0x52D984, BFGE:0x4C4A44, and BFGJ:0x4C64B4. Character ownership is
 * confirmed primarily from SetTalkNameplateCharacter / SetTalkPortrait call-site
 * pairs and the corresponding family source tables. Decoded portrait images are
 * only supporting clues because the current extraction path is known to produce
 * incorrect output for some entries; they are never accepted as independent
 * proof. Expression and costume suffixes are retained only where script context
 * or another independent mapping supports the visual interpretation. The
 * Lou/Ruby character occupies slots
 * 94-97 and Van occupies
 * 141-144 in all four targets. The four GBA ROMs spell this same character's
 * name differently by language/release. Both Japanese GBA ROMs use the actual
 * Japanese spelling `ルウ`. FoMT-US uses `Lou` consistently in its character
 * name table and dialogue (including "My name's Lou."), while MFoMT-US uses
 * `Ruby` consistently (including "The name's Ruby."). The numeric character ID
 * remains 34 and the portrait range remains 94-97 in both games, so these are
 * two English localizations of one character, not two indexed characters.
 *
 * In North American release order, FoMT-US was the character's first English
 * localization and used `Lou`. AWL-US subsequently changed the English name to
 * `Ruby`; MFoMT-US, Another Wonderful Life, A Wonderful Life Special Edition,
 * Harvest Moon DS, and Harvest Moon DS Cute then followed that `Ruby` naming.
 * The DS games apply it to their later-era counterpart/descendant. Thus the old
 * English localization sequence is: first `Lou` in FoMT-US, then `Ruby` from
 * AWL-US onward through MFoMT and the DS-era works.
 *
 * The official English Story of Seasons remakes of Friends of Mineral Town
 * (2020) and A Wonderful Life (2023) both return to and standardize `Lou`.
 * XSEED's localization blog
 * documents that the remake staff deliberately reconsidered legacy character
 * names; the modern choice must therefore not be described as simply forgetting
 * `Ruby`. `Lou` is an attested English localization name, not a spelling inferred
 * here from `ルウ`. FoMTScript C deliberately uses the neutral combined symbol
 * `LOU_OR_RUBY` so generated source preserves both attested English names without
 * declaring either localization universally canonical.
 * Sources checked 2026-09-02:
 * https://www.gamingalexandria.com/gc/Harvest%20Moon%20A%20Wonderful%20Life/Harvest%20Moon%20A%20Wonderful%20Life%20-%20Clearscan.pdf
 * https://www.storyofseasons.com/fomt/welcometotown/Lou.php
 * https://www.storyofseasons.com/awl/townsfolk/
 * https://www.xseedgames.com/2023/05/04/story-of-seasons-a-wonderful-life-localization-blog-1/
 * https://fogu.com/hm6/chan7/vanabuse.php
 *
 * 四个目标版本的对话头像 ID 均按相同的物理头像槽顺序排列，各 ROM 的立绘表
 * 均独立声明 0xB8 项；程序引用解析到 A4NJ:0x2B3AE0、A4NE:0x52D984、
 * BFGE:0x4C4A44、BFGJ:0x4C64B4。人物归属由 SetTalkNameplateCharacter/SetTalkPortrait
 * 调用配对及相应版本族源码表作为主要依据。当前图片提取流程已知会对部分项目
 * 产生错误输出，因此解包立绘只能作为辅助线索，绝不能独立证明编号语义。表情
 * 与服装后缀仅在脚本上下文或另一份独立映射能够支持视觉解释时保留。四版本的
 * 94-97 槽均属于 Lou／Ruby，
 * 141-144 槽均属于 Van。两个日版 GBA ROM 的实际日文名均为 `ルウ`。FoMT-US 的
 * 人物姓名表和对话始终使用 `Lou`（包括 “My name's Lou.”），MFoMT-US 的姓名表
 * 和对话则始终使用 `Ruby`（包括 “The name's Ruby.”）。两版人物数字 ID 都是 34，
 * 头像范围也都是 94-97，因此这是同一人物的两套英文本地化，不是两个索引人物。
 *
 * 按北美发售顺序，FoMT-US 是该人物第一次进入英文本地化，最初采用 `Lou`。
 * 随后的 AWL-US 将英文名改为 `Ruby`；MFoMT-US、《Another Wonderful Life》、
 * 《A Wonderful Life Special Edition》《Harvest Moon DS》和《Harvest Moon
 * DS Cute》又继续沿用 `Ruby`。DS 两作是在其后世对应人物／后代上使用该名。
 * 因此旧英文版的沿革是：FoMT-US 首次采用 `Lou`，从 AWL-US 开始改用 `Ruby`，
 * 女孩版及 DS 时代作品继续沿用 `Ruby`。
 *
 * 官方英文《Story of Seasons: Friends of Mineral Town》（2020）与《Story of
 * Seasons: A Wonderful Life》（2023）两部重制版均重新采用并统一为 `Lou`。
 * XSEED 的本地化
 * 文章说明团队会有意识地重新讨论旧人物名，故不能把现代选择简单描述成“忘记了
 * Ruby”。`Lou` 是游戏实际采用过的英文名，并非本项目从 `ルウ` 自行音译。FoMTScript C
 * 特意采用中立组合符号 `LOU_OR_RUBY`，同时保留两套已有英文名，不宣布其中任一套
 * 在所有历史版本中绝对规范。来源链接见上。 */
enum TalkPortraitId
{
    TALK_PORTRAIT_RICK_NORMAL = 0,
    TALK_PORTRAIT_RICK_HAPPY = 1,
    TALK_PORTRAIT_RICK_ANGRY = 2,
    TALK_PORTRAIT_RICK_AFRAID = 3,
    TALK_PORTRAIT_RICK_SURPRISED = 4,
    TALK_PORTRAIT_RICK_BLUSHING = 5,
    TALK_PORTRAIT_RICK_WEDDING = 6,

    TALK_PORTRAIT_POPURI_NORMAL = 7,
    TALK_PORTRAIT_POPURI_HAPPY = 8,
    TALK_PORTRAIT_POPURI_ANGRY = 9,
    TALK_PORTRAIT_POPURI_AFRAID = 10,
    TALK_PORTRAIT_POPURI_SURPRISED = 11,
    TALK_PORTRAIT_POPURI_BLUSHING = 12,
    TALK_PORTRAIT_POPURI_WEDDING = 13,

    TALK_PORTRAIT_LILLIA_NORMAL = 14,
    TALK_PORTRAIT_LILLIA_HAPPY = 15,
    TALK_PORTRAIT_LILLIA_ANGRY = 16,
    TALK_PORTRAIT_LILLIA_AFRAID = 17,

    TALK_PORTRAIT_BABY_NORMAL = 18,
    TALK_PORTRAIT_BABY_HAPPY = 19,
    TALK_PORTRAIT_BABY_ANGRY = 20,
    TALK_PORTRAIT_BABY_CRYING = 21,
    TALK_PORTRAIT_BABY_INDIGNATED = 22,

    TALK_PORTRAIT_CLIFF_NORMAL = 23,
    TALK_PORTRAIT_CLIFF_HAPPY = 24,
    TALK_PORTRAIT_CLIFF_ANGRY = 25,
    TALK_PORTRAIT_CLIFF_AFRAID = 26,
    TALK_PORTRAIT_CLIFF_SURPRISED = 27,
    TALK_PORTRAIT_CLIFF_BLUSHING = 28,
    TALK_PORTRAIT_CLIFF_WEDDING = 29,
    TALK_PORTRAIT_CLIFF_COLLAPSED = 30,

    TALK_PORTRAIT_ZACK_NORMAL = 31,
    TALK_PORTRAIT_ZACK_HAPPY = 32,
    TALK_PORTRAIT_ZACK_ANGRY = 33,
    TALK_PORTRAIT_ZACK_AFRAID = 34,

    TALK_PORTRAIT_DOCTOR_NORMAL = 35,
    TALK_PORTRAIT_DOCTOR_HAPPY = 36,
    TALK_PORTRAIT_DOCTOR_ANGRY = 37,
    TALK_PORTRAIT_DOCTOR_AFRAID = 38,
    TALK_PORTRAIT_DOCTOR_SURPRISED = 39,
    TALK_PORTRAIT_DOCTOR_BLUSHING = 40,
    TALK_PORTRAIT_DOCTOR_WEDDING = 41,

    TALK_PORTRAIT_STAID_NORMAL = 42,
    TALK_PORTRAIT_STAID_SCARED = 43,

    TALK_PORTRAIT_NAPPY_NORMAL = 44,
    TALK_PORTRAIT_NAPPY_SCARED = 45,

    TALK_PORTRAIT_BOLD_NORMAL = 46,
    TALK_PORTRAIT_BOLD_SCARED = 47,

    TALK_PORTRAIT_CHEF_NORMAL = 48,
    TALK_PORTRAIT_CHEF_SCARED = 49,

    TALK_PORTRAIT_AQUA_NORMAL = 50,
    TALK_PORTRAIT_AQUA_SCARED = 51,

    TALK_PORTRAIT_HOGGY_NORMAL = 52,
    TALK_PORTRAIT_HOGGY_SCARED = 53,

    TALK_PORTRAIT_TIMID_NORMAL = 54,
    TALK_PORTRAIT_TIMID_SCARED = 55,

    TALK_PORTRAIT_HARVEST_GODDESS_NORMAL = 56,
    TALK_PORTRAIT_HARVEST_GODDESS_HAPPY = 57,
    TALK_PORTRAIT_HARVEST_GODDESS_ANGRY = 58,

    TALK_PORTRAIT_GOURMET_NORMAL = 59,
    TALK_PORTRAIT_GOURMET_HAPPY = 60,
    TALK_PORTRAIT_GOURMET_ANGRY = 61,
    TALK_PORTRAIT_GOURMET_AFRAID = 62,

    TALK_PORTRAIT_ELLEN_NORMAL = 63,
    TALK_PORTRAIT_ELLEN_HAPPY = 64,
    TALK_PORTRAIT_ELLEN_ANGRY = 65,
    TALK_PORTRAIT_ELLEN_AFRAID = 66,

    TALK_PORTRAIT_JEFF_NORMAL = 67,
    TALK_PORTRAIT_JEFF_HAPPY = 68,
    TALK_PORTRAIT_JEFF_ANGRY = 69,
    TALK_PORTRAIT_JEFF_AFRAID = 70,
    TALK_PORTRAIT_JEFF_HURT = 71,

    TALK_PORTRAIT_KAREN_NORMAL = 72,
    TALK_PORTRAIT_KAREN_HAPPY = 73,
    TALK_PORTRAIT_KAREN_ANGRY = 74,
    TALK_PORTRAIT_KAREN_AFRAID = 75,
    TALK_PORTRAIT_KAREN_SURPRISED = 76,
    TALK_PORTRAIT_KAREN_BLUSHING = 77,
    TALK_PORTRAIT_KAREN_WEDDING = 78,

    TALK_PORTRAIT_SASHA_NORMAL = 79,
    TALK_PORTRAIT_SASHA_HAPPY = 80,
    TALK_PORTRAIT_SASHA_ANGRY = 81,
    TALK_PORTRAIT_SASHA_AFRAID = 82,

    TALK_PORTRAIT_DOUG_NORMAL = 83,
    TALK_PORTRAIT_DOUG_HAPPY = 84,
    TALK_PORTRAIT_DOUG_ANGRY = 85,
    TALK_PORTRAIT_DOUG_AFRAID = 86,

    TALK_PORTRAIT_ANN_NORMAL = 87,
    TALK_PORTRAIT_ANN_HAPPY = 88,
    TALK_PORTRAIT_ANN_ANGRY = 89,
    TALK_PORTRAIT_ANN_AFRAID = 90,
    TALK_PORTRAIT_ANN_SURPRISED = 91,
    TALK_PORTRAIT_ANN_BLUSHING = 92,
    TALK_PORTRAIT_ANN_WEDDING = 93,

    TALK_PORTRAIT_LOU_OR_RUBY_NORMAL = 94,
    TALK_PORTRAIT_LOU_OR_RUBY_HAPPY = 95,
    TALK_PORTRAIT_LOU_OR_RUBY_ANGRY = 96,
    TALK_PORTRAIT_LOU_OR_RUBY_AFRAID = 97,

    TALK_PORTRAIT_KAPPA_NORMAL = 98,

    TALK_PORTRAIT_BASIL_NORMAL = 99,
    TALK_PORTRAIT_BASIL_HAPPY = 100,
    TALK_PORTRAIT_BASIL_ANGRY = 101,
    TALK_PORTRAIT_BASIL_AFRAID = 102,

    TALK_PORTRAIT_MARY_NORMAL = 103,
    TALK_PORTRAIT_MARY_HAPPY = 104,
    TALK_PORTRAIT_MARY_ANGRY = 105,
    TALK_PORTRAIT_MARY_AFRAID = 106,
    TALK_PORTRAIT_MARY_SURPRISED = 107,
    TALK_PORTRAIT_MARY_BLUSHING = 108,
    TALK_PORTRAIT_MARY_WEDDING = 109,

    TALK_PORTRAIT_ANNA_NORMAL = 110,
    TALK_PORTRAIT_ANNA_HAPPY = 111,
    TALK_PORTRAIT_ANNA_ANGRY = 112,
    TALK_PORTRAIT_ANNA_AFRAID = 113,

    TALK_PORTRAIT_WON_NORMAL = 114,
    TALK_PORTRAIT_WON_HAPPY = 115,
    TALK_PORTRAIT_WON_ANGRY = 116,

    TALK_PORTRAIT_THOMAS_NORMAL = 117,
    TALK_PORTRAIT_THOMAS_HAPPY = 118,
    TALK_PORTRAIT_THOMAS_ANGRY = 119,
    TALK_PORTRAIT_THOMAS_AFRAID = 120,

    TALK_PORTRAIT_ELLI_NORMAL = 121,
    TALK_PORTRAIT_ELLI_HAPPY = 122,
    TALK_PORTRAIT_ELLI_ANGRY = 123,
    TALK_PORTRAIT_ELLI_AFRAID = 124,
    TALK_PORTRAIT_ELLI_SURPRISED = 125,
    TALK_PORTRAIT_ELLI_BLUSHING = 126,
    TALK_PORTRAIT_ELLI_WEDDING = 127,

    TALK_PORTRAIT_STU_NORMAL = 128,
    TALK_PORTRAIT_STU_HAPPY = 129,
    TALK_PORTRAIT_STU_ANGRY = 130,
    TALK_PORTRAIT_STU_AFRAID = 131,
    TALK_PORTRAIT_STU_CRYING = 132,

    TALK_PORTRAIT_DUKE_NORMAL = 133,
    TALK_PORTRAIT_DUKE_HAPPY = 134,
    TALK_PORTRAIT_DUKE_ANGRY = 135,
    TALK_PORTRAIT_DUKE_AFRAID = 136,

    TALK_PORTRAIT_MANNA_NORMAL = 137,
    TALK_PORTRAIT_MANNA_HAPPY = 138,
    TALK_PORTRAIT_MANNA_ANGRY = 139,
    TALK_PORTRAIT_MANNA_AFRAID = 140,

    TALK_PORTRAIT_VAN_NORMAL = 141,
    TALK_PORTRAIT_VAN_HAPPY = 142,
    TALK_PORTRAIT_VAN_ANGRY = 143,
    TALK_PORTRAIT_VAN_AFRAID = 144,

    TALK_PORTRAIT_HARRIS_NORMAL = 145,
    TALK_PORTRAIT_HARRIS_HAPPY = 146,
    TALK_PORTRAIT_HARRIS_ANGRY = 147,
    TALK_PORTRAIT_HARRIS_AFRAID = 148,

    TALK_PORTRAIT_CARTER_NORMAL = 149,
    TALK_PORTRAIT_CARTER_HAPPY = 150,
    TALK_PORTRAIT_CARTER_ANGRY = 151,
    TALK_PORTRAIT_CARTER_AFRAID = 152,

    TALK_PORTRAIT_KAI_NORMAL = 153,
    TALK_PORTRAIT_KAI_HAPPY = 154,
    TALK_PORTRAIT_KAI_ANGRY = 155,
    TALK_PORTRAIT_KAI_AFRAID = 156,
    TALK_PORTRAIT_KAI_SURPRISED = 157,
    TALK_PORTRAIT_KAI_BLUSHING = 158,
    TALK_PORTRAIT_KAI_WEDDING = 159,

    TALK_PORTRAIT_GRAY_NORMAL = 160,
    TALK_PORTRAIT_GRAY_HAPPY = 161,
    TALK_PORTRAIT_GRAY_ANGRY = 162,
    TALK_PORTRAIT_GRAY_AFRAID = 163,
    TALK_PORTRAIT_GRAY_SURPRISED = 164,
    TALK_PORTRAIT_GRAY_SHY = 165,
    TALK_PORTRAIT_GRAY_BLUSHING = 166,
    TALK_PORTRAIT_GRAY_WEDDING = 167,

    TALK_PORTRAIT_SAIBARA_NORMAL = 168,
    TALK_PORTRAIT_SAIBARA_HAPPY = 169,
    TALK_PORTRAIT_SAIBARA_ANGRY = 170,
    TALK_PORTRAIT_SAIBARA_AFRAID = 171,

    TALK_PORTRAIT_GOTZ_NORMAL = 172,
    TALK_PORTRAIT_GOTZ_HAPPY = 173,
    TALK_PORTRAIT_GOTZ_ANGRY = 174,
    TALK_PORTRAIT_GOTZ_AFRAID = 175,

    TALK_PORTRAIT_MAY_NORMAL = 176,
    TALK_PORTRAIT_MAY_HAPPY = 177,
    TALK_PORTRAIT_MAY_ANGRY = 178,
    TALK_PORTRAIT_MAY_AFRAID = 179,

    TALK_PORTRAIT_BARLEY_NORMAL = 180,
    TALK_PORTRAIT_BARLEY_HAPPY = 181,
    TALK_PORTRAIT_BARLEY_ANGRY = 182,
    TALK_PORTRAIT_BARLEY_AFRAID = 183,
};

#endif // GUARD_MFOMT_CONSTANTS_PORTRAITS_H
