    .text
    .thumb
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0xE8F34, 0xE8F40 - 0xE8F34
    .global FormatUnsignedDecimal
    .thumb_func
FormatUnsignedDecimal:
    .incbin "baserom_jp.gba", 0xE8F40, 0xE90A0 - 0xE8F40
    .global _._15UiTextRowOutput
    .thumb_func
_._15UiTextRowOutput:
    .incbin "baserom_jp.gba", 0xE90A0, 0xE95B8 - 0xE90A0
    .word gText_AnimalFestival_LivestockContestantNames
    .incbin "baserom_jp.gba", 0xE95BC, 0xE98CC - 0xE95BC
    .word gHorseRacePrizeCatalog
    .incbin "baserom_jp.gba", 0xE98D0, 0xE99C8 - 0xE98D0
    .global _._22IndexedResourceArchive
    .thumb_func
_._22IndexedResourceArchive:
    .incbin "baserom_jp.gba", 0xE99C8, 0xEA0D8 - 0xE99C8
    .global __26FarmMapScreenIndoorMarkers
    .thumb_func
__26FarmMapScreenIndoorMarkers:
    .incbin "baserom_jp.gba", 0xEA0D8, 0xEACD4 - 0xEA0D8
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
    .incbin "baserom_us.gba", 0xE9424, 0xE9430 - 0xE9424
    .global FormatUnsignedDecimal
    .thumb_func
FormatUnsignedDecimal:
    .incbin "baserom_us.gba", 0xE9430, 0xE9590 - 0xE9430
    .global _._15UiTextRowOutput
    .thumb_func
_._15UiTextRowOutput:
    .incbin "baserom_us.gba", 0xE9590, 0xE9AA8 - 0xE9590
    .word gText_AnimalFestival_LivestockContestantNames
    .incbin "baserom_us.gba", 0xE9AAC, 0xE9DBC - 0xE9AAC
    .word gHorseRacePrizeCatalog
    .incbin "baserom_us.gba", 0xE9DC0, 0xE9EB8 - 0xE9DC0
    .global _._22IndexedResourceArchive
    .thumb_func
_._22IndexedResourceArchive:
    .incbin "baserom_us.gba", 0xE9EB8, 0xEA5C8 - 0xE9EB8
    .global __26FarmMapScreenIndoorMarkers
    .thumb_func
__26FarmMapScreenIndoorMarkers:
    .incbin "baserom_us.gba", 0xEA5C8, 0xEB1C4 - 0xEA5C8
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
