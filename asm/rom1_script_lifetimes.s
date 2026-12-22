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
    .incbin "baserom_jp.gba", 0xEA0D8, 0xEA494 - 0xEA0D8
    .global InsertWithHint__23ResourceSpriteTileCacheG27ResourceSpriteCacheIteratorRC23ResourceSpriteTileEntry
    .thumb_func
InsertWithHint__23ResourceSpriteTileCacheG27ResourceSpriteCacheIteratorRC23ResourceSpriteTileEntry:
    .incbin "baserom_jp.gba", 0xEA494, 0xEA64C - 0xEA494
    .global EraseRedBlackTreeNode
    .thumb_func
EraseRedBlackTreeNode:
    .incbin "baserom_jp.gba", 0xEA64C, 0xEA9C0 - 0xEA64C
    .global InsertWithHint__26ResourceSpritePaletteCacheG27ResourceSpriteCacheIteratorRC26ResourceSpritePaletteEntry
    .thumb_func
InsertWithHint__26ResourceSpritePaletteCacheG27ResourceSpriteCacheIteratorRC26ResourceSpritePaletteEntry:
    .incbin "baserom_jp.gba", 0xEA9C0, 0xEAB78 - 0xEA9C0
    .global NextRedBlackTreeNode
    .thumb_func
NextRedBlackTreeNode:
    .incbin "baserom_jp.gba", 0xEAB78, 0xEABAC - 0xEAB78
    .global EraseResourceSpriteTileNodes
    .thumb_func
EraseResourceSpriteTileNodes:
    .incbin "baserom_jp.gba", 0xEABAC, 0xEABD8 - 0xEABAC
    .global EraseResourceSpritePaletteNodes
    .thumb_func
EraseResourceSpritePaletteNodes:
    .incbin "baserom_jp.gba", 0xEABD8, 0xEAC04 - 0xEABD8
    .global DrawCachedResourceSprites
    .thumb_func
DrawCachedResourceSprites:
    .incbin "baserom_jp.gba", 0xEAC04, 0xEACD4 - 0xEAC04
    .word gResourceSpritePackedCellSizes
    .incbin "baserom_jp.gba", 0xEACD8, 0xEAE18 - 0xEACD8
    .global __29ResourceSpriteRendererStorage
    .thumb_func
__29ResourceSpriteRendererStorage:
    .incbin "baserom_jp.gba", 0xEAE18, 0xEB0A4 - 0xEAE18
    .global InsertWithHint__19TownMapMarkerCountsRC21TownMapMarkerIteratorRC23TownMapMarkerCountEntry
    .thumb_func
InsertWithHint__19TownMapMarkerCountsRC21TownMapMarkerIteratorRC23TownMapMarkerCountEntry:
    .incbin "baserom_jp.gba", 0xEB0A4, 0xEB3E8 - 0xEB0A4
    .global __lower_bound__H4ZPUiZUiZt4less1ZUiZl_X01T0RCX11X21PX31_X01
    .thumb_func
__lower_bound__H4ZPUiZUiZt4less1ZUiZl_X01T0RCX11X21PX31_X01:
    .incbin "baserom_jp.gba", 0xEB3E8, 0xEB554 - 0xEB3E8
    .global _._26GameSceneMenuSelectionCore
    .thumb_func
_._26GameSceneMenuSelectionCore:
    .incbin "baserom_jp.gba", 0xEB554, 0xEB65C - 0xEB554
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
    .incbin "baserom_jp.gba", 0xEB878, 0xEBAEC - 0xEB878
    .global SetMode__18JoyBusLinkProtocolUi
    .thumb_func
SetMode__18JoyBusLinkProtocolUi:
    .incbin "baserom_jp.gba", 0xEBAEC, 0xEBBFC - 0xEBAEC
    .word gText_StaminaRecoveryStatus
    .incbin "baserom_jp.gba", 0xEBC00, 0xEBC14 - 0xEBC00
    .word gText_FatigueRecoveryStatus
    .incbin "baserom_jp.gba", 0xEBC18, 0xEBE04 - 0xEBC18
    .global find__H2ZCUsZUs_PX01T0RCX11_PX01
    .thumb_func
find__H2ZCUsZUs_PX01T0RCX11_PX01:
    .incbin "baserom_jp.gba", 0xEBE04, 0xEBE78 - 0xEBE04
    .global find__H2ZUsZUs_PX01T0RCX11_PX01
    .thumb_func
find__H2ZUsZUs_PX01T0RCX11_PX01:
    .incbin "baserom_jp.gba", 0xEBE78, 0xEBEEC - 0xEBE78
    .global find__H2ZC23HarvestSpriteWorkTargetZ23HarvestSpriteWorkTarget_PX01T0RCX11_PX01
    .thumb_func
find__H2ZC23HarvestSpriteWorkTargetZ23HarvestSpriteWorkTarget_PX01T0RCX11_PX01:
    .incbin "baserom_jp.gba", 0xEBEEC, 0xEBFF8 - 0xEBEEC
    .word gText_Calendar_Spring
    .incbin "baserom_jp.gba", 0xEBFFC, 0xEC024 - 0xEBFFC
    .word gText_Calendar_Summer
    .incbin "baserom_jp.gba", 0xEC028, 0xEC02C - 0xEC028
    .word gText_Calendar_Autumn
    .incbin "baserom_jp.gba", 0xEC030, 0xEC060 - 0xEC030
    .word gText_Calendar_Winter
    .incbin "baserom_jp.gba", 0xEC064, 0xEC354 - 0xEC064
    .global InsertSavedMapTreeEntry
    .thumb_func
InsertSavedMapTreeEntry:
    .incbin "baserom_jp.gba", 0xEC354, 0xEC44C - 0xEC354
    .global __12SavedMapTree
    .thumb_func
__12SavedMapTree:
    .incbin "baserom_jp.gba", 0xEC44C, 0xEC488 - 0xEC44C
    .global __as__23WorldSpriteEffectFramesRC23WorldSpriteEffectFrames
    .thumb_func
__as__23WorldSpriteEffectFramesRC23WorldSpriteEffectFrames:
    .incbin "baserom_jp.gba", 0xEC488, 0xED2F0 - 0xEC488
    .global __27WateringMinigameTileHandles
    .thumb_func
__27WateringMinigameTileHandles:
    .incbin "baserom_jp.gba", 0xED2F0, 0xED47C - 0xED2F0
    .global __15UiVCountBindingRCP14ShopScreenCore
    .thumb_func
__15UiVCountBindingRCP14ShopScreenCore:
    .incbin "baserom_jp.gba", 0xED47C, 0xED4C8 - 0xED47C
    .global _._15UiVCountBinding
    .thumb_func
_._15UiVCountBinding:
    .incbin "baserom_jp.gba", 0xED4C8, 0xED514 - 0xED4C8
    .global EraseShopResourceSlotNodes
    .thumb_func
EraseShopResourceSlotNodes:
    .incbin "baserom_jp.gba", 0xED514, 0xED6B4 - 0xED514
    .global InsertWithHint__19ShopResourceSlotMapG24ShopResourceSlotIteratorRC21ShopResourceSlotEntry
    .thumb_func
InsertWithHint__19ShopResourceSlotMapG24ShopResourceSlotIteratorRC21ShopResourceSlotEntry:
    .incbin "baserom_jp.gba", 0xED6B4, 0xED8BC - 0xED6B4
    .global ClearNodes__25GameSceneMenuCommandQueue
    .thumb_func
ClearNodes__25GameSceneMenuCommandQueue:
    .incbin "baserom_jp.gba", 0xED8BC, 0xEDA1C - 0xED8BC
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
    .incbin "baserom_us.gba", 0xEA5C8, 0xEA984 - 0xEA5C8
    .global InsertWithHint__23ResourceSpriteTileCacheG27ResourceSpriteCacheIteratorRC23ResourceSpriteTileEntry
    .thumb_func
InsertWithHint__23ResourceSpriteTileCacheG27ResourceSpriteCacheIteratorRC23ResourceSpriteTileEntry:
    .incbin "baserom_us.gba", 0xEA984, 0xEAB3C - 0xEA984
    .global EraseRedBlackTreeNode
    .thumb_func
EraseRedBlackTreeNode:
    .incbin "baserom_us.gba", 0xEAB3C, 0xEAEB0 - 0xEAB3C
    .global InsertWithHint__26ResourceSpritePaletteCacheG27ResourceSpriteCacheIteratorRC26ResourceSpritePaletteEntry
    .thumb_func
InsertWithHint__26ResourceSpritePaletteCacheG27ResourceSpriteCacheIteratorRC26ResourceSpritePaletteEntry:
    .incbin "baserom_us.gba", 0xEAEB0, 0xEB068 - 0xEAEB0
    .global NextRedBlackTreeNode
    .thumb_func
NextRedBlackTreeNode:
    .incbin "baserom_us.gba", 0xEB068, 0xEB09C - 0xEB068
    .global EraseResourceSpriteTileNodes
    .thumb_func
EraseResourceSpriteTileNodes:
    .incbin "baserom_us.gba", 0xEB09C, 0xEB0C8 - 0xEB09C
    .global EraseResourceSpritePaletteNodes
    .thumb_func
EraseResourceSpritePaletteNodes:
    .incbin "baserom_us.gba", 0xEB0C8, 0xEB0F4 - 0xEB0C8
    .global DrawCachedResourceSprites
    .thumb_func
DrawCachedResourceSprites:
    .incbin "baserom_us.gba", 0xEB0F4, 0xEB1C4 - 0xEB0F4
    .word gResourceSpritePackedCellSizes
    .incbin "baserom_us.gba", 0xEB1C8, 0xEB308 - 0xEB1C8
    .global __29ResourceSpriteRendererStorage
    .thumb_func
__29ResourceSpriteRendererStorage:
    .incbin "baserom_us.gba", 0xEB308, 0xEB594 - 0xEB308
    .global InsertWithHint__19TownMapMarkerCountsRC21TownMapMarkerIteratorRC23TownMapMarkerCountEntry
    .thumb_func
InsertWithHint__19TownMapMarkerCountsRC21TownMapMarkerIteratorRC23TownMapMarkerCountEntry:
    .incbin "baserom_us.gba", 0xEB594, 0xEB8D8 - 0xEB594
    .global __lower_bound__H4ZPUiZUiZt4less1ZUiZl_X01T0RCX11X21PX31_X01
    .thumb_func
__lower_bound__H4ZPUiZUiZt4less1ZUiZl_X01T0RCX11X21PX31_X01:
    .incbin "baserom_us.gba", 0xEB8D8, 0xEBA44 - 0xEB8D8
    .global _._26GameSceneMenuSelectionCore
    .thumb_func
_._26GameSceneMenuSelectionCore:
    .incbin "baserom_us.gba", 0xEBA44, 0xEBB4C - 0xEBA44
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
    .incbin "baserom_us.gba", 0xEBD68, 0xEBFDC - 0xEBD68
    .global SetMode__18JoyBusLinkProtocolUi
    .thumb_func
SetMode__18JoyBusLinkProtocolUi:
    .incbin "baserom_us.gba", 0xEBFDC, 0xEC0EC - 0xEBFDC
    .word gText_StaminaRecoveryStatus
    .incbin "baserom_us.gba", 0xEC0F0, 0xEC104 - 0xEC0F0
    .word gText_FatigueRecoveryStatus
    .incbin "baserom_us.gba", 0xEC108, 0xEC2F4 - 0xEC108
    .global find__H2ZCUsZUs_PX01T0RCX11_PX01
    .thumb_func
find__H2ZCUsZUs_PX01T0RCX11_PX01:
    .incbin "baserom_us.gba", 0xEC2F4, 0xEC368 - 0xEC2F4
    .global find__H2ZUsZUs_PX01T0RCX11_PX01
    .thumb_func
find__H2ZUsZUs_PX01T0RCX11_PX01:
    .incbin "baserom_us.gba", 0xEC368, 0xEC3DC - 0xEC368
    .global find__H2ZC23HarvestSpriteWorkTargetZ23HarvestSpriteWorkTarget_PX01T0RCX11_PX01
    .thumb_func
find__H2ZC23HarvestSpriteWorkTargetZ23HarvestSpriteWorkTarget_PX01T0RCX11_PX01:
    .incbin "baserom_us.gba", 0xEC3DC, 0xEC4E8 - 0xEC3DC
    .word gText_Calendar_Spring
    .incbin "baserom_us.gba", 0xEC4EC, 0xEC514 - 0xEC4EC
    .word gText_Calendar_Summer
    .incbin "baserom_us.gba", 0xEC518, 0xEC51C - 0xEC518
    .word gText_Calendar_Autumn
    .incbin "baserom_us.gba", 0xEC520, 0xEC550 - 0xEC520
    .word gText_Calendar_Winter
    .incbin "baserom_us.gba", 0xEC554, 0xEC844 - 0xEC554
    .global InsertSavedMapTreeEntry
    .thumb_func
InsertSavedMapTreeEntry:
    .incbin "baserom_us.gba", 0xEC844, 0xEC93C - 0xEC844
    .global __12SavedMapTree
    .thumb_func
__12SavedMapTree:
    .incbin "baserom_us.gba", 0xEC93C, 0xEC978 - 0xEC93C
    .global __as__23WorldSpriteEffectFramesRC23WorldSpriteEffectFrames
    .thumb_func
__as__23WorldSpriteEffectFramesRC23WorldSpriteEffectFrames:
    .incbin "baserom_us.gba", 0xEC978, 0xED7E0 - 0xEC978
    .global __27WateringMinigameTileHandles
    .thumb_func
__27WateringMinigameTileHandles:
    .incbin "baserom_us.gba", 0xED7E0, 0xED96C - 0xED7E0
    .global __15UiVCountBindingRCP14ShopScreenCore
    .thumb_func
__15UiVCountBindingRCP14ShopScreenCore:
    .incbin "baserom_us.gba", 0xED96C, 0xED9B8 - 0xED96C
    .global _._15UiVCountBinding
    .thumb_func
_._15UiVCountBinding:
    .incbin "baserom_us.gba", 0xED9B8, 0xEDA04 - 0xED9B8
    .global EraseShopResourceSlotNodes
    .thumb_func
EraseShopResourceSlotNodes:
    .incbin "baserom_us.gba", 0xEDA04, 0xEDBA4 - 0xEDA04
    .global InsertWithHint__19ShopResourceSlotMapG24ShopResourceSlotIteratorRC21ShopResourceSlotEntry
    .thumb_func
InsertWithHint__19ShopResourceSlotMapG24ShopResourceSlotIteratorRC21ShopResourceSlotEntry:
    .incbin "baserom_us.gba", 0xEDBA4, 0xEDDAC - 0xEDBA4
    .global ClearNodes__25GameSceneMenuCommandQueue
    .thumb_func
ClearNodes__25GameSceneMenuCommandQueue:
    .incbin "baserom_us.gba", 0xEDDAC, 0xEDF0C - 0xEDDAC
.endif
