    .text
    .thumb
.ifdef REGION_JP
    .global __5SheepRC5Sheep
    .thumb_func
__5SheepRC5Sheep:
    .incbin "baserom_jp.gba", 0xDFA9C, 0xDFB10 - 0xDFA9C
    .global __3CowRC3Cow
    .thumb_func
__3CowRC3Cow:
    .incbin "baserom_jp.gba", 0xDFB10, 0xDFB8C - 0xDFB10
    .global __9LivestockRC9Livestock
    .thumb_func
__9LivestockRC9Livestock:
    .incbin "baserom_jp.gba", 0xDFB8C, 0xDFC48 - 0xDFB8C
    .global push_back__Q28Rucksackt5Slots1Z12RucksackItemG12RucksackItem
    .thumb_func
push_back__Q28Rucksackt5Slots1Z12RucksackItemG12RucksackItem:
    .incbin "baserom_jp.gba", 0xDFC48, 0xDFC8C - 0xDFC48
    .global push_front__Q28Rucksackt5Slots1Z12RucksackItemG12RucksackItem
    .thumb_func
push_front__Q28Rucksackt5Slots1Z12RucksackItemG12RucksackItem:
    .incbin "baserom_jp.gba", 0xDFC8C, 0xDFCD4 - 0xDFC8C
    .global push_back__Q28Rucksackt5Slots1Z9ToolStackG9ToolStack
    .thumb_func
push_back__Q28Rucksackt5Slots1Z9ToolStackG9ToolStack:
    .incbin "baserom_jp.gba", 0xDFCD4, 0xDFD40 - 0xDFCD4
    .global push_front__Q28Rucksackt5Slots1Z9ToolStackG9ToolStack
    .thumb_func
push_front__Q28Rucksackt5Slots1Z9ToolStackG9ToolStack:
    .incbin "baserom_jp.gba", 0xDFD40, 0xDFDB0 - 0xDFD40
    .global _._21GameSceneScriptQueues
    .thumb_func
_._21GameSceneScriptQueues:
    .incbin "baserom_jp.gba", 0xDFDB0, 0xDFE18 - 0xDFDB0
    .global __upper_bound__H4ZPC13ScheduleEntryZUiZ22NpcScheduleTimeCompareZl_X01T0RCX11X21PX31_X01
    .thumb_func
__upper_bound__H4ZPC13ScheduleEntryZUiZ22NpcScheduleTimeCompareZl_X01T0RCX11X21PX31_X01:
    .incbin "baserom_jp.gba", 0xDFE18, 0xDFE54 - 0xDFE18
    .global RefreshSceneNpcSchedules
    .thumb_func
RefreshSceneNpcSchedules:
    .incbin "baserom_jp.gba", 0xDFE54, 0xDFE88 - 0xDFE54
    .global SuspendSceneWorldForScript
    .thumb_func
SuspendSceneWorldForScript:
    .incbin "baserom_jp.gba", 0xDFE88, 0xDFEAC - 0xDFE88
    .global HideSceneDialogueHeartIndicator
    .thumb_func
HideSceneDialogueHeartIndicator:
    .incbin "baserom_jp.gba", 0xDFEAC, 0xDFEC0 - 0xDFEAC
    .global ClearSceneDialoguePortrait
    .thumb_func
ClearSceneDialoguePortrait:
    .incbin "baserom_jp.gba", 0xDFEC0, 0xDFED4 - 0xDFEC0
    .global ClearSceneDialogueNameplate
    .thumb_func
ClearSceneDialogueNameplate:
    .incbin "baserom_jp.gba", 0xDFED4, 0xDFEE8 - 0xDFED4
    .global RelocateEntityToMap__FP14GameSceneStateiUiiiUi
    .thumb_func
RelocateEntityToMap__FP14GameSceneStateiUiiiUi:
    .incbin "baserom_jp.gba", 0xDFEE8, 0xE01B8 - 0xDFEE8
    .global RunGameSceneState
    .thumb_func
RunGameSceneState:
    .incbin "baserom_jp.gba", 0xE01B8, 0xE0DC4 - 0xE01B8
    .word gText_HelpMenu_Crops
    .word gText_HelpMenu_Animals
    .word gText_HelpMenu_UsefulTips
    .word gText_HelpMenu_Exit
    .incbin "baserom_jp.gba", 0xE0DD4, 0xE19D8 - 0xE0DD4
    .word gText_HelpMenu_Crops
    .word gText_HelpMenu_Animals
    .word gText_HelpMenu_UsefulTips
    .word gText_HelpMenu_Exit
    .incbin "baserom_jp.gba", 0xE19E8, 0xE2A80 - 0xE19E8
    .word gScreenFlashBlendStrengths
    .incbin "baserom_jp.gba", 0xE2A84, 0xE3120 - 0xE2A84
    .global _._14GameSceneState
    .thumb_func
_._14GameSceneState:
    .incbin "baserom_jp.gba", 0xE3120, 0xE45B0 - 0xE3120
    .global EraseSavedMapTreeNodes
    .thumb_func
EraseSavedMapTreeNodes:
    .incbin "baserom_jp.gba", 0xE45B0, 0xE4628 - 0xE45B0
.else
    .global __5SheepRC5Sheep
    .thumb_func
__5SheepRC5Sheep:
    .incbin "baserom_us.gba", 0xDFF88, 0xDFFFC - 0xDFF88
    .global __3CowRC3Cow
    .thumb_func
__3CowRC3Cow:
    .incbin "baserom_us.gba", 0xDFFFC, 0xE0078 - 0xDFFFC
    .global __9LivestockRC9Livestock
    .thumb_func
__9LivestockRC9Livestock:
    .incbin "baserom_us.gba", 0xE0078, 0xE0134 - 0xE0078
    .global push_back__Q28Rucksackt5Slots1Z12RucksackItemG12RucksackItem
    .thumb_func
push_back__Q28Rucksackt5Slots1Z12RucksackItemG12RucksackItem:
    .incbin "baserom_us.gba", 0xE0134, 0xE0178 - 0xE0134
    .global push_front__Q28Rucksackt5Slots1Z12RucksackItemG12RucksackItem
    .thumb_func
push_front__Q28Rucksackt5Slots1Z12RucksackItemG12RucksackItem:
    .incbin "baserom_us.gba", 0xE0178, 0xE01C0 - 0xE0178
    .global push_back__Q28Rucksackt5Slots1Z9ToolStackG9ToolStack
    .thumb_func
push_back__Q28Rucksackt5Slots1Z9ToolStackG9ToolStack:
    .incbin "baserom_us.gba", 0xE01C0, 0xE022C - 0xE01C0
    .global push_front__Q28Rucksackt5Slots1Z9ToolStackG9ToolStack
    .thumb_func
push_front__Q28Rucksackt5Slots1Z9ToolStackG9ToolStack:
    .incbin "baserom_us.gba", 0xE022C, 0xE029C - 0xE022C
    .global _._21GameSceneScriptQueues
    .thumb_func
_._21GameSceneScriptQueues:
    .incbin "baserom_us.gba", 0xE029C, 0xE0304 - 0xE029C
    .global __upper_bound__H4ZPC13ScheduleEntryZUiZ22NpcScheduleTimeCompareZl_X01T0RCX11X21PX31_X01
    .thumb_func
__upper_bound__H4ZPC13ScheduleEntryZUiZ22NpcScheduleTimeCompareZl_X01T0RCX11X21PX31_X01:
    .incbin "baserom_us.gba", 0xE0304, 0xE0340 - 0xE0304
    .global RefreshSceneNpcSchedules
    .thumb_func
RefreshSceneNpcSchedules:
    .incbin "baserom_us.gba", 0xE0340, 0xE0374 - 0xE0340
    .global SuspendSceneWorldForScript
    .thumb_func
SuspendSceneWorldForScript:
    .incbin "baserom_us.gba", 0xE0374, 0xE0398 - 0xE0374
    .global HideSceneDialogueHeartIndicator
    .thumb_func
HideSceneDialogueHeartIndicator:
    .incbin "baserom_us.gba", 0xE0398, 0xE03AC - 0xE0398
    .global ClearSceneDialoguePortrait
    .thumb_func
ClearSceneDialoguePortrait:
    .incbin "baserom_us.gba", 0xE03AC, 0xE03C0 - 0xE03AC
    .global ClearSceneDialogueNameplate
    .thumb_func
ClearSceneDialogueNameplate:
    .incbin "baserom_us.gba", 0xE03C0, 0xE03D4 - 0xE03C0
    .global RelocateEntityToMap__FP14GameSceneStateiUiiiUi
    .thumb_func
RelocateEntityToMap__FP14GameSceneStateiUiiiUi:
    .incbin "baserom_us.gba", 0xE03D4, 0xE06A4 - 0xE03D4
    .global RunGameSceneState
    .thumb_func
RunGameSceneState:
    .incbin "baserom_us.gba", 0xE06A4, 0xE12B4 - 0xE06A4
    .word gText_HelpMenu_Crops
    .word gText_HelpMenu_Animals
    .word gText_HelpMenu_UsefulTips
    .word gText_HelpMenu_Exit
    .incbin "baserom_us.gba", 0xE12C4, 0xE1EC8 - 0xE12C4
    .word gText_HelpMenu_Crops
    .word gText_HelpMenu_Animals
    .word gText_HelpMenu_UsefulTips
    .word gText_HelpMenu_Exit
    .incbin "baserom_us.gba", 0xE1ED8, 0xE2F70 - 0xE1ED8
    .word gScreenFlashBlendStrengths
    .incbin "baserom_us.gba", 0xE2F74, 0xE3610 - 0xE2F74
    .global _._14GameSceneState
    .thumb_func
_._14GameSceneState:
    .incbin "baserom_us.gba", 0xE3610, 0xE4AA0 - 0xE3610
    .global EraseSavedMapTreeNodes
    .thumb_func
EraseSavedMapTreeNodes:
    .incbin "baserom_us.gba", 0xE4AA0, 0xE4B18 - 0xE4AA0
.endif
