    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_19IntroStorySceneCore
__vt_19IntroStorySceneCore:
    .incbin "baserom_jp.gba", 0xEFA1C, 0xEFA28 - 0xEFA1C
    .global __vt_23IntroStoryTextVariables
__vt_23IntroStoryTextVariables:
    .incbin "baserom_jp.gba", 0xEFA28, 0xEFA38 - 0xEFA28
    .global __vt_15IntroStoryScene
__vt_15IntroStoryScene:
    .incbin "baserom_jp.gba", 0xEFA38, 0xEFA48 - 0xEFA38
    .global __vt_19FarmStatusToolsPage
__vt_19FarmStatusToolsPage:
    .incbin "baserom_jp.gba", 0xEFA48, 0xEFA58 - 0xEFA48
    .global __vt_22FarmStatusEarningsPage
__vt_22FarmStatusEarningsPage:
    .incbin "baserom_jp.gba", 0xEFA58, 0xEFA68 - 0xEFA58
    .global __vt_28FarmStatusHarvestSpritesPage
__vt_28FarmStatusHarvestSpritesPage:
    .incbin "baserom_jp.gba", 0xEFA68, 0xEFA78 - 0xEFA68
    .global __vt_19FarmStatusSheepPage
__vt_19FarmStatusSheepPage:
    .incbin "baserom_jp.gba", 0xEFA78, 0xEFA88 - 0xEFA78
    .global __vt_17FarmStatusCowPage
__vt_17FarmStatusCowPage:
    .incbin "baserom_jp.gba", 0xEFA88, 0xEFA98 - 0xEFA88
    .global __vt_21FarmStatusChickenPage
__vt_21FarmStatusChickenPage:
    .incbin "baserom_jp.gba", 0xEFA98, 0xEFAA8 - 0xEFA98
    .global __vt_20FarmStatusAnimalPage
__vt_20FarmStatusAnimalPage:
    .incbin "baserom_jp.gba", 0xEFAA8, 0xEFAB8 - 0xEFAA8
    .global __vt_22FarmStatusOverviewPage
__vt_22FarmStatusOverviewPage:
    .incbin "baserom_jp.gba", 0xEFAB8, 0xEFAC8 - 0xEFAB8
    .global __vt_20FarmStatusScreenCore
__vt_20FarmStatusScreenCore:
    .incbin "baserom_jp.gba", 0xEFAC8, 0xEFAD8 - 0xEFAC8
    .global __vt_21FarmStatusScreenScene
__vt_21FarmStatusScreenScene:
    .incbin "baserom_jp.gba", 0xEFAD8, 0xEFAE8 - 0xEFAD8
    .global __vt_27FestivalAnimalSelectionCore
__vt_27FestivalAnimalSelectionCore:
    .incbin "baserom_jp.gba", 0xEFAE8, 0xEFAF4 - 0xEFAE8
    .global __vt_28FestivalAnimalSelectionScene
__vt_28FestivalAnimalSelectionScene:
    .incbin "baserom_jp.gba", 0xEFAF4, 0xEFB04 - 0xEFAF4
    .global __vt_24NewGameBirthdayInputCore
__vt_24NewGameBirthdayInputCore:
    .incbin "baserom_jp.gba", 0xEFB04, 0xEFB10 - 0xEFB04
    .global __vt_25NewGameBirthdayInputScene
__vt_25NewGameBirthdayInputScene:
    .incbin "baserom_jp.gba", 0xEFB10, 0xEFB20 - 0xEFB10
    .global __vt_17FarmMapScreenCore
__vt_17FarmMapScreenCore:
    .incbin "baserom_jp.gba", 0xEFB20, 0xEFB2C - 0xEFB20
    .global __vt_18FarmMapScreenScene
__vt_18FarmMapScreenScene:
    .incbin "baserom_jp.gba", 0xEFB2C, 0xEFB3C - 0xEFB2C
    .global __vt_16OtherRecordsPage
__vt_16OtherRecordsPage:
    .incbin "baserom_jp.gba", 0xEFB3C, 0xEFB4C - 0xEFB3C
    .global __vt_18FishingRecordsPage
__vt_18FishingRecordsPage:
    .incbin "baserom_jp.gba", 0xEFB4C, 0xEFB5C - 0xEFB4C
    .global __vt_19ShippingRecordsPage
__vt_19ShippingRecordsPage:
    .incbin "baserom_jp.gba", 0xEFB5C, 0xEFB6C - 0xEFB5C
    .global __vt_21FarmDegreeRecordsPage
__vt_21FarmDegreeRecordsPage:
    .incbin "baserom_jp.gba", 0xEFB6C, 0xEFB7C - 0xEFB6C
    .global __vt_17RecordsScreenPage
__vt_17RecordsScreenPage:
    .incbin "baserom_jp.gba", 0xEFB7C, 0xEFB8C - 0xEFB7C
    .global __vt_17RecordsScreenCore
__vt_17RecordsScreenCore:
    .incbin "baserom_jp.gba", 0xEFB8C, 0xEFB9C - 0xEFB8C
    .global __vt_18RecordsScreenScene
__vt_18RecordsScreenScene:
    .incbin "baserom_jp.gba", 0xEFB9C, 0xEFBAC - 0xEFB9C
    .global __vt_22ResourceSpriteRenderer
__vt_22ResourceSpriteRenderer:
    .incbin "baserom_jp.gba", 0xEFBAC, 0xEFBB8 - 0xEFBAC
.else
    .global __vt_19IntroStorySceneCore
__vt_19IntroStorySceneCore:
    .incbin "baserom_us.gba", 0xEFF1C, 0xEFF28 - 0xEFF1C
    .global __vt_23IntroStoryTextVariables
__vt_23IntroStoryTextVariables:
    .incbin "baserom_us.gba", 0xEFF28, 0xEFF38 - 0xEFF28
    .global __vt_15IntroStoryScene
__vt_15IntroStoryScene:
    .incbin "baserom_us.gba", 0xEFF38, 0xEFF48 - 0xEFF38
    .global __vt_19FarmStatusToolsPage
__vt_19FarmStatusToolsPage:
    .incbin "baserom_us.gba", 0xEFF48, 0xEFF58 - 0xEFF48
    .global __vt_22FarmStatusEarningsPage
__vt_22FarmStatusEarningsPage:
    .incbin "baserom_us.gba", 0xEFF58, 0xEFF68 - 0xEFF58
    .global __vt_28FarmStatusHarvestSpritesPage
__vt_28FarmStatusHarvestSpritesPage:
    .incbin "baserom_us.gba", 0xEFF68, 0xEFF78 - 0xEFF68
    .global __vt_19FarmStatusSheepPage
__vt_19FarmStatusSheepPage:
    .incbin "baserom_us.gba", 0xEFF78, 0xEFF88 - 0xEFF78
    .global __vt_17FarmStatusCowPage
__vt_17FarmStatusCowPage:
    .incbin "baserom_us.gba", 0xEFF88, 0xEFF98 - 0xEFF88
    .global __vt_21FarmStatusChickenPage
__vt_21FarmStatusChickenPage:
    .incbin "baserom_us.gba", 0xEFF98, 0xEFFA8 - 0xEFF98
    .global __vt_20FarmStatusAnimalPage
__vt_20FarmStatusAnimalPage:
    .incbin "baserom_us.gba", 0xEFFA8, 0xEFFB8 - 0xEFFA8
    .global __vt_22FarmStatusOverviewPage
__vt_22FarmStatusOverviewPage:
    .incbin "baserom_us.gba", 0xEFFB8, 0xEFFC8 - 0xEFFB8
    .global __vt_20FarmStatusScreenCore
__vt_20FarmStatusScreenCore:
    .incbin "baserom_us.gba", 0xEFFC8, 0xEFFD8 - 0xEFFC8
    .global __vt_21FarmStatusScreenScene
__vt_21FarmStatusScreenScene:
    .incbin "baserom_us.gba", 0xEFFD8, 0xEFFE8 - 0xEFFD8
    .global __vt_27FestivalAnimalSelectionCore
__vt_27FestivalAnimalSelectionCore:
    .incbin "baserom_us.gba", 0xEFFE8, 0xEFFF4 - 0xEFFE8
    .global __vt_28FestivalAnimalSelectionScene
__vt_28FestivalAnimalSelectionScene:
    .incbin "baserom_us.gba", 0xEFFF4, 0xF0004 - 0xEFFF4
    .global __vt_24NewGameBirthdayInputCore
__vt_24NewGameBirthdayInputCore:
    .incbin "baserom_us.gba", 0xF0004, 0xF0010 - 0xF0004
    .global __vt_25NewGameBirthdayInputScene
__vt_25NewGameBirthdayInputScene:
    .incbin "baserom_us.gba", 0xF0010, 0xF0020 - 0xF0010
    .global __vt_17FarmMapScreenCore
__vt_17FarmMapScreenCore:
    .incbin "baserom_us.gba", 0xF0020, 0xF002C - 0xF0020
    .global __vt_18FarmMapScreenScene
__vt_18FarmMapScreenScene:
    .incbin "baserom_us.gba", 0xF002C, 0xF003C - 0xF002C
    .global __vt_16OtherRecordsPage
__vt_16OtherRecordsPage:
    .incbin "baserom_us.gba", 0xF003C, 0xF004C - 0xF003C
    .global __vt_18FishingRecordsPage
__vt_18FishingRecordsPage:
    .incbin "baserom_us.gba", 0xF004C, 0xF005C - 0xF004C
    .global __vt_19ShippingRecordsPage
__vt_19ShippingRecordsPage:
    .incbin "baserom_us.gba", 0xF005C, 0xF006C - 0xF005C
    .global __vt_21FarmDegreeRecordsPage
__vt_21FarmDegreeRecordsPage:
    .incbin "baserom_us.gba", 0xF006C, 0xF007C - 0xF006C
    .global __vt_17RecordsScreenPage
__vt_17RecordsScreenPage:
    .incbin "baserom_us.gba", 0xF007C, 0xF008C - 0xF007C
    .global __vt_17RecordsScreenCore
__vt_17RecordsScreenCore:
    .incbin "baserom_us.gba", 0xF008C, 0xF009C - 0xF008C
    .global __vt_18RecordsScreenScene
__vt_18RecordsScreenScene:
    .incbin "baserom_us.gba", 0xF009C, 0xF00AC - 0xF009C
    .global __vt_22ResourceSpriteRenderer
__vt_22ResourceSpriteRenderer:
    .incbin "baserom_us.gba", 0xF00AC, 0xF00B8 - 0xF00AC
.endif
