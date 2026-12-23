#ifndef GUARD_CONSTANTS_VARS_H
#define GUARD_CONSTANTS_VARS_H

/* Core calendar/time, player-condition, farm-facility, storage, and inventory
 * variables. FoMT's VarGet dispatch reads the player's stored birthday and
 * calls the Farmer stamina/fatigue, FarmHouse, Coop, Barn, and Rucksack
 * getters for the IDs below. MFoMT-US and MFoMT-JP retain equivalent dispatch
 * cases for the proven core fields in this range. Vanilla scripts use
 * 8/9 to exclude the player's birthday from other calendar events and use
 * 10-12 for stamina-percentage and fatigue dialogue. The field handlers add
 * one or six units to ID 40 for branches or stumps, while the beehive script
 * reads ID 43 before harvesting and the daily farm update restores it. ID 13
 * is the Mystic Berry state set by ObtainMysticBerry; its Farmer fatigue path
 * halves positive fatigue gain after acquisition. IDs 17-19 are the Mountain,
 * Town, and Seaside Cottage ownership bits. The two event callables set bits 0
 * and 2 respectively, while the Town Cottage inspection/purchase path reads
 * bit 1. FoMT source and both MFoMT ROM regions preserve this ordering.
 * IDs 45-52 expose the step counter, child age/walking state and birthday,
 * days since the pregnancy event, and the stored wedding date. From ID 54 onward the
 * two game families diverge: FoMT enumerates six final player-event timer
 * accessors and five final rival-event timers, whereas MFoMT enumerates eight
 * bachelor player-event accessors and five rival timers. The player-event
 * accessor first requires the final player-event count (5), but then calls a
 * bugged native getter that reads the rival-event timer; the rival accessor
 * requires count 4 and reads that same timer normally. The duplicate eight-
 * byte getter bodies are independently present in all four ROMs. The public
 * names therefore expose the bug instead of pretending that the inaccessible
 * player-event timer was returned. The following dog and horse accessors are
 * shifted by two slots in MFoMT. FoMT source establishes the field contract;
 * MFoMT-US and MFoMT-JP native dispatches independently confirm the character
 * order, duplicate getter behavior, and shifted animal fields. FoMT ID 53
 * records whether Ann, Karen, or Popuri
 * continues helping her family business after marriage; MFoMT retains a
 * native field at the corresponding slot but lacks equivalent script evidence
 * and names only the roster byte accessed by this ID.
 * Heart-event states use the active variable ID and candidate progress.
 * Separate *_RESPONSE fields hold the player's answer. MFoMT 98 only
 * selects Doug's follow-up dialogue and has no script writer.
 * MFoMT 86, 94, 96 and 115 have no script access. The native schedules
 * for Stu and May check 86 independently of the surrounding heart events.
 * MFoMT-US/JP Ghidra VarGet tables independently confirm every physical slot from 72 through 120.
 * The five rival-couple groups are likewise named from their four concrete
 * event writers followed by the wedding writer. MFoMT shifts the whole family
 * by eight slots. Rick and Karen alone have a second wedding entry in which
 * Popuri introduces the ceremony; it remains a distinct state field in both
 * games. Neutral event numbers are retained because the local source and ROM
 * evidence proves order and participants, but not an official heart-color
 * label for every rival stage.
 * Each rival wedding then has two boolean control fields. `*_DEFERRED` is set
 * when the player answers “not now”, suppresses the first invitation, and
 * installs the after-work attendance choice. `*_MISSED` is set only when the
 * active wedding reaches the overnight “cannot go outside” cleanup; the next
 * daily update clears it, applies the missed-wedding friendship penalty, and
 * finalizes the couple as married. All four script sets use the same behavior.
 * The first shared town-event block starts at 226 in FoMT and 234 in MFoMT.
 * Matching US/JP dispatchers and event writers prove the same eight-slot
 * gender shift for the festival announcement, collapse recovery, Lillia/Rick/
 * Popuri/Kai family events, Joanna's phone calls, Saibara's visits to Ellen,
 * and Gray's friendship event with Kai. Unused holes remain deliberately
 * unnamed instead of being inferred from adjacency.
 * FoMT 293 and MFoMT 301 are Cliff's collapse-followup delay counters. Their
 * respective daily scripts increment the counter while the adjacent followup
 * state is 1 and complete that state after the counter has passed 2.
 * FoMT 275 and MFoMT 283 are the same extra read-only eligibility gate in
 * Ellen's yarn-gift path: both regions require the slot to equal zero before
 * calling the stocking-knitting event. No vanilla script writes either slot,
 * and the event separately writes VAR_FARMHOUSE_HAS_STOCKING and
 * VAR_ELLEN_KNITS_STOCKING_EVENT_STATE. Its production cause remains unknown,
 * but its sole proven consumer supports the narrower behavioral name
 * VAR_ELLEN_STOCKING_YARN_SPECIAL_RESPONSE_BLOCKED: when set, yarn falls back
 * to the ordinary favorite-gift response. It must not be named as either of
 * those neighboring storage concepts. FOMT
 * Studio's FoMT flag database also leaves physical slot 275 (`0x113`) as the
 * generic `Flag_0x113`; its similarly numbered animation and script tables are
 * different ID domains and provide no variable semantics. The native
 * VarGet dispatchers store an indirect pointer to the first table entry; using
 * that real base and following the shared accessors proves a one-bit field
 * in all four targets: FoMT save byte 0x217C bit 7, MFoMT byte 0x2195 bit 5.
 * The FoMTScript C boolean binding and behavioral name do not imply a producer or
 * broader event identity.
 * A complete scan of all four vanilla script sets finds no other semantic
 * event producer for a still-unknown event-range slot. Their apparent repeated
 * reads come from the shared event guard used by shops, the Teleport Stone
 * and other interactions. It checks each candidate event field for value 1.
 * FoMT slot 449 has one additional write in both regions: the daily world-state
 * reset clears it to zero together with the surrounding seasonal-event fields.
 * That reset establishes daily event-state storage, but neither it nor the
 * generic guard identifies the owning event.
 * FoMT 420 and MFoMT 464 are the Harvest Festival active lifecycle fields.
 * Festival setup writes 1, normal completion or the following daily rollover
 * writes 2, and an aborted pre-judging exit can restore 0.
 * FoMT 423 and MFoMT 467 are boolean slots immediately after their respective
 * Harvest Festival blocks. Both daily-reset scripts clear them, but no retail
 * script reads either slot or writes a nonzero value. A FoMT native aligned-
 * literal/reference scan likewise finds no direct bit-4 consumer or producer
 * outside the generic accessors. The native VarGet/VarSet tables independently
 * prove that FoMT-US slot 423 is save offset 0x21A0 bit 4 and MFoMT-US slot
 * 467 is save offset 0x21C1 bit 4. Their JP counterparts independently mask
 * the same slots to one bit and store them at bit 4 of offsets 0xA0 and 0xC1
 * respectively in the region-specific save substructure. Physical position
 * and reset grouping still do not prove that either stores a festival result.
 * Both use VAR_DAILY_RESET_EVENT_FLAG with a boolean domain.
 * The four gaps immediately after the special-spouse family blocks are not
 * omitted table entries. FoMT 381-383/385 and MFoMT 411-413/415 each have
 * real two-bit VarGet/VarSet storage handlers. The complete vanilla script
 * corpora only read them through the generic "any event active" guard and
 * contain no individual writer that establishes their meaning. MFoMT-US
 * Ghidra additionally confirms the packed save fields at 0x21B6-0x21B7,
 * while MFoMT-JP independently retains valid handlers despite its regional
 * save-layout packing difference. Their names describe the guard,
 * leaving their individual event identities open.
 * Thanksgiving uses different physical layouts in the two games. In FoMT,
 * 386-390 record the five spring gift exchanges, while 438-447 alternate a
 * candidate's winter visit lifecycle with the pending received-gift marker.
 * In MFoMT, 421-425 record exchange completion for the five standard
 * bachelors, while 428-433 are per-character interaction states reused by
 * winter visits and reciprocal-gift dialogue; the latter group therefore is
 * intentionally not described as a simple boolean visit flag.
 * Two later runtime fields retain the same meaning at gender-specific IDs.
 * GAMECUBE_LINK_LEVEL is the Harvest Goddess mediated GBA/GameCube link
 * progress accumulator (capped at 138 in FoMT and 158 in MFoMT).
 * SHARED_CALLED_SCRIPT_ARGUMENT is the explicit integer channel used to pass
 * context through argument-free JumpToScript calls; it is transient plumbing,
 * not a persistent story flag.
 * Starry Night is modeled separately. FoMT has five invitation and five
 * candidate-household event fields plus the married farmhouse event. Its next
 * fields are Thomas's winter-25 stocking visit state and route token, followed
 * by the New Year's Eve noodle and New Year sunrise event states. MFoMT has ten
 * invitation fields, five female-friend household
 * events, a shared married-spouse farmhouse event, and five ordered bachelor
 * event slots. Slot 518 is Kai's position immediately before the independently
 * written Cliff, Doctor, Rick, and Gray fields. The daily reset and global
 * event-active guard preserve it even though vanilla winter scheduling leaves
 * no script writer for Kai's reserved event state.
 * FoMT fields 467-481 are one-time recipe-teaching states. Each corresponding
 * character dialogue checks the field, friendship threshold, gift category,
 * and first-gift status before teaching a recipe and setting the field.
 * FoMT fields 482-495 are the television series/program cursors advanced by
 * the Friday daily update. The Harvest Goddess number game also advances its
 * own cursor while a session is being played; Fishing Hour combines its
 * four-entry cursor with the current season.
 * FoMT fields 513-524 guard one-time local GameCube-link milestones. Each is
 * set alongside SetLocalLinkMilestone after its concrete completion predicate
 * succeeds. Slot 523 intentionally describes the shipped predicate literally:
 * it checks mountain cottage twice and seaside cottage once, not town cottage.
 * Received link milestones 39-48 set FoMT fields 496-505 as pending one-shot
 * dialogue notifications for Van, Lou/Ruby, seven named villagers, or the Harvest
 * Sprites. Field 506 separately queues Van's next album-unlock dialogue.
 * Fields 508 and 510 track Lou/Ruby recipes learned and pending respectively.
 * Field 507 brackets a single link-level/recipe update and is independently
 * identified as the GameCube sync-active field. Field 509 is the pending
 * Lou/Ruby reward-dialogue counter: the dialogue checks its quantity and
 * decrements it after handling a pending reward, as MFoMT does with 595.
 * This consumer-side name does not imply that the external link writer's
 * complete update contract has been established. Fields 511-512 enable the Van
 * and Lou/Ruby introduction events after the corresponding received milestones.
 * The script-visible Jewel of Truth acquisition guards are named by their
 * exact source: refrigerator, calendar, bookshelf, Harvest Goddess math quiz,
 * dog house, street lamp, and water tank. Native merchandise handlers further
 * identify 527 as the 1,000-medal horse-race prize and 528 as Won's item-ID
 * 0x27 offer costing 50,000G.
 * FoMT fields 535-571 and MFoMT fields 627-663 are the unlock levels for the
 * 37 A Wonderful Life profiles shown by farmhouse bookshelf
 * reference pages 18-54. Their names follow the explicit ShowReferencePage
 * argument and the ReferencePageId table, not a positional character guess.
 * The profile-text filter independently maps page marker 32 (Child) to FoMT
 * field 536 and MFoMT field 628 in both regions; the catalogue menu does not
 * expose a separate selectable Child row, but the stored unlock field is real.
 * FoMT daily interaction fields 572-579 cover the day-start golden-lumber
 * snapshot, once-per-day Harvest Goddess/Kappa offerings, their cyclic reward
 * counters, daily confession use, farmhouse entry, and the confessional
 * blessing required by the Harvest Goddess proposal. The offering counters
 * are cyclic cumulative counters, not uninterrupted-day streaks.
 * FoMT fields 581-585 are transient rival-wedding routing states, one for
 * each couple. The event dispatcher sets one when the final rival wedding is
 * due but cannot enter its normal branch immediately; church/entrance routing
 * consumes it, and the daily rollover either clears it after attendance or
 * finalizes the marriage. Field 586 counts elapsed wedding anniversaries and
 * gates the fiftieth-anniversary event. Fields 587-588 guard the one-time
 * Power Berries awarded for winning the horse race and Frisbee tournament.
 * Field 589 is Zack's eight-entry cyclic advice cursor when the shipping bin
 * is empty.
 * FoMT 466 and MFoMT 527 are write-only New Year sunrise scene markers. The
 * byte-identical event position writes 1 after the player reaches the viewing
 * point and immediately before the sunrise-effect callables. Complete vanilla
 * script access and MFoMT native storage-reference analysis find no reader, so
 * the name deliberately describes the observed write rather than claiming the
 * field enables or controls the effect.
 * MFoMT fields 523-526 mirror the verified Thomas stocking visit, route token,
 * New Year's Eve noodle festival, and New Year sunrise lifecycles. Fields
 * 528-532 are the three-state introduction-event lifecycles for Karen, Popuri,
 * Ann, Mary, and Elli.
 * MFoMT fields 533-547 are the same fifteen one-time character recipe lessons
 * as FoMT at their girl-version positions. Fields 548-561 are the corresponding
 * television series/program cursors; both MFoMT regions use the same order.
 * Received MFoMT link milestones 39-48 queue the same ten one-shot dialogue
 * notifications as FoMT in fields 562-571. Later milestones 49-60 use a second
 * topic-specific dialogue family in fields 572-583: Thomas/cooking records,
 * Murrey, the strange forest creature, the valley lizard, Tartan, Hugh's track
 * record, Takakura, Cody, the land turtle, the Chihuahua, Griffin, and the
 * moving teddy bear. The names describe the actual English dialogue topics.
 * MFoMT field 593 is the same GameCube-link update critical-section marker as
 * FoMT 507: both scripts write 1 immediately before updating Lou/Ruby's pending
 * recipe count and restore 0 immediately afterward. Fields 592, 594-596, and
 * 597-598 hold Van's album notification, Lou/Ruby's learned/reward/pending recipe
 * counts, and the Van/Lou-or-Ruby introduction gates. Field 595 is externally
 * read as Lou/Ruby's pending reward-dialogue count. Fields 599-610 are the common local-link milestone guards; 611-615
 * add MFoMT's ten-win guards for Frisbee, horse, chicken, cow, and sheep
 * contests. Field 616 advances Thomas's cooking-record response sequence.
 * The underlying capped win counters are 682-687 in Frisbee, horse, chicken,
 * cow, sheep, and cooking-festival order.
 * MFoMT fields 416-420 are the Spring Thanksgiving cookie exchanges with
 * Karen, Popuri, Mary, Elli, and Ann. Field 434 is Gourmet's corresponding
 * interaction state. Fields 437, 448-449, and 466 are the horse-race session,
 * Frisbee-tournament session/result, and Harvest Festival session phase.
 * Cooking Festival fields 443-445 record whether the player entered, the
 * native six-level dish rating returned by GetCookingFestivalDishRating, and
 * the entered dish's ItemFoodId used to draw its judging-table icon.
 * Fields 689-696 cover the Queen of the Night offering counter, four proven
 * achievement guards, Gourmet's monthly lunch/dinner visits, and the girls'
 * sleepover. Fields 698-702 are the five girls' cooking-request states;
 * 703-704 and 706-707 are Won-event and hundred-question-quiz completion
 * guards. Fields 709-717 record completion of the nine MFoMT television
 * dramas, and 718-720 count large, medium, and small fish in the pond.
 * Scripts do not access slots 697 or 705. The farm degree counts slot 705 for 100 event points.
 * MFoMT 690 is also independently linked to the native recipe writer in both
 * regions: after recording a successful recipe, it compares the number of
 * marked records with the stored recipe-list count and sets the completion
 * byte when equal. VarGet(690) reads that same byte. This is a recorded
 * completion latch, not a fresh count comparison on every VarGet, and the
 * FoMT recipe writer does not have this additional completion update.
 * MFoMT fields 478-480 are the three Pumpkin Festival child-visitor
 * lifecycles for May, Stu, and Popuri. Field 481 is the married farmhouse
 * Pumpkin Festival event, and 492 is the married farmhouse Winter
 * Thanksgiving gift event. Field 500 gates Thomas's Winter 23 delivery of
 * Starry Night invitation letters and is completed before he presents the
 * eligible letters. US and JP use the same slots and the same 0=inactive,
 * 1=running, 2=completed lifecycle.
 * Fields 483, 485, 487, 489, 491, and 493-499 record the player's Winter
 * Thanksgiving gift interaction with Popuri, Ann, Elli, Karen, Mary, Kai,
 * Cliff, Doctor, Rick, Gray, Won, and Gourmet in that physical order; the
 * unused gaps remain explicit unknown fields. The shipped Kai dialogue
 * checks Karen's 489 field while selecting its special chocolate response but correctly writes
 * Kai's 493 field afterward. This cross-read is preserved as an original game
 * behavior and is not used to merge the two symbols.
 * FoMT field 250 and MFoMT field 258 record Cliff's permanent winery
 * employment after the corresponding event. Their writers and the surrounding
 * eight-slot event-family shift independently establish the shared meaning.
 * FoMT 412-413 are the cow-festival session and the player's contest result.
 * MFoMT's script-visible Jewel of Truth guards are 618 and 621-626, matching
 * the same seven physical sources as FoMT; native-only 619-620 identify the
 * horse-race prize exchange and Won purchase respectively.
 * Fields 664-670 are the girl-version positions of the day-start golden-lumber
 * snapshot, Goddess/Kappa offering flags and cycles, confession use, and
 * farmhouse entry. Field 671 is specifically the church blessing required for
 * proposing to Kappa. Fields 673-677 are the five rival-wedding routing states,
 * followed by the anniversary count, horse/Frisbee Power Berry guards, and
 * Zack's empty-bin advice cursor in 678-681.
 *
 * 核心日期/时间、玩家状态、农场设施、库存和背包变量。FoMT 的 VarGet
 * 分发表会读取玩家生日，并调用 Farmer 体力/疲劳、FarmHouse、Coop、Barn
 * 和 Rucksack getter；MFoMT-US 与 MFoMT-JP 在此范围保留逐条指令完全相同的
 * 分支。原版脚本用 8/9 在其他日历事件中排除玩家生日，用 10-12 选择体力百分比
 * 与疲劳对话。编号 13 是 ObtainMysticBerry 设置的神秘果实状态；获得后，Farmer
 * 疲劳路径会把正疲劳增量减半。编号 17-19 依次是山中、镇上和海边别墅的所有权
 * 位：两个事件 callable 分别设置第 0、2 位，镇上别墅的查看/购买路径读取第 1 位；
 * FoMT 源码与 MFoMT 两个地区 ROM 都保持这一顺序。田地处理器会在处理树枝/树桩
 * 时分别向编号 40 增加 1/6 份木材；蜂巢脚本会在采蜜前读取编号 43，农场每日
 * 更新会重置它。
 * 编号 45-52 依次公开步数、孩子年龄/学步状态与生日、怀孕事件后的天数及保存的
 * 婚礼日期。从编号 54 起男女版发生分歧：FoMT 依次提供六位结婚候选人的最终
 * 玩家事件计时访问器和五组最终情敌事件计时；MFoMT 则提供八位男性候选人的
 * 玩家事件访问器及五组情敌事件计时。玩家事件访问器会先要求玩家事件计数达到
 * 最终状态 5，却随后调用一个错误的原生 getter，实际读取情敌事件计时；情敌事件
 * 访问器要求计数达到 4，并正常读取同一个计时字段。四个 ROM 中都独立存在两份
 * 完全相同的八字节 getter 函数体。因此公开名称明确暴露该 bug，不再伪装成能够
 * 读取实际上没有返回的玩家事件计时。其后的狗与马字段在 MFoMT 中整体后移两个
 * 槽。FoMT 源码确认字段契约，MFoMT-US/JP 原生分发表又分别确认人物顺序、重复
 * getter 行为和动物字段偏移。FoMT 的编号 53 记录 Ann、Karen 或 Popuri
 * 婚后是否继续帮助各自的家庭生意；MFoMT 对应位置虽有原生字段，却没有等价的
 * 脚本证据，因此女孩版仅标明名册尾部字节。
 * 爱情事件的状态取决于活动变量编号和候选人的事件进度。另存的玩家回答使用
 * *_RESPONSE。女孩版 98 只用于选择 Doug 的后续台词，没有脚本写入。
 * 女孩版 86、94、96、115 均没有脚本访问。Stu 和 May 的原生日程单独检查 86。
 * MFoMT-US/JP 的 Ghidra VarGet 表又分别确认了
 * 72 到 120 的全部物理槽位。五组竞争情侣也由四个实际事件写入点
 * 加随后的婚礼写入点逐组命名；MFoMT 将整组编号后移八个槽。只有 Rick/Karen
 * 另有一个由 Popuri 引出婚礼的入口，因此两个游戏都保留独立字段。本地源码和
 * ROM 能确认事件顺序及参与人物，但不足以证明每一阶段的官方心色称呼，所以这里
 * 有意使用中性的事件序号。每组竞争情侣婚礼随后还有两个布尔控制字段：玩家回答
 * “现在不参加”时设置 `*_DEFERRED`，它会跳过首次邀请并安装下班后的再次询问；
 * 只有进行中的婚礼拖到过夜、进入“现在不能外出”的清理路径时才设置 `*_MISSED`。
 * 次日更新会清除此值、扣除缺席婚礼的友好度并把情侣婚姻状态最终写成已婚；四套
 * 脚本的行为一致。第一组共通城镇事件变量在 FoMT 从 226 开始，在 MFoMT 从 234
 * 开始。US/JP 对应的派发脚本和事件写入脚本共同确认：节日当日通知、昏倒恢复、
 * Lillia/Rick/Popuri/Kai 家庭事件、Joanna 电话、Saibara 探望 Ellen，以及 Gray
 * 与 Kai 的友情事件都遵循相同的男女版八槽偏移。未使用的间隙有意不命名，不凭
 * 相邻编号推测语义。FoMT 293 与 MFoMT 301 是 Cliff 昏倒后续事件的等待日计数；
 * 各自的每日脚本会在相邻后续状态为 1 时递增计数，并在计数超过 2 后完成该状态。
 * FoMT 275 与 MFoMT 283 是 Ellen 收到毛线时使用的同一项额外只读资格门控：
 * 两个地区版本都要求该槽为 0，才会调用编织袜子事件。四套原版脚本均不写入
 * 该槽，而事件本身另行写入 VAR_FARMHOUSE_HAS_STOCKING 与
 * VAR_ELLEN_KNITS_STOCKING_EVENT_STATE。因此，在原生生产者和值域契约得到证实
 * 之前，仍不能推断它由哪个流程设置；但唯一已证实的消费者足以采用更窄的行为名
 * VAR_ELLEN_STOCKING_YARN_SPECIAL_RESPONSE_BLOCKED：该位为真时，毛线会退回普通
 * “最喜欢礼物”响应。该名称不能被解释为上述任一相邻存储概念。FOMT
 * Studio 的 FoMT 标记数据库同样只把物理槽 275（`0x113`）记为通用
 * `Flag_0x113`；其中同编号的动画表和脚本表属于不同 ID 域，不能提供变量语义。
 * 原生 VarGet 分派器保存的是指向首个表项的间接指针；按该真实表首对齐后可证明：
 * 跟踪共享读写辅助函数后，四版均为一位字段：FoMT 为存档字节 0x217C 的位 7，
 * MFoMT 为字节 0x2195 的位 5。FoMTScript C 的布尔绑定不代表已证实具体事件归属。
 * 对四套原版脚本的完整扫描没有发现其他尚未命名事件区间槽的明确事件生产者。
 * 商店、飞行石和其他交互使用共同的事件判定，逐项检查候选字段是否为 1。
 * FoMT 的 449 另有一处写入，每日重置会将它与附近的季节事件字段一起清零。
 * 该写入能证明它是每日事件状态存储，却仍不能确定具体归属哪个事件；因此它与
 * 通用保护条件都不足以支持按相邻编号命名，这里只标明每日清零和事件判定用途。
 * FoMT 420 与 MFoMT 464 是收获祭事件生命周期字段：节日场景初始化时写入 1，
 * 正常结束或随后每日更新时写入 2，评审前中止离场时可以恢复为 0。
 * FoMT 423 与 MFoMT 467 是紧随各自收获祭字段块之后的布尔槽。每日重置脚本会
 * 清零两者，但四套零售脚本都不读取它们，也不写入非零值；对 FoMT 原生对齐
 * 字面量与引用的扫描同样没有在通用访问器之外找到 bit 4 的直接消费者或生产者。
 * 原生 VarGet/VarSet 表分别证明 FoMT-US 槽 423 位于存档偏移 0x21A0 的 bit 4，
 * MFoMT-US 槽 467 位于存档偏移 0x21C1 的 bit 4；对应 JP 版本也各自独立将同一槽
 * 限制为一位，并分别写入地区版存档子结构偏移 0xA0、0xC1 的 bit 4。物理位置和
 * 重置分组仍不足以证明其中任一个保存“收获祭结果”。因此两作均使用
 * VAR_DAILY_RESET_EVENT_FLAG，并保留布尔取值域。
 * 特殊配偶家庭事件块后紧接的四个空缺并不是变量表漏项。FoMT 的 381-383、385
 * 与 MFoMT 的 411-413、415 都有真实的二位宽 VarGet/VarSet 存储处理器；四套
 * 原版脚本只在“任意事件正在进行”的总保护条件中读取这些槽，没有能够证明具体
 * 语义的独立写入点。Ghidra 进一步确认 MFoMT-US 将其打包在存档偏移
 * 0x21B6-0x21B7，而 MFoMT-JP 虽有地区版存档打包差异，也独立保留有效处理器。
 * 因此只标明事件判定用途，不能按相邻的配偶或节日字段猜测命名。
 * 感恩祭在两个游戏中采用不同的物理布局：FoMT 的 386-390
 * 记录五位候选人的春季送礼，438-447 则按人物交替存放冬季登门事件生命周期与
 * “已经收到礼物、等待回礼”标记；MFoMT 的 421-425 记录五位常规男候选人的
 * 互赠完成状态，428-433 是按人物保存的交互状态，同时被冬季登门及回礼对话
 * 复用，因此后者不能错误描述成单纯的布尔登门标记。
 * 两个更靠后的运行时字段在男女版使用不同编号但保持相同语义：
 * GAMECUBE_LINK_LEVEL 是由女神界面维护的 GBA/GameCube 联动进度累计值（FoMT
 * 上限 138，MFoMT 上限 158）；SHARED_CALLED_SCRIPT_ARGUMENT 是无参数
 * JumpToScript 调用之间显式传递整数上下文的临时通道，不是持久剧情 Flag。
 * 星夜祭也按男女版分别建模：FoMT 有五个邀请状态、五个候选人家庭事件状态，
 * 以及一个婚后自宅事件；随后依次是 Thomas 冬 25 日袜子送礼事件及其离场路线
 * 标记、除夕荞麦面祭事件和元旦日出事件。MFoMT 有十个邀请状态、五个女性朋友
 * 家庭聚餐事件、一个婚后自宅配偶事件，以及五个按顺序排列的男候选人事件槽。
 * 518 是 Kai 的位置，紧接其后的是已有独立写入脚本的 Cliff、Doctor、Rick 与
 * Gray。虽然原版冬季日程没有为 Kai 留下脚本写入点，每日重置与全局“事件进行
 * 中”互斥检查仍保留这个预留事件状态槽。
 * FoMT 的 467-481 是一次性料理教学状态：对应人物的对话会先检查该字段、友好度
 * 门槛、礼物类别及当日首次送礼状态，讲授料理后再设置相应字段。
 * FoMT 的 482-495 是由周五每日更新推进的电视连续剧／节目游标。女神猜数字节目
 * 在单次游玩期间还会推进自己的游标；Fishing Hour 则把四项游标与当前季节组合。
 * FoMT 的 513-524 用于防止本地 GameCube 联动里程碑重复登记；每个字段都在相应
 * 完成条件成立并调用 SetLocalLinkMilestone 时写入。523 严格按原版实际条件命名：
 * 脚本检查山中别墅两次和海边别墅一次，并未检查镇上别墅。
 * 收到联动里程碑 39-48 后，FoMT 的 496-505 会分别排队 Van、Lou／Ruby、七位村民或
 * 小矮人的一次性联动对话；506 单独排队 Van 的下一张唱片解锁对话。508 与 510
 * 分别记录已学会及待领取的 Lou／Ruby 料理；507 会包围一次联动等级／料理更新，且
 * 外部状态表独立确认其为 GameCube 同步活动字段。509 是 Lou／Ruby 待处理奖励对话
 * 计数：对话判断数量并在处理待领取奖励后减一，MFoMT 的 595 也有相同的消费方式。
 * 这一基于读取／消费行为的命名不表示外部联动写入方的完整更新契约已经确认。
 * 511-512 在收到对应里程碑后开放 Van 与 Lou／Ruby 的
 * 初次登场事件。
 * 脚本可见的真实之玉取得状态按确切来源命名：冰箱、日历、书架、女神算术问答、
 * 狗屋、路灯和水槽。原生商品处理路径进一步确认 527 是赛马奖品兑换表中价值
 * 1000 枚奖牌的真实之玉，528 是 Won 商品表中 ID 0x27、价格 50000G 的真实之玉。
 * FoMT 的 535-571 与 MFoMT 的 627-663 是农舍书架资料页 18-54 所显示
 * 的 37 个《A Wonderful Life》人物档案解锁等级。名称依据脚本明确传入的
 * ShowReferencePage 参数及 ReferencePageId 表，而不是按人物位置猜测。资料
 * 文本过滤器又在两个游戏、两个地区中分别把页面标记 32（Child）映射到 FoMT
 * 槽 536 与 MFoMT 槽 628；目录菜单虽没有独立可选的 Child 行，存储字段真实存在。
 * FoMT 的每日交互字段 572-579 依次涵盖当日开始时的黄金资材快照、女神／河童
 * 每日一次献礼、两者的循环奖励计数、当日忏悔使用、自宅进入状态，以及向女神
 * 求婚所需的教堂祝福。献礼计数是循环累计值，并不要求连续每天献礼。
 * FoMT 的 581-585 是五组情敌婚礼各自的临时路由状态：最终婚礼到期但无法立即
 * 进入常规分支时由事件派发器写入，教堂／入口路由会读取它，日更则在出席后清除，
 * 或在未处理时完成结婚状态。586 累计已经度过的结婚纪念日，并用于触发第 50 次
 * 结婚纪念事件。587-588 分别防止赛马和飞盘大会冠军力量果实被重复领取；589 是
 * 出货箱为空时 Zack 给出的八条经营建议的循环游标。
 * FoMT 466 与 MFoMT 527 是只写的元旦日出场景标记。两版完全对应的事件都在玩家
 * 到达观景位置后、调用日出特效函数前立即写入 1；完整原版脚本访问记录与 MFoMT
 * 原生存储偏移引用分析均未发现读取者。因此名称只描述已观察到的场景写入，不把
 * 它猜成负责启用或控制特效的开关。
 * MFoMT 的 523-526 依次对应已经确认的 Thomas 袜子送礼事件、离场路线标记、
 * 除夕荞麦面祭事件和元旦日出事件。528-532 是 Karen、Popuri、Ann、Mary、Elli
 * 五个初次见面事件的三阶段生命周期状态。MFoMT 的 533-547 是与男孩版相同的
 * 15 个人物一次性料理教学状态；548-561 是相应的电视连续剧／节目游标，女孩版
 * US/JP 使用相同顺序。
 * MFoMT 收到联动里程碑 39-48 后，会在 562-571 排队与男孩版相同的十组一次性
 * 人物／小矮人对话。里程碑 49-60 在 572-583 使用另一组按主题区分的传闻对话：
 * Thomas／料理大会成绩、Murrey、森林怪物、山谷蜥蜴、Tartan、Hugh 的田径成绩、
 * Takakura、Cody、陆龟、吉娃娃、Griffin 和会动的泰迪熊。名称严格描述英文原版
 * 对话所说的主题。
 * MFoMT 593 与 FoMT 507 是同一个 GameCube 联动更新临界区标记：两版脚本都在
 * 更新 Lou／Ruby 待解锁料理计数前写入 1，完成后立即恢复为 0。592、594-596 与
 * 597-598 分别保存 Van 唱片通知、Lou／Ruby 已学／待播放奖励／待解锁料理数，
 * 以及 Van／Lou-or-Ruby 初次登场开放状态；595 会被该人物对话作为待播放奖励
 * 对话计数读取。
 * 599-610 是男女版共通的本地联动里程碑防重复字段；611-615 额外记录
 * 女孩版飞盘、赛马、鸡、牛、羊大会十胜里程碑。616 推进 Thomas 对料理大会成绩
 * 的分阶段回应。其底层累计胜场位于 682-687，依次为飞盘、赛马、鸡、牛、羊和
 * 料理大会，原版均封顶 100。
 * MFoMT 的 416-420 依次记录与 Karen、Popuri、Mary、Elli、Ann 的春季感恩节
 * 曲奇交换；434 是 Gourmet 的对应互动状态。437、448-449、466 分别是赛马大会
 * 会话状态、飞盘大会会话／结果以及收获祭阶段。料理祭的 443-445 依次记录玩家
 * 是否参赛、GetCookingFestivalDishRating 返回的六级料理评价，以及用于绘制
 * 评审桌图标的参赛料理 ItemFoodId。689-696 包含月下美人献花累计、
 * 四项已证实成就、Gourmet 每月午餐／晚餐来访及女孩留宿事件；698-702 是五位
 * 女孩的料理请求状态，703-704、706-707 是 Won 事件及百问测验完成状态。
 * 709-717 记录女孩版九套电视连续剧完结，718-720 保存鱼塘的大、中、小鱼数量。
 * 原版脚本未访问 697、705。牧场度计算时，705 置位可得 100 点事件分。
 * MFoMT 的 690 还已在 US／JP 分别追溯到原生料理记录写入方：成功记录料理后，
 * 比较已标记记录数与保存的料理列表总数，相等时设置完成字节；VarGet(690)
 * 读取的就是同一字节。这是保存下来的完成标记，不是每次 VarGet 时重新统计。
 * FoMT 的料理记录写入函数没有这一额外完成状态更新。
 * MFoMT 的 478-480 分别是 May、Stu、Popuri 三个南瓜祭上门索要点心事件的
 * 生命周期；481 是婚后自宅南瓜祭事件，492 是婚后自宅冬季感恩节送礼事件。
 * 500 控制 Thomas 在冬 23 日送达星夜祭邀请信的事件，并在展示符合条件的邀请信
 * 前写成完成。US 与 JP 使用相同槽位，并采用相同的 0=未激活、1=进行中、
 * 2=完成状态。
 * 483、485、487、489、491 及 493-499 按物理顺序记录玩家在冬季感恩节与
 * Popuri、Ann、Elli、Karen、Mary、Kai、Cliff、Doctor、Rick、Gray、Won、
 * Gourmet 的送礼互动；未使用间隙继续保留未知字段。原版 Kai 对话在
 * 选择巧克力专用回应时读取了 Karen 的 489，但随后会正确写入 Kai 的 493。
 * 这是保留的原版交叉读取行为，
 * 不能据此把两个符号合并。
 * FoMT 的 250 与 MFoMT 的 258 都在对应事件后记录 Cliff 已获得酒庄长期工作；
 * 两边的实际写入点以及周围事件族整体后移八槽共同确认了这一共享语义。
 * FoMT 的 412-413 分别是牛祭会话状态和玩家参赛结果。
 * MFoMT 脚本可见的真实之玉取得状态位于 618、621-626，对应与男孩版相同的七个
 * 实体来源；原生路径可见的 619-620 分别对应赛马奖品兑换与 Won 商店购买。664-670 是女孩版的每日开始
 * 黄金资材快照、女神／河童献礼状态与循环计数、忏悔使用和自宅进入字段。671 明确
 * 是向河童求婚所需的教堂祝福。673-677 是五组情敌婚礼路由状态，随后 678-681
 * 依次为结婚纪念日累计、赛马／飞盘力量果实领取状态和 Zack 空出货箱建议游标。
 */
/* VAR_EVENT_GUARD_STATE_NNN uses the same logical index across games.
 * The guards test for 1. The scripts do not identify individual producers.
 * AFTER names identify storage order only, not ownership by the preceding event.
 * BEFORE names follow the same convention.
 *
 * VAR_EVENT_GUARD_STATE_NNN 的逻辑编号在两作共用。脚本只判断是否为 1，
 * 无法确定具体触发事件。AFTER 仅表示存储位置，不表示属于前一个事件。
 * BEFORE 同样仅用于说明相对位置。 */
enum VarId
{
    // Calendar and weather
    VAR_YEAR = 0,
    VAR_SEASON = 1,
    VAR_DAY = 2,
    VAR_HOUR = 3,
    VAR_MINUTE = 4,
    VAR_DAY_OF_WEEK = 5,
    VAR_WEATHER_TODAY = 6,
    VAR_WEATHER_TOMORROW = 7,

    // Player birthday and health
    VAR_PLAYER_BIRTHDAY_SEASON = 8,
    VAR_PLAYER_BIRTHDAY_DAY = 9,
    VAR_PLAYER_STAMINA = 10,
    VAR_PLAYER_MAX_STAMINA = 11,
    VAR_PLAYER_FATIGUE = 12,
    VAR_PLAYER_HAS_MYSTIC_BERRY = 13,

    // Building upgrades
    VAR_FARMHOUSE_UPGRADE_LEVEL = 14,
    VAR_COOP_UPGRADE_LEVEL = 15,
    VAR_BARN_UPGRADE_LEVEL = 16,

    // Cottage ownership
    VAR_COTTAGE_MOUNTAIN_OWNED = 17,
    VAR_COTTAGE_TOWN_OWNED = 18,
    VAR_COTTAGE_SEASIDE_OWNED = 19,

    // Farmhouse furnishings
    VAR_FARMHOUSE_HAS_BATHROOM = 20,
    VAR_FARMHOUSE_HAS_REFRIGERATOR = 21,
    VAR_FARMHOUSE_HAS_SHELF = 22,
    VAR_FARMHOUSE_HAS_KITCHEN = 23,
    VAR_FARMHOUSE_HAS_CARPET = 24,
    VAR_FARMHOUSE_HAS_LARGE_BED = 25,
    VAR_FARMHOUSE_HAS_MIRROR = 26,
    VAR_FARMHOUSE_HAS_CLOCK = 27,
    VAR_FARMHOUSE_HAS_VASE = 28,
    VAR_FARMHOUSE_HAS_RECORD_PLAYER = 29,
    VAR_FARMHOUSE_HAS_STOCKING = 30,
    VAR_FARMHOUSE_STOCKING_ARTICLE_ID = 31,

    // Kitchen utensils
    VAR_KITCHEN_HAS_KNIFE = 32,
    VAR_KITCHEN_HAS_FRYING_PAN = 33,
    VAR_KITCHEN_HAS_POT = 34,
    VAR_KITCHEN_HAS_MIXER = 35,
    VAR_KITCHEN_HAS_WHISK = 36,
    VAR_KITCHEN_HAS_ROLLING_PIN = 37,
    VAR_KITCHEN_HAS_OVEN = 38,
    VAR_KITCHEN_HAS_SEASONING_SET = 39,

    // Farm supplies
    VAR_FARM_STORED_LUMBER = 40,
    VAR_BARN_STORED_FODDER = 41,
    VAR_COOP_STORED_CHICKEN_FEED = 42,
    VAR_BEEHIVE_HONEY_AVAILABLE = 43,

    // Player inventory and steps
    VAR_PLAYER_RUCKSACK_UPGRADE_LEVEL = 44,
    VAR_PLAYER_STEP_COUNT = 45,

    /* Native child age and birthday fields (46, 48, 49) are read-only through
     * VarSet; attempted writes leave them unchanged. Use VarGet to read them.
     * The walking state (47) has a separate set-only operation.
     *
     * 孩子年龄及生日字段（46、48、49）通过 VarSet 不可写；尝试写入不会
     * 修改字段，应通过 VarGet 读取。学步状态（47）则有单独的只置位操作。 */
    VAR_CHILD_AGE_DAYS = 46,
    VAR_CHILD_CAN_WALK = 47,
    VAR_CHILD_BIRTHDAY_SEASON = 48,
    VAR_CHILD_BIRTHDAY_DAY = 49,
    /* Days advanced after a pregnancy event completes, not days since marriage.
     * Native daily updates stop at exactly 60; reads do not clamp edited data.
     *
     * 怀孕事件完成后推进的天数，不是结婚天数。
     * 原生日更新在恰好60时停止；读取不会钳位修改过的数据。 */
    VAR_DAYS_SINCE_PREGNANCY_EVENT = 50,
    VAR_WEDDING_SEASON = 51,
    VAR_WEDDING_DAY = 52,
    /* MFoMT slot 53 reads and writes the complete roster-tail byte at save
     * offset 0x2160 in both regions. VarSet normalizes an explicit input to
     * 0 or 1, but roster initialization clears the byte and the verified
     * whole-roster copy preserves all eight source bits without normalization.
     * No vanilla script or independent native business consumer identifies
     * the field. It must therefore remain an untyped unknown byte rather than
     * being inferred as Bool from the setter alone.
     *
     * 两个地区版的 MFoMT 槽 53 都完整读写存档偏移 0x2160 的 roster 尾部字节。
     * VarSet 会把显式输入归一化为 0 或 1，但 roster 初始化直接清零该字节，已验证的
     * roster 整体复制则不做归一化并保留来源字节的全部八位。原版脚本及独立原生业务
     * 消费者都未揭示字段身份，因此它必须保持无类型未知字节，不能只根据 setter
     * 推断为 Bool。 */
    VAR_NPC_ROSTER_TAIL_BYTE = 53,

    // Romance timers. Both groups read days since the last rival event.
    VAR_RICK_FINAL_PLAYER_EVENT_RIVAL_DAYS = 54,
    VAR_KAI_FINAL_PLAYER_EVENT_RIVAL_DAYS = 55,
    VAR_GRAY_FINAL_PLAYER_EVENT_RIVAL_DAYS = 56,
    VAR_DOCTOR_FINAL_PLAYER_EVENT_RIVAL_DAYS = 57,
    VAR_CLIFF_FINAL_PLAYER_EVENT_RIVAL_DAYS = 58,
    VAR_KAPPA_FINAL_PLAYER_EVENT_RIVAL_DAYS = 59,
    VAR_WON_FINAL_PLAYER_EVENT_RIVAL_DAYS = 60,
    VAR_GOURMET_FINAL_PLAYER_EVENT_RIVAL_DAYS = 61,
    VAR_RICK_FINAL_RIVAL_EVENT_DAYS = 62,
    VAR_KAI_FINAL_RIVAL_EVENT_DAYS = 63,
    VAR_GRAY_FINAL_RIVAL_EVENT_DAYS = 64,
    VAR_DOCTOR_FINAL_RIVAL_EVENT_DAYS = 65,
    VAR_CLIFF_FINAL_RIVAL_EVENT_DAYS = 66,

    // Dog and horse
    VAR_DOG_GROWTH_STAGE = 67,
    VAR_DOG_AFFECTION = 68,
    VAR_HORSE_PRESENT = 69,
    VAR_HORSE_GROWTH_STAGE = 70,
    VAR_HORSE_AFFECTION = 71,

    // Heart events and marriage
    VAR_RICK_BLACK_HEART_EVENT_STATE = 72,
    VAR_RICK_BLACK_HEART_RESPONSE = 73,
    VAR_RICK_PURPLE_HEART_EVENT_STATE = 74,
    VAR_RICK_PURPLE_HEART_RESPONSE = 75,
    VAR_RICK_BLUE_HEART_EVENT_STATE = 76,
    VAR_RICK_BLUE_HEART_RESPONSE = 77,
    VAR_RICK_YELLOW_HEART_EVENT_STATE = 78,
    VAR_RICK_PROPOSAL_EVENT_STATE = 79,
    VAR_RICK_MARRIAGE_STATE = 80,
    VAR_RICK_NICKNAME_EVENT_STATE = 81,
    VAR_KAI_BLACK_HEART_EVENT_STATE = 82,
    VAR_KAI_PURPLE_HEART_EVENT_STATE = 83,
    VAR_KAI_PURPLE_HEART_RESPONSE = 84,
    VAR_KAI_BLUE_HEART_EVENT_STATE = 85,
    VAR_STU_AND_MAY_SCHEDULES_DISABLED = 86,
    VAR_KAI_YELLOW_HEART_EVENT_STATE = 87,
    VAR_KAI_YELLOW_HEART_RESPONSE = 88,
    VAR_KAI_PROPOSAL_EVENT_STATE = 89,
    VAR_KAI_MARRIAGE_STATE = 90,
    VAR_KAI_NICKNAME_EVENT_STATE = 91,
    VAR_CLIFF_BLACK_HEART_EVENT_STATE = 92,
    VAR_CLIFF_PURPLE_HEART_EVENT_STATE = 93,
    VAR_CLIFF_UNKNOWN_AFTER_PURPLE_HEART = 94,
    VAR_CLIFF_BLUE_HEART_EVENT_STATE = 95,
    VAR_CLIFF_UNKNOWN_AFTER_BLUE_HEART = 96,
    VAR_CLIFF_YELLOW_HEART_EVENT_STATE = 97,
    VAR_CLIFF_YELLOW_HEART_DOUG_FOLLOWUP_STATE = 98,
    VAR_CLIFF_PROPOSAL_EVENT_STATE = 99,
    VAR_CLIFF_MARRIAGE_STATE = 100,
    VAR_CLIFF_NICKNAME_EVENT_STATE = 101,
    VAR_GRAY_BLACK_HEART_EVENT_STATE = 102,
    VAR_GRAY_PURPLE_HEART_EVENT_STATE = 103,
    VAR_GRAY_PURPLE_HEART_RESPONSE = 104,
    VAR_GRAY_BLUE_HEART_EVENT_STATE = 105,
    VAR_GRAY_YELLOW_HEART_EVENT_STATE = 106,
    VAR_GRAY_YELLOW_HEART_RESPONSE = 107,
    VAR_GRAY_PROPOSAL_EVENT_STATE = 108,
    VAR_GRAY_MARRIAGE_STATE = 109,
    VAR_GRAY_NICKNAME_EVENT_STATE = 110,
    VAR_DOCTOR_BLACK_HEART_EVENT_STATE = 111,
    VAR_DOCTOR_BLACK_HEART_RESPONSE = 112,
    VAR_DOCTOR_PURPLE_HEART_EVENT_STATE = 113,
    VAR_DOCTOR_BLUE_HEART_EVENT_STATE = 114,
    VAR_DOCTOR_UNKNOWN_AFTER_BLUE_HEART = 115,
    VAR_DOCTOR_YELLOW_HEART_EVENT_STATE = 116,
    VAR_DOCTOR_YELLOW_HEART_RESPONSE = 117,
    VAR_DOCTOR_PROPOSAL_EVENT_STATE = 118,
    VAR_DOCTOR_MARRIAGE_STATE = 119,
    VAR_DOCTOR_NICKNAME_EVENT_STATE = 120,

    // Rival events and weddings
    VAR_RICK_KAREN_RIVAL_EVENT_1_STATE = 121,
    VAR_RICK_KAREN_RIVAL_EVENT_2_STATE = 122,
    VAR_RICK_KAREN_RIVAL_EVENT_3_STATE = 123,
    VAR_RICK_KAREN_RIVAL_EVENT_4_STATE = 124,
    VAR_RICK_KAREN_WEDDING_EVENT_STATE = 125,
    VAR_RICK_KAREN_WEDDING_POPURI_INTRO_EVENT_STATE = 126,
    VAR_RICK_KAREN_RIVAL_MARRIAGE_STATE = 127,
    VAR_RICK_KAREN_WEDDING_ATTENDANCE_DEFERRED = 128,
    VAR_RICK_KAREN_WEDDING_MISSED = 129,
    VAR_POPURI_KAI_RIVAL_EVENT_1_STATE = 130,
    VAR_POPURI_KAI_RIVAL_EVENT_2_STATE = 131,
    VAR_POPURI_KAI_RIVAL_EVENT_3_STATE = 132,
    VAR_POPURI_KAI_RIVAL_EVENT_4_STATE = 133,
    VAR_POPURI_KAI_WEDDING_EVENT_STATE = 134,
    VAR_POPURI_KAI_RIVAL_MARRIAGE_STATE = 135,
    VAR_POPURI_KAI_WEDDING_ATTENDANCE_DEFERRED = 136,
    VAR_POPURI_KAI_WEDDING_MISSED = 137,
    VAR_ANN_CLIFF_RIVAL_EVENT_1_STATE = 138,
    VAR_ANN_CLIFF_RIVAL_EVENT_2_STATE = 139,
    VAR_ANN_CLIFF_RIVAL_EVENT_3_STATE = 140,
    VAR_ANN_CLIFF_RIVAL_EVENT_4_STATE = 141,
    VAR_ANN_CLIFF_WEDDING_EVENT_STATE = 142,
    VAR_ANN_CLIFF_RIVAL_MARRIAGE_STATE = 143,
    VAR_ANN_CLIFF_WEDDING_ATTENDANCE_DEFERRED = 144,
    VAR_ANN_CLIFF_WEDDING_MISSED = 145,
    VAR_MARY_GRAY_RIVAL_EVENT_1_STATE = 146,
    VAR_MARY_GRAY_RIVAL_EVENT_2_STATE = 147,
    VAR_MARY_GRAY_RIVAL_EVENT_3_STATE = 148,
    VAR_MARY_GRAY_RIVAL_EVENT_4_STATE = 149,
    VAR_MARY_GRAY_WEDDING_EVENT_STATE = 150,
    VAR_MARY_GRAY_RIVAL_MARRIAGE_STATE = 151,
    VAR_MARY_GRAY_WEDDING_ATTENDANCE_DEFERRED = 152,
    VAR_MARY_GRAY_WEDDING_MISSED = 153,
    VAR_ELLI_DOCTOR_RIVAL_EVENT_1_STATE = 154,
    VAR_ELLI_DOCTOR_RIVAL_EVENT_2_STATE = 155,
    VAR_ELLI_DOCTOR_RIVAL_EVENT_3_STATE = 156,
    VAR_ELLI_DOCTOR_RIVAL_EVENT_4_STATE = 157,
    VAR_ELLI_DOCTOR_WEDDING_EVENT_STATE = 158,
    VAR_ELLI_DOCTOR_RIVAL_MARRIAGE_STATE = 159,
    VAR_ELLI_DOCTOR_WEDDING_ATTENDANCE_DEFERRED = 160,
    VAR_ELLI_DOCTOR_WEDDING_MISSED = 161,

    // TV shopping deliveries
    VAR_TV_SHOPPING_REFRIGERATOR_DELIVERY_STATE = 162,
    VAR_TV_SHOPPING_SHELF_DELIVERY_STATE = 163,
    VAR_TV_SHOPPING_KITCHEN_DELIVERY_STATE = 164,
    VAR_TV_SHOPPING_CARPET_DELIVERY_STATE = 165,
    VAR_TV_SHOPPING_LARGE_BED_DELIVERY_STATE = 166,
    VAR_TV_SHOPPING_KNIFE_DELIVERY_STATE = 167,
    VAR_TV_SHOPPING_FRYING_PAN_DELIVERY_STATE = 168,
    VAR_TV_SHOPPING_POT_DELIVERY_STATE = 169,
    VAR_TV_SHOPPING_MIXER_DELIVERY_STATE = 170,
    VAR_TV_SHOPPING_WHISK_DELIVERY_STATE = 171,
    VAR_TV_SHOPPING_ROLLING_PIN_DELIVERY_STATE = 172,
    VAR_TV_SHOPPING_OVEN_DELIVERY_STATE = 173,
    VAR_TV_SHOPPING_SEASONING_SET_DELIVERY_STATE = 174,
    VAR_TV_SHOPPING_POWER_BERRY_DELIVERY_STATE = 175,
    VAR_TV_SHOPPING_MIRROR_DELIVERY_STATE = 176,
    VAR_TV_SHOPPING_CLOCK_DELIVERY_STATE = 177,

    // Family events
    VAR_KAI_ANNIVERSARY_EVENT_STATE = 178,
    VAR_KAI_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE = 179,
    VAR_CLIFF_ANNIVERSARY_EVENT_STATE = 180,
    VAR_CLIFF_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE = 181,
    VAR_DOCTOR_ANNIVERSARY_EVENT_STATE = 182,
    VAR_DOCTOR_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE = 183,
    VAR_RICK_ANNIVERSARY_EVENT_STATE = 184,
    VAR_RICK_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE = 185,
    VAR_GRAY_ANNIVERSARY_EVENT_STATE = 186,
    VAR_GRAY_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE = 187,
    VAR_KAI_CHILD_BIRTHDAY_EVENT_STATE = 188,
    VAR_CLIFF_CHILD_BIRTHDAY_EVENT_STATE = 189,
    VAR_DOCTOR_CHILD_BIRTHDAY_EVENT_STATE = 190,
    VAR_RICK_CHILD_BIRTHDAY_EVENT_STATE = 191,
    VAR_GRAY_CHILD_BIRTHDAY_EVENT_STATE = 192,
    VAR_KAI_SPOUSE_BIRTHDAY_EVENT_STATE = 193,
    VAR_CLIFF_SPOUSE_BIRTHDAY_EVENT_STATE = 194,
    VAR_DOCTOR_SPOUSE_BIRTHDAY_EVENT_STATE = 195,
    VAR_RICK_SPOUSE_BIRTHDAY_EVENT_STATE = 196,
    VAR_GRAY_SPOUSE_BIRTHDAY_EVENT_STATE = 197,
    VAR_KAI_PLAYER_BIRTHDAY_EVENT_STATE = 198,
    VAR_CLIFF_PLAYER_BIRTHDAY_EVENT_STATE = 199,
    VAR_DOCTOR_PLAYER_BIRTHDAY_EVENT_STATE = 200,
    VAR_RICK_PLAYER_BIRTHDAY_EVENT_STATE = 201,
    VAR_GRAY_PLAYER_BIRTHDAY_EVENT_STATE = 202,
    VAR_KAI_PREGNANCY_EVENT_STATE = 203,
    VAR_CLIFF_PREGNANCY_EVENT_STATE = 204,
    VAR_DOCTOR_PREGNANCY_EVENT_STATE = 205,
    VAR_RICK_PREGNANCY_EVENT_STATE = 206,
    VAR_GRAY_PREGNANCY_EVENT_STATE = 207,
    VAR_KAI_CHILDBIRTH_EVENT_STATE = 208,
    VAR_CLIFF_CHILDBIRTH_EVENT_STATE = 209,
    VAR_DOCTOR_CHILDBIRTH_EVENT_STATE = 210,
    VAR_RICK_CHILDBIRTH_EVENT_STATE = 211,
    VAR_GRAY_CHILDBIRTH_EVENT_STATE = 212,
    VAR_KAI_CHILD_FIRST_STEPS_EVENT_STATE = 213,
    VAR_CLIFF_CHILD_FIRST_STEPS_EVENT_STATE = 214,
    VAR_DOCTOR_CHILD_FIRST_STEPS_EVENT_STATE = 215,
    VAR_RICK_CHILD_FIRST_STEPS_EVENT_STATE = 216,
    VAR_GRAY_CHILD_FIRST_STEPS_EVENT_STATE = 217,
    VAR_KAI_SPOUSE_COLLAPSE_EVENT_STATE = 218,
    VAR_CLIFF_SPOUSE_COLLAPSE_EVENT_STATE = 219,
    VAR_DOCTOR_SPOUSE_COLLAPSE_EVENT_STATE = 220,
    VAR_RICK_SPOUSE_COLLAPSE_EVENT_STATE = 221,
    VAR_GRAY_SPOUSE_COLLAPSE_EVENT_STATE = 222,
    VAR_KAI_CHILD_INJURY_EVENT_STATE = 223,
    VAR_CLIFF_CHILD_INJURY_EVENT_STATE = 224,
    VAR_DOCTOR_CHILD_INJURY_EVENT_STATE = 225,
    VAR_RICK_CHILD_INJURY_EVENT_STATE = 226,
    VAR_GRAY_CHILD_INJURY_EVENT_STATE = 227,

    // Town and farm events
    VAR_BARLEY_FOAL_OFFER_EVENT_STATE = 228,
    VAR_BARLEY_HORSE_YEAR_EVALUATION_EVENT_STATE = 229,
    VAR_BARLEY_HORSE_EVALUATION_FAILURE_DAYS = 230,
    VAR_BARLEY_REPLACEMENT_FOAL_EVENT_STATE = 231,
    VAR_EVENT_GUARD_STATE_001 = 232,
    VAR_EVENT_GUARD_STATE_002 = 233,
    VAR_FESTIVAL_DAY_ANNOUNCEMENT_EVENT_STATE = 234,
    VAR_PLAYER_COLLAPSE_RECOVERY_EVENT_STATE = 235,
    VAR_RICK_AND_POPURI_RUSH_TO_SICK_LILLIA_EVENT_STATE = 236,
    VAR_RICK_AND_POPURI_SICK_LILLIA_FOLLOWUP_TODAY = 237,
    VAR_LILLIA_READS_RODS_LETTER_EVENT_STATE = 238,
    VAR_RICK_CONFRONTS_KAI_ABOUT_POPURI_EVENT_STATE = 239,
    VAR_KAREN_COMFORTS_LONELY_RICK_EVENT_STATE = 240,
    VAR_POPURI_ASKS_KAI_FOR_NECKLACE_EVENT_STATE = 241,
    VAR_POPURI_PLANS_LILLIA_BIRTHDAY_GIFT_EVENT_STATE = 242,
    VAR_BARLEY_AND_DOUG_DISCUSS_JOANNAS_PHONE_CALL_EVENT_STATE = 243,
    VAR_EVENT_GUARD_STATE_003 = 244,
    VAR_EVENT_GUARD_STATE_004 = 245,
    VAR_MAY_PHONE_CALL_WITH_JOANNA_EVENT_STATE = 246,
    VAR_SAIBARA_VISITS_ELLEN_EVENT_1_STATE = 247,
    VAR_SAIBARA_VISITS_ELLEN_EVENT_2_STATE = 248,
    VAR_GRAY_AND_KAI_FRIENDSHIP_EVENT_STATE = 249,
    VAR_EVENT_GUARD_STATE_005 = 250,
    VAR_DUKE_GRAPE_HARVEST_INVITATION_EVENT_STATE = 251,
    VAR_GRAPE_HARVEST_JOB_TOLD_CLIFF = 252,
    VAR_GRAPE_HARVEST_JOB_TOLD_GRAY = 253,
    VAR_GRAPE_HARVEST_JOB_TOLD_BASIL = 254,
    VAR_GRAPE_HARVEST_JOB_TOLD_JEFF = 255,
    VAR_GRAPE_HARVEST_JOB_TOLD_CARTER = 256,
    VAR_CLIFF_PERMANENT_WINERY_JOB_EVENT_STATE = 257,
    VAR_CLIFF_WINERY_EMPLOYMENT_STATUS = 258,
    VAR_DUKE_AND_MANNA_SECRET_DRINKING_ARGUMENT_EVENT_STATE = 259,
    VAR_MANNA_FLATTERS_JEFF_EVENT_STATE = 260,
    VAR_BASIL_LETTER_ADVICE_EVENT_STATE = 261,
    VAR_BASIL_LETTER_ADVICE_CHOICE = 262,
    VAR_BASIL_PUBLISHING_AWARD_EVENT_STATE = 263,
    VAR_ANNA_COOKING_LESSONS_INVITATION_EVENT_STATE = 264,
    VAR_ANNA_COOKING_LESSONS_ACCEPTED = 265,
    VAR_ANNA_COOKING_LESSON_EVENT_STATE = 266,
    VAR_ANNA_COOKING_LESSONS_COMPLETED_COUNT = 267,
    VAR_MARY_AND_GRAY_BOOK_AND_HEALTH_EVENT_STATE = 268,
    VAR_MARY_MARRIED_LIFE_AND_WRITING_EVENT_STATE = 269,
    VAR_FARM_INTRODUCTION_AND_SHIPPING_TUTORIAL_EVENT_STATE = 270,
    VAR_THOMAS_RANDOM_ITEM_REQUEST_EVENT_STATE = 271,
    VAR_THOMAS_RANDOM_ITEM_REQUEST_ITEM = 272,
    VAR_THOMAS_RANDOM_ITEM_REQUEST_CHOICE = 273,
    VAR_THOMAS_RANDOM_ITEM_REQUEST_DELIVERY_STATE = 274,
    VAR_HARRIS_AJA_LETTER_ADVICE_EVENT_STATE = 275,
    VAR_HARRIS_AJA_LETTER_ADVICE_CHOICE = 276,
    VAR_HARRIS_AJA_LETTER_ADVICE_DAYS = 277,
    VAR_HARRIS_AJA_LETTER_REJECTION_FOLLOWUP_EVENT_STATE = 278,
    VAR_ELLEN_WHITE_FLOWER_LEGEND_EVENT_STATE = 279,
    VAR_ELLEN_WHITE_FLOWER_DISCOVERY_EVENT_STATE = 280,
    VAR_ELLEN_GRANDFATHERS_HIDDEN_LETTER_EVENT_STATE = 281,
    VAR_ELLEN_KNITS_STOCKING_EVENT_STATE = 282,
    VAR_ELLEN_STOCKING_YARN_SPECIAL_RESPONSE_BLOCKED = 283,
    VAR_EVENT_GUARD_STATE_006 = 284,
    VAR_ELLI_AND_STU_PLAY_TOGETHER_EVENT_STATE = 285,
    VAR_WON_OFFERS_TO_BUY_JEFFS_PAINTING_EVENT_STATE = 286,
    VAR_JEFF_AND_SASHA_STORE_CREDIT_LESSON_EVENT_STATE = 287,
    VAR_MANNA_AJAS_DEPARTURE_ADVICE_FROM_FRIENDS_EVENT_STATE = 288,
    VAR_LILLIA_AND_SASHA_REMINISCE_ABOUT_JEFFS_MARRIAGE_EVENT_STATE = 289,
    VAR_KAREN_AND_DUKE_DRINKING_CONTEST_EVENT_STATE = 290,
    VAR_WON_AND_KAREN_FIRST_MEETING_AT_ZACKS_HOUSE_EVENT_STATE = 291,
    VAR_DOCTOR_REFLECTS_ON_PARENTS_AND_MEDICAL_CALLING_EVENT_STATE = 292,
    VAR_JEFF_BLOOD_TYPE_CORRECTION_EVENT_STATE = 293,
    VAR_ELLI_STUDIES_MEDICINE_FOR_ELLENS_LEGS_EVENT_STATE = 294,
    VAR_ELLI_TREATS_STUS_COLD_EVENT_STATE = 295,
    VAR_CARTER_CONFESSIONAL_DREAM_PREDICTS_GOOD_FORTUNE_EVENT_STATE = 296,
    VAR_CARTER_CHURCH_BACK_DOOR_MUSHROOM_SECRET_EVENT_STATE = 297,
    VAR_PLAYER_SNEAKS_PAST_SLEEPING_CARTER_EVENT_STATE = 298,
    VAR_CLIFF_COLLAPSES_IN_SNOW_EVENT_STATE = 299,
    VAR_CLIFF_COLLAPSE_FOLLOWUP_EVENT_STATE = 300,
    VAR_CLIFF_COLLAPSE_FOLLOWUP_DAYS = 301,
    VAR_CLIFF_LEAVES_MINERAL_TOWN_EVENT_STATE = 302,
    VAR_ANN_MOTHERS_DEATH_ANNIVERSARY_EVENT_STATE = 303,
    VAR_DOUG_AND_DUKE_ARGUMENT_EVENT_STATE = 304,
    VAR_DOUG_AND_DUKE_ARGUMENT_CHOICE = 305,
    VAR_ANN_GIVES_DOUG_BIRTHDAY_PRESENT_EVENT_STATE = 306,
    VAR_ANN_AND_CLIFF_SIBLING_COMPARISON_ARGUMENT_EVENT_STATE = 307,
    VAR_POPURI_BRINGS_CUSTOMERS_TO_KAIS_BEACH_CAFE_EVENT_STATE = 308,
    VAR_KAI_RETURNS_FOR_SUMMER_EVENT_STATE = 309,
    VAR_KAI_RETURN_GREETING_EVENT_STATE = 310,
    VAR_KAI_LEAVES_AFTER_SUMMER_EVENT_STATE = 311,
    VAR_GOTZ_LOSES_MOTIVATION_EVENT_STATE = 312,
    VAR_GOTZ_WORK_SUSPENDED = 313,
    VAR_GOTZ_REGAINS_MOTIVATION_EVENT_STATE = 314,
    VAR_GOTZ_AND_HARRIS_PATROL_DISCUSSION_EVENT_STATE = 315,
    VAR_ZACK_VISITS_SICK_LILLIA_EVENT_STATE = 316,
    VAR_ZACK_GIVES_FISHING_ROD_EVENT_STATE = 317,
    VAR_ZACK_CONGRATULATES_CATCHING_EVERY_FISH_EVENT_STATE = 318,
    VAR_WON_INTRODUCTION_EVENT_STATE = 319,
    VAR_WON_APPLE_CHALLENGE_EVENT_STATE = 320,
    VAR_WON_VASE_PURCHASE_EVENT_STATE = 321,
    VAR_EVENT_UNKNOWN_AFTER_WON_VASE_PURCHASE = 322,
    VAR_VAN_INTRODUCTION_EVENT_STATE = 323,
    VAR_EVENT_GUARD_STATE_008 = 324,
    VAR_EVENT_GUARD_STATE_009 = 325,
    VAR_LOU_OR_RUBY_INTRODUCTION_EVENT_STATE = 326,
    VAR_EVENT_GUARD_STATE_010 = 327,
    VAR_EVENT_GUARD_STATE_011 = 328,
    VAR_HARVEST_SPRITE_TEA_PARTY_EVENT_STATE = 329,

    // Harvest Goddess and Kappa offerings and rewards
    VAR_HARVEST_GODDESS_FIRST_OFFERING_EVENT_STATE = 330,
    VAR_HARVEST_GODDESS_MATCHMAKING_EVENT_STATE = 331,
    VAR_HIDDEN_MARRIAGE_CANDIDATE_PREFERENCE = 332,
    VAR_HARVEST_GODDESS_POWER_BERRY_EVENT_STATE = 333,
    VAR_HARVEST_GODDESS_JEWEL_EXCHANGE_EVENT_STATE = 334,
    VAR_EVENT_UNKNOWN_AFTER_GODDESS_JEWEL_EXCHANGE = 335,
    VAR_KAPPA_FIRST_CUCUMBER_OFFERING_EVENT_STATE = 336,
    VAR_COLLECT_POWER_BERRY_EVENT_STATE = 337,
    VAR_KAPPA_MYSTIC_BERRY_REWARD_EVENT_STATE = 338,
    VAR_KAPPA_DAILY_APPEARANCE_EVENT_STATE = 339,
    VAR_KAPPA_JEWEL_EXCHANGE_EVENT_STATE = 340,
    VAR_EVENT_UNKNOWN_AFTER_KAPPA_JEWEL_EXCHANGE = 341,
    VAR_VILLAGE_GIRLS_COOKING_REQUEST_EVENT_STATE = 342,
    VAR_EVENT_GUARD_STATE_014 = 343,
    VAR_EVENT_GUARD_STATE_015 = 344,

    // Golden lumber, Jewels of Truth and shooting star
    VAR_GOLDEN_LUMBER_ANGER_DIALOGUE_PHASE = 345,
    VAR_GOLDEN_LUMBER_ANGER_EVENT_TODAY_STATE = 346,
    VAR_JEWELS_OF_TRUTH_EXCHANGE_RETRY_STATE = 347,
    VAR_JEWELS_OF_TRUTH_FOUND_COUNT = 348,
    VAR_JEWELS_OF_TRUTH_REWARD_STATE = 349,
    VAR_SHOOTING_STAR_WISH_EVENT_STATE = 350,
    VAR_EVENT_UNKNOWN_AFTER_SHOOTING_STAR_WISH = 351,
    VAR_EVENT_GUARD_STATE_017 = 352,

    // Achievement events
    VAR_ACHIEVEMENT_WALKED_10000_STEPS_STATE = 353,
    VAR_ACHIEVEMENT_WALKED_100000_STEPS_STATE = 354,
    VAR_ACHIEVEMENT_WALKED_1000000_STEPS_STATE = 355,
    VAR_ACHIEVEMENT_WALKED_10000000_STEPS_STATE = 356,
    VAR_ACHIEVEMENT_WALKED_100000000_STEPS_STATE = 357,
    VAR_ACHIEVEMENT_WALKED_1000000000_STEPS_STATE = 358,
    VAR_ACHIEVEMENT_SHIPPED_10000_ITEMS_STATE = 359,
    VAR_ACHIEVEMENT_SHIPPED_100000_ITEMS_STATE = 360,
    VAR_ACHIEVEMENT_SHIPPED_1000000_ITEMS_STATE = 361,
    VAR_ACHIEVEMENT_SHIPPED_10000000_ITEMS_STATE = 362,
    VAR_ACHIEVEMENT_SHIPPED_100000000_ITEMS_STATE = 363,
    VAR_ACHIEVEMENT_SHIPPED_1000000000_ITEMS_STATE = 364,
    VAR_ACHIEVEMENT_SHIPPED_EVERY_ITEM_KIND_STATE = 365,
    VAR_ACHIEVEMENT_CAUGHT_10000_FISH_STATE = 366,
    VAR_ACHIEVEMENT_CAUGHT_100000_FISH_STATE = 367,
    VAR_ACHIEVEMENT_CAUGHT_1000000_FISH_STATE = 368,
    VAR_ACHIEVEMENT_CAUGHT_10000000_FISH_STATE = 369,
    VAR_ACHIEVEMENT_CAUGHT_100000000_FISH_STATE = 370,
    VAR_ACHIEVEMENT_CAUGHT_1000000000_FISH_STATE = 371,
    VAR_ACHIEVEMENT_CAUGHT_EVERY_FISH_SPECIES_STATE = 372,
    VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B100_STATE = 373,
    VAR_ACHIEVEMENT_REACHED_SPRING_MINE_B200_STATE = 374,
    VAR_ACHIEVEMENT_REACHED_SPRING_MINE_BOTTOM_STATE = 375,
    VAR_ACHIEVEMENT_COLLECTED_EVERY_SPRING_MINE_ITEM_STATE = 376,
    VAR_ACHIEVEMENT_COLLECTED_EVERY_LAKE_MINE_ITEM_STATE = 377,

    // Hidden marriage candidate events
    VAR_KAPPA_PROPOSAL_EVENT_STATE = 378,
    VAR_KAPPA_WEDDING_AND_NICKNAME_EVENT_STATE = 379,
    VAR_KAPPA_ANNIVERSARY_EVENT_STATE = 380,
    VAR_KAPPA_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE = 381,
    VAR_KAPPA_CHILD_BIRTHDAY_EVENT_STATE = 382,
    VAR_KAPPA_SPOUSE_BIRTHDAY_EVENT_STATE = 383,
    VAR_KAPPA_PLAYER_BIRTHDAY_EVENT_STATE = 384,
    VAR_KAPPA_PREGNANCY_EVENT_STATE = 385,
    VAR_KAPPA_CHILDBIRTH_EVENT_STATE = 386,
    VAR_KAPPA_CHILD_FIRST_STEPS_EVENT_STATE = 387,
    VAR_KAPPA_CHILD_INJURY_EVENT_STATE = 388,
    VAR_WON_PROPOSAL_EVENT_STATE = 389,
    VAR_WON_WEDDING_AND_NICKNAME_EVENT_STATE = 390,
    VAR_WON_ANNIVERSARY_EVENT_STATE = 391,
    VAR_WON_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE = 392,
    VAR_WON_CHILD_BIRTHDAY_EVENT_STATE = 393,
    VAR_WON_SPOUSE_BIRTHDAY_EVENT_STATE = 394,
    VAR_WON_PLAYER_BIRTHDAY_EVENT_STATE = 395,
    VAR_WON_PREGNANCY_EVENT_STATE = 396,
    VAR_WON_CHILDBIRTH_EVENT_STATE = 397,
    VAR_WON_CHILD_FIRST_STEPS_EVENT_STATE = 398,
    VAR_WON_CHILD_INJURY_EVENT_STATE = 399,
    VAR_GOURMET_PROPOSAL_EVENT_STATE = 400,
    VAR_GOURMET_WEDDING_AND_NICKNAME_EVENT_STATE = 401,
    VAR_GOURMET_ANNIVERSARY_EVENT_STATE = 402,
    VAR_GOURMET_FIFTIETH_ANNIVERSARY_GIFT_EVENT_STATE = 403,
    VAR_GOURMET_CHILD_BIRTHDAY_EVENT_STATE = 404,
    VAR_GOURMET_SPOUSE_BIRTHDAY_EVENT_STATE = 405,
    VAR_GOURMET_PLAYER_BIRTHDAY_EVENT_STATE = 406,
    VAR_GOURMET_PREGNANCY_EVENT_STATE = 407,
    VAR_GOURMET_CHILDBIRTH_EVENT_STATE = 408,
    VAR_GOURMET_CHILD_FIRST_STEPS_EVENT_STATE = 409,
    VAR_GOURMET_CHILD_INJURY_EVENT_STATE = 410,
    VAR_EVENT_GUARD_STATE_018 = 411,
    VAR_EVENT_GUARD_STATE_019 = 412,
    VAR_EVENT_GUARD_STATE_020 = 413,

    // New Year and Thanksgiving gifts
    VAR_NEW_YEAR_RICE_CAKE_FESTIVAL_EVENT_STATE = 414,
    VAR_EVENT_GUARD_STATE_021 = 415,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_KAREN = 416,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_POPURI = 417,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_MARY = 418,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ELLI = 419,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_ANN = 420,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_RICK = 421,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_KAI = 422,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_GRAY = 423,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_DOCTOR = 424,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_CLIFF = 425,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_WON = 426,
    VAR_SPRING_THANKSGIVING_GIFT_EXCHANGED_WITH_GOURMET = 427,
    VAR_THANKSGIVING_RICK_GIFT_EVENT_STATE = 428,
    VAR_THANKSGIVING_KAI_GIFT_EVENT_STATE = 429,
    VAR_THANKSGIVING_GRAY_GIFT_EVENT_STATE = 430,
    VAR_THANKSGIVING_DOCTOR_GIFT_EVENT_STATE = 431,
    VAR_THANKSGIVING_CLIFF_GIFT_EVENT_STATE = 432,
    VAR_THANKSGIVING_WON_GIFT_EVENT_STATE = 433,
    VAR_THANKSGIVING_GOURMET_GIFT_EVENT_STATE = 434,

    // Spring festivals
    VAR_SPRING_HORSE_RACE_INVITATION_EVENT_STATE = 435,
    VAR_SPRING_HORSE_RACE_PLAYER_ENTRY_SELECTED = 436,
    VAR_SPRING_HORSE_RACE_PHASE = 437,
    VAR_SPRING_HORSE_RACE_RESULT = 438,
    VAR_COOKING_FESTIVAL_INVITATION_EVENT_STATE = 439,
    VAR_COOKING_FESTIVAL_OPENING_PHASE = 440,
    VAR_COOKING_FESTIVAL_DISH_CATEGORY = 441,
    VAR_COOKING_FESTIVAL_JUDGING_PHASE = 442,
    VAR_COOKING_FESTIVAL_PLAYER_ENTERED = 443,
    VAR_COOKING_FESTIVAL_PLAYER_DISH_RATING = 444,
    VAR_COOKING_FESTIVAL_PLAYER_FOOD_ID = 445,

    // Summer festivals
    VAR_FRISBEE_TOURNAMENT_INVITATION_EVENT_STATE = 446,
    VAR_FRISBEE_TOURNAMENT_PLAYER_DOG_ENTRY_SELECTED = 447,
    VAR_BEACH_DAY_FESTIVAL_PHASE = 448,
    VAR_FRISBEE_TOURNAMENT_RESULT = 449,
    VAR_CHICKEN_FESTIVAL_INVITATION_EVENT_STATE = 450,
    VAR_CHICKEN_FESTIVAL_PLAYER_ENTRY_SELECTED = 451,
    VAR_CHICKEN_FESTIVAL_PHASE = 452,
    VAR_CHICKEN_FESTIVAL_RESULT = 453,
    VAR_COW_FESTIVAL_INVITATION_EVENT_STATE = 454,
    VAR_COW_FESTIVAL_PLAYER_ENTRY_SELECTED = 455,
    VAR_COW_FESTIVAL_PHASE = 456,
    VAR_COW_FESTIVAL_RESULT = 457,
    VAR_FIREWORKS_FESTIVAL_PHASE = 458,
    VAR_FIREWORKS_FESTIVAL_PARTNER = 459,

    // Fall festivals
    VAR_MUSIC_FESTIVAL_INVITATION_EVENT_STATE = 460,
    VAR_MUSIC_FESTIVAL_PLAYER_PERFORMANCE_ACCEPTED = 461,
    VAR_MUSIC_FESTIVAL_PHASE = 462,
    VAR_HARVEST_FESTIVAL_INVITATION_EVENT_STATE = 463,
    VAR_HARVEST_FESTIVAL_PHASE = 464,
    VAR_HARVEST_FESTIVAL_INGREDIENT_ACCEPTED = 465,
    VAR_HARVEST_FESTIVAL_SESSION_PHASE = 466,
    VAR_DAILY_RESET_EVENT_FLAG = 467,
    VAR_MOON_VIEWING_FESTIVAL_EVENT_STATE = 468,
    VAR_MOON_VIEWING_FESTIVAL_PARTNER = 469,
    VAR_FALL_HORSE_RACE_INVITATION_EVENT_STATE = 470,
    VAR_FALL_HORSE_RACE_PLAYER_ENTRY_SELECTED = 471,
    VAR_FALL_HORSE_RACE_PHASE = 472,
    VAR_FALL_HORSE_RACE_RESULT = 473,
    VAR_SHEEP_FESTIVAL_INVITATION_EVENT_STATE = 474,
    VAR_SHEEP_FESTIVAL_PLAYER_ENTRY_SELECTED = 475,
    VAR_SHEEP_FESTIVAL_PHASE = 476,
    VAR_SHEEP_FESTIVAL_RESULT = 477,
    VAR_PUMPKIN_FESTIVAL_MAY_TREAT_VISIT_EVENT_STATE = 478,
    VAR_PUMPKIN_FESTIVAL_STU_TREAT_VISIT_EVENT_STATE = 479,
    VAR_PUMPKIN_FESTIVAL_POPURI_TREAT_VISIT_EVENT_STATE = 480,
    VAR_PUMPKIN_FESTIVAL_FARMHOUSE_SPOUSE_EVENT_STATE = 481,

    // Winter festivals
    VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_POPURI_GIFT = 482,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_POPURI = 483,
    VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_ANN_GIFT = 484,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ANN = 485,
    VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_ELLI_GIFT = 486,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_ELLI = 487,
    VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_KAREN_GIFT = 488,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAREN = 489,
    VAR_WINTER_THANKSGIVING_UNKNOWN_BEFORE_MARY_GIFT = 490,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_MARY = 491,
    VAR_WINTER_THANKSGIVING_FARMHOUSE_SPOUSE_GIFT_EVENT_STATE = 492,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_KAI = 493,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_CLIFF = 494,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_DOCTOR = 495,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_RICK = 496,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GRAY = 497,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_WON = 498,
    VAR_WINTER_THANKSGIVING_GIFT_GIVEN_TO_GOURMET = 499,
    VAR_STARRY_NIGHT_INVITATION_MAIL_DELIVERY_EVENT_STATE = 500,
    VAR_STARRY_NIGHT_HOST = 501,
    VAR_STARRY_NIGHT_POPURI_INVITATION_HANDLED = 502,
    VAR_STARRY_NIGHT_ANN_INVITATION_HANDLED = 503,
    VAR_STARRY_NIGHT_ELLI_INVITATION_HANDLED = 504,
    VAR_STARRY_NIGHT_KAREN_INVITATION_HANDLED = 505,
    VAR_STARRY_NIGHT_MARY_INVITATION_HANDLED = 506,
    VAR_STARRY_NIGHT_KAI_INVITATION_HANDLED = 507,
    VAR_STARRY_NIGHT_CLIFF_INVITATION_HANDLED = 508,
    VAR_STARRY_NIGHT_DOCTOR_INVITATION_HANDLED = 509,
    VAR_STARRY_NIGHT_RICK_INVITATION_HANDLED = 510,
    VAR_STARRY_NIGHT_GRAY_INVITATION_HANDLED = 511,
    VAR_STARRY_NIGHT_POPURI_HOUSEHOLD_EVENT_STATE = 512,
    VAR_STARRY_NIGHT_ANN_HOUSEHOLD_EVENT_STATE = 513,
    VAR_STARRY_NIGHT_ELLI_HOUSEHOLD_EVENT_STATE = 514,
    VAR_STARRY_NIGHT_KAREN_HOUSEHOLD_EVENT_STATE = 515,
    VAR_STARRY_NIGHT_MARY_HOUSEHOLD_EVENT_STATE = 516,
    VAR_STARRY_NIGHT_FARMHOUSE_SPOUSE_EVENT_STATE = 517,
    VAR_STARRY_NIGHT_KAI_EVENT_STATE = 518,
    VAR_STARRY_NIGHT_CLIFF_EVENT_STATE = 519,
    VAR_STARRY_NIGHT_DOCTOR_EVENT_STATE = 520,
    VAR_STARRY_NIGHT_RICK_EVENT_STATE = 521,
    VAR_STARRY_NIGHT_GRAY_EVENT_STATE = 522,
    VAR_THOMAS_STOCKING_DELIVERY_EVENT_STATE = 523,
    VAR_THOMAS_STOCKING_GIFT_SELECTION = 524,
    VAR_NEW_YEARS_EVE_NOODLE_FESTIVAL_EVENT_STATE = 525,
    VAR_NEW_YEAR_SUNRISE_EVENT_STATE = 526,
    VAR_NEW_YEAR_SUNRISE_SCENE_WRITE_MARKER = 527,

    // Introductions
    VAR_KAREN_INTRODUCTION_EVENT_STATE = 528,
    VAR_POPURI_INTRODUCTION_EVENT_STATE = 529,
    VAR_ANN_INTRODUCTION_EVENT_STATE = 530,
    VAR_MARY_INTRODUCTION_EVENT_STATE = 531,
    VAR_ELLI_INTRODUCTION_EVENT_STATE = 532,

    // Recipes learned from villagers
    VAR_RECIPE_LEARNED_FROM_LILLIA = 533,
    VAR_RECIPE_LEARNED_FROM_BARLEY = 534,
    VAR_RECIPE_LEARNED_FROM_SAIBARA = 535,
    VAR_RECIPE_LEARNED_FROM_MANNA = 536,
    VAR_RECIPE_LEARNED_FROM_BASIL = 537,
    VAR_RECIPE_LEARNED_FROM_HARRIS = 538,
    VAR_RECIPE_LEARNED_FROM_ELLEN = 539,
    VAR_RECIPE_LEARNED_FROM_SASHA = 540,
    VAR_RECIPE_LEARNED_FROM_DOCTOR = 541,
    VAR_RECIPE_LEARNED_FROM_CARTER = 542,
    VAR_RECIPE_LEARNED_FROM_DOUG = 543,
    VAR_RECIPE_LEARNED_FROM_KAI = 544,
    VAR_RECIPE_LEARNED_FROM_GOTZ = 545,
    VAR_RECIPE_LEARNED_FROM_ZACK = 546,
    VAR_RECIPE_LEARNED_FROM_CHEF = 547,

    // Television programs
    VAR_TV_CARD_COLLECTOR_CHISATO_EPISODE_INDEX = 548,
    VAR_TV_MY_DEAR_PRINCESS_EPISODE_INDEX = 549,
    VAR_TV_DUELING_CHEFS_EPISODE_INDEX = 550,
    VAR_TV_FAIRY_AND_ME_HIS_STORY_EPISODE_INDEX = 551,
    VAR_TV_FAIRY_AND_ME_HER_STORY_EPISODE_INDEX = 552,
    VAR_TV_AARON_CHANGES_EPISODE_INDEX = 553,
    VAR_TV_MECHABOT_ULTROR_EPISODE_INDEX = 554,
    VAR_TV_MECHABOT_ULTROR_ZERO_EPISODE_INDEX = 555,
    VAR_TV_STAR_LILY_BANDIT_GIRL_EPISODE_INDEX = 556,
    VAR_TV_ST_EMERALD_ACADEMY_EPISODE_INDEX = 557,
    VAR_TV_MINE_RESEARCH_GROUP_EPISODE_INDEX = 558,
    VAR_TV_MINERAL_TOWN_FRIENDS_PROFILE_INDEX = 559,
    VAR_TV_HARVEST_GODDESS_NUMBER_GAME_PROGRESS = 560,
    VAR_TV_FISHING_HOUR_SEGMENT_INDEX = 561,

    // GameCube link dialogue and rewards
    VAR_GAMECUBE_LINK_VAN_DIALOGUE_PENDING = 562,
    VAR_GAMECUBE_LINK_LOU_OR_RUBY_DIALOGUE_PENDING = 563,
    VAR_GAMECUBE_LINK_ELLEN_DIALOGUE_PENDING = 564,
    VAR_GAMECUBE_LINK_BARLEY_DIALOGUE_PENDING = 565,
    VAR_GAMECUBE_LINK_RICK_DIALOGUE_PENDING = 566,
    VAR_GAMECUBE_LINK_THOMAS_DIALOGUE_PENDING = 567,
    VAR_GAMECUBE_LINK_JEFF_DIALOGUE_PENDING = 568,
    VAR_GAMECUBE_LINK_CARTER_DIALOGUE_PENDING = 569,
    VAR_GAMECUBE_LINK_GOTZ_DIALOGUE_PENDING = 570,
    VAR_GAMECUBE_LINK_HARVEST_SPRITES_DIALOGUE_PENDING = 571,
    VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_PENDING = 572,
    VAR_GAMECUBE_LINK_HARRIS_MURREY_DIALOGUE_PENDING = 573,
    VAR_GAMECUBE_LINK_CARTER_STRANGE_FOREST_CREATURE_DIALOGUE_PENDING = 574,
    VAR_GAMECUBE_LINK_STU_VALLEY_LIZARD_DIALOGUE_PENDING = 575,
    VAR_GAMECUBE_LINK_BASIL_TARTAN_DIALOGUE_PENDING = 576,
    VAR_GAMECUBE_LINK_SASHA_HUGH_TRACK_RECORD_DIALOGUE_PENDING = 577,
    VAR_GAMECUBE_LINK_ZACK_TAKAKURA_DIALOGUE_PENDING = 578,
    VAR_GAMECUBE_LINK_JEFF_CODY_DIALOGUE_PENDING = 579,
    VAR_GAMECUBE_LINK_BARLEY_LAND_TURTLE_DIALOGUE_PENDING = 580,
    VAR_GAMECUBE_LINK_LILLIA_CHIHUAHUA_DIALOGUE_PENDING = 581,
    VAR_GAMECUBE_LINK_DOUG_GRIFFIN_DIALOGUE_PENDING = 582,
    VAR_GAMECUBE_LINK_MAY_MOVING_TEDDY_BEAR_DIALOGUE_PENDING = 583,
    VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_61 = 584,
    VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_62 = 585,
    VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_63 = 586,
    VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_64 = 587,
    VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_65 = 588,
    VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_66 = 589,
    VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_67 = 590,
    VAR_GAMECUBE_LINK_RESERVED_DIALOGUE_PENDING_68 = 591,
    VAR_GAMECUBE_LINK_VAN_ALBUM_UNLOCK_DIALOGUE_PENDING = 592,
    VAR_GAMECUBE_LINK_UPDATE_IN_PROGRESS = 593,
    VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPES_LEARNED = 594,
    VAR_GAMECUBE_LINK_LOU_OR_RUBY_REWARD_DIALOGUES_PENDING = 595,
    VAR_GAMECUBE_LINK_LOU_OR_RUBY_RECIPE_UNLOCKS_PENDING = 596,
    VAR_GAMECUBE_LINK_VAN_INTRODUCTION_AVAILABLE = 597,
    VAR_GAMECUBE_LINK_LOU_OR_RUBY_INTRODUCTION_AVAILABLE = 598,

    // GameCube link milestones
    VAR_GAMECUBE_LINK_HUNDRED_MILLION_G_MILESTONE_RECORDED = 599,
    VAR_GAMECUBE_LINK_VILLAGER_FRIENDSHIP_MILESTONE_RECORDED = 600,
    VAR_GAMECUBE_LINK_ALL_CROPS_SHIPPED_MILESTONE_RECORDED = 601,
    VAR_GAMECUBE_LINK_FARM_ANIMAL_AFFECTION_MILESTONE_RECORDED = 602,
    VAR_GAMECUBE_LINK_ALL_MINERALS_SHIPPED_MILESTONE_RECORDED = 603,
    VAR_GAMECUBE_LINK_ALL_FISH_SPECIES_CAUGHT_MILESTONE_RECORDED = 604,
    VAR_GAMECUBE_LINK_ONE_MILLION_STEPS_MILESTONE_RECORDED = 605,
    VAR_GAMECUBE_LINK_FIFTY_YEARS_MILESTONE_RECORDED = 606,
    VAR_GAMECUBE_LINK_TEN_THOUSAND_FISH_CAUGHT_MILESTONE_RECORDED = 607,
    VAR_GAMECUBE_LINK_GOLDEN_LUMBER_ON_FARM_MILESTONE_RECORDED = 608,
    VAR_GAMECUBE_LINK_MOUNTAIN_AND_SEASIDE_COTTAGES_MILESTONE_RECORDED = 609,
    VAR_GAMECUBE_LINK_MYTHIC_TOOL_MILESTONE_RECORDED = 610,
    VAR_GAMECUBE_LINK_TEN_FRISBEE_WINS_MILESTONE_RECORDED = 611,
    VAR_GAMECUBE_LINK_TEN_HORSE_RACE_WINS_MILESTONE_RECORDED = 612,
    VAR_GAMECUBE_LINK_TEN_CHICKEN_FESTIVAL_WINS_MILESTONE_RECORDED = 613,
    VAR_GAMECUBE_LINK_TEN_COW_FESTIVAL_WINS_MILESTONE_RECORDED = 614,
    VAR_GAMECUBE_LINK_TEN_SHEEP_FESTIVAL_WINS_MILESTONE_RECORDED = 615,
    VAR_GAMECUBE_LINK_THOMAS_COOKING_RECORD_DIALOGUE_STAGE = 616,
    VAR_GAMECUBE_LINK_LEVEL = 617,

    // Jewels of Truth
    VAR_JEWEL_OF_TRUTH_FROM_REFRIGERATOR_COLLECTED = 618,
    VAR_JEWEL_OF_TRUTH_FROM_HORSE_RACE_PRIZE_EXCHANGE_COLLECTED = 619,
    VAR_JEWEL_OF_TRUTH_PURCHASED_FROM_WON = 620,
    VAR_JEWEL_OF_TRUTH_FROM_CALENDAR_COLLECTED = 621,
    VAR_JEWEL_OF_TRUTH_FROM_BOOKSHELF_COLLECTED = 622,
    VAR_JEWEL_OF_TRUTH_FROM_HARVEST_GODDESS_MATH_QUIZ_COLLECTED = 623,
    VAR_JEWEL_OF_TRUTH_FROM_DOG_HOUSE_COLLECTED = 624,
    VAR_JEWEL_OF_TRUTH_FROM_STREET_LAMP_COLLECTED = 625,
    VAR_JEWEL_OF_TRUTH_FROM_WATER_TANK_COLLECTED = 626,

    // A Wonderful Life profiles
    VAR_GAMECUBE_LINK_AWL_PLAYER_PROFILE_LEVEL = 627,
    VAR_GAMECUBE_LINK_AWL_CHILD_PROFILE_LEVEL = 628,
    VAR_GAMECUBE_LINK_AWL_TAKAKURA_PROFILE_LEVEL = 629,
    VAR_GAMECUBE_LINK_AWL_ROMANA_PROFILE_LEVEL = 630,
    VAR_GAMECUBE_LINK_AWL_LUMINA_PROFILE_LEVEL = 631,
    VAR_GAMECUBE_LINK_AWL_SEBASTIAN_PROFILE_LEVEL = 632,
    VAR_GAMECUBE_LINK_AWL_WALLY_PROFILE_LEVEL = 633,
    VAR_GAMECUBE_LINK_AWL_CHRIS_PROFILE_LEVEL = 634,
    VAR_GAMECUBE_LINK_AWL_HUGH_PROFILE_LEVEL = 635,
    VAR_GAMECUBE_LINK_AWL_GRANT_PROFILE_LEVEL = 636,
    VAR_GAMECUBE_LINK_AWL_SAMANTHA_PROFILE_LEVEL = 637,
    VAR_GAMECUBE_LINK_AWL_KATE_PROFILE_LEVEL = 638,
    VAR_GAMECUBE_LINK_AWL_GALEN_PROFILE_LEVEL = 639,
    VAR_GAMECUBE_LINK_AWL_NINA_PROFILE_LEVEL = 640,
    VAR_GAMECUBE_LINK_AWL_DARYL_PROFILE_LEVEL = 641,
    VAR_GAMECUBE_LINK_AWL_GUSTAFA_PROFILE_LEVEL = 642,
    VAR_GAMECUBE_LINK_AWL_CODY_PROFILE_LEVEL = 643,
    VAR_GAMECUBE_LINK_AWL_KASSEY_PROFILE_LEVEL = 644,
    VAR_GAMECUBE_LINK_AWL_PATRICK_PROFILE_LEVEL = 645,
    VAR_GAMECUBE_LINK_AWL_MURREY_PROFILE_LEVEL = 646,
    VAR_GAMECUBE_LINK_AWL_TIM_PROFILE_LEVEL = 647,
    VAR_GAMECUBE_LINK_AWL_LOU_OR_RUBY_PROFILE_LEVEL = 648,
    VAR_GAMECUBE_LINK_AWL_NAMI_PROFILE_LEVEL = 649,
    VAR_GAMECUBE_LINK_AWL_ROCK_PROFILE_LEVEL = 650,
    VAR_GAMECUBE_LINK_AWL_GRIFFIN_PROFILE_LEVEL = 651,
    VAR_GAMECUBE_LINK_AWL_MUFFY_PROFILE_LEVEL = 652,
    VAR_GAMECUBE_LINK_AWL_CARTER_PROFILE_LEVEL = 653,
    VAR_GAMECUBE_LINK_AWL_FLORA_PROFILE_LEVEL = 654,
    VAR_GAMECUBE_LINK_AWL_VESTA_PROFILE_LEVEL = 655,
    VAR_GAMECUBE_LINK_AWL_MARLIN_PROFILE_LEVEL = 656,
    VAR_GAMECUBE_LINK_AWL_CELIA_PROFILE_LEVEL = 657,
    VAR_GAMECUBE_LINK_AWL_HARDY_PROFILE_LEVEL = 658,
    VAR_GAMECUBE_LINK_AWL_VAN_PROFILE_LEVEL = 659,
    VAR_GAMECUBE_LINK_AWL_MOOKY_PROFILE_LEVEL = 660,
    VAR_GAMECUBE_LINK_AWL_NAK_PROFILE_LEVEL = 661,
    VAR_GAMECUBE_LINK_AWL_NIC_PROFILE_LEVEL = 662,
    VAR_GAMECUBE_LINK_AWL_FLAK_PROFILE_LEVEL = 663,

    // Daily checks and offerings
    VAR_GOLDEN_LUMBER_WAS_ON_FARM_AT_DAY_START = 664,
    VAR_HARVEST_GODDESS_OFFERING_MADE_TODAY = 665,
    VAR_HARVEST_GODDESS_OFFERING_REWARD_CYCLE = 666,
    VAR_KAPPA_CUCUMBER_OFFERING_MADE_TODAY = 667,
    VAR_KAPPA_CUCUMBER_OFFERING_REWARD_CYCLE = 668,
    VAR_CHURCH_CONFESSION_USED_TODAY = 669,
    VAR_ENTERED_FARMHOUSE_TODAY = 670,
    VAR_KAPPA_MARRIAGE_BLESSING_RECEIVED = 671,
    VAR_SHARED_CALLED_SCRIPT_ARGUMENT = 672,

    // Rival weddings and anniversaries
    VAR_RICK_KAREN_RIVAL_WEDDING_PENDING = 673,
    VAR_POPURI_KAI_RIVAL_WEDDING_PENDING = 674,
    VAR_MARY_GRAY_RIVAL_WEDDING_PENDING = 675,
    VAR_ELLI_DOCTOR_RIVAL_WEDDING_PENDING = 676,
    VAR_ANN_CLIFF_RIVAL_WEDDING_PENDING = 677,
    VAR_WEDDING_ANNIVERSARIES_ELAPSED = 678,

    // Contest rewards and shipping advice
    VAR_HORSE_RACE_POWER_BERRY_OBTAINED = 679,
    VAR_FRISBEE_TOURNAMENT_POWER_BERRY_OBTAINED = 680,
    VAR_ZACK_EMPTY_SHIPPING_BIN_ADVICE_CYCLE = 681,

    // Contest wins
    VAR_FRISBEE_TOURNAMENT_WINS = 682,
    VAR_HORSE_RACE_WINS = 683,
    VAR_CHICKEN_FESTIVAL_WINS = 684,
    VAR_COW_FESTIVAL_WINS = 685,
    VAR_SHEEP_FESTIVAL_WINS = 686,
    VAR_COOKING_FESTIVAL_WINS = 687,

    // Purchase and offering counters
    VAR_SHOP_PURCHASE_CYCLE_COUNT = 688,
    VAR_QUEEN_OF_THE_NIGHT_OFFERINGS_TOWARD_PRESSED_FLOWER = 689,

    // Achievements and special events
    VAR_ALL_RECIPES_LEARNED = 690,
    VAR_BALANCE_REACHED_ONE_BILLION_G = 691,
    VAR_HARVEST_GODDESS_ROCK_PAPER_SCISSORS_100_WIN_ACHIEVEMENT_RECORDED = 692,
    VAR_HARVEST_GODDESS_NUMBER_GUESSING_100_WIN_ACHIEVEMENT_RECORDED = 693,
    VAR_GOURMET_LUNCH_VISIT_OCCURRED_THIS_MONTH = 694,
    VAR_GOURMET_DINNER_VISIT_OCCURRED_THIS_MONTH = 695,
    VAR_GIRLS_SLEEP_OVER_EVENT_COMPLETED = 696,
    VAR_EVENT_UNKNOWN_AFTER_GIRLS_SLEEP_OVER = 697,
    VAR_POPURI_COOKING_REQUEST_STATE = 698,
    VAR_ANN_COOKING_REQUEST_STATE = 699,
    VAR_ELLI_COOKING_REQUEST_STATE = 700,
    VAR_KAREN_COOKING_REQUEST_STATE = 701,
    VAR_MARY_COOKING_REQUEST_STATE = 702,
    VAR_WON_PURPLE_HEART_APPLE_MIXUP_EVENT_COMPLETED = 703,
    VAR_WON_APPLE_SHUFFLE_GAME_INTRODUCED = 704,
    VAR_FARM_DEGREE_100_POINT_EVENT_RECORDED = 705,
    VAR_WON_ITEM_SELLING_SERVICE_UNLOCKED = 706,
    VAR_HUNDRED_QUESTION_QUIZ_SCORE_REWARD_RECEIVED = 707,
    VAR_ALL_SEVEN_RINGS_OBTAINED = 708,

    // Television series completion
    VAR_TV_FAIRY_AND_ME_HIS_STORY_COMPLETED = 709,
    VAR_TV_CARD_COLLECTOR_CHISATO_COMPLETED = 710,
    VAR_TV_MY_DEAR_PRINCESS_COMPLETED = 711,
    VAR_TV_AARON_CHANGES_COMPLETED = 712,
    VAR_TV_MECHABOT_ULTROR_COMPLETED = 713,
    VAR_TV_MECHABOT_ULTROR_ZERO_COMPLETED = 714,
    VAR_TV_ST_EMERALD_ACADEMY_COMPLETED = 715,
    VAR_TV_STAR_LILY_BANDIT_GIRL_COMPLETED = 716,
    VAR_TV_FAIRY_AND_ME_HER_STORY_COMPLETED = 717,

    // Fish pond
    VAR_FISH_POND_LARGE_FISH_COUNT = 718,
    VAR_FISH_POND_MEDIUM_FISH_COUNT = 719,
    VAR_FISH_POND_SMALL_FISH_COUNT = 720,

    // Rings
    VAR_ANNIVERSARY_RING_OBTAINED = 721,
    VAR_TEN_MILLION_STEPS_RING_OBTAINED = 722,
    VAR_BIRTHDAY_RING_OBTAINED = 723,
    VAR_WEDDING_RING_OBTAINED = 724,
    VAR_MAILBOX_RING_OBTAINED = 725,
    VAR_STARRY_NIGHT_RING_OBTAINED = 726,
    VAR_WINTER_THANKSGIVING_RING_OBTAINED = 727,
};

#endif // GUARD_CONSTANTS_VARS_H
