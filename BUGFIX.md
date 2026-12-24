# 原版问题与可选修复

本文记录女孩版 JP、US 的可选修复。脚本号、书号和角色关系均以女孩版为准。表中的地区指原版问题出现的版本。除特别说明外，修复在两版共用的代码中按地区选择。

## 启用方法

保持 [include/config.h](include/config.h) 的默认设置，在仓库根目录运行以下命令。

| 命令 | 输出文件 | 用途 |
| --- | --- | --- |
| `make -j4` | `mfomt_jp.gba` | 默认日版 |
| `make -j4 us` | `mfomt_us.gba` | 美版原版 |
| `make -j4 us BUGFIX=1` | `mfomt_us_bugfix.gba` | 美版仅启用修复 |
| `make -j4 us I18N=1` | `mfomt_us_i18n.gba` | 美版同时启用地区统一和修复 |
| `make -j4 us_jp` | `mfomt_us_jp.gba` | 美版基底，日语显示 |
| `make -j4 jp_us` | `mfomt_jp_us.gba` | 日版基底，英语显示 |

女孩版提供 `jp` 和 `us`。组合目标按 `<基底>_<语言>` 书写，自动开启 `I18N` 和 `BUGFIX`。
`make us I18N=1` 和 `make I18N=1 us` 等效。[Makefile](Makefile) 将相同的开关传给 fomtscript。
仅原版使用 `make compare_jp` 或 `make compare_us` 校验。

## 脚本读取与矿场

| 地区 | 原版问题与判断依据 | 修复 |
| --- | --- | --- |
| JP、US | [脚本读取器](src/script_vm.cc) 在偏移已经等于 RIFF 声明长度时仍尝试读取下一个块头。 | 只在偏移小于长度时继续。 |
| JP、US | [湖矿场岩石权重](src/mine_floor.cc) 在地下 210、220、230、240、250 层沿用 120 层所在行。相邻楼层的分组和未被选中的专用行对应这五层。 | 将五个整十层加入专用分支，保留其他楼层的选择规则。 |
| JP、US | [当前楼层权重复制](src/mine_floor.cc) 用有符号值判断地图号，湖矿场深层可能被分到泉矿场。两座矿场的埋藏物和岩石复制数也互换了。 | 按无符号地图号选择，湖矿场复制 10、14 项，泉矿场复制 5、10 项。此项针对复制函数，不能据此推断每次采矿都会经过它。 |

## 婚姻候选人的生日

US 的[角色表与生日查询](src/npc_collection.cc)不配套。查询会对下列八人检查玩家是否同生日，但美版原表为他们填写的备用日期都是零。只有同生日时才使用备用日期。零经[日期换算](include/birthday_date.hh)会得到春 16 日。

修复让 US 与 JP 使用女孩版同一张角色表。通常日期与备用日期取自[日历定义](include/constants/calendar.h)。前六人的备用日期也可与人物介绍节目 1119 对照。美食家、河童在节目中生日不公开，两人的通常日期采用女孩版 JP 表，不能由节目独立推定。

| 人物 | US 原通常日期 | 修复后通常日期 | 玩家同生日时 |
| --- | --- | --- | --- |
| 里克 | 秋 27 | 秋 27 | 秋 23 |
| 格雷 | 冬 6 | 冬 6 | 冬 23 |
| 医生 | 秋 19 | 秋 19 | 秋 25 |
| 克里夫 | 夏 6 | 夏 6 | 夏 10 |
| 凯 | 夏 22 | 夏 22 | 夏 17 |
| 霍安 | 冬 19 | 冬 19 | 冬 21 |
| 美食家 | 春 19 | 春 21 | 春 20 |
| 河童 | 春 19 | 春 8 | 春 9 |

## 物品、商店与界面

| 地区 | 位置 | 原版问题与修复 |
| --- | --- | --- |
| US | [木匠商店](src/scene_carpenter_shop.cc)和[别墅报价](text/us/scene_carpenter_shop_1.cc) | 镇上别墅的原版报价和扣款均为 1 亿 G。启用 `BUGFIX` 后沿用女孩版 JP 的 1,000 万 G，报价、余额检查和扣款同步调整。两版仍需 999 木材。 |
| US | [食物表](src/item.cc)和[物品说明](text/us/item_2.cc) | 0x89 的炒荞麦面误用普通炒面的名称和说明。为它使用独立条目，按实际料理更正混合饮料、烤苹果和串团子的说明，并修正菠萝拼写。 |
| US | [钓鱼纪录](src/fishing_results_data.cc) | 银鲫误用另一种鱼的名称。按对应鱼种独立显示银鲫。 |
| US | [背包](src/game_menu.cc)、[养鸡场](src/scene_poultry_farm_shop.cc)和[牛羊牧场](src/scene_yodel_ranch_shop.cc) | 篮中只有一件物品、动物只有一岁时仍用复数。按数量选择单复数，补齐年龄数字与单位之间的空格。 |
| US | [养鸡场文本](text/us/scene_poultry_farm_shop_2.cc) | 不高兴被写成健康有问题。区分心情和疾病，并修正送客语的漏字。 |
| US | [牛羊交易](src/scene_yodel_ranch_shop.cc) | 出售牲畜时拼接牧场名的前后文不连贯，还错误地提醒玩家次日再来。改为从该牧场的畜棚领走牲畜。 |
| US | [杂货店](src/scene_supermarket.cc)和[果树园](src/scene_winery_shop.cc) | 杂货店的全部送货和部分送货提示颠倒，果树园两个分支共用一句。按实际随身携带的数量说明送全部还是只送剩余物品。 |
| US | [特别商人](text/us/scene_special_merchant_shop.cc)和[鸡祭](text/us/scene_chicken_festival_2.cc) | 更正询问是否还要购买时的拼写，删除鸡祭说明中反转句意的多余否定词。 |
| US | [动物悼念](src/game_scene.cc)和[消息](text/us/game_scene.cc) | 病死和自然死亡缺少对应死因。按原有分支分别说明疾病或年老，不改变动物寿命和状态。 |
| US | [赛马奖品](src/horse_race_medal_exchange.cc) | 空格单位也会消耗精灵条目，奖品列表可能超过 48 项。跳过空白后缀，保留实际字形。 |
| JP、US | [料理调味料](src/scene_cooking.cc) | 五行十列的文字需要 100 个图块，原先只预留 6 组共 96 个。改为 7 组。 |
| US | [料理材料](src/scene_cooking.cc)和[包装说明](text/us/scene_cooking_2.cc) | 包装礼物的说明中有错误的换行转义，还将完整描述追加到未用于显示的短前缀缓冲区。直接显示物品名和正确换行的说明。 |

## 指南、联动资料与信件

[指南目录](src/reference_guide.cc)按书号引用各地区的文章。US 的[阅读界面](src/scene_reference_page.cc)每次读两个字节。姓名标记若起于一对字节的第二位，例如书 085 的玩家姓名，原版会把标记当普通字符复制。修复遇到第二位的标记时只前进一个字节，并在遇到字符串结尾时停止。书 054 的日文标题另行去掉多余填充。这里没有更改存档姓名长度。

| 地区 | 书号 | 原版问题与修复 |
| --- | --- | --- |
| US | 008（[US](text/us/reference_guide/008_tool_and_item_controls.h)） | 操作说明中间有提前结束的空指针，移除后可读到后续条目。 |
| US | 009（[US](text/us/reference_guide/009_raising_crops.h)） | 秋季作物漏列地瓜，补入作物清单。 |
| JP、US | 010（[JP](text/jp/reference_guide/010_seasonal_crops.h)、[US](text/us/reference_guide/010_seasonal_crops.h)） | 依[成长表](src/field_data.cc)将魔术红草的四段天数从 3、2、2、2 改为 3、3、2、2。US 另将作物最后阶段由开花改为收获。 |
| US | 012（[US](text/us/reference_guide/012_how_to_cook.h)） | 料理结束后的说明与实际菜单选项不符，改为再做另一道料理。 |
| JP、US | 014（[JP](text/jp/reference_guide/014_sell_price.h)、[US](text/us/reference_guide/014_sell_price.h)） | 依[出货价格](src/item.cc)，JP 黄玉由 75 改为 70 G，红宝石由 78 改为 75 G。US 恢复三档鸡蛋和 50、60、80 G 的对应关系。 |
| JP、US | 015（[JP](text/jp/reference_guide/015_using_tools.h)、[US](text/us/reference_guide/015_using_tools.h)） | 依[锤击判定](src/field.cc)区分锤子的蓄力等级和石头大小。铜锤砸大石需三下，银锤砸大石需两下、巨石需六下。 |
| US | 021（[US](text/us/reference_guide/021_ngc_awl_profiles_sebastian.h)） 022（[US](text/us/reference_guide/022_ngc_awl_profiles_wally.h)） 024（[US](text/us/reference_guide/024_ngc_awl_profiles_hugh.h)） | 更正塞巴斯蒂安资料中的人物，把沃利的职业和经历与马拉松教练身份对应，补回休与凯特的童年经历。 |
| US | 026（[US](text/us/reference_guide/026_ngc_awl_profiles_samantha.h)） 028（[US](text/us/reference_guide/028_ngc_awl_profiles_galen.h)） 029（[US](text/us/reference_guide/029_ngc_awl_profiles_nina.h)） 030（[US](text/us/reference_guide/030_ngc_awl_profiles_daryl.h)） | 补回萨曼莎家庭教育、盖伦丧偶后生活、达里尔童年等段落，恢复相应解锁标记和妮娜资料的分段条件。 |
| US | 031（[US](text/us/reference_guide/031_ngc_awl_profiles_gustafa.h)） 040（[US](text/us/reference_guide/040_ngc_awl_profiles_griffin.h)） 047（[US](text/us/reference_guide/047_ngc_awl_profiles_hardy.h)） 051（[US](text/us/reference_guide/051_ngc_awl_profiles_nak.h)） | 区分祖先和本人经历，修正格里芬的背景、哈迪迁入盖伦旧居的先后关系，补回资料等级标记。 |
| JP、US | 054（[JP](text/jp/reference_guide/054_ngc_awl_profiles_player.h)、[US](text/us/reference_guide/054_ngc_awl_profiles_player.h)） | JP 玩家标题删去会随姓名一起展开的多余空格。US 将男主角、妻子和三个儿子的描述改为女主角、丈夫和儿子。 |
| JP | 055（[JP](text/jp/reference_guide/055_cookbook_1.h)） | 第一册食谱把锅写成了「なぺ」，修正为「なべ」（锅）。 |
| US | 058（[US](text/us/reference_guide/058_cookbook_4.h)） 063（[US](text/us/reference_guide/063_woodcutters_house.h)） 064（[US](text/us/reference_guide/064_clinic.h)） 070（[US](text/us/reference_guide/070_wons_shop.h)） | 更正牛奶拼写。扩建鸡舍后已有两台孵化器，诊所营业到下午四点，霍安的种子不会随季节换货。 |
| US | 085（[US](text/us/reference_guide/085_new_year_card_poultry_farm_player_and_rick.h)） | 玩家与里克结婚后，收件人应为玩家和里克，署名为莉莉雅与珀布莉。原文颠倒了里克和珀布莉的身份。 |
| US | 097（[US](text/us/reference_guide/097_new_year_card_basil_and_anna.h)） 115（[US](text/us/reference_guide/115_birthday_card_kai.h)） 134（[US](text/us/reference_guide/134_notice_marys_library_day_off_change.h)） | 年贺卡署名改为安娜，去掉凯的生日卡签名前多余制表符，图书馆休息日变更方向改为周一转周四。 |

## 人物、家庭和地点事件

下表使用女孩版脚本号。日美脚本共用事件入口时，地区栏标出实际需要修复的一侧。

| 地区 | 脚本 | 原版问题与修复 |
| --- | --- | --- |
| JP、US | 0018（[脚本](data/scripts/EventScript_0018_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupPopuriDialogue.script.c)） 0019（[脚本](data/scripts/EventScript_0019_LoveEvent_Rick_01_BlackHeart_ReceiveSpaBoiledEgg_FollowupLilliaDialogue.script.c)） | 里克黑心事件后，珀布莉和莉莉雅分别讲话时仍显示里克的名牌。改为各自的角色编号。 |
| US | 0031（[脚本](data/scripts/EventScript_0031_LoveEvent_Rick_NicknameChoice.script.c)） 0040（[脚本](data/scripts/EventScript_0040_LoveEvent_Kai_NicknameChoice.script.c)） | 选择里克的昵称后曾写入隐藏的日文值，改用玩家实际选中的英文昵称。凯确认昵称时补回好感图标。 |
| US | 0075（[脚本](data/scripts/EventScript_0075_NPCEvent_Popuri_IntroductionReturnChickenChoice.script.c)） | 送还鸡的对话中，珀布莉连续抗议两次。保留一次与当前表情对应的回答。 |
| US | 0110（[脚本](data/scripts/EventScript_0110_LocationInteraction_InspectPlantsAndSnowman.script.c)、[US](text/us/script/EventScript_0110_LocationInteraction_InspectPlantsAndSnowman.h)） 0359（[脚本](data/scripts/EventScript_0359_LocationInteraction_InspectFarmhouseMirrorOrUseShoppingMaster.script.c)、[US](text/us/script/EventScript_0359_LocationInteraction_InspectFarmhouseMirrorOrUseShoppingMaster.h)） | 换季前后的雪人和植物标签、使用购物道具时的余额不足提示仍会显示日文。改用已有英文条目。 |
| US | 0476（[US](text/us/script/EventScript_0476_ShopEvent_Won_LotteryAndShopChoice.h)） 0482（[脚本](data/scripts/EventScript_0482_ShopEvent_Supermarket_CurryPowderPurchase.script.c)、[JP](text/jp/script/EventScript_0482_ShopEvent_Supermarket_CurryPowderPurchase.h)、[US](text/us/script/EventScript_0482_ShopEvent_Supermarket_CurryPowderPurchase.h)） 0496（[脚本](data/scripts/EventScript_0496_ShopEvent_Blacksmith_OrderCounter.script.c)） | 霍安抽奖选项补英文。杂货店咖喱粉按实际单价由 100 G 改为 50 G。铁匠铺区分机器已经完成和格雷将要送货。 |
| US | 0580（[脚本](data/scripts/EventScript_0580_NPCEvent_HarvestGoddess_OfferingsAndMatchmakingChoices.script.c)） | 女神评价上次不喜欢的供品时调用了不对应的句子。改用该分支的负面评价。 |
| US | 0643（[脚本](data/scripts/EventScript_0643_FamilyEvent_Rick_SpouseBirthdayDinnerDialogueChoice.script.c)） 0692（[US](text/us/script/EventScript_0692_FamilyEvent_Gray_SpouseCollapse.h)） | 里克生日晚餐的两处生气回应补回生气头像。格雷倒下后的睡前对话补英文。 |
| US | 0718（[US](text/us/script/EventScript_0718_NPCEvent_Popuri_PlansLilliaBirthdayGift.h)） 0726（[US](text/us/script/EventScript_0726_NPCEvent_DukeAndManna_GrapeHarvestJobOffer.h)） | 去掉珀布莉准备生日礼物时多余的制表符。玩家拒绝帮忙且未邀请克里夫时，杜克应安慰玩家，不应欢迎未到场的克里夫。 |
| US | 0788（[脚本](data/scripts/EventScript_0788_NPCEvent_Carter_ChurchBackDoorMushroomSecretChoice.script.c)） 0804（[脚本](data/scripts/EventScript_0804_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe.script.c)、[US](text/us/script/EventScript_0804_NPCEvent_Popuri_BringsCustomersToKaiBeachCafe.h)） | 卡特说完后先关闭对话框，再让玩家作出反应。海之家事件按凯的两次发言拆开客人少和为厨艺辩护的台词。 |
| US | 0894（[US](text/us/script/EventScript_0894_FamilyEvent_Gourmet_FamilyCelebrationWithBirthdayGiftChoice.h)） 0929（[US](text/us/script/EventScript_0929_NPCEvent_VillageGirlsCookingRequest_MaryOrderChoice.h)） | 美食家的家庭庆祝对话中有外露的换行标记。玛丽收到不符要求的料理时有未译对白。分别恢复换行和英文回应。 |
| US | 0954（[US](text/us/script/EventScript_0954_RivalEvent_PopuriAndKai_01_BlackHeart_CookingForLillia.h)） 0994（[脚本](data/scripts/EventScript_0994_RivalEvent_MaryAndGray_01_BlackHeart_BlacksmithHandInjury.script.c)、[US](text/us/script/EventScript_0994_RivalEvent_MaryAndGray_01_BlackHeart_BlacksmithHandInjury.h)） 1018（[US](text/us/script/EventScript_1018_RivalEvent_ElliAndDoctor_03_GreenHeart_DoctorFallsIll.h)） | 删除凯怕冷台词末尾超出行宽的空格。格雷受伤时，赛巴拉责备的是格雷。医生生病时用妻子比喻艾利，原文误写母亲。 |
| US | 1061（[US](text/us/script/EventScript_1061_NPCEvent_Rick_DialogueAndGiftResponses.h)） 1065（[脚本](data/scripts/EventScript_1065_NPCEvent_Cliff_DialogueAndGiftResponses.script.c)、[US](text/us/script/EventScript_1065_NPCEvent_Cliff_DialogueAndGiftResponses.h)） | 里克谈到卡莲时补回英文。克里夫称赞琳和说琳像妹妹是两段不同回应，各自恢复对应含义。 |
| US | 1067（[脚本](data/scripts/EventScript_1067_NPCEvent_Doctor_DialogueAndGiftResponses.script.c)） | 医生的星夜祭邀请连续弹出两组选项。只保留一次英文选择，沿用原接受和拒绝分支。 |
| US | 1077（[US](text/us/script/EventScript_1077_NPCEvent_Jeff_DialogueAndGiftResponses.h)） 1081（[US](text/us/script/EventScript_1081_NPCEvent_Ann_DialogueAndGiftResponses.h)） 1083（[脚本](data/scripts/EventScript_1083_NPCEvent_Basil_DialogueAndGiftResponses.script.c)、[US](text/us/script/EventScript_1083_NPCEvent_Basil_DialogueAndGiftResponses.h)） 1096（[US](text/us/script/EventScript_1096_NPCEvent_Gray_DialogueAndGiftResponses.h)） | 补译杰夫收到香水及格雷招呼玩家的台词，修正琳和格雷的英文错字。巴基尔家二楼雨天再次交谈应谈雨水，原版误用晴天台词。 |
| US | 1382（[US](text/us/script/EventScript_1382_FestivalEvent_StarryNight_WithPopuriFamily.h)） | 里克和卡莲已婚时，卡莲解释自己和丈夫一起过星夜祭的台词仍为日文。按该婚姻条件补译。 |

## 电视节目与问答

| 地区 | 脚本 | 原版问题与修复 |
| --- | --- | --- |
| US | 0365（[US](text/us/script/EventScript_0365_TV_MainMenuAndProgramDispatcher.h)） 0549（[脚本](data/scripts/EventScript_0549_TV_EntertainmentChannel.script.c)、[US](text/us/script/EventScript_0549_TV_EntertainmentChannel.h)） | 选集和娱乐频道菜单仍有日文标题及选项。补英文并保留集数变量。 |
| JP、US | 1104（[JP](text/jp/script/EventScript_1104_TV_CardCollectorChisato.h)、[US](text/us/script/EventScript_1104_TV_CardCollectorChisato.h)） | 集卡节目所说的 156 种与节目其余内容不符，改为 186 种。US 另修正发行时间、牛奶卡种类及前后矛盾的回答。 |
| US | 1105（[US](text/us/script/EventScript_1105_TV_MyDearPrincess.h)） 1106（[US](text/us/script/EventScript_1106_TV_DuelingChefs.h)） | 魔王有翅膀和尾巴，原文误用否定。料理节目把对应配方的砂糖写成盐。 |
| US | 1107（[US](text/us/script/EventScript_1107_TV_FairyAndMeHisStory.h)） 1109（[US](text/us/script/EventScript_1109_TV_FishingHour.h)） | 修复箱子说明中外露的换行标记。钓鱼节目说的是钓者擅长的三种料理，原文误说成鱼的用途，并拼错钓手称呼。 |
| JP、US | 1110（[脚本](data/scripts/EventScript_1110_TV_F314MGrandPrix.script.c)、[JP](text/jp/script/EventScript_1110_TV_F314MGrandPrix.h)、[US](text/us/script/EventScript_1110_TV_F314MGrandPrix.h)） | 按三季各十场重算积分、并列名次和升降方向，并核对解说、出赛名单和预告。详见下文。 |
| US | 1111（[脚本](data/scripts/EventScript_1111_TV_HarvestGoddessRockPaperScissors.script.c)、[JP](text/jp/script/EventScript_1111_TV_HarvestGoddessRockPaperScissors.h)、[US](text/us/script/EventScript_1111_TV_HarvestGoddessRockPaperScissors.h)） | 猜拳菜单的剪刀和布与返回值顺序不符。按石头、剪刀、布排列选项，使显示和判胜逻辑一致。 |
| US | 1113（[脚本](data/scripts/EventScript_1113_TV_HarvestTheater.script.c)、[US](text/us/script/EventScript_1113_TV_HarvestTheater.h)） | 春秋共用的节目表只有 29 个日期入口，第 21 日缺失。补上该日并调用已有内容，去除剧中多余的制表符。 |
| US | 1114（[US](text/us/script/EventScript_1114_TV_LifeOnTheFarm_Advanced.h)） 1117（[US](text/us/script/EventScript_1117_TV_MechabotUltror.h)） 1118（[US](text/us/script/EventScript_1118_TV_MechabotGenesis.h)） | 鸡舍扩建说明的尾空格超过行宽，其他节目夹有无效制表符。保留正常换行，清掉多余填充。 |
| JP、US | 1115（[JP](text/jp/script/EventScript_1115_TV_LifeOnTheFarm_Beginner.h)、[US](text/us/script/EventScript_1115_TV_LifeOnTheFarm_Beginner.h)） | 新手节目误称初始体力为 100、上限可翻倍。按初始 150、上限 250 调整，US 相应改为约增加 66.67%。 |
| JP | 1116（[JP](text/jp/script/EventScript_1116_TV_AaronChanges.h)） | 两处对白重复读取第二个文本变量，改为读取已设置的第三个变量。 |
| JP、US | 1119（[脚本](data/scripts/EventScript_1119_TV_MineralTownFriends_CharacterProfiles.script.c)、[JP](text/jp/script/EventScript_1119_TV_MineralTownFriends_CharacterProfiles.h)、[US](text/us/script/EventScript_1119_TV_MineralTownFriends_CharacterProfiles.h)） | 莉莉雅的生日误用了里克的秋 27 日，改为春 19 日。US 把里克的季节改回秋季，并为纳皮使用独立介绍，避免读到其他小精灵的资料。 |
| US | 1127（[US](text/us/script/EventScript_1127_TV_MineResearchGroup.h)） | 楼梯从地下 255 层继续向下，原文误指通往地下 255 层。只修正文意。 |
| JP、US | 1131（[脚本](data/scripts/EventScript_1131_MinigameEvent_OneHundredQuestionQuiz.script.c)、[JP](text/jp/script/EventScript_1131_MinigameEvent_OneHundredQuestionQuiz.h)、[US](text/us/script/EventScript_1131_MinigameEvent_OneHundredQuestionQuiz.h)） | 问答的姓名长度和部分轮换选项与正确答案槽不符。按各版输入上限和选项顺序修复，另修 US 漏文及拼写。 |

### 赛车积分与预告

每季单独累计，前六名按 10、6、4、3、2、1 分计分。名次等于严格高于该车手的参赛人数加一。并列时共享名次，后续车手的名次仍计入前面所有人。方向与上一场的名次比较。

- US 第 8 场黛西累计 39 改为 38。第 18 场第三名的单场加分由 6 改为 4，累计 38 已正确，保留原值。
- 两版第 27 至 30 场紫罗兰的累计分由 8、8、10、10 改为 9、9、11、11。联动更正并列名次、名次箭头和对应解说。
- 第三战日文解说误将已退赛的车手报为第二名。结合赛果校正车手，并核对其他场次的亲属称呼、休赛原因和车型说明。
- US 预告中混用了不同场次的内容。按节目日期将错误引用的第 3 场和第 30 场片段分别改为第 23 场和第 20 场，保留各季原有赛程。

### 百题问答

第 1 题的正确答案按姓名上限分别显示 JP 6、US 12。题目会轮换六个选项，修复需要同时核对每种排列中的答案位置，不能只替换第一行文字。

对照题目与选项修复第 5、6、9、10、15、16、19、29、30、36、40、70、101、170、251、254、255 题涉及的选项引用。US 另补回缺失的虹鳟选项，清理日期、百分比和卡片数量中的残留日文、制表符和错字。
