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
    .incbin "baserom_jp.gba", 0xDFDB0, 0xDFE54 - 0xDFDB0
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
    .incbin "baserom_jp.gba", 0xE3120, 0xE4BE8 - 0xE3120
    .word gEntityEventScrollingSpriteTypes
    .incbin "baserom_jp.gba", 0xE4BEC, 0xE4CC4 - 0xE4BEC
    .word gEntityEventScrollingSpriteTypes
    .incbin "baserom_jp.gba", 0xE4CC8, 0xE4CCC - 0xE4CC8
    .word gEntityEventScrollingHeights
    .word gEntityEventScrollingSpeeds
    .incbin "baserom_jp.gba", 0xE4CD4, 0xE4D5C - 0xE4CD4
    .word gEntityEventScrollingSpriteTypes
    .incbin "baserom_jp.gba", 0xE4D60, 0xE6960 - 0xE4D60
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6964, 0xE69B8 - 0xE6964
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE69BC, 0xE6A10 - 0xE69BC
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6A14, 0xE6A84 - 0xE6A14
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6A88, 0xE6AA0 - 0xE6A88
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6AA4, 0xE6AE0 - 0xE6AA4
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6AE4, 0xE6B68 - 0xE6AE4
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6B6C, 0xE6B84 - 0xE6B6C
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6B88, 0xE6BA0 - 0xE6B88
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6BA4, 0xE6BDC - 0xE6BA4
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6BE0, 0xE6C90 - 0xE6BE0
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6C94, 0xE6CAC - 0xE6C94
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6CB0, 0xE6CC8 - 0xE6CB0
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6CCC, 0xE6CE4 - 0xE6CCC
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6CE8, 0xE6D18 - 0xE6CE8
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6D1C, 0xE6DAC - 0xE6D1C
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6DB0, 0xE6DF0 - 0xE6DB0
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6DF4, 0xE6E64 - 0xE6DF4
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6E68, 0xE6E80 - 0xE6E68
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6E84, 0xE6EC0 - 0xE6E84
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6EC4, 0xE6F64 - 0xE6EC4
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6F68, 0xE6F80 - 0xE6F68
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6F84, 0xE6F9C - 0xE6F84
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6FA0, 0xE6FDC - 0xE6FA0
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE6FE0, 0xE70A8 - 0xE6FE0
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE70AC, 0xE70C4 - 0xE70AC
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE70C8, 0xE70E0 - 0xE70C8
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE70E4, 0xE70FC - 0xE70E4
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE7100, 0xE713C - 0xE7100
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE7140, 0xE7224 - 0xE7140
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE7228, 0xE7240 - 0xE7228
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE7244, 0xE725C - 0xE7244
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE7260, 0xE7278 - 0xE7260
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE727C, 0xE7298 - 0xE727C
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE729C, 0xE72D8 - 0xE729C
    .word gText_Fallback_Error
    .incbin "baserom_jp.gba", 0xE72DC, 0xE857C - 0xE72DC
    .word gFarmingTutorialScriptIds
    .incbin "baserom_jp.gba", 0xE8580, 0xE8C70 - 0xE8580
    .word gMainMenuSpriteResourceArchive
    .incbin "baserom_jp.gba", 0xE8C74, 0xE8C78 - 0xE8C74
    .word gMenuEntryIds
    .incbin "baserom_jp.gba", 0xE8C7C, 0xE95B8 - 0xE8C7C
    .word gText_AnimalFestival_LivestockContestantNames
    .incbin "baserom_jp.gba", 0xE95BC, 0xE98CC - 0xE95BC
    .word gHorseRacePrizeCatalog
    .incbin "baserom_jp.gba", 0xE98D0, 0xEACD4 - 0xE98D0
    .word gResourceSpritePackedCellSizes
    .incbin "baserom_jp.gba", 0xEACD8, 0xEB65C - 0xEACD8
    .word gText_LinkCommunication_Waiting
    .incbin "baserom_jp.gba", 0xEB660, 0xEB69C - 0xEB660
    .word gText_LinkCommunication_SendingGameData
    .incbin "baserom_jp.gba", 0xEB6A0, 0xEB6C4 - 0xEB6A0
    .word gText_LinkCommunication_TestingConnection
    .incbin "baserom_jp.gba", 0xEB6C8, 0xEB700 - 0xEB6C8
    .word gText_LinkCommunication_CannotResendPreviousData
    .incbin "baserom_jp.gba", 0xEB704, 0xEB744 - 0xEB704
    .word gText_LinkCommunication_ProceedQuestion
    .word gText_LinkCommunication_Yes
    .word gText_LinkCommunication_No
    .incbin "baserom_jp.gba", 0xEB750, 0xEB7A8 - 0xEB750
    .word gText_LinkCommunication_WaitingForOtherPlayer
    .incbin "baserom_jp.gba", 0xEB7AC, 0xEB7E4 - 0xEB7AC
    .word gText_LinkCommunication_NowSendingData
    .incbin "baserom_jp.gba", 0xEB7E8, 0xEB828 - 0xEB7E8
    .word gText_LinkCommunication_DataExchangeFailed
    .incbin "baserom_jp.gba", 0xEB82C, 0xEB870 - 0xEB82C
    .word gText_LinkCommunication_Yes
    .word gText_LinkCommunication_No
    .incbin "baserom_jp.gba", 0xEB878, 0xEBBFC - 0xEB878
    .word gText_StaminaRecoveryStatus
    .incbin "baserom_jp.gba", 0xEBC00, 0xEBC14 - 0xEBC00
    .word gText_FatigueRecoveryStatus
    .incbin "baserom_jp.gba", 0xEBC18, 0xEBFF8 - 0xEBC18
    .word gText_Calendar_Spring
    .incbin "baserom_jp.gba", 0xEBFFC, 0xEC024 - 0xEBFFC
    .word gText_Calendar_Summer
    .incbin "baserom_jp.gba", 0xEC028, 0xEC02C - 0xEC028
    .word gText_Calendar_Autumn
    .incbin "baserom_jp.gba", 0xEC030, 0xEC060 - 0xEC030
    .word gText_Calendar_Winter
    .incbin "baserom_jp.gba", 0xEC064, 0xEDA1C - 0xEC064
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
    .incbin "baserom_us.gba", 0xE029C, 0xE0340 - 0xE029C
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
    .incbin "baserom_us.gba", 0xE3610, 0xE50D8 - 0xE3610
    .word gEntityEventScrollingSpriteTypes
    .incbin "baserom_us.gba", 0xE50DC, 0xE51B4 - 0xE50DC
    .word gEntityEventScrollingSpriteTypes
    .incbin "baserom_us.gba", 0xE51B8, 0xE51BC - 0xE51B8
    .word gEntityEventScrollingHeights
    .word gEntityEventScrollingSpeeds
    .incbin "baserom_us.gba", 0xE51C4, 0xE524C - 0xE51C4
    .word gEntityEventScrollingSpriteTypes
    .incbin "baserom_us.gba", 0xE5250, 0xE6E50 - 0xE5250
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE6E54, 0xE6EA8 - 0xE6E54
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE6EAC, 0xE6F00 - 0xE6EAC
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE6F04, 0xE6F74 - 0xE6F04
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE6F78, 0xE6F90 - 0xE6F78
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE6F94, 0xE6FD0 - 0xE6F94
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE6FD4, 0xE7058 - 0xE6FD4
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE705C, 0xE7074 - 0xE705C
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7078, 0xE7090 - 0xE7078
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7094, 0xE70CC - 0xE7094
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE70D0, 0xE7180 - 0xE70D0
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7184, 0xE719C - 0xE7184
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE71A0, 0xE71B8 - 0xE71A0
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE71BC, 0xE71D4 - 0xE71BC
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE71D8, 0xE7208 - 0xE71D8
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE720C, 0xE729C - 0xE720C
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE72A0, 0xE72E0 - 0xE72A0
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE72E4, 0xE7354 - 0xE72E4
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7358, 0xE7370 - 0xE7358
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7374, 0xE73B0 - 0xE7374
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE73B4, 0xE7454 - 0xE73B4
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7458, 0xE7470 - 0xE7458
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7474, 0xE748C - 0xE7474
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7490, 0xE74CC - 0xE7490
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE74D0, 0xE7598 - 0xE74D0
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE759C, 0xE75B4 - 0xE759C
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE75B8, 0xE75D0 - 0xE75B8
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE75D4, 0xE75EC - 0xE75D4
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE75F0, 0xE762C - 0xE75F0
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7630, 0xE7714 - 0xE7630
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7718, 0xE7730 - 0xE7718
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7734, 0xE774C - 0xE7734
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE7750, 0xE7768 - 0xE7750
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE776C, 0xE7788 - 0xE776C
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE778C, 0xE77C8 - 0xE778C
    .word gText_Fallback_Error
    .incbin "baserom_us.gba", 0xE77CC, 0xE8A6C - 0xE77CC
    .word gFarmingTutorialScriptIds
    .incbin "baserom_us.gba", 0xE8A70, 0xE9160 - 0xE8A70
    .word gMainMenuSpriteResourceArchive
    .incbin "baserom_us.gba", 0xE9164, 0xE9168 - 0xE9164
    .word gMenuEntryIds
    .incbin "baserom_us.gba", 0xE916C, 0xE9AA8 - 0xE916C
    .word gText_AnimalFestival_LivestockContestantNames
    .incbin "baserom_us.gba", 0xE9AAC, 0xE9DBC - 0xE9AAC
    .word gHorseRacePrizeCatalog
    .incbin "baserom_us.gba", 0xE9DC0, 0xEB1C4 - 0xE9DC0
    .word gResourceSpritePackedCellSizes
    .incbin "baserom_us.gba", 0xEB1C8, 0xEBB4C - 0xEB1C8
    .word gText_LinkCommunication_Waiting
    .incbin "baserom_us.gba", 0xEBB50, 0xEBB8C - 0xEBB50
    .word gText_LinkCommunication_SendingGameData
    .incbin "baserom_us.gba", 0xEBB90, 0xEBBB4 - 0xEBB90
    .word gText_LinkCommunication_TestingConnection
    .incbin "baserom_us.gba", 0xEBBB8, 0xEBBF0 - 0xEBBB8
    .word gText_LinkCommunication_CannotResendPreviousData
    .incbin "baserom_us.gba", 0xEBBF4, 0xEBC34 - 0xEBBF4
    .word gText_LinkCommunication_ProceedQuestion
    .word gText_LinkCommunication_Yes
    .word gText_LinkCommunication_No
    .incbin "baserom_us.gba", 0xEBC40, 0xEBC98 - 0xEBC40
    .word gText_LinkCommunication_WaitingForOtherPlayer
    .incbin "baserom_us.gba", 0xEBC9C, 0xEBCD4 - 0xEBC9C
    .word gText_LinkCommunication_NowSendingData
    .incbin "baserom_us.gba", 0xEBCD8, 0xEBD18 - 0xEBCD8
    .word gText_LinkCommunication_DataExchangeFailed
    .incbin "baserom_us.gba", 0xEBD1C, 0xEBD60 - 0xEBD1C
    .word gText_LinkCommunication_Yes
    .word gText_LinkCommunication_No
    .incbin "baserom_us.gba", 0xEBD68, 0xEC0EC - 0xEBD68
    .word gText_StaminaRecoveryStatus
    .incbin "baserom_us.gba", 0xEC0F0, 0xEC104 - 0xEC0F0
    .word gText_FatigueRecoveryStatus
    .incbin "baserom_us.gba", 0xEC108, 0xEC4E8 - 0xEC108
    .word gText_Calendar_Spring
    .incbin "baserom_us.gba", 0xEC4EC, 0xEC514 - 0xEC4EC
    .word gText_Calendar_Summer
    .incbin "baserom_us.gba", 0xEC518, 0xEC51C - 0xEC518
    .word gText_Calendar_Autumn
    .incbin "baserom_us.gba", 0xEC520, 0xEC550 - 0xEC520
    .word gText_Calendar_Winter
    .incbin "baserom_us.gba", 0xEC554, 0xEDF0C - 0xEC554
.endif
