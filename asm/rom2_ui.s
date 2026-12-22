    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_24UiTextWindowSetupCommand
__vt_24UiTextWindowSetupCommand:
    .incbin "baserom_jp.gba", 0xEF8B8, 0xEF8C8 - 0xEF8B8
    .global __vt_25UiTextOutputUploadCommand
__vt_25UiTextOutputUploadCommand:
    .incbin "baserom_jp.gba", 0xEF8C8, 0xEF8D8 - 0xEF8C8
    .global __vt_20UiDmaTransferCommand
__vt_20UiDmaTransferCommand:
    .incbin "baserom_jp.gba", 0xEF8D8, 0xEF8E8 - 0xEF8D8
    .global __vt_18UiTextInputAdapter
__vt_18UiTextInputAdapter:
    .incbin "baserom_jp.gba", 0xEF8E8, 0xEF900 - 0xEF8E8
    .global __vt_15UiTextRowOutput
__vt_15UiTextRowOutput:
    .incbin "baserom_jp.gba", 0xEF900, 0xEF920 - 0xEF900
    .global __vt_21UiTextTileCopyCommand
__vt_21UiTextTileCopyCommand:
    .incbin "baserom_jp.gba", 0xEF920, 0xEF930 - 0xEF920
    .global __vt_11UiTextInput
__vt_11UiTextInput:
    .incbin "baserom_jp.gba", 0xEF930, 0xEF968 - 0xEF930
    .global __vt_21FrisbeeScoreboardCore
__vt_21FrisbeeScoreboardCore:
    .incbin "baserom_jp.gba", 0xEF968, 0xEF974 - 0xEF968
    .global __vt_22FrisbeeScoreboardScene
__vt_22FrisbeeScoreboardScene:
    .incbin "baserom_jp.gba", 0xEF974, 0xEF984 - 0xEF974
    .global __vt_11FrisbeeCore
__vt_11FrisbeeCore:
    .incbin "baserom_jp.gba", 0xEF984, 0xEF990 - 0xEF984
    .global __vt_20FrisbeeTextVariables
__vt_20FrisbeeTextVariables:
    .incbin "baserom_jp.gba", 0xEF990, 0xEF9A0 - 0xEF990
    .global __vt_12FrisbeeScene
__vt_12FrisbeeScene:
    .incbin "baserom_jp.gba", 0xEF9A0, 0xEF9B0 - 0xEF9A0
    .global __vt_13HorseRaceCore
__vt_13HorseRaceCore:
    .incbin "baserom_jp.gba", 0xEF9B0, 0xEF9BC - 0xEF9B0
    .global __vt_22HorseRaceTextVariables
__vt_22HorseRaceTextVariables:
    .incbin "baserom_jp.gba", 0xEF9BC, 0xEF9CC - 0xEF9BC
    .global __vt_14HorseRaceScene
__vt_14HorseRaceScene:
    .incbin "baserom_jp.gba", 0xEF9CC, 0xEF9DC - 0xEF9CC
    .global __vt_26HorseRaceMedalExchangeCore
__vt_26HorseRaceMedalExchangeCore:
    .incbin "baserom_jp.gba", 0xEF9DC, 0xEF9E8 - 0xEF9DC
    .global __vt_27HorseRacePrizeTextVariables
__vt_27HorseRacePrizeTextVariables:
    .incbin "baserom_jp.gba", 0xEF9E8, 0xEF9F8 - 0xEF9E8
    .global __vt_27HorseRaceMedalExchangeScene
__vt_27HorseRaceMedalExchangeScene:
    .incbin "baserom_jp.gba", 0xEF9F8, 0xEFA08 - 0xEF9F8
.else
    .global __vt_24UiTextWindowSetupCommand
__vt_24UiTextWindowSetupCommand:
    .incbin "baserom_us.gba", 0xEFDB8, 0xEFDC8 - 0xEFDB8
    .global __vt_25UiTextOutputUploadCommand
__vt_25UiTextOutputUploadCommand:
    .incbin "baserom_us.gba", 0xEFDC8, 0xEFDD8 - 0xEFDC8
    .global __vt_20UiDmaTransferCommand
__vt_20UiDmaTransferCommand:
    .incbin "baserom_us.gba", 0xEFDD8, 0xEFDE8 - 0xEFDD8
    .global __vt_18UiTextInputAdapter
__vt_18UiTextInputAdapter:
    .incbin "baserom_us.gba", 0xEFDE8, 0xEFE00 - 0xEFDE8
    .global __vt_15UiTextRowOutput
__vt_15UiTextRowOutput:
    .incbin "baserom_us.gba", 0xEFE00, 0xEFE20 - 0xEFE00
    .global __vt_21UiTextTileCopyCommand
__vt_21UiTextTileCopyCommand:
    .incbin "baserom_us.gba", 0xEFE20, 0xEFE30 - 0xEFE20
    .global __vt_11UiTextInput
__vt_11UiTextInput:
    .incbin "baserom_us.gba", 0xEFE30, 0xEFE68 - 0xEFE30
    .global __vt_21FrisbeeScoreboardCore
__vt_21FrisbeeScoreboardCore:
    .incbin "baserom_us.gba", 0xEFE68, 0xEFE74 - 0xEFE68
    .global __vt_22FrisbeeScoreboardScene
__vt_22FrisbeeScoreboardScene:
    .incbin "baserom_us.gba", 0xEFE74, 0xEFE84 - 0xEFE74
    .global __vt_11FrisbeeCore
__vt_11FrisbeeCore:
    .incbin "baserom_us.gba", 0xEFE84, 0xEFE90 - 0xEFE84
    .global __vt_20FrisbeeTextVariables
__vt_20FrisbeeTextVariables:
    .incbin "baserom_us.gba", 0xEFE90, 0xEFEA0 - 0xEFE90
    .global __vt_12FrisbeeScene
__vt_12FrisbeeScene:
    .incbin "baserom_us.gba", 0xEFEA0, 0xEFEB0 - 0xEFEA0
    .global __vt_13HorseRaceCore
__vt_13HorseRaceCore:
    .incbin "baserom_us.gba", 0xEFEB0, 0xEFEBC - 0xEFEB0
    .global __vt_22HorseRaceTextVariables
__vt_22HorseRaceTextVariables:
    .incbin "baserom_us.gba", 0xEFEBC, 0xEFECC - 0xEFEBC
    .global __vt_14HorseRaceScene
__vt_14HorseRaceScene:
    .incbin "baserom_us.gba", 0xEFECC, 0xEFEDC - 0xEFECC
    .global __vt_26HorseRaceMedalExchangeCore
__vt_26HorseRaceMedalExchangeCore:
    .incbin "baserom_us.gba", 0xEFEDC, 0xEFEE8 - 0xEFEDC
    .global __vt_27HorseRacePrizeTextVariables
__vt_27HorseRacePrizeTextVariables:
    .incbin "baserom_us.gba", 0xEFEE8, 0xEFEF8 - 0xEFEE8
    .global __vt_27HorseRaceMedalExchangeScene
__vt_27HorseRaceMedalExchangeScene:
    .incbin "baserom_us.gba", 0xEFEF8, 0xEFF08 - 0xEFEF8
.endif
