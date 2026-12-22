    .text
    .thumb
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x25B50, 0x26570 - 0x25B50
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x26574, 0x26A5C - 0x26574
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x26A60, 0x26F8C - 0x26A60
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x26F90, 0x27468 - 0x26F90
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x2746C, 0x27954 - 0x2746C
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x27958, 0x27EC8 - 0x27958
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x27ECC, 0x28390 - 0x27ECC
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x28394, 0x288C4 - 0x28394
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x288C8, 0x28DF8 - 0x288C8
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x28DFC, 0x29314 - 0x28DFC
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x29318, 0x29794 - 0x29318
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x29798, 0x29CFC - 0x29798
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x29D00, 0x2A1D4 - 0x29D00
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x2A1D8, 0x2A564 - 0x2A1D8
    .global ShowSelectedToolGraphic__11PlayerActor
    .thumb_func
ShowSelectedToolGraphic__11PlayerActor:
    .incbin "baserom_jp.gba", 0x2A564, 0x2A5DC - 0x2A564
    .global RefreshHeldItemGraphic__11PlayerActor
    .thumb_func
RefreshHeldItemGraphic__11PlayerActor:
    .incbin "baserom_jp.gba", 0x2A5DC, 0x2A82C - 0x2A5DC
    .global HideHeldGraphic__11PlayerActor
    .thumb_func
HideHeldGraphic__11PlayerActor:
    .incbin "baserom_jp.gba", 0x2A82C, 0x2ABFC - 0x2A82C
    .word gWateringCanCapacityByTier
    .incbin "baserom_jp.gba", 0x2AC00, 0x2B1B0 - 0x2AC00
    .word gSpringMineCollectionProducts
    .incbin "baserom_jp.gba", 0x2B1B4, 0x2B24C - 0x2B1B4
    .word gLakeMineCollectionProducts
    .incbin "baserom_jp.gba", 0x2B250, 0x2B2D0 - 0x2B250
    .global __22PlayerSpriteControllerP11PlayerActor
    .thumb_func
__22PlayerSpriteControllerP11PlayerActor:
    .incbin "baserom_jp.gba", 0x2B2D0, 0x2B414 - 0x2B2D0
    .word gPlayerSpritePaletteKinds
    .incbin "baserom_jp.gba", 0x2B418, 0x2B8AC - 0x2B418
    .word gPortraitArchivePaletteTrailer
    .incbin "baserom_jp.gba", 0x2B8B0, 0x2B8B8 - 0x2B8B0
    .word gPlayerOutfitPinkFatiguePalette
    .incbin "baserom_jp.gba", 0x2B8BC, 0x2B8C4 - 0x2B8BC
    .word gPlayerOutfitGreenFatiguePalette
    .incbin "baserom_jp.gba", 0x2B8C8, 0x2B8D0 - 0x2B8C8
    .word gPlayerOutfitOrangeFatiguePalette
    .incbin "baserom_jp.gba", 0x2B8D4, 0x2B8DC - 0x2B8D4
    .word gPlayerOutfitWhiteFatiguePalette
    .incbin "baserom_jp.gba", 0x2B8E0, 0x2B8F4 - 0x2B8E0
    .word gPlayerOutfitRedFatiguePalette
    .incbin "baserom_jp.gba", 0x2B8F8, 0x2B95C - 0x2B8F8
    .word gPlayerOutfitBluePalette
    .incbin "baserom_jp.gba", 0x2B960, 0x2B968 - 0x2B960
    .word gPlayerOutfitPinkPalette
    .incbin "baserom_jp.gba", 0x2B96C, 0x2B974 - 0x2B96C
    .word gPlayerOutfitGreenPalette
    .incbin "baserom_jp.gba", 0x2B978, 0x2B980 - 0x2B978
    .word gPlayerOutfitOrangePalette
    .incbin "baserom_jp.gba", 0x2B984, 0x2B998 - 0x2B984
    .word gPlayerOutfitWhitePalette
    .incbin "baserom_jp.gba", 0x2B99C, 0x2BA24 - 0x2B99C
    .word gPlayerOutfitRedPalette
    .incbin "baserom_jp.gba", 0x2BA28, 0x2BA30 - 0x2BA28
    .global CreateWorldPlayerEntity
    .thumb_func
CreateWorldPlayerEntity:
    .incbin "baserom_jp.gba", 0x2BA30, 0x2BA4C - 0x2BA30
    .global __15PlayerActorBaseP10GameObjectP18GameStateSaveImage
    .thumb_func
__15PlayerActorBaseP10GameObjectP18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x2BA4C, 0x2C0DC - 0x2BA4C
    .word gFarmingTutorialPlayerSpritePaletteKinds
    .incbin "baserom_jp.gba", 0x2C0E0, 0x2C424 - 0x2C0E0
    .global PlayerActorConstructionHook
    .thumb_func
PlayerActorConstructionHook:
    .incbin "baserom_jp.gba", 0x2C424, 0x2C580 - 0x2C424
    .word gPlayerToolActionParameters
    .incbin "baserom_jp.gba", 0x2C584, 0x2C610 - 0x2C584
    .word gPlayerToolActionParameters
    .incbin "baserom_jp.gba", 0x2C614, 0x2C694 - 0x2C614
    .word gCowMiraclePotionPredicate
    .incbin "baserom_jp.gba", 0x2C698, 0x2C6E4 - 0x2C698
    .word gSheepMiraclePotionPredicate
    .incbin "baserom_jp.gba", 0x2C6E8, 0x2C7AC - 0x2C6E8
    .word gAnimalBrushPredicate
    .incbin "baserom_jp.gba", 0x2C7B0, 0x2C814 - 0x2C7B0
    .word gAnimalMilkPredicate
    .incbin "baserom_jp.gba", 0x2C818, 0x2C890 - 0x2C818
    .word gAnimalShearPredicate
    .incbin "baserom_jp.gba", 0x2C894, 0x2C96C - 0x2C894
    .word gAnimalMedicinePredicate
    .incbin "baserom_jp.gba", 0x2C970, 0x2CF14 - 0x2C970
    .global UpdatePlayerMovementAndCollision
    .thumb_func
UpdatePlayerMovementAndCollision:
    .incbin "baserom_jp.gba", 0x2CF14, 0x2D02C - 0x2CF14
    .word gPlayerCollisionEntitySlots
    .incbin "baserom_jp.gba", 0x2D030, 0x2D158 - 0x2D030
    .word gRunningPlayerCollisionEntitySlots
    .incbin "baserom_jp.gba", 0x2D15C, 0x2D2A0 - 0x2D15C
    .global SelectActionAnimation__11PlayerActor
    .thumb_func
SelectActionAnimation__11PlayerActor:
    .incbin "baserom_jp.gba", 0x2D2A0, 0x2D474 - 0x2D2A0
    .word gPlayerToolChargeAnimations
    .incbin "baserom_jp.gba", 0x2D478, 0x2F18C - 0x2D478
    .word gPlayerFootstepIntervalsByMovementMode
    .incbin "baserom_jp.gba", 0x2F190, 0x2F240 - 0x2F190
    .global UpdateAction__11PlayerActorP18HardwareInputStateb
    .thumb_func
UpdateAction__11PlayerActorP18HardwareInputStateb:
    .incbin "baserom_jp.gba", 0x2F240, 0x2FEC8 - 0x2F240
    .word gAnimalToolHitPredicate
    .incbin "baserom_jp.gba", 0x2FECC, 0x30048 - 0x2FECC
    .word gPlayerToolSpiralRanks
    .incbin "baserom_jp.gba", 0x3004C, 0x30444 - 0x3004C
    .word gPlayerToolEffectReachByChargeLevel
    .incbin "baserom_jp.gba", 0x30448, 0x3230C - 0x30448
    .global __12AActorEntityP14GameObjectBaseRC13ActorLocationUiUi
    .thumb_func
__12AActorEntityP14GameObjectBaseRC13ActorLocationUiUi:
    .incbin "baserom_jp.gba", 0x3230C, 0x3234C - 0x3230C
    .global SetLocation__12AActorEntityRC13ActorLocation
    .thumb_func
SetLocation__12AActorEntityRC13ActorLocation:
    .incbin "baserom_jp.gba", 0x3234C, 0x323A0 - 0x3234C
    .global GetLocation__C12AActorEntity
    .thumb_func
GetLocation__C12AActorEntity:
    .incbin "baserom_jp.gba", 0x323A0, 0x323C8 - 0x323A0
    .global SetAnimFacing__12AActorEntityUi
    .thumb_func
SetAnimFacing__12AActorEntityUi:
    .incbin "baserom_jp.gba", 0x323C8, 0x323E0 - 0x323C8
    .global SetAnim__12AActorEntityUi
    .thumb_func
SetAnim__12AActorEntityUi:
    .incbin "baserom_jp.gba", 0x323E0, 0x32538 - 0x323E0
    .global StartActorXMotion
    .thumb_func
StartActorXMotion:
    .incbin "baserom_jp.gba", 0x32538, 0x3256C - 0x32538
    .global StartActorYMotion
    .thumb_func
StartActorYMotion:
    .incbin "baserom_jp.gba", 0x3256C, 0x325A0 - 0x3256C
    .global IsActorAxisMotionComplete
    .thumb_func
IsActorAxisMotionComplete:
    .incbin "baserom_jp.gba", 0x325A0, 0x325B4 - 0x325A0
    .global StartActorSpriteEffect
    .thumb_func
StartActorSpriteEffect:
    .incbin "baserom_jp.gba", 0x325B4, 0x325F8 - 0x325B4
    .global StopActorSpriteEffect
    .thumb_func
StopActorSpriteEffect:
    .incbin "baserom_jp.gba", 0x325F8, 0x32610 - 0x325F8
    .global SetActorAuxRenderProfile
    .thumb_func
SetActorAuxRenderProfile:
    .incbin "baserom_jp.gba", 0x32610, 0x3263C - 0x32610
    .global GetBox__C12AActorEntity
    .thumb_func
GetBox__C12AActorEntity:
    .incbin "baserom_jp.gba", 0x3263C, 0x3265C - 0x3263C
    .global UpdateWhileSuspended__12AActorEntityRC19EntityUpdateContext
    .thumb_func
UpdateWhileSuspended__12AActorEntityRC19EntityUpdateContext:
    .incbin "baserom_jp.gba", 0x3265C, 0x326E8 - 0x3265C
    .global vfunc_34__12AActorEntity
    .thumb_func
vfunc_34__12AActorEntity:
    .incbin "baserom_jp.gba", 0x326E8, 0x326EC - 0x326E8
    .global __22EntitySpriteControllerP12AActorEntityUiUiUiUiUib
    .thumb_func
__22EntitySpriteControllerP12AActorEntityUiUiUiUiUib:
    .incbin "baserom_jp.gba", 0x326EC, 0x3283C - 0x326EC
    .global Update__22EntitySpriteController
    .thumb_func
Update__22EntitySpriteController:
    .incbin "baserom_jp.gba", 0x3283C, 0x328C0 - 0x3283C
    .global Draw__22EntitySpriteControllerRC17EntityDrawContext
    .thumb_func
Draw__22EntitySpriteControllerRC17EntityDrawContext:
    .incbin "baserom_jp.gba", 0x328C0, 0x32994 - 0x328C0
    .word gEntitySpriteEffectOffsets
    .incbin "baserom_jp.gba", 0x32998, 0x32B30 - 0x32998
    .global GetActorSpritePriorityMode
    .thumb_func
GetActorSpritePriorityMode:
    .incbin "baserom_jp.gba", 0x32B30, 0x32B64 - 0x32B30
    .global __23ScriptVisualEffectActorP10GameObjectP30GameSceneControllerActorRecord
    .thumb_func
__23ScriptVisualEffectActorP10GameObjectP30GameSceneControllerActorRecord:
    .incbin "baserom_jp.gba", 0x32B64, 0x32D70 - 0x32B64
    .global SetEventScript__12AActorEntityi
    .thumb_func
SetEventScript__12AActorEntityi:
    .incbin "baserom_jp.gba", 0x32D70, 0x33B68 - 0x32D70
    .global __18HarvestSpriteActorP10GameObjectUiP13NpcCollectionP4Farm
    .thumb_func
__18HarvestSpriteActorP10GameObjectUiP13NpcCollectionP4Farm:
    .incbin "baserom_jp.gba", 0x33B68, 0x33BE4 - 0x33B68
    .word gHarvestSpriteCharacterIds
    .word gHarvestSpriteInitialAnimations
    .incbin "baserom_jp.gba", 0x33BEC, 0x33D4C - 0x33BEC
    .word gHarvestSpriteDialogueScripts
    .incbin "baserom_jp.gba", 0x33D50, 0x33D64 - 0x33D50
    .global HasNoAvailableHarvestSpriteWorkTarget
    .thumb_func
HasNoAvailableHarvestSpriteWorkTarget:
    .incbin "baserom_jp.gba", 0x33D64, 0x33DC4 - 0x33D64
    .global SetEntityUiResource
    .thumb_func
SetEntityUiResource:
    .incbin "baserom_jp.gba", 0x33DC4, 0x33F50 - 0x33DC4
    .word gHarvestSpriteWanderTimings
    .incbin "baserom_jp.gba", 0x33F54, 0x3449C - 0x33F54
    .word gEntityUiAnimationLookupTable
    .incbin "baserom_jp.gba", 0x344A0, 0x34B84 - 0x344A0
    .word gHarvestSpriteWorkExperienceChances
    .incbin "baserom_jp.gba", 0x34B88, 0x34CDC - 0x34B88
    .word gHarvestSpritePaletteKinds
    .incbin "baserom_jp.gba", 0x34CE0, 0x34CE4 - 0x34CE0
    .word gHarvestSpriteEffectAnimations
    .incbin "baserom_jp.gba", 0x34CE8, 0x34E84 - 0x34CE8
    .word gHarvestSpriteEffectAnimations
    .incbin "baserom_jp.gba", 0x34E88, 0x34F24 - 0x34E88
    .word gChildScheduleData
    .incbin "baserom_jp.gba", 0x34F28, 0x35D48 - 0x34F28
    .global __14LilliaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14LilliaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x35D48, 0x35D74 - 0x35D48
    .word gLilliaScheduleData
    .incbin "baserom_jp.gba", 0x35D78, 0x35DB0 - 0x35D78
    .global __12RickNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12RickNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x35DB0, 0x35DDC - 0x35DB0
    .word gRickScheduleData
    .incbin "baserom_jp.gba", 0x35DE0, 0x35E98 - 0x35DE0
    .global __14PopuriNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14PopuriNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x35E98, 0x35EC4 - 0x35E98
    .word gPopuriScheduleData
    .incbin "baserom_jp.gba", 0x35EC8, 0x35F00 - 0x35EC8
    .global __14BarleyNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14BarleyNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x35F00, 0x35F2C - 0x35F00
    .word gBarleyScheduleData
    .incbin "baserom_jp.gba", 0x35F30, 0x35F6C - 0x35F30
    .global __11MayNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11MayNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x35F6C, 0x35F98 - 0x35F6C
    .word gMayScheduleData
    .incbin "baserom_jp.gba", 0x35F9C, 0x35FD4 - 0x35F9C
    .global __15SaibaraNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__15SaibaraNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x35FD4, 0x36000 - 0x35FD4
    .word gSaibaraScheduleData
    .incbin "baserom_jp.gba", 0x36004, 0x3603C - 0x36004
    .global __12GrayNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12GrayNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x3603C, 0x36068 - 0x3603C
    .word gGrayScheduleData
    .incbin "baserom_jp.gba", 0x3606C, 0x36124 - 0x3606C
    .global __12DukeNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12DukeNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36124, 0x36150 - 0x36124
    .word gDukeScheduleData
    .incbin "baserom_jp.gba", 0x36154, 0x3618C - 0x36154
    .global __13MannaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13MannaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x3618C, 0x361B8 - 0x3618C
    .word gMannaScheduleData
    .incbin "baserom_jp.gba", 0x361BC, 0x361F4 - 0x361BC
    .global __13BasilNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13BasilNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x361F4, 0x36220 - 0x361F4
    .word gBasilScheduleData
    .incbin "baserom_jp.gba", 0x36224, 0x36260 - 0x36224
    .global __12AnnaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12AnnaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36260, 0x3628C - 0x36260
    .word gAnnaScheduleData
    .incbin "baserom_jp.gba", 0x36290, 0x362C8 - 0x36290
    .global __12MaryNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12MaryNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x362C8, 0x362F4 - 0x362C8
    .word gMaryScheduleData
    .incbin "baserom_jp.gba", 0x362F8, 0x36330 - 0x362F8
    .global __14ThomasNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14ThomasNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36330, 0x3635C - 0x36330
    .word gThomasScheduleData
    .incbin "baserom_jp.gba", 0x36360, 0x36398 - 0x36360
    .global __14HarrisNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14HarrisNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36398, 0x363C4 - 0x36398
    .word gHarrisScheduleData
    .incbin "baserom_jp.gba", 0x363C8, 0x36400 - 0x363C8
    .global __13EllenNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13EllenNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36400, 0x36428 - 0x36400
    .word gEllenScheduleData
    .incbin "baserom_jp.gba", 0x3642C, 0x36468 - 0x3642C
    .global __11StuNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11StuNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36468, 0x36494 - 0x36468
    .word gStuScheduleData
    .incbin "baserom_jp.gba", 0x36498, 0x364D0 - 0x36498
    .global __12JeffNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12JeffNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x364D0, 0x364FC - 0x364D0
    .word gJeffScheduleData
    .incbin "baserom_jp.gba", 0x36500, 0x36538 - 0x36500
    .global __13SashaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13SashaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36538, 0x36564 - 0x36538
    .word gSashaScheduleData
    .incbin "baserom_jp.gba", 0x36568, 0x365A0 - 0x36568
    .global __13KarenNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13KarenNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x365A0, 0x365CC - 0x365A0
    .word gKarenScheduleData
    .incbin "baserom_jp.gba", 0x365D0, 0x36608 - 0x365D0
    .global __14DoctorNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14DoctorNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36608, 0x36634 - 0x36608
    .word gDoctorScheduleData
    .incbin "baserom_jp.gba", 0x36638, 0x366E4 - 0x36638
    .global __12ElliNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12ElliNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x366E4, 0x36714 - 0x366E4
    .word gElliScheduleData
    .incbin "baserom_jp.gba", 0x36718, 0x36748 - 0x36718
    .global __14CarterNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14CarterNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36748, 0x36774 - 0x36748
    .word gCarterScheduleData
    .incbin "baserom_jp.gba", 0x36778, 0x367B0 - 0x36778
    .global __13CliffNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13CliffNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x367B0, 0x367DC - 0x367B0
    .word gCliffScheduleData
    .incbin "baserom_jp.gba", 0x367E0, 0x368B4 - 0x367E0
    .global __12DougNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12DougNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x368B4, 0x368E0 - 0x368B4
    .word gDougScheduleData
    .incbin "baserom_jp.gba", 0x368E4, 0x36918 - 0x368E4
    .global __17LouOrRubyNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__17LouOrRubyNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36918, 0x36944 - 0x36918
    .word gLouScheduleData
    .incbin "baserom_jp.gba", 0x36948, 0x36980 - 0x36948
    .global __11AnnNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11AnnNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36980, 0x369AC - 0x36980
    .word gAnnScheduleData
    .incbin "baserom_jp.gba", 0x369B0, 0x369E8 - 0x369B0
    .global __11KaiNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11KaiNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x369E8, 0x36A14 - 0x369E8
    .word gKaiScheduleData
    .incbin "baserom_jp.gba", 0x36A18, 0x36AD0 - 0x36A18
    .global __12GotzNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12GotzNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36AD0, 0x36AFC - 0x36AD0
    .word gGotzScheduleData
    .incbin "baserom_jp.gba", 0x36B00, 0x36BA4 - 0x36B00
    .global __12ZackNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12ZackNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36BA4, 0x36BD0 - 0x36BA4
    .word gZackScheduleData
    .incbin "baserom_jp.gba", 0x36BD4, 0x36CA0 - 0x36BD4
    .global __11WonNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11WonNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36CA0, 0x36CCC - 0x36CA0
    .word gWonScheduleData
    .incbin "baserom_jp.gba", 0x36CD0, 0x36D74 - 0x36CD0
    .global __15GourmetNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__15GourmetNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36D74, 0x36DA0 - 0x36D74
    .word gGourmetScheduleData
    .incbin "baserom_jp.gba", 0x36DA4, 0x36E4C - 0x36DA4
    .global __22HarvestGoddessNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__22HarvestGoddessNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36E4C, 0x36EA8 - 0x36E4C
    .global __13KappaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13KappaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36EA8, 0x36F04 - 0x36EA8
    .global __11VanNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11VanNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36F04, 0x36F30 - 0x36F04
    .word gVanScheduleData
    .incbin "baserom_jp.gba", 0x36F34, 0x36F6C - 0x36F34
    .global __13ChildNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13ChildNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x36F6C, 0x36FA0 - 0x36F6C
    .word gChildScheduleData
    .incbin "baserom_jp.gba", 0x36FA4, 0x37104 - 0x36FA4
    .word gChildIdleAnimationChoices
    .incbin "baserom_jp.gba", 0x37108, 0x37674 - 0x37108
    .word gSouthTownRoamingNpc1BehaviorTimings
    .incbin "baserom_jp.gba", 0x37678, 0x37760 - 0x37678
    .word gSouthTownRoamingNpc1BehaviorAnimations
    .incbin "baserom_jp.gba", 0x37764, 0x3781C - 0x37764
    .word gSouthTownRoamingNpc2BehaviorTimings
    .incbin "baserom_jp.gba", 0x37820, 0x3790C - 0x37820
    .word gSouthTownRoamingNpc2BehaviorAnimations
    .incbin "baserom_jp.gba", 0x37910, 0x379C4 - 0x37910
    .word gYodelRanchHouseRoamingNpcBehaviorTimings
    .incbin "baserom_jp.gba", 0x379C8, 0x37A34 - 0x379C8
    .word gYodelRanchHouseRoamingNpcBehaviorAnimations
    .incbin "baserom_jp.gba", 0x37A38, 0x37B10 - 0x37A38
    .word gInnSecondFloorRoamingNpcBehaviorTimings
    .incbin "baserom_jp.gba", 0x37B14, 0x37B80 - 0x37B14
    .word gInnSecondFloorRoamingNpcBehaviorAnimations
    .incbin "baserom_jp.gba", 0x37B84, 0x37B98 - 0x37B84
    .global CreateSouthTownRoamingNpc1
    .thumb_func
CreateSouthTownRoamingNpc1:
    .incbin "baserom_jp.gba", 0x37B98, 0x37C0C - 0x37B98
    .global CreateSouthTownRoamingNpc2
    .thumb_func
CreateSouthTownRoamingNpc2:
    .incbin "baserom_jp.gba", 0x37C0C, 0x37C84 - 0x37C0C
    .global CreateYodelRanchHouseRoamingNpc
    .thumb_func
CreateYodelRanchHouseRoamingNpc:
    .incbin "baserom_jp.gba", 0x37C84, 0x37CBC - 0x37C84
    .global CreateInnSecondFloorRoamingNpc
    .thumb_func
CreateInnSecondFloorRoamingNpc:
    .incbin "baserom_jp.gba", 0x37CBC, 0x37E00 - 0x37CBC
    .global __13CoopEggEntityP14GameObjectBaseRC8Location
    .thumb_func
__13CoopEggEntityP14GameObjectBaseRC8Location:
    .incbin "baserom_jp.gba", 0x37E00, 0x37F54 - 0x37E00
    .global __20ShippingBasketEntityP10GameObjectP22ShippingBasketContents
    .thumb_func
__20ShippingBasketEntityP10GameObjectP22ShippingBasketContents:
    .incbin "baserom_jp.gba", 0x37F54, 0x38164 - 0x37F54
    .global __13DogBallEntityP10GameObjectP8Location
    .thumb_func
__13DogBallEntityP10GameObjectP8Location:
    .incbin "baserom_jp.gba", 0x38164, 0x384B0 - 0x38164
    .global SetCarriedPosition__13DogBallEntityiiUiUi
    .thumb_func
SetCarriedPosition__13DogBallEntityiiUiUi:
    .incbin "baserom_jp.gba", 0x384B0, 0x384D4 - 0x384B0
    .global UpdateCarriedAnimation__13DogBallEntityUiUi
    .thumb_func
UpdateCarriedAnimation__13DogBallEntityUiUi:
    .incbin "baserom_jp.gba", 0x384D4, 0x38638 - 0x384D4
    .global StopBeingCarried__13DogBallEntity
    .thumb_func
StopBeingCarried__13DogBallEntity:
    .incbin "baserom_jp.gba", 0x38638, 0x3887C - 0x38638
    .global __21EntityEventEffectHostP10GameObjectP14GameEventState
    .thumb_func
__21EntityEventEffectHostP10GameObjectP14GameEventState:
    .incbin "baserom_jp.gba", 0x3887C, 0x388F4 - 0x3887C
    .global CreateEntityNewYearSunriseEffect
    .thumb_func
CreateEntityNewYearSunriseEffect:
    .incbin "baserom_jp.gba", 0x388F4, 0x38904 - 0x388F4
    .global PlayEntityNewYearSunriseEffect
    .thumb_func
PlayEntityNewYearSunriseEffect:
    .incbin "baserom_jp.gba", 0x38904, 0x38928 - 0x38904
    .global DestroyEntityNewYearSunriseEffect
    .thumb_func
DestroyEntityNewYearSunriseEffect:
    .incbin "baserom_jp.gba", 0x38928, 0x38938 - 0x38928
    .global PlayEntityStarSparkleEffect
    .thumb_func
PlayEntityStarSparkleEffect:
    .incbin "baserom_jp.gba", 0x38938, 0x38EA4 - 0x38938
    .word gEntityEventSparklePositions
    .incbin "baserom_jp.gba", 0x38EA8, 0x399E4 - 0x38EA8
    .global __12WildDogActorP10GameObjectP18WildDogRuntimeData
    .thumb_func
__12WildDogActorP10GameObjectP18WildDogRuntimeData:
    .incbin "baserom_jp.gba", 0x399E4, 0x39E9C - 0x399E4
    .word gWildDogMotionAnimations
    .incbin "baserom_jp.gba", 0x39EA0, 0x3A2C0 - 0x39EA0
    .word gWorldAmbientSpawnPositions
    .incbin "baserom_jp.gba", 0x3A2C4, 0x3A474 - 0x3A2C4
    .word gWorldAmbientSineTable
    .incbin "baserom_jp.gba", 0x3A478, 0x3A490 - 0x3A478
    .word gWorldAmbientSineTable
    .incbin "baserom_jp.gba", 0x3A494, 0x3A528 - 0x3A494
    .word gWorldAmbientNightSpawnWeights
    .word gWorldAmbientDaySpawnWeights
    .incbin "baserom_jp.gba", 0x3A530, 0x3A8D8 - 0x3A530
    .global CreateWorldAmbientEntity
    .thumb_func
CreateWorldAmbientEntity:
    .incbin "baserom_jp.gba", 0x3A8D8, 0x3A9E4 - 0x3A8D8
    .global SelectMapDataId
    .thumb_func
SelectMapDataId:
    .incbin "baserom_jp.gba", 0x3A9E4, 0x3ACA4 - 0x3A9E4
    .global __22EntityAuxiliarySpritesP14GameObjectBase
    .thumb_func
__22EntityAuxiliarySpritesP14GameObjectBase:
    .incbin "baserom_jp.gba", 0x3ACA4, 0x3ADEC - 0x3ACA4
    .global _._22EntityAuxiliarySprites
    .thumb_func
_._22EntityAuxiliarySprites:
    .incbin "baserom_jp.gba", 0x3ADEC, 0x3AE4C - 0x3ADEC
    .global PrepareResources__22EntityAuxiliarySpritesR16HardwareDmaQueue
    .thumb_func
PrepareResources__22EntityAuxiliarySpritesR16HardwareDmaQueue:
    .incbin "baserom_jp.gba", 0x3AE4C, 0x3B014 - 0x3AE4C
    .global __22GameSceneWeatherEffectP10GameObjectP23IndexedResourceProviderQ222GameSceneWeatherEffect4KindUi
    .thumb_func
__22GameSceneWeatherEffectP10GameObjectP23IndexedResourceProviderQ222GameSceneWeatherEffect4KindUi:
    .incbin "baserom_jp.gba", 0x3B014, 0x3B21C - 0x3B014
    .global _._22GameSceneWeatherEffect
    .thumb_func
_._22GameSceneWeatherEffect:
    .incbin "baserom_jp.gba", 0x3B21C, 0x3B29C - 0x3B21C
    .global PrepareResources__22GameSceneWeatherEffectR16HardwareDmaQueue
    .thumb_func
PrepareResources__22GameSceneWeatherEffectR16HardwareDmaQueue:
    .incbin "baserom_jp.gba", 0x3B29C, 0x3B41C - 0x3B29C
    .global UpdateParticles__22GameSceneWeatherEffect
    .thumb_func
UpdateParticles__22GameSceneWeatherEffect:
    .incbin "baserom_jp.gba", 0x3B41C, 0x3B44C - 0x3B41C
    .word gWorldWeatherParticleMotion
    .incbin "baserom_jp.gba", 0x3B450, 0x3B4DC - 0x3B450
    .global Draw__22GameSceneWeatherEffectP21WorldSpriteDrawBuffer
    .thumb_func
Draw__22GameSceneWeatherEffectP21WorldSpriteDrawBuffer:
    .incbin "baserom_jp.gba", 0x3B4DC, 0x3B6CC - 0x3B4DC
    .word gText_SceneTextVariables_GreedyWitch
    .incbin "baserom_jp.gba", 0x3B6D0, 0x3B718 - 0x3B6D0
    .word gText_EmptyUiLabel
    .incbin "baserom_jp.gba", 0x3B71C, 0x3B794 - 0x3B71C
    .word gText_UnnamedSetting
    .incbin "baserom_jp.gba", 0x3B798, 0x3B828 - 0x3B798
    .global Set__22GameSceneTextVariablesUiPCc
    .thumb_func
Set__22GameSceneTextVariablesUiPCc:
    .incbin "baserom_jp.gba", 0x3B828, 0x3B86C - 0x3B828
    .global __25FarmingTutorialTransitionG20SceneTransitionOwneri
    .thumb_func
__25FarmingTutorialTransitionG20SceneTransitionOwneri:
    .incbin "baserom_jp.gba", 0x3B86C, 0x3B998 - 0x3B86C
    .word __vt_6AScene
    .incbin "baserom_jp.gba", 0x3B99C, 0x3BA38 - 0x3B99C
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0x3BA3C, 0x3BC04 - 0x3BA3C
    .word gUiSharedTileByteCount
    .word gUiSharedTiles
    .incbin "baserom_jp.gba", 0x3BC0C, 0x3C234 - 0x3BC0C
    .word gMenuEntryLabels
    .incbin "baserom_jp.gba", 0x3C238, 0x3C644 - 0x3C238
    .word gMenuEntryLabels
    .incbin "baserom_jp.gba", 0x3C648, 0x3C92C - 0x3C648
    .word gMapClockStatusHudSpriteArchive
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x3C934, 0x3C93C - 0x3C934
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_jp.gba", 0x3C940, 0x3CEEC - 0x3C940
    .global UpdateMapClockStatusHudCalendar
    .thumb_func
UpdateMapClockStatusHudCalendar:
    .incbin "baserom_jp.gba", 0x3CEEC, 0x3CFCC - 0x3CEEC
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_jp.gba", 0x3CFD0, 0x3D080 - 0x3CFD0
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_jp.gba", 0x3D084, 0x3D13C - 0x3D084
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_jp.gba", 0x3D140, 0x3D1D8 - 0x3D140
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_jp.gba", 0x3D1DC, 0x3D218 - 0x3D1DC
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_jp.gba", 0x3D21C, 0x3D27C - 0x3D21C
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_jp.gba", 0x3D280, 0x3D2F0 - 0x3D280
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_jp.gba", 0x3D2F4, 0x3D334 - 0x3D2F4
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_jp.gba", 0x3D338, 0x3D360 - 0x3D338
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_jp.gba", 0x3D364, 0x3D3EC - 0x3D364
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_jp.gba", 0x3D3F0, 0x3D6D4 - 0x3D3F0
    .word gNpcFestivalScheduleDates
    .incbin "baserom_jp.gba", 0x3D6D8, 0x3D834 - 0x3D6D8
    .global InitializeSchedules__13NpcCollectionRC18GameStateSaveImage
    .thumb_func
InitializeSchedules__13NpcCollectionRC18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x3D834, 0x3DA04 - 0x3D834
    .word gLilliaScheduleData
    .word gRickScheduleData
    .word gPopuriScheduleData
    .word gBarleyScheduleData
    .word gMayScheduleData
    .word gSaibaraScheduleData
    .word gGrayScheduleData
    .word gDukeScheduleData
    .word gMannaScheduleData
    .word gBasilScheduleData
    .word gAnnaScheduleData
    .word gMaryScheduleData
    .word gThomasScheduleData
    .word gHarrisScheduleData
    .word gEllenScheduleData
    .word gStuScheduleData
    .word gJeffScheduleData
    .word gSashaScheduleData
    .word gKarenScheduleData
    .word gDoctorScheduleData
    .word gElliScheduleData
    .word gCarterScheduleData
    .word gCliffScheduleData
    .word gDougScheduleData
    .word gAnnScheduleData
    .word gKaiScheduleData
    .word gGotzScheduleData
    .word gZackScheduleData
    .word gWonScheduleData
    .word gGourmetScheduleData
    .word gVanScheduleData
    .word gLouScheduleData
    .word gChildScheduleData
    .global SelectRickSchedule
    .thumb_func
SelectRickSchedule:
    .incbin "baserom_jp.gba", 0x3DA88, 0x3DBEC - 0x3DA88
    .global SelectPopuriSchedule
    .thumb_func
SelectPopuriSchedule:
    .incbin "baserom_jp.gba", 0x3DBEC, 0x3DCB8 - 0x3DBEC
    .global SelectLilliaSchedule
    .thumb_func
SelectLilliaSchedule:
    .incbin "baserom_jp.gba", 0x3DCB8, 0x3DD08 - 0x3DCB8
    .global SelectChildSchedule
    .thumb_func
SelectChildSchedule:
    .incbin "baserom_jp.gba", 0x3DD08, 0x3DD60 - 0x3DD08
    .global SelectCliffSchedule
    .thumb_func
SelectCliffSchedule:
    .incbin "baserom_jp.gba", 0x3DD60, 0x3DF94 - 0x3DD60
    .global SelectZackSchedule
    .thumb_func
SelectZackSchedule:
    .incbin "baserom_jp.gba", 0x3DF94, 0x3DFC0 - 0x3DF94
    .global SelectDoctorSchedule
    .thumb_func
SelectDoctorSchedule:
    .incbin "baserom_jp.gba", 0x3DFC0, 0x3E13C - 0x3DFC0
    .global SelectGourmetSchedule
    .thumb_func
SelectGourmetSchedule:
    .incbin "baserom_jp.gba", 0x3E13C, 0x3E18C - 0x3E13C
    .global SelectEllenSchedule
    .thumb_func
SelectEllenSchedule:
    .incbin "baserom_jp.gba", 0x3E18C, 0x3E1D0 - 0x3E18C
    .global SelectJeffSchedule
    .thumb_func
SelectJeffSchedule:
    .incbin "baserom_jp.gba", 0x3E1D0, 0x3E224 - 0x3E1D0
    .global SelectKarenSchedule
    .thumb_func
SelectKarenSchedule:
    .incbin "baserom_jp.gba", 0x3E224, 0x3E2D0 - 0x3E224
    .global SelectSashaSchedule
    .thumb_func
SelectSashaSchedule:
    .incbin "baserom_jp.gba", 0x3E2D0, 0x3E328 - 0x3E2D0
    .global SelectDougSchedule
    .thumb_func
SelectDougSchedule:
    .incbin "baserom_jp.gba", 0x3E328, 0x3E390 - 0x3E328
    .global SelectAnnSchedule
    .thumb_func
SelectAnnSchedule:
    .incbin "baserom_jp.gba", 0x3E390, 0x3E3F4 - 0x3E390
    .global IsLouSundayScheduleActive
    .thumb_func
IsLouSundayScheduleActive:
    .incbin "baserom_jp.gba", 0x3E3F4, 0x3E430 - 0x3E3F4
    .global SelectBasilSchedule
    .thumb_func
SelectBasilSchedule:
    .incbin "baserom_jp.gba", 0x3E430, 0x3E488 - 0x3E430
    .global SelectMarySchedule
    .thumb_func
SelectMarySchedule:
    .incbin "baserom_jp.gba", 0x3E488, 0x3E52C - 0x3E488
    .global SelectAnnaSchedule
    .thumb_func
SelectAnnaSchedule:
    .incbin "baserom_jp.gba", 0x3E52C, 0x3E590 - 0x3E52C
    .global SelectWonSchedule
    .thumb_func
SelectWonSchedule:
    .incbin "baserom_jp.gba", 0x3E590, 0x3E5F4 - 0x3E590
    .global SelectThomasSchedule
    .thumb_func
SelectThomasSchedule:
    .incbin "baserom_jp.gba", 0x3E5F4, 0x3E684 - 0x3E5F4
    .global SelectElliSchedule
    .thumb_func
SelectElliSchedule:
    .incbin "baserom_jp.gba", 0x3E684, 0x3E6D4 - 0x3E684
    .global SelectStuSchedule
    .thumb_func
SelectStuSchedule:
    .incbin "baserom_jp.gba", 0x3E6D4, 0x3E760 - 0x3E6D4
    .global SelectDukeSchedule
    .thumb_func
SelectDukeSchedule:
    .incbin "baserom_jp.gba", 0x3E760, 0x3E7D4 - 0x3E760
    .global SelectMannaSchedule
    .thumb_func
SelectMannaSchedule:
    .incbin "baserom_jp.gba", 0x3E7D4, 0x3E84C - 0x3E7D4
    .global IsVanWednesdayScheduleActive
    .thumb_func
IsVanWednesdayScheduleActive:
    .incbin "baserom_jp.gba", 0x3E84C, 0x3E888 - 0x3E84C
    .global SelectHarrisSchedule
    .thumb_func
SelectHarrisSchedule:
    .incbin "baserom_jp.gba", 0x3E888, 0x3E8CC - 0x3E888
    .global SelectCarterSchedule
    .thumb_func
SelectCarterSchedule:
    .incbin "baserom_jp.gba", 0x3E8CC, 0x3E940 - 0x3E8CC
    .global SelectKaiSchedule
    .thumb_func
SelectKaiSchedule:
    .incbin "baserom_jp.gba", 0x3E940, 0x3EA18 - 0x3E940
    .global SelectGraySchedule
    .thumb_func
SelectGraySchedule:
    .incbin "baserom_jp.gba", 0x3EA18, 0x3EB8C - 0x3EA18
    .global SelectSaibaraSchedule
    .thumb_func
SelectSaibaraSchedule:
    .incbin "baserom_jp.gba", 0x3EB8C, 0x3EC08 - 0x3EB8C
    .global SelectGotzSchedule
    .thumb_func
SelectGotzSchedule:
    .incbin "baserom_jp.gba", 0x3EC08, 0x3ED14 - 0x3EC08
    .global SelectMaySchedule
    .thumb_func
SelectMaySchedule:
    .incbin "baserom_jp.gba", 0x3ED14, 0x3ED98 - 0x3ED14
    .global SelectBarleySchedule
    .thumb_func
SelectBarleySchedule:
    .incbin "baserom_jp.gba", 0x3ED98, 0x3EE10 - 0x3ED98
    .global _._13AScriptEngine
    .thumb_func
_._13AScriptEngine:
    .incbin "baserom_jp.gba", 0x3EE10, 0x3F738 - 0x3EE10
    .word gScriptVmError
    .incbin "baserom_jp.gba", 0x3F73C, 0x3F74C - 0x3F73C
    .global __12ScriptEngineP18GameStateSaveImage
    .thumb_func
__12ScriptEngineP18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0x3F74C, 0x3F7C0 - 0x3F74C
    .global LoadById__12ScriptEngineii
    .thumb_func
LoadById__12ScriptEngineii:
    .incbin "baserom_jp.gba", 0x3F7C0, 0x3F7E8 - 0x3F7C0
    .global SetScene__12ScriptEngineP9GameScene
    .thumb_func
SetScene__12ScriptEngineP9GameScene:
    .incbin "baserom_jp.gba", 0x3F7E8, 0x3F7F4 - 0x3F7E8
    .global ClearScene__12ScriptEngine
    .thumb_func
ClearScene__12ScriptEngine:
    .incbin "baserom_jp.gba", 0x3F7F4, 0x40510 - 0x3F7F4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40514, 0x40560 - 0x40514
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40564, 0x405B0 - 0x40564
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x405B4, 0x4062C - 0x405B4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40630, 0x406C4 - 0x40630
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x406C8, 0x406E0 - 0x406C8
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x406E4, 0x40700 - 0x406E4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40704, 0x40794 - 0x40704
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40798, 0x407B0 - 0x40798
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x407B4, 0x407CC - 0x407B4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x407D0, 0x407EC - 0x407D0
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x407F0, 0x40894 - 0x407F0
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40898, 0x408B0 - 0x40898
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x408B4, 0x408CC - 0x408B4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x408D0, 0x408E8 - 0x408D0
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x408EC, 0x40904 - 0x408EC
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40908, 0x40970 - 0x40908
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40974, 0x40994 - 0x40974
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40998, 0x40A14 - 0x40998
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40A18, 0x40A30 - 0x40A18
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40A34, 0x40A50 - 0x40A34
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40A54, 0x40AE4 - 0x40A54
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40AE8, 0x40B00 - 0x40AE8
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40B04, 0x40B1C - 0x40B04
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40B20, 0x40B3C - 0x40B20
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40B40, 0x40BE4 - 0x40B40
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40BE8, 0x40C00 - 0x40BE8
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40C04, 0x40C1C - 0x40C04
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40C20, 0x40C38 - 0x40C20
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40C3C, 0x40C58 - 0x40C3C
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40C5C, 0x40D14 - 0x40C5C
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40D18, 0x40D2C - 0x40D18
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40D30, 0x40D48 - 0x40D30
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40D4C, 0x40D64 - 0x40D4C
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40D68, 0x40D80 - 0x40D68
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40D84, 0x40DA0 - 0x40D84
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x40DA4, 0x41074 - 0x40DA4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x41078, 0x433B0 - 0x41078
    .word gCookingFestivalDishCategoryRatingThresholds
    .incbin "baserom_jp.gba", 0x433B4, 0x43428 - 0x433B4
    .word gThomasStockingGiftSelectionWeights
    .incbin "baserom_jp.gba", 0x4342C, 0x43454 - 0x4342C
    .word gSpouseGiftArticleSelectionEntries
    .incbin "baserom_jp.gba", 0x43458, 0x435A8 - 0x43458
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x435AC, 0x43F3C - 0x435AC
    .word gFarmHouseBedXPositions
    .incbin "baserom_jp.gba", 0x43F40, 0x44DF0 - 0x43F40
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_jp.gba", 0x44DF4, 0x50AB4 - 0x44DF4
    .global Clear2DGfxBuffer
    .thumb_func
Clear2DGfxBuffer:
    .incbin "baserom_jp.gba", 0x50AB4, 0x50AF0 - 0x50AB4
    .global Clear2DGfxBufferRect
    .thumb_func
Clear2DGfxBufferRect:
    .incbin "baserom_jp.gba", 0x50AF0, 0x50C04 - 0x50AF0
    .global DrawStringTo2DGfxBuffer
    .thumb_func
DrawStringTo2DGfxBuffer:
    .incbin "baserom_jp.gba", 0x50C04, 0x50E78 - 0x50C04
    .global FormatFullWidthDecimal
    .thumb_func
FormatFullWidthDecimal:
    .incbin "baserom_jp.gba", 0x50E78, 0x50F3C - 0x50E78
    .word gUnk_PreUiTextLayoutDigitRows - 3 * 0x30
    .word gUnk_PreUiTextLayoutFullWidthSpace
    .word gUnk_PreUiTextLayoutFullWidthHyphen
    .incbin "baserom_jp.gba", 0x50F48, 0x514F0 - 0x50F48
    .word gUiSharedPalette
    .word gUiHandCursorArchive
    .incbin "baserom_jp.gba", 0x514F8, 0x518E0 - 0x514F8
    .word gUiSharedTileByteCount
    .word gUiSharedTiles
    .incbin "baserom_jp.gba", 0x518E8, 0x51900 - 0x518E8
    .word gUiHandCursorArchive
    .word gDialogueChoiceCursorArchive
    .incbin "baserom_jp.gba", 0x51908, 0x5190C - 0x51908
    .word gUiHeartIndicatorArchive
    .incbin "baserom_jp.gba", 0x51910, 0x527F8 - 0x51910
    .word gUiTextLayoutPositionTable
    .incbin "baserom_jp.gba", 0x527FC, 0x5292C - 0x527FC
    .word gUiTextLayoutPositionTable
    .incbin "baserom_jp.gba", 0x52930, 0x529A8 - 0x52930
    .word gUiTextLayoutPositionTable
    .incbin "baserom_jp.gba", 0x529AC, 0x52A6C - 0x529AC
    .word gUiTextLayoutPositionTable
    .incbin "baserom_jp.gba", 0x52A70, 0x52F38 - 0x52A70
    .global __12UiStateOwnerUiUiUiUiRC17ObjTileCollectionRC20ObjPaletteCollection
    .thumb_func
__12UiStateOwnerUiUiUiUiRC17ObjTileCollectionRC20ObjPaletteCollection:
    .incbin "baserom_jp.gba", 0x52F38, 0x52F84 - 0x52F38
    .global _._12UiStateOwner
    .thumb_func
_._12UiStateOwner:
    .incbin "baserom_jp.gba", 0x52F84, 0x52FAC - 0x52F84
    .global GetState__C12UiStateOwner
    .thumb_func
GetState__C12UiStateOwner:
    .incbin "baserom_jp.gba", 0x52FAC, 0x52FB4 - 0x52FAC
    .global Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot
    .thumb_func
Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot:
    .incbin "baserom_jp.gba", 0x52FB4, 0x52FD4 - 0x52FB4
    .global OpenUiWindow
    .thumb_func
OpenUiWindow:
    .incbin "baserom_jp.gba", 0x52FD4, 0x52FE0 - 0x52FD4
    .global OpenUiWindowImmediately
    .thumb_func
OpenUiWindowImmediately:
    .incbin "baserom_jp.gba", 0x52FE0, 0x52FEC - 0x52FE0
    .global CloseUiWindow
    .thumb_func
CloseUiWindow:
    .incbin "baserom_jp.gba", 0x52FEC, 0x53040 - 0x52FEC
    .global SetUiWindowTextAtSpeedWithVariables
    .thumb_func
SetUiWindowTextAtSpeedWithVariables:
    .incbin "baserom_jp.gba", 0x53040, 0x53068 - 0x53040
    .global GetChoiceResult__C12UiStateOwner
    .thumb_func
GetChoiceResult__C12UiStateOwner:
    .incbin "baserom_jp.gba", 0x53068, 0x53084 - 0x53068
    .global SetUiWindowChoices
    .thumb_func
SetUiWindowChoices:
    .incbin "baserom_jp.gba", 0x53084, 0x530A8 - 0x53084
    .global SetUiWindowPromptChoices
    .thumb_func
SetUiWindowPromptChoices:
    .incbin "baserom_jp.gba", 0x530A8, 0x530C8 - 0x530A8
    .global ShowPortrait__C12UiStateOwnerUi
    .thumb_func
ShowPortrait__C12UiStateOwnerUi:
    .incbin "baserom_jp.gba", 0x530C8, 0x530D4 - 0x530C8
    .global HideUiWindowPortrait
    .thumb_func
HideUiWindowPortrait:
    .incbin "baserom_jp.gba", 0x530D4, 0x530E0 - 0x530D4
    .global SetUiWindowNameplate
    .thumb_func
SetUiWindowNameplate:
    .incbin "baserom_jp.gba", 0x530E0, 0x530EC - 0x530E0
    .global HideUiWindowNameplate
    .thumb_func
HideUiWindowNameplate:
    .incbin "baserom_jp.gba", 0x530EC, 0x530F8 - 0x530EC
    .global ShowHeartIndicator__C12UiStateOwnerUi
    .thumb_func
ShowHeartIndicator__C12UiStateOwnerUi:
    .incbin "baserom_jp.gba", 0x530F8, 0x53104 - 0x530F8
    .global HideHeartIndicator__C12UiStateOwner
    .thumb_func
HideHeartIndicator__C12UiStateOwner:
    .incbin "baserom_jp.gba", 0x53104, 0x53110 - 0x53104
    .global ClearUiStateLowFlags
    .thumb_func
ClearUiStateLowFlags:
    .incbin "baserom_jp.gba", 0x53110, 0x53598 - 0x53110
    .global DrawUiTextWindowBorder
    .thumb_func
DrawUiTextWindowBorder:
    .incbin "baserom_jp.gba", 0x53598, 0x53774 - 0x53598
    .word gUiNavigationArrowArchive
    .incbin "baserom_jp.gba", 0x53778, 0x53C54 - 0x53778
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0x53C5C, 0x53C60 - 0x53C5C
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0x53C64, 0x53C98 - 0x53C64
    .word gFrisbeeScoreboardCharacterCodes
    .incbin "baserom_jp.gba", 0x53C9C, 0x53F58 - 0x53C9C
    .word gText_FrisbeeScoreboard_ContestantNames - 13
    .incbin "baserom_jp.gba", 0x53F5C, 0x53F7C - 0x53F5C
    .word gText_Frisbee_TournamentScoreboard
    .incbin "baserom_jp.gba", 0x53F80, 0x54550 - 0x53F80
    .word gAnimalFestivalRankingScoreTable
    .incbin "baserom_jp.gba", 0x54554, 0x54990 - 0x54554
    .word gActorIndexedResourceArchive
    .word gFrisbeeInterfaceSpriteArchive
    .word gFrisbeeDirectionArrowArchive
    .word gMinigameStartBannerArchive
    .word gMinigamePauseBannerArchive
    .word gMinigameMissBannerArchive
    .word gCommonIndexedResourceArchive
    .word gFrisbeeGoodBannerArchive
    .word gMinigameDustPuffArchive
    .word gCharacterEmotionBubbleArchive
    .incbin "baserom_jp.gba", 0x549B8, 0x55A9C - 0x549B8
    .word gText_Frisbee_ExplanationQuestion
    .incbin "baserom_jp.gba", 0x55AA0, 0x55AAC - 0x55AA0
    .word gText_Frisbee_ExplanationCursorTiming
    .incbin "baserom_jp.gba", 0x55AB0, 0x55ABC - 0x55AB0
    .word gText_Frisbee_ExplanationGreenZone
    .incbin "baserom_jp.gba", 0x55AC0, 0x55ACC - 0x55AC0
    .word gText_Frisbee_ExplanationRedZone
    .incbin "baserom_jp.gba", 0x55AD0, 0x55AE8 - 0x55AD0
    .word gText_Frisbee_ExplanationPractice
    .incbin "baserom_jp.gba", 0x55AEC, 0x55B10 - 0x55AEC
    .word gText_Frisbee_ExplanationTournament
    .incbin "baserom_jp.gba", 0x55B14, 0x55B38 - 0x55B14
    .word gText_Frisbee_ExplainAgain
    .word gText_Frisbee_No
    .word gText_Frisbee_Yes
    .incbin "baserom_jp.gba", 0x55B44, 0x55B54 - 0x55B44
    .word gText_Frisbee_ThrowAgain
    .incbin "baserom_jp.gba", 0x55B58, 0x55B64 - 0x55B58
    .word gText_Frisbee_TournamentFinished
    .incbin "baserom_jp.gba", 0x55B68, 0x55B88 - 0x55B68
    .word gText_Frisbee_PlayAgain
    .word gText_Frisbee_Yes
    .word gText_Frisbee_No
    .incbin "baserom_jp.gba", 0x55B94, 0x55BA4 - 0x55B94
    .word gText_Frisbee_DogNoLongerWantsToPlay
    .incbin "baserom_jp.gba", 0x55BA8, 0x55BB8 - 0x55BA8
    .word gText_Frisbee_FoundItem
    .incbin "baserom_jp.gba", 0x55BBC, 0x55BD8 - 0x55BBC
    .word gText_Frisbee_FoundNothing
    .incbin "baserom_jp.gba", 0x55BDC, 0x56B74 - 0x55BDC
    .word gAnimalFestivalRewardChanceWeights
    .incbin "baserom_jp.gba", 0x56B78, 0x56C44 - 0x56B78
    .word gAnimalFestivalRewardChanceWeights
    .word gAnimalFestivalRewardArticleIds
    .incbin "baserom_jp.gba", 0x56C4C, 0x57028 - 0x56C4C
    .word gFrisbeePracticeRefusalChance
    .incbin "baserom_jp.gba", 0x5702C, 0x570E0 - 0x5702C
    .word gFrisbeeThrowPassedRollOutcomes
    .incbin "baserom_jp.gba", 0x570E4, 0x57188 - 0x570E4
    .word gFrisbeeThrowFailedRollOutcomes
    .incbin "baserom_jp.gba", 0x5718C, 0x57300 - 0x5718C
    .word gFrisbeeBackgroundTilemap
    .incbin "baserom_jp.gba", 0x57304, 0x57308 - 0x57304
    .word gFrisbeeOverlayTilemap
    .word gFrisbeeOverlayTopTilemap
    .word gBeachBackgroundTiles
    .word gFrisbeeBackgroundPalettes
    .word gFrisbeeBackgroundAnimationTiles
    .incbin "baserom_jp.gba", 0x5731C, 0x57A24 - 0x5731C
    .word gFrisbeeContestantPaletteResourceIds
    .incbin "baserom_jp.gba", 0x57A28, 0x58A70 - 0x57A28
    .word gFrisbeeContestantPaletteResourceIds
    .incbin "baserom_jp.gba", 0x58A74, 0x58C08 - 0x58A74
    .word gPlayerOutfitBluePalette
    .incbin "baserom_jp.gba", 0x58C0C, 0x58D14 - 0x58C0C
    .word gPlayerOutfitPinkPalette
    .incbin "baserom_jp.gba", 0x58D18, 0x58E20 - 0x58D18
    .word gPlayerOutfitGreenPalette
    .incbin "baserom_jp.gba", 0x58E24, 0x58F2C - 0x58E24
    .word gPlayerOutfitOrangePalette
    .incbin "baserom_jp.gba", 0x58F30, 0x59038 - 0x58F30
    .word gPlayerOutfitWhitePalette
    .incbin "baserom_jp.gba", 0x5903C, 0x59144 - 0x5903C
    .word gPlayerOutfitRedPalette
    .incbin "baserom_jp.gba", 0x59148, 0x5922C - 0x59148
    .word gPlayerOutfitBluePalette
    .incbin "baserom_jp.gba", 0x59230, 0x5A924 - 0x59230
    .word gAnimalFestivalRandomRangePairs
    .incbin "baserom_jp.gba", 0x5A928, 0x5A9DC - 0x5A928
    .word gAnimalFestivalRandomRangePairs + 12
    .incbin "baserom_jp.gba", 0x5A9E0, 0x5ADF8 - 0x5A9E0
    .word gHorseRaceLaneMarkerArchive
    .word gHorseRaceTrackDustArchive
    .word gHorseRaceStaminaIndicatorArchive
    .word gHorseRaceTicketEntryMarkerArchive
    .word gMinigamePauseBannerArchive
    .word gMinigameDustPuffArchive
    .word gHorseRaceBoostOverlayArchive
    .word gUiHandCursorArchive
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x5AE1C, 0x5C40C - 0x5AE1C
    .word gText_HorseRace_BuyTicketDeclined
    .word gText_HorseRace_Yes
    .word gText_HorseRace_No
    .incbin "baserom_jp.gba", 0x5C418, 0x5C420 - 0x5C418
    .word gText_HorseRace_ComeAgain
    .incbin "baserom_jp.gba", 0x5C424, 0x5C42C - 0x5C424
    .word gText_HorseRace_TakeYourTime
    .incbin "baserom_jp.gba", 0x5C430, 0x5C43C - 0x5C430
    .word gText_HorseRace_TicketPurchaseConfirmation
    .word gText_HorseRace_Yes
    .word gText_HorseRace_No
    .incbin "baserom_jp.gba", 0x5C448, 0x5C45C - 0x5C448
    .word gText_HorseRace_TicketPurchaseApproval
    .incbin "baserom_jp.gba", 0x5C460, 0x5C468 - 0x5C460
    .word gText_HorseRace_TicketPurchaseApproval_2
    .incbin "baserom_jp.gba", 0x5C46C, 0x5C474 - 0x5C46C
    .word gText_HorseRace_ChangeMind
    .incbin "baserom_jp.gba", 0x5C478, 0x5C484 - 0x5C478
    .word gText_HorseRace_ExplanationQuestion
    .word gText_HorseRace_Yes
    .word gText_HorseRace_No
    .incbin "baserom_jp.gba", 0x5C490, 0x5C4AC - 0x5C490
    .word gText_HorseRace_ExplanationBasics
    .incbin "baserom_jp.gba", 0x5C4B0, 0x5C4D4 - 0x5C4B0
    .word gText_HorseRace_ExplanationGreenStamina
    .incbin "baserom_jp.gba", 0x5C4D8, 0x5C500 - 0x5C4D8
    .word gText_HorseRace_ExplanationYellowStamina
    .incbin "baserom_jp.gba", 0x5C504, 0x5C530 - 0x5C504
    .word gText_HorseRace_ExplanationRedStamina
    .incbin "baserom_jp.gba", 0x5C534, 0x5C564 - 0x5C534
    .word gText_HorseRace_ExplanationStaminaRecovery
    .incbin "baserom_jp.gba", 0x5C568, 0x5C598 - 0x5C568
    .word gText_HorseRace_ExplanationUnderstoodQuestion
    .word gText_HorseRace_ExplanationUnderstood
    .word gText_HorseRace_ExplanationRepeat
    .incbin "baserom_jp.gba", 0x5C5A4, 0x5C5B0 - 0x5C5A4
    .word gText_HorseRace_StartRace
    .incbin "baserom_jp.gba", 0x5C5B4, 0x5C5BC - 0x5C5B4
    .word gText_HorseRace_RaceStartAnnouncement
    .incbin "baserom_jp.gba", 0x5C5C0, 0x5C5D0 - 0x5C5C0
    .word gText_HorseRace_RaceResults
    .incbin "baserom_jp.gba", 0x5C5D4, 0x5C5E4 - 0x5C5D4
    .word gText_HorseRace_RacePayouts
    .incbin "baserom_jp.gba", 0x5C5E8, 0x5C604 - 0x5C5E8
    .word gText_HorseRace_MedalExchangeExplanation
    .incbin "baserom_jp.gba", 0x5C608, 0x5C92C - 0x5C608
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0x5C934, 0x5C938 - 0x5C934
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0x5C93C, 0x5C94C - 0x5C93C
    .word gHorseRaceTicketCharacterCodes
    .incbin "baserom_jp.gba", 0x5C950, 0x5CA10 - 0x5C950
    .word gFarmStatusCreatureIcon11Tiles
    .incbin "baserom_jp.gba", 0x5CA14, 0x5CA18 - 0x5CA14
    .word gFarmStatusCreatureIcon11Palette
    .incbin "baserom_jp.gba", 0x5CA1C, 0x5CAFC - 0x5CA1C
    .word gAnimalFestivalIcon01Tiles
    .incbin "baserom_jp.gba", 0x5CB00, 0x5CB04 - 0x5CB00
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_jp.gba", 0x5CB08, 0x5CB3C - 0x5CB08
    .word gText_AnimalFestival_LivestockContestantNames
    .incbin "baserom_jp.gba", 0x5CB40, 0x5CC34 - 0x5CB40
    .word gText_HorseRace_TicketPurchaseTitle
    .incbin "baserom_jp.gba", 0x5CC38, 0x5CC50 - 0x5CC38
    .word gText_HorseRace_TicketPurchaseConfirm
    .incbin "baserom_jp.gba", 0x5CC54, 0x5CD48 - 0x5CC54
    .word gText_HorseRace_TicketPurchaseMedalsToWin
    .incbin "baserom_jp.gba", 0x5CD4C, 0x5CE40 - 0x5CD4C
    .word gHorseRaceTicketControls
    .incbin "baserom_jp.gba", 0x5CE44, 0x5D55C - 0x5CE44
    .word gUiThreeLayerBackgroundTilemap0
    .incbin "baserom_jp.gba", 0x5D560, 0x5D564 - 0x5D560
    .word gUiThreeLayerBackgroundTilemap1
    .incbin "baserom_jp.gba", 0x5D568, 0x5D56C - 0x5D568
    .word gUiThreeLayerBackgroundTilemap2
    .incbin "baserom_jp.gba", 0x5D570, 0x5D574 - 0x5D570
    .word gUiThreeLayerBackgroundTilemap3
    .incbin "baserom_jp.gba", 0x5D578, 0x5D57C - 0x5D578
    .word gUiThreeLayerBackgroundTiles
    .word gUiThreeLayerBackgroundPalette
    .incbin "baserom_jp.gba", 0x5D584, 0x5E0AC - 0x5D584
    .word gPlayerOutfitBluePalette
    .incbin "baserom_jp.gba", 0x5E0B0, 0x5E0C0 - 0x5E0B0
    .word gPlayerOutfitPinkPalette
    .incbin "baserom_jp.gba", 0x5E0C4, 0x5E0C8 - 0x5E0C4
    .word gPlayerOutfitGreenPalette
    .incbin "baserom_jp.gba", 0x5E0CC, 0x5E0F0 - 0x5E0CC
    .word gPlayerOutfitOrangePalette
    .incbin "baserom_jp.gba", 0x5E0F4, 0x5E124 - 0x5E0F4
    .word gPlayerOutfitWhitePalette
    .incbin "baserom_jp.gba", 0x5E128, 0x5E4C8 - 0x5E128
    .word gPlayerOutfitRedPalette
    .incbin "baserom_jp.gba", 0x5E4CC, 0x5F364 - 0x5E4CC
    .word gHorseRaceContestantBoostProbabilities
    .incbin "baserom_jp.gba", 0x5F368, 0x5FB54 - 0x5F368
    .word gUiNavigationArrowArchive
    .word gUiHandCursorArchive
    .incbin "baserom_jp.gba", 0x5FB5C, 0x5FE38 - 0x5FB5C
    .word gHorseRacePrizeCatalog
    .incbin "baserom_jp.gba", 0x5FE3C, 0x5FFBC - 0x5FE3C
    .word gHorseRacePrizeItemIds
    .incbin "baserom_jp.gba", 0x5FFC0, 0x60070 - 0x5FFC0
    .word gHorseRacePrizeItemIds
    .incbin "baserom_jp.gba", 0x60074, 0x6007C - 0x60074
    .word gHorseRacePrizeCatalog
    .incbin "baserom_jp.gba", 0x60080, 0x6030C - 0x60080
    .word gText_HorseRace_PrizeExchangePrompt
    .word gText_HorseRace_PrizeExchangeYes
    .word gText_HorseRace_PrizeExchangeNo
    .incbin "baserom_jp.gba", 0x60318, 0x60328 - 0x60318
    .word gText_HorseRace_PrizeExchangeComeAgain
    .incbin "baserom_jp.gba", 0x6032C, 0x6033C - 0x6032C
    .word gText_HorseRace_PrizeExchangeTakeYourTime
    .incbin "baserom_jp.gba", 0x60340, 0x60368 - 0x60340
    .word gText_HorseRace_PrizeSelectionConfirmation
    .word gText_HorseRace_PrizeExchangeYes
    .word gText_HorseRace_PrizeExchangeNo
    .incbin "baserom_jp.gba", 0x60374, 0x6038C - 0x60374
    .word gText_HorseRace_PrizeExchangeLeaveConfirmation
    .incbin "baserom_jp.gba", 0x60390, 0x603B0 - 0x60390
    .word gText_HorseRace_PrizeExchangeInsufficientMedals
    .incbin "baserom_jp.gba", 0x603B4, 0x605EC - 0x603B4
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0x605F4, 0x605F8 - 0x605F4
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0x605FC, 0x60610 - 0x605FC
    .word gHorseRacePrizeExchangeCharacterCodes
    .incbin "baserom_jp.gba", 0x60614, 0x60810 - 0x60614
    .word gHorseRacePrizeCatalog
    .incbin "baserom_jp.gba", 0x60814, 0x608B0 - 0x60814
    .word gHorseRacePrizeCatalog
    .incbin "baserom_jp.gba", 0x608B4, 0x610C0 - 0x608B4
    .global __22IndexedResourceArchivePCv
    .thumb_func
__22IndexedResourceArchivePCv:
    .incbin "baserom_jp.gba", 0x610C0, 0x61184 - 0x610C0
    .global GetGroupData__C22IndexedResourceArchiveUi
    .thumb_func
GetGroupData__C22IndexedResourceArchiveUi:
    .incbin "baserom_jp.gba", 0x61184, 0x61218 - 0x61184
    .global __21IndexedResourceHandleP23IndexedResourceProviderUii
    .thumb_func
__21IndexedResourceHandleP23IndexedResourceProviderUii:
    .incbin "baserom_jp.gba", 0x61218, 0x61254 - 0x61218
    .global ResolveIndexedResourceHandle
    .thumb_func
ResolveIndexedResourceHandle:
    .incbin "baserom_jp.gba", 0x61254, 0x61288 - 0x61254
    .global WouldIndexedResourceHandleWrap
    .thumb_func
WouldIndexedResourceHandleWrap:
    .incbin "baserom_jp.gba", 0x61288, 0x612E4 - 0x61288
    .global UpdateIndexedResourceHandle
    .thumb_func
UpdateIndexedResourceHandle:
    .incbin "baserom_jp.gba", 0x612E4, 0x61390 - 0x612E4
    .global DrawIndexedResourceSprites
    .thumb_func
DrawIndexedResourceSprites:
    .incbin "baserom_jp.gba", 0x61390, 0x6217C - 0x61390
    .word gText_IntroScene_MotherName
    .word gText_IntroScene_MotherTravelGreeting
    .incbin "baserom_jp.gba", 0x62184, 0x621B8 - 0x62184
    .word gText_IntroScene_FatherName
    .word gText_IntroScene_FatherFishingInvitation
    .incbin "baserom_jp.gba", 0x621C0, 0x621F4 - 0x621C0
    .word gText_IntroScene_MotherName
    .word gText_IntroScene_MotherCannotFindPlayer
    .incbin "baserom_jp.gba", 0x621FC, 0x62218 - 0x621FC
    .word gText_IntroScene_FatherName
    .word gText_IntroScene_PlayerResponseWhat
    .incbin "baserom_jp.gba", 0x62220, 0x62230 - 0x62220
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManFindsPlayer
    .incbin "baserom_jp.gba", 0x62238, 0x6225C - 0x62238
    .word gText_IntroScene_MotherName
    .word gText_IntroScene_MotherThanksOldMan
    .incbin "baserom_jp.gba", 0x62264, 0x62298 - 0x62264
    .word gText_IntroScene_FatherName
    .word gText_IntroScene_FatherExplainsVacation
    .incbin "baserom_jp.gba", 0x622A0, 0x622D4 - 0x622A0
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManOffersStay
    .incbin "baserom_jp.gba", 0x622DC, 0x62310 - 0x622DC
    .word gText_IntroScene_FatherName
    .word gText_IntroScene_FatherAsksAboutStay
    .incbin "baserom_jp.gba", 0x62318, 0x6234C - 0x62318
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManWelcomesFamily
    .incbin "baserom_jp.gba", 0x62354, 0x62370 - 0x62354
    .word gText_IntroScene_MotherName
    .word gText_IntroScene_MotherTellsPlayerToPlay
    .incbin "baserom_jp.gba", 0x62378, 0x623A0 - 0x62378
    .word gText_IntroScene_UnknownName
    .word gText_IntroScene_UnknownCallsPlayer
    .incbin "baserom_jp.gba", 0x623A8, 0x623BC - 0x623A8
    .word gText_IntroScene_UnknownFindsPlayer
    .incbin "baserom_jp.gba", 0x623C0, 0x623E8 - 0x623C0
    .word gText_IntroScene_GirlName
    .word gText_IntroScene_GirlThinksPlayerDead
    .incbin "baserom_jp.gba", 0x623F0, 0x62424 - 0x623F0
    .word gText_IntroScene_GirlName
    .word gText_IntroScene_GirlInvitesPlayerToPlay
    .incbin "baserom_jp.gba", 0x6242C, 0x62448 - 0x6242C
    .word gText_IntroScene_GirlName
    .word gText_IntroScene_GirlAsksPlayerStory
    .incbin "baserom_jp.gba", 0x62450, 0x62478 - 0x62450
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManFarewell
    .incbin "baserom_jp.gba", 0x62480, 0x624B4 - 0x62480
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManRequestsLetter
    .incbin "baserom_jp.gba", 0x624BC, 0x624D8 - 0x624BC
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManGivesAddress
    .incbin "baserom_jp.gba", 0x624E0, 0x62508 - 0x624E0
    .word gText_IntroScene_GirlName
    .word gText_IntroScene_GirlSaysGoodbye
    .incbin "baserom_jp.gba", 0x62510, 0x62544 - 0x62510
    .word gText_IntroScene_GirlName
    .word gText_IntroScene_GirlAsksPlayerToReturn
    .incbin "baserom_jp.gba", 0x6254C, 0x62570 - 0x6254C
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManNotesFriend
    .incbin "baserom_jp.gba", 0x62578, 0x625A0 - 0x62578
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManWaitsForLetter
    .incbin "baserom_jp.gba", 0x625A8, 0x626A8 - 0x625A8
    .word gIntroStoryBackgroundTiles
    .word gIntroStoryBackgroundPalettes
    .incbin "baserom_jp.gba", 0x626B0, 0x626C0 - 0x626B0
    .word gIntroStoryTilemapSources
    .incbin "baserom_jp.gba", 0x626C4, 0x62AA0 - 0x626C4
    .word gText_FarmStatus_OverviewTitle
    .incbin "baserom_jp.gba", 0x62AA4, 0x62AAC - 0x62AA4
    .word gText_FarmStatus_CounterBirds
    .incbin "baserom_jp.gba", 0x62AB0, 0x62C94 - 0x62AB0
    .word gText_FarmStatus_CounterHeads
    .incbin "baserom_jp.gba", 0x62C98, 0x62DB4 - 0x62C98
    .word gText_FarmStatus_CounterAnimals
    .incbin "baserom_jp.gba", 0x62DB8, 0x62EE4 - 0x62DB8
    .word gText_FarmStatus_CounterSheets
    .incbin "baserom_jp.gba", 0x62EE8, 0x63014 - 0x62EE8
    .word gText_FarmStatus_CounterPieces
    .incbin "baserom_jp.gba", 0x63018, 0x63144 - 0x63018
    .word gText_FarmStatus_CounterLongObjects
    .incbin "baserom_jp.gba", 0x63148, 0x63274 - 0x63148
    .word gText_FarmStatus_GoldUnit
    .incbin "baserom_jp.gba", 0x63278, 0x63384 - 0x63278
    .word gAnimalFestivalIcon01Tiles
    .incbin "baserom_jp.gba", 0x63388, 0x63488 - 0x63388
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_jp.gba", 0x6348C, 0x63594 - 0x6348C
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_jp.gba", 0x63598, 0x63698 - 0x63598
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_jp.gba", 0x6369C, 0x637A4 - 0x6369C
    .word gFarmStatusPowerBerryIconTiles
    .incbin "baserom_jp.gba", 0x637A8, 0x638A8 - 0x637A8
    .word gFarmStatusPowerBerryIconPalette
    .incbin "baserom_jp.gba", 0x638AC, 0x639B4 - 0x638AC
    .word gFarmStatusMysticBerryIconTiles
    .incbin "baserom_jp.gba", 0x639B8, 0x63AB8 - 0x639B8
    .word gFarmStatusMysticBerryIconPalette
    .incbin "baserom_jp.gba", 0x63ABC, 0x63BC4 - 0x63ABC
    .word gFarmStatusRedRingIconTiles
    .incbin "baserom_jp.gba", 0x63BC8, 0x63CC8 - 0x63BC8
    .word gFarmStatusRedRingIconPalette
    .incbin "baserom_jp.gba", 0x63CCC, 0x63DD4 - 0x63CCC
    .word gFarmStatusPearlRingIconTiles
    .incbin "baserom_jp.gba", 0x63DD8, 0x63ED8 - 0x63DD8
    .word gFarmStatusPearlRingIconPalette
    .incbin "baserom_jp.gba", 0x63EDC, 0x63FE8 - 0x63EDC
    .word gFarmStatusBlueRingIconTiles
    .incbin "baserom_jp.gba", 0x63FEC, 0x640F4 - 0x63FEC
    .word gFarmStatusBlueRingIconPalette
    .incbin "baserom_jp.gba", 0x640F8, 0x64208 - 0x640F8
    .word gFarmStatusOrangeRingIconTiles
    .incbin "baserom_jp.gba", 0x6420C, 0x64314 - 0x6420C
    .word gFarmStatusOrangeRingIconPalette
    .incbin "baserom_jp.gba", 0x64318, 0x64428 - 0x64318
    .word gFarmStatusGreenRingIconTiles
    .incbin "baserom_jp.gba", 0x6442C, 0x64534 - 0x6442C
    .word gFarmStatusGreenRingIconPalette
    .incbin "baserom_jp.gba", 0x64538, 0x64648 - 0x64538
    .word gFarmStatusPurpleRingIconTiles
    .incbin "baserom_jp.gba", 0x6464C, 0x64754 - 0x6464C
    .word gFarmStatusPurpleRingIconPalette
    .incbin "baserom_jp.gba", 0x64758, 0x64868 - 0x64758
    .word gFarmStatusBlackRingIconTiles
    .incbin "baserom_jp.gba", 0x6486C, 0x64974 - 0x6486C
    .word gFarmStatusBlackRingIconPalette
    .incbin "baserom_jp.gba", 0x64978, 0x64A88 - 0x64978
    .word gFarmStatusCreatureIcon11Tiles
    .word gFarmStatusCreatureIcon11Palette
    .incbin "baserom_jp.gba", 0x64A90, 0x64C00 - 0x64A90
    .word gFarmStatusFarmerPortraitTiles
    .word gFarmStatusFarmerPortraitPalette
    .incbin "baserom_jp.gba", 0x64C08, 0x650D4 - 0x64C08
    .word gFarmStatusKaiPortraitTiles
    .word gFarmStatusKaiPortraitPalette
    .incbin "baserom_jp.gba", 0x650DC, 0x650E8 - 0x650DC
    .word gFarmStatusGrayPortraitTiles
    .word gFarmStatusGrayPortraitPalette
    .incbin "baserom_jp.gba", 0x650F0, 0x650FC - 0x650F0
    .word gFarmStatusRickPortraitTiles
    .word gFarmStatusRickPortraitPalette
    .incbin "baserom_jp.gba", 0x65104, 0x65110 - 0x65104
    .word gFarmStatusCliffPortraitTiles
    .word gFarmStatusCliffPortraitPalette
    .incbin "baserom_jp.gba", 0x65118, 0x65124 - 0x65118
    .word gFarmStatusDoctorPortraitTiles
    .word gFarmStatusDoctorPortraitPalette
    .incbin "baserom_jp.gba", 0x6512C, 0x65138 - 0x6512C
    .word gFarmStatusKappaPortraitTiles
    .word gFarmStatusKappaPortraitPalette
    .incbin "baserom_jp.gba", 0x65140, 0x6514C - 0x65140
    .word gFarmStatusWonPortraitTiles
    .word gFarmStatusWonPortraitPalette
    .incbin "baserom_jp.gba", 0x65154, 0x65160 - 0x65154
    .word gFarmStatusGourmetPortraitTiles
    .word gFarmStatusGourmetPortraitPalette
    .incbin "baserom_jp.gba", 0x65168, 0x6554C - 0x65168
    .word gFarmStatusChildPortraitTiles
    .word gFarmStatusChildPortraitPalette
    .incbin "baserom_jp.gba", 0x65554, 0x65868 - 0x65554
    .word gAnimalFestivalIcon09Tiles
    .word gAnimalFestivalIcon09Palette
    .incbin "baserom_jp.gba", 0x65870, 0x65BCC - 0x65870
    .word gFarmStatusHorsePortraitTiles
    .word gFarmStatusHorsePortraitPalette
    .incbin "baserom_jp.gba", 0x65BD4, 0x65F04 - 0x65BD4
    .word gAdultChickenIconTiles
    .word gAdultChickenIconPalette
    .incbin "baserom_jp.gba", 0x65F0C, 0x66064 - 0x65F0C
    .word gFarmStatusChickenCountIconTiles
    .word gFarmStatusChickenCountIconPalette
    .incbin "baserom_jp.gba", 0x6606C, 0x661CC - 0x6606C
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .incbin "baserom_jp.gba", 0x661D4, 0x6632C - 0x661D4
    .word gFarmStatusCowCountIconTiles
    .word gFarmStatusCowCountIconPalette
    .incbin "baserom_jp.gba", 0x66334, 0x66490 - 0x66334
    .word gAdultSheepIconTiles
    .word gAdultSheepIconPalette
    .incbin "baserom_jp.gba", 0x66498, 0x66600 - 0x66498
    .word gFarmStatusSheepCountIconTiles
    .word gFarmStatusSheepCountIconPalette
    .incbin "baserom_jp.gba", 0x66608, 0x66774 - 0x66608
    .word gFarmStatusLearnedRecipeCountIconTiles
    .word gFarmStatusLearnedRecipeCountIconPalette
    .incbin "baserom_jp.gba", 0x6677C, 0x669D0 - 0x6677C
    .word gText_FarmStatus_Healthy
    .incbin "baserom_jp.gba", 0x669D4, 0x66B5C - 0x669D4
    .word gText_FarmStatus_Unhappy
    .incbin "baserom_jp.gba", 0x66B60, 0x66C8C - 0x66B60
    .word gText_FarmStatus_Sick
    .incbin "baserom_jp.gba", 0x66C90, 0x66DA4 - 0x66C90
    .word gText_FarmStatus_Spring
    .incbin "baserom_jp.gba", 0x66DA8, 0x66EBC - 0x66DA8
    .word gText_FarmStatus_Summer
    .incbin "baserom_jp.gba", 0x66EC0, 0x66FD4 - 0x66EC0
    .word gText_FarmStatus_Autumn
    .incbin "baserom_jp.gba", 0x66FD8, 0x670EC - 0x66FD8
    .word gText_FarmStatus_Winter
    .incbin "baserom_jp.gba", 0x670F0, 0x67204 - 0x670F0
    .word gText_FarmStatus_AgeUnit
    .incbin "baserom_jp.gba", 0x67208, 0x6731C - 0x67208
    .word gText_FarmStatus_DayUnit
    .incbin "baserom_jp.gba", 0x67320, 0x67424 - 0x67320
    .word gAnimalFestivalIcon01Tiles
    .incbin "baserom_jp.gba", 0x67428, 0x6752C - 0x67428
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_jp.gba", 0x67530, 0x67630 - 0x67530
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_jp.gba", 0x67634, 0x67734 - 0x67634
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_jp.gba", 0x67738, 0x67D90 - 0x67738
    .word gText_FarmStatus_ChickenList
    .incbin "baserom_jp.gba", 0x67D94, 0x67DA0 - 0x67D94
    .word gAdultChickenIconTiles
    .word gAdultChickenIconPalette
    .incbin "baserom_jp.gba", 0x67DA8, 0x67DE0 - 0x67DA8
    .word gChickIconTiles
    .word gChickIconPalette
    .incbin "baserom_jp.gba", 0x67DE8, 0x67E64 - 0x67DE8
    .word gText_FarmStatus_CattleList
    .incbin "baserom_jp.gba", 0x67E68, 0x67E74 - 0x67E68
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .word gPregnantCowIconTiles
    .word gPregnantCowIconPalette
    .incbin "baserom_jp.gba", 0x67E84, 0x67E98 - 0x67E84
    .word gMilkedCowIconTiles
    .word gMilkedCowIconPalette
    .incbin "baserom_jp.gba", 0x67EA0, 0x67EA8 - 0x67EA0
    .word gYoungCowIconTiles
    .word gYoungCowIconPalette
    .incbin "baserom_jp.gba", 0x67EB0, 0x67EF4 - 0x67EB0
    .word gCalfIconTiles
    .word gCalfIconPalette
    .incbin "baserom_jp.gba", 0x67EFC, 0x67F74 - 0x67EFC
    .word gText_FarmStatus_SheepList
    .incbin "baserom_jp.gba", 0x67F78, 0x67F84 - 0x67F78
    .word gAdultSheepIconTiles
    .word gAdultSheepIconPalette
    .word gPregnantSheepIconTiles
    .word gPregnantSheepIconPalette
    .incbin "baserom_jp.gba", 0x67F94, 0x67FA8 - 0x67F94
    .word gShearedSheepIconTiles
    .word gShearedSheepIconPalette
    .incbin "baserom_jp.gba", 0x67FB0, 0x67FF4 - 0x67FB0
    .word gLambIconTiles
    .word gLambIconPalette
    .incbin "baserom_jp.gba", 0x67FFC, 0x680C8 - 0x67FFC
    .word gText_FarmStatus_HarvestSpriteList
    .incbin "baserom_jp.gba", 0x680CC, 0x680D8 - 0x680CC
    .word gText_FarmStatus_DayUnit
    .incbin "baserom_jp.gba", 0x680DC, 0x68230 - 0x680DC
    .word gText_FarmStatus_DaysRemaining
    .incbin "baserom_jp.gba", 0x68234, 0x68354 - 0x68234
    .word gText_FarmStatus_WorkAssignment
    .incbin "baserom_jp.gba", 0x68358, 0x68478 - 0x68358
    .word gText_FarmStatus_NotAssigned
    .incbin "baserom_jp.gba", 0x6847C, 0x68580 - 0x6847C
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_jp.gba", 0x68584, 0x68684 - 0x68584
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_jp.gba", 0x68688, 0x68794 - 0x68688
    .word gFarmStatusHarvestSpritesTile070
    .incbin "baserom_jp.gba", 0x68798, 0x688A0 - 0x68798
    .word gFarmStatusHarvestSpritesTile071
    .incbin "baserom_jp.gba", 0x688A4, 0x689AC - 0x688A4
    .word gFarmStatusHarvestSpritesTile072
    .incbin "baserom_jp.gba", 0x689B0, 0x68AB8 - 0x689B0
    .word gFarmStatusHarvestSpritesTiles073
    .incbin "baserom_jp.gba", 0x68ABC, 0x68BC4 - 0x68ABC
    .word gFarmStatusHarvestSpritesTiles077
    .incbin "baserom_jp.gba", 0x68BC8, 0x68CD8 - 0x68BC8
    .word gFarmStatusHarvestSpriteCakeIconTiles
    .incbin "baserom_jp.gba", 0x68CDC, 0x68DE4 - 0x68CDC
    .word gFarmStatusHarvestSpriteCakeIconPalette
    .incbin "baserom_jp.gba", 0x68DE8, 0x68EF8 - 0x68DE8
    .word gFarmStatusHarvestSpritesTiles09C
    .incbin "baserom_jp.gba", 0x68EFC, 0x6900C - 0x68EFC
    .word gFarmStatusHarvestSpritesTiles0A5
    .incbin "baserom_jp.gba", 0x69010, 0x69120 - 0x69010
    .word gFarmStatusHarvestSpritesTiles0AE
    .incbin "baserom_jp.gba", 0x69124, 0x6922C - 0x69124
    .word gFarmStatusHarvestSpritesPagePalette
    .incbin "baserom_jp.gba", 0x69230, 0x69338 - 0x69230
    .word gFarmStatusHarvestSpriteTaskIconTiles
    .incbin "baserom_jp.gba", 0x6933C, 0x69448 - 0x6933C
    .word gFarmStatusHarvestSpriteTaskIconPalette
    .incbin "baserom_jp.gba", 0x6944C, 0x6959C - 0x6944C
    .word gRecordsMinigameTask04Tiles
    .word gRecordsMinigameTask04Palette
    .incbin "baserom_jp.gba", 0x695A4, 0x695B4 - 0x695A4
    .word gRecordsMinigameTask02Tiles
    .word gRecordsMinigameTask02Palette
    .incbin "baserom_jp.gba", 0x695BC, 0x695CC - 0x695BC
    .word gRecordsMinigameTask01Tiles
    .word gRecordsMinigameTask01Palette
    .incbin "baserom_jp.gba", 0x695D4, 0x695E4 - 0x695D4
    .word gRecordsMinigameTask06Tiles
    .word gRecordsMinigameTask06Palette
    .incbin "baserom_jp.gba", 0x695EC, 0x695FC - 0x695EC
    .word gRecordsMinigameTask00Tiles
    .word gRecordsMinigameTask00Palette
    .incbin "baserom_jp.gba", 0x69604, 0x69614 - 0x69604
    .word gRecordsMinigameTask03Tiles
    .word gRecordsMinigameTask03Palette
    .incbin "baserom_jp.gba", 0x6961C, 0x696B8 - 0x6961C
    .word gRecordsMinigameTask05Tiles
    .word gRecordsMinigameTask05Palette
    .incbin "baserom_jp.gba", 0x696C0, 0x69A54 - 0x696C0
    .word gFarmStatusHarvestSpriteTaskIconTiles
    .word gFarmStatusHarvestSpriteTaskIconPalette
    .incbin "baserom_jp.gba", 0x69A5C, 0x69F90 - 0x69A5C
    .word gText_FarmStatus_EarningsReport
    .incbin "baserom_jp.gba", 0x69F94, 0x69FA4 - 0x69F94
    .word gText_FarmStatus_DayUnit
    .incbin "baserom_jp.gba", 0x69FA8, 0x6A19C - 0x69FA8
    .word gText_FarmStatus_GoldUnit
    .incbin "baserom_jp.gba", 0x6A1A0, 0x6A2CC - 0x6A1A0
    .word gText_FarmStatus_PlusSign
    .incbin "baserom_jp.gba", 0x6A2D0, 0x6A404 - 0x6A2D0
    .word gText_FarmStatus_MinusSign
    .incbin "baserom_jp.gba", 0x6A408, 0x6A530 - 0x6A408
    .word gText_FarmStatus_Spring
    .incbin "baserom_jp.gba", 0x6A534, 0x6A648 - 0x6A534
    .word gText_FarmStatus_Summer
    .incbin "baserom_jp.gba", 0x6A64C, 0x6A764 - 0x6A64C
    .word gText_FarmStatus_Autumn
    .incbin "baserom_jp.gba", 0x6A768, 0x6A880 - 0x6A768
    .word gText_FarmStatus_Winter
    .incbin "baserom_jp.gba", 0x6A884, 0x6A9B4 - 0x6A884
    .word gText_FarmStatus_MonthSuffix
    .incbin "baserom_jp.gba", 0x6A9B8, 0x6AAF0 - 0x6A9B8
    .word gText_FarmStatus_YearLabel
    .incbin "baserom_jp.gba", 0x6AAF4, 0x6AC28 - 0x6AAF4
    .word gText_FarmStatus_Income
    .incbin "baserom_jp.gba", 0x6AC2C, 0x6AD60 - 0x6AC2C
    .word gText_FarmStatus_Expenses
    .incbin "baserom_jp.gba", 0x6AD64, 0x6AE68 - 0x6AD64
    .word gFarmStatusCreatureIcon11Tiles
    .incbin "baserom_jp.gba", 0x6AE6C, 0x6AF74 - 0x6AE6C
    .word gFarmStatusCreatureIcon11Palette
    .incbin "baserom_jp.gba", 0x6AF78, 0x6B084 - 0x6AF78
    .word gUiNumberGlyphTiles
    .incbin "baserom_jp.gba", 0x6B088, 0x6B190 - 0x6B088
    .word gFarmStatusEarningsTiles09C
    .incbin "baserom_jp.gba", 0x6B194, 0x6B2A0 - 0x6B194
    .word gFarmStatusEarningsTiles0A5
    .incbin "baserom_jp.gba", 0x6B2A4, 0x6B3AC - 0x6B2A4
    .word gFarmStatusEarningsPagePalette
    .incbin "baserom_jp.gba", 0x6B3B0, 0x6B4BC - 0x6B3B0
    .word gFarmStatusHarvestSpriteTaskIconTiles
    .incbin "baserom_jp.gba", 0x6B4C0, 0x6B5C8 - 0x6B4C0
    .word gFarmStatusHarvestSpriteTaskIconPalette
    .incbin "baserom_jp.gba", 0x6B5CC, 0x6BF64 - 0x6B5CC
    .word gText_FarmStatus_ToolLevelList
    .incbin "baserom_jp.gba", 0x6BF68, 0x6BF74 - 0x6BF68
    .word gCommonIndexedResourceArchive
    .word gText_FarmStatus_ToolUpgradeInProgress
    .incbin "baserom_jp.gba", 0x6BF7C, 0x6C0D0 - 0x6BF7C
    .word gText_FarmStatus_ToolUpgradeAvailable
    .incbin "baserom_jp.gba", 0x6C0D4, 0x6C1F0 - 0x6C0D4
    .word gText_FarmStatus_PercentSign
    .incbin "baserom_jp.gba", 0x6C1F4, 0x6C2FC - 0x6C1F4
    .word gFarmStatusToolsTile058
    .incbin "baserom_jp.gba", 0x6C300, 0x6C40C - 0x6C300
    .word gFarmStatusToolsPaletteBank1
    .incbin "baserom_jp.gba", 0x6C410, 0x6C518 - 0x6C410
    .word gFarmStatusToolsTile059
    .incbin "baserom_jp.gba", 0x6C51C, 0x6C624 - 0x6C51C
    .word gFarmStatusToolsTile05A
    .incbin "baserom_jp.gba", 0x6C628, 0x6C730 - 0x6C628
    .word gFarmStatusToolsTile05B
    .incbin "baserom_jp.gba", 0x6C734, 0x6C840 - 0x6C734
    .word gFarmStatusToolsTiles09C
    .incbin "baserom_jp.gba", 0x6C844, 0x6C958 - 0x6C844
    .word gFarmStatusToolsPagePalette
    .incbin "baserom_jp.gba", 0x6C95C, 0x6CA6C - 0x6C95C
    .word gFarmStatusToolsTiles0A5
    .incbin "baserom_jp.gba", 0x6CA70, 0x6CB80 - 0x6CA70
    .word gFarmStatusToolsTiles0AE
    .incbin "baserom_jp.gba", 0x6CB84, 0x6CC94 - 0x6CB84
    .word gFarmStatusToolsTiles0B7
    .incbin "baserom_jp.gba", 0x6CC98, 0x6DC8C - 0x6CC98
    .word gUiNavigationArrowArchive
    .word gUiHandCursorArchive
    .incbin "baserom_jp.gba", 0x6DC94, 0x6DFDC - 0x6DC94
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0x6DFE4, 0x6DFF0 - 0x6DFE4
    .word gAnimalStatusScreenDigitGlyphs
    .word gText_AnimalStatusScreen_Healthy
    .incbin "baserom_jp.gba", 0x6DFF8, 0x6E1CC - 0x6DFF8
    .word gText_AnimalStatusScreen_Unhappy
    .incbin "baserom_jp.gba", 0x6E1D0, 0x6E338 - 0x6E1D0
    .word gText_AnimalStatusScreen_Sick
    .incbin "baserom_jp.gba", 0x6E33C, 0x6E488 - 0x6E33C
    .word gText_AnimalStatusScreen_Spring
    .incbin "baserom_jp.gba", 0x6E48C, 0x6E5D0 - 0x6E48C
    .word gText_AnimalStatusScreen_Summer
    .incbin "baserom_jp.gba", 0x6E5D4, 0x6E718 - 0x6E5D4
    .word gText_AnimalStatusScreen_Autumn
    .incbin "baserom_jp.gba", 0x6E71C, 0x6E860 - 0x6E71C
    .word gText_AnimalStatusScreen_Winter
    .incbin "baserom_jp.gba", 0x6E864, 0x6E9A8 - 0x6E864
    .word gText_AnimalStatusScreen_Age
    .incbin "baserom_jp.gba", 0x6E9AC, 0x6EAF0 - 0x6E9AC
    .word gText_AnimalStatusScreen_Day
    .incbin "baserom_jp.gba", 0x6EAF4, 0x6EC20 - 0x6EAF4
    .word gAnimalFestivalIcon01Tiles
    .incbin "baserom_jp.gba", 0x6EC24, 0x6ED40 - 0x6EC24
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_jp.gba", 0x6ED44, 0x6EE6C - 0x6ED44
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_jp.gba", 0x6EE70, 0x6EF84 - 0x6EE70
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_jp.gba", 0x6EF88, 0x6F190 - 0x6EF88
    .word gAdultChickenIconTiles
    .word gAdultChickenIconPalette
    .incbin "baserom_jp.gba", 0x6F198, 0x6F238 - 0x6F198
    .word gChickIconTiles
    .word gChickIconPalette
    .incbin "baserom_jp.gba", 0x6F240, 0x6F558 - 0x6F240
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .word gPregnantCowIconTiles
    .word gPregnantCowIconPalette
    .incbin "baserom_jp.gba", 0x6F568, 0x6F574 - 0x6F568
    .word gYoungCowIconTiles
    .word gYoungCowIconPalette
    .incbin "baserom_jp.gba", 0x6F57C, 0x6F61C - 0x6F57C
    .word gCalfIconTiles
    .word gCalfIconPalette
    .incbin "baserom_jp.gba", 0x6F624, 0x6F94C - 0x6F624
    .word gAdultSheepIconTiles
    .word gAdultSheepIconPalette
    .word gPregnantSheepIconTiles
    .word gPregnantSheepIconPalette
    .word gShearedSheepIconTiles
    .word gShearedSheepIconPalette
    .incbin "baserom_jp.gba", 0x6F964, 0x6FA04 - 0x6F964
    .word gLambIconTiles
    .word gLambIconPalette
    .incbin "baserom_jp.gba", 0x6FA0C, 0x70430 - 0x6FA0C
    .word gText_AnimalContest_ChickenConfirmation
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_jp.gba", 0x7043C, 0x70458 - 0x7043C
    .word gText_AnimalContest_CowConfirmation
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_jp.gba", 0x70464, 0x70484 - 0x70464
    .word gText_AnimalContest_SheepConfirmation
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_jp.gba", 0x70490, 0x704B8 - 0x70490
    .word gText_AnimalContest_BabyChickIneligible
    .incbin "baserom_jp.gba", 0x704BC, 0x704CC - 0x704BC
    .word gText_AnimalContest_AdultCowIneligible
    .incbin "baserom_jp.gba", 0x704D0, 0x704E4 - 0x704D0
    .word gText_AnimalContest_AdultSheepIneligible
    .incbin "baserom_jp.gba", 0x704E8, 0x70510 - 0x704E8
    .word gText_AnimalContest_SickChickenIneligible
    .incbin "baserom_jp.gba", 0x70514, 0x70524 - 0x70514
    .word gText_AnimalContest_SickCowIneligible
    .incbin "baserom_jp.gba", 0x70528, 0x7053C - 0x70528
    .word gText_AnimalContest_SickSheepIneligible
    .incbin "baserom_jp.gba", 0x70540, 0x70560 - 0x70540
    .word gText_AnimalContest_PregnantCowIneligible
    .incbin "baserom_jp.gba", 0x70564, 0x70578 - 0x70564
    .word gText_AnimalContest_PregnantSheepIneligible
    .incbin "baserom_jp.gba", 0x7057C, 0x70594 - 0x7057C
    .word gText_AnimalContest_ShornSheepIneligible
    .incbin "baserom_jp.gba", 0x70598, 0x70608 - 0x70598
    .word gText_AnimalContest_ChickenEntryAccepted
    .incbin "baserom_jp.gba", 0x7060C, 0x70620 - 0x7060C
    .word gText_AnimalContest_ChickenSelectionPrompt
    .incbin "baserom_jp.gba", 0x70624, 0x70650 - 0x70624
    .word gText_AnimalContest_CowEntryAccepted
    .incbin "baserom_jp.gba", 0x70654, 0x70668 - 0x70654
    .word gText_AnimalContest_CowSelectionPrompt
    .incbin "baserom_jp.gba", 0x7066C, 0x70698 - 0x7066C
    .word gText_AnimalContest_SheepEntryAccepted
    .incbin "baserom_jp.gba", 0x7069C, 0x706B0 - 0x7069C
    .word gText_AnimalContest_SheepSelectionPrompt
    .incbin "baserom_jp.gba", 0x706B4, 0x706F4 - 0x706B4
    .word gText_AnimalContest_ChickenEntryDeclinedQuestion
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_jp.gba", 0x70700, 0x70724 - 0x70700
    .word gText_AnimalContest_LivestockEntryDeclinedQuestion
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_jp.gba", 0x70730, 0x70754 - 0x70730
    .word gText_AnimalContest_LivestockEntryDeclinedQuestion
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_jp.gba", 0x70760, 0x707A8 - 0x70760
    .word gText_AnimalContest_ChickenEntryDeclinedResponse
    .incbin "baserom_jp.gba", 0x707AC, 0x707C0 - 0x707AC
    .word gText_AnimalContest_ChickenSelectionPrompt
    .incbin "baserom_jp.gba", 0x707C4, 0x707F0 - 0x707C4
    .word gText_AnimalContest_LivestockEntryDeclinedResponse
    .incbin "baserom_jp.gba", 0x707F4, 0x70808 - 0x707F4
    .word gText_AnimalContest_CowSelectionPrompt
    .incbin "baserom_jp.gba", 0x7080C, 0x70838 - 0x7080C
    .word gText_AnimalContest_LivestockEntryDeclinedResponse
    .incbin "baserom_jp.gba", 0x7083C, 0x70850 - 0x7083C
    .word gText_AnimalContest_SheepSelectionPrompt
    .incbin "baserom_jp.gba", 0x70854, 0x719DC - 0x70854
    .word gText_NewGameBirthdayInput_Confirmation
    .word gText_NewGameBirthdayInput_Yes
    .word gText_NewGameBirthdayInput_No
    .incbin "baserom_jp.gba", 0x719E8, 0x71EB4 - 0x719E8
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0x71EBC, 0x71EC0 - 0x71EBC
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0x71EC4, 0x71ED8 - 0x71EC4
    .word gNewGameBirthdayInputGlyphs
    .incbin "baserom_jp.gba", 0x71EDC, 0x71FFC - 0x71EDC
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0x72000, 0x72364 - 0x72000
    .global __25NewGameBirthdayInputSceneG8GameDate
    .thumb_func
__25NewGameBirthdayInputSceneG8GameDate:
    .incbin "baserom_jp.gba", 0x72364, 0x7238C - 0x72364
    .global _._25NewGameBirthdayInputScene
    .thumb_func
_._25NewGameBirthdayInputScene:
    .incbin "baserom_jp.gba", 0x7238C, 0x723BC - 0x7238C
    .global Run__25NewGameBirthdayInputScene
    .thumb_func
Run__25NewGameBirthdayInputScene:
    .incbin "baserom_jp.gba", 0x723BC, 0x723F8 - 0x723BC
    .global GetDate__C25NewGameBirthdayInputScene
    .thumb_func
GetDate__C25NewGameBirthdayInputScene:
    .incbin "baserom_jp.gba", 0x723F8, 0x726F8 - 0x723F8
    .word gFarmMapBackgroundTilesLz
    .word gFarmMapWinterBackgroundTilesLz
    .word gFarmMapBackgroundPalette
    .word gFarmMapWinterBackgroundPalette
    .word gFarmMapBg3TilemapLz
    .word gFarmMapWinterBg3TilemapLz
    .word gFarmMapBg2TilemapLz
    .word gFarmMapWinterBg2TilemapLz
    .word gFarmMapBg1TilemapLz
    .word gFarmMapWinterBg1TilemapLz
    .incbin "baserom_jp.gba", 0x72720, 0x72914 - 0x72720
    .word gFarmMapScreenTileLookup
    .word gFarmMapScreenFarmHousePreviews
    .word gFarmMapScreenCoopPreviews
    .word gFarmMapScreenBarnPreviews
    .word gFarmMapDoghouseStyleTiles
    .word gFarmMapWinterDoghouseStyleTiles
    .incbin "baserom_jp.gba", 0x7292C, 0x72930 - 0x7292C
    .word gFarmMapScreenDoghouseStylePalettes
    .word gFarmMapMailboxStyleTiles
    .word gFarmMapWinterMailboxStyleTiles
    .incbin "baserom_jp.gba", 0x7293C, 0x72940 - 0x7293C
    .word gFarmMapScreenMailboxStylePalettes
    .word gFarmMapWindowStyleTiles
    .word gFarmMapWinterWindowStyleTiles
    .incbin "baserom_jp.gba", 0x7294C, 0x735F4 - 0x7294C
    .word gFarmMapScreenIndoorMarkerOrigins
    .incbin "baserom_jp.gba", 0x735F8, 0x73E80 - 0x735F8
    .word gUiNavigationArrowArchive
    .word gFarmStatusMapIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x73E88, 0x74840 - 0x73E88
    .word gText_Records_FarmDegree
    .incbin "baserom_jp.gba", 0x74844, 0x7484C - 0x74844
    .word gText_Records_Girl
    .incbin "baserom_jp.gba", 0x74850, 0x749B0 - 0x74850
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x749B4, 0x74CA0 - 0x749B4
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .incbin "baserom_jp.gba", 0x74CA8, 0x74DAC - 0x74CA8
    .word gFarmStatusHarvestGoddessPortraitTiles
    .word gFarmStatusHarvestGoddessPortraitPalette
    .incbin "baserom_jp.gba", 0x74DB4, 0x75354 - 0x74DB4
    .word gFarmStatusRedRingIconTiles
    .word gFarmStatusRedRingIconPalette
    .incbin "baserom_jp.gba", 0x7535C, 0x75494 - 0x7535C
    .word gFarmStatusFarmerPortraitTiles
    .word gFarmStatusFarmerPortraitPalette
    .incbin "baserom_jp.gba", 0x7549C, 0x7588C - 0x7549C
    .word gText_Records_NumberShipped
    .incbin "baserom_jp.gba", 0x75890, 0x75898 - 0x75890
    .word gText_Records_ShippedCountSuffix
    .incbin "baserom_jp.gba", 0x7589C, 0x75A54 - 0x7589C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x75A58, 0x75EB4 - 0x75A58
    .word gText_Records_Fishing
    .incbin "baserom_jp.gba", 0x75EB8, 0x75EC0 - 0x75EB8
    .word gText_Records_Name
    .incbin "baserom_jp.gba", 0x75EC4, 0x76064 - 0x75EC4
    .word gText_Records_MaximumSize
    .incbin "baserom_jp.gba", 0x76068, 0x76190 - 0x76068
    .word gText_Records_Results
    .incbin "baserom_jp.gba", 0x76194, 0x762B8 - 0x76194
    .word gText_Records_FishUnit
    .incbin "baserom_jp.gba", 0x762BC, 0x763E0 - 0x762BC
    .word gText_Records_MeterUnit
    .incbin "baserom_jp.gba", 0x763E4, 0x7650C - 0x763E4
    .word gText_Records_CentimeterUnit
    .incbin "baserom_jp.gba", 0x76510, 0x76634 - 0x76510
    .word gText_Records_ShippedCountSuffix
    .incbin "baserom_jp.gba", 0x76638, 0x767C8 - 0x76638
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x767CC, 0x76AB4 - 0x767CC
    .word gText_Records_Separator
    .incbin "baserom_jp.gba", 0x76AB8, 0x76EE0 - 0x76AB8
    .word gText_Records_Other
    .incbin "baserom_jp.gba", 0x76EE4, 0x76EEC - 0x76EE4
    .word gText_Records_MiniGameRecords
    .incbin "baserom_jp.gba", 0x76EF0, 0x77230 - 0x76EF0
    .word gText_Records_Harvest
    .incbin "baserom_jp.gba", 0x77234, 0x77358 - 0x77234
    .word gText_Records_AnimalHusbandry
    .incbin "baserom_jp.gba", 0x7735C, 0x77480 - 0x7735C
    .word gText_Records_Watering
    .incbin "baserom_jp.gba", 0x77484, 0x775A8 - 0x77484
    .word gText_Records_Frisbee
    .incbin "baserom_jp.gba", 0x775AC, 0x776CC - 0x775AC
    .word gText_Records_Points
    .incbin "baserom_jp.gba", 0x776D0, 0x777F0 - 0x776D0
    .word gText_Records_MeterUnit
    .incbin "baserom_jp.gba", 0x777F4, 0x77918 - 0x777F4
    .word gText_Records_CentimeterUnit
    .incbin "baserom_jp.gba", 0x7791C, 0x77A3C - 0x7791C
    .word gText_Records_SecondsUnit
    .incbin "baserom_jp.gba", 0x77A40, 0x77E08 - 0x77A40
    .word gActorIndexedResourceArchive
    .word gCommonIndexedResourceArchive
    .word gRecordsScreenMinigameTaskResources
    .incbin "baserom_jp.gba", 0x77E14, 0x77E18 - 0x77E14
    .word gAnimalFestivalIcon09Tiles
    .word gAnimalFestivalIcon09Palette
    .incbin "baserom_jp.gba", 0x77E20, 0x77E24 - 0x77E20
    .word gText_Records_IncomeExpenses
    .incbin "baserom_jp.gba", 0x77E28, 0x77F60 - 0x77E28
    .word gText_Records_HighestAmount
    .incbin "baserom_jp.gba", 0x77F64, 0x78090 - 0x77F64
    .word gText_Records_Earned
    .incbin "baserom_jp.gba", 0x78094, 0x781C0 - 0x78094
    .word gText_Records_Used
    .incbin "baserom_jp.gba", 0x781C4, 0x782EC - 0x781C4
    .word gText_Records_GoldUnit
    .incbin "baserom_jp.gba", 0x782F0, 0x786C0 - 0x782F0
    .word gText_Records_LongestLivingAnimal
    .incbin "baserom_jp.gba", 0x786C4, 0x787EC - 0x786C4
    .word gText_Records_Chicken
    .incbin "baserom_jp.gba", 0x787F0, 0x78918 - 0x787F0
    .word gText_Records_Cow
    .incbin "baserom_jp.gba", 0x7891C, 0x78A44 - 0x7891C
    .word gText_Records_Sheep
    .incbin "baserom_jp.gba", 0x78A48, 0x78B70 - 0x78A48
    .word gText_Records_YearsUnit
    .incbin "baserom_jp.gba", 0x78B74, 0x78CA0 - 0x78B74
    .word gText_Records_MonthsUnit
    .incbin "baserom_jp.gba", 0x78CA4, 0x78DCC - 0x78CA4
    .word gText_Records_DaysUnit
    .incbin "baserom_jp.gba", 0x78DD0, 0x78FCC - 0x78DD0
    .word gAdultChickenIconTiles
    .word gAdultChickenIconPalette
    .incbin "baserom_jp.gba", 0x78FD4, 0x791C4 - 0x78FD4
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .incbin "baserom_jp.gba", 0x791CC, 0x793BC - 0x791CC
    .word gAdultSheepIconTiles
    .word gAdultSheepIconPalette
    .incbin "baserom_jp.gba", 0x793C4, 0x79540 - 0x793C4
    .word gText_Records_MineDepth
    .incbin "baserom_jp.gba", 0x79544, 0x79670 - 0x79544
    .word gText_Records_BelowGround
    .incbin "baserom_jp.gba", 0x79674, 0x7979C - 0x79674
    .word gText_Records_FloorUnit
    .incbin "baserom_jp.gba", 0x797A0, 0x7995C - 0x797A0
    .word gText_Records_MolesWhacked
    .incbin "baserom_jp.gba", 0x79960, 0x79A88 - 0x79960
    .word gText_Records_FishUnit
    .incbin "baserom_jp.gba", 0x79A8C, 0x7A0F4 - 0x79A8C
    .word gRecordsScreenMinigameTaskResources
    .incbin "baserom_jp.gba", 0x7A0F8, 0x7ABAC - 0x7A0F8
    .word gUiNavigationArrowArchive
    .incbin "baserom_jp.gba", 0x7ABB0, 0x7ABC4 - 0x7ABB0
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0x7ABCC, 0x7ABE4 - 0x7ABCC
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0x7ABE8, 0x7ABF0 - 0x7ABE8
    .word gScrollMenuDigitGlyphs
    .incbin "baserom_jp.gba", 0x7ABF4, 0x7BEB0 - 0x7ABF4
    .word gStaffCreditsLines
    .incbin "baserom_jp.gba", 0x7BEB4, 0x7C310 - 0x7BEB4
    .word gSharedSceneBackgroundTiles
    .incbin "baserom_jp.gba", 0x7C314, 0x7C318 - 0x7C314
    .word gSharedSceneBackgroundPalette
    .word gSharedSceneBackgroundLayer1Tilemap
    .incbin "baserom_jp.gba", 0x7C320, 0x7C8BC - 0x7C320
    .word gTownMapNonWinterTiles
    .word gTownMapWinterTiles
    .word gTownMapNonWinterPalette
    .word gTownMapWinterPalette
    .incbin "baserom_jp.gba", 0x7C8CC, 0x7C8D0 - 0x7C8CC
    .word gTownMapNonWinterBaseTilemap
    .word gTownMapWinterBaseTilemap
    .word gTownMapNonWinterOverlayTilemap
    .word gTownMapWinterOverlayTilemap
    .word gTownMapSpringTilemapPatch
    .incbin "baserom_jp.gba", 0x7C8E4, 0x7C938 - 0x7C8E4
    .word gTownMapFallTilemapPatch
    .word gTownMapSummerTilemapPatch
    .word gTownMapMountainCottageWinterTilemap
    .incbin "baserom_jp.gba", 0x7C944, 0x7C970 - 0x7C944
    .word gTownMapMountainCottageTilemap
    .word gTownMapTownCottageWinterTilemap
    .incbin "baserom_jp.gba", 0x7C978, 0x7C9A4 - 0x7C978
    .word gTownMapTownCottageTilemap
    .word gTownMapSeasideCottageWinterTilemap
    .incbin "baserom_jp.gba", 0x7C9AC, 0x7C9C4 - 0x7C9AC
    .word gTownMapSeasideCottageTilemap
    .incbin "baserom_jp.gba", 0x7C9C8, 0x7CAE4 - 0x7C9C8
    .word gTownMapHotspots
    .incbin "baserom_jp.gba", 0x7CAE8, 0x7CB0C - 0x7CAE8
    .word gTownMapHotspots + 40
    .incbin "baserom_jp.gba", 0x7CB10, 0x7CB34 - 0x7CB10
    .word gTownMapHotspots + 20
    .incbin "baserom_jp.gba", 0x7CB38, 0x7CB90 - 0x7CB38
    .word gTownMapHotspots
    .incbin "baserom_jp.gba", 0x7CB94, 0x7CC18 - 0x7CB94
    .word gText_TownMap_Empty
    .incbin "baserom_jp.gba", 0x7CC1C, 0x7CC4C - 0x7CC1C
    .word gText_TownMap_LibraryOpeningHours
    .incbin "baserom_jp.gba", 0x7CC50, 0x7CC5C - 0x7CC50
    .word gTownMapHotspots
    .incbin "baserom_jp.gba", 0x7CC60, 0x7CC68 - 0x7CC60
    .word gTownMapHotspots
    .incbin "baserom_jp.gba", 0x7CC6C, 0x7CC88 - 0x7CC6C
    .word gText_TownMap_KaiSeasideLodgeDescription_2
    .incbin "baserom_jp.gba", 0x7CC8C, 0x7CCA0 - 0x7CC8C
    .word gTownMapHotspots
    .incbin "baserom_jp.gba", 0x7CCA4, 0x7CCC0 - 0x7CCA4
    .word gText_TownMap_MineralBeachDescription_2
    .incbin "baserom_jp.gba", 0x7CCC4, 0x7CCD8 - 0x7CCC4
    .word gTownMapHotspots
    .incbin "baserom_jp.gba", 0x7CCDC, 0x7CCF0 - 0x7CCDC
    .word gTownMapHotspots
    .incbin "baserom_jp.gba", 0x7CCF4, 0x7CD34 - 0x7CCF4
    .word gTownMapHotspots
    .word gText_TownMap_Empty
    .incbin "baserom_jp.gba", 0x7CD3C, 0x7CE04 - 0x7CD3C
    .word gTownMapAreaLookup
    .incbin "baserom_jp.gba", 0x7CE08, 0x7CE20 - 0x7CE08
    .word gTownMapAreaLookupFallback_03ATo139
    .incbin "baserom_jp.gba", 0x7CE24, 0x7CE74 - 0x7CE24
    .word gTownMapAreaLookupFallback_13ATo239
    .incbin "baserom_jp.gba", 0x7CE78, 0x7D478 - 0x7CE78
    .word gUiHandCursorArchive
    .word gFarmStatusMapIndexedResourceArchive
    .word gTownMapResourceIds
    .word gText_TownMap_PlayerFarmNameSuffix
    .word gText_TownMap_PlayerFarmDescription
    .word gText_TownMap_PlayerFarmLabel
    .incbin "baserom_jp.gba", 0x7D490, 0x7D684 - 0x7D490
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0x7D68C, 0x7D774 - 0x7D68C
    .word gTownMapHotspots
    .incbin "baserom_jp.gba", 0x7D778, 0x7DA8C - 0x7D778
    .word gUiNavigationArrowArchive
    .incbin "baserom_jp.gba", 0x7DA90, 0x7DA94 - 0x7DA90
    .word gUiHandCursorArchive
    .incbin "baserom_jp.gba", 0x7DA98, 0x7E4B0 - 0x7DA98
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0x7E4B8, 0x7E4BC - 0x7E4B8
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0x7E4C0, 0x7E634 - 0x7E4C0
    .word gReferencePageInitialEntryIds
    .incbin "baserom_jp.gba", 0x7E638, 0x7E844 - 0x7E638
    .word gText_ReferencePage_Menu
    .incbin "baserom_jp.gba", 0x7E848, 0x7FC30 - 0x7E848
    .word gText_PoultryShop_PageBreak
    .incbin "baserom_jp.gba", 0x7FC34, 0x7FD58 - 0x7FC34
    .word gPoultryShopCatalog
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x7FD60, 0x8000C - 0x7FD60
    .word gAdultChickenIconTiles
    .word gAdultChickenIconPalette
    .word gAnimalFestivalIcon01Tiles
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_jp.gba", 0x8001C, 0x80160 - 0x8001C
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_jp.gba", 0x80164, 0x80268 - 0x80164
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_jp.gba", 0x8026C, 0x80440 - 0x8026C
    .word gPoultryShopCatalog
    .incbin "baserom_jp.gba", 0x80444, 0x80448 - 0x80444
    .word gText_PoultryShop_Empty
    .incbin "baserom_jp.gba", 0x8044C, 0x80500 - 0x8044C
    .word gText_PoultryShop_StatusSick
    .incbin "baserom_jp.gba", 0x80504, 0x8054C - 0x80504
    .word gText_PoultryShop_StatusUnhappy
    .incbin "baserom_jp.gba", 0x80550, 0x80660 - 0x80550
    .word gText_PoultryShop_StatusHealthy
    .word gText_PoultryShop_StatusSpacer
    .word gText_PoultryShop_Age
    .incbin "baserom_jp.gba", 0x8066C, 0x80714 - 0x8066C
    .word gText_PoultryShop_Spring
    .incbin "baserom_jp.gba", 0x80718, 0x80724 - 0x80718
    .word gText_PoultryShop_Summer
    .incbin "baserom_jp.gba", 0x80728, 0x80734 - 0x80728
    .word gText_PoultryShop_Autumn
    .incbin "baserom_jp.gba", 0x80738, 0x80928 - 0x80738
    .word gText_PoultryShop_Winter
    .word gText_PoultryShop_StatusSpacer
    .word gText_PoultryShop_DailySellingPrice
    .incbin "baserom_jp.gba", 0x80934, 0x80938 - 0x80934
    .word gText_PoultryShop_Currency
    .incbin "baserom_jp.gba", 0x8093C, 0x80AF4 - 0x8093C
    .word gPoultryShopCatalog
    .incbin "baserom_jp.gba", 0x80AF8, 0x80D60 - 0x80AF8
    .word gPoultryShopCatalog
    .incbin "baserom_jp.gba", 0x80D64, 0x80D9C - 0x80D64
    .word gText_PoultryShop_InsufficientGold
    .incbin "baserom_jp.gba", 0x80DA0, 0x80DC8 - 0x80DA0
    .word gText_PoultryShop_FeedBinFull
    .incbin "baserom_jp.gba", 0x80DCC, 0x80F40 - 0x80DCC
    .word gText_PoultryShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_jp.gba", 0x80F4C, 0x80F84 - 0x80F4C
    .word gText_PoultryShop_InsufficientGold
    .incbin "baserom_jp.gba", 0x80F88, 0x81024 - 0x80F88
    .word gText_PoultryShop_InventoryFull
    .incbin "baserom_jp.gba", 0x81028, 0x811F0 - 0x81028
    .word gText_PoultryShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_jp.gba", 0x811FC, 0x81238 - 0x811FC
    .word gText_PoultryShop_InsufficientGold
    .incbin "baserom_jp.gba", 0x8123C, 0x81298 - 0x8123C
    .word gText_PoultryShop_CoopFull
    .incbin "baserom_jp.gba", 0x8129C, 0x812BC - 0x8129C
    .word gText_PoultryShop_NameChickenPrompt
    .incbin "baserom_jp.gba", 0x812C0, 0x81340 - 0x812C0
    .word gText_PoultryShop_NoChickensToSell
    .incbin "baserom_jp.gba", 0x81344, 0x81468 - 0x81344
    .word gText_PoultryShop_NotInterested
    .incbin "baserom_jp.gba", 0x8146C, 0x8148C - 0x8146C
    .word gText_PoultryShop_PurchaseDeclined
    .incbin "baserom_jp.gba", 0x81490, 0x8158C - 0x81490
    .word gText_PoultryShop_PricePromptSuffix
    .word gText_PoultryShop_Yes
    .word gText_PoultryShop_No
    .incbin "baserom_jp.gba", 0x81598, 0x81660 - 0x81598
    .word gPoultryShopCatalog
    .incbin "baserom_jp.gba", 0x81664, 0x8168C - 0x81664
    .word gText_PoultryShop_FeedPurchaseComplete
    .incbin "baserom_jp.gba", 0x81690, 0x8175C - 0x81690
    .word gText_PoultryShop_PurchaseDeliveryPartial
    .incbin "baserom_jp.gba", 0x81760, 0x8176C - 0x81760
    .word gText_PoultryShop_MedicinePurchaseComplete
    .incbin "baserom_jp.gba", 0x81770, 0x81794 - 0x81770
    .word gText_PoultryShop_PurchaseComplete
    .incbin "baserom_jp.gba", 0x81798, 0x818B8 - 0x81798
    .word gPoultryShopCatalog
    .incbin "baserom_jp.gba", 0x818BC, 0x818C4 - 0x818BC
    .word gText_PoultryShop_Empty
    .incbin "baserom_jp.gba", 0x818C8, 0x818FC - 0x818C8
    .word gText_PoultryShop_ChickenPurchaseComplete
    .incbin "baserom_jp.gba", 0x81900, 0x8192C - 0x81900
    .word gText_PoultryShop_PurchaseMorePrompt
    .incbin "baserom_jp.gba", 0x81930, 0x819C8 - 0x81930
    .word gText_PoultryShop_PurchaseMorePrompt
    .incbin "baserom_jp.gba", 0x819CC, 0x81A54 - 0x819CC
    .word gText_PoultryShop_ChickenSold
    .incbin "baserom_jp.gba", 0x81A58, 0x81CA0 - 0x81A58
    .word gSupermarketCropSeedCatalog
    .incbin "baserom_jp.gba", 0x81CA4, 0x821A8 - 0x81CA4
    .word gCommonIndexedResourceArchive
    .word gSupermarketCropSeedCatalog
    .incbin "baserom_jp.gba", 0x821B0, 0x82244 - 0x821B0
    .word gSupermarketCropSeedCatalog
    .incbin "baserom_jp.gba", 0x82248, 0x82330 - 0x82248
    .word gText_Supermarket_EquipmentCapacityFull
    .incbin "baserom_jp.gba", 0x82334, 0x8248C - 0x82334
    .word gText_Supermarket_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_jp.gba", 0x82498, 0x824B8 - 0x82498
    .word gText_Supermarket_InsufficientGold
    .incbin "baserom_jp.gba", 0x824BC, 0x824F0 - 0x824BC
    .word gText_Supermarket_ThankYou
    .incbin "baserom_jp.gba", 0x824F4, 0x82528 - 0x824F4
    .word gText_Supermarket_PurchaseConfirmation
    .incbin "baserom_jp.gba", 0x8252C, 0x8255C - 0x8252C
    .word gText_Supermarket_PurchaseMorePrompt
    .incbin "baserom_jp.gba", 0x82560, 0x82628 - 0x82560
    .word gSupermarketCropSeedCatalog
    .incbin "baserom_jp.gba", 0x8262C, 0x826D0 - 0x8262C
    .word gText_Supermarket_EquipmentDelivery
    .incbin "baserom_jp.gba", 0x826D4, 0x826E0 - 0x826D4
    .word gText_Supermarket_DeliveryPartial
    .incbin "baserom_jp.gba", 0x826E4, 0x8270C - 0x826E4
    .word gText_Supermarket_ThankYou
    .incbin "baserom_jp.gba", 0x82710, 0x828C4 - 0x82710
    .word gSupermarketFoodCatalog
    .incbin "baserom_jp.gba", 0x828C8, 0x82C7C - 0x828C8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x82C80, 0x82C84 - 0x82C80
    .word gSupermarketFoodCatalog
    .incbin "baserom_jp.gba", 0x82C88, 0x82C9C - 0x82C88
    .word gText_Supermarket_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_jp.gba", 0x82CA8, 0x82DB0 - 0x82CA8
    .word gText_Supermarket_ThankYou
    .incbin "baserom_jp.gba", 0x82DB4, 0x82DD8 - 0x82DB4
    .word gText_Supermarket_FoodDelivery
    .incbin "baserom_jp.gba", 0x82DDC, 0x82DFC - 0x82DDC
    .word gText_Supermarket_FoodDelivery_2
    .incbin "baserom_jp.gba", 0x82E00, 0x82E30 - 0x82E00
    .word gText_Supermarket_FoodPurchaseConfirmation
    .incbin "baserom_jp.gba", 0x82E34, 0x82FD0 - 0x82E34
    .word gClinicCatalog
    .incbin "baserom_jp.gba", 0x82FD4, 0x832BC - 0x82FD4
    .word gCommonIndexedResourceArchive
    .word gClinicCatalog
    .incbin "baserom_jp.gba", 0x832C4, 0x83440 - 0x832C4
    .word gClinicCatalog
    .incbin "baserom_jp.gba", 0x83444, 0x83450 - 0x83444
    .word gText_Clinic_InventoryFull
    .incbin "baserom_jp.gba", 0x83454, 0x835A8 - 0x83454
    .word gText_Clinic_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_jp.gba", 0x835B4, 0x835D4 - 0x835B4
    .word gText_Clinic_InsufficientGold
    .incbin "baserom_jp.gba", 0x835D8, 0x83600 - 0x835D8
    .word gText_Clinic_NoAdditionalPurchase
    .incbin "baserom_jp.gba", 0x83604, 0x83638 - 0x83604
    .word gText_Clinic_NoPurchaseRestAdvice
    .incbin "baserom_jp.gba", 0x8363C, 0x8366C - 0x8363C
    .word gText_Clinic_PurchaseMorePrompt
    .incbin "baserom_jp.gba", 0x83670, 0x83774 - 0x83670
    .word gClinicCatalog
    .incbin "baserom_jp.gba", 0x83778, 0x83784 - 0x83778
    .word gText_Clinic_Delivery
    .incbin "baserom_jp.gba", 0x83788, 0x837A0 - 0x83788
    .word gText_Clinic_DeliveryPartial
    .incbin "baserom_jp.gba", 0x837A4, 0x837CC - 0x837A4
    .word gText_Clinic_PurchaseComplete
    .incbin "baserom_jp.gba", 0x837D0, 0x839E4 - 0x837D0
    .word gInnShopMenu
    .incbin "baserom_jp.gba", 0x839E8, 0x83C10 - 0x839E8
    .word gCommonIndexedResourceArchive
    .word gInnShopMenu
    .incbin "baserom_jp.gba", 0x83C18, 0x83E40 - 0x83C18
    .word gInnShopMenu
    .incbin "baserom_jp.gba", 0x83E44, 0x83EB0 - 0x83E44
    .word gText_InnShop_InsufficientGold
    .incbin "baserom_jp.gba", 0x83EB4, 0x83EEC - 0x83EB4
    .word gText_InnShop_NoOrder
    .incbin "baserom_jp.gba", 0x83EF0, 0x83F80 - 0x83EF0
    .word gInnShopMenu
    .incbin "baserom_jp.gba", 0x83F84, 0x83F88 - 0x83F84
    .word gText_InnShop_OrderComplete
    .incbin "baserom_jp.gba", 0x83F8C, 0x84124 - 0x83F8C
    .word gWonShopCatalog
    .incbin "baserom_jp.gba", 0x84128, 0x84150 - 0x84128
    .word gWonShopCatalog
    .incbin "baserom_jp.gba", 0x84154, 0x84250 - 0x84154
    .word gCommonIndexedResourceArchive
    .word gWonShopCatalog
    .incbin "baserom_jp.gba", 0x84258, 0x84724 - 0x84258
    .word gWonShopCatalog
    .incbin "baserom_jp.gba", 0x84728, 0x847F8 - 0x84728
    .word gText_WonShop_ToolCapacityFull
    .incbin "baserom_jp.gba", 0x847FC, 0x849F8 - 0x847FC
    .word gText_WonShop_ItemCapacityFull
    .incbin "baserom_jp.gba", 0x849FC, 0x84A08 - 0x849FC
    .word gText_WonShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_jp.gba", 0x84A14, 0x84AA8 - 0x84A14
    .word gText_WonShop_Delivery
    .incbin "baserom_jp.gba", 0x84AAC, 0x84AB8 - 0x84AAC
    .word gText_WonShop_DeliveryMultiple
    .incbin "baserom_jp.gba", 0x84ABC, 0x84B90 - 0x84ABC
    .word gText_WonShop_PurchaseComplete
    .incbin "baserom_jp.gba", 0x84B94, 0x84BC4 - 0x84B94
    .word gText_WonShop_InsufficientGold
    .incbin "baserom_jp.gba", 0x84BC8, 0x84BFC - 0x84BC8
    .word gText_WonShop_PurchaseMorePrompt
    .incbin "baserom_jp.gba", 0x84C00, 0x84C34 - 0x84C00
    .word gText_WonShop_NoPurchase
    .incbin "baserom_jp.gba", 0x84C38, 0x84C68 - 0x84C38
    .word gText_WonShop_NoAdditionalPurchase
    .incbin "baserom_jp.gba", 0x84C6C, 0x84D28 - 0x84C6C
    .word gWonShopCatalog
    .incbin "baserom_jp.gba", 0x84D2C, 0x84DCC - 0x84D2C
    .word gText_WonShop_Delivery_2
    .incbin "baserom_jp.gba", 0x84DD0, 0x84DDC - 0x84DD0
    .word gText_WonShop_DeliveryMultiple_2
    .incbin "baserom_jp.gba", 0x84DE0, 0x84E08 - 0x84DE0
    .word gText_WonShop_PurchaseComplete
    .incbin "baserom_jp.gba", 0x84E0C, 0x85234 - 0x84E0C
    .word gCommonIndexedResourceArchive
    .word gWineryShopCatalog
    .incbin "baserom_jp.gba", 0x8523C, 0x85354 - 0x8523C
    .word gWineryShopCatalog
    .incbin "baserom_jp.gba", 0x85358, 0x85368 - 0x85358
    .word gText_WineryShop_InventoryFull
    .incbin "baserom_jp.gba", 0x8536C, 0x85540 - 0x8536C
    .word gText_WineryShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_jp.gba", 0x8554C, 0x85570 - 0x8554C
    .word gText_WineryShop_InsufficientGold
    .incbin "baserom_jp.gba", 0x85574, 0x8559C - 0x85574
    .word gText_WineryShop_ReturnCustomer
    .incbin "baserom_jp.gba", 0x855A0, 0x855D0 - 0x855A0
    .word gText_WineryShop_NoPurchase
    .incbin "baserom_jp.gba", 0x855D4, 0x856D4 - 0x855D4
    .word gWineryShopCatalog
    .incbin "baserom_jp.gba", 0x856D8, 0x856E4 - 0x856D8
    .word gText_WineryShop_Delivery
    .incbin "baserom_jp.gba", 0x856E8, 0x856F4 - 0x856E8
    .word gText_WineryShop_Delivery_2
    .incbin "baserom_jp.gba", 0x856F8, 0x85720 - 0x856F8
    .word gText_WineryShop_PurchaseComplete
    .incbin "baserom_jp.gba", 0x85724, 0x85798 - 0x85724
    .word gText_WineryShop_PurchaseMorePrompt
    .incbin "baserom_jp.gba", 0x8579C, 0x85A40 - 0x8579C
    .word gCommonIndexedResourceArchive
    .word gSpecialMerchantShopCatalog
    .incbin "baserom_jp.gba", 0x85A48, 0x85B78 - 0x85A48
    .word gSpecialMerchantRecordPlayerArchive
    .incbin "baserom_jp.gba", 0x85B7C, 0x85BAC - 0x85B7C
    .word gSpecialMerchantShopCatalog
    .incbin "baserom_jp.gba", 0x85BB0, 0x85BC0 - 0x85BB0
    .word gText_SpecialMerchantShop_RecordPlayerDescription
    .incbin "baserom_jp.gba", 0x85BC4, 0x85E18 - 0x85BC4
    .word gSpecialMerchantShopCatalog
    .incbin "baserom_jp.gba", 0x85E1C, 0x85E20 - 0x85E1C
    .word gText_SpecialMerchantShop_InsufficientGold
    .incbin "baserom_jp.gba", 0x85E24, 0x85EBC - 0x85E24
    .word gText_SpecialMerchantShop_InventoryFull
    .incbin "baserom_jp.gba", 0x85EC0, 0x8608C - 0x85EC0
    .word gText_SpecialMerchantShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_jp.gba", 0x86098, 0x86110 - 0x86098
    .word gText_SpecialMerchantShop_InventoryFull
    .incbin "baserom_jp.gba", 0x86114, 0x86148 - 0x86114
    .word gText_SpecialMerchantShop_PurchaseComplete
    .incbin "baserom_jp.gba", 0x8614C, 0x8617C - 0x8614C
    .word gText_SpecialMerchantShop_PurchaseComplete
    .incbin "baserom_jp.gba", 0x86180, 0x8620C - 0x86180
    .word gSpecialMerchantShopCatalog
    .incbin "baserom_jp.gba", 0x86210, 0x86214 - 0x86210
    .word gText_SpecialMerchantShop_RecordPlayerDelivery
    .incbin "baserom_jp.gba", 0x86218, 0x86278 - 0x86218
    .word gText_SpecialMerchantShop_PurchaseCompleteShort
    .incbin "baserom_jp.gba", 0x8627C, 0x862C0 - 0x8627C
    .word gText_SpecialMerchantShop_ArticleDelivery
    .incbin "baserom_jp.gba", 0x862C4, 0x862E8 - 0x862C4
    .word gText_SpecialMerchantShop_PurchaseMorePrompt
    .incbin "baserom_jp.gba", 0x862EC, 0x863CC - 0x862EC
    .word gSpecialMerchantShopCatalog
    .incbin "baserom_jp.gba", 0x863D0, 0x863DC - 0x863D0
    .word gText_SpecialMerchantShop_ArticleDelivery
    .incbin "baserom_jp.gba", 0x863E0, 0x86408 - 0x863E0
    .word gText_SpecialMerchantShop_PurchaseCompleteShort
    .incbin "baserom_jp.gba", 0x8640C, 0x8660C - 0x8640C
    .word gBeachCafeShopMenu
    .incbin "baserom_jp.gba", 0x86610, 0x867B0 - 0x86610
    .word gCommonIndexedResourceArchive
    .word gBeachCafeShopMenu
    .incbin "baserom_jp.gba", 0x867B8, 0x869E0 - 0x867B8
    .word gBeachCafeShopMenu
    .incbin "baserom_jp.gba", 0x869E4, 0x86A50 - 0x869E4
    .word gText_BeachCafeShop_InsufficientGold
    .incbin "baserom_jp.gba", 0x86A54, 0x86A8C - 0x86A54
    .word gText_BeachCafeShop_NoOrder
    .incbin "baserom_jp.gba", 0x86A90, 0x86B2C - 0x86A90
    .word gBeachCafeShopMenu
    .incbin "baserom_jp.gba", 0x86B30, 0x86B38 - 0x86B30
    .word gText_BeachCafeShop_OrderComplete
    .incbin "baserom_jp.gba", 0x86B3C, 0x86EE4 - 0x86B3C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x86EE8, 0x871D8 - 0x86EE8
    .word gBlacksmithCatalog
    .incbin "baserom_jp.gba", 0x871DC, 0x8740C - 0x871DC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x87410, 0x87434 - 0x87410
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x87438, 0x87484 - 0x87438
    .word gBlacksmithMayonnaiseMakerArchive
    .word gBlacksmithCheeseMakerArchive
    .word gBlacksmithYarnMakerArchive
    .incbin "baserom_jp.gba", 0x87490, 0x875C0 - 0x87490
    .word gText_Blacksmith_InsufficientGoldAdamantite
    .incbin "baserom_jp.gba", 0x875C4, 0x875E0 - 0x875C4
    .word gText_Blacksmith_InsufficientGoldOrichalc
    .incbin "baserom_jp.gba", 0x875E4, 0x87618 - 0x875E4
    .word gText_Blacksmith_MakerFiveDays
    .incbin "baserom_jp.gba", 0x8761C, 0x87650 - 0x8761C
    .word gText_Blacksmith_MakerOneDay
    .incbin "baserom_jp.gba", 0x87654, 0x87668 - 0x87654
    .word gText_Blacksmith_InsufficientOreAdamantite
    .incbin "baserom_jp.gba", 0x8766C, 0x87694 - 0x8766C
    .word gText_Blacksmith_InsufficientOreOrichalc
    .incbin "baserom_jp.gba", 0x87698, 0x876C8 - 0x87698
    .word gBlacksmithCatalog
    .incbin "baserom_jp.gba", 0x876CC, 0x87AC4 - 0x876CC
    .word gBlacksmithCatalog
    .incbin "baserom_jp.gba", 0x87AC8, 0x87B14 - 0x87AC8
    .word gText_Blacksmith_SelectToolAndOre
    .incbin "baserom_jp.gba", 0x87B18, 0x87B54 - 0x87B18
    .word gText_Blacksmith_InsufficientGold
    .incbin "baserom_jp.gba", 0x87B58, 0x87BB4 - 0x87B58
    .word gText_Blacksmith_EquipmentFull
    .incbin "baserom_jp.gba", 0x87BB8, 0x87C04 - 0x87BB8
    .word gText_Blacksmith_NeedAnythingElse
    .incbin "baserom_jp.gba", 0x87C08, 0x87C3C - 0x87C08
    .word gText_Blacksmith_NothingElse
    .incbin "baserom_jp.gba", 0x87C40, 0x87CBC - 0x87C40
    .word gBlacksmithCatalog
    .incbin "baserom_jp.gba", 0x87CC0, 0x87CF8 - 0x87CC0
    .word gText_Blacksmith_PurchaseComplete
    .incbin "baserom_jp.gba", 0x87CFC, 0x87D78 - 0x87CFC
    .word gText_Blacksmith_Delivery
    .incbin "baserom_jp.gba", 0x87D7C, 0x87DA8 - 0x87D7C
    .word gText_Blacksmith_PurchaseMore
    .incbin "baserom_jp.gba", 0x87DAC, 0x87DCC - 0x87DAC
    .word gText_Blacksmith_PurchaseMore
    .incbin "baserom_jp.gba", 0x87DD0, 0x87E3C - 0x87DD0
    .word gText_Blacksmith_MakeIt
    .word gText_Blacksmith_DontMakeIt
    .incbin "baserom_jp.gba", 0x87E44, 0x87EA0 - 0x87E44
    .word gText_Blacksmith_StartWork
    .incbin "baserom_jp.gba", 0x87EA4, 0x87FB8 - 0x87EA4
    .word gText_Blacksmith_CannotChangeMind
    .incbin "baserom_jp.gba", 0x87FBC, 0x88078 - 0x87FBC
    .word gText_Blacksmith_NoToolToUpgrade
    .incbin "baserom_jp.gba", 0x8807C, 0x88208 - 0x8807C
    .word gText_Blacksmith_NoOreToUpgrade
    .incbin "baserom_jp.gba", 0x8820C, 0x8848C - 0x8820C
    .word gText_Blacksmith_StartWork
    .incbin "baserom_jp.gba", 0x88490, 0x886F0 - 0x88490
    .word gText_Carpenter_InitialPageBreak
    .incbin "baserom_jp.gba", 0x886F4, 0x88A14 - 0x886F4
    .word gCommonIndexedResourceArchive
    .word gCarpenterCatalog
    .incbin "baserom_jp.gba", 0x88A1C, 0x88BF8 - 0x88A1C
    .word gText_Carpenter_RebuildRequirements
    .word gCarpenterCatalog
    .incbin "baserom_jp.gba", 0x88C00, 0x88DBC - 0x88C00
    .word gCarpenterCatalog
    .incbin "baserom_jp.gba", 0x88DC0, 0x89034 - 0x88DC0
    .word gCarpenterCatalog
    .incbin "baserom_jp.gba", 0x89038, 0x890A4 - 0x89038
    .word gText_Carpenter_InsufficientGold
    .incbin "baserom_jp.gba", 0x890A8, 0x890C4 - 0x890A8
    .word gText_Carpenter_LumberBinFull
    .incbin "baserom_jp.gba", 0x890C8, 0x8914C - 0x890C8
    .word gText_Carpenter_LumberHeader
    .incbin "baserom_jp.gba", 0x89150, 0x89170 - 0x89150
    .word gText_Carpenter_InsufficientGold
    .incbin "baserom_jp.gba", 0x89174, 0x891EC - 0x89174
    .word gText_Carpenter_EquipmentFull
    .incbin "baserom_jp.gba", 0x891F0, 0x89378 - 0x891F0
    .word gText_Carpenter_GoldenLumberHeader
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_jp.gba", 0x89384, 0x893B4 - 0x89384
    .word gText_Carpenter_CannotAcceptAnotherJob
    .incbin "baserom_jp.gba", 0x893B8, 0x893F0 - 0x893B8
    .word gText_Carpenter_InsufficientGold
    .incbin "baserom_jp.gba", 0x893F4, 0x89420 - 0x893F4
    .word gText_Carpenter_InsufficientLumber
    .incbin "baserom_jp.gba", 0x89424, 0x89448 - 0x89424
    .word gText_Carpenter_ThreeDayConfirmation
    .incbin "baserom_jp.gba", 0x8944C, 0x8947C - 0x8944C
    .word gText_Carpenter_CannotAcceptAnotherJob
    .incbin "baserom_jp.gba", 0x89480, 0x89570 - 0x89480
    .word gText_Carpenter_CannotAcceptAnotherJob
    .incbin "baserom_jp.gba", 0x89574, 0x8966C - 0x89574
    .word gText_Carpenter_CannotAcceptAnotherJob
    .incbin "baserom_jp.gba", 0x89670, 0x89760 - 0x89670
    .word gText_Carpenter_NeedAnythingElse
    .incbin "baserom_jp.gba", 0x89764, 0x89788 - 0x89764
    .word gText_Carpenter_AreYouSureNow
    .incbin "baserom_jp.gba", 0x8978C, 0x898C0 - 0x8978C
    .word gText_Carpenter_SameCurrentShape
    .incbin "baserom_jp.gba", 0x898C4, 0x8991C - 0x898C4
    .word gCarpenterCatalog
    .incbin "baserom_jp.gba", 0x89920, 0x89924 - 0x89920
    .word gText_Carpenter_InsufficientGold
    .incbin "baserom_jp.gba", 0x89928, 0x89958 - 0x89928
    .word gText_Carpenter_InsufficientLumber
    .incbin "baserom_jp.gba", 0x8995C, 0x8997C - 0x8995C
    .word gText_Carpenter_ThreeDayConfirmation
    .incbin "baserom_jp.gba", 0x89980, 0x89A44 - 0x89980
    .word gCarpenterCatalog
    .incbin "baserom_jp.gba", 0x89A48, 0x89A5C - 0x89A48
    .word gText_Carpenter_StoreLumber
    .incbin "baserom_jp.gba", 0x89A60, 0x89AD0 - 0x89A60
    .word gText_Carpenter_DeliveryAll
    .incbin "baserom_jp.gba", 0x89AD4, 0x89AE0 - 0x89AD4
    .word gText_Carpenter_DeliverySome
    .incbin "baserom_jp.gba", 0x89AE4, 0x89B30 - 0x89AE4
    .word gText_Carpenter_PurchaseComplete
    .incbin "baserom_jp.gba", 0x89B34, 0x89C84 - 0x89B34
    .word gText_Carpenter_Build
    .word gText_Carpenter_DontBuild
    .incbin "baserom_jp.gba", 0x89C8C, 0x89CB0 - 0x89C8C
    .word gText_Carpenter_Upgrade
    .word gText_Carpenter_DontUpgrade
    .incbin "baserom_jp.gba", 0x89CB8, 0x89DA0 - 0x89CB8
    .word gCarpenterCatalog
    .incbin "baserom_jp.gba", 0x89DA4, 0x89DB0 - 0x89DA4
    .word gText_Carpenter_StartUpgradeTomorrow
    .incbin "baserom_jp.gba", 0x89DB4, 0x89DD4 - 0x89DB4
    .word gText_Carpenter_AreYouSureNow
    .incbin "baserom_jp.gba", 0x89DD8, 0x89E14 - 0x89DD8
    .word gText_Carpenter_Upgrade
    .word gText_Carpenter_DontUpgrade
    .incbin "baserom_jp.gba", 0x89E1C, 0x89EC4 - 0x89E1C
    .word gCarpenterCatalog
    .incbin "baserom_jp.gba", 0x89EC8, 0x89ED4 - 0x89EC8
    .word gText_Carpenter_StartUpgradeTomorrow
    .incbin "baserom_jp.gba", 0x89ED8, 0x89EF8 - 0x89ED8
    .word gText_Carpenter_AreYouSureNow
    .incbin "baserom_jp.gba", 0x89EFC, 0x89F28 - 0x89EFC
    .word gText_Carpenter_NeedAnythingMore
    .incbin "baserom_jp.gba", 0x89F2C, 0x8A0C4 - 0x89F2C
    .word gText_LivestockShop_PageBreak
    .incbin "baserom_jp.gba", 0x8A0C8, 0x8A1F4 - 0x8A0C8
    .word gLivestockShopCatalog
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8A1FC, 0x8A3A0 - 0x8A1FC
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .incbin "baserom_jp.gba", 0x8A3A8, 0x8A40C - 0x8A3A8
    .word gAdultSheepIconTiles
    .word gAdultSheepIconPalette
    .word gAnimalFestivalIcon01Tiles
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_jp.gba", 0x8A41C, 0x8A4B4 - 0x8A41C
    .word gAnimalFestivalIcon01Tiles
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_jp.gba", 0x8A4BC, 0x8A6B0 - 0x8A4BC
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_jp.gba", 0x8A6B4, 0x8A7C0 - 0x8A6B4
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_jp.gba", 0x8A7C4, 0x8A9E8 - 0x8A7C4
    .word gLivestockShopCatalog
    .incbin "baserom_jp.gba", 0x8A9EC, 0x8AB00 - 0x8A9EC
    .word gText_LivestockShop_Empty
    .word gText_LivestockShop_StatusSick
    .incbin "baserom_jp.gba", 0x8AB08, 0x8AB48 - 0x8AB08
    .word gText_LivestockShop_StatusUnhappy
    .incbin "baserom_jp.gba", 0x8AB4C, 0x8AC68 - 0x8AB4C
    .word gText_LivestockShop_StatusHealthy
    .incbin "baserom_jp.gba", 0x8AC6C, 0x8AC70 - 0x8AC6C
    .word gText_LivestockShop_StatusSpacer
    .word gText_LivestockShop_Age
    .incbin "baserom_jp.gba", 0x8AC78, 0x8AD24 - 0x8AC78
    .word gText_LivestockShop_Spring
    .incbin "baserom_jp.gba", 0x8AD28, 0x8AD3C - 0x8AD28
    .word gText_LivestockShop_Summer
    .incbin "baserom_jp.gba", 0x8AD40, 0x8AD54 - 0x8AD40
    .word gText_LivestockShop_Autumn
    .incbin "baserom_jp.gba", 0x8AD58, 0x8AECC - 0x8AD58
    .word gText_LivestockShop_Winter
    .word gText_LivestockShop_StatusSpacer
    .word gText_LivestockShop_DailySellingPrice
    .incbin "baserom_jp.gba", 0x8AED8, 0x8AF30 - 0x8AED8
    .word gText_LivestockShop_StatusSick
    .incbin "baserom_jp.gba", 0x8AF34, 0x8AF74 - 0x8AF34
    .word gText_LivestockShop_StatusUnhappy
    .incbin "baserom_jp.gba", 0x8AF78, 0x8B094 - 0x8AF78
    .word gText_LivestockShop_StatusHealthy
    .incbin "baserom_jp.gba", 0x8B098, 0x8B09C - 0x8B098
    .word gText_LivestockShop_StatusSpacer
    .word gText_LivestockShop_Age
    .incbin "baserom_jp.gba", 0x8B0A4, 0x8B150 - 0x8B0A4
    .word gText_LivestockShop_Spring
    .incbin "baserom_jp.gba", 0x8B154, 0x8B168 - 0x8B154
    .word gText_LivestockShop_Summer
    .incbin "baserom_jp.gba", 0x8B16C, 0x8B180 - 0x8B16C
    .word gText_LivestockShop_Autumn
    .incbin "baserom_jp.gba", 0x8B184, 0x8B378 - 0x8B184
    .word gText_LivestockShop_Winter
    .word gText_LivestockShop_StatusSpacer
    .word gText_LivestockShop_SecondaryDailySellingPrice
    .word gText_LivestockShop_Currency
    .incbin "baserom_jp.gba", 0x8B388, 0x8B728 - 0x8B388
    .word gLivestockShopCatalog
    .incbin "baserom_jp.gba", 0x8B72C, 0x8B9AC - 0x8B72C
    .word gLivestockShopCatalog
    .incbin "baserom_jp.gba", 0x8B9B0, 0x8B9F8 - 0x8B9B0
    .word gText_LivestockShop_InsufficientGold
    .incbin "baserom_jp.gba", 0x8B9FC, 0x8BA24 - 0x8B9FC
    .word gText_LivestockShop_FeedBinFull
    .incbin "baserom_jp.gba", 0x8BA28, 0x8BB40 - 0x8BA28
    .word gText_LivestockShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .incbin "baserom_jp.gba", 0x8BB48, 0x8BB80 - 0x8BB48
    .word gText_LivestockShop_InsufficientGold
    .incbin "baserom_jp.gba", 0x8BB84, 0x8BC3C - 0x8BB84
    .word gText_LivestockShop_InventoryFull
    .incbin "baserom_jp.gba", 0x8BC40, 0x8BE08 - 0x8BC40
    .word gText_LivestockShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_jp.gba", 0x8BE14, 0x8BE64 - 0x8BE14
    .word gText_LivestockShop_InsufficientGold
    .incbin "baserom_jp.gba", 0x8BE68, 0x8BEA0 - 0x8BE68
    .word gText_LivestockShop_BarnFull
    .incbin "baserom_jp.gba", 0x8BEA4, 0x8BEC8 - 0x8BEA4
    .word gText_LivestockShop_NameAnimalPrompt
    .incbin "baserom_jp.gba", 0x8BECC, 0x8BF64 - 0x8BECC
    .word gText_LivestockShop_NoCowsToSell
    .incbin "baserom_jp.gba", 0x8BF68, 0x8C09C - 0x8BF68
    .word gText_LivestockShop_NoSheepToSell
    .incbin "baserom_jp.gba", 0x8C0A0, 0x8C1E0 - 0x8C0A0
    .word gText_LivestockShop_ComeAgain
    .incbin "baserom_jp.gba", 0x8C1E4, 0x8C204 - 0x8C1E4
    .word gText_LivestockShop_PurchaseConfirmation
    .incbin "baserom_jp.gba", 0x8C208, 0x8C308 - 0x8C208
    .word gText_LivestockShop_PricePromptSuffix
    .word gText_LivestockShop_Yes
    .word gText_LivestockShop_No
    .incbin "baserom_jp.gba", 0x8C314, 0x8C3F4 - 0x8C314
    .word gLivestockShopCatalog
    .incbin "baserom_jp.gba", 0x8C3F8, 0x8C400 - 0x8C3F8
    .word gText_LivestockShop_FeedPurchaseComplete
    .incbin "baserom_jp.gba", 0x8C404, 0x8C4F0 - 0x8C404
    .word gText_LivestockShop_PurchaseDeliveryPartial
    .incbin "baserom_jp.gba", 0x8C4F4, 0x8C500 - 0x8C4F4
    .word gText_LivestockShop_PurchaseDeliveryAll
    .incbin "baserom_jp.gba", 0x8C504, 0x8C524 - 0x8C504
    .word gText_LivestockShop_PurchaseComplete
    .incbin "baserom_jp.gba", 0x8C528, 0x8C5C8 - 0x8C528
    .word gLivestockShopCatalog
    .incbin "baserom_jp.gba", 0x8C5CC, 0x8C5FC - 0x8C5CC
    .word gText_LivestockShop_PurchaseComplete
    .incbin "baserom_jp.gba", 0x8C600, 0x8C62C - 0x8C600
    .word gText_LivestockShop_InventoryFull
    .incbin "baserom_jp.gba", 0x8C630, 0x8C714 - 0x8C630
    .word gText_LivestockShop_PurchaseDeliveryAll
    .incbin "baserom_jp.gba", 0x8C718, 0x8C7E0 - 0x8C718
    .word gLivestockShopCatalog
    .incbin "baserom_jp.gba", 0x8C7E4, 0x8C7EC - 0x8C7E4
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x8C7F0, 0x8C880 - 0x8C7F0
    .word gText_LivestockShop_Empty
    .incbin "baserom_jp.gba", 0x8C884, 0x8C8F8 - 0x8C884
    .word gText_LivestockShop_AnimalPurchaseComplete
    .incbin "baserom_jp.gba", 0x8C8FC, 0x8C928 - 0x8C8FC
    .word gText_LivestockShop_PurchaseMorePrompt
    .incbin "baserom_jp.gba", 0x8C92C, 0x8C9C4 - 0x8C92C
    .word gText_LivestockShop_PurchaseMorePrompt
    .incbin "baserom_jp.gba", 0x8C9C8, 0x8CB28 - 0x8C9C8
    .word gText_LivestockShop_Empty
    .word gText_LivestockShop_AnimalSalePrefix
    .word gText_LivestockShop_AnimalDelivery
    .incbin "baserom_jp.gba", 0x8CB34, 0x8CE3C - 0x8CB34
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8CE40, 0x8CE90 - 0x8CE40
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8CE94, 0x8CECC - 0x8CE94
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8CED0, 0x8CEE8 - 0x8CED0
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8CEEC, 0x8CEFC - 0x8CEEC
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8CF00, 0x8CF28 - 0x8CF00
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8CF2C, 0x8CF40 - 0x8CF2C
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8CF44, 0x8CF5C - 0x8CF44
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8CF60, 0x8CFC0 - 0x8CF60
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8CFC4, 0x8D0F0 - 0x8CFC4
    .word gText_Fridge_EmptyDescription
    .incbin "baserom_jp.gba", 0x8D0F4, 0x8D3B8 - 0x8D0F4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8D3BC, 0x8D4F4 - 0x8D3BC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8D4F8, 0x8D538 - 0x8D4F8
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x8D53C, 0x8D5CC - 0x8D53C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8D5D0, 0x8D5F0 - 0x8D5D0
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x8D5F4, 0x8D760 - 0x8D5F4
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x8D764, 0x8D81C - 0x8D764
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x8D820, 0x8DB0C - 0x8D820
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8DB10, 0x8DB64 - 0x8DB10
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x8DB68, 0x8DC08 - 0x8DB68
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8DC0C, 0x8DC90 - 0x8DC0C
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x8DC94, 0x8DD64 - 0x8DC94
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8DD68, 0x8DDA0 - 0x8DD68
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x8DDA4, 0x8DF4C - 0x8DDA4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8DF50, 0x8DF8C - 0x8DF50
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x8DF90, 0x8E048 - 0x8DF90
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8E04C, 0x8E0E0 - 0x8E04C
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x8E0E4, 0x8E1D4 - 0x8E0E4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8E1D8, 0x8E2BC - 0x8E1D8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8E2C0, 0x8E334 - 0x8E2C0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8E338, 0x8E540 - 0x8E338
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8E544, 0x8E6AC - 0x8E544
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8E6B0, 0x8E8B4 - 0x8E6B0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8E8B8, 0x8E958 - 0x8E8B8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8E95C, 0x8EAB0 - 0x8E95C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8EAB4, 0x8EB40 - 0x8EAB4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8EB44, 0x8EC90 - 0x8EB44
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8EC94, 0x8ED5C - 0x8EC94
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x8ED60, 0x8EDA4 - 0x8ED60
    .word gItemDiscardConfirmTextRef
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_jp.gba", 0x8EDB0, 0x8EDE0 - 0x8EDB0
    .word gItemDiscardConfirmTextRef
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_jp.gba", 0x8EDEC, 0x8EE88 - 0x8EDEC
    .word gItemDiscardCannotDiscardTextRef
    .incbin "baserom_jp.gba", 0x8EE8C, 0x8EEA0 - 0x8EE8C
    .word gItemDiscardConfirmTextRef
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_jp.gba", 0x8EEAC, 0x8EEC0 - 0x8EEAC
    .word gItemDiscardConfirmTextRef
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_jp.gba", 0x8EECC, 0x8EF20 - 0x8EECC
    .word gItemDiscardConfirmTextRef
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_jp.gba", 0x8EF2C, 0x8F234 - 0x8EF2C
    .word gText_Fridge_Items
    .word gText_Fridge_Title
    .incbin "baserom_jp.gba", 0x8F23C, 0x8F4EC - 0x8F23C
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_jp.gba", 0x8F4F4, 0x8F7BC - 0x8F4F4
    .word gItemDiscardCursedTextRef
    .incbin "baserom_jp.gba", 0x8F7C0, 0x8FD08 - 0x8F7C0
    .word gItemDiscardCursedTextRef
    .incbin "baserom_jp.gba", 0x8FD0C, 0x90578 - 0x8FD0C
    .word gItemDiscardConfirmTextRef
    .word gText_HomeStorage_ConfirmationYes
    .word gText_HomeStorage_ConfirmationNo
    .incbin "baserom_jp.gba", 0x90584, 0x9061C - 0x90584
    .word gItemDiscardCannotDiscardTextRef
    .incbin "baserom_jp.gba", 0x90620, 0x90640 - 0x90620
    .word gItemDiscardConfirmTextRef
    .word gText_HomeStorage_ConfirmationYes
    .word gText_HomeStorage_ConfirmationNo
    .incbin "baserom_jp.gba", 0x9064C, 0x90674 - 0x9064C
    .word gItemDiscardConfirmTextRef
    .word gText_HomeStorage_ConfirmationYes
    .word gText_HomeStorage_ConfirmationNo
    .incbin "baserom_jp.gba", 0x90680, 0x90808 - 0x90680
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9080C, 0x908C0 - 0x9080C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x908C4, 0x90918 - 0x908C4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9091C, 0x90958 - 0x9091C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9095C, 0x90974 - 0x9095C
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x90978, 0x90988 - 0x90978
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9098C, 0x909BC - 0x9098C
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x909C0, 0x909D4 - 0x909C0
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x909D8, 0x909F0 - 0x909D8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x909F4, 0x90B20 - 0x909F4
    .word gText_HomeStorage_EmptyDescription
    .incbin "baserom_jp.gba", 0x90B24, 0x90D58 - 0x90B24
    .word gText_HomeStorage_CategoryTools
    .word gText_HomeStorage_CategoryItems
    .incbin "baserom_jp.gba", 0x90D60, 0x91180 - 0x90D60
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x91184, 0x911D4 - 0x91184
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x911D8, 0x91210 - 0x911D8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x91214, 0x9122C - 0x91214
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x91230, 0x91240 - 0x91230
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x91244, 0x9126C - 0x91244
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x91270, 0x91284 - 0x91270
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x91288, 0x912A0 - 0x91288
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x912A4, 0x91304 - 0x912A4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x91308, 0x91430 - 0x91308
    .word gText_Shelf_EmptyDescription
    .incbin "baserom_jp.gba", 0x91434, 0x916E4 - 0x91434
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x916E8, 0x91820 - 0x916E8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x91824, 0x91868 - 0x91824
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x9186C, 0x918E8 - 0x9186C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x918EC, 0x9190C - 0x918EC
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x91910, 0x91A64 - 0x91910
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x91A68, 0x91B20 - 0x91A68
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x91B24, 0x91DEC - 0x91B24
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x91DF0, 0x91E48 - 0x91DF0
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x91E4C, 0x91F48 - 0x91E4C
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x91F4C, 0x91FF8 - 0x91F4C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x91FFC, 0x92034 - 0x91FFC
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x92038, 0x921CC - 0x92038
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x921D0, 0x9220C - 0x921D0
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x92210, 0x922BC - 0x92210
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x922C0, 0x92358 - 0x922C0
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_jp.gba", 0x9235C, 0x92418 - 0x9235C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9241C, 0x92518 - 0x9241C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9251C, 0x92590 - 0x9251C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x92594, 0x927B4 - 0x92594
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x927B8, 0x928F4 - 0x927B8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x928F8, 0x92ABC - 0x928F8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x92AC0, 0x92B48 - 0x92AC0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x92B4C, 0x92C64 - 0x92B4C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x92C68, 0x92CDC - 0x92C68
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x92CE0, 0x92DF0 - 0x92CE0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x92DF4, 0x92EA4 - 0x92DF4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x92EA8, 0x92EEC - 0x92EA8
    .word gItemDiscardConfirmTextRef
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_jp.gba", 0x92EF8, 0x92F28 - 0x92EF8
    .word gItemDiscardConfirmTextRef
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_jp.gba", 0x92F34, 0x92FC0 - 0x92F34
    .word gItemDiscardConfirmTextRef
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_jp.gba", 0x92FCC, 0x92FE0 - 0x92FCC
    .word gItemDiscardConfirmTextRef
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_jp.gba", 0x92FEC, 0x93088 - 0x92FEC
    .word gItemDiscardCannotDiscardTextRef
    .incbin "baserom_jp.gba", 0x9308C, 0x930B4 - 0x9308C
    .word gItemDiscardConfirmTextRef
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_jp.gba", 0x930C0, 0x933CC - 0x930C0
    .word gText_Shelf_Items
    .word gText_Shelf_Title
    .incbin "baserom_jp.gba", 0x933D4, 0x93684 - 0x933D4
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_jp.gba", 0x9368C, 0x938FC - 0x9368C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x93900, 0x93974 - 0x93900
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x93978, 0x93AE0 - 0x93978
    .word gText_ToolChest_EmptyDescription
    .incbin "baserom_jp.gba", 0x93AE4, 0x93C08 - 0x93AE4
    .word gItemDiscardCursedTextRef
    .incbin "baserom_jp.gba", 0x93C0C, 0x93EF8 - 0x93C0C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x93EFC, 0x93F34 - 0x93EFC
    .word gItemDiscardCursedTextRef
    .incbin "baserom_jp.gba", 0x93F38, 0x94134 - 0x93F38
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x94138, 0x941E4 - 0x94138
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x941E8, 0x942F8 - 0x941E8
    .word gItemDiscardCursedTextRef
    .incbin "baserom_jp.gba", 0x942FC, 0x94D2C - 0x942FC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x94D30, 0x94F60 - 0x94D30
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x94F64, 0x95070 - 0x94F64
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95074, 0x95104 - 0x95074
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95108, 0x9532C - 0x95108
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95330, 0x953C0 - 0x95330
    .word gItemDiscardCannotDiscardTextRef
    .incbin "baserom_jp.gba", 0x953C4, 0x9562C - 0x953C4
    .word gText_ToolChest_HeaderTools
    .word gText_ToolChest_Title
    .incbin "baserom_jp.gba", 0x95634, 0x95AF4 - 0x95634
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95AF8, 0x95BAC - 0x95AF8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95BB0, 0x95C04 - 0x95BB0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95C08, 0x95C44 - 0x95C08
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95C48, 0x95C60 - 0x95C48
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95C64, 0x95C74 - 0x95C64
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95C78, 0x95CA8 - 0x95C78
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95CAC, 0x95CC0 - 0x95CAC
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95CC4, 0x95CDC - 0x95CC4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x95CE0, 0x95E0C - 0x95CE0
    .word gText_BlacksmithUpgrade_EmptyDescription
    .incbin "baserom_jp.gba", 0x95E10, 0x96244 - 0x95E10
    .word gText_BlacksmithUpgrade_Tools
    .word gText_BlacksmithUpgrade_Items
    .incbin "baserom_jp.gba", 0x9624C, 0x963EC - 0x9624C
    .word gText_BlacksmithUpgrade_SelectTool
    .incbin "baserom_jp.gba", 0x963F0, 0x96458 - 0x963F0
    .word gText_BlacksmithUpgrade_CursedTool
    .incbin "baserom_jp.gba", 0x9645C, 0x964F0 - 0x9645C
    .word gText_BlacksmithUpgrade_SelectOre
    .incbin "baserom_jp.gba", 0x964F4, 0x9651C - 0x964F4
    .word gText_BlacksmithUpgrade_CannotUpgradeTool
    .incbin "baserom_jp.gba", 0x96520, 0x965C0 - 0x96520
    .word gText_BlacksmithUpgrade_CursedTool
    .incbin "baserom_jp.gba", 0x965C4, 0x96690 - 0x965C4
    .word gText_BlacksmithUpgrade_SelectOre
    .incbin "baserom_jp.gba", 0x96694, 0x966BC - 0x96694
    .word gText_BlacksmithUpgrade_CannotUpgradeTool
    .incbin "baserom_jp.gba", 0x966C0, 0x96748 - 0x966C0
    .word gText_BlacksmithUpgrade_InvalidUpgradeOre
    .incbin "baserom_jp.gba", 0x9674C, 0x967EC - 0x9674C
    .word gText_BlacksmithUpgrade_InvalidUpgradeOre
    .incbin "baserom_jp.gba", 0x967F0, 0x968E4 - 0x967F0
    .word gText_BlacksmithUpgrade_InvalidUpgradeOre
    .incbin "baserom_jp.gba", 0x968E8, 0x9695C - 0x968E8
    .word gText_BlacksmithUpgrade_CannotChangeMind
    .incbin "baserom_jp.gba", 0x96960, 0x96A4C - 0x96960
    .word gText_BlacksmithUpgrade_InsufficientExperience
    .incbin "baserom_jp.gba", 0x96A50, 0x96A7C - 0x96A50
    .word gText_BlacksmithUpgrade_AlreadyUpgradedWithOre
    .incbin "baserom_jp.gba", 0x96A80, 0x96AA8 - 0x96A80
    .word gText_BlacksmithUpgrade_DowngradeConfirmation
    .incbin "baserom_jp.gba", 0x96AAC, 0x96D00 - 0x96AAC
    .word gText_BlacksmithUpgrade_WorkOrderPrefix
    .word gText_BlacksmithUpgrade_WorkOrderGoldSuffix
    .word gText_BlacksmithUpgrade_WorkOrderDaySuffix
    .incbin "baserom_jp.gba", 0x96D0C, 0x96D10 - 0x96D0C
    .word gText_BlacksmithUpgrade_InsufficientGoldPageBreak
    .word gText_BlacksmithUpgrade_InsufficientGold
    .incbin "baserom_jp.gba", 0x96D18, 0x96D7C - 0x96D18
    .word gText_BlacksmithUpgrade_ResultYes
    .word gText_BlacksmithUpgrade_ResultNo
    .incbin "baserom_jp.gba", 0x96D84, 0x96E6C - 0x96D84
    .word gText_BlacksmithUpgrade_CannotChangeMind
    .incbin "baserom_jp.gba", 0x96E70, 0x97158 - 0x96E70
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9715C, 0x97210 - 0x9715C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x97214, 0x97268 - 0x97214
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9726C, 0x972A8 - 0x9726C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x972AC, 0x972C4 - 0x972AC
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x972C8, 0x972D8 - 0x972C8
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x972DC, 0x9730C - 0x972DC
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x97310, 0x97324 - 0x97310
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x97328, 0x97340 - 0x97328
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x97344, 0x97470 - 0x97344
    .word gText_GiftWrap_EmptyDescription
    .incbin "baserom_jp.gba", 0x97474, 0x97528 - 0x97474
    .word gText_GiftWrap_CannotWrap
    .incbin "baserom_jp.gba", 0x9752C, 0x97554 - 0x9752C
    .word gText_GiftWrap_Confirm
    .word gText_GiftWrap_Yes
    .word gText_GiftWrap_No
    .incbin "baserom_jp.gba", 0x97560, 0x9758C - 0x97560
    .word gText_GiftWrap_CannotWrap
    .incbin "baserom_jp.gba", 0x97590, 0x975D4 - 0x97590
    .word gText_GiftWrap_Confirm
    .word gText_GiftWrap_Yes
    .word gText_GiftWrap_No
    .incbin "baserom_jp.gba", 0x975E0, 0x97604 - 0x975E0
    .word gText_GiftWrap_DogWarning
    .incbin "baserom_jp.gba", 0x97608, 0x97694 - 0x97608
    .word gText_GiftWrap_CannotWrap
    .incbin "baserom_jp.gba", 0x97698, 0x976C8 - 0x97698
    .word gText_GiftWrap_Confirm
    .word gText_GiftWrap_Yes
    .word gText_GiftWrap_No
    .incbin "baserom_jp.gba", 0x976D4, 0x976FC - 0x976D4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x97700, 0x97750 - 0x97700
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x97754, 0x97994 - 0x97754
    .word gText_GiftWrap_Tools
    .word gText_GiftWrap_Items
    .incbin "baserom_jp.gba", 0x9799C, 0x97AA8 - 0x9799C
    .word gText_GiftWrap_Recommendation
    .incbin "baserom_jp.gba", 0x97AAC, 0x97AF8 - 0x97AAC
    .word gText_GiftWrap_Complete
    .incbin "baserom_jp.gba", 0x97AFC, 0x97B18 - 0x97AFC
    .word gText_GiftWrap_SelectItem
    .incbin "baserom_jp.gba", 0x97B1C, 0x97F64 - 0x97B1C
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0x97F6C, 0x97F70 - 0x97F6C
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0x97F74, 0x97FE4 - 0x97F74
    .word gText_LinkCommunication_QuitCommunication
    .incbin "baserom_jp.gba", 0x97FE8, 0x98000 - 0x97FE8
    .word gText_LinkCommunication_OtherPlayerCanceled
    .incbin "baserom_jp.gba", 0x98004, 0x98034 - 0x98004
    .word gText_LinkCommunication_IncompatibleGameData
    .incbin "baserom_jp.gba", 0x98038, 0x98088 - 0x98038
    .word gText_LinkCommunication_ExchangeRestriction
    .incbin "baserom_jp.gba", 0x9808C, 0x980E0 - 0x9808C
    .word gText_LinkCommunication_ActionQuestion
    .word gText_LinkCommunication_Yes
    .word gText_LinkCommunication_No
    .incbin "baserom_jp.gba", 0x980EC, 0x98148 - 0x980EC
    .word gText_LinkCommunication_Declined
    .incbin "baserom_jp.gba", 0x9814C, 0x9830C - 0x9814C
    .word gText_LinkCommunication_Complete
    .incbin "baserom_jp.gba", 0x98310, 0x9838C - 0x98310
    .word gText_LinkCommunication_QuitCommunication
    .incbin "baserom_jp.gba", 0x98390, 0x983C0 - 0x98390
    .word gText_LinkCommunication_QuitCommunication
    .incbin "baserom_jp.gba", 0x983C4, 0x98554 - 0x983C4
    .word gText_LinkCommunication_Yes
    .word gText_LinkCommunication_No
    .incbin "baserom_jp.gba", 0x9855C, 0x985C8 - 0x9855C
    .word gText_LinkCommunication_DataExchangeFailed
    .incbin "baserom_jp.gba", 0x985CC, 0x985F0 - 0x985CC
    .word gText_LinkCommunication_NowSendingData
    .incbin "baserom_jp.gba", 0x985F4, 0x98630 - 0x985F4
    .word gText_LinkCommunication_WaitingForOtherPlayer
    .incbin "baserom_jp.gba", 0x98634, 0x9867C - 0x98634
    .word gText_LinkCommunication_ProceedQuestion
    .word gText_LinkCommunication_Yes
    .word gText_LinkCommunication_No
    .incbin "baserom_jp.gba", 0x98688, 0x986F0 - 0x98688
    .word gText_LinkCommunication_CannotResendPreviousData
    .incbin "baserom_jp.gba", 0x986F4, 0x98718 - 0x986F4
    .word gText_LinkCommunication_TestingConnection
    .incbin "baserom_jp.gba", 0x9871C, 0x98740 - 0x9871C
    .word gText_LinkCommunication_SendingGameData
    .incbin "baserom_jp.gba", 0x98744, 0x98780 - 0x98744
    .word gText_LinkCommunication_Waiting
    .incbin "baserom_jp.gba", 0x98784, 0x987C0 - 0x98784
    .word gLinkWordProtocolFinished
    .incbin "baserom_jp.gba", 0x987C4, 0x98814 - 0x987C4
    .word gLinkWordProtocolConnect
    .incbin "baserom_jp.gba", 0x98818, 0x98978 - 0x98818
    .word gLinkWordProtocolRetry
    .incbin "baserom_jp.gba", 0x9897C, 0x98994 - 0x9897C
    .word gLinkWordProtocolFinished
    .incbin "baserom_jp.gba", 0x98998, 0x989A4 - 0x98998
    .word gLinkWordProtocolMetadata
    .incbin "baserom_jp.gba", 0x989A8, 0x989E4 - 0x989A8
    .word gLinkWordProtocolRetry
    .incbin "baserom_jp.gba", 0x989E8, 0x989F4 - 0x989E8
    .word gLinkWordProtocolRecordCheck
    .incbin "baserom_jp.gba", 0x989F8, 0x98A68 - 0x989F8
    .word gLinkWordProtocolRetry
    .incbin "baserom_jp.gba", 0x98A6C, 0x98A90 - 0x98A6C
    .word gLinkWordProtocolConfirmation
    .incbin "baserom_jp.gba", 0x98A94, 0x98A9C - 0x98A94
    .word gLinkWordProtocolDecision
    .incbin "baserom_jp.gba", 0x98AA0, 0x98AB0 - 0x98AA0
    .word gLinkWordProtocolFinished
    .incbin "baserom_jp.gba", 0x98AB4, 0x98AD8 - 0x98AB4
    .word gLinkWordProtocolDecision
    .incbin "baserom_jp.gba", 0x98ADC, 0x98B40 - 0x98ADC
    .word gLinkWordProtocolRetry
    .incbin "baserom_jp.gba", 0x98B44, 0x98B5C - 0x98B44
    .word gLinkWordProtocolFinished
    .incbin "baserom_jp.gba", 0x98B60, 0x98B70 - 0x98B60
    .word gLinkWordProtocolFinished
    .incbin "baserom_jp.gba", 0x98B74, 0x98B8C - 0x98B74
    .word gLinkWordProtocolFinished
    .incbin "baserom_jp.gba", 0x98B90, 0x98B9C - 0x98B90
    .word gLinkWordProtocolPayload
    .incbin "baserom_jp.gba", 0x98BA0, 0x98BEC - 0x98BA0
    .word gLinkWordProtocolRetry
    .incbin "baserom_jp.gba", 0x98BF0, 0x98BFC - 0x98BF0
    .word gLinkWordProtocolFinished
    .incbin "baserom_jp.gba", 0x98C00, 0x98C30 - 0x98C00
    .word gLinkWordProtocolConnect
    .incbin "baserom_jp.gba", 0x98C34, 0x98C40 - 0x98C34
    .word gLinkWordProtocolFinished
    .incbin "baserom_jp.gba", 0x98C44, 0x98C5C - 0x98C44
    .word gLinkBlockProtocolFinished
    .incbin "baserom_jp.gba", 0x98C60, 0x98CB0 - 0x98C60
    .word gLinkBlockProtocolConnect
    .incbin "baserom_jp.gba", 0x98CB4, 0x98E14 - 0x98CB4
    .word gLinkBlockProtocolRetry
    .incbin "baserom_jp.gba", 0x98E18, 0x98E30 - 0x98E18
    .word gLinkBlockProtocolFinished
    .incbin "baserom_jp.gba", 0x98E34, 0x98E40 - 0x98E34
    .word gLinkBlockProtocolMetadata
    .incbin "baserom_jp.gba", 0x98E44, 0x98E8C - 0x98E44
    .word gLinkBlockProtocolRetry
    .incbin "baserom_jp.gba", 0x98E90, 0x98E9C - 0x98E90
    .word gLinkBlockProtocolRecordCheck
    .incbin "baserom_jp.gba", 0x98EA0, 0x98F08 - 0x98EA0
    .word gLinkBlockProtocolRetry
    .incbin "baserom_jp.gba", 0x98F0C, 0x98F30 - 0x98F0C
    .word gLinkBlockProtocolConfirmation
    .incbin "baserom_jp.gba", 0x98F34, 0x98F3C - 0x98F34
    .word gLinkBlockProtocolDecision
    .incbin "baserom_jp.gba", 0x98F40, 0x98F50 - 0x98F40
    .word gLinkBlockProtocolFinished
    .incbin "baserom_jp.gba", 0x98F54, 0x98F78 - 0x98F54
    .word gLinkBlockProtocolDecision
    .incbin "baserom_jp.gba", 0x98F7C, 0x98FE0 - 0x98F7C
    .word gLinkBlockProtocolRetry
    .incbin "baserom_jp.gba", 0x98FE4, 0x98FFC - 0x98FE4
    .word gLinkBlockProtocolFinished
    .incbin "baserom_jp.gba", 0x99000, 0x99010 - 0x99000
    .word gLinkBlockProtocolFinished
    .incbin "baserom_jp.gba", 0x99014, 0x9902C - 0x99014
    .word gLinkBlockProtocolFinished
    .incbin "baserom_jp.gba", 0x99030, 0x9903C - 0x99030
    .word gLinkBlockProtocolPayload
    .incbin "baserom_jp.gba", 0x99040, 0x9908C - 0x99040
    .word gLinkBlockProtocolRetry
    .incbin "baserom_jp.gba", 0x99090, 0x9909C - 0x99090
    .word gLinkBlockProtocolFinished
    .incbin "baserom_jp.gba", 0x990A0, 0x990D0 - 0x990A0
    .word gLinkBlockProtocolConnect
    .incbin "baserom_jp.gba", 0x990D4, 0x990E0 - 0x990D4
    .word gLinkBlockProtocolFinished
    .incbin "baserom_jp.gba", 0x990E4, 0x992E0 - 0x990E4
    .word gLinkCommunicationGameCodeBFG
    .incbin "baserom_jp.gba", 0x992E4, 0x992EC - 0x992E4
    .word gLinkCommunicationGameCodeG4G
    .incbin "baserom_jp.gba", 0x992F0, 0x993D0 - 0x992F0
    .word gLinkCommunicationCharacterCodeTable
    .incbin "baserom_jp.gba", 0x993D4, 0x99440 - 0x993D4
    .word gLinkCommunicationCharacterCodeTable
    .global WriteSprites__21WorldSpriteDrawBufferR25HardwareSpriteBufferState
    .thumb_func
WriteSprites__21WorldSpriteDrawBufferR25HardwareSpriteBufferState:
    .incbin "baserom_jp.gba", 0x99444, 0x998A8 - 0x99444
    .word gUiNavigationArrowArchive
    .word gUiHandCursorArchive
    .word gMenuSelectionHighlightArchive
    .word gCookingSeasoningMarkArchive
    .incbin "baserom_jp.gba", 0x998B8, 0x9A4A0 - 0x998B8
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9A4A4, 0x9A5E4 - 0x9A4A4
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9A5E8, 0x9A70C - 0x9A5E8
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9A710, 0x9A994 - 0x9A710
    .word gMenuGridPositions
    .incbin "baserom_jp.gba", 0x9A998, 0x9A9BC - 0x9A998
    .word gText_Cooking_SeasoningSet
    .incbin "baserom_jp.gba", 0x9A9C0, 0x9AA10 - 0x9A9C0
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9AA14, 0x9AAB8 - 0x9AA14
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9AABC, 0x9AC08 - 0x9AABC
    .word gText_Cooking_CompleteUtensilSelection
    .incbin "baserom_jp.gba", 0x9AC0C, 0x9AC50 - 0x9AC0C
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9AC54, 0x9B0A0 - 0x9AC54
    .word gMenuGridPositions
    .incbin "baserom_jp.gba", 0x9B0A4, 0x9B160 - 0x9B0A4
    .word gText_Cooking_WrappedGiftDescription
    .incbin "baserom_jp.gba", 0x9B164, 0x9B228 - 0x9B164
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9B22C, 0x9B2B0 - 0x9B22C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9B2B4, 0x9B30C - 0x9B2B4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9B310, 0x9B360 - 0x9B310
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9B364, 0x9B39C - 0x9B364
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9B3A0, 0x9B480 - 0x9B3A0
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9B484, 0x9B628 - 0x9B484
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9B62C, 0x9B768 - 0x9B62C
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0x9B76C, 0x9BE00 - 0x9B76C
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9BE04, 0x9BF38 - 0x9BE04
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9BF3C, 0x9C1CC - 0x9BF3C
    .word gCookingRecipeInventoryMaskEntries
    .incbin "baserom_jp.gba", 0x9C1D0, 0x9C670 - 0x9C1D0
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_jp.gba", 0x9C674, 0x9C858 - 0x9C674
    .word gText_Cooking_FollowRecipe
    .word gText_Cooking_ImproviseRecipe
    .word gText_Cooking_MakeAnotherRecipe
    .incbin "baserom_jp.gba", 0x9C864, 0x9C880 - 0x9C864
    .word gText_Cooking_NotEnoughIngredients
    .word gText_Cooking_ImproviseRecipe
    .word gText_Cooking_MakeAnotherRecipe
    .incbin "baserom_jp.gba", 0x9C88C, 0x9C8AC - 0x9C88C
    .word gText_Cooking_UseTheseIngredients
    .word gText_Cooking_RestartIngredients
    .word gText_Cooking_RestartUtensils
    .incbin "baserom_jp.gba", 0x9C8B8, 0x9C8D0 - 0x9C8B8
    .word gText_Cooking_ResultFailure
    .incbin "baserom_jp.gba", 0x9C8D4, 0x9C8DC - 0x9C8D4
    .word gText_Cooking_ResultSuccessNewRecipe
    .incbin "baserom_jp.gba", 0x9C8E0, 0x9C8F4 - 0x9C8E0
    .word gText_Cooking_ResultSuccess
    .incbin "baserom_jp.gba", 0x9C8F8, 0x9C928 - 0x9C8F8
    .word gText_Cooking_ResultSuccess
    .incbin "baserom_jp.gba", 0x9C92C, 0x9C954 - 0x9C92C
    .word gText_Cooking_ResultComparison
    .incbin "baserom_jp.gba", 0x9C958, 0x9C97C - 0x9C958
    .word gText_Cooking_Recipe_MakeThis
    .word gText_Cooking_Recipe_LeaveAsIs
    .word gText_Cooking_Recipe_ViewCurrent
    .incbin "baserom_jp.gba", 0x9C988, 0x9C9B0 - 0x9C988
    .word gText_Cooking_Recipe_Rewrite
    .word gText_Cooking_Recipe_LeaveAsIs_2
    .word gText_Cooking_Recipe_ViewNew
    .incbin "baserom_jp.gba", 0x9C9BC, 0x9C9E4 - 0x9C9BC
    .word gText_Cooking_Recipe_IngredientsRequired
    .incbin "baserom_jp.gba", 0x9C9E8, 0x9CD98 - 0x9C9E8
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0x9CDA0, 0x9CDA4 - 0x9CDA0
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0x9CDA8, 0x9CDBC - 0x9CDA8
    .word gUiNumberGlyphTiles
    .incbin "baserom_jp.gba", 0x9CDC0, 0x9CDC8 - 0x9CDC0
    .word gText_Cooking_Recipe_ListTitle
    .incbin "baserom_jp.gba", 0x9CDCC, 0x9D598 - 0x9CDCC
    .word gText_Cooking_Recipe_Utensils
    .word gCookingRecipeUtensilIconIds
    .word gCommonIndexedResourceArchive
    .word gText_Cooking_Recipe_Ingredients
    .incbin "baserom_jp.gba", 0x9D5A8, 0x9D61C - 0x9D5A8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9D620, 0x9D9D4 - 0x9D620
    .word gText_Cooking_Recipe_Utensils
    .word gCookingRecipeUtensilIconIds
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0x9D9E0, 0x9D9E8 - 0x9D9E0
    .word gText_Cooking_Recipe_SelectionNames
    .incbin "baserom_jp.gba", 0x9D9EC, 0x9DF24 - 0x9D9EC
    .word gMenuGridPositions
    .incbin "baserom_jp.gba", 0x9DF28, 0x9E134 - 0x9DF28
    .word gText_Cooking_Recipe_UseIngredients
    .incbin "baserom_jp.gba", 0x9E138, 0x9E498 - 0x9E138
    .word gCommonIndexedResourceArchive
    .word gText_Cooking_Recipe_Empty
    .word gUiNumberGlyphTiles
    .incbin "baserom_jp.gba", 0x9E4A4, 0x9E4AC - 0x9E4A4
    .word gText_Cooking_Recipe_StorageHeader
    .incbin "baserom_jp.gba", 0x9E4B0, 0x9E4C4 - 0x9E4B0
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0x9E4C8, 0x9EA3C - 0x9E4C8
    .word gMenuGridPositions
    .incbin "baserom_jp.gba", 0x9EA40, 0x9EF70 - 0x9EA40
    .word gCookingRecipeDefinitions
    .incbin "baserom_jp.gba", 0x9EF74, 0x9F204 - 0x9EF74
    .global __22CookingRecipeInventory
    .thumb_func
__22CookingRecipeInventory:
    .incbin "baserom_jp.gba", 0x9F204, 0x9F28C - 0x9F204
    .word gCookingRecipeDefinitions
    .incbin "baserom_jp.gba", 0x9F290, 0x9F450 - 0x9F290
    .global CountLearnedFoodRecipes__C22CookingRecipeInventory
    .thumb_func
CountLearnedFoodRecipes__C22CookingRecipeInventory:
    .incbin "baserom_jp.gba", 0x9F450, 0x9F484 - 0x9F450
    .global GetLearnedFoodRecipe__C22CookingRecipeInventoryUi
    .thumb_func
GetLearnedFoodRecipe__C22CookingRecipeInventoryUi:
    .incbin "baserom_jp.gba", 0x9F484, 0x9F524 - 0x9F484
    .global InitializeMoneyAccount
    .thumb_func
InitializeMoneyAccount:
    .incbin "baserom_jp.gba", 0x9F524, 0x9F574 - 0x9F524
    .global AddMoneyToAccount
    .thumb_func
AddMoneyToAccount:
    .incbin "baserom_jp.gba", 0x9F574, 0x9F754 - 0x9F574
    .global StartMoneyAccountDay
    .thumb_func
StartMoneyAccountDay:
    .incbin "baserom_jp.gba", 0x9F754, 0x9F818 - 0x9F754
    .global StartMoneyAccountSeason
    .thumb_func
StartMoneyAccountSeason:
    .incbin "baserom_jp.gba", 0x9F818, 0x9FAC0 - 0x9F818
    .global GetLocation__C5Actor
    .thumb_func
GetLocation__C5Actor:
    .incbin "baserom_jp.gba", 0x9FAC0, 0x9FAD0 - 0x9FAC0
    .global SetLocation__5ActorRC13ActorLocation
    .thumb_func
SetLocation__5ActorRC13ActorLocation:
    .incbin "baserom_jp.gba", 0x9FAD0, 0x9FBA0 - 0x9FAD0
    .global GetName__C6Animal
    .thumb_func
GetName__C6Animal:
    .incbin "baserom_jp.gba", 0x9FBA0, 0x9FBB8 - 0x9FBA0
    .word gText_Animal_Unnamed
    .incbin "baserom_jp.gba", 0x9FBBC, 0x9FBCC - 0x9FBBC
    .global GetAge__C6Animal
    .thumb_func
GetAge__C6Animal:
    .incbin "baserom_jp.gba", 0x9FBCC, 0x9FBD4 - 0x9FBCC
    .global GetAffection__C6Animal
    .thumb_func
GetAffection__C6Animal:
    .incbin "baserom_jp.gba", 0x9FBD4, 0x9FBDC - 0x9FBD4
    .global HasBeenBrushedToday__C6Animal
    .thumb_func
HasBeenBrushedToday__C6Animal:
    .incbin "baserom_jp.gba", 0x9FBDC, 0x9FC24 - 0x9FBDC
    .global SetBrushed__6Animal
    .thumb_func
SetBrushed__6Animal:
    .incbin "baserom_jp.gba", 0x9FC24, 0x9FC54 - 0x9FC24
    .global AddAffection__6Animali
    .thumb_func
AddAffection__6Animali:
    .incbin "baserom_jp.gba", 0x9FC54, 0x9FC88 - 0x9FC54
    .global SubtractAffection__6Animali
    .thumb_func
SubtractAffection__6Animali:
    .incbin "baserom_jp.gba", 0x9FC88, 0x9FD20 - 0x9FC88
    .global GetAdequacy__C3Pet
    .thumb_func
GetAdequacy__C3Pet:
    .incbin "baserom_jp.gba", 0x9FD20, 0x9FD5C - 0x9FD20
    .global SetHasPlayedToday__3Pet
    .thumb_func
SetHasPlayedToday__3Pet:
    .incbin "baserom_jp.gba", 0x9FD5C, 0x9FD68 - 0x9FD5C
    .global SetHasTalkedToday__3Pet
    .thumb_func
SetHasTalkedToday__3Pet:
    .incbin "baserom_jp.gba", 0x9FD68, 0x9FEA8 - 0x9FD68
    .global HasBeenFed__C9Livestock
    .thumb_func
HasBeenFed__C9Livestock:
    .incbin "baserom_jp.gba", 0x9FEA8, 0x9FEB0 - 0x9FEA8
    .global IsUnhappy__C9Livestock
    .thumb_func
IsUnhappy__C9Livestock:
    .incbin "baserom_jp.gba", 0x9FEB0, 0x9FEB8 - 0x9FEB0
    .global IsSick__C9Livestock
    .thumb_func
IsSick__C9Livestock:
    .incbin "baserom_jp.gba", 0x9FEB8, 0x9FEC0 - 0x9FEB8
    .global GetLifeState__C9Livestock
    .thumb_func
GetLifeState__C9Livestock:
    .incbin "baserom_jp.gba", 0x9FEC0, 0x9FEC8 - 0x9FEC0
    .global GetCurrentOutdoorMinutes__C9Livestock
    .thumb_func
GetCurrentOutdoorMinutes__C9Livestock:
    .incbin "baserom_jp.gba", 0x9FEC8, 0x9FF28 - 0x9FEC8
    .global AddOutdoorMinutes__9LivestockUi
    .thumb_func
AddOutdoorMinutes__9LivestockUi:
    .incbin "baserom_jp.gba", 0x9FF28, 0x9FFB4 - 0x9FF28
    .global ResetCurrentOutdoorMinutes__9Livestock
    .thumb_func
ResetCurrentOutdoorMinutes__9Livestock:
    .incbin "baserom_jp.gba", 0x9FFB4, 0x9FFD0 - 0x9FFB4
    .global ResetSick__9Livestock
    .thumb_func
ResetSick__9Livestock:
    .incbin "baserom_jp.gba", 0x9FFD0, 0x9FFE4 - 0x9FFD0
    .global SetUnhappy__9Livestock
    .thumb_func
SetUnhappy__9Livestock:
    .incbin "baserom_jp.gba", 0x9FFE4, 0x9FFF0 - 0x9FFE4
    .global ResetUnhappy__9Livestock
    .thumb_func
ResetUnhappy__9Livestock:
    .incbin "baserom_jp.gba", 0x9FFF0, 0xA025C - 0x9FFF0
    .global IsPregnant__C10BarnAnimal
    .thumb_func
IsPregnant__C10BarnAnimal:
    .incbin "baserom_jp.gba", 0xA025C, 0xA0268 - 0xA025C
    .global GetDaysPregnant__C10BarnAnimal
    .thumb_func
GetDaysPregnant__C10BarnAnimal:
    .incbin "baserom_jp.gba", 0xA0268, 0xA0280 - 0xA0268
    .global GetDaysPregnantHealthy__C10BarnAnimal
    .thumb_func
GetDaysPregnantHealthy__C10BarnAnimal:
    .incbin "baserom_jp.gba", 0xA0280, 0xA029C - 0xA0280
    .global SetFed__10BarnAnimal
    .thumb_func
SetFed__10BarnAnimal:
    .incbin "baserom_jp.gba", 0xA029C, 0xA02A8 - 0xA029C
    .global StartPregnancy__10BarnAnimal
    .thumb_func
StartPregnancy__10BarnAnimal:
    .incbin "baserom_jp.gba", 0xA02A8, 0xA02C8 - 0xA02A8
    .global ResetPregnancy__10BarnAnimal
    .thumb_func
ResetPregnancy__10BarnAnimal:
    .incbin "baserom_jp.gba", 0xA02C8, 0xA02EC - 0xA02C8
    .global SetMovementState__10BarnAnimalPC23BarnAnimalMovementState
    .thumb_func
SetMovementState__10BarnAnimalPC23BarnAnimalMovementState:
    .incbin "baserom_jp.gba", 0xA02EC, 0xA02F8 - 0xA02EC
    .global SetReaction__10BarnAnimalPC21AnimalReactionPayload
    .thumb_func
SetReaction__10BarnAnimalPC21AnimalReactionPayload:
    .incbin "baserom_jp.gba", 0xA02F8, 0xA0304 - 0xA02F8
    .global SetApproachState__10BarnAnimalPC21AnimalApproachPayload
    .thumb_func
SetApproachState__10BarnAnimalPC21AnimalApproachPayload:
    .incbin "baserom_jp.gba", 0xA0304, 0xA0314 - 0xA0304
    .global SetPushedState__10BarnAnimalPC15UnkBarnAnimal2C
    .thumb_func
SetPushedState__10BarnAnimalPC15UnkBarnAnimal2C:
    .incbin "baserom_jp.gba", 0xA0314, 0xA0380 - 0xA0314
    .global __3DogPCc
    .thumb_func
__3DogPCc:
    .incbin "baserom_jp.gba", 0xA0380, 0xA04E0 - 0xA0380
    .global GetGrowthStage__C3Dog
    .thumb_func
GetGrowthStage__C3Dog:
    .incbin "baserom_jp.gba", 0xA04E0, 0xA04F4 - 0xA04E0
    .global SetMovementState__3DogPC16DogMovementState
    .thumb_func
SetMovementState__3DogPC16DogMovementState:
    .incbin "baserom_jp.gba", 0xA04F4, 0xA0500 - 0xA04F4
    .global SetApproachState__3DogPC21AnimalApproachPayload
    .thumb_func
SetApproachState__3DogPC21AnimalApproachPayload:
    .incbin "baserom_jp.gba", 0xA0500, 0xA0510 - 0xA0500
    .global SetReaction__3DogPC21AnimalReactionPayload
    .thumb_func
SetReaction__3DogPC21AnimalReactionPayload:
    .incbin "baserom_jp.gba", 0xA0510, 0xA051C - 0xA0510
    .global SetBallChaseState__3DogPC21AnimalApproachPayload
    .thumb_func
SetBallChaseState__3DogPC21AnimalApproachPayload:
    .incbin "baserom_jp.gba", 0xA051C, 0xA052C - 0xA051C
    .global SetBallPickupState__3DogPC18DogBallPickupState
    .thumb_func
SetBallPickupState__3DogPC18DogBallPickupState:
    .incbin "baserom_jp.gba", 0xA052C, 0xA0538 - 0xA052C
    .global SetBallReturnState__3DogPC21AnimalApproachPayload
    .thumb_func
SetBallReturnState__3DogPC21AnimalApproachPayload:
    .incbin "baserom_jp.gba", 0xA0538, 0xA0548 - 0xA0538
    .global SetAttackState__3DogPC14DogAttackState
    .thumb_func
SetAttackState__3DogPC14DogAttackState:
    .incbin "baserom_jp.gba", 0xA0548, 0xA0554 - 0xA0548
    .global DayUpdate__3Dog
    .thumb_func
DayUpdate__3Dog:
    .incbin "baserom_jp.gba", 0xA0554, 0xA059C - 0xA0554
    .global __5HorseRC13ActorLocationUi
    .thumb_func
__5HorseRC13ActorLocationUi:
    .incbin "baserom_jp.gba", 0xA059C, 0xA05BC - 0xA059C
    .global GetGrowthStage__C5Horse
    .thumb_func
GetGrowthStage__C5Horse:
    .incbin "baserom_jp.gba", 0xA05BC, 0xA05D0 - 0xA05BC
    .global SetMovementState__5HorsePC18HorseMovementState
    .thumb_func
SetMovementState__5HorsePC18HorseMovementState:
    .incbin "baserom_jp.gba", 0xA05D0, 0xA05DC - 0xA05D0
    .global SetApproachState__5HorsePC21AnimalApproachPayload
    .thumb_func
SetApproachState__5HorsePC21AnimalApproachPayload:
    .incbin "baserom_jp.gba", 0xA05DC, 0xA05EC - 0xA05DC
    .global SetPushedState__5HorsePC15UnkBarnAnimal2C
    .thumb_func
SetPushedState__5HorsePC15UnkBarnAnimal2C:
    .incbin "baserom_jp.gba", 0xA05EC, 0xA05F4 - 0xA05EC
    .global DayUpdate__5Horse
    .thumb_func
DayUpdate__5Horse:
    .incbin "baserom_jp.gba", 0xA05F4, 0xA0638 - 0xA05F4
    .global __7ChickenRC13ActorLocationUiUi
    .thumb_func
__7ChickenRC13ActorLocationUiUi:
    .incbin "baserom_jp.gba", 0xA0638, 0xA0658 - 0xA0638
    .global GetGrowthStage__C7Chicken
    .thumb_func
GetGrowthStage__C7Chicken:
    .incbin "baserom_jp.gba", 0xA0658, 0xA066C - 0xA0658
    .global method_0809BCC0__C7Chicken
    .thumb_func
method_0809BCC0__C7Chicken:
    .incbin "baserom_jp.gba", 0xA066C, 0xA069C - 0xA066C
    .global SetFed__7Chicken
    .thumb_func
SetFed__7Chicken:
    .incbin "baserom_jp.gba", 0xA069C, 0xA06A8 - 0xA069C
    .global ConsumeProduct__7Chicken
    .thumb_func
ConsumeProduct__7Chicken:
    .incbin "baserom_jp.gba", 0xA06A8, 0xA06CC - 0xA06A8
    .global SetMovementState__7ChickenPC20ChickenMovementState
    .thumb_func
SetMovementState__7ChickenPC20ChickenMovementState:
    .incbin "baserom_jp.gba", 0xA06CC, 0xA06D8 - 0xA06CC
    .global SetReaction__7ChickenPC21AnimalReactionPayload
    .thumb_func
SetReaction__7ChickenPC21AnimalReactionPayload:
    .incbin "baserom_jp.gba", 0xA06D8, 0xA06E4 - 0xA06D8
    .global DayUpdate__7Chicken
    .thumb_func
DayUpdate__7Chicken:
    .incbin "baserom_jp.gba", 0xA06E4, 0xA06F0 - 0xA06E4
    .word gChickenDayUpdateInfo
    .incbin "baserom_jp.gba", 0xA06F4, 0xA071C - 0xA06F4
    .global __3CowRC13ActorLocationUiUi
    .thumb_func
__3CowRC13ActorLocationUiUi:
    .incbin "baserom_jp.gba", 0xA071C, 0xA073C - 0xA071C
    .global GetGrowthStage__C3Cow
    .thumb_func
GetGrowthStage__C3Cow:
    .incbin "baserom_jp.gba", 0xA073C, 0xA076C - 0xA073C
    .global CanBeMilked__C3Cow
    .thumb_func
CanBeMilked__C3Cow:
    .incbin "baserom_jp.gba", 0xA076C, 0xA07B4 - 0xA076C
    .global CanBeMadePregnant__C3Cow
    .thumb_func
CanBeMadePregnant__C3Cow:
    .incbin "baserom_jp.gba", 0xA07B4, 0xA07F0 - 0xA07B4
    .global ConsumeProduct__3Cow
    .thumb_func
ConsumeProduct__3Cow:
    .incbin "baserom_jp.gba", 0xA07F0, 0xA0820 - 0xA07F0
    .global DayUpdate__3Cow
    .thumb_func
DayUpdate__3Cow:
    .incbin "baserom_jp.gba", 0xA0820, 0xA083C - 0xA0820
    .word gCowDayUpdateInfo
    .incbin "baserom_jp.gba", 0xA0840, 0xA0868 - 0xA0840
    .global __5SheepRC13ActorLocationUiUi
    .thumb_func
__5SheepRC13ActorLocationUiUi:
    .incbin "baserom_jp.gba", 0xA0868, 0xA0888 - 0xA0868
    .global GetGrowthStage__C5Sheep
    .thumb_func
GetGrowthStage__C5Sheep:
    .incbin "baserom_jp.gba", 0xA0888, 0xA08AC - 0xA0888
    .global IsSheared__C5Sheep
    .thumb_func
IsSheared__C5Sheep:
    .incbin "baserom_jp.gba", 0xA08AC, 0xA08C4 - 0xA08AC
    .global CanBeSheared__C5Sheep
    .thumb_func
CanBeSheared__C5Sheep:
    .incbin "baserom_jp.gba", 0xA08C4, 0xA08F4 - 0xA08C4
    .global CanBeMadePregnant__C5Sheep
    .thumb_func
CanBeMadePregnant__C5Sheep:
    .incbin "baserom_jp.gba", 0xA08F4, 0xA0930 - 0xA08F4
    .global ConsumeProduct__5Sheep
    .thumb_func
ConsumeProduct__5Sheep:
    .incbin "baserom_jp.gba", 0xA0930, 0xA0960 - 0xA0930
    .global DayUpdate__5Sheep
    .thumb_func
DayUpdate__5Sheep:
    .incbin "baserom_jp.gba", 0xA0960, 0xA0990 - 0xA0960
    .word gSheepDayUpdateInfo
    .global __18WildDogRuntimeData
    .thumb_func
__18WildDogRuntimeData:
    .incbin "baserom_jp.gba", 0xA0994, 0xA0A84 - 0xA0994
    .global ResetWildDogRuntimeState
    .thumb_func
ResetWildDogRuntimeState:
    .incbin "baserom_jp.gba", 0xA0A84, 0xA0AF4 - 0xA0A84
    .global __15CursedToolState
    .thumb_func
__15CursedToolState:
    .incbin "baserom_jp.gba", 0xA0AF4, 0xA0DB8 - 0xA0AF4
    .word gCursedToolProgressLimits
    .incbin "baserom_jp.gba", 0xA0DBC, 0xA0E94 - 0xA0DBC
    .global __13MapPatchFlags
    .thumb_func
__13MapPatchFlags:
    .incbin "baserom_jp.gba", 0xA0E94, 0xA0EFC - 0xA0E94
    .word gMapDoorPatches
    .word gHotSpringEntranceDoorWinterOpenPatch
    .incbin "baserom_jp.gba", 0xA0F04, 0xA0F20 - 0xA0F04
    .word gMapDoorPatches
    .incbin "baserom_jp.gba", 0xA0F24, 0xA0F38 - 0xA0F24
    .word gMapDoorPatches
    .word gHotSpringEntranceDoorWinterClosedPatch
    .incbin "baserom_jp.gba", 0xA0F40, 0xA0F60 - 0xA0F40
    .word gMapDoorPatches
    .global Set__13MapPatchFlagsUi
    .thumb_func
Set__13MapPatchFlagsUi:
    .incbin "baserom_jp.gba", 0xA0F64, 0xA0F80 - 0xA0F64
    .global Clear__13MapPatchFlagsUi
    .thumb_func
Clear__13MapPatchFlagsUi:
    .incbin "baserom_jp.gba", 0xA0F80, 0xA0FA4 - 0xA0F80
    .global HasRegisteredEvents__C14GameEventState
    .thumb_func
HasRegisteredEvents__C14GameEventState:
    .incbin "baserom_jp.gba", 0xA0FA4, 0xA1044 - 0xA0FA4
    .global IsActiveRomanceEvent__C14GameEventStateUs
    .thumb_func
IsActiveRomanceEvent__C14GameEventStateUs:
    .incbin "baserom_jp.gba", 0xA1044, 0xA106C - 0xA1044
    .global __14GameEventState
    .thumb_func
__14GameEventState:
    .incbin "baserom_jp.gba", 0xA106C, 0xA193C - 0xA106C
    .global __14FishingRecords
    .thumb_func
__14FishingRecords:
    .incbin "baserom_jp.gba", 0xA193C, 0xA1A50 - 0xA193C
    .word gFishingRecordNames
    .global __14MineFloorState
    .thumb_func
__14MineFloorState:
    .incbin "baserom_jp.gba", 0xA1A54, 0xA1AFC - 0xA1A54
    .global GenerateLayout__14MineFloorStateiUiPC17MineFloorPositionUi
    .thumb_func
GenerateLayout__14MineFloorStateiUiPC17MineFloorPositionUi:
    .incbin "baserom_jp.gba", 0xA1AFC, 0xA1E30 - 0xA1AFC
    .word gSpringMineBuriedItemWeights
    .word gSpringMineBuriedItemCodes
    .incbin "baserom_jp.gba", 0xA1E38, 0xA1F30 - 0xA1E38
    .word gSpringMineRockItemCodes
    .incbin "baserom_jp.gba", 0xA1F34, 0xA1FDC - 0xA1F34
    .word gSpringMineRockItemWeights
    .incbin "baserom_jp.gba", 0xA1FE0, 0xA21C0 - 0xA1FE0
    .word gLakeMineBuriedItemWeights
    .word gLakeMineBuriedItemCodes
    .incbin "baserom_jp.gba", 0xA21C8, 0xA22C0 - 0xA21C8
    .word gLakeMineRockItemCodes
    .incbin "baserom_jp.gba", 0xA22C4, 0xA2360 - 0xA22C4
    .word gLakeMineRockItemWeights
    .incbin "baserom_jp.gba", 0xA2364, 0xA2468 - 0xA2364
    .global GetLayoutKind__C14MineFloorState
    .thumb_func
GetLayoutKind__C14MineFloorState:
    .incbin "baserom_jp.gba", 0xA2468, 0xA246C - 0xA2468
    .global GetWidth__C14MineFloorState
    .thumb_func
GetWidth__C14MineFloorState:
    .incbin "baserom_jp.gba", 0xA246C, 0xA2480 - 0xA246C
    .global GetHeight__C14MineFloorState
    .thumb_func
GetHeight__C14MineFloorState:
    .incbin "baserom_jp.gba", 0xA2480, 0xA249C - 0xA2480
    .global GetCellType__C14MineFloorStateUiUi
    .thumb_func
GetCellType__C14MineFloorStateUiUi:
    .incbin "baserom_jp.gba", 0xA249C, 0xA24B0 - 0xA249C
    .global DigSoil__14MineFloorStateUiUiR18GameStateSaveImage
    .thumb_func
DigSoil__14MineFloorStateUiUiR18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0xA24B0, 0xA257C - 0xA24B0
    .global BreakRock__14MineFloorStateUiUiR18GameStateSaveImage
    .thumb_func
BreakRock__14MineFloorStateUiUiR18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0xA257C, 0xA2C80 - 0xA257C
    .global GetCellTilemap__C14MineFloorStateUiUi
    .thumb_func
GetCellTilemap__C14MineFloorStateUiUi:
    .incbin "baserom_jp.gba", 0xA2C80, 0xA2CC0 - 0xA2C80
    .word gMineFloorSoilTilemap
    .incbin "baserom_jp.gba", 0xA2CC4, 0xA2CC8 - 0xA2CC4
    .word gMineFloorDugSoilTilemap
    .incbin "baserom_jp.gba", 0xA2CCC, 0xA2CD0 - 0xA2CCC
    .word gMineFloorDownLadderTilemap
    .incbin "baserom_jp.gba", 0xA2CD4, 0xA2CD8 - 0xA2CD4
    .word gMineFloorUpLadderTilemap
    .incbin "baserom_jp.gba", 0xA2CDC, 0xA2CE0 - 0xA2CDC
    .word gMineFloorRockTilemap
    .incbin "baserom_jp.gba", 0xA2CE4, 0xA2E1C - 0xA2CE4
    .word gLakeMineBuriedItemWeights
    .word gLakeMineBuriedItemCodes
    .word gLakeMineRockItemWeights
    .word gLakeMineRockItemCodes
    .incbin "baserom_jp.gba", 0xA2E2C, 0xA2E98 - 0xA2E2C
    .word gSpringMineBuriedItemWeights
    .word gSpringMineBuriedItemCodes
    .word gSpringMineRockItemWeights
    .word gSpringMineRockItemCodes
    .incbin "baserom_jp.gba", 0xA2EA8, 0xA306C - 0xA2EA8
    .global GetLove__C8Bachelor
    .thumb_func
GetLove__C8Bachelor:
    .incbin "baserom_jp.gba", 0xA306C, 0xA3080 - 0xA306C
    .global GetRivalEventCount__C8Bachelor
    .thumb_func
GetRivalEventCount__C8Bachelor:
    .incbin "baserom_jp.gba", 0xA3080, 0xA3088 - 0xA3080
    .global GetDaysSinceRivalEvent__C8Bachelor
    .thumb_func
GetDaysSinceRivalEvent__C8Bachelor:
    .incbin "baserom_jp.gba", 0xA3088, 0xA3460 - 0xA3088
    .word gHarvestSpriteHutPositions
    .incbin "baserom_jp.gba", 0xA3464, 0xA363C - 0xA3464
    .word gText_CharacterName_Empty
    .incbin "baserom_jp.gba", 0xA3640, 0xA369C - 0xA3640
    .word gText_CharacterName_Empty
    .incbin "baserom_jp.gba", 0xA36A0, 0xA373C - 0xA36A0
    .global GetConstruction__C4Gotz
    .thumb_func
GetConstruction__C4Gotz:
    .incbin "baserom_jp.gba", 0xA373C, 0xA3744 - 0xA373C
    .global IsConstructionComplete__C4Gotz
    .thumb_func
IsConstructionComplete__C4Gotz:
    .incbin "baserom_jp.gba", 0xA3744, 0xA37A8 - 0xA3744
    .global FinishConstruction__4Gotz
    .thumb_func
FinishConstruction__4Gotz:
    .incbin "baserom_jp.gba", 0xA37A8, 0xA381C - 0xA37A8
    .global UpdateConstructionWorksite__4Gotz
    .thumb_func
UpdateConstructionWorksite__4Gotz:
    .incbin "baserom_jp.gba", 0xA381C, 0xA38AC - 0xA381C
    .global GetOrder__C7Saibara
    .thumb_func
GetOrder__C7Saibara:
    .incbin "baserom_jp.gba", 0xA38AC, 0xA38B4 - 0xA38AC
    .global IsOrderComplete__C7Saibara
    .thumb_func
IsOrderComplete__C7Saibara:
    .incbin "baserom_jp.gba", 0xA38B4, 0xA3ABC - 0xA38B4
    .global __13NpcCollection
    .thumb_func
__13NpcCollection:
    .incbin "baserom_jp.gba", 0xA3ABC, 0xA49DC - 0xA3ABC
    .global GetCharacterName__C13NpcCollectionUi
    .thumb_func
GetCharacterName__C13NpcCollectionUi:
    .incbin "baserom_jp.gba", 0xA49DC, 0xA49F0 - 0xA49DC
    .word gText_CharacterName_Empty
    .incbin "baserom_jp.gba", 0xA49F4, 0xA4A10 - 0xA49F4
    .word gCharacterNameEntries
    .incbin "baserom_jp.gba", 0xA4A14, 0xA4B78 - 0xA4A14
    .word gCharacterNameEntries
    .incbin "baserom_jp.gba", 0xA4B7C, 0xA4BCC - 0xA4B7C
    .word gCharacterNameEntries
    .incbin "baserom_jp.gba", 0xA4BD0, 0xA4FD4 - 0xA4BD0
    .global GetPartnerCharacterId__C13NpcCollection
    .thumb_func
GetPartnerCharacterId__C13NpcCollection:
    .incbin "baserom_jp.gba", 0xA4FD4, 0xA51E8 - 0xA4FD4
    .global CreateChild__13NpcCollectionRC8GameDate
    .thumb_func
CreateChild__13NpcCollectionRC8GameDate:
    .incbin "baserom_jp.gba", 0xA51E8, 0xA5478 - 0xA51E8
    .global GetBachelor__13NpcCollectionUi
    .thumb_func
GetBachelor__13NpcCollectionUi:
    .incbin "baserom_jp.gba", 0xA5478, 0xA5618 - 0xA5478
    .global GetChild__13NpcCollection
    .thumb_func
GetChild__13NpcCollection:
    .incbin "baserom_jp.gba", 0xA5618, 0xA5630 - 0xA5618
    .global RecordChurchVisit__13NpcCollection
    .thumb_func
RecordChurchVisit__13NpcCollection:
    .incbin "baserom_jp.gba", 0xA5630, 0xA56E8 - 0xA5630
    .global GetSouthTownNpcLocation1__13NpcCollectionUi
    .thumb_func
GetSouthTownNpcLocation1__13NpcCollectionUi:
    .incbin "baserom_jp.gba", 0xA56E8, 0xA5704 - 0xA56E8
    .global GetSouthTownNpcLocation2__13NpcCollectionUi
    .thumb_func
GetSouthTownNpcLocation2__13NpcCollectionUi:
    .incbin "baserom_jp.gba", 0xA5704, 0xA5720 - 0xA5704
    .global GetYodelRanchHouseNpcLocation__13NpcCollection
    .thumb_func
GetYodelRanchHouseNpcLocation__13NpcCollection:
    .incbin "baserom_jp.gba", 0xA5720, 0xA5724 - 0xA5720
    .global GetInnSecondFloorNpcLocation__13NpcCollection
    .thumb_func
GetInnSecondFloorNpcLocation__13NpcCollection:
    .incbin "baserom_jp.gba", 0xA5724, 0xA5728 - 0xA5724
    .global DayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm
    .thumb_func
DayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm:
    .incbin "baserom_jp.gba", 0xA5728, 0xA5D54 - 0xA5728
    .word gRickLoveThresholds
    .incbin "baserom_jp.gba", 0xA5D58, 0xA5DAC - 0xA5D58
    .word gCliffLoveThresholds
    .incbin "baserom_jp.gba", 0xA5DB0, 0xA5E04 - 0xA5DB0
    .word gKaiLoveThresholds
    .incbin "baserom_jp.gba", 0xA5E08, 0xA5E60 - 0xA5E08
    .word gDoctorLoveThresholds
    .incbin "baserom_jp.gba", 0xA5E64, 0xA5EB0 - 0xA5E64
    .word gGrayLoveThresholds
    .incbin "baserom_jp.gba", 0xA5EB4, 0xA5F24 - 0xA5EB4
    .word gUnk_BachelorLoveThresholds05
    .incbin "baserom_jp.gba", 0xA5F28, 0xA609C - 0xA5F28
    .word gUnk_BachelorLoveThresholds05
    .incbin "baserom_jp.gba", 0xA60A0, 0xA60A8 - 0xA60A0
    .global GetWeddingDate__C13NpcCollection
    .thumb_func
GetWeddingDate__C13NpcCollection:
    .incbin "baserom_jp.gba", 0xA60A8, 0xA60AC - 0xA60A8
    .global ApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState
    .thumb_func
ApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState:
    .incbin "baserom_jp.gba", 0xA60AC, 0xA6694 - 0xA60AC
    .global __14FieldItemState
    .thumb_func
__14FieldItemState:
    .incbin "baserom_jp.gba", 0xA6694, 0xA6698 - 0xA6694
    .global Reset__14FieldItemState
    .thumb_func
Reset__14FieldItemState:
    .incbin "baserom_jp.gba", 0xA6698, 0xA6784 - 0xA6698
    .global PickUp__14FieldItemStateUiRC3Boxi
    .thumb_func
PickUp__14FieldItemStateUiRC3Boxi:
    .incbin "baserom_jp.gba", 0xA6784, 0xA67D4 - 0xA6784
    .word gFieldItemRecords
    .incbin "baserom_jp.gba", 0xA67D8, 0xA68E0 - 0xA67D8
    .global ClearAvailability__14FieldItemStateUii
    .thumb_func
ClearAvailability__14FieldItemStateUii:
    .incbin "baserom_jp.gba", 0xA68E0, 0xA6908 - 0xA68E0
    .global GetRecord__C14FieldItemStateUi
    .thumb_func
GetRecord__C14FieldItemStateUi:
    .incbin "baserom_jp.gba", 0xA6908, 0xA6940 - 0xA6908
    .word gFieldItemRecords
    .incbin "baserom_jp.gba", 0xA6944, 0xA696C - 0xA6944
    .global Find__C14FieldItemStateUiRC3Boxi
    .thumb_func
Find__C14FieldItemStateUiRC3Boxi:
    .incbin "baserom_jp.gba", 0xA696C, 0xA6AEC - 0xA696C
    .word gFieldItemRecords
    .incbin "baserom_jp.gba", 0xA6AF0, 0xA6B20 - 0xA6AF0
    .global IsAvailable__C14FieldItemStateUii
    .thumb_func
IsAvailable__C14FieldItemStateUii:
    .incbin "baserom_jp.gba", 0xA6B20, 0xA6B40 - 0xA6B20
    .global GetResourceValue__C14FieldItemStateUi
    .thumb_func
GetResourceValue__C14FieldItemStateUi:
    .incbin "baserom_jp.gba", 0xA6B40, 0xA6C10 - 0xA6B40
    .global DecreaseResourceValue__14FieldItemStateUii
    .thumb_func
DecreaseResourceValue__14FieldItemStateUii:
    .incbin "baserom_jp.gba", 0xA6C10, 0xA70AC - 0xA6C10
    .word gCalendarUiIndexedResourceArchive
    .word gCalendarMarkerIndexedResourceArchive
    .word gUiHandCursorArchive
    .incbin "baserom_jp.gba", 0xA70B8, 0xA76C4 - 0xA70B8
    .word gText_Calendar_Festival_NewYearFestival
    .incbin "baserom_jp.gba", 0xA76C8, 0xA76D0 - 0xA76C8
    .word gText_Calendar_Festival_SpringThanksgiving
    .incbin "baserom_jp.gba", 0xA76D4, 0xA76DC - 0xA76D4
    .word gText_Calendar_Festival_SpringHorseRace
    .incbin "baserom_jp.gba", 0xA76E0, 0xA76E8 - 0xA76E0
    .word gText_Calendar_Festival_CookingFestival
    .incbin "baserom_jp.gba", 0xA76EC, 0xA76F4 - 0xA76EC
    .word gText_Calendar_Festival_BeachDay
    .incbin "baserom_jp.gba", 0xA76F8, 0xA7700 - 0xA76F8
    .word gText_Calendar_Festival_ChickenFestival
    .incbin "baserom_jp.gba", 0xA7704, 0xA770C - 0xA7704
    .word gText_Calendar_Festival_CowFestival
    .incbin "baserom_jp.gba", 0xA7710, 0xA7718 - 0xA7710
    .word gText_Calendar_Festival_FireworksFestival
    .incbin "baserom_jp.gba", 0xA771C, 0xA7724 - 0xA771C
    .word gText_Calendar_Festival_MusicFestival
    .incbin "baserom_jp.gba", 0xA7728, 0xA7730 - 0xA7728
    .word gText_Calendar_Festival_HarvestFestival
    .incbin "baserom_jp.gba", 0xA7734, 0xA773C - 0xA7734
    .word gText_Calendar_Festival_FullMoonFestival
    .incbin "baserom_jp.gba", 0xA7740, 0xA7748 - 0xA7740
    .word gText_Calendar_Festival_FallHorseRace
    .incbin "baserom_jp.gba", 0xA774C, 0xA7754 - 0xA774C
    .word gText_Calendar_Festival_SheepFestival
    .incbin "baserom_jp.gba", 0xA7758, 0xA7760 - 0xA7758
    .word gText_Calendar_Festival_PumpkinFestival
    .incbin "baserom_jp.gba", 0xA7764, 0xA776C - 0xA7764
    .word gText_Calendar_Festival_WinterThanksgiving
    .incbin "baserom_jp.gba", 0xA7770, 0xA7778 - 0xA7770
    .word gText_Calendar_Festival_StarryNightFestival
    .incbin "baserom_jp.gba", 0xA777C, 0xA7784 - 0xA777C
    .word gText_Calendar_Festival_YearEndGathering
    .incbin "baserom_jp.gba", 0xA7788, 0xA77B0 - 0xA7788
    .word gText_Calendar_Festival_Marriage
    .incbin "baserom_jp.gba", 0xA77B4, 0xA77C8 - 0xA77B4
    .word gText_Calendar_Festival_WeddingAnniversary
    .incbin "baserom_jp.gba", 0xA77CC, 0xA77EC - 0xA77CC
    .word gText_Calendar_Festival_NoPlans
    .incbin "baserom_jp.gba", 0xA77F0, 0xA7C1C - 0xA77F0
    .word gUiSceneBackgroundLayer0Tilemap
    .word gUiSceneBackgroundLayer1Tilemap
    .word gUiSceneBackgroundLayer2Tilemap
    .word gUiSceneBackgroundTiles
    .word gCalendarBackgroundPalette
    .incbin "baserom_jp.gba", 0xA7C30, 0xA7E54 - 0xA7C30
    .word gCalendarFestivalDates
    .incbin "baserom_jp.gba", 0xA7E58, 0xA8988 - 0xA7E58
    .word gText_Possessive_Horse
    .incbin "baserom_jp.gba", 0xA898C, 0xA8990 - 0xA898C
    .word gText_Possessive_Cow
    .incbin "baserom_jp.gba", 0xA8994, 0xA8998 - 0xA8994
    .word gText_Possessive_Sheep
    .incbin "baserom_jp.gba", 0xA899C, 0xA89A0 - 0xA899C
    .word gText_Possessive_Chicken
    .incbin "baserom_jp.gba", 0xA89A4, 0xA89A8 - 0xA89A4
    .word gText_Possessive_Child
    .incbin "baserom_jp.gba", 0xA89AC, 0xA89B0 - 0xA89AC
    .word gText_Possessive_Player
    .incbin "baserom_jp.gba", 0xA89B4, 0xA8B98 - 0xA89B4
    .word gFishingBiteDelaySeconds
    .incbin "baserom_jp.gba", 0xA8B9C, 0xA8C30 - 0xA8B9C
    .word gText_Fishing_NoCatch
    .word gFishingCatchCategoryWeights
    .incbin "baserom_jp.gba", 0xA8C38, 0xA8CC8 - 0xA8C38
    .word gFishingCatchConfigurations + 2
    .incbin "baserom_jp.gba", 0xA8CCC, 0xA8CD4 - 0xA8CCC
    .word gFishingCatchConfigurations + 9
    .incbin "baserom_jp.gba", 0xA8CD8, 0xA8CE0 - 0xA8CD8
    .word gFishingCatchConfigurations + 16
    .incbin "baserom_jp.gba", 0xA8CE4, 0xA8D40 - 0xA8CE4
    .word gFishingCatchConfigurations + 23
    .incbin "baserom_jp.gba", 0xA8D44, 0xA9114 - 0xA8D44
    .word gFishingCatchArticleIds
    .incbin "baserom_jp.gba", 0xA9118, 0xA9174 - 0xA9118
    .word gFishingCatchConfigurations
    .incbin "baserom_jp.gba", 0xA9178, 0xA921C - 0xA9178
    .global GetFishingArea
    .thumb_func
GetFishingArea:
    .incbin "baserom_jp.gba", 0xA921C, 0xA92A8 - 0xA921C
    .word gFishingAreaBoundaries
    .incbin "baserom_jp.gba", 0xA92AC, 0xA92C4 - 0xA92AC
    .global GetTimeOfDayTransitionValue
    .thumb_func
GetTimeOfDayTransitionValue:
    .incbin "baserom_jp.gba", 0xA92C4, 0xA92FC - 0xA92C4
    .word gTimeOfDayTransitionTables
    .incbin "baserom_jp.gba", 0xA9300, 0xA930C - 0xA9300
    .global GetMapData
    .thumb_func
GetMapData:
    .incbin "baserom_jp.gba", 0xA930C, 0xA931C - 0xA930C
    .word gMapData
    .incbin "baserom_jp.gba", 0xA9320, 0xA93B4 - 0xA9320
    .global __19GameSceneSpriteBaseP14GameObjectBaseUii
    .thumb_func
__19GameSceneSpriteBaseP14GameObjectBaseUii:
    .incbin "baserom_jp.gba", 0xA93B4, 0xA9428 - 0xA93B4
    .global _._19GameSceneSpriteBase
    .thumb_func
_._19GameSceneSpriteBase:
    .incbin "baserom_jp.gba", 0xA9428, 0xA9480 - 0xA9428
    .global QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange
    .thumb_func
QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange:
    .incbin "baserom_jp.gba", 0xA9480, 0xA95B8 - 0xA9480
    .global UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc
    .thumb_func
UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc:
    .incbin "baserom_jp.gba", 0xA95B8, 0xA9674 - 0xA95B8
    .global __22GameSceneIndexedSpriteP23IndexedResourceProviderUiP14GameObjectBaseUiib
    .thumb_func
__22GameSceneIndexedSpriteP23IndexedResourceProviderUiP14GameObjectBaseUiib:
    .incbin "baserom_jp.gba", 0xA9674, 0xA9A00 - 0xA9674
    .word gMothersHillWaterSurfaceTileAnimation
    .word gMothersHillWaterfallTileAnimation
    .word gMothersHillHotSpringTileAnimation
    .incbin "baserom_jp.gba", 0xA9A0C, 0xA9A60 - 0xA9A0C
    .word gMothersHillWaterSurfaceWinterTileAnimation
    .word gMothersHillWaterfallWinterTileAnimation
    .word gMothersHillHotSpringWinterTileAnimation
    .incbin "baserom_jp.gba", 0xA9A6C, 0xA9A88 - 0xA9A6C
    .word gLakeMineEntranceWaterTileAnimation
    .incbin "baserom_jp.gba", 0xA9A8C, 0xA9AA8 - 0xA9A8C
    .word gChurchSideWallTileAnimation
    .incbin "baserom_jp.gba", 0xA9AAC, 0xA9AC8 - 0xA9AAC
    .word gMineralBeachSurfTileAnimation
    .incbin "baserom_jp.gba", 0xA9ACC, 0xA9AE8 - 0xA9ACC
    .word gMineralBeachSurfWinterTileAnimation
    .incbin "baserom_jp.gba", 0xA9AEC, 0xA9B14 - 0xA9AEC
    .word gSouthTownRiverTileAnimation
    .word gSouthTownRiversidePlatformTileAnimation
    .incbin "baserom_jp.gba", 0xA9B1C, 0xA9B44 - 0xA9B1C
    .word gSouthTownRiverWinterTileAnimation
    .word gSouthTownRiversidePlatformWinterTileAnimation
    .incbin "baserom_jp.gba", 0xA9B4C, 0xA9B74 - 0xA9B4C
    .word gFarmRiverTileAnimation
    .word gFarmWestRiverbankTileAnimation
    .incbin "baserom_jp.gba", 0xA9B7C, 0xA9BBC - 0xA9B7C
    .word gFarmRiverWinterTileAnimation
    .word gFarmWestRiverbankWinterTileAnimation
    .incbin "baserom_jp.gba", 0xA9BC4, 0xA9CF0 - 0xA9BC4
    .word gWorldMapViewportControlRegisters
    .word gWorldMapViewportPriorities
    .word gWorldMapViewportScreenBlocks
    .word gWorldMapViewportHorizontalScrollRegisters
    .word gWorldMapViewportVerticalScrollRegisters
    .incbin "baserom_jp.gba", 0xA9D04, 0xAA00C - 0xA9D04
    .word gMothersHillWaterSurfaceTileAnimation
    .word gMothersHillWaterfallTileAnimation
    .word gMothersHillHotSpringTileAnimation
    .incbin "baserom_jp.gba", 0xAA018, 0xAA090 - 0xAA018
    .word gMothersHillWaterSurfaceWinterTileAnimation
    .word gMothersHillWaterfallWinterTileAnimation
    .word gMothersHillHotSpringWinterTileAnimation
    .incbin "baserom_jp.gba", 0xAA09C, 0xAA0A4 - 0xAA09C
    .word gLakeMineEntranceWaterTileAnimation
    .incbin "baserom_jp.gba", 0xAA0A8, 0xAA0B0 - 0xAA0A8
    .word gChurchSideWallTileAnimation
    .incbin "baserom_jp.gba", 0xAA0B4, 0xAA0BC - 0xAA0B4
    .word gMineralBeachSurfTileAnimation
    .incbin "baserom_jp.gba", 0xAA0C0, 0xAA0C8 - 0xAA0C0
    .word gMineralBeachSurfWinterTileAnimation
    .incbin "baserom_jp.gba", 0xAA0CC, 0xAA10C - 0xAA0CC
    .word gSouthTownRiverTileAnimation
    .word gSouthTownRiversidePlatformTileAnimation
    .incbin "baserom_jp.gba", 0xAA114, 0xAA154 - 0xAA114
    .word gSouthTownRiverWinterTileAnimation
    .word gSouthTownRiversidePlatformWinterTileAnimation
    .incbin "baserom_jp.gba", 0xAA15C, 0xAA180 - 0xAA15C
    .word gFarmShipmentBoxDepositTilePatch
    .incbin "baserom_jp.gba", 0xAA184, 0xAA1D4 - 0xAA184
    .word gFarmShipmentBoxDepositTilePatch
    .word gFarmRiverTileAnimation
    .word gFarmWestRiverbankTileAnimation
    .incbin "baserom_jp.gba", 0xAA1E0, 0xAA204 - 0xAA1E0
    .word gFarmShipmentBoxDepositWinterTilePatch
    .incbin "baserom_jp.gba", 0xAA208, 0xAA28C - 0xAA208
    .word gFarmShipmentBoxDepositWinterTilePatch
    .word gFarmRiverWinterTileAnimation
    .word gFarmWestRiverbankWinterTileAnimation
    .incbin "baserom_jp.gba", 0xAA298, 0xAA2BC - 0xAA298
    .word gIndoorShipmentBoxDepositTilePatch
    .incbin "baserom_jp.gba", 0xAA2C0, 0xAA2E0 - 0xAA2C0
    .word gIndoorShipmentBoxDepositTilePatch
    .incbin "baserom_jp.gba", 0xAA2E4, 0xAA350 - 0xAA2E4
    .global SetLocation__17GameSceneWorldMapRC8LocationiUiUi
    .thumb_func
SetLocation__17GameSceneWorldMapRC8LocationiUiUi:
    .incbin "baserom_jp.gba", 0xAA350, 0xAA5D4 - 0xAA350
    .global SetWorldMapCameraPosition
    .thumb_func
SetWorldMapCameraPosition:
    .incbin "baserom_jp.gba", 0xAA5D4, 0xAA630 - 0xAA5D4
    .global PanWorldMapCameraTo
    .thumb_func
PanWorldMapCameraTo:
    .incbin "baserom_jp.gba", 0xAA630, 0xAA710 - 0xAA630
    .global IsWorldMapCameraMovementComplete
    .thumb_func
IsWorldMapCameraMovementComplete:
    .incbin "baserom_jp.gba", 0xAA710, 0xAA988 - 0xAA710
    .global SetWorldMapTimeOfDayPalette
    .thumb_func
SetWorldMapTimeOfDayPalette:
    .incbin "baserom_jp.gba", 0xAA988, 0xAAA70 - 0xAA988
    .global BlendTimeOfDayPalettes__17GameSceneWorldMapUiUi
    .thumb_func
BlendTimeOfDayPalettes__17GameSceneWorldMapUiUi:
    .incbin "baserom_jp.gba", 0xAAA70, 0xAAB2C - 0xAAA70
    .global CanLeaveBeachFootprints
    .thumb_func
CanLeaveBeachFootprints:
    .incbin "baserom_jp.gba", 0xAAB2C, 0xAABEC - 0xAAB2C
    .global ClearWorldMapTileRectangle
    .thumb_func
ClearWorldMapTileRectangle:
    .incbin "baserom_jp.gba", 0xAABEC, 0xAAC90 - 0xAABEC
    .global StartWorldMapShipmentBoxAnimation
    .thumb_func
StartWorldMapShipmentBoxAnimation:
    .incbin "baserom_jp.gba", 0xAAC90, 0xAAC98 - 0xAAC90
    .global RefreshCoopFeedTrough
    .thumb_func
RefreshCoopFeedTrough:
    .incbin "baserom_jp.gba", 0xAAC98, 0xAACC0 - 0xAAC98
    .word gCoopFeedTroughPatch
    .word gFieldRenderPatchArgumentData
    .incbin "baserom_jp.gba", 0xAACC8, 0xAACE8 - 0xAACC8
    .word gCoopFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 8
    .global RefreshBarnFeedTrough
    .thumb_func
RefreshBarnFeedTrough:
    .incbin "baserom_jp.gba", 0xAACF0, 0xAAD28 - 0xAACF0
    .word gBarnFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 12
    .incbin "baserom_jp.gba", 0xAAD30, 0xAAD38 - 0xAAD30
    .word gBarnFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 44
    .incbin "baserom_jp.gba", 0xAAD40, 0xAAD5C - 0xAAD40
    .word gBarnFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 12
    .incbin "baserom_jp.gba", 0xAAD64, 0xAAD7C - 0xAAD64
    .word gBarnFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 60
    .incbin "baserom_jp.gba", 0xAAD84, 0xAADA4 - 0xAAD84
    .word gBarnFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 92
    .global PrepareWorldMapClockMenu
    .thumb_func
PrepareWorldMapClockMenu:
    .incbin "baserom_jp.gba", 0xAADAC, 0xAADD0 - 0xAADAC
    .word gFarmHouseClockMenuPatch
    .incbin "baserom_jp.gba", 0xAADD4, 0xAADE4 - 0xAADD4
    .word gFarmHouseClockMenuPatch
    .incbin "baserom_jp.gba", 0xAADE8, 0xAAE04 - 0xAADE8
    .word gFarmHouseClockMenuPatch
    .global RestoreWorldMapAfterClockMenu
    .thumb_func
RestoreWorldMapAfterClockMenu:
    .incbin "baserom_jp.gba", 0xAAE08, 0xAAE2C - 0xAAE08
    .word gFarmHouseClockRestorePatch
    .incbin "baserom_jp.gba", 0xAAE30, 0xAAE40 - 0xAAE30
    .word gFarmHouseClockRestorePatch
    .incbin "baserom_jp.gba", 0xAAE44, 0xAAE60 - 0xAAE44
    .word gFarmHouseClockRestorePatch
    .global PrepareWorldMapCookingMenu
    .thumb_func
PrepareWorldMapCookingMenu:
    .incbin "baserom_jp.gba", 0xAAE64, 0xAAE84 - 0xAAE64
    .word gFarmHouseCookingMenuPatch
    .incbin "baserom_jp.gba", 0xAAE88, 0xAAEA4 - 0xAAE88
    .word gFarmHouseCookingMenuPatch
    .global RestoreWorldMapAfterCookingMenu
    .thumb_func
RestoreWorldMapAfterCookingMenu:
    .incbin "baserom_jp.gba", 0xAAEA8, 0xAAEC8 - 0xAAEA8
    .word gFarmHouseCookingRestorePatch
    .incbin "baserom_jp.gba", 0xAAECC, 0xAAEE8 - 0xAAECC
    .word gFarmHouseCookingRestorePatch
    .global PrepareWorldMapRecipeMenu
    .thumb_func
PrepareWorldMapRecipeMenu:
    .incbin "baserom_jp.gba", 0xAAEEC, 0xAAF0C - 0xAAEEC
    .word gFarmHouseRecipeMenuPatch
    .incbin "baserom_jp.gba", 0xAAF10, 0xAAF2C - 0xAAF10
    .word gFarmHouseRecipeMenuPatch
    .global RestoreWorldMapAfterRecipeMenu
    .thumb_func
RestoreWorldMapAfterRecipeMenu:
    .incbin "baserom_jp.gba", 0xAAF30, 0xAAF50 - 0xAAF30
    .word gFarmHouseRecipeRestorePatch
    .incbin "baserom_jp.gba", 0xAAF54, 0xAAF70 - 0xAAF54
    .word gFarmHouseRecipeRestorePatch
    .global ShowWorldMapEmptyRecordPlayer
    .thumb_func
ShowWorldMapEmptyRecordPlayer:
    .incbin "baserom_jp.gba", 0xAAF74, 0xAAF98 - 0xAAF74
    .word gFarmHouseRecordPlayerEmptyPatch
    .incbin "baserom_jp.gba", 0xAAF9C, 0xAAFAC - 0xAAF9C
    .word gFarmHouseRecordPlayerEmptyPatch
    .incbin "baserom_jp.gba", 0xAAFB0, 0xAAFCC - 0xAAFB0
    .word gFarmHouseRecordPlayerEmptyPatch
    .global ShowWorldMapRecordPlayerWithAlbum
    .thumb_func
ShowWorldMapRecordPlayerWithAlbum:
    .incbin "baserom_jp.gba", 0xAAFD0, 0xAAFF4 - 0xAAFD0
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .incbin "baserom_jp.gba", 0xAAFF8, 0xAB008 - 0xAAFF8
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .incbin "baserom_jp.gba", 0xAB00C, 0xAB028 - 0xAB00C
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .global RefreshWorldMapCoopIncubator
    .thumb_func
RefreshWorldMapCoopIncubator:
    .incbin "baserom_jp.gba", 0xAB02C, 0xAB054 - 0xAB02C
    .word gCoopIncubatorPatch
    .incbin "baserom_jp.gba", 0xAB058, 0xAB068 - 0xAB058
    .word gCoopIncubatorPatch
    .incbin "baserom_jp.gba", 0xAB06C, 0xAB090 - 0xAB06C
    .word gCoopIncubatorPatch
    .incbin "baserom_jp.gba", 0xAB094, 0xAB0E8 - 0xAB094
    .global __17GameSceneSavedMapP18GameStateSaveImage
    .thumb_func
__17GameSceneSavedMapP18GameStateSaveImage:
    .incbin "baserom_jp.gba", 0xAB0E8, 0xAB190 - 0xAB0E8
    .word gRoseSquareHarvestFestivalSoupAnimation
    .word gRoseSquareHarvestFestivalFireAnimation
    .incbin "baserom_jp.gba", 0xAB198, 0xAB1F0 - 0xAB198
    .word gFarmhouseStockingTilePatch
    .incbin "baserom_jp.gba", 0xAB1F4, 0xAB1FC - 0xAB1F4
    .word gFarmhouseStockingTilePatch
    .incbin "baserom_jp.gba", 0xAB200, 0xAB210 - 0xAB200
    .word gFarmhouseStockingTilePatch
    .incbin "baserom_jp.gba", 0xAB214, 0xAB2AC - 0xAB214
    .word gRoseSquareHarvestFestivalSoupAnimation
    .word gRoseSquareHarvestFestivalFireAnimation
    .incbin "baserom_jp.gba", 0xAB2B4, 0xAB358 - 0xAB2B4
    .word gMineralBeachFrisbeeCounterPatch
    .incbin "baserom_jp.gba", 0xAB35C, 0xAB4A4 - 0xAB35C
    .word gRoseSquareNewYearsEveNoodlesVisual
    .incbin "baserom_jp.gba", 0xAB4A8, 0xAB4AC - 0xAB4A8
    .word gRoseSquareHarvestFestivalVisual
    .incbin "baserom_jp.gba", 0xAB4B0, 0xAB4B8 - 0xAB4B0
    .word gRoseSquareCookingFestivalVisual
    .word gRoseSquareContestReceptionVisual
    .word gRoseSquareHorseRaceVisual
    .incbin "baserom_jp.gba", 0xAB4C4, 0xAB4C8 - 0xAB4C4
    .word gRoseSquareChickenFestivalVisual
    .incbin "baserom_jp.gba", 0xAB4CC, 0xAB4D8 - 0xAB4CC
    .word gRoseSquareRiceCakeFestivalVisual
    .incbin "baserom_jp.gba", 0xAB4DC, 0xAB604 - 0xAB4DC
    .word gMineralBeachParasolsPatch
    .word gBeachCottageExteriorPatch
    .incbin "baserom_jp.gba", 0xAB60C, 0xAB628 - 0xAB60C
    .word gBeachCottageExteriorWinterPatch
    .incbin "baserom_jp.gba", 0xAB62C, 0xAB6E8 - 0xAB62C
    .word gInn2FVanCounterPatch
    .incbin "baserom_jp.gba", 0xAB6EC, 0xAB7D8 - 0xAB6EC
    .word gSupermarketRucksackDisplayPatch
    .incbin "baserom_jp.gba", 0xAB7DC, 0xAB824 - 0xAB7DC
    .word gSupermarketRucksackDisplayPatch
    .word gSupermarketBlueFeatherDisplayPatch
    .incbin "baserom_jp.gba", 0xAB82C, 0xAB838 - 0xAB82C
    .word gSupermarketSpringDisplayPatch
    .incbin "baserom_jp.gba", 0xAB83C, 0xAB840 - 0xAB83C
    .word gSupermarketSummerDisplayPatch
    .incbin "baserom_jp.gba", 0xAB844, 0xAB854 - 0xAB844
    .word gSupermarketFallDisplayPatch
    .incbin "baserom_jp.gba", 0xAB858, 0xAB870 - 0xAB858
    .word gTownCottageExteriorPatch
    .incbin "baserom_jp.gba", 0xAB874, 0xAB898 - 0xAB874
    .word gTownCottageExteriorWinterPatch
    .incbin "baserom_jp.gba", 0xAB89C, 0xAB970 - 0xAB89C
    .word gFarmHouseLevel0Patch
    .incbin "baserom_jp.gba", 0xAB974, 0xAB984 - 0xAB974
    .word gFarmHouseLevel1Patch
    .incbin "baserom_jp.gba", 0xAB988, 0xAB9AC - 0xAB988
    .word gFarmHouseLevel2Patch
    .incbin "baserom_jp.gba", 0xAB9B0, 0xAB9C0 - 0xAB9B0
    .word gBarnLevel0Patch
    .incbin "baserom_jp.gba", 0xAB9C4, 0xAB9E8 - 0xAB9C4
    .word gBarnLevel1Patch
    .incbin "baserom_jp.gba", 0xAB9EC, 0xAB9F0 - 0xAB9EC
    .word gCoopLevel0Patch
    .incbin "baserom_jp.gba", 0xAB9F4, 0xAB9F8 - 0xAB9F4
    .word gCoopLevel1Patch
    .incbin "baserom_jp.gba", 0xAB9FC, 0xABAD0 - 0xAB9FC
    .word gFarmHouseLevel0WinterPatch
    .incbin "baserom_jp.gba", 0xABAD4, 0xABAE4 - 0xABAD4
    .word gFarmHouseLevel1WinterPatch
    .incbin "baserom_jp.gba", 0xABAE8, 0xABB0C - 0xABAE8
    .word gFarmHouseLevel2WinterPatch
    .incbin "baserom_jp.gba", 0xABB10, 0xABB20 - 0xABB10
    .word gBarnLevel0WinterPatch
    .incbin "baserom_jp.gba", 0xABB24, 0xABB48 - 0xABB24
    .word gBarnLevel1WinterPatch
    .incbin "baserom_jp.gba", 0xABB4C, 0xABB50 - 0xABB4C
    .word gCoopLevel0WinterPatch
    .incbin "baserom_jp.gba", 0xABB54, 0xABB64 - 0xABB54
    .word gCoopLevel1WinterPatch
    .incbin "baserom_jp.gba", 0xABB68, 0xABB94 - 0xABB68
    .word gFarmHouseClockRestorePatch
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .incbin "baserom_jp.gba", 0xABB9C, 0xABBAC - 0xABB9C
    .word gFarmHouseRecordPlayerEmptyPatch
    .incbin "baserom_jp.gba", 0xABBB0, 0xABC14 - 0xABBB0
    .word gFarmHouseRecordPlayerAbsentPatch
    .word gFarmHouseVasePatch
    .word gFarmHouseMirrorPatch
    .word gFarmHouseClockPatch
    .incbin "baserom_jp.gba", 0xABC24, 0xABCA0 - 0xABC24
    .word gFarmHouseClockRestorePatch
    .word gFarmHouseKitchenPatch
    .word gFarmHouseCookingRestorePatch
    .word gFarmHouseRecipeRestorePatch
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .incbin "baserom_jp.gba", 0xABCB4, 0xABCC4 - 0xABCB4
    .word gFarmHouseRecordPlayerEmptyPatch
    .incbin "baserom_jp.gba", 0xABCC8, 0xABD4C - 0xABCC8
    .word gFarmHouseRecordPlayerAbsentPatch
    .word gFarmHouseCarpetPatch
    .word gFarmHouseVasePatch
    .word gFarmHouseMirrorPatch
    .word gFarmHouseClockPatch
    .incbin "baserom_jp.gba", 0xABD60, 0xABDDC - 0xABD60
    .word gFarmHouseClockRestorePatch
    .word gFarmHouseKitchenPatch
    .word gFarmHouseCookingRestorePatch
    .word gFarmHouseRecipeRestorePatch
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .incbin "baserom_jp.gba", 0xABDF0, 0xABE00 - 0xABDF0
    .word gFarmHouseRecordPlayerEmptyPatch
    .incbin "baserom_jp.gba", 0xABE04, 0xABEC8 - 0xABE04
    .word gFarmHouseRecordPlayerAbsentPatch
    .word gFarmHouseFireplacePatch
    .word gFarmHouseLargeBedPatch
    .word gFarmHouseCarpetPatch
    .word gFarmHouseVasePatch
    .word gFarmHouseMirrorPatch
    .word gFarmHouseClockPatch
    .incbin "baserom_jp.gba", 0xABEE4, 0xABFBC - 0xABEE4
    .word gCoopMayonnaiseMakerPatch
    .incbin "baserom_jp.gba", 0xABFC0, 0xAC0A4 - 0xABFC0
    .word gBarnCheeseMakerPatch
    .word gBarnYarnMakerPatch
    .incbin "baserom_jp.gba", 0xAC0AC, 0xAC0C8 - 0xAC0AC
    .word gMountainCottageExteriorPatch
    .incbin "baserom_jp.gba", 0xAC0CC, 0xAC108 - 0xAC0CC
    .word gMothersHillFrozenLakePatch
    .word gMountainCottageExteriorWinterPatch
    .incbin "baserom_jp.gba", 0xAC110, 0xAC154 - 0xAC110
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0xAC158, 0xACD54 - 0xAC158
    .word gFarmNonWinterFieldBaseTiles
    .incbin "baserom_jp.gba", 0xACD58, 0xACE7C - 0xACD58
    .word gFarmSpringFieldDetailTiles
    .incbin "baserom_jp.gba", 0xACE80, 0xACF68 - 0xACE80
    .word gFarmSummerFieldDetailTiles
    .incbin "baserom_jp.gba", 0xACF6C, 0xAD070 - 0xACF6C
    .word gFarmFallFieldDetailTiles
    .incbin "baserom_jp.gba", 0xAD074, 0xAD2A4 - 0xAD074
    .word gFarmShipmentBoxDepositTilePatch
    .word gFarmMailboxStyleTilePatch
    .word gFarmMailboxStylePaletteBanks
    .word gFarmDoghouseStyleTilePatch
    .word gFarmDoghouseStylePaletteBanks
    .word gFarmHouseWindowStyleTilePatch
    .incbin "baserom_jp.gba", 0xAD2BC, 0xAD2FC - 0xAD2BC
    .word gFarmWinterFieldBaseTiles
    .incbin "baserom_jp.gba", 0xAD300, 0xAD558 - 0xAD300
    .word gFarmShipmentBoxDepositWinterTilePatch
    .word gFarmWinterMailboxStyleTilePatch
    .word gFarmWinterMailboxStylePaletteBanks
    .word gFarmWinterDoghouseStyleTilePatch
    .word gFarmDoghouseStylePaletteBanks
    .word gFarmWinterHouseWindowStyleTilePatch
    .incbin "baserom_jp.gba", 0xAD570, 0xADEB8 - 0xAD570
    .word gIndoorShipmentBoxDepositTilePatch
    .incbin "baserom_jp.gba", 0xADEBC, 0xAE110 - 0xADEBC
    .word gRoseSquareNewYearsEveNoodlesVisual
    .word gRoseSquareHarvestFestivalVisual
    .word gRoseSquareCookingFestivalVisual
    .word gRoseSquareContestReceptionVisual
    .word gRoseSquareHorseRaceVisual
    .word gRoseSquareChickenFestivalVisual
    .word gRoseSquareRiceCakeFestivalVisual
    .incbin "baserom_jp.gba", 0xAE12C, 0xAE278 - 0xAE12C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0xAE27C, 0xAE2D0 - 0xAE27C
    .word gSummitBadWeatherDayPaletteLz
    .incbin "baserom_jp.gba", 0xAE2D4, 0xAE2E8 - 0xAE2D4
    .word gSummitBadWeatherNightPaletteLz
    .incbin "baserom_jp.gba", 0xAE2EC, 0xAE300 - 0xAE2EC
    .word gSummitNewYearSunrisePaletteLz
    .incbin "baserom_jp.gba", 0xAE304, 0xAE324 - 0xAE304
    .word gSummitWinterBadWeatherDayPaletteLz
    .incbin "baserom_jp.gba", 0xAE328, 0xAE33C - 0xAE328
    .word gSummitWinterBadWeatherNightPaletteLz
    .incbin "baserom_jp.gba", 0xAE340, 0xAE478 - 0xAE340
    .word gFarmDayPalette
    .incbin "baserom_jp.gba", 0xAE47C, 0xAE4A4 - 0xAE47C
    .word gFarmNightPalette
    .incbin "baserom_jp.gba", 0xAE4A8, 0xAE4BC - 0xAE4A8
    .word gFarmSpringPalette
    .incbin "baserom_jp.gba", 0xAE4C0, 0xAE4D4 - 0xAE4C0
    .word gFarmSummerPalette
    .incbin "baserom_jp.gba", 0xAE4D8, 0xAE554 - 0xAE4D8
    .word gFarmFallPalette
    .incbin "baserom_jp.gba", 0xAE558, 0xAE5E4 - 0xAE558
    .word gFarmWinterPalette
    .incbin "baserom_jp.gba", 0xAE5E8, 0xAE608 - 0xAE5E8
    .word gForestSpringDayPalette
    .incbin "baserom_jp.gba", 0xAE60C, 0xAE624 - 0xAE60C
    .word gForestFallDayPalette
    .incbin "baserom_jp.gba", 0xAE628, 0xAE650 - 0xAE628
    .word gForestSpringNightPalette
    .incbin "baserom_jp.gba", 0xAE654, 0xAE66C - 0xAE654
    .word gForestFallNightPalette
    .incbin "baserom_jp.gba", 0xAE670, 0xAED5C - 0xAE670
    .word gRoseSquareNewYearsEveNoodlesVisual
    .word gRoseSquareHarvestFestivalVisual
    .word gRoseSquareCookingFestivalVisual
    .word gRoseSquareContestReceptionVisual
    .word gRoseSquareHorseRaceVisual
    .word gRoseSquareChickenFestivalVisual
    .incbin "baserom_jp.gba", 0xAED74, 0xAEEEC - 0xAED74
    .word gRoseSquareRiceCakeFestivalVisual
    .word gRoseSquareCookingFestivalVisual
    .incbin "baserom_jp.gba", 0xAEEF4, 0xAF1C8 - 0xAEEF4
    .global RefreshMineCellTiles
    .thumb_func
RefreshMineCellTiles:
    .incbin "baserom_jp.gba", 0xAF1C8, 0xAF358 - 0xAF1C8
    .global RefreshFieldPlotTiles
    .thumb_func
RefreshFieldPlotTiles:
    .incbin "baserom_jp.gba", 0xAF358, 0xAF4D8 - 0xAF358
    .global RefreshWorldDoorPatch
    .thumb_func
RefreshWorldDoorPatch:
    .incbin "baserom_jp.gba", 0xAF4D8, 0xAF524 - 0xAF4D8
    .global ClearSupermarketRucksackDisplay
    .thumb_func
ClearSupermarketRucksackDisplay:
    .incbin "baserom_jp.gba", 0xAF524, 0xAF540 - 0xAF524
    .word gSupermarketEmptyItemDisplayPatch
    .global ClearSupermarketBlueFeatherDisplay
    .thumb_func
ClearSupermarketBlueFeatherDisplay:
    .incbin "baserom_jp.gba", 0xAF544, 0xAF560 - 0xAF544
    .word gSupermarketEmptyItemDisplayPatch
    .global QueueFarmhouseStockingTileRefresh
    .thumb_func
QueueFarmhouseStockingTileRefresh:
    .incbin "baserom_jp.gba", 0xAF564, 0xAF64C - 0xAF564
    .word gMarriageCandidateCharacterIds
    .incbin "baserom_jp.gba", 0xAF650, 0xAF720 - 0xAF650
    .word gMothersHillMiddleLargeStoneTilemap
    .incbin "baserom_jp.gba", 0xAF724, 0xAF734 - 0xAF724
    .word gMothersHillMiddleWinterLargeStoneTilemap
    .incbin "baserom_jp.gba", 0xAF738, 0xAF760 - 0xAF738
    .word gMothersHillMiddleBranchesTilemap
    .incbin "baserom_jp.gba", 0xAF764, 0xAF768 - 0xAF764
    .word gMothersHillMiddleWinterBranchesTilemap
    .incbin "baserom_jp.gba", 0xAF76C, 0xAF774 - 0xAF76C
    .word gForestBranchesTilemap
    .incbin "baserom_jp.gba", 0xAF778, 0xAF788 - 0xAF778
    .word gForestWinterBranchesTilemap
    .incbin "baserom_jp.gba", 0xAF78C, 0xAF7B0 - 0xAF78C
    .word gMothersHillMiddleStumpTilemap
    .incbin "baserom_jp.gba", 0xAF7B4, 0xAF7B8 - 0xAF7B4
    .word gMothersHillMiddleWinterStumpTilemap
    .incbin "baserom_jp.gba", 0xAF7BC, 0xAF7C4 - 0xAF7BC
    .word gForestStumpTilemap
    .incbin "baserom_jp.gba", 0xAF7C8, 0xAF7DC - 0xAF7C8
    .word gForestWinterStumpTilemap
    .incbin "baserom_jp.gba", 0xAF7E0, 0xAF7F4 - 0xAF7E0
    .word gMothersHillMiddleHugeStoneTilemap
    .incbin "baserom_jp.gba", 0xAF7F8, 0xAF8B4 - 0xAF7F8
    .word gMothersHillMiddleWinterHugeStoneTilemap
    .incbin "baserom_jp.gba", 0xAF8B8, 0xAFA9C - 0xAF8B8
    .word gFieldRenderSeasonalRecordRanges
    .incbin "baserom_jp.gba", 0xAFAA0, 0xAFBC4 - 0xAFAA0
    .word gSavedMapFieldItemArchiveSelections
    .incbin "baserom_jp.gba", 0xAFBC8, 0xAFC54 - 0xAFBC8
    .global __18WorldSpriteEffectsP14GameObjectBasei
    .thumb_func
__18WorldSpriteEffectsP14GameObjectBasei:
    .incbin "baserom_jp.gba", 0xAFC54, 0xAFF70 - 0xAFC54
    .global _._18WorldSpriteEffects
    .thumb_func
_._18WorldSpriteEffects:
    .incbin "baserom_jp.gba", 0xAFF70, 0xB000C - 0xAFF70
    .global Update__18WorldSpriteEffects
    .thumb_func
Update__18WorldSpriteEffects:
    .incbin "baserom_jp.gba", 0xB000C, 0xB009C - 0xB000C
    .global Draw__18WorldSpriteEffectsP21WorldSpriteDrawBufferR16HardwareDmaQueue
    .thumb_func
Draw__18WorldSpriteEffectsP21WorldSpriteDrawBufferR16HardwareDmaQueue:
    .incbin "baserom_jp.gba", 0xB009C, 0xB0318 - 0xB009C
    .global SpawnWorldSpriteEffect
    .thumb_func
SpawnWorldSpriteEffect:
    .incbin "baserom_jp.gba", 0xB0318, 0xB0414 - 0xB0318
    .global RandomBelow
    .thumb_func
RandomBelow:
    .incbin "baserom_jp.gba", 0xB0414, 0xB0430 - 0xB0414
    .global GetRelativeFacing
    .thumb_func
GetRelativeFacing:
    .incbin "baserom_jp.gba", 0xB0430, 0xB04B8 - 0xB0430
    .global SelectActorBehaviorTimingIndex
    .thumb_func
SelectActorBehaviorTimingIndex:
    .incbin "baserom_jp.gba", 0xB04B8, 0xB04E8 - 0xB04B8
    .global RefreshDown__19ActorMovementBounds
    .thumb_func
RefreshDown__19ActorMovementBounds:
    .incbin "baserom_jp.gba", 0xB04E8, 0xB055C - 0xB04E8
    .global RefreshUp__19ActorMovementBounds
    .thumb_func
RefreshUp__19ActorMovementBounds:
    .incbin "baserom_jp.gba", 0xB055C, 0xB05D4 - 0xB055C
    .global RefreshLeft__19ActorMovementBounds
    .thumb_func
RefreshLeft__19ActorMovementBounds:
    .incbin "baserom_jp.gba", 0xB05D4, 0xB0650 - 0xB05D4
    .global RefreshRight__19ActorMovementBounds
    .thumb_func
RefreshRight__19ActorMovementBounds:
    .incbin "baserom_jp.gba", 0xB0650, 0xB071C - 0xB0650
    .global ClipAgainstBox__19ActorMovementBoundsRC3BoxUi
    .thumb_func
ClipAgainstBox__19ActorMovementBoundsRC3BoxUi:
    .incbin "baserom_jp.gba", 0xB071C, 0xB08CC - 0xB071C
    .global SelectApproachFacing
    .thumb_func
SelectApproachFacing:
    .incbin "baserom_jp.gba", 0xB08CC, 0xB0AE4 - 0xB08CC
    .global SelectRetreatFacing
    .thumb_func
SelectRetreatFacing:
    .incbin "baserom_jp.gba", 0xB0AE4, 0xB0CFC - 0xB0AE4
    .global IsMapTerrainBoxBlocked
    .thumb_func
IsMapTerrainBoxBlocked:
    .incbin "baserom_jp.gba", 0xB0CFC, 0xB0DB0 - 0xB0CFC
    .global ClipMapTerrainMovement
    .thumb_func
ClipMapTerrainMovement:
    .incbin "baserom_jp.gba", 0xB0DB0, 0xB125C - 0xB0DB0
    .global IsMapTerrainFootprintOnWater
    .thumb_func
IsMapTerrainFootprintOnWater:
    .incbin "baserom_jp.gba", 0xB125C, 0xB1300 - 0xB125C
    .global __18GameSceneWorldDataG22GameSceneWorldMapOwner
    .thumb_func
__18GameSceneWorldDataG22GameSceneWorldMapOwner:
    .incbin "baserom_jp.gba", 0xB1300, 0xB14B0 - 0xB1300
    .word gActorIndexedResourceArchive
    .word gCommonIndexedResourceArchive
    .word gWorldTelevisionProgramArchive
    .incbin "baserom_jp.gba", 0xB14BC, 0xB14C0 - 0xB14BC
    .word gCharacterEmotionBubbleArchive
    .word gWorldSnowSpriteArchive
    .word gWorldRainSpriteArchive
    .word gWorldMapSpriteArchive
    .word gNewYearSunriseSpriteArchive
    .word gMoonViewingSpriteArchive
    .word gEventStarSparkleSpriteArchive
    .word gEventScrollingSpriteArchive
    .incbin "baserom_jp.gba", 0xB14E0, 0xB14E8 - 0xB14E0
    .global _._18GameSceneWorldData
    .thumb_func
_._18GameSceneWorldData:
    .incbin "baserom_jp.gba", 0xB14E8, 0xB15F8 - 0xB14E8
    .global AcquirePaletteBank__21GameScenePaletteCacheUi
    .thumb_func
AcquirePaletteBank__21GameScenePaletteCacheUi:
    .incbin "baserom_jp.gba", 0xB15F8, 0xB2888 - 0xB15F8
    .word gWeddingUnavailableDates
    .incbin "baserom_jp.gba", 0xB288C, 0xB2908 - 0xB288C
    .word gPortraitIndexedResourceArchive
    .incbin "baserom_jp.gba", 0xB290C, 0xB298C - 0xB290C
    .word gPortraitIndexedResourceArchive
    .incbin "baserom_jp.gba", 0xB2990, 0xB29C8 - 0xB2990
    .word gPortraitIndexedResourceArchive
    .incbin "baserom_jp.gba", 0xB29CC, 0xB2FD0 - 0xB29CC
    .word gMinigameStartBannerArchive
    .incbin "baserom_jp.gba", 0xB2FD4, 0xB2FD8 - 0xB2FD4
    .word gMinigamePauseBannerArchive
    .word gMinigameGoldenSwirlArchive
    .incbin "baserom_jp.gba", 0xB2FE0, 0xB2FE4 - 0xB2FE0
    .word gActorIndexedResourceArchive
    .word gAnimalCareFeedSpriteArchive
    .incbin "baserom_jp.gba", 0xB2FEC, 0xB2FF0 - 0xB2FEC
    .word gCharacterEmotionBubbleArchive
    .word gMinigameClearBannerArchive
    .incbin "baserom_jp.gba", 0xB2FF8, 0xB2FFC - 0xB2FF8
    .word gMinigameMissBannerArchive
    .incbin "baserom_jp.gba", 0xB3000, 0xB3508 - 0xB3000
    .word gUiResourcePageMap0
    .word gUiResourcePageMap1
    .word gUiResourcePageTiles
    .word gUiResourcePagePalette
    .incbin "baserom_jp.gba", 0xB3518, 0xB3644 - 0xB3518
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0xB3648, 0xB447C - 0xB3648
    .word gAnimalCareInitialSpriteXPositions
    .word gAnimalCareInitialFeedPositions
    .incbin "baserom_jp.gba", 0xB4484, 0xB5684 - 0xB4484
    .word gAnimalCareInstructionPortraitOrder
    .incbin "baserom_jp.gba", 0xB5688, 0xB594C - 0xB5688
    .word gAnimalCareTutorialHungerDelays
    .word gAnimalCareTutorialFeedingOrder
    .incbin "baserom_jp.gba", 0xB5954, 0xB5C3C - 0xB5954
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_ExplanationQuestion
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_Yes
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_No
    .incbin "baserom_jp.gba", 0xB5C48, 0xB5C58 - 0xB5C48
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_Introduction
    .incbin "baserom_jp.gba", 0xB5C5C, 0xB5C6C - 0xB5C5C
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_FeedingInstructions
    .incbin "baserom_jp.gba", 0xB5C70, 0xB5C80 - 0xB5C70
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_ChickenBehaviorInstructions
    .incbin "baserom_jp.gba", 0xB5C84, 0xB5C94 - 0xB5C84
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_WatchInstructions
    .incbin "baserom_jp.gba", 0xB5C98, 0xB5CB4 - 0xB5C98
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandQuestion
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandYes
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandAgain
    .incbin "baserom_jp.gba", 0xB5CC0, 0xB5CD0 - 0xB5CC0
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_Start
    .incbin "baserom_jp.gba", 0xB5CD4, 0xB68A4 - 0xB5CD4
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_ScorePrefix
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_ScoreResultSuffix
    .incbin "baserom_jp.gba", 0xB68AC, 0xB7C70 - 0xB68AC
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_ScoreSummary
    .incbin "baserom_jp.gba", 0xB7C74, 0xB8184 - 0xB7C74
    .word gAnimalCareFeedSlotXPositions
    .incbin "baserom_jp.gba", 0xB8188, 0xB863C - 0xB8188
    .word gAnimalCareSpriteSelectionResourceIndices
    .incbin "baserom_jp.gba", 0xB8640, 0xB865C - 0xB8640
    .word gAnimalCareFeedResourceIndices
    .incbin "baserom_jp.gba", 0xB8660, 0xB8674 - 0xB8660
    .word gAnimalCareChickenResourceIndices
    .incbin "baserom_jp.gba", 0xB8678, 0xB8690 - 0xB8678
    .word gAnimalCareTimerResourceIndices
    .incbin "baserom_jp.gba", 0xB8694, 0xB86A8 - 0xB8694
    .word gAnimalCareInstructionPortraits
    .incbin "baserom_jp.gba", 0xB86AC, 0xB894C - 0xB86AC
    .word gText_ChickenFestival_EmptyEntrantName
    .incbin "baserom_jp.gba", 0xB8950, 0xB8D90 - 0xB8950
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0xB8D94, 0xB8D98 - 0xB8D94
    .word gMinigamePauseBannerArchive
    .word gCharacterEmotionBubbleArchive
    .incbin "baserom_jp.gba", 0xB8DA0, 0xB8DA4 - 0xB8DA0
    .word gChickenFestivalRoundLabelArchive
    .word gChickenFestivalRightFacingPortraitArchive
    .incbin "baserom_jp.gba", 0xB8DAC, 0xB8DB0 - 0xB8DAC
    .word gChickenFestivalLeftFacingPortraitsArchive
    .word gChickenFestivalChickenIconArchive
    .word gChickenFestivalMatchBackdropArchive
    .word gChickenFestivalVersusBadgeArchive
    .incbin "baserom_jp.gba", 0xB8DC0, 0xB999C - 0xB8DC0
    .word gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsAnnouncement
    .incbin "baserom_jp.gba", 0xB99A0, 0xB99B4 - 0xB99A0
    .word gText_HarvestSpriteMiniGame_ChickenFestival_FinalRoundAnnouncement
    .incbin "baserom_jp.gba", 0xB99B8, 0xB99E0 - 0xB99B8
    .word gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationQuestion
    .word gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationNo
    .word gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationYes
    .incbin "baserom_jp.gba", 0xB99EC, 0xB9A2C - 0xB99EC
    .word gText_HarvestSpriteMiniGame_ChickenFestival_RoundOneStart
    .incbin "baserom_jp.gba", 0xB9A30, 0xB9A3C - 0xB9A30
    .word gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsStart
    .incbin "baserom_jp.gba", 0xB9A40, 0xB9A5C - 0xB9A40
    .word gText_HarvestSpriteMiniGame_ChickenFestival_FinalsStart
    .incbin "baserom_jp.gba", 0xB9A60, 0xB9BEC - 0xB9A60
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Start
    .incbin "baserom_jp.gba", 0xB9BF0, 0xBA3D0 - 0xB9BF0
    .word gMapRoseSquareTilemapLayer0Lz
    .incbin "baserom_jp.gba", 0xBA3D4, 0xBA3E0 - 0xBA3D4
    .word gMapRoseSquareTilesLz
    .word gMapRoseSquareDayPaletteLz
    .word gUiLayeredSceneAuxMap0
    .incbin "baserom_jp.gba", 0xBA3EC, 0xBA3F0 - 0xBA3EC
    .word gUiLayeredSceneAuxMap1
    .incbin "baserom_jp.gba", 0xBA3F4, 0xBA3F8 - 0xBA3F4
    .word gUiLayeredSceneAuxTiles
    .incbin "baserom_jp.gba", 0xBA3FC, 0xBA400 - 0xBA3FC
    .word gChickenFestivalArenaPaletteBank7
    .incbin "baserom_jp.gba", 0xBA404, 0xBBF7C - 0xBA404
    .word gUiTwoLayerBackgroundMap0
    .incbin "baserom_jp.gba", 0xBBF80, 0xBBF84 - 0xBBF80
    .word gUiTwoLayerBackgroundMap1
    .incbin "baserom_jp.gba", 0xBBF88, 0xBBF8C - 0xBBF88
    .word gUiTwoLayerBackgroundTiles
    .incbin "baserom_jp.gba", 0xBBF90, 0xBBF94 - 0xBBF90
    .word gChickenFestivalNameEntryBackgroundPalette
    .incbin "baserom_jp.gba", 0xBBF98, 0xBC2D8 - 0xBBF98
    .word gText_ChickenFestival_ContestantNames
    .incbin "baserom_jp.gba", 0xBC2DC, 0xBD840 - 0xBC2DC
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Stop
    .incbin "baserom_jp.gba", 0xBD844, 0xBD8F8 - 0xBD844
    .word gText_HarvestSpriteMiniGame_ChickenFestival_WinnerSuffix
    .incbin "baserom_jp.gba", 0xBD8FC, 0xBDA80 - 0xBD8FC
    .word gUnk_HarvestSpriteMiniGameChickenFestivalValues
    .word gUnk_HarvestSpriteMiniGameChickenFestivalOffsets
    .incbin "baserom_jp.gba", 0xBDA88, 0xBF0D8 - 0xBDA88
    .word gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandQuestion
    .word gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandYes
    .word gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationYes
    .incbin "baserom_jp.gba", 0xBF0E4, 0xBF124 - 0xBF0E4
    .word gText_HarvestSpriteMiniGame_ChickenFestival_RoundOneStart
    .incbin "baserom_jp.gba", 0xBF128, 0xBF134 - 0xBF128
    .word gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsStart
    .incbin "baserom_jp.gba", 0xBF138, 0xBF154 - 0xBF138
    .word gText_HarvestSpriteMiniGame_ChickenFestival_FinalsStart
    .incbin "baserom_jp.gba", 0xBF158, 0xBF200 - 0xBF158
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Start
    .incbin "baserom_jp.gba", 0xBF204, 0xBF244 - 0xBF204
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Introduction
    .incbin "baserom_jp.gba", 0xBF248, 0xBF258 - 0xBF248
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Rules
    .incbin "baserom_jp.gba", 0xBF25C, 0xBF26C - 0xBF25C
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Encouragement
    .incbin "baserom_jp.gba", 0xBF270, 0xBF280 - 0xBF270
    .word gText_HarvestSpriteMiniGame_ChickenFestival_CautionAtRingEdge
    .incbin "baserom_jp.gba", 0xBF284, 0xBF298 - 0xBF284
    .word gText_HarvestSpriteMiniGame_ChickenFestival_CautionLeavingRing
    .incbin "baserom_jp.gba", 0xBF29C, 0xBFCD0 - 0xBF29C
    .word gChickenFestivalArenaDecorationPositions
    .incbin "baserom_jp.gba", 0xBFCD4, 0xC02F4 - 0xBFCD4
    .word gPlayerOutfitBluePalette
    .incbin "baserom_jp.gba", 0xC02F8, 0xC0438 - 0xC02F8
    .word gPlayerOutfitPinkPalette
    .incbin "baserom_jp.gba", 0xC043C, 0xC0540 - 0xC043C
    .word gPlayerOutfitGreenPalette
    .incbin "baserom_jp.gba", 0xC0544, 0xC0648 - 0xC0544
    .word gPlayerOutfitOrangePalette
    .incbin "baserom_jp.gba", 0xC064C, 0xC0750 - 0xC064C
    .word gPlayerOutfitWhitePalette
    .incbin "baserom_jp.gba", 0xC0754, 0xC0834 - 0xC0754
    .word gPlayerOutfitRedPalette
    .incbin "baserom_jp.gba", 0xC0838, 0xC0BE8 - 0xC0838
    .word gUnk_080BB890FirstValues
    .incbin "baserom_jp.gba", 0xC0BEC, 0xC0C0C - 0xC0BEC
    .word gUnk_080BB890TableValues
    .incbin "baserom_jp.gba", 0xC0C10, 0xC0C20 - 0xC0C10
    .word gUnk_080BB890LastValues
    .incbin "baserom_jp.gba", 0xC0C24, 0xC11D0 - 0xC0C24
    .word gPlayerOutfitBluePalette
    .incbin "baserom_jp.gba", 0xC11D4, 0xC12D4 - 0xC11D4
    .word gPlayerOutfitPinkPalette
    .incbin "baserom_jp.gba", 0xC12D8, 0xC13D8 - 0xC12D8
    .word gPlayerOutfitGreenPalette
    .incbin "baserom_jp.gba", 0xC13DC, 0xC14DC - 0xC13DC
    .word gPlayerOutfitOrangePalette
    .incbin "baserom_jp.gba", 0xC14E0, 0xC15E0 - 0xC14E0
    .word gPlayerOutfitWhitePalette
    .incbin "baserom_jp.gba", 0xC15E4, 0xC16E4 - 0xC15E4
    .word gPlayerOutfitRedPalette
    .incbin "baserom_jp.gba", 0xC16E8, 0xC1D58 - 0xC16E8
    .word gChickenFestivalResultDecorationPositions
    .incbin "baserom_jp.gba", 0xC1D5C, 0xC260C - 0xC1D5C
    .word gMinigameStartBannerArchive
    .incbin "baserom_jp.gba", 0xC2610, 0xC2614 - 0xC2610
    .word gMinigamePauseBannerArchive
    .word gCommonIndexedResourceArchive
    .incbin "baserom_jp.gba", 0xC261C, 0xC2620 - 0xC261C
    .word gMinigameGoldenSwirlArchive
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0xC2628, 0xC262C - 0xC2628
    .word gCharacterEmotionBubbleArchive
    .word gMinigameClearBannerArchive
    .incbin "baserom_jp.gba", 0xC2634, 0xC2638 - 0xC2634
    .word gMinigameMissBannerArchive
    .incbin "baserom_jp.gba", 0xC263C, 0xC29DC - 0xC263C
    .word gHarvestingMinigameBg2TilemapLz
    .word gHarvestingMinigameBg1TilemapLz
    .word gHarvestingMinigameBgTilesLz
    .word gHarvestingMinigameBgPalettes
    .incbin "baserom_jp.gba", 0xC29EC, 0xC2B0C - 0xC29EC
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0xC2B10, 0xC432C - 0xC2B10
    .word gHarvestingInstructionPortraitOrder
    .incbin "baserom_jp.gba", 0xC4330, 0xC46CC - 0xC4330
    .word gText_HarvestSpriteMiniGame_Harvest_ExplanationQuestion
    .word gText_HarvestSpriteMiniGame_Harvest_Yes
    .word gText_HarvestSpriteMiniGame_Harvest_No
    .incbin "baserom_jp.gba", 0xC46D8, 0xC46F0 - 0xC46D8
    .word gText_HarvestSpriteMiniGame_Harvest_Introduction
    .incbin "baserom_jp.gba", 0xC46F4, 0xC470C - 0xC46F4
    .word gText_HarvestSpriteMiniGame_Harvest_Instructions
    .incbin "baserom_jp.gba", 0xC4710, 0xC472C - 0xC4710
    .word gText_HarvestSpriteMiniGame_Harvest_FatigueWarning
    .incbin "baserom_jp.gba", 0xC4730, 0xC4758 - 0xC4730
    .word gText_HarvestSpriteMiniGame_Harvest_RestInstructions
    .incbin "baserom_jp.gba", 0xC475C, 0xC47A0 - 0xC475C
    .word gText_HarvestSpriteMiniGame_Harvest_UnderstandQuestion
    .word gText_HarvestSpriteMiniGame_Harvest_UnderstandYes
    .word gText_HarvestSpriteMiniGame_Harvest_UnderstandAgain
    .incbin "baserom_jp.gba", 0xC47AC, 0xC47D4 - 0xC47AC
    .word gText_HarvestSpriteMiniGame_Harvest_Start
    .incbin "baserom_jp.gba", 0xC47D8, 0xC4B58 - 0xC47D8
    .word gText_HarvestSpriteMiniGame_Harvest_ScorePrefix
    .word gText_HarvestSpriteMiniGame_Harvest_ScoreResultSuffix
    .incbin "baserom_jp.gba", 0xC4B60, 0xC5DA8 - 0xC4B60
    .word gText_HarvestSpriteMiniGame_Harvest_ScoreSummary
    .incbin "baserom_jp.gba", 0xC5DAC, 0xC6384 - 0xC5DAC
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_jp.gba", 0xC6388, 0xC63AC - 0xC6388
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_jp.gba", 0xC63B0, 0xC63D4 - 0xC63B0
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_jp.gba", 0xC63D8, 0xC63F8 - 0xC63D8
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_jp.gba", 0xC63FC, 0xC6428 - 0xC63FC
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_jp.gba", 0xC642C, 0xC644C - 0xC642C
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_jp.gba", 0xC6450, 0xC6478 - 0xC6450
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_jp.gba", 0xC647C, 0xC64A0 - 0xC647C
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_jp.gba", 0xC64A4, 0xC64D4 - 0xC64A4
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_jp.gba", 0xC64D8, 0xC64F0 - 0xC64D8
    .word gHarvestingInstructionPortraits
    .incbin "baserom_jp.gba", 0xC64F4, 0xC6B4C - 0xC64F4
    .word gMinigameStartBannerArchive
    .word gMinigamePauseBannerArchive
    .incbin "baserom_jp.gba", 0xC6B54, 0xC6B58 - 0xC6B54
    .word gMinigameGoldenSwirlArchive
    .word gActorIndexedResourceArchive
    .incbin "baserom_jp.gba", 0xC6B60, 0xC6B64 - 0xC6B60
    .word gWateringMinigameSoilTileArchive
    .word gWateringMinigameSeedlingArchive
    .incbin "baserom_jp.gba", 0xC6B6C, 0xC6B70 - 0xC6B6C
    .word gCharacterEmotionBubbleArchive
    .word gMinigameClearBannerArchive
    .incbin "baserom_jp.gba", 0xC6B78, 0xC6B7C - 0xC6B78
    .word gMinigameMissBannerArchive
    .incbin "baserom_jp.gba", 0xC6B80, 0xC703C - 0xC6B80
    .word gWateringMinigameBg2TilemapLz
    .word gWateringMinigameBg1TilemapLz
    .word gWateringMinigameBgTilesLz
    .word gWateringMinigameBgPalettes
    .incbin "baserom_jp.gba", 0xC704C, 0xC7170 - 0xC704C
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0xC7174, 0xC94E0 - 0xC7174
    .word gWateringInstructionPortraitOrder
    .incbin "baserom_jp.gba", 0xC94E4, 0xC9598 - 0xC94E4
    .word gWateringMinigameDifficulties
    .incbin "baserom_jp.gba", 0xC959C, 0xC99A0 - 0xC959C
    .word gText_HarvestSpriteMiniGame_Watering_ExplanationQuestion
    .word gText_HarvestSpriteMiniGame_Watering_Yes
    .word gText_HarvestSpriteMiniGame_Watering_No
    .incbin "baserom_jp.gba", 0xC99AC, 0xC99C0 - 0xC99AC
    .word gText_HarvestSpriteMiniGame_Watering_Introduction
    .incbin "baserom_jp.gba", 0xC99C4, 0xC99D8 - 0xC99C4
    .word gText_HarvestSpriteMiniGame_Watering_Instructions
    .incbin "baserom_jp.gba", 0xC99DC, 0xC99F0 - 0xC99DC
    .word gText_HarvestSpriteMiniGame_Watering_SuccessInstructions
    .incbin "baserom_jp.gba", 0xC99F4, 0xC9A08 - 0xC99F4
    .word gText_HarvestSpriteMiniGame_Watering_MistakeWarning
    .incbin "baserom_jp.gba", 0xC9A0C, 0xC9A2C - 0xC9A0C
    .word gText_HarvestSpriteMiniGame_Watering_UnderstandQuestion
    .word gText_HarvestSpriteMiniGame_Watering_UnderstandYes
    .word gText_HarvestSpriteMiniGame_Watering_UnderstandAgain
    .incbin "baserom_jp.gba", 0xC9A38, 0xC9A4C - 0xC9A38
    .word gText_HarvestSpriteMiniGame_Watering_Start
    .incbin "baserom_jp.gba", 0xC9A50, 0xCABD0 - 0xC9A50
    .word gText_HarvestSpriteMiniGame_Watering_ScorePrefix
    .word gText_HarvestSpriteMiniGame_Watering_ScoreResultSuffix
    .incbin "baserom_jp.gba", 0xCABD8, 0xCAE68 - 0xCABD8
    .word gWateringMinigameDifficulties
    .incbin "baserom_jp.gba", 0xCAE6C, 0xCCB24 - 0xCAE6C
    .word gText_HarvestSpriteMiniGame_Watering_ScoreSummary
    .incbin "baserom_jp.gba", 0xCCB28, 0xCD42C - 0xCCB28
    .word gWateringMinigameDifficulties
    .incbin "baserom_jp.gba", 0xCD430, 0xCD4D4 - 0xCD430
    .word gWateringSpriteMotionResourceIndices
    .incbin "baserom_jp.gba", 0xCD4D8, 0xCD4EC - 0xCD4D8
    .word gWateringInstructionPortraits
    .incbin "baserom_jp.gba", 0xCD4F0, 0xCD978 - 0xCD4F0
    .word gFarmDegreeLabels
    .incbin "baserom_jp.gba", 0xCD97C, 0xCFAA0 - 0xCD97C
    .word gUiNavigationArrowArchive
    .incbin "baserom_jp.gba", 0xCFAA4, 0xCFAA8 - 0xCFAA4
    .word gUiHandCursorArchive
    .incbin "baserom_jp.gba", 0xCFAAC, 0xCFAB0 - 0xCFAAC
    .word gShopQuantityArrowArchive
    .incbin "baserom_jp.gba", 0xCFAB4, 0xCFF34 - 0xCFAB4
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0xCFF3C, 0xCFF40 - 0xCFF3C
    .word gUiSharedPalette
    .incbin "baserom_jp.gba", 0xCFF44, 0xCFF50 - 0xCFF44
    .word gShopDigitGlyphs
    .incbin "baserom_jp.gba", 0xCFF54, 0xCFF58 - 0xCFF54
    .word gText_ShopCommon_GoldUnit
    .incbin "baserom_jp.gba", 0xCFF5C, 0xD00C4 - 0xCFF5C
    .word gFarmStatusCreatureIcon11Tiles
    .incbin "baserom_jp.gba", 0xD00C8, 0xD01E8 - 0xD00C8
    .word gFarmStatusCreatureIcon11Palette
    .incbin "baserom_jp.gba", 0xD01EC, 0xD1F24 - 0xD01EC
    .word gUiNumberGlyphTiles
    .incbin "baserom_jp.gba", 0xD1F28, 0xD295C - 0xD1F28
    .word gMenuGridTilePositions
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD2964, 0xD2DA0 - 0xD2964
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD2DA4, 0xD30AC - 0xD2DA4
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD30B0, 0xD3144 - 0xD30B0
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD3148, 0xD31C8 - 0xD3148
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0xD31CC, 0xD3258 - 0xD31CC
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD325C, 0xD3538 - 0xD325C
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0xD353C, 0xD3818 - 0xD353C
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0xD381C, 0xD389C - 0xD381C
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0xD38A0, 0xD38B4 - 0xD38A0
    .word gMenuGridPositions + 4
    .incbin "baserom_jp.gba", 0xD38B8, 0xD38C0 - 0xD38B8
    .word gMenuGridPositions
    .incbin "baserom_jp.gba", 0xD38C4, 0xD3BF8 - 0xD38C4
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0xD3BFC, 0xD3C04 - 0xD3BFC
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD3C08, 0xD3E74 - 0xD3C08
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD3E78, 0xD3E7C - 0xD3E78
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0xD3E80, 0xD3F60 - 0xD3E80
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD3F64, 0xD4268 - 0xD3F64
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD426C, 0xD4550 - 0xD426C
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD4554, 0xD45C0 - 0xD4554
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD45C4, 0xD48B0 - 0xD45C4
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0xD48B4, 0xD4BA0 - 0xD48B4
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0xD4BA4, 0xD4C38 - 0xD4BA4
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0xD4C3C, 0xD4C9C - 0xD4C3C
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0xD4CA0, 0xD4CC4 - 0xD4CA0
    .word gMenuGridPositions + 4
    .incbin "baserom_jp.gba", 0xD4CC8, 0xD4CE4 - 0xD4CC8
    .word gMenuGridPositions
    .incbin "baserom_jp.gba", 0xD4CE8, 0xD4D90 - 0xD4CE8
    .word gMenuSelectionHighlightArchive
    .incbin "baserom_jp.gba", 0xD4D94, 0xD4EC0 - 0xD4D94
    .word gUiSharedPalette
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_jp.gba", 0xD4ECC, 0xD4ED8 - 0xD4ECC
    .word gUiNumberGlyphTiles
    .incbin "baserom_jp.gba", 0xD4EDC, 0xD5110 - 0xD4EDC
    .word gMenuGridTilePositions
    .incbin "baserom_jp.gba", 0xD5114, 0xD5120 - 0xD5114
    .word gMenuGridTilePositions + 4
    .incbin "baserom_jp.gba", 0xD5124, 0xD51B4 - 0xD5124
    .word gUiHandCursorArchive
    .incbin "baserom_jp.gba", 0xD51B8, 0xD51EC - 0xD51B8
    .word gMenuGridNavigation
    .incbin "baserom_jp.gba", 0xD51F0, 0xD5238 - 0xD51F0
    .word gMenuGridNavigation
    .incbin "baserom_jp.gba", 0xD523C, 0xD5278 - 0xD523C
    .word gMenuGridNavigation
    .incbin "baserom_jp.gba", 0xD527C, 0xD52B4 - 0xD527C
    .word gMenuGridNavigation
    .incbin "baserom_jp.gba", 0xD52B8, 0xD5318 - 0xD52B8
    .word gMenuGridNavigation + 4
    .incbin "baserom_jp.gba", 0xD531C, 0xD5370 - 0xD531C
    .word gMenuGridNavigation + 4
    .incbin "baserom_jp.gba", 0xD5374, 0xD53C0 - 0xD5374
    .word gMenuGridNavigation
    .incbin "baserom_jp.gba", 0xD53C4, 0xD548C - 0xD53C4
    .word gMenuGridNavigation
    .incbin "baserom_jp.gba", 0xD5490, 0xD5B4C - 0xD5490
    .word gUiNavigationArrowArchive
    .incbin "baserom_jp.gba", 0xD5B50, 0xD63F4 - 0xD5B50
    .word gMenuSelectionHighlightArchive
    .incbin "baserom_jp.gba", 0xD63F8, 0xD69F0 - 0xD63F8
    .word gText_ToolStatus_GemOfTruth
    .word gText_ToolStatus_EnergyLabel
    .word gText_ToolStatus_ValueSeparator
    .word gText_ToolStatus_EnergyFatigueLineBreak
    .word gText_ToolStatus_FatigueLabel
    .word gText_ToolStatus_FatigueMaximum
    .incbin "baserom_jp.gba", 0xD6A08, 0xD6AB4 - 0xD6A08
    .word gText_ToolStatus_PedometerLabel
    .word gText_ToolStatus_PedometerStepsSuffix
    .incbin "baserom_jp.gba", 0xD6ABC, 0xD6BB4 - 0xD6ABC
    .word gText_ToolStatus_DescriptionQuoteOpen
    .word gText_ToolStatus_DescriptionQuoteClose
    .incbin "baserom_jp.gba", 0xD6BBC, 0xD6D40 - 0xD6BBC
    .word gText_ToolStatus_DescriptionQuoteOpen
    .word gText_ToolStatus_DescriptionQuoteClose
    .word gText_ToolStatus_RemainingSquaresPrefix
    .word gText_ToolStatus_RemainingSquaresSuffix
    .incbin "baserom_jp.gba", 0xD6D50, 0xD6E50 - 0xD6D50
    .word gText_ToolStatus_RemainingSquaresPrefix
    .word gText_ToolStatus_RemainingSquaresSuffix
    .incbin "baserom_jp.gba", 0xD6E58, 0xD6F60 - 0xD6E58
    .word gItemStatusWrappedAsPresentTextRef
    .incbin "baserom_jp.gba", 0xD6F64, 0xD6F90 - 0xD6F64
    .word gText_AnimalStatus_Dog
    .incbin "baserom_jp.gba", 0xD6F94, 0xD6FEC - 0xD6F94
    .word gText_AnimalStatus_Puppy
    .incbin "baserom_jp.gba", 0xD6FF0, 0xD7014 - 0xD6FF0
    .word gText_AnimalStatus_Chicken
    .incbin "baserom_jp.gba", 0xD7018, 0xD70AC - 0xD7018
    .word gText_AnimalStatus_Chick
    .word gText_AnimalStatus_Sick
    .incbin "baserom_jp.gba", 0xD70B4, 0xD70F8 - 0xD70B4
    .word gText_AnimalStatus_Unhappy
    .incbin "baserom_jp.gba", 0xD70FC, 0xD7130 - 0xD70FC
    .word gText_AnimalStatus_Healthy
    .incbin "baserom_jp.gba", 0xD7134, 0xD7214 - 0xD7134
    .word gText_ItemStatus_BasketName
    .incbin "baserom_jp.gba", 0xD7218, 0xD721C - 0xD7218
    .word gText_ItemStatus_BasketDescription
    .word gText_ItemStatus_BasketHoldingSuffix
    .incbin "baserom_jp.gba", 0xD7224, 0xD72EC - 0xD7224
    .word gItemStatusWrappedAsPresentTextRef
    .incbin "baserom_jp.gba", 0xD72F0, 0xD7390 - 0xD72F0
    .word gFarmDayPalette
    .word gFarmSpringPalette
    .incbin "baserom_jp.gba", 0xD7398, 0xD74B4 - 0xD7398
    .word gFarmNonWinterFieldBaseTiles
    .incbin "baserom_jp.gba", 0xD74B8, 0xD75B4 - 0xD74B8
    .word gFarmSpringFieldDetailTiles
    .incbin "baserom_jp.gba", 0xD75B8, 0xD79CC - 0xD75B8
    .global InitializeGameHeap
    .thumb_func
InitializeGameHeap:
    .incbin "baserom_jp.gba", 0xD79CC, 0xD79E4 - 0xD79CC
    .global malloc
    .thumb_func
malloc:
    .incbin "baserom_jp.gba", 0xD79E4, 0xD7A4C - 0xD79E4
    .global free
    .thumb_func
free:
    .incbin "baserom_jp.gba", 0xD7A4C, 0xD8554 - 0xD7A4C
    .word gFontSpecialGlyph81CD
    .incbin "baserom_jp.gba", 0xD8558, 0xD8574 - 0xD8558
    .word gFontSingleByteGlyphIndices
    .incbin "baserom_jp.gba", 0xD8578, 0xD85B8 - 0xD8578
    .word gFontShiftJisGlyphIndices
    .word gFontDoubleWidthGlyphData
    .incbin "baserom_jp.gba", 0xD85C0, 0xD85D8 - 0xD85C0
    .word gFontSingleWidthGlyphData
    .incbin "baserom_jp.gba", 0xD85DC, 0xD85F8 - 0xD85DC
    .global WriteHardwareDmaRegisters
    .thumb_func
WriteHardwareDmaRegisters:
    .incbin "baserom_jp.gba", 0xD85F8, 0xD8604 - 0xD85F8
    .global __divsi3
    .thumb_func
__divsi3:
    .incbin "baserom_jp.gba", 0xD8604, 0xD860C - 0xD8604
    .global __modsi3
    .thumb_func
__modsi3:
    .incbin "baserom_jp.gba", 0xD860C, 0xD8616 - 0xD860C
    .global __udivsi3
    .thumb_func
__udivsi3:
    .incbin "baserom_jp.gba", 0xD8616, 0xD868A - 0xD8616
    .global __umodsi3
    .thumb_func
__umodsi3:
    .incbin "baserom_jp.gba", 0xD868A, 0xD8748 - 0xD868A
    .global ExchangeInterruptHandler
    .thumb_func
ExchangeInterruptHandler:
    .incbin "baserom_jp.gba", 0xD8748, 0xD8758 - 0xD8748
    .global ExchangeInterruptNestingMask
    .thumb_func
ExchangeInterruptNestingMask:
    .incbin "baserom_jp.gba", 0xD8758, 0xD8768 - 0xD8758
    .global Unpack
    .thumb_func
Unpack:
    .incbin "baserom_jp.gba", 0xD8768, 0xD8920 - 0xD8768
    .global rand
    .thumb_func
rand:
    .incbin "baserom_jp.gba", 0xD8920, 0xD9108 - 0xD8920
    .global RealClear64byte
    .thumb_func
RealClear64byte:
    .incbin "baserom_jp.gba", 0xD9108, 0xD9120 - 0xD9108
    .global RealClearChain
    .thumb_func
RealClearChain:
    .incbin "baserom_jp.gba", 0xD9120, 0xD9140 - 0xD9120
    .global ply_fine
    .thumb_func
ply_fine:
    .incbin "baserom_jp.gba", 0xD9140, 0xD91A0 - 0xD9140
    .word gMPlayJumpTableTemplate
    .incbin "baserom_jp.gba", 0xD91A4, 0xD91B0 - 0xD91A4
    .global ply_goto
    .thumb_func
ply_goto:
    .incbin "baserom_jp.gba", 0xD91B0, 0xD91D0 - 0xD91B0
    .global ply_patt
    .thumb_func
ply_patt:
    .incbin "baserom_jp.gba", 0xD91D0, 0xD91EC - 0xD91D0
    .global ply_pend
    .thumb_func
ply_pend:
    .incbin "baserom_jp.gba", 0xD91EC, 0xD9200 - 0xD91EC
    .global ply_rept
    .thumb_func
ply_rept:
    .incbin "baserom_jp.gba", 0xD9200, 0xD9230 - 0xD9200
    .global ply_prio
    .thumb_func
ply_prio:
    .incbin "baserom_jp.gba", 0xD9230, 0xD923C - 0xD9230
    .global ply_tempo
    .thumb_func
ply_tempo:
    .incbin "baserom_jp.gba", 0xD923C, 0xD9250 - 0xD923C
    .global ply_keysh
    .thumb_func
ply_keysh:
    .incbin "baserom_jp.gba", 0xD9250, 0xD9264 - 0xD9250
    .global ply_voice
    .thumb_func
ply_voice:
    .incbin "baserom_jp.gba", 0xD9264, 0xD9294 - 0xD9264
    .global ply_vol
    .thumb_func
ply_vol:
    .incbin "baserom_jp.gba", 0xD9294, 0xD92A8 - 0xD9294
    .global ply_pan
    .thumb_func
ply_pan:
    .incbin "baserom_jp.gba", 0xD92A8, 0xD92BC - 0xD92A8
    .global ply_bend
    .thumb_func
ply_bend:
    .incbin "baserom_jp.gba", 0xD92BC, 0xD92D0 - 0xD92BC
    .global ply_bendr
    .thumb_func
ply_bendr:
    .incbin "baserom_jp.gba", 0xD92D0, 0xD92E4 - 0xD92D0
    .global ply_lfodl
    .thumb_func
ply_lfodl:
    .incbin "baserom_jp.gba", 0xD92E4, 0xD92F0 - 0xD92E4
    .global ply_modt
    .thumb_func
ply_modt:
    .incbin "baserom_jp.gba", 0xD92F0, 0xD9308 - 0xD92F0
    .global ply_tune
    .thumb_func
ply_tune:
    .incbin "baserom_jp.gba", 0xD9308, 0xD931C - 0xD9308
    .global ply_port
    .thumb_func
ply_port:
    .incbin "baserom_jp.gba", 0xD931C, 0xD9334 - 0xD931C
    .global m4aSoundVSync
    .thumb_func
m4aSoundVSync:
    .incbin "baserom_jp.gba", 0xD9334, 0xD95DC - 0xD9334
    .word gClockTable
    .incbin "baserom_jp.gba", 0xD95E0, 0xD95E8 - 0xD95E0
    .global TrackStop
    .thumb_func
TrackStop:
    .incbin "baserom_jp.gba", 0xD95E8, 0xD9858 - 0xD95E8
    .word gClockTable
    .global ply_endtie
    .thumb_func
ply_endtie:
    .incbin "baserom_jp.gba", 0xD985C, 0xD98C4 - 0xD985C
    .global ply_lfos
    .thumb_func
ply_lfos:
    .incbin "baserom_jp.gba", 0xD98C4, 0xD98D8 - 0xD98C4
    .global ply_mod
    .thumb_func
ply_mod:
    .incbin "baserom_jp.gba", 0xD98D8, 0xD9948 - 0xD98D8
    .word gScaleTable
    .word gFreqTable
    .incbin "baserom_jp.gba", 0xD9950, 0xD9990 - 0xD9950
    .global m4aSoundInit
    .thumb_func
m4aSoundInit:
    .incbin "baserom_jp.gba", 0xD9990, 0xD99F0 - 0xD9990
    .word gSoundInfo
    .word gCgbChans
    .incbin "baserom_jp.gba", 0xD99F8, 0xD9A00 - 0xD99F8
    .word gMusicPlayerTable
    .word gMPlayMemAccArea
    .global m4aSoundMain
    .thumb_func
m4aSoundMain:
    .incbin "baserom_jp.gba", 0xD9A08, 0xD9A14 - 0xD9A08
    .global m4aSongNumStart
    .thumb_func
m4aSongNumStart:
    .incbin "baserom_jp.gba", 0xD9A14, 0xD9A38 - 0xD9A14
    .word gMusicPlayerTable
    .word gSongTable
    .global m4aSongNumStartOrChange
    .thumb_func
m4aSongNumStartOrChange:
    .incbin "baserom_jp.gba", 0xD9A40, 0xD9A6C - 0xD9A40
    .word gMusicPlayerTable
    .word gSongTable
    .incbin "baserom_jp.gba", 0xD9A74, 0xD9A8C - 0xD9A74
    .global m4aSongNumStartOrContinue
    .thumb_func
m4aSongNumStartOrContinue:
    .incbin "baserom_jp.gba", 0xD9A8C, 0xD9AB8 - 0xD9A8C
    .word gMusicPlayerTable
    .word gSongTable
    .incbin "baserom_jp.gba", 0xD9AC0, 0xD9AE0 - 0xD9AC0
    .global m4aSongNumStop
    .thumb_func
m4aSongNumStop:
    .incbin "baserom_jp.gba", 0xD9AE0, 0xD9B0C - 0xD9AE0
    .word gMusicPlayerTable
    .word gSongTable
    .global m4aSongNumContinue
    .thumb_func
m4aSongNumContinue:
    .incbin "baserom_jp.gba", 0xD9B14, 0xD9B40 - 0xD9B14
    .word gMusicPlayerTable
    .word gSongTable
    .global m4aMPlayAllStop
    .thumb_func
m4aMPlayAllStop:
    .incbin "baserom_jp.gba", 0xD9B48, 0xD9B70 - 0xD9B48
    .word gMusicPlayerTable
    .global m4aMPlayContinue
    .thumb_func
m4aMPlayContinue:
    .incbin "baserom_jp.gba", 0xD9B74, 0xD9B80 - 0xD9B74
    .global m4aMPlayAllContinue
    .thumb_func
m4aMPlayAllContinue:
    .incbin "baserom_jp.gba", 0xD9B80, 0xD9BA8 - 0xD9B80
    .word gMusicPlayerTable
    .global m4aMPlayFadeOut
    .thumb_func
m4aMPlayFadeOut:
    .incbin "baserom_jp.gba", 0xD9BAC, 0xD9BBC - 0xD9BAC
    .global m4aMPlayFadeOutTemporarily
    .thumb_func
m4aMPlayFadeOutTemporarily:
    .incbin "baserom_jp.gba", 0xD9BBC, 0xD9BDC - 0xD9BBC
    .global m4aMPlayFadeIn
    .thumb_func
m4aMPlayFadeIn:
    .incbin "baserom_jp.gba", 0xD9BDC, 0xD9C04 - 0xD9BDC
    .global m4aMPlayImmInit
    .thumb_func
m4aMPlayImmInit:
    .incbin "baserom_jp.gba", 0xD9C04, 0xD9D28 - 0xD9C04
    .word gMPlayJumpTable
    .word ply_memacc
    .word ply_lfos
    .word ply_mod
    .word ply_xcmd
    .word ply_endtie
    .word SampleFreqSet
    .word TrackStop
    .word FadeOutBody
    .word TrkVolPitSet
    .word CgbSound
    .word CgbOscOff
    .word MidiKeyToCgbFreq
    .incbin "baserom_jp.gba", 0xD9D5C, 0xD9E80 - 0xD9D5C
    .word gMPlayJumpTable
    .incbin "baserom_jp.gba", 0xD9E84, 0xD9E88 - 0xD9E84
    .global SampleFreqSet
    .thumb_func
SampleFreqSet:
    .incbin "baserom_jp.gba", 0xD9E88, 0xD9F0C - 0xD9E88
    .word gPcmSamplesPerVBlankTable
    .incbin "baserom_jp.gba", 0xD9F10, 0xDA018 - 0xD9F10
    .global m4aSoundVSyncOff
    .thumb_func
m4aSoundVSyncOff:
    .incbin "baserom_jp.gba", 0xDA018, 0xDA094 - 0xDA018
    .global m4aSoundVSyncOn
    .thumb_func
m4aSoundVSyncOn:
    .incbin "baserom_jp.gba", 0xDA094, 0xDA148 - 0xDA094
    .global m4aMPlayStart
    .thumb_func
m4aMPlayStart:
    .incbin "baserom_jp.gba", 0xDA148, 0xDA22C - 0xDA148
    .global m4aMPlayStop
    .thumb_func
m4aMPlayStop:
    .incbin "baserom_jp.gba", 0xDA22C, 0xDA26C - 0xDA22C
    .global FadeOutBody
    .thumb_func
FadeOutBody:
    .incbin "baserom_jp.gba", 0xDA26C, 0xDA334 - 0xDA26C
    .global TrkVolPitSet
    .thumb_func
TrkVolPitSet:
    .incbin "baserom_jp.gba", 0xDA334, 0xDA3E8 - 0xDA334
    .global MidiKeyToCgbFreq
    .thumb_func
MidiKeyToCgbFreq:
    .incbin "baserom_jp.gba", 0xDA3E8, 0xDA41C - 0xDA3E8
    .word gNoiseTable
    .incbin "baserom_jp.gba", 0xDA420, 0xDA488 - 0xDA420
    .word gCgbScaleTable
    .word gCgbFreqTable
    .global CgbOscOff
    .thumb_func
CgbOscOff:
    .incbin "baserom_jp.gba", 0xDA490, 0xDA548 - 0xDA490
    .global CgbSound
    .thumb_func
CgbSound:
    .incbin "baserom_jp.gba", 0xDA548, 0xDA93C - 0xDA548
    .word gCgb3Vol
    .incbin "baserom_jp.gba", 0xDA940, 0xDA994 - 0xDA940
    .global m4aMPlayTempoControl
    .thumb_func
m4aMPlayTempoControl:
    .incbin "baserom_jp.gba", 0xDA994, 0xDA9BC - 0xDA994
    .global m4aMPlayVolumeControl
    .thumb_func
m4aMPlayVolumeControl:
    .incbin "baserom_jp.gba", 0xDA9BC, 0xDAA24 - 0xDA9BC
    .global m4aMPlayPitchControl
    .thumb_func
m4aMPlayPitchControl:
    .incbin "baserom_jp.gba", 0xDAA24, 0xDAA98 - 0xDAA24
    .global m4aMPlayPanpotControl
    .thumb_func
m4aMPlayPanpotControl:
    .incbin "baserom_jp.gba", 0xDAA98, 0xDAB20 - 0xDAA98
    .global m4aMPlayModDepthSet
    .thumb_func
m4aMPlayModDepthSet:
    .incbin "baserom_jp.gba", 0xDAB20, 0xDAB94 - 0xDAB20
    .global m4aMPlayLFOSpeedSet
    .thumb_func
m4aMPlayLFOSpeedSet:
    .incbin "baserom_jp.gba", 0xDAB94, 0xDAC08 - 0xDAB94
    .global ply_memacc
    .thumb_func
ply_memacc:
    .incbin "baserom_jp.gba", 0xDAC08, 0xDAD60 - 0xDAC08
    .global ply_xcmd
    .thumb_func
ply_xcmd:
    .incbin "baserom_jp.gba", 0xDAD60, 0xDAD7C - 0xDAD60
    .word gXcmdTable
    .global ply_xxx
    .thumb_func
ply_xxx:
    .incbin "baserom_jp.gba", 0xDAD80, 0xDAD90 - 0xDAD80
    .word gMPlayJumpTable
    .global ply_xwave
    .thumb_func
ply_xwave:
    .incbin "baserom_jp.gba", 0xDAD94, 0xDADDC - 0xDAD94
    .global ply_xtype
    .thumb_func
ply_xtype:
    .incbin "baserom_jp.gba", 0xDADDC, 0xDADF0 - 0xDADDC
    .global ply_xatta
    .thumb_func
ply_xatta:
    .incbin "baserom_jp.gba", 0xDADF0, 0xDAE04 - 0xDADF0
    .global ply_xdeca
    .thumb_func
ply_xdeca:
    .incbin "baserom_jp.gba", 0xDAE04, 0xDAE18 - 0xDAE04
    .global ply_xsust
    .thumb_func
ply_xsust:
    .incbin "baserom_jp.gba", 0xDAE18, 0xDAE2C - 0xDAE18
    .global ply_xrele
    .thumb_func
ply_xrele:
    .incbin "baserom_jp.gba", 0xDAE2C, 0xDAE40 - 0xDAE2C
    .global ply_xiecv
    .thumb_func
ply_xiecv:
    .incbin "baserom_jp.gba", 0xDAE40, 0xDAE4C - 0xDAE40
    .global ply_xiecl
    .thumb_func
ply_xiecl:
    .incbin "baserom_jp.gba", 0xDAE4C, 0xDAE58 - 0xDAE4C
    .global ply_xleng
    .thumb_func
ply_xleng:
    .incbin "baserom_jp.gba", 0xDAE58, 0xDAE6C - 0xDAE58
    .global ply_xswee
    .thumb_func
ply_xswee:
    .incbin "baserom_jp.gba", 0xDAE6C, 0xDAE88 - 0xDAE6C
    .global CpuFastSet
    .thumb_func
CpuFastSet:
    .incbin "baserom_jp.gba", 0xDAE88, 0xDAE8C - 0xDAE88
    .global CpuSet
    .thumb_func
CpuSet:
    .incbin "baserom_jp.gba", 0xDAE8C, 0xDAE90 - 0xDAE8C
    .global IntrWait
    .thumb_func
IntrWait:
    .incbin "baserom_jp.gba", 0xDAE90, 0xDAE98 - 0xDAE90
    .global SoftReset
    .thumb_func
SoftReset:
    .incbin "baserom_jp.gba", 0xDAE98, 0xDAED8 - 0xDAE98
    .global ReadSramFast
    .thumb_func
ReadSramFast:
    .incbin "baserom_jp.gba", 0xDAED8, 0xDB010 - 0xDAED8
    .global WriteSramFastAndVerify
    .thumb_func
WriteSramFastAndVerify:
    .incbin "baserom_jp.gba", 0xDB010, 0xDB048 - 0xDB010
    .global _call_via_r0
    .thumb_func
_call_via_r0:
    .incbin "baserom_jp.gba", 0xDB048, 0xDB04C - 0xDB048
    .global _call_via_r1
    .thumb_func
_call_via_r1:
    .incbin "baserom_jp.gba", 0xDB04C, 0xDB050 - 0xDB04C
    .global _call_via_r2
    .thumb_func
_call_via_r2:
    .incbin "baserom_jp.gba", 0xDB050, 0xDB054 - 0xDB050
    .global _call_via_r3
    .thumb_func
_call_via_r3:
    .incbin "baserom_jp.gba", 0xDB054, 0xDB058 - 0xDB054
    .global _call_via_r4
    .thumb_func
_call_via_r4:
    .incbin "baserom_jp.gba", 0xDB058, 0xDB078 - 0xDB058
    .global _call_via_ip
    .thumb_func
_call_via_ip:
    .incbin "baserom_jp.gba", 0xDB078, 0xDB084 - 0xDB078
    .global memcmp
    .thumb_func
memcmp:
    .incbin "baserom_jp.gba", 0xDB084, 0xDB0D0 - 0xDB084
    .global memcpy
    .thumb_func
memcpy:
    .incbin "baserom_jp.gba", 0xDB0D0, 0xDB264 - 0xDB0D0
    .global strcpy
    .thumb_func
strcpy:
    .incbin "baserom_jp.gba", 0xDB264, 0xDB2B4 - 0xDB264
    .global strlen
    .thumb_func
strlen:
    .incbin "baserom_jp.gba", 0xDB2B4, 0xDB2FC - 0xDB2B4
    .global RetryMemoryAllocation
    .thumb_func
RetryMemoryAllocation:
    .incbin "baserom_jp.gba", 0xDB2FC, 0xDB324 - 0xDB2FC
.else
    .incbin "baserom_us.gba", 0x25CDC, 0x266FC - 0x25CDC
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x26700, 0x26BE8 - 0x26700
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x26BEC, 0x27118 - 0x26BEC
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x2711C, 0x275F4 - 0x2711C
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x275F8, 0x27AE0 - 0x275F8
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x27AE4, 0x28054 - 0x27AE4
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x28058, 0x2851C - 0x28058
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x28520, 0x28A50 - 0x28520
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x28A54, 0x28F84 - 0x28A54
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x28F88, 0x294A0 - 0x28F88
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x294A4, 0x29920 - 0x294A4
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x29924, 0x29E88 - 0x29924
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x29E8C, 0x2A360 - 0x29E8C
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x2A364, 0x2A6F0 - 0x2A364
    .global ShowSelectedToolGraphic__11PlayerActor
    .thumb_func
ShowSelectedToolGraphic__11PlayerActor:
    .incbin "baserom_us.gba", 0x2A6F0, 0x2A768 - 0x2A6F0
    .global RefreshHeldItemGraphic__11PlayerActor
    .thumb_func
RefreshHeldItemGraphic__11PlayerActor:
    .incbin "baserom_us.gba", 0x2A768, 0x2A9B8 - 0x2A768
    .global HideHeldGraphic__11PlayerActor
    .thumb_func
HideHeldGraphic__11PlayerActor:
    .incbin "baserom_us.gba", 0x2A9B8, 0x2AD88 - 0x2A9B8
    .word gWateringCanCapacityByTier
    .incbin "baserom_us.gba", 0x2AD8C, 0x2B33C - 0x2AD8C
    .word gSpringMineCollectionProducts
    .incbin "baserom_us.gba", 0x2B340, 0x2B3D8 - 0x2B340
    .word gLakeMineCollectionProducts
    .incbin "baserom_us.gba", 0x2B3DC, 0x2B45C - 0x2B3DC
    .global __22PlayerSpriteControllerP11PlayerActor
    .thumb_func
__22PlayerSpriteControllerP11PlayerActor:
    .incbin "baserom_us.gba", 0x2B45C, 0x2B5A0 - 0x2B45C
    .word gPlayerSpritePaletteKinds
    .incbin "baserom_us.gba", 0x2B5A4, 0x2BA38 - 0x2B5A4
    .word gPortraitArchivePaletteTrailer
    .incbin "baserom_us.gba", 0x2BA3C, 0x2BA44 - 0x2BA3C
    .word gPlayerOutfitPinkFatiguePalette
    .incbin "baserom_us.gba", 0x2BA48, 0x2BA50 - 0x2BA48
    .word gPlayerOutfitGreenFatiguePalette
    .incbin "baserom_us.gba", 0x2BA54, 0x2BA5C - 0x2BA54
    .word gPlayerOutfitOrangeFatiguePalette
    .incbin "baserom_us.gba", 0x2BA60, 0x2BA68 - 0x2BA60
    .word gPlayerOutfitWhiteFatiguePalette
    .incbin "baserom_us.gba", 0x2BA6C, 0x2BA80 - 0x2BA6C
    .word gPlayerOutfitRedFatiguePalette
    .incbin "baserom_us.gba", 0x2BA84, 0x2BAE8 - 0x2BA84
    .word gPlayerOutfitBluePalette
    .incbin "baserom_us.gba", 0x2BAEC, 0x2BAF4 - 0x2BAEC
    .word gPlayerOutfitPinkPalette
    .incbin "baserom_us.gba", 0x2BAF8, 0x2BB00 - 0x2BAF8
    .word gPlayerOutfitGreenPalette
    .incbin "baserom_us.gba", 0x2BB04, 0x2BB0C - 0x2BB04
    .word gPlayerOutfitOrangePalette
    .incbin "baserom_us.gba", 0x2BB10, 0x2BB24 - 0x2BB10
    .word gPlayerOutfitWhitePalette
    .incbin "baserom_us.gba", 0x2BB28, 0x2BBB0 - 0x2BB28
    .word gPlayerOutfitRedPalette
    .incbin "baserom_us.gba", 0x2BBB4, 0x2BBBC - 0x2BBB4
    .global CreateWorldPlayerEntity
    .thumb_func
CreateWorldPlayerEntity:
    .incbin "baserom_us.gba", 0x2BBBC, 0x2BBD8 - 0x2BBBC
    .global __15PlayerActorBaseP10GameObjectP18GameStateSaveImage
    .thumb_func
__15PlayerActorBaseP10GameObjectP18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x2BBD8, 0x2C268 - 0x2BBD8
    .word gFarmingTutorialPlayerSpritePaletteKinds
    .incbin "baserom_us.gba", 0x2C26C, 0x2C5B0 - 0x2C26C
    .global PlayerActorConstructionHook
    .thumb_func
PlayerActorConstructionHook:
    .incbin "baserom_us.gba", 0x2C5B0, 0x2C70C - 0x2C5B0
    .word gPlayerToolActionParameters
    .incbin "baserom_us.gba", 0x2C710, 0x2C79C - 0x2C710
    .word gPlayerToolActionParameters
    .incbin "baserom_us.gba", 0x2C7A0, 0x2C820 - 0x2C7A0
    .word gCowMiraclePotionPredicate
    .incbin "baserom_us.gba", 0x2C824, 0x2C870 - 0x2C824
    .word gSheepMiraclePotionPredicate
    .incbin "baserom_us.gba", 0x2C874, 0x2C938 - 0x2C874
    .word gAnimalBrushPredicate
    .incbin "baserom_us.gba", 0x2C93C, 0x2C9A0 - 0x2C93C
    .word gAnimalMilkPredicate
    .incbin "baserom_us.gba", 0x2C9A4, 0x2CA1C - 0x2C9A4
    .word gAnimalShearPredicate
    .incbin "baserom_us.gba", 0x2CA20, 0x2CAF8 - 0x2CA20
    .word gAnimalMedicinePredicate
    .incbin "baserom_us.gba", 0x2CAFC, 0x2D0A0 - 0x2CAFC
    .global UpdatePlayerMovementAndCollision
    .thumb_func
UpdatePlayerMovementAndCollision:
    .incbin "baserom_us.gba", 0x2D0A0, 0x2D1B8 - 0x2D0A0
    .word gPlayerCollisionEntitySlots
    .incbin "baserom_us.gba", 0x2D1BC, 0x2D2E4 - 0x2D1BC
    .word gRunningPlayerCollisionEntitySlots
    .incbin "baserom_us.gba", 0x2D2E8, 0x2D42C - 0x2D2E8
    .global SelectActionAnimation__11PlayerActor
    .thumb_func
SelectActionAnimation__11PlayerActor:
    .incbin "baserom_us.gba", 0x2D42C, 0x2D600 - 0x2D42C
    .word gPlayerToolChargeAnimations
    .incbin "baserom_us.gba", 0x2D604, 0x2F318 - 0x2D604
    .word gPlayerFootstepIntervalsByMovementMode
    .incbin "baserom_us.gba", 0x2F31C, 0x2F3CC - 0x2F31C
    .global UpdateAction__11PlayerActorP18HardwareInputStateb
    .thumb_func
UpdateAction__11PlayerActorP18HardwareInputStateb:
    .incbin "baserom_us.gba", 0x2F3CC, 0x30054 - 0x2F3CC
    .word gAnimalToolHitPredicate
    .incbin "baserom_us.gba", 0x30058, 0x301D4 - 0x30058
    .word gPlayerToolSpiralRanks
    .incbin "baserom_us.gba", 0x301D8, 0x305D0 - 0x301D8
    .word gPlayerToolEffectReachByChargeLevel
    .incbin "baserom_us.gba", 0x305D4, 0x32498 - 0x305D4
    .global __12AActorEntityP14GameObjectBaseRC13ActorLocationUiUi
    .thumb_func
__12AActorEntityP14GameObjectBaseRC13ActorLocationUiUi:
    .incbin "baserom_us.gba", 0x32498, 0x324D8 - 0x32498
    .global SetLocation__12AActorEntityRC13ActorLocation
    .thumb_func
SetLocation__12AActorEntityRC13ActorLocation:
    .incbin "baserom_us.gba", 0x324D8, 0x3252C - 0x324D8
    .global GetLocation__C12AActorEntity
    .thumb_func
GetLocation__C12AActorEntity:
    .incbin "baserom_us.gba", 0x3252C, 0x32554 - 0x3252C
    .global SetAnimFacing__12AActorEntityUi
    .thumb_func
SetAnimFacing__12AActorEntityUi:
    .incbin "baserom_us.gba", 0x32554, 0x3256C - 0x32554
    .global SetAnim__12AActorEntityUi
    .thumb_func
SetAnim__12AActorEntityUi:
    .incbin "baserom_us.gba", 0x3256C, 0x326C4 - 0x3256C
    .global StartActorXMotion
    .thumb_func
StartActorXMotion:
    .incbin "baserom_us.gba", 0x326C4, 0x326F8 - 0x326C4
    .global StartActorYMotion
    .thumb_func
StartActorYMotion:
    .incbin "baserom_us.gba", 0x326F8, 0x3272C - 0x326F8
    .global IsActorAxisMotionComplete
    .thumb_func
IsActorAxisMotionComplete:
    .incbin "baserom_us.gba", 0x3272C, 0x32740 - 0x3272C
    .global StartActorSpriteEffect
    .thumb_func
StartActorSpriteEffect:
    .incbin "baserom_us.gba", 0x32740, 0x32784 - 0x32740
    .global StopActorSpriteEffect
    .thumb_func
StopActorSpriteEffect:
    .incbin "baserom_us.gba", 0x32784, 0x3279C - 0x32784
    .global SetActorAuxRenderProfile
    .thumb_func
SetActorAuxRenderProfile:
    .incbin "baserom_us.gba", 0x3279C, 0x327C8 - 0x3279C
    .global GetBox__C12AActorEntity
    .thumb_func
GetBox__C12AActorEntity:
    .incbin "baserom_us.gba", 0x327C8, 0x327E8 - 0x327C8
    .global UpdateWhileSuspended__12AActorEntityRC19EntityUpdateContext
    .thumb_func
UpdateWhileSuspended__12AActorEntityRC19EntityUpdateContext:
    .incbin "baserom_us.gba", 0x327E8, 0x32874 - 0x327E8
    .global vfunc_34__12AActorEntity
    .thumb_func
vfunc_34__12AActorEntity:
    .incbin "baserom_us.gba", 0x32874, 0x32878 - 0x32874
    .global __22EntitySpriteControllerP12AActorEntityUiUiUiUiUib
    .thumb_func
__22EntitySpriteControllerP12AActorEntityUiUiUiUiUib:
    .incbin "baserom_us.gba", 0x32878, 0x329C8 - 0x32878
    .global Update__22EntitySpriteController
    .thumb_func
Update__22EntitySpriteController:
    .incbin "baserom_us.gba", 0x329C8, 0x32A4C - 0x329C8
    .global Draw__22EntitySpriteControllerRC17EntityDrawContext
    .thumb_func
Draw__22EntitySpriteControllerRC17EntityDrawContext:
    .incbin "baserom_us.gba", 0x32A4C, 0x32B20 - 0x32A4C
    .word gEntitySpriteEffectOffsets
    .incbin "baserom_us.gba", 0x32B24, 0x32CBC - 0x32B24
    .global GetActorSpritePriorityMode
    .thumb_func
GetActorSpritePriorityMode:
    .incbin "baserom_us.gba", 0x32CBC, 0x32CF0 - 0x32CBC
    .global __23ScriptVisualEffectActorP10GameObjectP30GameSceneControllerActorRecord
    .thumb_func
__23ScriptVisualEffectActorP10GameObjectP30GameSceneControllerActorRecord:
    .incbin "baserom_us.gba", 0x32CF0, 0x32EFC - 0x32CF0
    .global SetEventScript__12AActorEntityi
    .thumb_func
SetEventScript__12AActorEntityi:
    .incbin "baserom_us.gba", 0x32EFC, 0x33CF4 - 0x32EFC
    .global __18HarvestSpriteActorP10GameObjectUiP13NpcCollectionP4Farm
    .thumb_func
__18HarvestSpriteActorP10GameObjectUiP13NpcCollectionP4Farm:
    .incbin "baserom_us.gba", 0x33CF4, 0x33D70 - 0x33CF4
    .word gHarvestSpriteCharacterIds
    .word gHarvestSpriteInitialAnimations
    .incbin "baserom_us.gba", 0x33D78, 0x33ED8 - 0x33D78
    .word gHarvestSpriteDialogueScripts
    .incbin "baserom_us.gba", 0x33EDC, 0x33EF0 - 0x33EDC
    .global HasNoAvailableHarvestSpriteWorkTarget
    .thumb_func
HasNoAvailableHarvestSpriteWorkTarget:
    .incbin "baserom_us.gba", 0x33EF0, 0x33F50 - 0x33EF0
    .global SetEntityUiResource
    .thumb_func
SetEntityUiResource:
    .incbin "baserom_us.gba", 0x33F50, 0x340DC - 0x33F50
    .word gHarvestSpriteWanderTimings
    .incbin "baserom_us.gba", 0x340E0, 0x34628 - 0x340E0
    .word gEntityUiAnimationLookupTable
    .incbin "baserom_us.gba", 0x3462C, 0x34D10 - 0x3462C
    .word gHarvestSpriteWorkExperienceChances
    .incbin "baserom_us.gba", 0x34D14, 0x34E68 - 0x34D14
    .word gHarvestSpritePaletteKinds
    .incbin "baserom_us.gba", 0x34E6C, 0x34E70 - 0x34E6C
    .word gHarvestSpriteEffectAnimations
    .incbin "baserom_us.gba", 0x34E74, 0x35010 - 0x34E74
    .word gHarvestSpriteEffectAnimations
    .incbin "baserom_us.gba", 0x35014, 0x350B0 - 0x35014
    .word gChildScheduleData
    .incbin "baserom_us.gba", 0x350B4, 0x35ED4 - 0x350B4
    .global __14LilliaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14LilliaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x35ED4, 0x35F00 - 0x35ED4
    .word gLilliaScheduleData
    .incbin "baserom_us.gba", 0x35F04, 0x35F3C - 0x35F04
    .global __12RickNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12RickNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x35F3C, 0x35F68 - 0x35F3C
    .word gRickScheduleData
    .incbin "baserom_us.gba", 0x35F6C, 0x36024 - 0x35F6C
    .global __14PopuriNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14PopuriNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36024, 0x36050 - 0x36024
    .word gPopuriScheduleData
    .incbin "baserom_us.gba", 0x36054, 0x3608C - 0x36054
    .global __14BarleyNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14BarleyNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x3608C, 0x360B8 - 0x3608C
    .word gBarleyScheduleData
    .incbin "baserom_us.gba", 0x360BC, 0x360F8 - 0x360BC
    .global __11MayNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11MayNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x360F8, 0x36124 - 0x360F8
    .word gMayScheduleData
    .incbin "baserom_us.gba", 0x36128, 0x36160 - 0x36128
    .global __15SaibaraNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__15SaibaraNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36160, 0x3618C - 0x36160
    .word gSaibaraScheduleData
    .incbin "baserom_us.gba", 0x36190, 0x361C8 - 0x36190
    .global __12GrayNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12GrayNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x361C8, 0x361F4 - 0x361C8
    .word gGrayScheduleData
    .incbin "baserom_us.gba", 0x361F8, 0x362B0 - 0x361F8
    .global __12DukeNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12DukeNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x362B0, 0x362DC - 0x362B0
    .word gDukeScheduleData
    .incbin "baserom_us.gba", 0x362E0, 0x36318 - 0x362E0
    .global __13MannaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13MannaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36318, 0x36344 - 0x36318
    .word gMannaScheduleData
    .incbin "baserom_us.gba", 0x36348, 0x36380 - 0x36348
    .global __13BasilNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13BasilNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36380, 0x363AC - 0x36380
    .word gBasilScheduleData
    .incbin "baserom_us.gba", 0x363B0, 0x363EC - 0x363B0
    .global __12AnnaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12AnnaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x363EC, 0x36418 - 0x363EC
    .word gAnnaScheduleData
    .incbin "baserom_us.gba", 0x3641C, 0x36454 - 0x3641C
    .global __12MaryNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12MaryNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36454, 0x36480 - 0x36454
    .word gMaryScheduleData
    .incbin "baserom_us.gba", 0x36484, 0x364BC - 0x36484
    .global __14ThomasNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14ThomasNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x364BC, 0x364E8 - 0x364BC
    .word gThomasScheduleData
    .incbin "baserom_us.gba", 0x364EC, 0x36524 - 0x364EC
    .global __14HarrisNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14HarrisNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36524, 0x36550 - 0x36524
    .word gHarrisScheduleData
    .incbin "baserom_us.gba", 0x36554, 0x3658C - 0x36554
    .global __13EllenNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13EllenNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x3658C, 0x365B4 - 0x3658C
    .word gEllenScheduleData
    .incbin "baserom_us.gba", 0x365B8, 0x365F4 - 0x365B8
    .global __11StuNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11StuNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x365F4, 0x36620 - 0x365F4
    .word gStuScheduleData
    .incbin "baserom_us.gba", 0x36624, 0x3665C - 0x36624
    .global __12JeffNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12JeffNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x3665C, 0x36688 - 0x3665C
    .word gJeffScheduleData
    .incbin "baserom_us.gba", 0x3668C, 0x366C4 - 0x3668C
    .global __13SashaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13SashaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x366C4, 0x366F0 - 0x366C4
    .word gSashaScheduleData
    .incbin "baserom_us.gba", 0x366F4, 0x3672C - 0x366F4
    .global __13KarenNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13KarenNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x3672C, 0x36758 - 0x3672C
    .word gKarenScheduleData
    .incbin "baserom_us.gba", 0x3675C, 0x36794 - 0x3675C
    .global __14DoctorNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14DoctorNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36794, 0x367C0 - 0x36794
    .word gDoctorScheduleData
    .incbin "baserom_us.gba", 0x367C4, 0x36870 - 0x367C4
    .global __12ElliNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12ElliNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36870, 0x368A0 - 0x36870
    .word gElliScheduleData
    .incbin "baserom_us.gba", 0x368A4, 0x368D4 - 0x368A4
    .global __14CarterNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__14CarterNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x368D4, 0x36900 - 0x368D4
    .word gCarterScheduleData
    .incbin "baserom_us.gba", 0x36904, 0x3693C - 0x36904
    .global __13CliffNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13CliffNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x3693C, 0x36968 - 0x3693C
    .word gCliffScheduleData
    .incbin "baserom_us.gba", 0x3696C, 0x36A40 - 0x3696C
    .global __12DougNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12DougNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36A40, 0x36A6C - 0x36A40
    .word gDougScheduleData
    .incbin "baserom_us.gba", 0x36A70, 0x36AA4 - 0x36A70
    .global __17LouOrRubyNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__17LouOrRubyNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36AA4, 0x36AD0 - 0x36AA4
    .word gLouScheduleData
    .incbin "baserom_us.gba", 0x36AD4, 0x36B0C - 0x36AD4
    .global __11AnnNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11AnnNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36B0C, 0x36B38 - 0x36B0C
    .word gAnnScheduleData
    .incbin "baserom_us.gba", 0x36B3C, 0x36B74 - 0x36B3C
    .global __11KaiNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11KaiNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36B74, 0x36BA0 - 0x36B74
    .word gKaiScheduleData
    .incbin "baserom_us.gba", 0x36BA4, 0x36C5C - 0x36BA4
    .global __12GotzNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12GotzNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36C5C, 0x36C88 - 0x36C5C
    .word gGotzScheduleData
    .incbin "baserom_us.gba", 0x36C8C, 0x36D30 - 0x36C8C
    .global __12ZackNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__12ZackNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36D30, 0x36D5C - 0x36D30
    .word gZackScheduleData
    .incbin "baserom_us.gba", 0x36D60, 0x36E2C - 0x36D60
    .global __11WonNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11WonNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36E2C, 0x36E58 - 0x36E2C
    .word gWonScheduleData
    .incbin "baserom_us.gba", 0x36E5C, 0x36F00 - 0x36E5C
    .global __15GourmetNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__15GourmetNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36F00, 0x36F2C - 0x36F00
    .word gGourmetScheduleData
    .incbin "baserom_us.gba", 0x36F30, 0x36FD8 - 0x36F30
    .global __22HarvestGoddessNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__22HarvestGoddessNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x36FD8, 0x37034 - 0x36FD8
    .global __13KappaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13KappaNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x37034, 0x37090 - 0x37034
    .global __11VanNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__11VanNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x37090, 0x370BC - 0x37090
    .word gVanScheduleData
    .incbin "baserom_us.gba", 0x370C0, 0x370F8 - 0x370C0
    .global __13ChildNpcActorP10GameObjectP3NpcPC18GameStateSaveImage
    .thumb_func
__13ChildNpcActorP10GameObjectP3NpcPC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x370F8, 0x3712C - 0x370F8
    .word gChildScheduleData
    .incbin "baserom_us.gba", 0x37130, 0x37290 - 0x37130
    .word gChildIdleAnimationChoices
    .incbin "baserom_us.gba", 0x37294, 0x37800 - 0x37294
    .word gSouthTownRoamingNpc1BehaviorTimings
    .incbin "baserom_us.gba", 0x37804, 0x378EC - 0x37804
    .word gSouthTownRoamingNpc1BehaviorAnimations
    .incbin "baserom_us.gba", 0x378F0, 0x379A8 - 0x378F0
    .word gSouthTownRoamingNpc2BehaviorTimings
    .incbin "baserom_us.gba", 0x379AC, 0x37A98 - 0x379AC
    .word gSouthTownRoamingNpc2BehaviorAnimations
    .incbin "baserom_us.gba", 0x37A9C, 0x37B50 - 0x37A9C
    .word gYodelRanchHouseRoamingNpcBehaviorTimings
    .incbin "baserom_us.gba", 0x37B54, 0x37BC0 - 0x37B54
    .word gYodelRanchHouseRoamingNpcBehaviorAnimations
    .incbin "baserom_us.gba", 0x37BC4, 0x37C9C - 0x37BC4
    .word gInnSecondFloorRoamingNpcBehaviorTimings
    .incbin "baserom_us.gba", 0x37CA0, 0x37D0C - 0x37CA0
    .word gInnSecondFloorRoamingNpcBehaviorAnimations
    .incbin "baserom_us.gba", 0x37D10, 0x37D24 - 0x37D10
    .global CreateSouthTownRoamingNpc1
    .thumb_func
CreateSouthTownRoamingNpc1:
    .incbin "baserom_us.gba", 0x37D24, 0x37D98 - 0x37D24
    .global CreateSouthTownRoamingNpc2
    .thumb_func
CreateSouthTownRoamingNpc2:
    .incbin "baserom_us.gba", 0x37D98, 0x37E10 - 0x37D98
    .global CreateYodelRanchHouseRoamingNpc
    .thumb_func
CreateYodelRanchHouseRoamingNpc:
    .incbin "baserom_us.gba", 0x37E10, 0x37E48 - 0x37E10
    .global CreateInnSecondFloorRoamingNpc
    .thumb_func
CreateInnSecondFloorRoamingNpc:
    .incbin "baserom_us.gba", 0x37E48, 0x37F8C - 0x37E48
    .global __13CoopEggEntityP14GameObjectBaseRC8Location
    .thumb_func
__13CoopEggEntityP14GameObjectBaseRC8Location:
    .incbin "baserom_us.gba", 0x37F8C, 0x380E0 - 0x37F8C
    .global __20ShippingBasketEntityP10GameObjectP22ShippingBasketContents
    .thumb_func
__20ShippingBasketEntityP10GameObjectP22ShippingBasketContents:
    .incbin "baserom_us.gba", 0x380E0, 0x382F0 - 0x380E0
    .global __13DogBallEntityP10GameObjectP8Location
    .thumb_func
__13DogBallEntityP10GameObjectP8Location:
    .incbin "baserom_us.gba", 0x382F0, 0x3863C - 0x382F0
    .global SetCarriedPosition__13DogBallEntityiiUiUi
    .thumb_func
SetCarriedPosition__13DogBallEntityiiUiUi:
    .incbin "baserom_us.gba", 0x3863C, 0x38660 - 0x3863C
    .global UpdateCarriedAnimation__13DogBallEntityUiUi
    .thumb_func
UpdateCarriedAnimation__13DogBallEntityUiUi:
    .incbin "baserom_us.gba", 0x38660, 0x387C4 - 0x38660
    .global StopBeingCarried__13DogBallEntity
    .thumb_func
StopBeingCarried__13DogBallEntity:
    .incbin "baserom_us.gba", 0x387C4, 0x38A08 - 0x387C4
    .global __21EntityEventEffectHostP10GameObjectP14GameEventState
    .thumb_func
__21EntityEventEffectHostP10GameObjectP14GameEventState:
    .incbin "baserom_us.gba", 0x38A08, 0x38A80 - 0x38A08
    .global CreateEntityNewYearSunriseEffect
    .thumb_func
CreateEntityNewYearSunriseEffect:
    .incbin "baserom_us.gba", 0x38A80, 0x38A90 - 0x38A80
    .global PlayEntityNewYearSunriseEffect
    .thumb_func
PlayEntityNewYearSunriseEffect:
    .incbin "baserom_us.gba", 0x38A90, 0x38AB4 - 0x38A90
    .global DestroyEntityNewYearSunriseEffect
    .thumb_func
DestroyEntityNewYearSunriseEffect:
    .incbin "baserom_us.gba", 0x38AB4, 0x38AC4 - 0x38AB4
    .global PlayEntityStarSparkleEffect
    .thumb_func
PlayEntityStarSparkleEffect:
    .incbin "baserom_us.gba", 0x38AC4, 0x39030 - 0x38AC4
    .word gEntityEventSparklePositions
    .incbin "baserom_us.gba", 0x39034, 0x39B70 - 0x39034
    .global __12WildDogActorP10GameObjectP18WildDogRuntimeData
    .thumb_func
__12WildDogActorP10GameObjectP18WildDogRuntimeData:
    .incbin "baserom_us.gba", 0x39B70, 0x3A028 - 0x39B70
    .word gWildDogMotionAnimations
    .incbin "baserom_us.gba", 0x3A02C, 0x3A44C - 0x3A02C
    .word gWorldAmbientSpawnPositions
    .incbin "baserom_us.gba", 0x3A450, 0x3A600 - 0x3A450
    .word gWorldAmbientSineTable
    .incbin "baserom_us.gba", 0x3A604, 0x3A61C - 0x3A604
    .word gWorldAmbientSineTable
    .incbin "baserom_us.gba", 0x3A620, 0x3A6B4 - 0x3A620
    .word gWorldAmbientNightSpawnWeights
    .word gWorldAmbientDaySpawnWeights
    .incbin "baserom_us.gba", 0x3A6BC, 0x3AA64 - 0x3A6BC
    .global CreateWorldAmbientEntity
    .thumb_func
CreateWorldAmbientEntity:
    .incbin "baserom_us.gba", 0x3AA64, 0x3AB70 - 0x3AA64
    .global SelectMapDataId
    .thumb_func
SelectMapDataId:
    .incbin "baserom_us.gba", 0x3AB70, 0x3AE30 - 0x3AB70
    .global __22EntityAuxiliarySpritesP14GameObjectBase
    .thumb_func
__22EntityAuxiliarySpritesP14GameObjectBase:
    .incbin "baserom_us.gba", 0x3AE30, 0x3AF78 - 0x3AE30
    .global _._22EntityAuxiliarySprites
    .thumb_func
_._22EntityAuxiliarySprites:
    .incbin "baserom_us.gba", 0x3AF78, 0x3AFD8 - 0x3AF78
    .global PrepareResources__22EntityAuxiliarySpritesR16HardwareDmaQueue
    .thumb_func
PrepareResources__22EntityAuxiliarySpritesR16HardwareDmaQueue:
    .incbin "baserom_us.gba", 0x3AFD8, 0x3B1A0 - 0x3AFD8
    .global __22GameSceneWeatherEffectP10GameObjectP23IndexedResourceProviderQ222GameSceneWeatherEffect4KindUi
    .thumb_func
__22GameSceneWeatherEffectP10GameObjectP23IndexedResourceProviderQ222GameSceneWeatherEffect4KindUi:
    .incbin "baserom_us.gba", 0x3B1A0, 0x3B3A8 - 0x3B1A0
    .global _._22GameSceneWeatherEffect
    .thumb_func
_._22GameSceneWeatherEffect:
    .incbin "baserom_us.gba", 0x3B3A8, 0x3B428 - 0x3B3A8
    .global PrepareResources__22GameSceneWeatherEffectR16HardwareDmaQueue
    .thumb_func
PrepareResources__22GameSceneWeatherEffectR16HardwareDmaQueue:
    .incbin "baserom_us.gba", 0x3B428, 0x3B5A8 - 0x3B428
    .global UpdateParticles__22GameSceneWeatherEffect
    .thumb_func
UpdateParticles__22GameSceneWeatherEffect:
    .incbin "baserom_us.gba", 0x3B5A8, 0x3B5D8 - 0x3B5A8
    .word gWorldWeatherParticleMotion
    .incbin "baserom_us.gba", 0x3B5DC, 0x3B668 - 0x3B5DC
    .global Draw__22GameSceneWeatherEffectP21WorldSpriteDrawBuffer
    .thumb_func
Draw__22GameSceneWeatherEffectP21WorldSpriteDrawBuffer:
    .incbin "baserom_us.gba", 0x3B668, 0x3B858 - 0x3B668
    .word gText_SceneTextVariables_GreedyWitch
    .incbin "baserom_us.gba", 0x3B85C, 0x3B8A4 - 0x3B85C
    .word gText_EmptyUiLabel
    .incbin "baserom_us.gba", 0x3B8A8, 0x3B920 - 0x3B8A8
    .word gText_UnnamedSetting
    .incbin "baserom_us.gba", 0x3B924, 0x3B9B0 - 0x3B924
    .global Set__22GameSceneTextVariablesUiPCc
    .thumb_func
Set__22GameSceneTextVariablesUiPCc:
    .incbin "baserom_us.gba", 0x3B9B0, 0x3B9F0 - 0x3B9B0
    .global __25FarmingTutorialTransitionG20SceneTransitionOwneri
    .thumb_func
__25FarmingTutorialTransitionG20SceneTransitionOwneri:
    .incbin "baserom_us.gba", 0x3B9F0, 0x3BB1C - 0x3B9F0
    .word __vt_6AScene
    .incbin "baserom_us.gba", 0x3BB20, 0x3BBBC - 0x3BB20
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0x3BBC0, 0x3BD88 - 0x3BBC0
    .word gUiSharedTileByteCount
    .word gUiSharedTiles
    .incbin "baserom_us.gba", 0x3BD90, 0x3C3B8 - 0x3BD90
    .word gMenuEntryLabels
    .incbin "baserom_us.gba", 0x3C3BC, 0x3C7C8 - 0x3C3BC
    .word gMenuEntryLabels
    .incbin "baserom_us.gba", 0x3C7CC, 0x3CA80 - 0x3C7CC
    .word gMapClockStatusHudSpriteArchive
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x3CA88, 0x3CA90 - 0x3CA88
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3CA94, 0x3D040 - 0x3CA94
    .global UpdateMapClockStatusHudCalendar
    .thumb_func
UpdateMapClockStatusHudCalendar:
    .incbin "baserom_us.gba", 0x3D040, 0x3D124 - 0x3D040
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D128, 0x3D168 - 0x3D128
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D16C, 0x3D284 - 0x3D16C
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D288, 0x3D344 - 0x3D288
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D348, 0x3D3E0 - 0x3D348
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D3E4, 0x3D420 - 0x3D3E4
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D424, 0x3D46C - 0x3D424
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D470, 0x3D530 - 0x3D470
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D534, 0x3D598 - 0x3D534
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D59C, 0x3D5D8 - 0x3D59C
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D5DC, 0x3D604 - 0x3D5DC
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D608, 0x3D690 - 0x3D608
    .word gMapClockStatusGlyphTiles
    .incbin "baserom_us.gba", 0x3D694, 0x3D978 - 0x3D694
    .word gNpcFestivalScheduleDates
    .incbin "baserom_us.gba", 0x3D97C, 0x3DAD8 - 0x3D97C
    .global InitializeSchedules__13NpcCollectionRC18GameStateSaveImage
    .thumb_func
InitializeSchedules__13NpcCollectionRC18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x3DAD8, 0x3DCA8 - 0x3DAD8
    .word gLilliaScheduleData
    .word gRickScheduleData
    .word gPopuriScheduleData
    .word gBarleyScheduleData
    .word gMayScheduleData
    .word gSaibaraScheduleData
    .word gGrayScheduleData
    .word gDukeScheduleData
    .word gMannaScheduleData
    .word gBasilScheduleData
    .word gAnnaScheduleData
    .word gMaryScheduleData
    .word gThomasScheduleData
    .word gHarrisScheduleData
    .word gEllenScheduleData
    .word gStuScheduleData
    .word gJeffScheduleData
    .word gSashaScheduleData
    .word gKarenScheduleData
    .word gDoctorScheduleData
    .word gElliScheduleData
    .word gCarterScheduleData
    .word gCliffScheduleData
    .word gDougScheduleData
    .word gAnnScheduleData
    .word gKaiScheduleData
    .word gGotzScheduleData
    .word gZackScheduleData
    .word gWonScheduleData
    .word gGourmetScheduleData
    .word gVanScheduleData
    .word gLouScheduleData
    .word gChildScheduleData
    .global SelectRickSchedule
    .thumb_func
SelectRickSchedule:
    .incbin "baserom_us.gba", 0x3DD2C, 0x3DE90 - 0x3DD2C
    .global SelectPopuriSchedule
    .thumb_func
SelectPopuriSchedule:
    .incbin "baserom_us.gba", 0x3DE90, 0x3DF5C - 0x3DE90
    .global SelectLilliaSchedule
    .thumb_func
SelectLilliaSchedule:
    .incbin "baserom_us.gba", 0x3DF5C, 0x3DFAC - 0x3DF5C
    .global SelectChildSchedule
    .thumb_func
SelectChildSchedule:
    .incbin "baserom_us.gba", 0x3DFAC, 0x3E004 - 0x3DFAC
    .global SelectCliffSchedule
    .thumb_func
SelectCliffSchedule:
    .incbin "baserom_us.gba", 0x3E004, 0x3E238 - 0x3E004
    .global SelectZackSchedule
    .thumb_func
SelectZackSchedule:
    .incbin "baserom_us.gba", 0x3E238, 0x3E264 - 0x3E238
    .global SelectDoctorSchedule
    .thumb_func
SelectDoctorSchedule:
    .incbin "baserom_us.gba", 0x3E264, 0x3E3E0 - 0x3E264
    .global SelectGourmetSchedule
    .thumb_func
SelectGourmetSchedule:
    .incbin "baserom_us.gba", 0x3E3E0, 0x3E430 - 0x3E3E0
    .global SelectEllenSchedule
    .thumb_func
SelectEllenSchedule:
    .incbin "baserom_us.gba", 0x3E430, 0x3E474 - 0x3E430
    .global SelectJeffSchedule
    .thumb_func
SelectJeffSchedule:
    .incbin "baserom_us.gba", 0x3E474, 0x3E4C8 - 0x3E474
    .global SelectKarenSchedule
    .thumb_func
SelectKarenSchedule:
    .incbin "baserom_us.gba", 0x3E4C8, 0x3E574 - 0x3E4C8
    .global SelectSashaSchedule
    .thumb_func
SelectSashaSchedule:
    .incbin "baserom_us.gba", 0x3E574, 0x3E5CC - 0x3E574
    .global SelectDougSchedule
    .thumb_func
SelectDougSchedule:
    .incbin "baserom_us.gba", 0x3E5CC, 0x3E634 - 0x3E5CC
    .global SelectAnnSchedule
    .thumb_func
SelectAnnSchedule:
    .incbin "baserom_us.gba", 0x3E634, 0x3E698 - 0x3E634
    .global IsLouSundayScheduleActive
    .thumb_func
IsLouSundayScheduleActive:
    .incbin "baserom_us.gba", 0x3E698, 0x3E6D4 - 0x3E698
    .global SelectBasilSchedule
    .thumb_func
SelectBasilSchedule:
    .incbin "baserom_us.gba", 0x3E6D4, 0x3E72C - 0x3E6D4
    .global SelectMarySchedule
    .thumb_func
SelectMarySchedule:
    .incbin "baserom_us.gba", 0x3E72C, 0x3E7D0 - 0x3E72C
    .global SelectAnnaSchedule
    .thumb_func
SelectAnnaSchedule:
    .incbin "baserom_us.gba", 0x3E7D0, 0x3E834 - 0x3E7D0
    .global SelectWonSchedule
    .thumb_func
SelectWonSchedule:
    .incbin "baserom_us.gba", 0x3E834, 0x3E898 - 0x3E834
    .global SelectThomasSchedule
    .thumb_func
SelectThomasSchedule:
    .incbin "baserom_us.gba", 0x3E898, 0x3E928 - 0x3E898
    .global SelectElliSchedule
    .thumb_func
SelectElliSchedule:
    .incbin "baserom_us.gba", 0x3E928, 0x3E978 - 0x3E928
    .global SelectStuSchedule
    .thumb_func
SelectStuSchedule:
    .incbin "baserom_us.gba", 0x3E978, 0x3EA04 - 0x3E978
    .global SelectDukeSchedule
    .thumb_func
SelectDukeSchedule:
    .incbin "baserom_us.gba", 0x3EA04, 0x3EA78 - 0x3EA04
    .global SelectMannaSchedule
    .thumb_func
SelectMannaSchedule:
    .incbin "baserom_us.gba", 0x3EA78, 0x3EAF0 - 0x3EA78
    .global IsVanWednesdayScheduleActive
    .thumb_func
IsVanWednesdayScheduleActive:
    .incbin "baserom_us.gba", 0x3EAF0, 0x3EB2C - 0x3EAF0
    .global SelectHarrisSchedule
    .thumb_func
SelectHarrisSchedule:
    .incbin "baserom_us.gba", 0x3EB2C, 0x3EB70 - 0x3EB2C
    .global SelectCarterSchedule
    .thumb_func
SelectCarterSchedule:
    .incbin "baserom_us.gba", 0x3EB70, 0x3EBE4 - 0x3EB70
    .global SelectKaiSchedule
    .thumb_func
SelectKaiSchedule:
    .incbin "baserom_us.gba", 0x3EBE4, 0x3ECBC - 0x3EBE4
    .global SelectGraySchedule
    .thumb_func
SelectGraySchedule:
    .incbin "baserom_us.gba", 0x3ECBC, 0x3EE30 - 0x3ECBC
    .global SelectSaibaraSchedule
    .thumb_func
SelectSaibaraSchedule:
    .incbin "baserom_us.gba", 0x3EE30, 0x3EEAC - 0x3EE30
    .global SelectGotzSchedule
    .thumb_func
SelectGotzSchedule:
    .incbin "baserom_us.gba", 0x3EEAC, 0x3EFB8 - 0x3EEAC
    .global SelectMaySchedule
    .thumb_func
SelectMaySchedule:
    .incbin "baserom_us.gba", 0x3EFB8, 0x3F03C - 0x3EFB8
    .global SelectBarleySchedule
    .thumb_func
SelectBarleySchedule:
    .incbin "baserom_us.gba", 0x3F03C, 0x3F0B4 - 0x3F03C
    .global _._13AScriptEngine
    .thumb_func
_._13AScriptEngine:
    .incbin "baserom_us.gba", 0x3F0B4, 0x3F9DC - 0x3F0B4
    .word gScriptVmError
    .incbin "baserom_us.gba", 0x3F9E0, 0x3F9F0 - 0x3F9E0
    .global __12ScriptEngineP18GameStateSaveImage
    .thumb_func
__12ScriptEngineP18GameStateSaveImage:
    .incbin "baserom_us.gba", 0x3F9F0, 0x3FA64 - 0x3F9F0
    .global LoadById__12ScriptEngineii
    .thumb_func
LoadById__12ScriptEngineii:
    .incbin "baserom_us.gba", 0x3FA64, 0x3FA8C - 0x3FA64
    .global SetScene__12ScriptEngineP9GameScene
    .thumb_func
SetScene__12ScriptEngineP9GameScene:
    .incbin "baserom_us.gba", 0x3FA8C, 0x3FA98 - 0x3FA8C
    .global ClearScene__12ScriptEngine
    .thumb_func
ClearScene__12ScriptEngine:
    .incbin "baserom_us.gba", 0x3FA98, 0x407B4 - 0x3FA98
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x407B8, 0x40804 - 0x407B8
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40808, 0x40854 - 0x40808
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40858, 0x408D0 - 0x40858
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x408D4, 0x40968 - 0x408D4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x4096C, 0x40984 - 0x4096C
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40988, 0x409A4 - 0x40988
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x409A8, 0x40A38 - 0x409A8
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40A3C, 0x40A54 - 0x40A3C
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40A58, 0x40A70 - 0x40A58
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40A74, 0x40A90 - 0x40A74
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40A94, 0x40B38 - 0x40A94
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40B3C, 0x40B54 - 0x40B3C
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40B58, 0x40B70 - 0x40B58
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40B74, 0x40B8C - 0x40B74
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40B90, 0x40BA8 - 0x40B90
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40BAC, 0x40C14 - 0x40BAC
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40C18, 0x40C38 - 0x40C18
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40C3C, 0x40CB8 - 0x40C3C
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40CBC, 0x40CD4 - 0x40CBC
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40CD8, 0x40CF4 - 0x40CD8
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40CF8, 0x40D88 - 0x40CF8
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40D8C, 0x40DA4 - 0x40D8C
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40DA8, 0x40DC0 - 0x40DA8
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40DC4, 0x40DE0 - 0x40DC4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40DE4, 0x40E88 - 0x40DE4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40E8C, 0x40EA4 - 0x40E8C
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40EA8, 0x40EC0 - 0x40EA8
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40EC4, 0x40EDC - 0x40EC4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40EE0, 0x40EFC - 0x40EE0
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40F00, 0x40FB8 - 0x40F00
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40FBC, 0x40FD0 - 0x40FBC
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40FD4, 0x40FEC - 0x40FD4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x40FF0, 0x41008 - 0x40FF0
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x4100C, 0x41024 - 0x4100C
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x41028, 0x41044 - 0x41028
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x41048, 0x41318 - 0x41048
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x4131C, 0x43654 - 0x4131C
    .word gCookingFestivalDishCategoryRatingThresholds
    .incbin "baserom_us.gba", 0x43658, 0x436CC - 0x43658
    .word gThomasStockingGiftSelectionWeights
    .incbin "baserom_us.gba", 0x436D0, 0x436F8 - 0x436D0
    .word gSpouseGiftArticleSelectionEntries
    .incbin "baserom_us.gba", 0x436FC, 0x4384C - 0x436FC
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x43850, 0x441E0 - 0x43850
    .word gFarmHouseBedXPositions
    .incbin "baserom_us.gba", 0x441E4, 0x45094 - 0x441E4
    .word gText_ScriptEngineUi_Error
    .incbin "baserom_us.gba", 0x45098, 0x50D58 - 0x45098
    .global Clear2DGfxBuffer
    .thumb_func
Clear2DGfxBuffer:
    .incbin "baserom_us.gba", 0x50D58, 0x50D94 - 0x50D58
    .global Clear2DGfxBufferRect
    .thumb_func
Clear2DGfxBufferRect:
    .incbin "baserom_us.gba", 0x50D94, 0x50EA8 - 0x50D94
    .global DrawStringTo2DGfxBuffer
    .thumb_func
DrawStringTo2DGfxBuffer:
    .incbin "baserom_us.gba", 0x50EA8, 0x511E0 - 0x50EA8
    .word gUnk_PreUiTextLayoutDigitRows - 3 * 0x30
    .word gUnk_PreUiTextLayoutFullWidthSpace
    .word gUnk_PreUiTextLayoutFullWidthHyphen
    .incbin "baserom_us.gba", 0x511EC, 0x5123C - 0x511EC
    .global FormatSignedDecimal
    .thumb_func
FormatSignedDecimal:
    .incbin "baserom_us.gba", 0x5123C, 0x51830 - 0x5123C
    .word gUiSharedPalette
    .word gUiHandCursorArchive
    .incbin "baserom_us.gba", 0x51838, 0x51C20 - 0x51838
    .word gUiSharedTileByteCount
    .word gUiSharedTiles
    .incbin "baserom_us.gba", 0x51C28, 0x51C40 - 0x51C28
    .word gUiHandCursorArchive
    .word gDialogueChoiceCursorArchive
    .incbin "baserom_us.gba", 0x51C48, 0x51C4C - 0x51C48
    .word gUiHeartIndicatorArchive
    .incbin "baserom_us.gba", 0x51C50, 0x52B38 - 0x51C50
    .word gUiTextLayoutPositionTable
    .incbin "baserom_us.gba", 0x52B3C, 0x52C6C - 0x52B3C
    .word gUiTextLayoutPositionTable
    .incbin "baserom_us.gba", 0x52C70, 0x52CE8 - 0x52C70
    .word gUiTextLayoutPositionTable
    .incbin "baserom_us.gba", 0x52CEC, 0x52DAC - 0x52CEC
    .word gUiTextLayoutPositionTable
    .incbin "baserom_us.gba", 0x52DB0, 0x53278 - 0x52DB0
    .global __12UiStateOwnerUiUiUiUiRC17ObjTileCollectionRC20ObjPaletteCollection
    .thumb_func
__12UiStateOwnerUiUiUiUiRC17ObjTileCollectionRC20ObjPaletteCollection:
    .incbin "baserom_us.gba", 0x53278, 0x532C4 - 0x53278
    .global _._12UiStateOwner
    .thumb_func
_._12UiStateOwner:
    .incbin "baserom_us.gba", 0x532C4, 0x532EC - 0x532C4
    .global GetState__C12UiStateOwner
    .thumb_func
GetState__C12UiStateOwner:
    .incbin "baserom_us.gba", 0x532EC, 0x532F4 - 0x532EC
    .global Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot
    .thumb_func
Update__C12UiStateOwnerP18HardwareInputStateP25HardwareSpriteBufferStateP20HardwareDisplayStateP18HardwareLinkedListP21HardwareInterruptListP23HardwareMusicPlayerSlot:
    .incbin "baserom_us.gba", 0x532F4, 0x53314 - 0x532F4
    .global OpenUiWindow
    .thumb_func
OpenUiWindow:
    .incbin "baserom_us.gba", 0x53314, 0x53320 - 0x53314
    .global OpenUiWindowImmediately
    .thumb_func
OpenUiWindowImmediately:
    .incbin "baserom_us.gba", 0x53320, 0x5332C - 0x53320
    .global CloseUiWindow
    .thumb_func
CloseUiWindow:
    .incbin "baserom_us.gba", 0x5332C, 0x53380 - 0x5332C
    .global SetUiWindowTextAtSpeedWithVariables
    .thumb_func
SetUiWindowTextAtSpeedWithVariables:
    .incbin "baserom_us.gba", 0x53380, 0x533A8 - 0x53380
    .global GetChoiceResult__C12UiStateOwner
    .thumb_func
GetChoiceResult__C12UiStateOwner:
    .incbin "baserom_us.gba", 0x533A8, 0x533C4 - 0x533A8
    .global SetUiWindowChoices
    .thumb_func
SetUiWindowChoices:
    .incbin "baserom_us.gba", 0x533C4, 0x533E8 - 0x533C4
    .global SetUiWindowPromptChoices
    .thumb_func
SetUiWindowPromptChoices:
    .incbin "baserom_us.gba", 0x533E8, 0x53408 - 0x533E8
    .global ShowPortrait__C12UiStateOwnerUi
    .thumb_func
ShowPortrait__C12UiStateOwnerUi:
    .incbin "baserom_us.gba", 0x53408, 0x53414 - 0x53408
    .global HideUiWindowPortrait
    .thumb_func
HideUiWindowPortrait:
    .incbin "baserom_us.gba", 0x53414, 0x53420 - 0x53414
    .global SetUiWindowNameplate
    .thumb_func
SetUiWindowNameplate:
    .incbin "baserom_us.gba", 0x53420, 0x5342C - 0x53420
    .global HideUiWindowNameplate
    .thumb_func
HideUiWindowNameplate:
    .incbin "baserom_us.gba", 0x5342C, 0x53438 - 0x5342C
    .global ShowHeartIndicator__C12UiStateOwnerUi
    .thumb_func
ShowHeartIndicator__C12UiStateOwnerUi:
    .incbin "baserom_us.gba", 0x53438, 0x53444 - 0x53438
    .global HideHeartIndicator__C12UiStateOwner
    .thumb_func
HideHeartIndicator__C12UiStateOwner:
    .incbin "baserom_us.gba", 0x53444, 0x53450 - 0x53444
    .global ClearUiStateLowFlags
    .thumb_func
ClearUiStateLowFlags:
    .incbin "baserom_us.gba", 0x53450, 0x538D8 - 0x53450
    .global DrawUiTextWindowBorder
    .thumb_func
DrawUiTextWindowBorder:
    .incbin "baserom_us.gba", 0x538D8, 0x53AB4 - 0x538D8
    .word gUiNavigationArrowArchive
    .incbin "baserom_us.gba", 0x53AB8, 0x53F98 - 0x53AB8
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0x53FA0, 0x53FA4 - 0x53FA0
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0x53FA8, 0x53FDC - 0x53FA8
    .word gFrisbeeScoreboardCharacterCodes
    .incbin "baserom_us.gba", 0x53FE0, 0x54298 - 0x53FE0
    .word gText_FrisbeeScoreboard_ContestantNames - 14
    .incbin "baserom_us.gba", 0x5429C, 0x542C8 - 0x5429C
    .word gText_Frisbee_TournamentScoreboard
    .incbin "baserom_us.gba", 0x542CC, 0x5488C - 0x542CC
    .word gAnimalFestivalRankingScoreTable
    .incbin "baserom_us.gba", 0x54890, 0x54CCC - 0x54890
    .word gActorIndexedResourceArchive
    .word gFrisbeeInterfaceSpriteArchive
    .word gFrisbeeDirectionArrowArchive
    .word gMinigameStartBannerArchive
    .word gMinigamePauseBannerArchive
    .word gMinigameMissBannerArchive
    .word gCommonIndexedResourceArchive
    .word gFrisbeeGoodBannerArchive
    .word gMinigameDustPuffArchive
    .word gCharacterEmotionBubbleArchive
    .incbin "baserom_us.gba", 0x54CF4, 0x55DD8 - 0x54CF4
    .word gText_Frisbee_ExplanationQuestion
    .incbin "baserom_us.gba", 0x55DDC, 0x55DE8 - 0x55DDC
    .word gText_Frisbee_ExplanationCursorTiming
    .incbin "baserom_us.gba", 0x55DEC, 0x55DF8 - 0x55DEC
    .word gText_Frisbee_ExplanationGreenZone
    .incbin "baserom_us.gba", 0x55DFC, 0x55E08 - 0x55DFC
    .word gText_Frisbee_ExplanationRedZone
    .incbin "baserom_us.gba", 0x55E0C, 0x55E24 - 0x55E0C
    .word gText_Frisbee_ExplanationPractice
    .incbin "baserom_us.gba", 0x55E28, 0x55E4C - 0x55E28
    .word gText_Frisbee_ExplanationTournament
    .incbin "baserom_us.gba", 0x55E50, 0x55E74 - 0x55E50
    .word gText_Frisbee_ExplainAgain
    .word gText_Frisbee_No
    .word gText_Frisbee_Yes
    .incbin "baserom_us.gba", 0x55E80, 0x55E90 - 0x55E80
    .word gText_Frisbee_ThrowAgain
    .incbin "baserom_us.gba", 0x55E94, 0x55EA0 - 0x55E94
    .word gText_Frisbee_TournamentFinished
    .incbin "baserom_us.gba", 0x55EA4, 0x55EC4 - 0x55EA4
    .word gText_Frisbee_PlayAgain
    .word gText_Frisbee_Yes
    .word gText_Frisbee_No
    .incbin "baserom_us.gba", 0x55ED0, 0x55EE0 - 0x55ED0
    .word gText_Frisbee_DogNoLongerWantsToPlay
    .incbin "baserom_us.gba", 0x55EE4, 0x55EF4 - 0x55EE4
    .word gText_Frisbee_FoundItem
    .incbin "baserom_us.gba", 0x55EF8, 0x55F14 - 0x55EF8
    .word gText_Frisbee_FoundNothing
    .incbin "baserom_us.gba", 0x55F18, 0x56EB0 - 0x55F18
    .word gAnimalFestivalRewardChanceWeights
    .incbin "baserom_us.gba", 0x56EB4, 0x56F80 - 0x56EB4
    .word gAnimalFestivalRewardChanceWeights
    .word gAnimalFestivalRewardArticleIds
    .incbin "baserom_us.gba", 0x56F88, 0x57364 - 0x56F88
    .word gFrisbeePracticeRefusalChance
    .incbin "baserom_us.gba", 0x57368, 0x5741C - 0x57368
    .word gFrisbeeThrowPassedRollOutcomes
    .incbin "baserom_us.gba", 0x57420, 0x574C4 - 0x57420
    .word gFrisbeeThrowFailedRollOutcomes
    .incbin "baserom_us.gba", 0x574C8, 0x5763C - 0x574C8
    .word gFrisbeeBackgroundTilemap
    .incbin "baserom_us.gba", 0x57640, 0x57644 - 0x57640
    .word gFrisbeeOverlayTilemap
    .word gFrisbeeOverlayTopTilemap
    .word gBeachBackgroundTiles
    .word gFrisbeeBackgroundPalettes
    .word gFrisbeeBackgroundAnimationTiles
    .incbin "baserom_us.gba", 0x57658, 0x57D60 - 0x57658
    .word gFrisbeeContestantPaletteResourceIds
    .incbin "baserom_us.gba", 0x57D64, 0x58DAC - 0x57D64
    .word gFrisbeeContestantPaletteResourceIds
    .incbin "baserom_us.gba", 0x58DB0, 0x58F44 - 0x58DB0
    .word gPlayerOutfitBluePalette
    .incbin "baserom_us.gba", 0x58F48, 0x59050 - 0x58F48
    .word gPlayerOutfitPinkPalette
    .incbin "baserom_us.gba", 0x59054, 0x5915C - 0x59054
    .word gPlayerOutfitGreenPalette
    .incbin "baserom_us.gba", 0x59160, 0x59268 - 0x59160
    .word gPlayerOutfitOrangePalette
    .incbin "baserom_us.gba", 0x5926C, 0x59374 - 0x5926C
    .word gPlayerOutfitWhitePalette
    .incbin "baserom_us.gba", 0x59378, 0x59480 - 0x59378
    .word gPlayerOutfitRedPalette
    .incbin "baserom_us.gba", 0x59484, 0x59568 - 0x59484
    .word gPlayerOutfitBluePalette
    .incbin "baserom_us.gba", 0x5956C, 0x5AC60 - 0x5956C
    .word gAnimalFestivalRandomRangePairs
    .incbin "baserom_us.gba", 0x5AC64, 0x5AD18 - 0x5AC64
    .word gAnimalFestivalRandomRangePairs + 12
    .incbin "baserom_us.gba", 0x5AD1C, 0x5B134 - 0x5AD1C
    .word gHorseRaceLaneMarkerArchive
    .word gHorseRaceTrackDustArchive
    .word gHorseRaceStaminaIndicatorArchive
    .word gHorseRaceTicketEntryMarkerArchive
    .word gMinigamePauseBannerArchive
    .word gMinigameDustPuffArchive
    .word gHorseRaceBoostOverlayArchive
    .word gUiHandCursorArchive
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x5B158, 0x5C748 - 0x5B158
    .word gText_HorseRace_BuyTicketDeclined
    .word gText_HorseRace_DeclineBet
    .word gText_HorseRace_AcceptBet
    .incbin "baserom_us.gba", 0x5C754, 0x5C75C - 0x5C754
    .word gText_HorseRace_ComeAgain
    .incbin "baserom_us.gba", 0x5C760, 0x5C768 - 0x5C760
    .word gText_HorseRace_TakeYourTime
    .incbin "baserom_us.gba", 0x5C76C, 0x5C778 - 0x5C76C
    .word gText_HorseRace_TicketPurchaseConfirmation
    .word gText_HorseRace_Yes
    .word gText_HorseRace_No
    .incbin "baserom_us.gba", 0x5C784, 0x5C798 - 0x5C784
    .word gText_HorseRace_TicketPurchaseApproval
    .incbin "baserom_us.gba", 0x5C79C, 0x5C7A4 - 0x5C79C
    .word gText_HorseRace_TicketPurchaseApproval
    .incbin "baserom_us.gba", 0x5C7A8, 0x5C7B0 - 0x5C7A8
    .word gText_HorseRace_ChangeMind
    .incbin "baserom_us.gba", 0x5C7B4, 0x5C7C0 - 0x5C7B4
    .word gText_HorseRace_ExplanationQuestion
    .word gText_HorseRace_Yes
    .word gText_HorseRace_No
    .incbin "baserom_us.gba", 0x5C7CC, 0x5C7E8 - 0x5C7CC
    .word gText_HorseRace_ExplanationBasics
    .incbin "baserom_us.gba", 0x5C7EC, 0x5C810 - 0x5C7EC
    .word gText_HorseRace_ExplanationGreenStamina
    .incbin "baserom_us.gba", 0x5C814, 0x5C83C - 0x5C814
    .word gText_HorseRace_ExplanationYellowStamina
    .incbin "baserom_us.gba", 0x5C840, 0x5C86C - 0x5C840
    .word gText_HorseRace_ExplanationRedStamina
    .incbin "baserom_us.gba", 0x5C870, 0x5C8A0 - 0x5C870
    .word gText_HorseRace_ExplanationStaminaRecovery
    .incbin "baserom_us.gba", 0x5C8A4, 0x5C8D4 - 0x5C8A4
    .word gText_HorseRace_ExplanationUnderstoodQuestion
    .word gText_HorseRace_ExplanationUnderstood
    .word gText_HorseRace_ExplanationRepeat
    .incbin "baserom_us.gba", 0x5C8E0, 0x5C8EC - 0x5C8E0
    .word gText_HorseRace_StartRace
    .incbin "baserom_us.gba", 0x5C8F0, 0x5C8F8 - 0x5C8F0
    .word gText_HorseRace_RaceStartAnnouncement
    .incbin "baserom_us.gba", 0x5C8FC, 0x5C90C - 0x5C8FC
    .word gText_HorseRace_RaceResults
    .incbin "baserom_us.gba", 0x5C910, 0x5C920 - 0x5C910
    .word gText_HorseRace_RacePayouts
    .incbin "baserom_us.gba", 0x5C924, 0x5C940 - 0x5C924
    .word gText_HorseRace_MedalExchangeExplanation
    .incbin "baserom_us.gba", 0x5C944, 0x5CC6C - 0x5C944
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0x5CC74, 0x5CC78 - 0x5CC74
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0x5CC7C, 0x5CC8C - 0x5CC7C
    .word gHorseRaceTicketCharacterCodes
    .incbin "baserom_us.gba", 0x5CC90, 0x5CD50 - 0x5CC90
    .word gFarmStatusCreatureIcon11Tiles
    .incbin "baserom_us.gba", 0x5CD54, 0x5CD58 - 0x5CD54
    .word gFarmStatusCreatureIcon11Palette
    .incbin "baserom_us.gba", 0x5CD5C, 0x5CE3C - 0x5CD5C
    .word gAnimalFestivalIcon01Tiles
    .incbin "baserom_us.gba", 0x5CE40, 0x5CE44 - 0x5CE40
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_us.gba", 0x5CE48, 0x5CE7C - 0x5CE48
    .word gText_AnimalFestival_LivestockContestantNames
    .incbin "baserom_us.gba", 0x5CE80, 0x5CF74 - 0x5CE80
    .word gText_HorseRace_TicketPurchaseTitle
    .incbin "baserom_us.gba", 0x5CF78, 0x5CF90 - 0x5CF78
    .word gText_HorseRace_TicketPurchaseConfirm
    .incbin "baserom_us.gba", 0x5CF94, 0x5D088 - 0x5CF94
    .word gText_HorseRace_TicketPurchaseMedalsToWin
    .incbin "baserom_us.gba", 0x5D08C, 0x5D180 - 0x5D08C
    .word gHorseRaceTicketControls
    .incbin "baserom_us.gba", 0x5D184, 0x5D8E0 - 0x5D184
    .word gUiThreeLayerBackgroundTilemap0
    .incbin "baserom_us.gba", 0x5D8E4, 0x5D8E8 - 0x5D8E4
    .word gUiThreeLayerBackgroundTilemap1
    .incbin "baserom_us.gba", 0x5D8EC, 0x5D8F0 - 0x5D8EC
    .word gUiThreeLayerBackgroundTilemap2
    .incbin "baserom_us.gba", 0x5D8F4, 0x5D8F8 - 0x5D8F4
    .word gUiThreeLayerBackgroundTilemap3
    .incbin "baserom_us.gba", 0x5D8FC, 0x5D900 - 0x5D8FC
    .word gUiThreeLayerBackgroundTiles
    .word gUiThreeLayerBackgroundPalette
    .incbin "baserom_us.gba", 0x5D908, 0x5E430 - 0x5D908
    .word gPlayerOutfitBluePalette
    .incbin "baserom_us.gba", 0x5E434, 0x5E444 - 0x5E434
    .word gPlayerOutfitPinkPalette
    .incbin "baserom_us.gba", 0x5E448, 0x5E44C - 0x5E448
    .word gPlayerOutfitGreenPalette
    .incbin "baserom_us.gba", 0x5E450, 0x5E474 - 0x5E450
    .word gPlayerOutfitOrangePalette
    .incbin "baserom_us.gba", 0x5E478, 0x5E4A8 - 0x5E478
    .word gPlayerOutfitWhitePalette
    .incbin "baserom_us.gba", 0x5E4AC, 0x5E84C - 0x5E4AC
    .word gPlayerOutfitRedPalette
    .incbin "baserom_us.gba", 0x5E850, 0x5F6E8 - 0x5E850
    .word gHorseRaceContestantBoostProbabilities
    .incbin "baserom_us.gba", 0x5F6EC, 0x5FED8 - 0x5F6EC
    .word gUiNavigationArrowArchive
    .word gUiHandCursorArchive
    .incbin "baserom_us.gba", 0x5FEE0, 0x601BC - 0x5FEE0
    .word gHorseRacePrizeCatalog
    .incbin "baserom_us.gba", 0x601C0, 0x60340 - 0x601C0
    .word gHorseRacePrizeItemIds
    .incbin "baserom_us.gba", 0x60344, 0x603F4 - 0x60344
    .word gHorseRacePrizeItemIds
    .incbin "baserom_us.gba", 0x603F8, 0x60400 - 0x603F8
    .word gHorseRacePrizeCatalog
    .incbin "baserom_us.gba", 0x60404, 0x60690 - 0x60404
    .word gText_HorseRace_PrizeExchangePrompt
    .word gText_HorseRace_PrizeExchangeYes
    .word gText_HorseRace_PrizeExchangeNo
    .incbin "baserom_us.gba", 0x6069C, 0x606AC - 0x6069C
    .word gText_HorseRace_PrizeExchangeComeAgain
    .incbin "baserom_us.gba", 0x606B0, 0x606C0 - 0x606B0
    .word gText_HorseRace_PrizeExchangeTakeYourTime
    .incbin "baserom_us.gba", 0x606C4, 0x606EC - 0x606C4
    .word gText_HorseRace_PrizeSelectionConfirmation
    .word gText_HorseRace_PrizeExchangeYes
    .word gText_HorseRace_PrizeExchangeNo
    .incbin "baserom_us.gba", 0x606F8, 0x60710 - 0x606F8
    .word gText_HorseRace_PrizeExchangeLeaveConfirmation
    .incbin "baserom_us.gba", 0x60714, 0x60734 - 0x60714
    .word gText_HorseRace_PrizeExchangeInsufficientMedals
    .incbin "baserom_us.gba", 0x60738, 0x60974 - 0x60738
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0x6097C, 0x60980 - 0x6097C
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0x60984, 0x60998 - 0x60984
    .word gHorseRacePrizeExchangeCharacterCodes
    .incbin "baserom_us.gba", 0x6099C, 0x60B98 - 0x6099C
    .word gHorseRacePrizeCatalog
    .incbin "baserom_us.gba", 0x60B9C, 0x60C38 - 0x60B9C
    .word gHorseRacePrizeCatalog
    .incbin "baserom_us.gba", 0x60C3C, 0x61448 - 0x60C3C
    .global __22IndexedResourceArchivePCv
    .thumb_func
__22IndexedResourceArchivePCv:
    .incbin "baserom_us.gba", 0x61448, 0x6150C - 0x61448
    .global GetGroupData__C22IndexedResourceArchiveUi
    .thumb_func
GetGroupData__C22IndexedResourceArchiveUi:
    .incbin "baserom_us.gba", 0x6150C, 0x615A0 - 0x6150C
    .global __21IndexedResourceHandleP23IndexedResourceProviderUii
    .thumb_func
__21IndexedResourceHandleP23IndexedResourceProviderUii:
    .incbin "baserom_us.gba", 0x615A0, 0x615DC - 0x615A0
    .global ResolveIndexedResourceHandle
    .thumb_func
ResolveIndexedResourceHandle:
    .incbin "baserom_us.gba", 0x615DC, 0x61610 - 0x615DC
    .global WouldIndexedResourceHandleWrap
    .thumb_func
WouldIndexedResourceHandleWrap:
    .incbin "baserom_us.gba", 0x61610, 0x6166C - 0x61610
    .global UpdateIndexedResourceHandle
    .thumb_func
UpdateIndexedResourceHandle:
    .incbin "baserom_us.gba", 0x6166C, 0x61718 - 0x6166C
    .global DrawIndexedResourceSprites
    .thumb_func
DrawIndexedResourceSprites:
    .incbin "baserom_us.gba", 0x61718, 0x62504 - 0x61718
    .word gText_IntroScene_MotherName
    .word gText_IntroScene_MotherTravelGreeting
    .incbin "baserom_us.gba", 0x6250C, 0x62540 - 0x6250C
    .word gText_IntroScene_FatherName
    .word gText_IntroScene_FatherFishingInvitation
    .incbin "baserom_us.gba", 0x62548, 0x6257C - 0x62548
    .word gText_IntroScene_MotherName
    .word gText_IntroScene_MotherCannotFindPlayer
    .incbin "baserom_us.gba", 0x62584, 0x625A0 - 0x62584
    .word gText_IntroScene_FatherName
    .word gText_IntroScene_PlayerResponseWhat
    .incbin "baserom_us.gba", 0x625A8, 0x625B8 - 0x625A8
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManFindsPlayer
    .incbin "baserom_us.gba", 0x625C0, 0x625E4 - 0x625C0
    .word gText_IntroScene_MotherName
    .word gText_IntroScene_MotherThanksOldMan
    .incbin "baserom_us.gba", 0x625EC, 0x62620 - 0x625EC
    .word gText_IntroScene_FatherName
    .word gText_IntroScene_FatherExplainsVacation
    .incbin "baserom_us.gba", 0x62628, 0x6265C - 0x62628
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManOffersStay
    .incbin "baserom_us.gba", 0x62664, 0x62698 - 0x62664
    .word gText_IntroScene_FatherName
    .word gText_IntroScene_FatherAsksAboutStay
    .incbin "baserom_us.gba", 0x626A0, 0x626D4 - 0x626A0
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManWelcomesFamily
    .incbin "baserom_us.gba", 0x626DC, 0x626F8 - 0x626DC
    .word gText_IntroScene_MotherName
    .word gText_IntroScene_MotherTellsPlayerToPlay
    .incbin "baserom_us.gba", 0x62700, 0x62728 - 0x62700
    .word gText_IntroScene_UnknownName
    .word gText_IntroScene_UnknownCallsPlayer
    .incbin "baserom_us.gba", 0x62730, 0x62744 - 0x62730
    .word gText_IntroScene_UnknownFindsPlayer
    .incbin "baserom_us.gba", 0x62748, 0x62770 - 0x62748
    .word gText_IntroScene_GirlName
    .word gText_IntroScene_GirlThinksPlayerDead
    .incbin "baserom_us.gba", 0x62778, 0x627AC - 0x62778
    .word gText_IntroScene_GirlName
    .word gText_IntroScene_GirlInvitesPlayerToPlay
    .incbin "baserom_us.gba", 0x627B4, 0x627D0 - 0x627B4
    .word gText_IntroScene_GirlName
    .word gText_IntroScene_GirlAsksPlayerStory
    .incbin "baserom_us.gba", 0x627D8, 0x62800 - 0x627D8
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManFarewell
    .incbin "baserom_us.gba", 0x62808, 0x6283C - 0x62808
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManRequestsLetter
    .incbin "baserom_us.gba", 0x62844, 0x62860 - 0x62844
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManGivesAddress
    .incbin "baserom_us.gba", 0x62868, 0x62890 - 0x62868
    .word gText_IntroScene_GirlName
    .word gText_IntroScene_GirlSaysGoodbye
    .incbin "baserom_us.gba", 0x62898, 0x628CC - 0x62898
    .word gText_IntroScene_GirlName
    .word gText_IntroScene_GirlAsksPlayerToReturn
    .incbin "baserom_us.gba", 0x628D4, 0x628F8 - 0x628D4
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManNotesFriend
    .incbin "baserom_us.gba", 0x62900, 0x62928 - 0x62900
    .word gText_IntroScene_OldManName
    .word gText_IntroScene_OldManWaitsForLetter
    .incbin "baserom_us.gba", 0x62930, 0x62A30 - 0x62930
    .word gIntroStoryBackgroundTiles
    .word gIntroStoryBackgroundPalettes
    .incbin "baserom_us.gba", 0x62A38, 0x62A48 - 0x62A38
    .word gIntroStoryTilemapSources
    .incbin "baserom_us.gba", 0x62A4C, 0x62E28 - 0x62A4C
    .word gText_FarmStatus_OverviewTitle
    .incbin "baserom_us.gba", 0x62E2C, 0x62E34 - 0x62E2C
    .word gText_FarmStatus_CounterBirds
    .incbin "baserom_us.gba", 0x62E38, 0x6301C - 0x62E38
    .word gText_FarmStatus_CounterBirds
    .incbin "baserom_us.gba", 0x63020, 0x6313C - 0x63020
    .word gText_FarmStatus_CounterBirds
    .incbin "baserom_us.gba", 0x63140, 0x6326C - 0x63140
    .word gText_FarmStatus_CounterBirds
    .incbin "baserom_us.gba", 0x63270, 0x6339C - 0x63270
    .word gText_FarmStatus_CounterBirds
    .incbin "baserom_us.gba", 0x633A0, 0x634CC - 0x633A0
    .word gText_FarmStatus_CounterBirds
    .incbin "baserom_us.gba", 0x634D0, 0x635FC - 0x634D0
    .word gText_FarmStatus_GoldUnit
    .incbin "baserom_us.gba", 0x63600, 0x6370C - 0x63600
    .word gAnimalFestivalIcon01Tiles
    .incbin "baserom_us.gba", 0x63710, 0x63810 - 0x63710
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_us.gba", 0x63814, 0x6391C - 0x63814
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_us.gba", 0x63920, 0x63A20 - 0x63920
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_us.gba", 0x63A24, 0x63B2C - 0x63A24
    .word gFarmStatusPowerBerryIconTiles
    .incbin "baserom_us.gba", 0x63B30, 0x63C30 - 0x63B30
    .word gFarmStatusPowerBerryIconPalette
    .incbin "baserom_us.gba", 0x63C34, 0x63D3C - 0x63C34
    .word gFarmStatusMysticBerryIconTiles
    .incbin "baserom_us.gba", 0x63D40, 0x63E40 - 0x63D40
    .word gFarmStatusMysticBerryIconPalette
    .incbin "baserom_us.gba", 0x63E44, 0x63F4C - 0x63E44
    .word gFarmStatusRedRingIconTiles
    .incbin "baserom_us.gba", 0x63F50, 0x64050 - 0x63F50
    .word gFarmStatusRedRingIconPalette
    .incbin "baserom_us.gba", 0x64054, 0x6415C - 0x64054
    .word gFarmStatusPearlRingIconTiles
    .incbin "baserom_us.gba", 0x64160, 0x64260 - 0x64160
    .word gFarmStatusPearlRingIconPalette
    .incbin "baserom_us.gba", 0x64264, 0x64370 - 0x64264
    .word gFarmStatusBlueRingIconTiles
    .incbin "baserom_us.gba", 0x64374, 0x6447C - 0x64374
    .word gFarmStatusBlueRingIconPalette
    .incbin "baserom_us.gba", 0x64480, 0x64590 - 0x64480
    .word gFarmStatusOrangeRingIconTiles
    .incbin "baserom_us.gba", 0x64594, 0x6469C - 0x64594
    .word gFarmStatusOrangeRingIconPalette
    .incbin "baserom_us.gba", 0x646A0, 0x647B0 - 0x646A0
    .word gFarmStatusGreenRingIconTiles
    .incbin "baserom_us.gba", 0x647B4, 0x648BC - 0x647B4
    .word gFarmStatusGreenRingIconPalette
    .incbin "baserom_us.gba", 0x648C0, 0x649D0 - 0x648C0
    .word gFarmStatusPurpleRingIconTiles
    .incbin "baserom_us.gba", 0x649D4, 0x64ADC - 0x649D4
    .word gFarmStatusPurpleRingIconPalette
    .incbin "baserom_us.gba", 0x64AE0, 0x64BF0 - 0x64AE0
    .word gFarmStatusBlackRingIconTiles
    .incbin "baserom_us.gba", 0x64BF4, 0x64CFC - 0x64BF4
    .word gFarmStatusBlackRingIconPalette
    .incbin "baserom_us.gba", 0x64D00, 0x64E10 - 0x64D00
    .word gFarmStatusCreatureIcon11Tiles
    .word gFarmStatusCreatureIcon11Palette
    .incbin "baserom_us.gba", 0x64E18, 0x64F88 - 0x64E18
    .word gFarmStatusFarmerPortraitTiles
    .word gFarmStatusFarmerPortraitPalette
    .incbin "baserom_us.gba", 0x64F90, 0x6545C - 0x64F90
    .word gFarmStatusKaiPortraitTiles
    .word gFarmStatusKaiPortraitPalette
    .incbin "baserom_us.gba", 0x65464, 0x65470 - 0x65464
    .word gFarmStatusGrayPortraitTiles
    .word gFarmStatusGrayPortraitPalette
    .incbin "baserom_us.gba", 0x65478, 0x65484 - 0x65478
    .word gFarmStatusRickPortraitTiles
    .word gFarmStatusRickPortraitPalette
    .incbin "baserom_us.gba", 0x6548C, 0x65498 - 0x6548C
    .word gFarmStatusCliffPortraitTiles
    .word gFarmStatusCliffPortraitPalette
    .incbin "baserom_us.gba", 0x654A0, 0x654AC - 0x654A0
    .word gFarmStatusDoctorPortraitTiles
    .word gFarmStatusDoctorPortraitPalette
    .incbin "baserom_us.gba", 0x654B4, 0x654C0 - 0x654B4
    .word gFarmStatusKappaPortraitTiles
    .word gFarmStatusKappaPortraitPalette
    .incbin "baserom_us.gba", 0x654C8, 0x654D4 - 0x654C8
    .word gFarmStatusWonPortraitTiles
    .word gFarmStatusWonPortraitPalette
    .incbin "baserom_us.gba", 0x654DC, 0x654E8 - 0x654DC
    .word gFarmStatusGourmetPortraitTiles
    .word gFarmStatusGourmetPortraitPalette
    .incbin "baserom_us.gba", 0x654F0, 0x658D4 - 0x654F0
    .word gFarmStatusChildPortraitTiles
    .word gFarmStatusChildPortraitPalette
    .incbin "baserom_us.gba", 0x658DC, 0x65BF0 - 0x658DC
    .word gAnimalFestivalIcon09Tiles
    .word gAnimalFestivalIcon09Palette
    .incbin "baserom_us.gba", 0x65BF8, 0x65F54 - 0x65BF8
    .word gFarmStatusHorsePortraitTiles
    .word gFarmStatusHorsePortraitPalette
    .incbin "baserom_us.gba", 0x65F5C, 0x6628C - 0x65F5C
    .word gAdultChickenIconTiles
    .word gAdultChickenIconPalette
    .incbin "baserom_us.gba", 0x66294, 0x663EC - 0x66294
    .word gFarmStatusChickenCountIconTiles
    .word gFarmStatusChickenCountIconPalette
    .incbin "baserom_us.gba", 0x663F4, 0x66554 - 0x663F4
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .incbin "baserom_us.gba", 0x6655C, 0x666B4 - 0x6655C
    .word gFarmStatusCowCountIconTiles
    .word gFarmStatusCowCountIconPalette
    .incbin "baserom_us.gba", 0x666BC, 0x66818 - 0x666BC
    .word gAdultSheepIconTiles
    .word gAdultSheepIconPalette
    .incbin "baserom_us.gba", 0x66820, 0x66988 - 0x66820
    .word gFarmStatusSheepCountIconTiles
    .word gFarmStatusSheepCountIconPalette
    .incbin "baserom_us.gba", 0x66990, 0x66AFC - 0x66990
    .word gFarmStatusLearnedRecipeCountIconTiles
    .word gFarmStatusLearnedRecipeCountIconPalette
    .incbin "baserom_us.gba", 0x66B04, 0x66D58 - 0x66B04
    .word gText_FarmStatus_Healthy
    .incbin "baserom_us.gba", 0x66D5C, 0x66EE4 - 0x66D5C
    .word gText_FarmStatus_Unhappy
    .incbin "baserom_us.gba", 0x66EE8, 0x67014 - 0x66EE8
    .word gText_FarmStatus_Sick
    .incbin "baserom_us.gba", 0x67018, 0x67130 - 0x67018
    .word gText_FarmStatus_Spring
    .incbin "baserom_us.gba", 0x67134, 0x6724C - 0x67134
    .word gText_FarmStatus_Summer
    .incbin "baserom_us.gba", 0x67250, 0x67368 - 0x67250
    .word gText_FarmStatus_Autumn
    .incbin "baserom_us.gba", 0x6736C, 0x67484 - 0x6736C
    .word gText_FarmStatus_Winter
    .incbin "baserom_us.gba", 0x67488, 0x6759C - 0x67488
    .word gText_FarmStatus_AgeUnit
    .incbin "baserom_us.gba", 0x675A0, 0x676B4 - 0x675A0
    .word gText_FarmStatus_CounterBirds
    .incbin "baserom_us.gba", 0x676B8, 0x677BC - 0x676B8
    .word gAnimalFestivalIcon01Tiles
    .incbin "baserom_us.gba", 0x677C0, 0x678C0 - 0x677C0
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_us.gba", 0x678C4, 0x679C4 - 0x678C4
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_us.gba", 0x679C8, 0x67AC8 - 0x679C8
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_us.gba", 0x67ACC, 0x6812C - 0x67ACC
    .word gText_FarmStatus_ChickenList
    .incbin "baserom_us.gba", 0x68130, 0x6813C - 0x68130
    .word gAdultChickenIconTiles
    .word gAdultChickenIconPalette
    .incbin "baserom_us.gba", 0x68144, 0x6817C - 0x68144
    .word gChickIconTiles
    .word gChickIconPalette
    .incbin "baserom_us.gba", 0x68184, 0x68200 - 0x68184
    .word gText_FarmStatus_CattleList
    .incbin "baserom_us.gba", 0x68204, 0x68210 - 0x68204
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .word gPregnantCowIconTiles
    .word gPregnantCowIconPalette
    .incbin "baserom_us.gba", 0x68220, 0x68234 - 0x68220
    .word gMilkedCowIconTiles
    .word gMilkedCowIconPalette
    .incbin "baserom_us.gba", 0x6823C, 0x68244 - 0x6823C
    .word gYoungCowIconTiles
    .word gYoungCowIconPalette
    .incbin "baserom_us.gba", 0x6824C, 0x68290 - 0x6824C
    .word gCalfIconTiles
    .word gCalfIconPalette
    .incbin "baserom_us.gba", 0x68298, 0x68310 - 0x68298
    .word gText_FarmStatus_SheepList
    .incbin "baserom_us.gba", 0x68314, 0x68320 - 0x68314
    .word gAdultSheepIconTiles
    .word gAdultSheepIconPalette
    .word gPregnantSheepIconTiles
    .word gPregnantSheepIconPalette
    .incbin "baserom_us.gba", 0x68330, 0x68344 - 0x68330
    .word gShearedSheepIconTiles
    .word gShearedSheepIconPalette
    .incbin "baserom_us.gba", 0x6834C, 0x68390 - 0x6834C
    .word gLambIconTiles
    .word gLambIconPalette
    .incbin "baserom_us.gba", 0x68398, 0x68464 - 0x68398
    .word gText_FarmStatus_HarvestSpriteList
    .incbin "baserom_us.gba", 0x68468, 0x68474 - 0x68468
    .word gText_FarmStatus_DayUnit
    .incbin "baserom_us.gba", 0x68478, 0x685CC - 0x68478
    .word gText_FarmStatus_DaysRemaining
    .incbin "baserom_us.gba", 0x685D0, 0x686F0 - 0x685D0
    .word gText_FarmStatus_WorkAssignment
    .incbin "baserom_us.gba", 0x686F4, 0x68814 - 0x686F4
    .word gText_FarmStatus_Padding
    .incbin "baserom_us.gba", 0x68818, 0x6891C - 0x68818
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_us.gba", 0x68920, 0x68A20 - 0x68920
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_us.gba", 0x68A24, 0x68B30 - 0x68A24
    .word gFarmStatusHarvestSpritesTile070
    .incbin "baserom_us.gba", 0x68B34, 0x68C3C - 0x68B34
    .word gFarmStatusHarvestSpritesTile071
    .incbin "baserom_us.gba", 0x68C40, 0x68D48 - 0x68C40
    .word gFarmStatusHarvestSpritesTile072
    .incbin "baserom_us.gba", 0x68D4C, 0x68E54 - 0x68D4C
    .word gFarmStatusHarvestSpritesTiles073
    .incbin "baserom_us.gba", 0x68E58, 0x68F60 - 0x68E58
    .word gFarmStatusHarvestSpritesTiles077
    .incbin "baserom_us.gba", 0x68F64, 0x69074 - 0x68F64
    .word gFarmStatusHarvestSpriteCakeIconTiles
    .incbin "baserom_us.gba", 0x69078, 0x69180 - 0x69078
    .word gFarmStatusHarvestSpriteCakeIconPalette
    .incbin "baserom_us.gba", 0x69184, 0x69294 - 0x69184
    .word gFarmStatusHarvestSpritesTiles09C
    .incbin "baserom_us.gba", 0x69298, 0x693A8 - 0x69298
    .word gFarmStatusHarvestSpritesTiles0A5
    .incbin "baserom_us.gba", 0x693AC, 0x694BC - 0x693AC
    .word gFarmStatusHarvestSpritesTiles0AE
    .incbin "baserom_us.gba", 0x694C0, 0x695C8 - 0x694C0
    .word gFarmStatusHarvestSpritesPagePalette
    .incbin "baserom_us.gba", 0x695CC, 0x696D4 - 0x695CC
    .word gFarmStatusHarvestSpriteTaskIconTiles
    .incbin "baserom_us.gba", 0x696D8, 0x697E4 - 0x696D8
    .word gFarmStatusHarvestSpriteTaskIconPalette
    .incbin "baserom_us.gba", 0x697E8, 0x69938 - 0x697E8
    .word gRecordsMinigameTask04Tiles
    .word gRecordsMinigameTask04Palette
    .incbin "baserom_us.gba", 0x69940, 0x69950 - 0x69940
    .word gRecordsMinigameTask02Tiles
    .word gRecordsMinigameTask02Palette
    .incbin "baserom_us.gba", 0x69958, 0x69968 - 0x69958
    .word gRecordsMinigameTask01Tiles
    .word gRecordsMinigameTask01Palette
    .incbin "baserom_us.gba", 0x69970, 0x69980 - 0x69970
    .word gRecordsMinigameTask06Tiles
    .word gRecordsMinigameTask06Palette
    .incbin "baserom_us.gba", 0x69988, 0x69998 - 0x69988
    .word gRecordsMinigameTask00Tiles
    .word gRecordsMinigameTask00Palette
    .incbin "baserom_us.gba", 0x699A0, 0x699B0 - 0x699A0
    .word gRecordsMinigameTask03Tiles
    .word gRecordsMinigameTask03Palette
    .incbin "baserom_us.gba", 0x699B8, 0x69A54 - 0x699B8
    .word gRecordsMinigameTask05Tiles
    .word gRecordsMinigameTask05Palette
    .incbin "baserom_us.gba", 0x69A5C, 0x69DF0 - 0x69A5C
    .word gFarmStatusHarvestSpriteTaskIconTiles
    .word gFarmStatusHarvestSpriteTaskIconPalette
    .incbin "baserom_us.gba", 0x69DF8, 0x6A320 - 0x69DF8
    .word gText_FarmStatus_BalanceSheet
    .incbin "baserom_us.gba", 0x6A324, 0x6A334 - 0x6A324
    .word gText_FarmStatus_DayUnit
    .incbin "baserom_us.gba", 0x6A338, 0x6A51C - 0x6A338
    .word gText_FarmStatus_GoldUnit
    .incbin "baserom_us.gba", 0x6A520, 0x6A64C - 0x6A520
    .word gText_FarmStatus_PlusSign
    .incbin "baserom_us.gba", 0x6A650, 0x6A784 - 0x6A650
    .word gText_FarmStatus_MinusSign
    .incbin "baserom_us.gba", 0x6A788, 0x6A8B4 - 0x6A788
    .word gText_FarmStatus_Spring
    .incbin "baserom_us.gba", 0x6A8B8, 0x6A9D0 - 0x6A8B8
    .word gText_FarmStatus_Summer
    .incbin "baserom_us.gba", 0x6A9D4, 0x6AAF0 - 0x6A9D4
    .word gText_FarmStatus_Autumn
    .incbin "baserom_us.gba", 0x6AAF4, 0x6AC10 - 0x6AAF4
    .word gText_FarmStatus_Winter
    .incbin "baserom_us.gba", 0x6AC14, 0x6AD44 - 0x6AC14
    .word gText_FarmStatus_YearLabel
    .incbin "baserom_us.gba", 0x6AD48, 0x6AE80 - 0x6AD48
    .word gText_FarmStatus_Income
    .incbin "baserom_us.gba", 0x6AE84, 0x6AFB8 - 0x6AE84
    .word gText_FarmStatus_Expenses
    .incbin "baserom_us.gba", 0x6AFBC, 0x6B0C0 - 0x6AFBC
    .word gFarmStatusCreatureIcon11Tiles
    .incbin "baserom_us.gba", 0x6B0C4, 0x6B1CC - 0x6B0C4
    .word gFarmStatusCreatureIcon11Palette
    .incbin "baserom_us.gba", 0x6B1D0, 0x6B2DC - 0x6B1D0
    .word gUiNumberGlyphTiles
    .incbin "baserom_us.gba", 0x6B2E0, 0x6B3E8 - 0x6B2E0
    .word gFarmStatusEarningsTiles09C
    .incbin "baserom_us.gba", 0x6B3EC, 0x6B4F8 - 0x6B3EC
    .word gFarmStatusEarningsTiles0A5
    .incbin "baserom_us.gba", 0x6B4FC, 0x6B604 - 0x6B4FC
    .word gFarmStatusEarningsPagePalette
    .incbin "baserom_us.gba", 0x6B608, 0x6B714 - 0x6B608
    .word gFarmStatusHarvestSpriteTaskIconTiles
    .incbin "baserom_us.gba", 0x6B718, 0x6B820 - 0x6B718
    .word gFarmStatusHarvestSpriteTaskIconPalette
    .incbin "baserom_us.gba", 0x6B824, 0x6C1A4 - 0x6B824
    .word gText_FarmStatus_ToolLevelList
    .incbin "baserom_us.gba", 0x6C1A8, 0x6C1B4 - 0x6C1A8
    .word gCommonIndexedResourceArchive
    .word gText_FarmStatus_ToolUpgradeInProgress
    .incbin "baserom_us.gba", 0x6C1BC, 0x6C310 - 0x6C1BC
    .word gText_FarmStatus_ToolUpgradeAvailable
    .incbin "baserom_us.gba", 0x6C314, 0x6C430 - 0x6C314
    .word gText_FarmStatus_PercentSign
    .incbin "baserom_us.gba", 0x6C434, 0x6C53C - 0x6C434
    .word gFarmStatusToolsTile058
    .incbin "baserom_us.gba", 0x6C540, 0x6C64C - 0x6C540
    .word gFarmStatusToolsPaletteBank1
    .incbin "baserom_us.gba", 0x6C650, 0x6C758 - 0x6C650
    .word gFarmStatusToolsTile059
    .incbin "baserom_us.gba", 0x6C75C, 0x6C864 - 0x6C75C
    .word gFarmStatusToolsTile05A
    .incbin "baserom_us.gba", 0x6C868, 0x6C970 - 0x6C868
    .word gFarmStatusToolsTile05B
    .incbin "baserom_us.gba", 0x6C974, 0x6CA80 - 0x6C974
    .word gFarmStatusToolsTiles09C
    .incbin "baserom_us.gba", 0x6CA84, 0x6CB98 - 0x6CA84
    .word gFarmStatusToolsPagePalette
    .incbin "baserom_us.gba", 0x6CB9C, 0x6CCAC - 0x6CB9C
    .word gFarmStatusToolsTiles0A5
    .incbin "baserom_us.gba", 0x6CCB0, 0x6CDC0 - 0x6CCB0
    .word gFarmStatusToolsTiles0AE
    .incbin "baserom_us.gba", 0x6CDC4, 0x6CED4 - 0x6CDC4
    .word gFarmStatusToolsTiles0B7
    .incbin "baserom_us.gba", 0x6CED8, 0x6DEC8 - 0x6CED8
    .word gUiNavigationArrowArchive
    .word gUiHandCursorArchive
    .incbin "baserom_us.gba", 0x6DED0, 0x6E214 - 0x6DED0
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0x6E21C, 0x6E228 - 0x6E21C
    .word gAnimalStatusScreenDigitGlyphs
    .word gText_AnimalStatusScreen_Healthy
    .incbin "baserom_us.gba", 0x6E230, 0x6E404 - 0x6E230
    .word gText_AnimalStatusScreen_Unhappy
    .incbin "baserom_us.gba", 0x6E408, 0x6E570 - 0x6E408
    .word gText_AnimalStatusScreen_Sick
    .incbin "baserom_us.gba", 0x6E574, 0x6E6C8 - 0x6E574
    .word gText_AnimalStatusScreen_Spring
    .incbin "baserom_us.gba", 0x6E6CC, 0x6E81C - 0x6E6CC
    .word gText_AnimalStatusScreen_Summer
    .incbin "baserom_us.gba", 0x6E820, 0x6E970 - 0x6E820
    .word gText_AnimalStatusScreen_Autumn
    .incbin "baserom_us.gba", 0x6E974, 0x6EAC8 - 0x6E974
    .word gText_AnimalStatusScreen_Winter
    .incbin "baserom_us.gba", 0x6EACC, 0x6EC18 - 0x6EACC
    .word gText_AnimalStatusScreen_Age
    .incbin "baserom_us.gba", 0x6EC1C, 0x6ED60 - 0x6EC1C
    .word gText_AnimalStatusScreen_Day
    .incbin "baserom_us.gba", 0x6ED64, 0x6EE90 - 0x6ED64
    .word gAnimalFestivalIcon01Tiles
    .incbin "baserom_us.gba", 0x6EE94, 0x6EFB0 - 0x6EE94
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_us.gba", 0x6EFB4, 0x6F0DC - 0x6EFB4
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_us.gba", 0x6F0E0, 0x6F1F4 - 0x6F0E0
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_us.gba", 0x6F1F8, 0x6F400 - 0x6F1F8
    .word gAdultChickenIconTiles
    .word gAdultChickenIconPalette
    .incbin "baserom_us.gba", 0x6F408, 0x6F4A8 - 0x6F408
    .word gChickIconTiles
    .word gChickIconPalette
    .incbin "baserom_us.gba", 0x6F4B0, 0x6F7CC - 0x6F4B0
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .word gPregnantCowIconTiles
    .word gPregnantCowIconPalette
    .incbin "baserom_us.gba", 0x6F7DC, 0x6F7E8 - 0x6F7DC
    .word gYoungCowIconTiles
    .word gYoungCowIconPalette
    .incbin "baserom_us.gba", 0x6F7F0, 0x6F890 - 0x6F7F0
    .word gCalfIconTiles
    .word gCalfIconPalette
    .incbin "baserom_us.gba", 0x6F898, 0x6FBC8 - 0x6F898
    .word gAdultSheepIconTiles
    .word gAdultSheepIconPalette
    .word gPregnantSheepIconTiles
    .word gPregnantSheepIconPalette
    .word gShearedSheepIconTiles
    .word gShearedSheepIconPalette
    .incbin "baserom_us.gba", 0x6FBE0, 0x6FC80 - 0x6FBE0
    .word gLambIconTiles
    .word gLambIconPalette
    .incbin "baserom_us.gba", 0x6FC88, 0x706B4 - 0x6FC88
    .word gText_AnimalContest_ChickenConfirmation
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_us.gba", 0x706C0, 0x706DC - 0x706C0
    .word gText_AnimalContest_CowConfirmation
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_us.gba", 0x706E8, 0x70708 - 0x706E8
    .word gText_AnimalContest_SheepConfirmation
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_us.gba", 0x70714, 0x7073C - 0x70714
    .word gText_AnimalContest_BabyChickIneligible
    .incbin "baserom_us.gba", 0x70740, 0x70750 - 0x70740
    .word gText_AnimalContest_AdultCowIneligible
    .incbin "baserom_us.gba", 0x70754, 0x70768 - 0x70754
    .word gText_AnimalContest_AdultSheepIneligible
    .incbin "baserom_us.gba", 0x7076C, 0x70794 - 0x7076C
    .word gText_AnimalContest_SickChickenIneligible
    .incbin "baserom_us.gba", 0x70798, 0x707A8 - 0x70798
    .word gText_AnimalContest_SickCowIneligible
    .incbin "baserom_us.gba", 0x707AC, 0x707C0 - 0x707AC
    .word gText_AnimalContest_SickSheepIneligible
    .incbin "baserom_us.gba", 0x707C4, 0x707E4 - 0x707C4
    .word gText_AnimalContest_PregnantCowIneligible
    .incbin "baserom_us.gba", 0x707E8, 0x707FC - 0x707E8
    .word gText_AnimalContest_PregnantSheepIneligible
    .incbin "baserom_us.gba", 0x70800, 0x70818 - 0x70800
    .word gText_AnimalContest_ShornSheepIneligible
    .incbin "baserom_us.gba", 0x7081C, 0x7088C - 0x7081C
    .word gText_AnimalFestivalSelection_AcceptEntry
    .incbin "baserom_us.gba", 0x70890, 0x708A4 - 0x70890
    .word gText_AnimalContest_ChickenSelectionPrompt
    .incbin "baserom_us.gba", 0x708A8, 0x708D4 - 0x708A8
    .word gText_AnimalFestivalSelection_AcceptEntry
    .incbin "baserom_us.gba", 0x708D8, 0x708EC - 0x708D8
    .word gText_AnimalContest_CowSelectionPrompt
    .incbin "baserom_us.gba", 0x708F0, 0x7091C - 0x708F0
    .word gText_AnimalFestivalSelection_AcceptEntry
    .incbin "baserom_us.gba", 0x70920, 0x70934 - 0x70920
    .word gText_AnimalContest_SheepSelectionPrompt
    .incbin "baserom_us.gba", 0x70938, 0x70978 - 0x70938
    .word gText_AnimalContest_ChickenEntryDeclinedQuestion
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_us.gba", 0x70984, 0x709A8 - 0x70984
    .word gText_AnimalContest_ChickenEntryDeclinedQuestion
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_us.gba", 0x709B4, 0x709D8 - 0x709B4
    .word gText_AnimalContest_ChickenEntryDeclinedQuestion
    .word gText_AnimalContest_Yes
    .word gText_AnimalContest_No
    .incbin "baserom_us.gba", 0x709E4, 0x70A2C - 0x709E4
    .word gText_AnimalContest_ChickenEntryDeclinedResponse
    .incbin "baserom_us.gba", 0x70A30, 0x70A44 - 0x70A30
    .word gText_AnimalContest_ChickenSelectionPrompt
    .incbin "baserom_us.gba", 0x70A48, 0x70A74 - 0x70A48
    .word gText_AnimalContest_LivestockEntryDeclinedResponse
    .incbin "baserom_us.gba", 0x70A78, 0x70A8C - 0x70A78
    .word gText_AnimalContest_CowSelectionPrompt
    .incbin "baserom_us.gba", 0x70A90, 0x70ABC - 0x70A90
    .word gText_AnimalContest_LivestockEntryDeclinedResponse
    .incbin "baserom_us.gba", 0x70AC0, 0x70AD4 - 0x70AC0
    .word gText_AnimalContest_SheepSelectionPrompt
    .incbin "baserom_us.gba", 0x70AD8, 0x71C58 - 0x70AD8
    .word gText_NewGameBirthdayInput_Confirmation
    .word gText_NewGameBirthdayInput_Yes
    .word gText_NewGameBirthdayInput_No
    .incbin "baserom_us.gba", 0x71C64, 0x721B4 - 0x71C64
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0x721BC, 0x721C0 - 0x721BC
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0x721C4, 0x721D8 - 0x721C4
    .word gNewGameBirthdayInputGlyphs
    .incbin "baserom_us.gba", 0x721DC, 0x722F4 - 0x721DC
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0x722F8, 0x7277C - 0x722F8
    .global __25NewGameBirthdayInputSceneG8GameDate
    .thumb_func
__25NewGameBirthdayInputSceneG8GameDate:
    .incbin "baserom_us.gba", 0x7277C, 0x727A4 - 0x7277C
    .global _._25NewGameBirthdayInputScene
    .thumb_func
_._25NewGameBirthdayInputScene:
    .incbin "baserom_us.gba", 0x727A4, 0x727D4 - 0x727A4
    .global Run__25NewGameBirthdayInputScene
    .thumb_func
Run__25NewGameBirthdayInputScene:
    .incbin "baserom_us.gba", 0x727D4, 0x72810 - 0x727D4
    .global GetDate__C25NewGameBirthdayInputScene
    .thumb_func
GetDate__C25NewGameBirthdayInputScene:
    .incbin "baserom_us.gba", 0x72810, 0x72B10 - 0x72810
    .word gFarmMapBackgroundTilesLz
    .word gFarmMapWinterBackgroundTilesLz
    .word gFarmMapBackgroundPalette
    .word gFarmMapWinterBackgroundPalette
    .word gFarmMapBg3TilemapLz
    .word gFarmMapWinterBg3TilemapLz
    .word gFarmMapBg2TilemapLz
    .word gFarmMapWinterBg2TilemapLz
    .word gFarmMapBg1TilemapLz
    .word gFarmMapWinterBg1TilemapLz
    .incbin "baserom_us.gba", 0x72B38, 0x72D2C - 0x72B38
    .word gFarmMapScreenTileLookup
    .word gFarmMapScreenFarmHousePreviews
    .word gFarmMapScreenCoopPreviews
    .word gFarmMapScreenBarnPreviews
    .word gFarmMapDoghouseStyleTiles
    .word gFarmMapWinterDoghouseStyleTiles
    .incbin "baserom_us.gba", 0x72D44, 0x72D48 - 0x72D44
    .word gFarmMapScreenDoghouseStylePalettes
    .word gFarmMapMailboxStyleTiles
    .word gFarmMapWinterMailboxStyleTiles
    .incbin "baserom_us.gba", 0x72D54, 0x72D58 - 0x72D54
    .word gFarmMapScreenMailboxStylePalettes
    .word gFarmMapWindowStyleTiles
    .word gFarmMapWinterWindowStyleTiles
    .incbin "baserom_us.gba", 0x72D64, 0x73A0C - 0x72D64
    .word gFarmMapScreenIndoorMarkerOrigins
    .incbin "baserom_us.gba", 0x73A10, 0x74298 - 0x73A10
    .word gUiNavigationArrowArchive
    .word gFarmStatusMapIndexedResourceArchive
    .incbin "baserom_us.gba", 0x742A0, 0x74C58 - 0x742A0
    .word gText_Records_FarmDegree
    .incbin "baserom_us.gba", 0x74C5C, 0x74C64 - 0x74C5C
    .word gText_Records_Points
    .incbin "baserom_us.gba", 0x74C68, 0x74DC8 - 0x74C68
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x74DCC, 0x750B8 - 0x74DCC
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .incbin "baserom_us.gba", 0x750C0, 0x751C4 - 0x750C0
    .word gFarmStatusHarvestGoddessPortraitTiles
    .word gFarmStatusHarvestGoddessPortraitPalette
    .incbin "baserom_us.gba", 0x751CC, 0x7576C - 0x751CC
    .word gFarmStatusRedRingIconTiles
    .word gFarmStatusRedRingIconPalette
    .incbin "baserom_us.gba", 0x75774, 0x758AC - 0x75774
    .word gFarmStatusFarmerPortraitTiles
    .word gFarmStatusFarmerPortraitPalette
    .incbin "baserom_us.gba", 0x758B4, 0x75CA4 - 0x758B4
    .word gText_Records_NumberShipped
    .incbin "baserom_us.gba", 0x75CA8, 0x75CB0 - 0x75CA8
    .word gText_Records_ShippedCountSuffix
    .incbin "baserom_us.gba", 0x75CB4, 0x75E6C - 0x75CB4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x75E70, 0x762CC - 0x75E70
    .word gText_Records_Fishing
    .incbin "baserom_us.gba", 0x762D0, 0x762D8 - 0x762D0
    .word gText_Records_Name
    .incbin "baserom_us.gba", 0x762DC, 0x7647C - 0x762DC
    .word gText_Records_MaximumSize
    .incbin "baserom_us.gba", 0x76480, 0x765A8 - 0x76480
    .word gText_Records_Results
    .incbin "baserom_us.gba", 0x765AC, 0x766D4 - 0x765AC
    .word gText_Records_FishUnit
    .incbin "baserom_us.gba", 0x766D8, 0x767FC - 0x766D8
    .word gText_Records_MeterUnit
    .incbin "baserom_us.gba", 0x76800, 0x76928 - 0x76800
    .word gText_Records_CentimeterUnit
    .incbin "baserom_us.gba", 0x7692C, 0x76A50 - 0x7692C
    .word gText_Records_ShippedCountSuffix
    .incbin "baserom_us.gba", 0x76A54, 0x76BE4 - 0x76A54
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x76BE8, 0x76ED0 - 0x76BE8
    .word gText_Records_Separator
    .incbin "baserom_us.gba", 0x76ED4, 0x772FC - 0x76ED4
    .word gText_Records_Other
    .incbin "baserom_us.gba", 0x77300, 0x77308 - 0x77300
    .word gText_Records_MiniGameRecords
    .incbin "baserom_us.gba", 0x7730C, 0x7764C - 0x7730C
    .word gText_Records_Harvest
    .incbin "baserom_us.gba", 0x77650, 0x77774 - 0x77650
    .word gText_Records_AnimalHusbandry
    .incbin "baserom_us.gba", 0x77778, 0x7789C - 0x77778
    .word gText_Records_Watering
    .incbin "baserom_us.gba", 0x778A0, 0x779C4 - 0x778A0
    .word gText_Records_Frisbee
    .incbin "baserom_us.gba", 0x779C8, 0x77AE8 - 0x779C8
    .word gText_Records_ShippedCountSuffix
    .incbin "baserom_us.gba", 0x77AEC, 0x77C0C - 0x77AEC
    .word gText_Records_MeterUnit
    .incbin "baserom_us.gba", 0x77C10, 0x77D34 - 0x77C10
    .word gText_Records_CentimeterUnit
    .incbin "baserom_us.gba", 0x77D38, 0x77E5C - 0x77D38
    .word gText_Records_SecondsUnit
    .incbin "baserom_us.gba", 0x77E60, 0x78228 - 0x77E60
    .word gActorIndexedResourceArchive
    .word gCommonIndexedResourceArchive
    .word gRecordsScreenMinigameTaskResources
    .incbin "baserom_us.gba", 0x78234, 0x78238 - 0x78234
    .word gAnimalFestivalIcon09Tiles
    .word gAnimalFestivalIcon09Palette
    .incbin "baserom_us.gba", 0x78240, 0x78244 - 0x78240
    .word gText_Records_IncomeExpenses
    .incbin "baserom_us.gba", 0x78248, 0x78380 - 0x78248
    .word gText_Records_HighestAmount
    .incbin "baserom_us.gba", 0x78384, 0x784B0 - 0x78384
    .word gText_Records_Earned
    .incbin "baserom_us.gba", 0x784B4, 0x785E0 - 0x784B4
    .word gText_Records_Used
    .incbin "baserom_us.gba", 0x785E4, 0x7870C - 0x785E4
    .word gText_Records_GoldUnit
    .incbin "baserom_us.gba", 0x78710, 0x78AE0 - 0x78710
    .word gText_Records_LongestLivingAnimal
    .incbin "baserom_us.gba", 0x78AE4, 0x78C10 - 0x78AE4
    .word gText_Records_Chicken
    .incbin "baserom_us.gba", 0x78C14, 0x78D40 - 0x78C14
    .word gText_Records_Cow
    .incbin "baserom_us.gba", 0x78D44, 0x78E70 - 0x78D44
    .word gText_Records_Sheep
    .incbin "baserom_us.gba", 0x78E74, 0x78FA0 - 0x78E74
    .word gText_Records_YearsUnit
    .incbin "baserom_us.gba", 0x78FA4, 0x790CC - 0x78FA4
    .word gText_Records_MonthsUnit
    .incbin "baserom_us.gba", 0x790D0, 0x791F8 - 0x790D0
    .word gText_Records_DaysUnit
    .incbin "baserom_us.gba", 0x791FC, 0x793F8 - 0x791FC
    .word gAdultChickenIconTiles
    .word gAdultChickenIconPalette
    .incbin "baserom_us.gba", 0x79400, 0x795F0 - 0x79400
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .incbin "baserom_us.gba", 0x795F8, 0x797E8 - 0x795F8
    .word gAdultSheepIconTiles
    .word gAdultSheepIconPalette
    .incbin "baserom_us.gba", 0x797F0, 0x7996C - 0x797F0
    .word gText_Records_MineDepth
    .incbin "baserom_us.gba", 0x79970, 0x79A9C - 0x79970
    .word gText_Records_BelowGround
    .incbin "baserom_us.gba", 0x79AA0, 0x79BCC - 0x79AA0
    .word gText_Records_FloorUnit
    .incbin "baserom_us.gba", 0x79BD0, 0x79D74 - 0x79BD0
    .word gText_Records_MolesWhacked
    .incbin "baserom_us.gba", 0x79D78, 0x79EA0 - 0x79D78
    .word gText_Records_ShippedCountSuffix
    .incbin "baserom_us.gba", 0x79EA4, 0x7A50C - 0x79EA4
    .word gRecordsScreenMinigameTaskResources
    .incbin "baserom_us.gba", 0x7A510, 0x7AFC0 - 0x7A510
    .word gUiNavigationArrowArchive
    .incbin "baserom_us.gba", 0x7AFC4, 0x7AFD8 - 0x7AFC4
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0x7AFE0, 0x7AFF8 - 0x7AFE0
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0x7AFFC, 0x7B004 - 0x7AFFC
    .word gScrollMenuDigitGlyphs
    .incbin "baserom_us.gba", 0x7B008, 0x7C2EC - 0x7B008
    .word gStaffCreditsLines
    .incbin "baserom_us.gba", 0x7C2F0, 0x7C750 - 0x7C2F0
    .word gSharedSceneBackgroundTiles
    .incbin "baserom_us.gba", 0x7C754, 0x7C758 - 0x7C754
    .word gSharedSceneBackgroundPalette
    .word gSharedSceneBackgroundLayer0Tilemap
    .incbin "baserom_us.gba", 0x7C760, 0x7CCFC - 0x7C760
    .word gTownMapNonWinterTiles
    .word gTownMapWinterTiles
    .word gTownMapNonWinterPalette
    .word gTownMapWinterPalette
    .incbin "baserom_us.gba", 0x7CD0C, 0x7CD10 - 0x7CD0C
    .word gTownMapNonWinterBaseTilemap
    .word gTownMapWinterBaseTilemap
    .word gTownMapNonWinterOverlayTilemap
    .word gTownMapWinterOverlayTilemap
    .word gTownMapSpringTilemapPatch
    .incbin "baserom_us.gba", 0x7CD24, 0x7CD78 - 0x7CD24
    .word gTownMapFallTilemapPatch
    .word gTownMapSummerTilemapPatch
    .word gTownMapMountainCottageWinterTilemap
    .incbin "baserom_us.gba", 0x7CD84, 0x7CDB0 - 0x7CD84
    .word gTownMapMountainCottageTilemap
    .word gTownMapTownCottageWinterTilemap
    .incbin "baserom_us.gba", 0x7CDB8, 0x7CDE4 - 0x7CDB8
    .word gTownMapTownCottageTilemap
    .word gTownMapSeasideCottageWinterTilemap
    .incbin "baserom_us.gba", 0x7CDEC, 0x7CE04 - 0x7CDEC
    .word gTownMapSeasideCottageTilemap
    .incbin "baserom_us.gba", 0x7CE08, 0x7CF24 - 0x7CE08
    .word gTownMapHotspots
    .incbin "baserom_us.gba", 0x7CF28, 0x7CF4C - 0x7CF28
    .word gTownMapHotspots + 40
    .incbin "baserom_us.gba", 0x7CF50, 0x7CF74 - 0x7CF50
    .word gTownMapHotspots + 20
    .incbin "baserom_us.gba", 0x7CF78, 0x7CFD0 - 0x7CF78
    .word gTownMapHotspots
    .incbin "baserom_us.gba", 0x7CFD4, 0x7D058 - 0x7CFD4
    .word gText_TownMap_Empty
    .incbin "baserom_us.gba", 0x7D05C, 0x7D08C - 0x7D05C
    .word gText_TownMap_LibraryOpeningHours
    .incbin "baserom_us.gba", 0x7D090, 0x7D09C - 0x7D090
    .word gTownMapHotspots
    .incbin "baserom_us.gba", 0x7D0A0, 0x7D0A8 - 0x7D0A0
    .word gTownMapHotspots
    .incbin "baserom_us.gba", 0x7D0AC, 0x7D0C8 - 0x7D0AC
    .word gText_TownMap_KaiSeasideLodgeDescription_2
    .incbin "baserom_us.gba", 0x7D0CC, 0x7D0E0 - 0x7D0CC
    .word gTownMapHotspots
    .incbin "baserom_us.gba", 0x7D0E4, 0x7D100 - 0x7D0E4
    .word gText_TownMap_MineralBeachDescription_2
    .incbin "baserom_us.gba", 0x7D104, 0x7D118 - 0x7D104
    .word gTownMapHotspots
    .incbin "baserom_us.gba", 0x7D11C, 0x7D130 - 0x7D11C
    .word gTownMapHotspots
    .incbin "baserom_us.gba", 0x7D134, 0x7D174 - 0x7D134
    .word gTownMapHotspots
    .word gText_TownMap_Empty
    .incbin "baserom_us.gba", 0x7D17C, 0x7D244 - 0x7D17C
    .word gTownMapAreaLookup
    .incbin "baserom_us.gba", 0x7D248, 0x7D260 - 0x7D248
    .word gTownMapAreaLookupFallback_03ATo139
    .incbin "baserom_us.gba", 0x7D264, 0x7D2B4 - 0x7D264
    .word gTownMapAreaLookupFallback_13ATo239
    .incbin "baserom_us.gba", 0x7D2B8, 0x7D8B8 - 0x7D2B8
    .word gUiHandCursorArchive
    .word gFarmStatusMapIndexedResourceArchive
    .word gTownMapResourceIds
    .word gText_TownMap_PlayerFarmNameSuffix
    .word gText_TownMap_PlayerFarmDescription
    .word gText_TownMap_PlayerFarmLabel
    .incbin "baserom_us.gba", 0x7D8D0, 0x7DAC4 - 0x7D8D0
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0x7DACC, 0x7DBB4 - 0x7DACC
    .word gTownMapHotspots
    .incbin "baserom_us.gba", 0x7DBB8, 0x7DECC - 0x7DBB8
    .word gUiNavigationArrowArchive
    .incbin "baserom_us.gba", 0x7DED0, 0x7DED4 - 0x7DED0
    .word gUiHandCursorArchive
    .incbin "baserom_us.gba", 0x7DED8, 0x7E8F0 - 0x7DED8
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0x7E8F8, 0x7E8FC - 0x7E8F8
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0x7E900, 0x7EA74 - 0x7E900
    .word gReferencePageInitialEntryIds
    .incbin "baserom_us.gba", 0x7EA78, 0x7EC74 - 0x7EA78
    .word gText_ReferencePage_Menu
    .incbin "baserom_us.gba", 0x7EC78, 0x80054 - 0x7EC78
    .word gText_PoultryShop_PageBreak
    .incbin "baserom_us.gba", 0x80058, 0x8017C - 0x80058
    .word gPoultryShopCatalog
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x80184, 0x80430 - 0x80184
    .word gAdultChickenIconTiles
    .word gAdultChickenIconPalette
    .word gAnimalFestivalIcon01Tiles
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_us.gba", 0x80440, 0x80584 - 0x80440
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_us.gba", 0x80588, 0x8068C - 0x80588
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_us.gba", 0x80690, 0x80864 - 0x80690
    .word gPoultryShopCatalog
    .incbin "baserom_us.gba", 0x80868, 0x8086C - 0x80868
    .word gText_PoultryShop_Empty
    .incbin "baserom_us.gba", 0x80870, 0x80924 - 0x80870
    .word gText_PoultryShop_StatusSick
    .incbin "baserom_us.gba", 0x80928, 0x80970 - 0x80928
    .word gText_PoultryShop_StatusUnhappy
    .incbin "baserom_us.gba", 0x80974, 0x80A84 - 0x80974
    .word gText_PoultryShop_StatusHealthy
    .word gText_PoultryShop_StatusSpacer
    .word gText_PoultryShop_Age
    .incbin "baserom_us.gba", 0x80A90, 0x80B38 - 0x80A90
    .word gText_PoultryShop_Spring
    .incbin "baserom_us.gba", 0x80B3C, 0x80B48 - 0x80B3C
    .word gText_PoultryShop_Summer
    .incbin "baserom_us.gba", 0x80B4C, 0x80B58 - 0x80B4C
    .word gText_PoultryShop_Autumn
    .incbin "baserom_us.gba", 0x80B5C, 0x80D4C - 0x80B5C
    .word gText_PoultryShop_Winter
    .word gText_PoultryShop_StatusSpacer
    .word gText_PoultryShop_DailySellingPrice
    .incbin "baserom_us.gba", 0x80D58, 0x80D5C - 0x80D58
    .word gText_PoultryShop_Currency
    .incbin "baserom_us.gba", 0x80D60, 0x80F18 - 0x80D60
    .word gPoultryShopCatalog
    .incbin "baserom_us.gba", 0x80F1C, 0x81184 - 0x80F1C
    .word gPoultryShopCatalog
    .incbin "baserom_us.gba", 0x81188, 0x811C0 - 0x81188
    .word gText_PoultryShop_InsufficientGold
    .incbin "baserom_us.gba", 0x811C4, 0x811EC - 0x811C4
    .word gText_PoultryShop_FeedBinFull
    .incbin "baserom_us.gba", 0x811F0, 0x81364 - 0x811F0
    .word gText_PoultryShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_us.gba", 0x81370, 0x813A8 - 0x81370
    .word gText_PoultryShop_InsufficientGold
    .incbin "baserom_us.gba", 0x813AC, 0x81448 - 0x813AC
    .word gText_PoultryShop_InventoryFull
    .incbin "baserom_us.gba", 0x8144C, 0x81614 - 0x8144C
    .word gText_PoultryShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_us.gba", 0x81620, 0x81660 - 0x81620
    .word gText_PoultryShop_InsufficientGold
    .incbin "baserom_us.gba", 0x81664, 0x816C0 - 0x81664
    .word gText_PoultryShop_CoopFull
    .incbin "baserom_us.gba", 0x816C4, 0x816E4 - 0x816C4
    .word gText_PoultryShop_NameChickenPrompt
    .incbin "baserom_us.gba", 0x816E8, 0x81768 - 0x816E8
    .word gText_PoultryShop_NoChickensToSell
    .incbin "baserom_us.gba", 0x8176C, 0x81890 - 0x8176C
    .word gText_PoultryShop_NotInterested
    .incbin "baserom_us.gba", 0x81894, 0x818B4 - 0x81894
    .word gText_PoultryShop_PurchaseDeclined
    .incbin "baserom_us.gba", 0x818B8, 0x819E8 - 0x818B8
    .word gText_PoultryShop_PricePromptPrefix
    .word gText_PoultryShop_Currency
    .word gText_PoultryShop_Yes
    .word gText_PoultryShop_No
    .incbin "baserom_us.gba", 0x819F8, 0x81AC0 - 0x819F8
    .word gPoultryShopCatalog
    .incbin "baserom_us.gba", 0x81AC4, 0x81AEC - 0x81AC4
    .word gText_PoultryShop_FeedPurchaseComplete
    .incbin "baserom_us.gba", 0x81AF0, 0x81BBC - 0x81AF0
    .word gText_PoultryShop_PurchaseDeliveryPartial
    .incbin "baserom_us.gba", 0x81BC0, 0x81BCC - 0x81BC0
    .word gText_PoultryShop_MedicinePurchaseComplete
    .incbin "baserom_us.gba", 0x81BD0, 0x81BF4 - 0x81BD0
    .word gText_PoultryShop_PurchaseComplete
    .incbin "baserom_us.gba", 0x81BF8, 0x81D18 - 0x81BF8
    .word gPoultryShopCatalog
    .incbin "baserom_us.gba", 0x81D1C, 0x81D24 - 0x81D1C
    .word gText_PoultryShop_Empty
    .incbin "baserom_us.gba", 0x81D28, 0x81D5C - 0x81D28
    .word gText_PoultryShop_ChickenPurchaseComplete
    .incbin "baserom_us.gba", 0x81D60, 0x81D8C - 0x81D60
    .word gText_PoultryShop_PurchaseMorePrompt
    .incbin "baserom_us.gba", 0x81D90, 0x81E28 - 0x81D90
    .word gText_PoultryShop_PurchaseMorePrompt
    .incbin "baserom_us.gba", 0x81E2C, 0x81EB4 - 0x81E2C
    .word gText_PoultryShop_ChickenSold
    .incbin "baserom_us.gba", 0x81EB8, 0x82100 - 0x81EB8
    .word gSupermarketCropSeedCatalog
    .incbin "baserom_us.gba", 0x82104, 0x82608 - 0x82104
    .word gCommonIndexedResourceArchive
    .word gSupermarketCropSeedCatalog
    .incbin "baserom_us.gba", 0x82610, 0x826A4 - 0x82610
    .word gSupermarketCropSeedCatalog
    .incbin "baserom_us.gba", 0x826A8, 0x82790 - 0x826A8
    .word gText_Supermarket_EquipmentCapacityFull
    .incbin "baserom_us.gba", 0x82794, 0x828EC - 0x82794
    .word gText_Supermarket_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_us.gba", 0x828F8, 0x82918 - 0x828F8
    .word gText_Supermarket_InsufficientGold
    .incbin "baserom_us.gba", 0x8291C, 0x82950 - 0x8291C
    .word gText_Supermarket_ThankYou
    .incbin "baserom_us.gba", 0x82954, 0x82988 - 0x82954
    .word gText_Supermarket_PurchaseConfirmation
    .incbin "baserom_us.gba", 0x8298C, 0x829BC - 0x8298C
    .word gText_Supermarket_PurchaseMorePrompt
    .incbin "baserom_us.gba", 0x829C0, 0x82A88 - 0x829C0
    .word gSupermarketCropSeedCatalog
    .incbin "baserom_us.gba", 0x82A8C, 0x82B30 - 0x82A8C
    .word gText_Supermarket_EquipmentDelivery
    .incbin "baserom_us.gba", 0x82B34, 0x82B40 - 0x82B34
    .word gText_Supermarket_DeliveryPartial
    .incbin "baserom_us.gba", 0x82B44, 0x82B6C - 0x82B44
    .word gText_Supermarket_ThankYou
    .incbin "baserom_us.gba", 0x82B70, 0x82D24 - 0x82B70
    .word gSupermarketFoodCatalog
    .incbin "baserom_us.gba", 0x82D28, 0x830DC - 0x82D28
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x830E0, 0x830E4 - 0x830E0
    .word gSupermarketFoodCatalog
    .incbin "baserom_us.gba", 0x830E8, 0x830FC - 0x830E8
    .word gText_Supermarket_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_us.gba", 0x83108, 0x83210 - 0x83108
    .word gText_Supermarket_ThankYou
    .incbin "baserom_us.gba", 0x83214, 0x83238 - 0x83214
    .word gText_Supermarket_DeliveryPartial
    .incbin "baserom_us.gba", 0x8323C, 0x8325C - 0x8323C
    .word gText_Supermarket_FoodDelivery
    .incbin "baserom_us.gba", 0x83260, 0x83290 - 0x83260
    .word gText_Supermarket_FoodPurchaseConfirmation
    .incbin "baserom_us.gba", 0x83294, 0x83430 - 0x83294
    .word gClinicCatalog
    .incbin "baserom_us.gba", 0x83434, 0x8371C - 0x83434
    .word gCommonIndexedResourceArchive
    .word gClinicCatalog
    .incbin "baserom_us.gba", 0x83724, 0x838A0 - 0x83724
    .word gClinicCatalog
    .incbin "baserom_us.gba", 0x838A4, 0x838B0 - 0x838A4
    .word gText_Clinic_InventoryFull
    .incbin "baserom_us.gba", 0x838B4, 0x83A08 - 0x838B4
    .word gText_Clinic_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_us.gba", 0x83A14, 0x83A34 - 0x83A14
    .word gText_Clinic_InsufficientGold
    .incbin "baserom_us.gba", 0x83A38, 0x83A60 - 0x83A38
    .word gText_Clinic_NoAdditionalPurchase
    .incbin "baserom_us.gba", 0x83A64, 0x83A98 - 0x83A64
    .word gText_Clinic_NoPurchaseRestAdvice
    .incbin "baserom_us.gba", 0x83A9C, 0x83ACC - 0x83A9C
    .word gText_Clinic_PurchaseMorePrompt
    .incbin "baserom_us.gba", 0x83AD0, 0x83BD4 - 0x83AD0
    .word gClinicCatalog
    .incbin "baserom_us.gba", 0x83BD8, 0x83BE4 - 0x83BD8
    .word gText_Clinic_Delivery
    .incbin "baserom_us.gba", 0x83BE8, 0x83C00 - 0x83BE8
    .word gText_Clinic_DeliveryPartial
    .incbin "baserom_us.gba", 0x83C04, 0x83C2C - 0x83C04
    .word gText_Clinic_PurchaseComplete
    .incbin "baserom_us.gba", 0x83C30, 0x83E44 - 0x83C30
    .word gInnShopMenu
    .incbin "baserom_us.gba", 0x83E48, 0x84070 - 0x83E48
    .word gCommonIndexedResourceArchive
    .word gInnShopMenu
    .incbin "baserom_us.gba", 0x84078, 0x842A0 - 0x84078
    .word gInnShopMenu
    .incbin "baserom_us.gba", 0x842A4, 0x84310 - 0x842A4
    .word gText_InnShop_InsufficientGold
    .incbin "baserom_us.gba", 0x84314, 0x8434C - 0x84314
    .word gText_InnShop_NoOrder
    .incbin "baserom_us.gba", 0x84350, 0x843E0 - 0x84350
    .word gInnShopMenu
    .incbin "baserom_us.gba", 0x843E4, 0x843E8 - 0x843E4
    .word gText_InnShop_OrderComplete
    .incbin "baserom_us.gba", 0x843EC, 0x84584 - 0x843EC
    .word gWonShopCatalog
    .incbin "baserom_us.gba", 0x84588, 0x845B0 - 0x84588
    .word gWonShopCatalog
    .incbin "baserom_us.gba", 0x845B4, 0x846B0 - 0x845B4
    .word gCommonIndexedResourceArchive
    .word gWonShopCatalog
    .incbin "baserom_us.gba", 0x846B8, 0x84B84 - 0x846B8
    .word gWonShopCatalog
    .incbin "baserom_us.gba", 0x84B88, 0x84C58 - 0x84B88
    .word gText_WonShop_ToolCapacityFull
    .incbin "baserom_us.gba", 0x84C5C, 0x84E58 - 0x84C5C
    .word gText_WonShop_ItemCapacityFull
    .incbin "baserom_us.gba", 0x84E5C, 0x84E68 - 0x84E5C
    .word gText_WonShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_us.gba", 0x84E74, 0x84F08 - 0x84E74
    .word gText_WonShop_Delivery
    .incbin "baserom_us.gba", 0x84F0C, 0x84F18 - 0x84F0C
    .word gText_WonShop_DeliveryMultiple
    .incbin "baserom_us.gba", 0x84F1C, 0x84FF0 - 0x84F1C
    .word gText_WonShop_PurchaseComplete
    .incbin "baserom_us.gba", 0x84FF4, 0x85024 - 0x84FF4
    .word gText_WonShop_InsufficientGold
    .incbin "baserom_us.gba", 0x85028, 0x8505C - 0x85028
    .word gText_WonShop_PurchaseMorePrompt
    .incbin "baserom_us.gba", 0x85060, 0x85094 - 0x85060
    .word gText_WonShop_NoPurchase
    .incbin "baserom_us.gba", 0x85098, 0x850C8 - 0x85098
    .word gText_WonShop_NoAdditionalPurchase
    .incbin "baserom_us.gba", 0x850CC, 0x85188 - 0x850CC
    .word gWonShopCatalog
    .incbin "baserom_us.gba", 0x8518C, 0x8522C - 0x8518C
    .word gText_WonShop_Delivery
    .incbin "baserom_us.gba", 0x85230, 0x8523C - 0x85230
    .word gText_WonShop_DeliveryMultiple
    .incbin "baserom_us.gba", 0x85240, 0x85268 - 0x85240
    .word gText_WonShop_PurchaseComplete
    .incbin "baserom_us.gba", 0x8526C, 0x85694 - 0x8526C
    .word gCommonIndexedResourceArchive
    .word gWineryShopCatalog
    .incbin "baserom_us.gba", 0x8569C, 0x857B4 - 0x8569C
    .word gWineryShopCatalog
    .incbin "baserom_us.gba", 0x857B8, 0x857C8 - 0x857B8
    .word gText_WineryShop_InventoryFull
    .incbin "baserom_us.gba", 0x857CC, 0x859A0 - 0x857CC
    .word gText_WineryShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_us.gba", 0x859AC, 0x859D0 - 0x859AC
    .word gText_WineryShop_InsufficientGold
    .incbin "baserom_us.gba", 0x859D4, 0x859FC - 0x859D4
    .word gText_WineryShop_ReturnCustomer
    .incbin "baserom_us.gba", 0x85A00, 0x85A30 - 0x85A00
    .word gText_WineryShop_NoPurchase
    .incbin "baserom_us.gba", 0x85A34, 0x85B34 - 0x85A34
    .word gWineryShopCatalog
    .incbin "baserom_us.gba", 0x85B38, 0x85B44 - 0x85B38
    .word gText_WineryShop_Delivery_2
    .incbin "baserom_us.gba", 0x85B48, 0x85B70 - 0x85B48
    .word gText_WineryShop_PurchaseComplete
    .incbin "baserom_us.gba", 0x85B74, 0x85BE8 - 0x85B74
    .word gText_WineryShop_PurchaseMorePrompt
    .incbin "baserom_us.gba", 0x85BEC, 0x85E90 - 0x85BEC
    .word gCommonIndexedResourceArchive
    .word gSpecialMerchantShopCatalog
    .incbin "baserom_us.gba", 0x85E98, 0x85FC8 - 0x85E98
    .word gSpecialMerchantRecordPlayerArchive
    .incbin "baserom_us.gba", 0x85FCC, 0x85FFC - 0x85FCC
    .word gSpecialMerchantShopCatalog
    .incbin "baserom_us.gba", 0x86000, 0x86010 - 0x86000
    .word gText_SpecialMerchantShop_RecordPlayerDescription
    .incbin "baserom_us.gba", 0x86014, 0x86268 - 0x86014
    .word gSpecialMerchantShopCatalog
    .incbin "baserom_us.gba", 0x8626C, 0x86270 - 0x8626C
    .word gText_SpecialMerchantShop_InsufficientGold
    .incbin "baserom_us.gba", 0x86274, 0x8630C - 0x86274
    .word gText_SpecialMerchantShop_InventoryFull
    .incbin "baserom_us.gba", 0x86310, 0x864DC - 0x86310
    .word gText_SpecialMerchantShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_us.gba", 0x864E8, 0x86560 - 0x864E8
    .word gText_SpecialMerchantShop_InventoryFull
    .incbin "baserom_us.gba", 0x86564, 0x86598 - 0x86564
    .word gText_SpecialMerchantShop_PurchaseComplete
    .incbin "baserom_us.gba", 0x8659C, 0x865CC - 0x8659C
    .word gText_SpecialMerchantShop_PurchaseComplete
    .incbin "baserom_us.gba", 0x865D0, 0x8665C - 0x865D0
    .word gSpecialMerchantShopCatalog
    .incbin "baserom_us.gba", 0x86660, 0x86664 - 0x86660
    .word gText_SpecialMerchantShop_RecordPlayerDelivery
    .incbin "baserom_us.gba", 0x86668, 0x866C8 - 0x86668
    .word gText_SpecialMerchantShop_PurchaseCompleteShort
    .incbin "baserom_us.gba", 0x866CC, 0x86710 - 0x866CC
    .word gText_SpecialMerchantShop_ArticleDelivery
    .incbin "baserom_us.gba", 0x86714, 0x86738 - 0x86714
    .word gText_SpecialMerchantShop_PurchaseMorePrompt
    .incbin "baserom_us.gba", 0x8673C, 0x8681C - 0x8673C
    .word gSpecialMerchantShopCatalog
    .incbin "baserom_us.gba", 0x86820, 0x8682C - 0x86820
    .word gText_SpecialMerchantShop_ArticleDelivery
    .incbin "baserom_us.gba", 0x86830, 0x86858 - 0x86830
    .word gText_SpecialMerchantShop_PurchaseCompleteShort
    .incbin "baserom_us.gba", 0x8685C, 0x86A5C - 0x8685C
    .word gBeachCafeShopMenu
    .incbin "baserom_us.gba", 0x86A60, 0x86C00 - 0x86A60
    .word gCommonIndexedResourceArchive
    .word gBeachCafeShopMenu
    .incbin "baserom_us.gba", 0x86C08, 0x86E30 - 0x86C08
    .word gBeachCafeShopMenu
    .incbin "baserom_us.gba", 0x86E34, 0x86EA0 - 0x86E34
    .word gText_BeachCafeShop_InsufficientGold
    .incbin "baserom_us.gba", 0x86EA4, 0x86EDC - 0x86EA4
    .word gText_BeachCafeShop_NoOrder
    .incbin "baserom_us.gba", 0x86EE0, 0x86F7C - 0x86EE0
    .word gBeachCafeShopMenu
    .incbin "baserom_us.gba", 0x86F80, 0x86F88 - 0x86F80
    .word gText_BeachCafeShop_OrderComplete
    .incbin "baserom_us.gba", 0x86F8C, 0x87334 - 0x86F8C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x87338, 0x87628 - 0x87338
    .word gBlacksmithCatalog
    .incbin "baserom_us.gba", 0x8762C, 0x8785C - 0x8762C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x87860, 0x87884 - 0x87860
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x87888, 0x878D4 - 0x87888
    .word gBlacksmithMayonnaiseMakerArchive
    .word gBlacksmithCheeseMakerArchive
    .word gBlacksmithYarnMakerArchive
    .incbin "baserom_us.gba", 0x878E0, 0x87A10 - 0x878E0
    .word gText_Blacksmith_InsufficientGoldAdamantite
    .incbin "baserom_us.gba", 0x87A14, 0x87A30 - 0x87A14
    .word gText_Blacksmith_InsufficientGoldOrichalc
    .incbin "baserom_us.gba", 0x87A34, 0x87A68 - 0x87A34
    .word gText_Blacksmith_MakerFiveDays
    .incbin "baserom_us.gba", 0x87A6C, 0x87AA0 - 0x87A6C
    .word gText_Blacksmith_MakerOneDay
    .incbin "baserom_us.gba", 0x87AA4, 0x87AB8 - 0x87AA4
    .word gText_Blacksmith_InsufficientOreAdamantite
    .incbin "baserom_us.gba", 0x87ABC, 0x87AE4 - 0x87ABC
    .word gText_Blacksmith_InsufficientOreOrichalc
    .incbin "baserom_us.gba", 0x87AE8, 0x87B18 - 0x87AE8
    .word gBlacksmithCatalog
    .incbin "baserom_us.gba", 0x87B1C, 0x87F14 - 0x87B1C
    .word gBlacksmithCatalog
    .incbin "baserom_us.gba", 0x87F18, 0x87F64 - 0x87F18
    .word gText_Blacksmith_SelectToolAndOre
    .incbin "baserom_us.gba", 0x87F68, 0x87FA4 - 0x87F68
    .word gText_Blacksmith_InsufficientGold
    .incbin "baserom_us.gba", 0x87FA8, 0x88004 - 0x87FA8
    .word gText_Blacksmith_EquipmentFull
    .incbin "baserom_us.gba", 0x88008, 0x88054 - 0x88008
    .word gText_Blacksmith_NeedAnythingElse
    .incbin "baserom_us.gba", 0x88058, 0x8808C - 0x88058
    .word gText_Blacksmith_NothingElse
    .incbin "baserom_us.gba", 0x88090, 0x8810C - 0x88090
    .word gBlacksmithCatalog
    .incbin "baserom_us.gba", 0x88110, 0x88148 - 0x88110
    .word gText_Blacksmith_PurchaseComplete
    .incbin "baserom_us.gba", 0x8814C, 0x881C8 - 0x8814C
    .word gText_Blacksmith_Delivery
    .incbin "baserom_us.gba", 0x881CC, 0x881F8 - 0x881CC
    .word gText_Blacksmith_PurchaseMore
    .incbin "baserom_us.gba", 0x881FC, 0x8821C - 0x881FC
    .word gText_Blacksmith_PurchaseMore
    .incbin "baserom_us.gba", 0x88220, 0x8828C - 0x88220
    .word gText_Blacksmith_MakeIt
    .word gText_Blacksmith_DontMakeIt
    .incbin "baserom_us.gba", 0x88294, 0x882F0 - 0x88294
    .word gText_Blacksmith_StartWork
    .incbin "baserom_us.gba", 0x882F4, 0x88408 - 0x882F4
    .word gText_Blacksmith_CannotChangeMind
    .incbin "baserom_us.gba", 0x8840C, 0x884C8 - 0x8840C
    .word gText_Blacksmith_NoToolToUpgrade
    .incbin "baserom_us.gba", 0x884CC, 0x88658 - 0x884CC
    .word gText_Blacksmith_NoOreToUpgrade
    .incbin "baserom_us.gba", 0x8865C, 0x888DC - 0x8865C
    .word gText_Blacksmith_StartWork
    .incbin "baserom_us.gba", 0x888E0, 0x88B40 - 0x888E0
    .word gText_Carpenter_InitialPageBreak
    .incbin "baserom_us.gba", 0x88B44, 0x88E64 - 0x88B44
    .word gCommonIndexedResourceArchive
    .word gCarpenterCatalog
    .incbin "baserom_us.gba", 0x88E6C, 0x89048 - 0x88E6C
    .word gText_Carpenter_RebuildRequirements
    .word gCarpenterCatalog
    .incbin "baserom_us.gba", 0x89050, 0x8920C - 0x89050
    .word gCarpenterCatalog
    .incbin "baserom_us.gba", 0x89210, 0x89484 - 0x89210
    .word gCarpenterCatalog
    .incbin "baserom_us.gba", 0x89488, 0x894F4 - 0x89488
    .word gText_Carpenter_InsufficientGold
    .incbin "baserom_us.gba", 0x894F8, 0x89514 - 0x894F8
    .word gText_Carpenter_LumberBinFull
    .incbin "baserom_us.gba", 0x89518, 0x8959C - 0x89518
    .word gText_Carpenter_LumberHeader
    .incbin "baserom_us.gba", 0x895A0, 0x895C0 - 0x895A0
    .word gText_Carpenter_InsufficientGold
    .incbin "baserom_us.gba", 0x895C4, 0x8963C - 0x895C4
    .word gText_Carpenter_EquipmentFull
    .incbin "baserom_us.gba", 0x89640, 0x897C8 - 0x89640
    .word gText_Carpenter_GoldenLumberHeader
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_us.gba", 0x897D4, 0x89804 - 0x897D4
    .word gText_Carpenter_CannotAcceptAnotherJob
    .incbin "baserom_us.gba", 0x89808, 0x89840 - 0x89808
    .word gText_Carpenter_InsufficientGold
    .incbin "baserom_us.gba", 0x89844, 0x89870 - 0x89844
    .word gText_Carpenter_InsufficientLumber
    .incbin "baserom_us.gba", 0x89874, 0x89898 - 0x89874
    .word gText_Carpenter_ThreeDayConfirmation
    .incbin "baserom_us.gba", 0x8989C, 0x898CC - 0x8989C
    .word gText_Carpenter_CannotAcceptAnotherJob
    .incbin "baserom_us.gba", 0x898D0, 0x899C0 - 0x898D0
    .word gText_Carpenter_CannotAcceptAnotherJob
    .incbin "baserom_us.gba", 0x899C4, 0x89ABC - 0x899C4
    .word gText_Carpenter_CannotAcceptAnotherJob
    .incbin "baserom_us.gba", 0x89AC0, 0x89BB0 - 0x89AC0
    .word gText_Carpenter_NeedAnythingElse
    .incbin "baserom_us.gba", 0x89BB4, 0x89BD8 - 0x89BB4
    .word gText_Carpenter_AreYouSureNow
    .incbin "baserom_us.gba", 0x89BDC, 0x89D10 - 0x89BDC
    .word gText_Carpenter_SameCurrentShape
    .incbin "baserom_us.gba", 0x89D14, 0x89D6C - 0x89D14
    .word gCarpenterCatalog
    .incbin "baserom_us.gba", 0x89D70, 0x89D74 - 0x89D70
    .word gText_Carpenter_InsufficientGold
    .incbin "baserom_us.gba", 0x89D78, 0x89DA8 - 0x89D78
    .word gText_Carpenter_InsufficientLumber
    .incbin "baserom_us.gba", 0x89DAC, 0x89DCC - 0x89DAC
    .word gText_Carpenter_ThreeDayConfirmation
    .incbin "baserom_us.gba", 0x89DD0, 0x89E94 - 0x89DD0
    .word gCarpenterCatalog
    .incbin "baserom_us.gba", 0x89E98, 0x89EAC - 0x89E98
    .word gText_Carpenter_StoreLumber
    .incbin "baserom_us.gba", 0x89EB0, 0x89F20 - 0x89EB0
    .word gText_Carpenter_DeliveryAll
    .incbin "baserom_us.gba", 0x89F24, 0x89F30 - 0x89F24
    .word gText_Carpenter_DeliverySome
    .incbin "baserom_us.gba", 0x89F34, 0x89F80 - 0x89F34
    .word gText_Carpenter_PurchaseComplete
    .incbin "baserom_us.gba", 0x89F84, 0x8A0D4 - 0x89F84
    .word gText_Carpenter_Build
    .word gText_Carpenter_DontBuild
    .incbin "baserom_us.gba", 0x8A0DC, 0x8A100 - 0x8A0DC
    .word gText_Carpenter_Upgrade
    .word gText_Carpenter_DontUpgrade
    .incbin "baserom_us.gba", 0x8A108, 0x8A1F0 - 0x8A108
    .word gCarpenterCatalog
    .incbin "baserom_us.gba", 0x8A1F4, 0x8A200 - 0x8A1F4
    .word gText_Carpenter_StartUpgradeTomorrow
    .incbin "baserom_us.gba", 0x8A204, 0x8A224 - 0x8A204
    .word gText_Carpenter_AreYouSureNow_2
    .incbin "baserom_us.gba", 0x8A228, 0x8A264 - 0x8A228
    .word gText_Carpenter_Upgrade
    .word gText_Carpenter_DontUpgrade
    .incbin "baserom_us.gba", 0x8A26C, 0x8A314 - 0x8A26C
    .word gCarpenterCatalog
    .incbin "baserom_us.gba", 0x8A318, 0x8A324 - 0x8A318
    .word gText_Carpenter_StartUpgradeTomorrow
    .incbin "baserom_us.gba", 0x8A328, 0x8A348 - 0x8A328
    .word gText_Carpenter_AreYouSureNow_2
    .incbin "baserom_us.gba", 0x8A34C, 0x8A378 - 0x8A34C
    .word gText_Carpenter_NeedAnythingMore
    .incbin "baserom_us.gba", 0x8A37C, 0x8A514 - 0x8A37C
    .word gText_LivestockShop_PageBreak
    .incbin "baserom_us.gba", 0x8A518, 0x8A644 - 0x8A518
    .word gLivestockShopCatalog
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8A64C, 0x8A7F0 - 0x8A64C
    .word gAdultCowIconTiles
    .word gAdultCowIconPalette
    .incbin "baserom_us.gba", 0x8A7F8, 0x8A85C - 0x8A7F8
    .word gAdultSheepIconTiles
    .word gAdultSheepIconPalette
    .word gAnimalFestivalIcon01Tiles
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_us.gba", 0x8A86C, 0x8A904 - 0x8A86C
    .word gAnimalFestivalIcon01Tiles
    .word gAnimalFestivalIcon01Palette
    .incbin "baserom_us.gba", 0x8A90C, 0x8AB00 - 0x8A90C
    .word gAnimalAffectionHeartIconTiles
    .incbin "baserom_us.gba", 0x8AB04, 0x8AC10 - 0x8AB04
    .word gAnimalAffectionHeartIconPalette
    .incbin "baserom_us.gba", 0x8AC14, 0x8AE38 - 0x8AC14
    .word gLivestockShopCatalog
    .incbin "baserom_us.gba", 0x8AE3C, 0x8AF50 - 0x8AE3C
    .word gText_LivestockShop_Empty
    .word gText_LivestockShop_StatusSick
    .incbin "baserom_us.gba", 0x8AF58, 0x8AF98 - 0x8AF58
    .word gText_LivestockShop_StatusUnhappy
    .incbin "baserom_us.gba", 0x8AF9C, 0x8B0B8 - 0x8AF9C
    .word gText_LivestockShop_StatusHealthy
    .incbin "baserom_us.gba", 0x8B0BC, 0x8B0C0 - 0x8B0BC
    .word gText_LivestockShop_StatusSpacer
    .word gText_LivestockShop_Age
    .incbin "baserom_us.gba", 0x8B0C8, 0x8B174 - 0x8B0C8
    .word gText_LivestockShop_Spring
    .incbin "baserom_us.gba", 0x8B178, 0x8B18C - 0x8B178
    .word gText_LivestockShop_Summer
    .incbin "baserom_us.gba", 0x8B190, 0x8B1A4 - 0x8B190
    .word gText_LivestockShop_Autumn
    .incbin "baserom_us.gba", 0x8B1A8, 0x8B31C - 0x8B1A8
    .word gText_LivestockShop_Winter
    .word gText_LivestockShop_StatusSpacer
    .word gText_LivestockShop_DailySellingPrice
    .incbin "baserom_us.gba", 0x8B328, 0x8B380 - 0x8B328
    .word gText_LivestockShop_SecondaryStatusSick
    .incbin "baserom_us.gba", 0x8B384, 0x8B3C4 - 0x8B384
    .word gText_LivestockShop_StatusUnhappy
    .incbin "baserom_us.gba", 0x8B3C8, 0x8B4E4 - 0x8B3C8
    .word gText_LivestockShop_StatusHealthy
    .incbin "baserom_us.gba", 0x8B4E8, 0x8B4EC - 0x8B4E8
    .word gText_LivestockShop_StatusSpacer
    .word gText_LivestockShop_SecondaryAge
    .incbin "baserom_us.gba", 0x8B4F4, 0x8B5A0 - 0x8B4F4
    .word gText_LivestockShop_Spring
    .incbin "baserom_us.gba", 0x8B5A4, 0x8B5B8 - 0x8B5A4
    .word gText_LivestockShop_Summer
    .incbin "baserom_us.gba", 0x8B5BC, 0x8B5D0 - 0x8B5BC
    .word gText_LivestockShop_Autumn
    .incbin "baserom_us.gba", 0x8B5D4, 0x8B7C8 - 0x8B5D4
    .word gText_LivestockShop_Winter
    .word gText_LivestockShop_StatusSpacer
    .word gText_LivestockShop_SecondaryDailySellingPrice
    .word gText_LivestockShop_Currency
    .incbin "baserom_us.gba", 0x8B7D8, 0x8BB78 - 0x8B7D8
    .word gLivestockShopCatalog
    .incbin "baserom_us.gba", 0x8BB7C, 0x8BDFC - 0x8BB7C
    .word gLivestockShopCatalog
    .incbin "baserom_us.gba", 0x8BE00, 0x8BE48 - 0x8BE00
    .word gText_LivestockShop_InsufficientGold
    .incbin "baserom_us.gba", 0x8BE4C, 0x8BE74 - 0x8BE4C
    .word gText_LivestockShop_FeedBinFull
    .incbin "baserom_us.gba", 0x8BE78, 0x8BF90 - 0x8BE78
    .word gText_LivestockShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .incbin "baserom_us.gba", 0x8BF98, 0x8BFD0 - 0x8BF98
    .word gText_LivestockShop_InsufficientGold
    .incbin "baserom_us.gba", 0x8BFD4, 0x8C08C - 0x8BFD4
    .word gText_LivestockShop_InventoryFull
    .incbin "baserom_us.gba", 0x8C090, 0x8C258 - 0x8C090
    .word gText_LivestockShop_BlankLinePair
    .word gShopCommonOwnedQuantityLabelTextRef
    .word gShopCommonQuantitySuffixTextRef
    .incbin "baserom_us.gba", 0x8C264, 0x8C2B4 - 0x8C264
    .word gText_LivestockShop_InsufficientGold
    .incbin "baserom_us.gba", 0x8C2B8, 0x8C2F0 - 0x8C2B8
    .word gText_LivestockShop_BarnFull
    .incbin "baserom_us.gba", 0x8C2F4, 0x8C318 - 0x8C2F4
    .word gText_LivestockShop_NameAnimalPrompt
    .incbin "baserom_us.gba", 0x8C31C, 0x8C3B4 - 0x8C31C
    .word gText_LivestockShop_NoCowsToSell
    .incbin "baserom_us.gba", 0x8C3B8, 0x8C4EC - 0x8C3B8
    .word gText_LivestockShop_NoSheepToSell
    .incbin "baserom_us.gba", 0x8C4F0, 0x8C630 - 0x8C4F0
    .word gText_LivestockShop_ComeAgain
    .incbin "baserom_us.gba", 0x8C634, 0x8C654 - 0x8C634
    .word gText_LivestockShop_PurchaseConfirmation
    .incbin "baserom_us.gba", 0x8C658, 0x8C78C - 0x8C658
    .word gText_LivestockShop_PricePromptPrefix
    .word gText_LivestockShop_PricePromptSuffix
    .word gText_LivestockShop_Yes
    .word gText_LivestockShop_No
    .incbin "baserom_us.gba", 0x8C79C, 0x8C87C - 0x8C79C
    .word gLivestockShopCatalog
    .incbin "baserom_us.gba", 0x8C880, 0x8C888 - 0x8C880
    .word gText_LivestockShop_FeedPurchaseComplete
    .incbin "baserom_us.gba", 0x8C88C, 0x8C978 - 0x8C88C
    .word gText_LivestockShop_PurchaseDeliveryPartial
    .incbin "baserom_us.gba", 0x8C97C, 0x8C988 - 0x8C97C
    .word gText_LivestockShop_PurchaseDeliveryAll
    .incbin "baserom_us.gba", 0x8C98C, 0x8C9AC - 0x8C98C
    .word gText_LivestockShop_PurchaseComplete
    .incbin "baserom_us.gba", 0x8C9B0, 0x8CA50 - 0x8C9B0
    .word gLivestockShopCatalog
    .incbin "baserom_us.gba", 0x8CA54, 0x8CA84 - 0x8CA54
    .word gText_LivestockShop_PurchaseComplete
    .incbin "baserom_us.gba", 0x8CA88, 0x8CAB4 - 0x8CA88
    .word gText_LivestockShop_InventoryFull
    .incbin "baserom_us.gba", 0x8CAB8, 0x8CB9C - 0x8CAB8
    .word gText_LivestockShop_PurchaseDeliveryAll
    .incbin "baserom_us.gba", 0x8CBA0, 0x8CC68 - 0x8CBA0
    .word gLivestockShopCatalog
    .incbin "baserom_us.gba", 0x8CC6C, 0x8CC74 - 0x8CC6C
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x8CC78, 0x8CD08 - 0x8CC78
    .word gText_LivestockShop_Empty
    .incbin "baserom_us.gba", 0x8CD0C, 0x8CD80 - 0x8CD0C
    .word gText_LivestockShop_AnimalPurchaseComplete
    .incbin "baserom_us.gba", 0x8CD84, 0x8CDB0 - 0x8CD84
    .word gText_LivestockShop_PurchaseMorePrompt
    .incbin "baserom_us.gba", 0x8CDB4, 0x8CE4C - 0x8CDB4
    .word gText_LivestockShop_PurchaseMorePrompt
    .incbin "baserom_us.gba", 0x8CE50, 0x8CFA8 - 0x8CE50
    .word gText_LivestockShop_Empty
    .word gText_LivestockShop_AnimalSalePrefix
    .word gText_LivestockShop_AnimalDelivery
    .word gText_LivestockShop_AnimalDelivery_2
    .incbin "baserom_us.gba", 0x8CFB8, 0x8D2C0 - 0x8CFB8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8D2C4, 0x8D314 - 0x8D2C4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8D318, 0x8D350 - 0x8D318
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8D354, 0x8D36C - 0x8D354
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8D370, 0x8D380 - 0x8D370
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8D384, 0x8D3AC - 0x8D384
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8D3B0, 0x8D3C4 - 0x8D3B0
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8D3C8, 0x8D3E0 - 0x8D3C8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8D3E4, 0x8D444 - 0x8D3E4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8D448, 0x8D574 - 0x8D448
    .word gText_Fridge_EmptyDescription
    .incbin "baserom_us.gba", 0x8D578, 0x8D83C - 0x8D578
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8D840, 0x8D978 - 0x8D840
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8D97C, 0x8D9BC - 0x8D97C
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x8D9C0, 0x8DA50 - 0x8D9C0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8DA54, 0x8DA74 - 0x8DA54
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x8DA78, 0x8DBE4 - 0x8DA78
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x8DBE8, 0x8DCA0 - 0x8DBE8
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x8DCA4, 0x8DF90 - 0x8DCA4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8DF94, 0x8DFE8 - 0x8DF94
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x8DFEC, 0x8E08C - 0x8DFEC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8E090, 0x8E114 - 0x8E090
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x8E118, 0x8E1E8 - 0x8E118
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8E1EC, 0x8E224 - 0x8E1EC
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x8E228, 0x8E3D0 - 0x8E228
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8E3D4, 0x8E410 - 0x8E3D4
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x8E414, 0x8E4CC - 0x8E414
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8E4D0, 0x8E564 - 0x8E4D0
    .word gText_Fridge_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x8E568, 0x8E658 - 0x8E568
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8E65C, 0x8E740 - 0x8E65C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8E744, 0x8E7B8 - 0x8E744
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8E7BC, 0x8E9C4 - 0x8E7BC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8E9C8, 0x8EB30 - 0x8E9C8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8EB34, 0x8ED38 - 0x8EB34
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8ED3C, 0x8EDDC - 0x8ED3C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8EDE0, 0x8EF34 - 0x8EDE0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8EF38, 0x8EFC4 - 0x8EF38
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8EFC8, 0x8F114 - 0x8EFC8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8F118, 0x8F1E0 - 0x8F118
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x8F1E4, 0x8F228 - 0x8F1E4
    .word gItemDiscardConfirmTextRef
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_us.gba", 0x8F234, 0x8F264 - 0x8F234
    .word gItemDiscardConfirmTextRef
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_us.gba", 0x8F270, 0x8F30C - 0x8F270
    .word gItemDiscardCannotDiscardTextRef
    .incbin "baserom_us.gba", 0x8F310, 0x8F324 - 0x8F310
    .word gItemDiscardConfirmTextRef
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_us.gba", 0x8F330, 0x8F344 - 0x8F330
    .word gItemDiscardConfirmTextRef
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_us.gba", 0x8F350, 0x8F3A4 - 0x8F350
    .word gItemDiscardConfirmTextRef
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_us.gba", 0x8F3B0, 0x8F6B8 - 0x8F3B0
    .word gText_Fridge_Items
    .word gText_Fridge_Title
    .incbin "baserom_us.gba", 0x8F6C0, 0x8F970 - 0x8F6C0
    .word gText_Fridge_Yes
    .word gText_Fridge_No
    .incbin "baserom_us.gba", 0x8F978, 0x8FC40 - 0x8F978
    .word gItemDiscardCursedTextRef
    .incbin "baserom_us.gba", 0x8FC44, 0x9018C - 0x8FC44
    .word gItemDiscardCursedTextRef
    .incbin "baserom_us.gba", 0x90190, 0x909FC - 0x90190
    .word gItemDiscardConfirmTextRef
    .word gText_HomeStorage_ConfirmationYes
    .word gText_HomeStorage_ConfirmationNo
    .incbin "baserom_us.gba", 0x90A08, 0x90AA0 - 0x90A08
    .word gItemDiscardCannotDiscardTextRef
    .incbin "baserom_us.gba", 0x90AA4, 0x90AC4 - 0x90AA4
    .word gItemDiscardConfirmTextRef
    .word gText_HomeStorage_ConfirmationYes
    .word gText_HomeStorage_ConfirmationNo
    .incbin "baserom_us.gba", 0x90AD0, 0x90AF8 - 0x90AD0
    .word gItemDiscardConfirmTextRef
    .word gText_HomeStorage_ConfirmationYes
    .word gText_HomeStorage_ConfirmationNo
    .incbin "baserom_us.gba", 0x90B04, 0x90C8C - 0x90B04
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x90C90, 0x90D44 - 0x90C90
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x90D48, 0x90D9C - 0x90D48
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x90DA0, 0x90DDC - 0x90DA0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x90DE0, 0x90DF8 - 0x90DE0
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x90DFC, 0x90E0C - 0x90DFC
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x90E10, 0x90E40 - 0x90E10
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x90E44, 0x90E58 - 0x90E44
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x90E5C, 0x90E74 - 0x90E5C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x90E78, 0x90FA4 - 0x90E78
    .word gText_HomeStorage_EmptyDescription
    .incbin "baserom_us.gba", 0x90FA8, 0x911DC - 0x90FA8
    .word gText_HomeStorage_CategoryTools
    .word gText_HomeStorage_CategoryItems
    .incbin "baserom_us.gba", 0x911E4, 0x91604 - 0x911E4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x91608, 0x91658 - 0x91608
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9165C, 0x91694 - 0x9165C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x91698, 0x916B0 - 0x91698
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x916B4, 0x916C4 - 0x916B4
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x916C8, 0x916F0 - 0x916C8
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x916F4, 0x91708 - 0x916F4
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9170C, 0x91724 - 0x9170C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x91728, 0x91788 - 0x91728
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9178C, 0x918B4 - 0x9178C
    .word gText_Shelf_EmptyDescription
    .incbin "baserom_us.gba", 0x918B8, 0x91B68 - 0x918B8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x91B6C, 0x91CA4 - 0x91B6C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x91CA8, 0x91CEC - 0x91CA8
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x91CF0, 0x91D6C - 0x91CF0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x91D70, 0x91D90 - 0x91D70
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x91D94, 0x91EE8 - 0x91D94
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x91EEC, 0x91FA4 - 0x91EEC
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x91FA8, 0x92270 - 0x91FA8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x92274, 0x922CC - 0x92274
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x922D0, 0x923CC - 0x922D0
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x923D0, 0x9247C - 0x923D0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x92480, 0x924B8 - 0x92480
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x924BC, 0x92650 - 0x924BC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x92654, 0x92690 - 0x92654
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x92694, 0x92740 - 0x92694
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x92744, 0x927DC - 0x92744
    .word gText_Shelf_WrappedGiftWarning
    .incbin "baserom_us.gba", 0x927E0, 0x9289C - 0x927E0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x928A0, 0x9299C - 0x928A0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x929A0, 0x92A14 - 0x929A0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x92A18, 0x92C38 - 0x92A18
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x92C3C, 0x92D78 - 0x92C3C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x92D7C, 0x92F40 - 0x92D7C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x92F44, 0x92FCC - 0x92F44
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x92FD0, 0x930E8 - 0x92FD0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x930EC, 0x93160 - 0x930EC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x93164, 0x93274 - 0x93164
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x93278, 0x93328 - 0x93278
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9332C, 0x93370 - 0x9332C
    .word gItemDiscardConfirmTextRef
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_us.gba", 0x9337C, 0x933AC - 0x9337C
    .word gItemDiscardConfirmTextRef
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_us.gba", 0x933B8, 0x93444 - 0x933B8
    .word gItemDiscardConfirmTextRef
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_us.gba", 0x93450, 0x93464 - 0x93450
    .word gItemDiscardConfirmTextRef
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_us.gba", 0x93470, 0x9350C - 0x93470
    .word gItemDiscardCannotDiscardTextRef
    .incbin "baserom_us.gba", 0x93510, 0x93538 - 0x93510
    .word gItemDiscardConfirmTextRef
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_us.gba", 0x93544, 0x93850 - 0x93544
    .word gText_Shelf_Items
    .word gText_Shelf_Title
    .incbin "baserom_us.gba", 0x93858, 0x93B08 - 0x93858
    .word gText_Shelf_Yes
    .word gText_Shelf_No
    .incbin "baserom_us.gba", 0x93B10, 0x93D80 - 0x93B10
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x93D84, 0x93DF8 - 0x93D84
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x93DFC, 0x93F64 - 0x93DFC
    .word gText_ToolChest_EmptyDescription
    .incbin "baserom_us.gba", 0x93F68, 0x9408C - 0x93F68
    .word gItemDiscardCursedTextRef
    .incbin "baserom_us.gba", 0x94090, 0x9437C - 0x94090
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x94380, 0x943B8 - 0x94380
    .word gItemDiscardCursedTextRef
    .incbin "baserom_us.gba", 0x943BC, 0x945B8 - 0x943BC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x945BC, 0x94668 - 0x945BC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9466C, 0x9477C - 0x9466C
    .word gItemDiscardCursedTextRef
    .incbin "baserom_us.gba", 0x94780, 0x951B0 - 0x94780
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x951B4, 0x953E4 - 0x951B4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x953E8, 0x954F4 - 0x953E8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x954F8, 0x95588 - 0x954F8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9558C, 0x957B0 - 0x9558C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x957B4, 0x95844 - 0x957B4
    .word gItemDiscardCannotDiscardTextRef
    .incbin "baserom_us.gba", 0x95848, 0x95AB0 - 0x95848
    .word gText_ToolChest_HeaderTools
    .word gText_ToolChest_Title
    .incbin "baserom_us.gba", 0x95AB8, 0x95F78 - 0x95AB8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x95F7C, 0x96030 - 0x95F7C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x96034, 0x96088 - 0x96034
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9608C, 0x960C8 - 0x9608C
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x960CC, 0x960E4 - 0x960CC
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x960E8, 0x960F8 - 0x960E8
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x960FC, 0x9612C - 0x960FC
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x96130, 0x96144 - 0x96130
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x96148, 0x96160 - 0x96148
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x96164, 0x96290 - 0x96164
    .word gText_BlacksmithUpgrade_EmptyDescription
    .incbin "baserom_us.gba", 0x96294, 0x966C4 - 0x96294
    .word gText_BlacksmithUpgrade_Tools
    .word gText_BlacksmithUpgrade_Items
    .incbin "baserom_us.gba", 0x966CC, 0x9686C - 0x966CC
    .word gText_BlacksmithUpgrade_SelectTool
    .incbin "baserom_us.gba", 0x96870, 0x968D8 - 0x96870
    .word gText_BlacksmithUpgrade_CursedTool
    .incbin "baserom_us.gba", 0x968DC, 0x96970 - 0x968DC
    .word gText_BlacksmithUpgrade_SelectOre
    .incbin "baserom_us.gba", 0x96974, 0x9699C - 0x96974
    .word gText_BlacksmithUpgrade_CannotUpgradeTool
    .incbin "baserom_us.gba", 0x969A0, 0x96A40 - 0x969A0
    .word gText_BlacksmithUpgrade_CursedTool
    .incbin "baserom_us.gba", 0x96A44, 0x96B10 - 0x96A44
    .word gText_BlacksmithUpgrade_SelectOre
    .incbin "baserom_us.gba", 0x96B14, 0x96B3C - 0x96B14
    .word gText_BlacksmithUpgrade_CannotUpgradeTool
    .incbin "baserom_us.gba", 0x96B40, 0x96BC8 - 0x96B40
    .word gText_BlacksmithUpgrade_InvalidUpgradeOre
    .incbin "baserom_us.gba", 0x96BCC, 0x96C6C - 0x96BCC
    .word gText_BlacksmithUpgrade_InvalidUpgradeOre
    .incbin "baserom_us.gba", 0x96C70, 0x96D64 - 0x96C70
    .word gText_BlacksmithUpgrade_InvalidUpgradeOre
    .incbin "baserom_us.gba", 0x96D68, 0x96DDC - 0x96D68
    .word gText_BlacksmithUpgrade_CannotChangeMind
    .incbin "baserom_us.gba", 0x96DE0, 0x96ECC - 0x96DE0
    .word gText_BlacksmithUpgrade_InsufficientExperience
    .incbin "baserom_us.gba", 0x96ED0, 0x96EFC - 0x96ED0
    .word gText_BlacksmithUpgrade_AlreadyUpgradedWithOre
    .incbin "baserom_us.gba", 0x96F00, 0x96F28 - 0x96F00
    .word gText_BlacksmithUpgrade_DowngradeConfirmation
    .incbin "baserom_us.gba", 0x96F2C, 0x971E0 - 0x96F2C
    .word gText_BlacksmithUpgrade_WorkOrderPrefix
    .word gText_BlacksmithUpgrade_WorkOrderGoldSuffix
    .word gText_BlacksmithUpgrade_WorkOrderDaysPrefix
    .word gText_BlacksmithUpgrade_WorkOrderDaysSuffix
    .word gText_BlacksmithUpgrade_WorkOrderConfirmation
    .incbin "baserom_us.gba", 0x971F4, 0x971F8 - 0x971F4
    .word gText_BlacksmithUpgrade_InsufficientGoldPageBreak
    .word gText_BlacksmithUpgrade_InsufficientGold
    .incbin "baserom_us.gba", 0x97200, 0x97264 - 0x97200
    .word gText_BlacksmithUpgrade_ResultYes
    .word gText_BlacksmithUpgrade_ResultNo
    .incbin "baserom_us.gba", 0x9726C, 0x97354 - 0x9726C
    .word gText_BlacksmithUpgrade_CannotChangeMind
    .incbin "baserom_us.gba", 0x97358, 0x97640 - 0x97358
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x97644, 0x976F8 - 0x97644
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x976FC, 0x97750 - 0x976FC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x97754, 0x97790 - 0x97754
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x97794, 0x977AC - 0x97794
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x977B0, 0x977C0 - 0x977B0
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x977C4, 0x977F4 - 0x977C4
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x977F8, 0x9780C - 0x977F8
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0x97810, 0x97828 - 0x97810
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9782C, 0x97958 - 0x9782C
    .word gText_GiftWrap_EmptyDescription
    .incbin "baserom_us.gba", 0x9795C, 0x97A10 - 0x9795C
    .word gText_GiftWrap_CannotWrap
    .incbin "baserom_us.gba", 0x97A14, 0x97A3C - 0x97A14
    .word gText_GiftWrap_Confirm
    .word gText_GiftWrap_Yes
    .word gText_GiftWrap_No
    .incbin "baserom_us.gba", 0x97A48, 0x97A74 - 0x97A48
    .word gText_GiftWrap_CannotWrap
    .incbin "baserom_us.gba", 0x97A78, 0x97ABC - 0x97A78
    .word gText_GiftWrap_Confirm
    .word gText_GiftWrap_Yes
    .word gText_GiftWrap_No
    .incbin "baserom_us.gba", 0x97AC8, 0x97AEC - 0x97AC8
    .word gText_GiftWrap_DogWarning
    .incbin "baserom_us.gba", 0x97AF0, 0x97B7C - 0x97AF0
    .word gText_GiftWrap_CannotWrap
    .incbin "baserom_us.gba", 0x97B80, 0x97BB0 - 0x97B80
    .word gText_GiftWrap_Confirm
    .word gText_GiftWrap_Yes
    .word gText_GiftWrap_No
    .incbin "baserom_us.gba", 0x97BBC, 0x97BE4 - 0x97BBC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x97BE8, 0x97C38 - 0x97BE8
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x97C3C, 0x97E7C - 0x97C3C
    .word gText_GiftWrap_Tools
    .word gText_GiftWrap_Items
    .incbin "baserom_us.gba", 0x97E84, 0x97F90 - 0x97E84
    .word gText_GiftWrap_Recommendation
    .incbin "baserom_us.gba", 0x97F94, 0x97FE0 - 0x97F94
    .word gText_GiftWrap_Complete
    .incbin "baserom_us.gba", 0x97FE4, 0x98000 - 0x97FE4
    .word gText_GiftWrap_SelectItem
    .incbin "baserom_us.gba", 0x98004, 0x9844C - 0x98004
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0x98454, 0x98458 - 0x98454
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0x9845C, 0x984CC - 0x9845C
    .word gText_LinkCommunication_QuitCommunication
    .incbin "baserom_us.gba", 0x984D0, 0x984E8 - 0x984D0
    .word gText_LinkCommunication_OtherPlayerCanceled
    .incbin "baserom_us.gba", 0x984EC, 0x9851C - 0x984EC
    .word gText_LinkCommunication_IncompatibleGameData
    .incbin "baserom_us.gba", 0x98520, 0x98570 - 0x98520
    .word gText_LinkCommunication_ExchangeRestriction
    .incbin "baserom_us.gba", 0x98574, 0x985C8 - 0x98574
    .word gText_LinkCommunication_ActionQuestion
    .word gText_LinkCommunication_Yes
    .word gText_LinkCommunication_No
    .incbin "baserom_us.gba", 0x985D4, 0x98630 - 0x985D4
    .word gText_LinkCommunication_Declined
    .incbin "baserom_us.gba", 0x98634, 0x987F4 - 0x98634
    .word gText_LinkCommunication_Complete
    .incbin "baserom_us.gba", 0x987F8, 0x98874 - 0x987F8
    .word gText_LinkCommunication_QuitCommunication
    .incbin "baserom_us.gba", 0x98878, 0x988A8 - 0x98878
    .word gText_LinkCommunication_QuitCommunication
    .incbin "baserom_us.gba", 0x988AC, 0x98A3C - 0x988AC
    .word gText_LinkCommunication_Yes
    .word gText_LinkCommunication_No
    .incbin "baserom_us.gba", 0x98A44, 0x98AB0 - 0x98A44
    .word gText_LinkCommunication_DataExchangeFailed
    .incbin "baserom_us.gba", 0x98AB4, 0x98AD8 - 0x98AB4
    .word gText_LinkCommunication_NowSendingData
    .incbin "baserom_us.gba", 0x98ADC, 0x98B18 - 0x98ADC
    .word gText_LinkCommunication_WaitingForOtherPlayer
    .incbin "baserom_us.gba", 0x98B1C, 0x98B64 - 0x98B1C
    .word gText_LinkCommunication_ProceedQuestion
    .word gText_LinkCommunication_Yes
    .word gText_LinkCommunication_No
    .incbin "baserom_us.gba", 0x98B70, 0x98BD8 - 0x98B70
    .word gText_LinkCommunication_CannotResendPreviousData
    .incbin "baserom_us.gba", 0x98BDC, 0x98C00 - 0x98BDC
    .word gText_LinkCommunication_TestingConnection
    .incbin "baserom_us.gba", 0x98C04, 0x98C28 - 0x98C04
    .word gText_LinkCommunication_SendingGameData
    .incbin "baserom_us.gba", 0x98C2C, 0x98C68 - 0x98C2C
    .word gText_LinkCommunication_Waiting
    .incbin "baserom_us.gba", 0x98C6C, 0x98CA8 - 0x98C6C
    .word gLinkWordProtocolFinished
    .incbin "baserom_us.gba", 0x98CAC, 0x98CFC - 0x98CAC
    .word gLinkWordProtocolConnect
    .incbin "baserom_us.gba", 0x98D00, 0x98E60 - 0x98D00
    .word gLinkWordProtocolRetry
    .incbin "baserom_us.gba", 0x98E64, 0x98E7C - 0x98E64
    .word gLinkWordProtocolFinished
    .incbin "baserom_us.gba", 0x98E80, 0x98E8C - 0x98E80
    .word gLinkWordProtocolMetadata
    .incbin "baserom_us.gba", 0x98E90, 0x98ECC - 0x98E90
    .word gLinkWordProtocolRetry
    .incbin "baserom_us.gba", 0x98ED0, 0x98EDC - 0x98ED0
    .word gLinkWordProtocolRecordCheck
    .incbin "baserom_us.gba", 0x98EE0, 0x98F50 - 0x98EE0
    .word gLinkWordProtocolRetry
    .incbin "baserom_us.gba", 0x98F54, 0x98F78 - 0x98F54
    .word gLinkWordProtocolConfirmation
    .incbin "baserom_us.gba", 0x98F7C, 0x98F84 - 0x98F7C
    .word gLinkWordProtocolDecision
    .incbin "baserom_us.gba", 0x98F88, 0x98F98 - 0x98F88
    .word gLinkWordProtocolFinished
    .incbin "baserom_us.gba", 0x98F9C, 0x98FC0 - 0x98F9C
    .word gLinkWordProtocolDecision
    .incbin "baserom_us.gba", 0x98FC4, 0x99028 - 0x98FC4
    .word gLinkWordProtocolRetry
    .incbin "baserom_us.gba", 0x9902C, 0x99044 - 0x9902C
    .word gLinkWordProtocolFinished
    .incbin "baserom_us.gba", 0x99048, 0x99058 - 0x99048
    .word gLinkWordProtocolFinished
    .incbin "baserom_us.gba", 0x9905C, 0x99074 - 0x9905C
    .word gLinkWordProtocolFinished
    .incbin "baserom_us.gba", 0x99078, 0x99084 - 0x99078
    .word gLinkWordProtocolPayload
    .incbin "baserom_us.gba", 0x99088, 0x990D4 - 0x99088
    .word gLinkWordProtocolRetry
    .incbin "baserom_us.gba", 0x990D8, 0x990E4 - 0x990D8
    .word gLinkWordProtocolFinished
    .incbin "baserom_us.gba", 0x990E8, 0x99118 - 0x990E8
    .word gLinkWordProtocolConnect
    .incbin "baserom_us.gba", 0x9911C, 0x99128 - 0x9911C
    .word gLinkWordProtocolFinished
    .incbin "baserom_us.gba", 0x9912C, 0x99144 - 0x9912C
    .word gLinkBlockProtocolFinished
    .incbin "baserom_us.gba", 0x99148, 0x99198 - 0x99148
    .word gLinkBlockProtocolConnect
    .incbin "baserom_us.gba", 0x9919C, 0x992FC - 0x9919C
    .word gLinkBlockProtocolRetry
    .incbin "baserom_us.gba", 0x99300, 0x99318 - 0x99300
    .word gLinkBlockProtocolFinished
    .incbin "baserom_us.gba", 0x9931C, 0x99328 - 0x9931C
    .word gLinkBlockProtocolMetadata
    .incbin "baserom_us.gba", 0x9932C, 0x99374 - 0x9932C
    .word gLinkBlockProtocolRetry
    .incbin "baserom_us.gba", 0x99378, 0x99384 - 0x99378
    .word gLinkBlockProtocolRecordCheck
    .incbin "baserom_us.gba", 0x99388, 0x993F0 - 0x99388
    .word gLinkBlockProtocolRetry
    .incbin "baserom_us.gba", 0x993F4, 0x99418 - 0x993F4
    .word gLinkBlockProtocolConfirmation
    .incbin "baserom_us.gba", 0x9941C, 0x99424 - 0x9941C
    .word gLinkBlockProtocolDecision
    .incbin "baserom_us.gba", 0x99428, 0x99438 - 0x99428
    .word gLinkBlockProtocolFinished
    .incbin "baserom_us.gba", 0x9943C, 0x99460 - 0x9943C
    .word gLinkBlockProtocolDecision
    .incbin "baserom_us.gba", 0x99464, 0x994C8 - 0x99464
    .word gLinkBlockProtocolRetry
    .incbin "baserom_us.gba", 0x994CC, 0x994E4 - 0x994CC
    .word gLinkBlockProtocolFinished
    .incbin "baserom_us.gba", 0x994E8, 0x994F8 - 0x994E8
    .word gLinkBlockProtocolFinished
    .incbin "baserom_us.gba", 0x994FC, 0x99514 - 0x994FC
    .word gLinkBlockProtocolFinished
    .incbin "baserom_us.gba", 0x99518, 0x99524 - 0x99518
    .word gLinkBlockProtocolPayload
    .incbin "baserom_us.gba", 0x99528, 0x99574 - 0x99528
    .word gLinkBlockProtocolRetry
    .incbin "baserom_us.gba", 0x99578, 0x99584 - 0x99578
    .word gLinkBlockProtocolFinished
    .incbin "baserom_us.gba", 0x99588, 0x995B8 - 0x99588
    .word gLinkBlockProtocolConnect
    .incbin "baserom_us.gba", 0x995BC, 0x995C8 - 0x995BC
    .word gLinkBlockProtocolFinished
    .incbin "baserom_us.gba", 0x995CC, 0x997C8 - 0x995CC
    .word gLinkCommunicationGameCodeBFG
    .incbin "baserom_us.gba", 0x997CC, 0x997D4 - 0x997CC
    .word gLinkCommunicationGameCodeG4G
    .incbin "baserom_us.gba", 0x997D8, 0x998B8 - 0x997D8
    .word gLinkCommunicationCharacterCodeTable
    .incbin "baserom_us.gba", 0x998BC, 0x99924 - 0x998BC
    .word gLinkCommunicationCharacterCodeTable
    .global WriteSprites__21WorldSpriteDrawBufferR25HardwareSpriteBufferState
    .thumb_func
WriteSprites__21WorldSpriteDrawBufferR25HardwareSpriteBufferState:
    .incbin "baserom_us.gba", 0x99928, 0x99D8C - 0x99928
    .word gUiNavigationArrowArchive
    .word gUiHandCursorArchive
    .word gMenuSelectionHighlightArchive
    .word gCookingSeasoningMarkArchive
    .incbin "baserom_us.gba", 0x99D9C, 0x9A978 - 0x99D9C
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9A97C, 0x9AABC - 0x9A97C
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9AAC0, 0x9ABE4 - 0x9AAC0
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9ABE8, 0x9AE6C - 0x9ABE8
    .word gMenuGridPositions
    .incbin "baserom_us.gba", 0x9AE70, 0x9AE94 - 0x9AE70
    .word gText_Cooking_SeasoningSet
    .incbin "baserom_us.gba", 0x9AE98, 0x9AEE8 - 0x9AE98
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9AEEC, 0x9AF90 - 0x9AEEC
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9AF94, 0x9B0E0 - 0x9AF94
    .word gText_Cooking_CompleteUtensilSelection
    .incbin "baserom_us.gba", 0x9B0E4, 0x9B128 - 0x9B0E4
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9B12C, 0x9B580 - 0x9B12C
    .word gMenuGridPositions
    .incbin "baserom_us.gba", 0x9B584, 0x9B5F8 - 0x9B584
    .word gText_Cooking_WrappedGiftDescription
    .incbin "baserom_us.gba", 0x9B5FC, 0x9B698 - 0x9B5FC
    .word gText_Cooking_WrappedGiftDescription_2
    .incbin "baserom_us.gba", 0x9B69C, 0x9B760 - 0x9B69C
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9B764, 0x9B7E8 - 0x9B764
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9B7EC, 0x9B844 - 0x9B7EC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9B848, 0x9B898 - 0x9B848
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9B89C, 0x9B8D4 - 0x9B89C
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9B8D8, 0x9B9B8 - 0x9B8D8
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9B9BC, 0x9BB60 - 0x9B9BC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9BB64, 0x9BCA0 - 0x9BB64
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0x9BCA4, 0x9C338 - 0x9BCA4
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9C33C, 0x9C470 - 0x9C33C
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9C474, 0x9C704 - 0x9C474
    .word gCookingRecipeInventoryMaskEntries
    .incbin "baserom_us.gba", 0x9C708, 0x9CBA8 - 0x9C708
    .word gText_Cooking_Recipe_PageBreak
    .incbin "baserom_us.gba", 0x9CBAC, 0x9CD90 - 0x9CBAC
    .word gText_Cooking_FollowRecipe
    .word gText_Cooking_ImproviseRecipe
    .word gText_Cooking_MakeAnotherRecipe
    .incbin "baserom_us.gba", 0x9CD9C, 0x9CDB8 - 0x9CD9C
    .word gText_Cooking_NotEnoughIngredients
    .word gText_Cooking_ImproviseRecipe
    .word gText_Cooking_MakeAnotherRecipe
    .incbin "baserom_us.gba", 0x9CDC4, 0x9CDE4 - 0x9CDC4
    .word gText_Cooking_UseTheseIngredients
    .word gText_Cooking_RestartIngredients
    .word gText_Cooking_RestartUtensils
    .incbin "baserom_us.gba", 0x9CDF0, 0x9CE08 - 0x9CDF0
    .word gText_Cooking_ResultFailure
    .incbin "baserom_us.gba", 0x9CE0C, 0x9CE14 - 0x9CE0C
    .word gText_Cooking_ResultSuccessNewRecipe
    .incbin "baserom_us.gba", 0x9CE18, 0x9CE2C - 0x9CE18
    .word gText_Cooking_ResultSuccess
    .incbin "baserom_us.gba", 0x9CE30, 0x9CE60 - 0x9CE30
    .word gText_Cooking_ResultSuccess
    .incbin "baserom_us.gba", 0x9CE64, 0x9CE8C - 0x9CE64
    .word gText_Cooking_ResultComparison
    .incbin "baserom_us.gba", 0x9CE90, 0x9CEB4 - 0x9CE90
    .word gText_Cooking_Recipe_MakeThis
    .word gText_Cooking_Recipe_LeaveAsIs
    .word gText_Cooking_Recipe_ViewCurrent
    .incbin "baserom_us.gba", 0x9CEC0, 0x9CEE8 - 0x9CEC0
    .word gText_Cooking_Recipe_MakeThis
    .word gText_Cooking_Recipe_LeaveAsIs
    .word gText_Cooking_Recipe_ViewCurrent
    .incbin "baserom_us.gba", 0x9CEF4, 0x9CF1C - 0x9CEF4
    .word gText_Cooking_Recipe_IngredientsRequired
    .incbin "baserom_us.gba", 0x9CF20, 0x9D2C0 - 0x9CF20
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0x9D2C8, 0x9D2CC - 0x9D2C8
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0x9D2D0, 0x9D2E4 - 0x9D2D0
    .word gUiNumberGlyphTiles
    .incbin "baserom_us.gba", 0x9D2E8, 0x9D2F0 - 0x9D2E8
    .word gText_Cooking_Recipe_ListTitle
    .incbin "baserom_us.gba", 0x9D2F4, 0x9DAC4 - 0x9D2F4
    .word gText_Cooking_Recipe_Utensils
    .word gCookingRecipeUtensilIconIds
    .word gCommonIndexedResourceArchive
    .word gText_Cooking_Recipe_Ingredients
    .incbin "baserom_us.gba", 0x9DAD4, 0x9DB48 - 0x9DAD4
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9DB4C, 0x9DEF4 - 0x9DB4C
    .word gText_Cooking_Recipe_Utensils
    .word gCookingRecipeUtensilIconIds
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0x9DF00, 0x9DF08 - 0x9DF00
    .word gText_Cooking_Recipe_SelectionNames
    .incbin "baserom_us.gba", 0x9DF0C, 0x9E448 - 0x9DF0C
    .word gMenuGridPositions
    .incbin "baserom_us.gba", 0x9E44C, 0x9E658 - 0x9E44C
    .word gText_Cooking_Recipe_Ingredients
    .incbin "baserom_us.gba", 0x9E65C, 0x9E9AC - 0x9E65C
    .word gCommonIndexedResourceArchive
    .word gText_Cooking_Recipe_Empty
    .word gUiNumberGlyphTiles
    .incbin "baserom_us.gba", 0x9E9B8, 0x9E9C0 - 0x9E9B8
    .word gText_Cooking_Recipe_StorageFridge
    .incbin "baserom_us.gba", 0x9E9C4, 0x9E9D8 - 0x9E9C4
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0x9E9DC, 0x9EFFC - 0x9E9DC
    .word gMenuGridPositions
    .incbin "baserom_us.gba", 0x9F000, 0x9F530 - 0x9F000
    .word gCookingRecipeDefinitions
    .incbin "baserom_us.gba", 0x9F534, 0x9F7C4 - 0x9F534
    .global __22CookingRecipeInventory
    .thumb_func
__22CookingRecipeInventory:
    .incbin "baserom_us.gba", 0x9F7C4, 0x9F84C - 0x9F7C4
    .word gCookingRecipeDefinitions
    .incbin "baserom_us.gba", 0x9F850, 0x9FA10 - 0x9F850
    .global CountLearnedFoodRecipes__C22CookingRecipeInventory
    .thumb_func
CountLearnedFoodRecipes__C22CookingRecipeInventory:
    .incbin "baserom_us.gba", 0x9FA10, 0x9FA44 - 0x9FA10
    .global GetLearnedFoodRecipe__C22CookingRecipeInventoryUi
    .thumb_func
GetLearnedFoodRecipe__C22CookingRecipeInventoryUi:
    .incbin "baserom_us.gba", 0x9FA44, 0x9FAE4 - 0x9FA44
    .global InitializeMoneyAccount
    .thumb_func
InitializeMoneyAccount:
    .incbin "baserom_us.gba", 0x9FAE4, 0x9FB34 - 0x9FAE4
    .global AddMoneyToAccount
    .thumb_func
AddMoneyToAccount:
    .incbin "baserom_us.gba", 0x9FB34, 0x9FD14 - 0x9FB34
    .global StartMoneyAccountDay
    .thumb_func
StartMoneyAccountDay:
    .incbin "baserom_us.gba", 0x9FD14, 0x9FDD8 - 0x9FD14
    .global StartMoneyAccountSeason
    .thumb_func
StartMoneyAccountSeason:
    .incbin "baserom_us.gba", 0x9FDD8, 0xA0080 - 0x9FDD8
    .global GetLocation__C5Actor
    .thumb_func
GetLocation__C5Actor:
    .incbin "baserom_us.gba", 0xA0080, 0xA0090 - 0xA0080
    .global SetLocation__5ActorRC13ActorLocation
    .thumb_func
SetLocation__5ActorRC13ActorLocation:
    .incbin "baserom_us.gba", 0xA0090, 0xA0160 - 0xA0090
    .global GetName__C6Animal
    .thumb_func
GetName__C6Animal:
    .incbin "baserom_us.gba", 0xA0160, 0xA0178 - 0xA0160
    .word gText_Animal_Unnamed
    .incbin "baserom_us.gba", 0xA017C, 0xA018C - 0xA017C
    .global GetAge__C6Animal
    .thumb_func
GetAge__C6Animal:
    .incbin "baserom_us.gba", 0xA018C, 0xA0194 - 0xA018C
    .global GetAffection__C6Animal
    .thumb_func
GetAffection__C6Animal:
    .incbin "baserom_us.gba", 0xA0194, 0xA019C - 0xA0194
    .global HasBeenBrushedToday__C6Animal
    .thumb_func
HasBeenBrushedToday__C6Animal:
    .incbin "baserom_us.gba", 0xA019C, 0xA01E4 - 0xA019C
    .global SetBrushed__6Animal
    .thumb_func
SetBrushed__6Animal:
    .incbin "baserom_us.gba", 0xA01E4, 0xA0214 - 0xA01E4
    .global AddAffection__6Animali
    .thumb_func
AddAffection__6Animali:
    .incbin "baserom_us.gba", 0xA0214, 0xA0248 - 0xA0214
    .global SubtractAffection__6Animali
    .thumb_func
SubtractAffection__6Animali:
    .incbin "baserom_us.gba", 0xA0248, 0xA02E0 - 0xA0248
    .global GetAdequacy__C3Pet
    .thumb_func
GetAdequacy__C3Pet:
    .incbin "baserom_us.gba", 0xA02E0, 0xA031C - 0xA02E0
    .global SetHasPlayedToday__3Pet
    .thumb_func
SetHasPlayedToday__3Pet:
    .incbin "baserom_us.gba", 0xA031C, 0xA0328 - 0xA031C
    .global SetHasTalkedToday__3Pet
    .thumb_func
SetHasTalkedToday__3Pet:
    .incbin "baserom_us.gba", 0xA0328, 0xA0468 - 0xA0328
    .global HasBeenFed__C9Livestock
    .thumb_func
HasBeenFed__C9Livestock:
    .incbin "baserom_us.gba", 0xA0468, 0xA0470 - 0xA0468
    .global IsUnhappy__C9Livestock
    .thumb_func
IsUnhappy__C9Livestock:
    .incbin "baserom_us.gba", 0xA0470, 0xA0478 - 0xA0470
    .global IsSick__C9Livestock
    .thumb_func
IsSick__C9Livestock:
    .incbin "baserom_us.gba", 0xA0478, 0xA0480 - 0xA0478
    .global GetLifeState__C9Livestock
    .thumb_func
GetLifeState__C9Livestock:
    .incbin "baserom_us.gba", 0xA0480, 0xA0488 - 0xA0480
    .global GetCurrentOutdoorMinutes__C9Livestock
    .thumb_func
GetCurrentOutdoorMinutes__C9Livestock:
    .incbin "baserom_us.gba", 0xA0488, 0xA04E8 - 0xA0488
    .global AddOutdoorMinutes__9LivestockUi
    .thumb_func
AddOutdoorMinutes__9LivestockUi:
    .incbin "baserom_us.gba", 0xA04E8, 0xA0574 - 0xA04E8
    .global ResetCurrentOutdoorMinutes__9Livestock
    .thumb_func
ResetCurrentOutdoorMinutes__9Livestock:
    .incbin "baserom_us.gba", 0xA0574, 0xA0590 - 0xA0574
    .global ResetSick__9Livestock
    .thumb_func
ResetSick__9Livestock:
    .incbin "baserom_us.gba", 0xA0590, 0xA05A4 - 0xA0590
    .global SetUnhappy__9Livestock
    .thumb_func
SetUnhappy__9Livestock:
    .incbin "baserom_us.gba", 0xA05A4, 0xA05B0 - 0xA05A4
    .global ResetUnhappy__9Livestock
    .thumb_func
ResetUnhappy__9Livestock:
    .incbin "baserom_us.gba", 0xA05B0, 0xA081C - 0xA05B0
    .global IsPregnant__C10BarnAnimal
    .thumb_func
IsPregnant__C10BarnAnimal:
    .incbin "baserom_us.gba", 0xA081C, 0xA0828 - 0xA081C
    .global GetDaysPregnant__C10BarnAnimal
    .thumb_func
GetDaysPregnant__C10BarnAnimal:
    .incbin "baserom_us.gba", 0xA0828, 0xA0840 - 0xA0828
    .global GetDaysPregnantHealthy__C10BarnAnimal
    .thumb_func
GetDaysPregnantHealthy__C10BarnAnimal:
    .incbin "baserom_us.gba", 0xA0840, 0xA085C - 0xA0840
    .global SetFed__10BarnAnimal
    .thumb_func
SetFed__10BarnAnimal:
    .incbin "baserom_us.gba", 0xA085C, 0xA0868 - 0xA085C
    .global StartPregnancy__10BarnAnimal
    .thumb_func
StartPregnancy__10BarnAnimal:
    .incbin "baserom_us.gba", 0xA0868, 0xA0888 - 0xA0868
    .global ResetPregnancy__10BarnAnimal
    .thumb_func
ResetPregnancy__10BarnAnimal:
    .incbin "baserom_us.gba", 0xA0888, 0xA08AC - 0xA0888
    .global SetMovementState__10BarnAnimalPC23BarnAnimalMovementState
    .thumb_func
SetMovementState__10BarnAnimalPC23BarnAnimalMovementState:
    .incbin "baserom_us.gba", 0xA08AC, 0xA08B8 - 0xA08AC
    .global SetReaction__10BarnAnimalPC21AnimalReactionPayload
    .thumb_func
SetReaction__10BarnAnimalPC21AnimalReactionPayload:
    .incbin "baserom_us.gba", 0xA08B8, 0xA08C4 - 0xA08B8
    .global SetApproachState__10BarnAnimalPC21AnimalApproachPayload
    .thumb_func
SetApproachState__10BarnAnimalPC21AnimalApproachPayload:
    .incbin "baserom_us.gba", 0xA08C4, 0xA08D4 - 0xA08C4
    .global SetPushedState__10BarnAnimalPC15UnkBarnAnimal2C
    .thumb_func
SetPushedState__10BarnAnimalPC15UnkBarnAnimal2C:
    .incbin "baserom_us.gba", 0xA08D4, 0xA0940 - 0xA08D4
    .global __3DogPCc
    .thumb_func
__3DogPCc:
    .incbin "baserom_us.gba", 0xA0940, 0xA0AA0 - 0xA0940
    .global GetGrowthStage__C3Dog
    .thumb_func
GetGrowthStage__C3Dog:
    .incbin "baserom_us.gba", 0xA0AA0, 0xA0AB4 - 0xA0AA0
    .global SetMovementState__3DogPC16DogMovementState
    .thumb_func
SetMovementState__3DogPC16DogMovementState:
    .incbin "baserom_us.gba", 0xA0AB4, 0xA0AC0 - 0xA0AB4
    .global SetApproachState__3DogPC21AnimalApproachPayload
    .thumb_func
SetApproachState__3DogPC21AnimalApproachPayload:
    .incbin "baserom_us.gba", 0xA0AC0, 0xA0AD0 - 0xA0AC0
    .global SetReaction__3DogPC21AnimalReactionPayload
    .thumb_func
SetReaction__3DogPC21AnimalReactionPayload:
    .incbin "baserom_us.gba", 0xA0AD0, 0xA0ADC - 0xA0AD0
    .global SetBallChaseState__3DogPC21AnimalApproachPayload
    .thumb_func
SetBallChaseState__3DogPC21AnimalApproachPayload:
    .incbin "baserom_us.gba", 0xA0ADC, 0xA0AEC - 0xA0ADC
    .global SetBallPickupState__3DogPC18DogBallPickupState
    .thumb_func
SetBallPickupState__3DogPC18DogBallPickupState:
    .incbin "baserom_us.gba", 0xA0AEC, 0xA0AF8 - 0xA0AEC
    .global SetBallReturnState__3DogPC21AnimalApproachPayload
    .thumb_func
SetBallReturnState__3DogPC21AnimalApproachPayload:
    .incbin "baserom_us.gba", 0xA0AF8, 0xA0B08 - 0xA0AF8
    .global SetAttackState__3DogPC14DogAttackState
    .thumb_func
SetAttackState__3DogPC14DogAttackState:
    .incbin "baserom_us.gba", 0xA0B08, 0xA0B14 - 0xA0B08
    .global DayUpdate__3Dog
    .thumb_func
DayUpdate__3Dog:
    .incbin "baserom_us.gba", 0xA0B14, 0xA0B5C - 0xA0B14
    .global __5HorseRC13ActorLocationUi
    .thumb_func
__5HorseRC13ActorLocationUi:
    .incbin "baserom_us.gba", 0xA0B5C, 0xA0B7C - 0xA0B5C
    .global GetGrowthStage__C5Horse
    .thumb_func
GetGrowthStage__C5Horse:
    .incbin "baserom_us.gba", 0xA0B7C, 0xA0B90 - 0xA0B7C
    .global SetMovementState__5HorsePC18HorseMovementState
    .thumb_func
SetMovementState__5HorsePC18HorseMovementState:
    .incbin "baserom_us.gba", 0xA0B90, 0xA0B9C - 0xA0B90
    .global SetApproachState__5HorsePC21AnimalApproachPayload
    .thumb_func
SetApproachState__5HorsePC21AnimalApproachPayload:
    .incbin "baserom_us.gba", 0xA0B9C, 0xA0BAC - 0xA0B9C
    .global SetPushedState__5HorsePC15UnkBarnAnimal2C
    .thumb_func
SetPushedState__5HorsePC15UnkBarnAnimal2C:
    .incbin "baserom_us.gba", 0xA0BAC, 0xA0BB4 - 0xA0BAC
    .global DayUpdate__5Horse
    .thumb_func
DayUpdate__5Horse:
    .incbin "baserom_us.gba", 0xA0BB4, 0xA0BF8 - 0xA0BB4
    .global __7ChickenRC13ActorLocationUiUi
    .thumb_func
__7ChickenRC13ActorLocationUiUi:
    .incbin "baserom_us.gba", 0xA0BF8, 0xA0C18 - 0xA0BF8
    .global GetGrowthStage__C7Chicken
    .thumb_func
GetGrowthStage__C7Chicken:
    .incbin "baserom_us.gba", 0xA0C18, 0xA0C2C - 0xA0C18
    .global method_0809BCC0__C7Chicken
    .thumb_func
method_0809BCC0__C7Chicken:
    .incbin "baserom_us.gba", 0xA0C2C, 0xA0C5C - 0xA0C2C
    .global SetFed__7Chicken
    .thumb_func
SetFed__7Chicken:
    .incbin "baserom_us.gba", 0xA0C5C, 0xA0C68 - 0xA0C5C
    .global ConsumeProduct__7Chicken
    .thumb_func
ConsumeProduct__7Chicken:
    .incbin "baserom_us.gba", 0xA0C68, 0xA0C8C - 0xA0C68
    .global SetMovementState__7ChickenPC20ChickenMovementState
    .thumb_func
SetMovementState__7ChickenPC20ChickenMovementState:
    .incbin "baserom_us.gba", 0xA0C8C, 0xA0C98 - 0xA0C8C
    .global SetReaction__7ChickenPC21AnimalReactionPayload
    .thumb_func
SetReaction__7ChickenPC21AnimalReactionPayload:
    .incbin "baserom_us.gba", 0xA0C98, 0xA0CA4 - 0xA0C98
    .global DayUpdate__7Chicken
    .thumb_func
DayUpdate__7Chicken:
    .incbin "baserom_us.gba", 0xA0CA4, 0xA0CB0 - 0xA0CA4
    .word gChickenDayUpdateInfo
    .incbin "baserom_us.gba", 0xA0CB4, 0xA0CDC - 0xA0CB4
    .global __3CowRC13ActorLocationUiUi
    .thumb_func
__3CowRC13ActorLocationUiUi:
    .incbin "baserom_us.gba", 0xA0CDC, 0xA0CFC - 0xA0CDC
    .global GetGrowthStage__C3Cow
    .thumb_func
GetGrowthStage__C3Cow:
    .incbin "baserom_us.gba", 0xA0CFC, 0xA0D2C - 0xA0CFC
    .global CanBeMilked__C3Cow
    .thumb_func
CanBeMilked__C3Cow:
    .incbin "baserom_us.gba", 0xA0D2C, 0xA0D74 - 0xA0D2C
    .global CanBeMadePregnant__C3Cow
    .thumb_func
CanBeMadePregnant__C3Cow:
    .incbin "baserom_us.gba", 0xA0D74, 0xA0DB0 - 0xA0D74
    .global ConsumeProduct__3Cow
    .thumb_func
ConsumeProduct__3Cow:
    .incbin "baserom_us.gba", 0xA0DB0, 0xA0DE0 - 0xA0DB0
    .global DayUpdate__3Cow
    .thumb_func
DayUpdate__3Cow:
    .incbin "baserom_us.gba", 0xA0DE0, 0xA0DFC - 0xA0DE0
    .word gCowDayUpdateInfo
    .incbin "baserom_us.gba", 0xA0E00, 0xA0E28 - 0xA0E00
    .global __5SheepRC13ActorLocationUiUi
    .thumb_func
__5SheepRC13ActorLocationUiUi:
    .incbin "baserom_us.gba", 0xA0E28, 0xA0E48 - 0xA0E28
    .global GetGrowthStage__C5Sheep
    .thumb_func
GetGrowthStage__C5Sheep:
    .incbin "baserom_us.gba", 0xA0E48, 0xA0E6C - 0xA0E48
    .global IsSheared__C5Sheep
    .thumb_func
IsSheared__C5Sheep:
    .incbin "baserom_us.gba", 0xA0E6C, 0xA0E84 - 0xA0E6C
    .global CanBeSheared__C5Sheep
    .thumb_func
CanBeSheared__C5Sheep:
    .incbin "baserom_us.gba", 0xA0E84, 0xA0EB4 - 0xA0E84
    .global CanBeMadePregnant__C5Sheep
    .thumb_func
CanBeMadePregnant__C5Sheep:
    .incbin "baserom_us.gba", 0xA0EB4, 0xA0EF0 - 0xA0EB4
    .global ConsumeProduct__5Sheep
    .thumb_func
ConsumeProduct__5Sheep:
    .incbin "baserom_us.gba", 0xA0EF0, 0xA0F20 - 0xA0EF0
    .global DayUpdate__5Sheep
    .thumb_func
DayUpdate__5Sheep:
    .incbin "baserom_us.gba", 0xA0F20, 0xA0F50 - 0xA0F20
    .word gSheepDayUpdateInfo
    .global __18WildDogRuntimeData
    .thumb_func
__18WildDogRuntimeData:
    .incbin "baserom_us.gba", 0xA0F54, 0xA1044 - 0xA0F54
    .global ResetWildDogRuntimeState
    .thumb_func
ResetWildDogRuntimeState:
    .incbin "baserom_us.gba", 0xA1044, 0xA10B4 - 0xA1044
    .global __15CursedToolState
    .thumb_func
__15CursedToolState:
    .incbin "baserom_us.gba", 0xA10B4, 0xA1378 - 0xA10B4
    .word gCursedToolProgressLimits
    .incbin "baserom_us.gba", 0xA137C, 0xA1454 - 0xA137C
    .global __13MapPatchFlags
    .thumb_func
__13MapPatchFlags:
    .incbin "baserom_us.gba", 0xA1454, 0xA14BC - 0xA1454
    .word gMapDoorPatches
    .word gHotSpringEntranceDoorWinterOpenPatch
    .incbin "baserom_us.gba", 0xA14C4, 0xA14E0 - 0xA14C4
    .word gMapDoorPatches
    .incbin "baserom_us.gba", 0xA14E4, 0xA14F8 - 0xA14E4
    .word gMapDoorPatches
    .word gHotSpringEntranceDoorWinterClosedPatch
    .incbin "baserom_us.gba", 0xA1500, 0xA1520 - 0xA1500
    .word gMapDoorPatches
    .global Set__13MapPatchFlagsUi
    .thumb_func
Set__13MapPatchFlagsUi:
    .incbin "baserom_us.gba", 0xA1524, 0xA1540 - 0xA1524
    .global Clear__13MapPatchFlagsUi
    .thumb_func
Clear__13MapPatchFlagsUi:
    .incbin "baserom_us.gba", 0xA1540, 0xA1564 - 0xA1540
    .global HasRegisteredEvents__C14GameEventState
    .thumb_func
HasRegisteredEvents__C14GameEventState:
    .incbin "baserom_us.gba", 0xA1564, 0xA1604 - 0xA1564
    .global IsActiveRomanceEvent__C14GameEventStateUs
    .thumb_func
IsActiveRomanceEvent__C14GameEventStateUs:
    .incbin "baserom_us.gba", 0xA1604, 0xA162C - 0xA1604
    .global __14GameEventState
    .thumb_func
__14GameEventState:
    .incbin "baserom_us.gba", 0xA162C, 0xA1EFC - 0xA162C
    .global __14FishingRecords
    .thumb_func
__14FishingRecords:
    .incbin "baserom_us.gba", 0xA1EFC, 0xA2010 - 0xA1EFC
    .word gFishingRecordNames
    .global __14MineFloorState
    .thumb_func
__14MineFloorState:
    .incbin "baserom_us.gba", 0xA2014, 0xA20BC - 0xA2014
    .global GenerateLayout__14MineFloorStateiUiPC17MineFloorPositionUi
    .thumb_func
GenerateLayout__14MineFloorStateiUiPC17MineFloorPositionUi:
    .incbin "baserom_us.gba", 0xA20BC, 0xA23F0 - 0xA20BC
    .word gSpringMineBuriedItemWeights
    .word gSpringMineBuriedItemCodes
    .incbin "baserom_us.gba", 0xA23F8, 0xA24F0 - 0xA23F8
    .word gSpringMineRockItemCodes
    .incbin "baserom_us.gba", 0xA24F4, 0xA259C - 0xA24F4
    .word gSpringMineRockItemWeights
    .incbin "baserom_us.gba", 0xA25A0, 0xA2780 - 0xA25A0
    .word gLakeMineBuriedItemWeights
    .word gLakeMineBuriedItemCodes
    .incbin "baserom_us.gba", 0xA2788, 0xA2880 - 0xA2788
    .word gLakeMineRockItemCodes
    .incbin "baserom_us.gba", 0xA2884, 0xA2920 - 0xA2884
    .word gLakeMineRockItemWeights
    .incbin "baserom_us.gba", 0xA2924, 0xA2A28 - 0xA2924
    .global GetLayoutKind__C14MineFloorState
    .thumb_func
GetLayoutKind__C14MineFloorState:
    .incbin "baserom_us.gba", 0xA2A28, 0xA2A2C - 0xA2A28
    .global GetWidth__C14MineFloorState
    .thumb_func
GetWidth__C14MineFloorState:
    .incbin "baserom_us.gba", 0xA2A2C, 0xA2A40 - 0xA2A2C
    .global GetHeight__C14MineFloorState
    .thumb_func
GetHeight__C14MineFloorState:
    .incbin "baserom_us.gba", 0xA2A40, 0xA2A5C - 0xA2A40
    .global GetCellType__C14MineFloorStateUiUi
    .thumb_func
GetCellType__C14MineFloorStateUiUi:
    .incbin "baserom_us.gba", 0xA2A5C, 0xA2A70 - 0xA2A5C
    .global DigSoil__14MineFloorStateUiUiR18GameStateSaveImage
    .thumb_func
DigSoil__14MineFloorStateUiUiR18GameStateSaveImage:
    .incbin "baserom_us.gba", 0xA2A70, 0xA2B3C - 0xA2A70
    .global BreakRock__14MineFloorStateUiUiR18GameStateSaveImage
    .thumb_func
BreakRock__14MineFloorStateUiUiR18GameStateSaveImage:
    .incbin "baserom_us.gba", 0xA2B3C, 0xA3240 - 0xA2B3C
    .global GetCellTilemap__C14MineFloorStateUiUi
    .thumb_func
GetCellTilemap__C14MineFloorStateUiUi:
    .incbin "baserom_us.gba", 0xA3240, 0xA3280 - 0xA3240
    .word gMineFloorSoilTilemap
    .incbin "baserom_us.gba", 0xA3284, 0xA3288 - 0xA3284
    .word gMineFloorDugSoilTilemap
    .incbin "baserom_us.gba", 0xA328C, 0xA3290 - 0xA328C
    .word gMineFloorDownLadderTilemap
    .incbin "baserom_us.gba", 0xA3294, 0xA3298 - 0xA3294
    .word gMineFloorUpLadderTilemap
    .incbin "baserom_us.gba", 0xA329C, 0xA32A0 - 0xA329C
    .word gMineFloorRockTilemap
    .incbin "baserom_us.gba", 0xA32A4, 0xA33DC - 0xA32A4
    .word gLakeMineBuriedItemWeights
    .word gLakeMineBuriedItemCodes
    .word gLakeMineRockItemWeights
    .word gLakeMineRockItemCodes
    .incbin "baserom_us.gba", 0xA33EC, 0xA3458 - 0xA33EC
    .word gSpringMineBuriedItemWeights
    .word gSpringMineBuriedItemCodes
    .word gSpringMineRockItemWeights
    .word gSpringMineRockItemCodes
    .incbin "baserom_us.gba", 0xA3468, 0xA362C - 0xA3468
    .global GetLove__C8Bachelor
    .thumb_func
GetLove__C8Bachelor:
    .incbin "baserom_us.gba", 0xA362C, 0xA3640 - 0xA362C
    .global GetRivalEventCount__C8Bachelor
    .thumb_func
GetRivalEventCount__C8Bachelor:
    .incbin "baserom_us.gba", 0xA3640, 0xA3648 - 0xA3640
    .global GetDaysSinceRivalEvent__C8Bachelor
    .thumb_func
GetDaysSinceRivalEvent__C8Bachelor:
    .incbin "baserom_us.gba", 0xA3648, 0xA3A20 - 0xA3648
    .word gHarvestSpriteHutPositions
    .incbin "baserom_us.gba", 0xA3A24, 0xA3BFC - 0xA3A24
    .word gText_CharacterName_Empty
    .incbin "baserom_us.gba", 0xA3C00, 0xA3C5C - 0xA3C00
    .word gText_CharacterName_Empty
    .incbin "baserom_us.gba", 0xA3C60, 0xA3CFC - 0xA3C60
    .global GetConstruction__C4Gotz
    .thumb_func
GetConstruction__C4Gotz:
    .incbin "baserom_us.gba", 0xA3CFC, 0xA3D04 - 0xA3CFC
    .global IsConstructionComplete__C4Gotz
    .thumb_func
IsConstructionComplete__C4Gotz:
    .incbin "baserom_us.gba", 0xA3D04, 0xA3D68 - 0xA3D04
    .global FinishConstruction__4Gotz
    .thumb_func
FinishConstruction__4Gotz:
    .incbin "baserom_us.gba", 0xA3D68, 0xA3DDC - 0xA3D68
    .global UpdateConstructionWorksite__4Gotz
    .thumb_func
UpdateConstructionWorksite__4Gotz:
    .incbin "baserom_us.gba", 0xA3DDC, 0xA3E6C - 0xA3DDC
    .global GetOrder__C7Saibara
    .thumb_func
GetOrder__C7Saibara:
    .incbin "baserom_us.gba", 0xA3E6C, 0xA3E74 - 0xA3E6C
    .global IsOrderComplete__C7Saibara
    .thumb_func
IsOrderComplete__C7Saibara:
    .incbin "baserom_us.gba", 0xA3E74, 0xA407C - 0xA3E74
    .global __13NpcCollection
    .thumb_func
__13NpcCollection:
    .incbin "baserom_us.gba", 0xA407C, 0xA4F9C - 0xA407C
    .global GetCharacterName__C13NpcCollectionUi
    .thumb_func
GetCharacterName__C13NpcCollectionUi:
    .incbin "baserom_us.gba", 0xA4F9C, 0xA4FB0 - 0xA4F9C
    .word gText_CharacterName_Empty
    .incbin "baserom_us.gba", 0xA4FB4, 0xA4FD0 - 0xA4FB4
    .word gCharacterNameEntries
    .incbin "baserom_us.gba", 0xA4FD4, 0xA5138 - 0xA4FD4
    .word gCharacterNameEntries
    .incbin "baserom_us.gba", 0xA513C, 0xA518C - 0xA513C
    .word gCharacterNameEntries
    .incbin "baserom_us.gba", 0xA5190, 0xA5594 - 0xA5190
    .global GetPartnerCharacterId__C13NpcCollection
    .thumb_func
GetPartnerCharacterId__C13NpcCollection:
    .incbin "baserom_us.gba", 0xA5594, 0xA57A8 - 0xA5594
    .global CreateChild__13NpcCollectionRC8GameDate
    .thumb_func
CreateChild__13NpcCollectionRC8GameDate:
    .incbin "baserom_us.gba", 0xA57A8, 0xA5A38 - 0xA57A8
    .global GetBachelor__13NpcCollectionUi
    .thumb_func
GetBachelor__13NpcCollectionUi:
    .incbin "baserom_us.gba", 0xA5A38, 0xA5BD8 - 0xA5A38
    .global GetChild__13NpcCollection
    .thumb_func
GetChild__13NpcCollection:
    .incbin "baserom_us.gba", 0xA5BD8, 0xA5BF0 - 0xA5BD8
    .global RecordChurchVisit__13NpcCollection
    .thumb_func
RecordChurchVisit__13NpcCollection:
    .incbin "baserom_us.gba", 0xA5BF0, 0xA5CA8 - 0xA5BF0
    .global GetSouthTownNpcLocation1__13NpcCollectionUi
    .thumb_func
GetSouthTownNpcLocation1__13NpcCollectionUi:
    .incbin "baserom_us.gba", 0xA5CA8, 0xA5CC4 - 0xA5CA8
    .global GetSouthTownNpcLocation2__13NpcCollectionUi
    .thumb_func
GetSouthTownNpcLocation2__13NpcCollectionUi:
    .incbin "baserom_us.gba", 0xA5CC4, 0xA5CE0 - 0xA5CC4
    .global GetYodelRanchHouseNpcLocation__13NpcCollection
    .thumb_func
GetYodelRanchHouseNpcLocation__13NpcCollection:
    .incbin "baserom_us.gba", 0xA5CE0, 0xA5CE4 - 0xA5CE0
    .global GetInnSecondFloorNpcLocation__13NpcCollection
    .thumb_func
GetInnSecondFloorNpcLocation__13NpcCollection:
    .incbin "baserom_us.gba", 0xA5CE4, 0xA5CE8 - 0xA5CE4
    .global DayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm
    .thumb_func
DayUpdate__13NpcCollectionRC14GameStateClockRC14GameEventStateRC6FarmerRC4Farm:
    .incbin "baserom_us.gba", 0xA5CE8, 0xA6314 - 0xA5CE8
    .word gRickLoveThresholds
    .incbin "baserom_us.gba", 0xA6318, 0xA636C - 0xA6318
    .word gCliffLoveThresholds
    .incbin "baserom_us.gba", 0xA6370, 0xA63C4 - 0xA6370
    .word gKaiLoveThresholds
    .incbin "baserom_us.gba", 0xA63C8, 0xA6420 - 0xA63C8
    .word gDoctorLoveThresholds
    .incbin "baserom_us.gba", 0xA6424, 0xA6470 - 0xA6424
    .word gGrayLoveThresholds
    .incbin "baserom_us.gba", 0xA6474, 0xA64E4 - 0xA6474
    .word gUnk_BachelorLoveThresholds05
    .incbin "baserom_us.gba", 0xA64E8, 0xA665C - 0xA64E8
    .word gUnk_BachelorLoveThresholds05
    .incbin "baserom_us.gba", 0xA6660, 0xA6668 - 0xA6660
    .global GetWeddingDate__C13NpcCollection
    .thumb_func
GetWeddingDate__C13NpcCollection:
    .incbin "baserom_us.gba", 0xA6668, 0xA666C - 0xA6668
    .global ApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState
    .thumb_func
ApplyDroppedItemFriendshipPenalty__13NpcCollectionRC8LocationRC14GameEventState:
    .incbin "baserom_us.gba", 0xA666C, 0xA6C54 - 0xA666C
    .global __14FieldItemState
    .thumb_func
__14FieldItemState:
    .incbin "baserom_us.gba", 0xA6C54, 0xA6C58 - 0xA6C54
    .global Reset__14FieldItemState
    .thumb_func
Reset__14FieldItemState:
    .incbin "baserom_us.gba", 0xA6C58, 0xA6D44 - 0xA6C58
    .global PickUp__14FieldItemStateUiRC3Boxi
    .thumb_func
PickUp__14FieldItemStateUiRC3Boxi:
    .incbin "baserom_us.gba", 0xA6D44, 0xA6D94 - 0xA6D44
    .word gFieldItemRecords
    .incbin "baserom_us.gba", 0xA6D98, 0xA6EA0 - 0xA6D98
    .global ClearAvailability__14FieldItemStateUii
    .thumb_func
ClearAvailability__14FieldItemStateUii:
    .incbin "baserom_us.gba", 0xA6EA0, 0xA6EC8 - 0xA6EA0
    .global GetRecord__C14FieldItemStateUi
    .thumb_func
GetRecord__C14FieldItemStateUi:
    .incbin "baserom_us.gba", 0xA6EC8, 0xA6F00 - 0xA6EC8
    .word gFieldItemRecords
    .incbin "baserom_us.gba", 0xA6F04, 0xA6F2C - 0xA6F04
    .global Find__C14FieldItemStateUiRC3Boxi
    .thumb_func
Find__C14FieldItemStateUiRC3Boxi:
    .incbin "baserom_us.gba", 0xA6F2C, 0xA70AC - 0xA6F2C
    .word gFieldItemRecords
    .incbin "baserom_us.gba", 0xA70B0, 0xA70E0 - 0xA70B0
    .global IsAvailable__C14FieldItemStateUii
    .thumb_func
IsAvailable__C14FieldItemStateUii:
    .incbin "baserom_us.gba", 0xA70E0, 0xA7100 - 0xA70E0
    .global GetResourceValue__C14FieldItemStateUi
    .thumb_func
GetResourceValue__C14FieldItemStateUi:
    .incbin "baserom_us.gba", 0xA7100, 0xA71D0 - 0xA7100
    .global DecreaseResourceValue__14FieldItemStateUii
    .thumb_func
DecreaseResourceValue__14FieldItemStateUii:
    .incbin "baserom_us.gba", 0xA71D0, 0xA766C - 0xA71D0
    .word gCalendarUiIndexedResourceArchive
    .word gCalendarMarkerIndexedResourceArchive
    .word gUiHandCursorArchive
    .incbin "baserom_us.gba", 0xA7678, 0xA7C84 - 0xA7678
    .word gText_Calendar_Festival_NewYearFestival
    .incbin "baserom_us.gba", 0xA7C88, 0xA7C90 - 0xA7C88
    .word gText_Calendar_Festival_SpringThanksgiving
    .incbin "baserom_us.gba", 0xA7C94, 0xA7C9C - 0xA7C94
    .word gText_Calendar_Festival_SpringHorseRace
    .incbin "baserom_us.gba", 0xA7CA0, 0xA7CA8 - 0xA7CA0
    .word gText_Calendar_Festival_CookingFestival
    .incbin "baserom_us.gba", 0xA7CAC, 0xA7CB4 - 0xA7CAC
    .word gText_Calendar_Festival_BeachDay
    .incbin "baserom_us.gba", 0xA7CB8, 0xA7CC0 - 0xA7CB8
    .word gText_Calendar_Festival_ChickenFestival
    .incbin "baserom_us.gba", 0xA7CC4, 0xA7CCC - 0xA7CC4
    .word gText_Calendar_Festival_CowFestival
    .incbin "baserom_us.gba", 0xA7CD0, 0xA7CD8 - 0xA7CD0
    .word gText_Calendar_Festival_FireworksFestival
    .incbin "baserom_us.gba", 0xA7CDC, 0xA7CE4 - 0xA7CDC
    .word gText_Calendar_Festival_MusicFestival
    .incbin "baserom_us.gba", 0xA7CE8, 0xA7CF0 - 0xA7CE8
    .word gText_Calendar_Festival_HarvestFestival
    .incbin "baserom_us.gba", 0xA7CF4, 0xA7CFC - 0xA7CF4
    .word gText_Calendar_Festival_FullMoonFestival
    .incbin "baserom_us.gba", 0xA7D00, 0xA7D08 - 0xA7D00
    .word gText_Calendar_Festival_FallHorseRace
    .incbin "baserom_us.gba", 0xA7D0C, 0xA7D14 - 0xA7D0C
    .word gText_Calendar_Festival_SheepFestival
    .incbin "baserom_us.gba", 0xA7D18, 0xA7D20 - 0xA7D18
    .word gText_Calendar_Festival_PumpkinFestival
    .incbin "baserom_us.gba", 0xA7D24, 0xA7D2C - 0xA7D24
    .word gText_Calendar_Festival_WinterThanksgiving
    .incbin "baserom_us.gba", 0xA7D30, 0xA7D38 - 0xA7D30
    .word gText_Calendar_Festival_StarryNightFestival
    .incbin "baserom_us.gba", 0xA7D3C, 0xA7D44 - 0xA7D3C
    .word gText_Calendar_Festival_YearEndGathering
    .incbin "baserom_us.gba", 0xA7D48, 0xA7D70 - 0xA7D48
    .word gText_Calendar_Festival_Marriage
    .incbin "baserom_us.gba", 0xA7D74, 0xA7D88 - 0xA7D74
    .word gText_Calendar_Festival_WeddingAnniversary
    .incbin "baserom_us.gba", 0xA7D8C, 0xA7DAC - 0xA7D8C
    .word gText_Calendar_Festival_NoPlans
    .incbin "baserom_us.gba", 0xA7DB0, 0xA81DC - 0xA7DB0
    .word gUiSceneBackgroundLayer0Tilemap
    .word gUiSceneBackgroundLayer1Tilemap
    .word gUiSceneBackgroundLayer2Tilemap
    .word gUiSceneBackgroundTiles
    .word gCalendarBackgroundPalette
    .incbin "baserom_us.gba", 0xA81F0, 0xA8414 - 0xA81F0
    .word gCalendarFestivalDates
    .incbin "baserom_us.gba", 0xA8418, 0xA8F48 - 0xA8418
    .word gText_Possessive_Horse
    .incbin "baserom_us.gba", 0xA8F4C, 0xA8F50 - 0xA8F4C
    .word gText_Possessive_Cow
    .incbin "baserom_us.gba", 0xA8F54, 0xA8F58 - 0xA8F54
    .word gText_Possessive_Sheep
    .incbin "baserom_us.gba", 0xA8F5C, 0xA8F60 - 0xA8F5C
    .word gText_Possessive_Chicken
    .incbin "baserom_us.gba", 0xA8F64, 0xA8F68 - 0xA8F64
    .word gText_Possessive_Child
    .incbin "baserom_us.gba", 0xA8F6C, 0xA8F70 - 0xA8F6C
    .word gText_Possessive_Player
    .incbin "baserom_us.gba", 0xA8F74, 0xA9158 - 0xA8F74
    .word gFishingBiteDelaySeconds
    .incbin "baserom_us.gba", 0xA915C, 0xA91F0 - 0xA915C
    .word gText_Fishing_NoCatch
    .word gFishingCatchCategoryWeights
    .incbin "baserom_us.gba", 0xA91F8, 0xA9288 - 0xA91F8
    .word gFishingCatchConfigurations + 2
    .incbin "baserom_us.gba", 0xA928C, 0xA9294 - 0xA928C
    .word gFishingCatchConfigurations + 9
    .incbin "baserom_us.gba", 0xA9298, 0xA92A0 - 0xA9298
    .word gFishingCatchConfigurations + 16
    .incbin "baserom_us.gba", 0xA92A4, 0xA9300 - 0xA92A4
    .word gFishingCatchConfigurations + 23
    .incbin "baserom_us.gba", 0xA9304, 0xA96D4 - 0xA9304
    .word gFishingCatchArticleIds
    .incbin "baserom_us.gba", 0xA96D8, 0xA9734 - 0xA96D8
    .word gFishingCatchConfigurations
    .incbin "baserom_us.gba", 0xA9738, 0xA97DC - 0xA9738
    .global GetFishingArea
    .thumb_func
GetFishingArea:
    .incbin "baserom_us.gba", 0xA97DC, 0xA9868 - 0xA97DC
    .word gFishingAreaBoundaries
    .incbin "baserom_us.gba", 0xA986C, 0xA9884 - 0xA986C
    .global GetTimeOfDayTransitionValue
    .thumb_func
GetTimeOfDayTransitionValue:
    .incbin "baserom_us.gba", 0xA9884, 0xA98BC - 0xA9884
    .word gTimeOfDayTransitionTables
    .incbin "baserom_us.gba", 0xA98C0, 0xA98CC - 0xA98C0
    .global GetMapData
    .thumb_func
GetMapData:
    .incbin "baserom_us.gba", 0xA98CC, 0xA98DC - 0xA98CC
    .word gMapData
    .incbin "baserom_us.gba", 0xA98E0, 0xA9974 - 0xA98E0
    .global __19GameSceneSpriteBaseP14GameObjectBaseUii
    .thumb_func
__19GameSceneSpriteBaseP14GameObjectBaseUii:
    .incbin "baserom_us.gba", 0xA9974, 0xA99E8 - 0xA9974
    .global _._19GameSceneSpriteBase
    .thumb_func
_._19GameSceneSpriteBase:
    .incbin "baserom_us.gba", 0xA99E8, 0xA9A40 - 0xA99E8
    .global QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange
    .thumb_func
QueueTileUpload__19GameSceneSpriteBaseR16HardwareDmaQueueRC24IndexedResourceTileRange:
    .incbin "baserom_us.gba", 0xA9A40, 0xA9B78 - 0xA9A40
    .global UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc
    .thumb_func
UploadPalettes__19GameSceneSpriteBaseRC27IndexedResourcePaletteRangeUc:
    .incbin "baserom_us.gba", 0xA9B78, 0xA9C34 - 0xA9B78
    .global __22GameSceneIndexedSpriteP23IndexedResourceProviderUiP14GameObjectBaseUiib
    .thumb_func
__22GameSceneIndexedSpriteP23IndexedResourceProviderUiP14GameObjectBaseUiib:
    .incbin "baserom_us.gba", 0xA9C34, 0xA9FC0 - 0xA9C34
    .word gMothersHillWaterSurfaceTileAnimation
    .word gMothersHillWaterfallTileAnimation
    .word gMothersHillHotSpringTileAnimation
    .incbin "baserom_us.gba", 0xA9FCC, 0xAA020 - 0xA9FCC
    .word gMothersHillWaterSurfaceWinterTileAnimation
    .word gMothersHillWaterfallWinterTileAnimation
    .word gMothersHillHotSpringWinterTileAnimation
    .incbin "baserom_us.gba", 0xAA02C, 0xAA048 - 0xAA02C
    .word gLakeMineEntranceWaterTileAnimation
    .incbin "baserom_us.gba", 0xAA04C, 0xAA068 - 0xAA04C
    .word gChurchSideWallTileAnimation
    .incbin "baserom_us.gba", 0xAA06C, 0xAA088 - 0xAA06C
    .word gMineralBeachSurfTileAnimation
    .incbin "baserom_us.gba", 0xAA08C, 0xAA0A8 - 0xAA08C
    .word gMineralBeachSurfWinterTileAnimation
    .incbin "baserom_us.gba", 0xAA0AC, 0xAA0D4 - 0xAA0AC
    .word gSouthTownRiverTileAnimation
    .word gSouthTownRiversidePlatformTileAnimation
    .incbin "baserom_us.gba", 0xAA0DC, 0xAA104 - 0xAA0DC
    .word gSouthTownRiverWinterTileAnimation
    .word gSouthTownRiversidePlatformWinterTileAnimation
    .incbin "baserom_us.gba", 0xAA10C, 0xAA134 - 0xAA10C
    .word gFarmRiverTileAnimation
    .word gFarmWestRiverbankTileAnimation
    .incbin "baserom_us.gba", 0xAA13C, 0xAA17C - 0xAA13C
    .word gFarmRiverWinterTileAnimation
    .word gFarmWestRiverbankWinterTileAnimation
    .incbin "baserom_us.gba", 0xAA184, 0xAA2B0 - 0xAA184
    .word gWorldMapViewportControlRegisters
    .word gWorldMapViewportPriorities
    .word gWorldMapViewportScreenBlocks
    .word gWorldMapViewportHorizontalScrollRegisters
    .word gWorldMapViewportVerticalScrollRegisters
    .incbin "baserom_us.gba", 0xAA2C4, 0xAA5CC - 0xAA2C4
    .word gMothersHillWaterSurfaceTileAnimation
    .word gMothersHillWaterfallTileAnimation
    .word gMothersHillHotSpringTileAnimation
    .incbin "baserom_us.gba", 0xAA5D8, 0xAA650 - 0xAA5D8
    .word gMothersHillWaterSurfaceWinterTileAnimation
    .word gMothersHillWaterfallWinterTileAnimation
    .word gMothersHillHotSpringWinterTileAnimation
    .incbin "baserom_us.gba", 0xAA65C, 0xAA664 - 0xAA65C
    .word gLakeMineEntranceWaterTileAnimation
    .incbin "baserom_us.gba", 0xAA668, 0xAA670 - 0xAA668
    .word gChurchSideWallTileAnimation
    .incbin "baserom_us.gba", 0xAA674, 0xAA67C - 0xAA674
    .word gMineralBeachSurfTileAnimation
    .incbin "baserom_us.gba", 0xAA680, 0xAA688 - 0xAA680
    .word gMineralBeachSurfWinterTileAnimation
    .incbin "baserom_us.gba", 0xAA68C, 0xAA6CC - 0xAA68C
    .word gSouthTownRiverTileAnimation
    .word gSouthTownRiversidePlatformTileAnimation
    .incbin "baserom_us.gba", 0xAA6D4, 0xAA714 - 0xAA6D4
    .word gSouthTownRiverWinterTileAnimation
    .word gSouthTownRiversidePlatformWinterTileAnimation
    .incbin "baserom_us.gba", 0xAA71C, 0xAA740 - 0xAA71C
    .word gFarmShipmentBoxDepositTilePatch
    .incbin "baserom_us.gba", 0xAA744, 0xAA794 - 0xAA744
    .word gFarmShipmentBoxDepositTilePatch
    .word gFarmRiverTileAnimation
    .word gFarmWestRiverbankTileAnimation
    .incbin "baserom_us.gba", 0xAA7A0, 0xAA7C4 - 0xAA7A0
    .word gFarmShipmentBoxDepositWinterTilePatch
    .incbin "baserom_us.gba", 0xAA7C8, 0xAA84C - 0xAA7C8
    .word gFarmShipmentBoxDepositWinterTilePatch
    .word gFarmRiverWinterTileAnimation
    .word gFarmWestRiverbankWinterTileAnimation
    .incbin "baserom_us.gba", 0xAA858, 0xAA87C - 0xAA858
    .word gIndoorShipmentBoxDepositTilePatch
    .incbin "baserom_us.gba", 0xAA880, 0xAA8A0 - 0xAA880
    .word gIndoorShipmentBoxDepositTilePatch
    .incbin "baserom_us.gba", 0xAA8A4, 0xAA910 - 0xAA8A4
    .global SetLocation__17GameSceneWorldMapRC8LocationiUiUi
    .thumb_func
SetLocation__17GameSceneWorldMapRC8LocationiUiUi:
    .incbin "baserom_us.gba", 0xAA910, 0xAAB94 - 0xAA910
    .global SetWorldMapCameraPosition
    .thumb_func
SetWorldMapCameraPosition:
    .incbin "baserom_us.gba", 0xAAB94, 0xAABF0 - 0xAAB94
    .global PanWorldMapCameraTo
    .thumb_func
PanWorldMapCameraTo:
    .incbin "baserom_us.gba", 0xAABF0, 0xAACD0 - 0xAABF0
    .global IsWorldMapCameraMovementComplete
    .thumb_func
IsWorldMapCameraMovementComplete:
    .incbin "baserom_us.gba", 0xAACD0, 0xAAF48 - 0xAACD0
    .global SetWorldMapTimeOfDayPalette
    .thumb_func
SetWorldMapTimeOfDayPalette:
    .incbin "baserom_us.gba", 0xAAF48, 0xAB030 - 0xAAF48
    .global BlendTimeOfDayPalettes__17GameSceneWorldMapUiUi
    .thumb_func
BlendTimeOfDayPalettes__17GameSceneWorldMapUiUi:
    .incbin "baserom_us.gba", 0xAB030, 0xAB0EC - 0xAB030
    .global CanLeaveBeachFootprints
    .thumb_func
CanLeaveBeachFootprints:
    .incbin "baserom_us.gba", 0xAB0EC, 0xAB1AC - 0xAB0EC
    .global ClearWorldMapTileRectangle
    .thumb_func
ClearWorldMapTileRectangle:
    .incbin "baserom_us.gba", 0xAB1AC, 0xAB250 - 0xAB1AC
    .global StartWorldMapShipmentBoxAnimation
    .thumb_func
StartWorldMapShipmentBoxAnimation:
    .incbin "baserom_us.gba", 0xAB250, 0xAB258 - 0xAB250
    .global RefreshCoopFeedTrough
    .thumb_func
RefreshCoopFeedTrough:
    .incbin "baserom_us.gba", 0xAB258, 0xAB280 - 0xAB258
    .word gCoopFeedTroughPatch
    .word gFieldRenderPatchArgumentData
    .incbin "baserom_us.gba", 0xAB288, 0xAB2A8 - 0xAB288
    .word gCoopFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 8
    .global RefreshBarnFeedTrough
    .thumb_func
RefreshBarnFeedTrough:
    .incbin "baserom_us.gba", 0xAB2B0, 0xAB2E8 - 0xAB2B0
    .word gBarnFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 12
    .incbin "baserom_us.gba", 0xAB2F0, 0xAB2F8 - 0xAB2F0
    .word gBarnFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 44
    .incbin "baserom_us.gba", 0xAB300, 0xAB31C - 0xAB300
    .word gBarnFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 12
    .incbin "baserom_us.gba", 0xAB324, 0xAB33C - 0xAB324
    .word gBarnFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 60
    .incbin "baserom_us.gba", 0xAB344, 0xAB364 - 0xAB344
    .word gBarnFeedTroughPatch
    .word gFieldRenderPatchArgumentData + 92
    .global PrepareWorldMapClockMenu
    .thumb_func
PrepareWorldMapClockMenu:
    .incbin "baserom_us.gba", 0xAB36C, 0xAB390 - 0xAB36C
    .word gFarmHouseClockMenuPatch
    .incbin "baserom_us.gba", 0xAB394, 0xAB3A4 - 0xAB394
    .word gFarmHouseClockMenuPatch
    .incbin "baserom_us.gba", 0xAB3A8, 0xAB3C4 - 0xAB3A8
    .word gFarmHouseClockMenuPatch
    .global RestoreWorldMapAfterClockMenu
    .thumb_func
RestoreWorldMapAfterClockMenu:
    .incbin "baserom_us.gba", 0xAB3C8, 0xAB3EC - 0xAB3C8
    .word gFarmHouseClockRestorePatch
    .incbin "baserom_us.gba", 0xAB3F0, 0xAB400 - 0xAB3F0
    .word gFarmHouseClockRestorePatch
    .incbin "baserom_us.gba", 0xAB404, 0xAB420 - 0xAB404
    .word gFarmHouseClockRestorePatch
    .global PrepareWorldMapCookingMenu
    .thumb_func
PrepareWorldMapCookingMenu:
    .incbin "baserom_us.gba", 0xAB424, 0xAB444 - 0xAB424
    .word gFarmHouseCookingMenuPatch
    .incbin "baserom_us.gba", 0xAB448, 0xAB464 - 0xAB448
    .word gFarmHouseCookingMenuPatch
    .global RestoreWorldMapAfterCookingMenu
    .thumb_func
RestoreWorldMapAfterCookingMenu:
    .incbin "baserom_us.gba", 0xAB468, 0xAB488 - 0xAB468
    .word gFarmHouseCookingRestorePatch
    .incbin "baserom_us.gba", 0xAB48C, 0xAB4A8 - 0xAB48C
    .word gFarmHouseCookingRestorePatch
    .global PrepareWorldMapRecipeMenu
    .thumb_func
PrepareWorldMapRecipeMenu:
    .incbin "baserom_us.gba", 0xAB4AC, 0xAB4CC - 0xAB4AC
    .word gFarmHouseRecipeMenuPatch
    .incbin "baserom_us.gba", 0xAB4D0, 0xAB4EC - 0xAB4D0
    .word gFarmHouseRecipeMenuPatch
    .global RestoreWorldMapAfterRecipeMenu
    .thumb_func
RestoreWorldMapAfterRecipeMenu:
    .incbin "baserom_us.gba", 0xAB4F0, 0xAB510 - 0xAB4F0
    .word gFarmHouseRecipeRestorePatch
    .incbin "baserom_us.gba", 0xAB514, 0xAB530 - 0xAB514
    .word gFarmHouseRecipeRestorePatch
    .global ShowWorldMapEmptyRecordPlayer
    .thumb_func
ShowWorldMapEmptyRecordPlayer:
    .incbin "baserom_us.gba", 0xAB534, 0xAB558 - 0xAB534
    .word gFarmHouseRecordPlayerEmptyPatch
    .incbin "baserom_us.gba", 0xAB55C, 0xAB56C - 0xAB55C
    .word gFarmHouseRecordPlayerEmptyPatch
    .incbin "baserom_us.gba", 0xAB570, 0xAB58C - 0xAB570
    .word gFarmHouseRecordPlayerEmptyPatch
    .global ShowWorldMapRecordPlayerWithAlbum
    .thumb_func
ShowWorldMapRecordPlayerWithAlbum:
    .incbin "baserom_us.gba", 0xAB590, 0xAB5B4 - 0xAB590
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .incbin "baserom_us.gba", 0xAB5B8, 0xAB5C8 - 0xAB5B8
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .incbin "baserom_us.gba", 0xAB5CC, 0xAB5E8 - 0xAB5CC
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .global RefreshWorldMapCoopIncubator
    .thumb_func
RefreshWorldMapCoopIncubator:
    .incbin "baserom_us.gba", 0xAB5EC, 0xAB614 - 0xAB5EC
    .word gCoopIncubatorPatch
    .incbin "baserom_us.gba", 0xAB618, 0xAB628 - 0xAB618
    .word gCoopIncubatorPatch
    .incbin "baserom_us.gba", 0xAB62C, 0xAB650 - 0xAB62C
    .word gCoopIncubatorPatch
    .incbin "baserom_us.gba", 0xAB654, 0xAB6A8 - 0xAB654
    .global __17GameSceneSavedMapP18GameStateSaveImage
    .thumb_func
__17GameSceneSavedMapP18GameStateSaveImage:
    .incbin "baserom_us.gba", 0xAB6A8, 0xAB750 - 0xAB6A8
    .word gRoseSquareHarvestFestivalSoupAnimation
    .word gRoseSquareHarvestFestivalFireAnimation
    .incbin "baserom_us.gba", 0xAB758, 0xAB7B0 - 0xAB758
    .word gFarmhouseStockingTilePatch
    .incbin "baserom_us.gba", 0xAB7B4, 0xAB7BC - 0xAB7B4
    .word gFarmhouseStockingTilePatch
    .incbin "baserom_us.gba", 0xAB7C0, 0xAB7D0 - 0xAB7C0
    .word gFarmhouseStockingTilePatch
    .incbin "baserom_us.gba", 0xAB7D4, 0xAB86C - 0xAB7D4
    .word gRoseSquareHarvestFestivalSoupAnimation
    .word gRoseSquareHarvestFestivalFireAnimation
    .incbin "baserom_us.gba", 0xAB874, 0xAB918 - 0xAB874
    .word gMineralBeachFrisbeeCounterPatch
    .incbin "baserom_us.gba", 0xAB91C, 0xABA64 - 0xAB91C
    .word gRoseSquareNewYearsEveNoodlesVisual
    .incbin "baserom_us.gba", 0xABA68, 0xABA6C - 0xABA68
    .word gRoseSquareHarvestFestivalVisual
    .incbin "baserom_us.gba", 0xABA70, 0xABA78 - 0xABA70
    .word gRoseSquareCookingFestivalVisual
    .word gRoseSquareContestReceptionVisual
    .word gRoseSquareHorseRaceVisual
    .incbin "baserom_us.gba", 0xABA84, 0xABA88 - 0xABA84
    .word gRoseSquareChickenFestivalVisual
    .incbin "baserom_us.gba", 0xABA8C, 0xABA98 - 0xABA8C
    .word gRoseSquareRiceCakeFestivalVisual
    .incbin "baserom_us.gba", 0xABA9C, 0xABBC4 - 0xABA9C
    .word gMineralBeachParasolsPatch
    .word gBeachCottageExteriorPatch
    .incbin "baserom_us.gba", 0xABBCC, 0xABBE8 - 0xABBCC
    .word gBeachCottageExteriorWinterPatch
    .incbin "baserom_us.gba", 0xABBEC, 0xABCA8 - 0xABBEC
    .word gInn2FVanCounterPatch
    .incbin "baserom_us.gba", 0xABCAC, 0xABD98 - 0xABCAC
    .word gSupermarketRucksackDisplayPatch
    .incbin "baserom_us.gba", 0xABD9C, 0xABDE4 - 0xABD9C
    .word gSupermarketRucksackDisplayPatch
    .word gSupermarketBlueFeatherDisplayPatch
    .incbin "baserom_us.gba", 0xABDEC, 0xABDF8 - 0xABDEC
    .word gSupermarketSpringDisplayPatch
    .incbin "baserom_us.gba", 0xABDFC, 0xABE00 - 0xABDFC
    .word gSupermarketSummerDisplayPatch
    .incbin "baserom_us.gba", 0xABE04, 0xABE14 - 0xABE04
    .word gSupermarketFallDisplayPatch
    .incbin "baserom_us.gba", 0xABE18, 0xABE30 - 0xABE18
    .word gTownCottageExteriorPatch
    .incbin "baserom_us.gba", 0xABE34, 0xABE58 - 0xABE34
    .word gTownCottageExteriorWinterPatch
    .incbin "baserom_us.gba", 0xABE5C, 0xABF30 - 0xABE5C
    .word gFarmHouseLevel0Patch
    .incbin "baserom_us.gba", 0xABF34, 0xABF44 - 0xABF34
    .word gFarmHouseLevel1Patch
    .incbin "baserom_us.gba", 0xABF48, 0xABF6C - 0xABF48
    .word gFarmHouseLevel2Patch
    .incbin "baserom_us.gba", 0xABF70, 0xABF80 - 0xABF70
    .word gBarnLevel0Patch
    .incbin "baserom_us.gba", 0xABF84, 0xABFA8 - 0xABF84
    .word gBarnLevel1Patch
    .incbin "baserom_us.gba", 0xABFAC, 0xABFB0 - 0xABFAC
    .word gCoopLevel0Patch
    .incbin "baserom_us.gba", 0xABFB4, 0xABFB8 - 0xABFB4
    .word gCoopLevel1Patch
    .incbin "baserom_us.gba", 0xABFBC, 0xAC090 - 0xABFBC
    .word gFarmHouseLevel0WinterPatch
    .incbin "baserom_us.gba", 0xAC094, 0xAC0A4 - 0xAC094
    .word gFarmHouseLevel1WinterPatch
    .incbin "baserom_us.gba", 0xAC0A8, 0xAC0CC - 0xAC0A8
    .word gFarmHouseLevel2WinterPatch
    .incbin "baserom_us.gba", 0xAC0D0, 0xAC0E0 - 0xAC0D0
    .word gBarnLevel0WinterPatch
    .incbin "baserom_us.gba", 0xAC0E4, 0xAC108 - 0xAC0E4
    .word gBarnLevel1WinterPatch
    .incbin "baserom_us.gba", 0xAC10C, 0xAC110 - 0xAC10C
    .word gCoopLevel0WinterPatch
    .incbin "baserom_us.gba", 0xAC114, 0xAC124 - 0xAC114
    .word gCoopLevel1WinterPatch
    .incbin "baserom_us.gba", 0xAC128, 0xAC154 - 0xAC128
    .word gFarmHouseClockRestorePatch
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .incbin "baserom_us.gba", 0xAC15C, 0xAC16C - 0xAC15C
    .word gFarmHouseRecordPlayerEmptyPatch
    .incbin "baserom_us.gba", 0xAC170, 0xAC1D4 - 0xAC170
    .word gFarmHouseRecordPlayerAbsentPatch
    .word gFarmHouseVasePatch
    .word gFarmHouseMirrorPatch
    .word gFarmHouseClockPatch
    .incbin "baserom_us.gba", 0xAC1E4, 0xAC260 - 0xAC1E4
    .word gFarmHouseClockRestorePatch
    .word gFarmHouseKitchenPatch
    .word gFarmHouseCookingRestorePatch
    .word gFarmHouseRecipeRestorePatch
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .incbin "baserom_us.gba", 0xAC274, 0xAC284 - 0xAC274
    .word gFarmHouseRecordPlayerEmptyPatch
    .incbin "baserom_us.gba", 0xAC288, 0xAC30C - 0xAC288
    .word gFarmHouseRecordPlayerAbsentPatch
    .word gFarmHouseCarpetPatch
    .word gFarmHouseVasePatch
    .word gFarmHouseMirrorPatch
    .word gFarmHouseClockPatch
    .incbin "baserom_us.gba", 0xAC320, 0xAC39C - 0xAC320
    .word gFarmHouseClockRestorePatch
    .word gFarmHouseKitchenPatch
    .word gFarmHouseCookingRestorePatch
    .word gFarmHouseRecipeRestorePatch
    .word gFarmHouseRecordPlayerWithAlbumPatch
    .incbin "baserom_us.gba", 0xAC3B0, 0xAC3C0 - 0xAC3B0
    .word gFarmHouseRecordPlayerEmptyPatch
    .incbin "baserom_us.gba", 0xAC3C4, 0xAC488 - 0xAC3C4
    .word gFarmHouseRecordPlayerAbsentPatch
    .word gFarmHouseFireplacePatch
    .word gFarmHouseLargeBedPatch
    .word gFarmHouseCarpetPatch
    .word gFarmHouseVasePatch
    .word gFarmHouseMirrorPatch
    .word gFarmHouseClockPatch
    .incbin "baserom_us.gba", 0xAC4A4, 0xAC57C - 0xAC4A4
    .word gCoopMayonnaiseMakerPatch
    .incbin "baserom_us.gba", 0xAC580, 0xAC664 - 0xAC580
    .word gBarnCheeseMakerPatch
    .word gBarnYarnMakerPatch
    .incbin "baserom_us.gba", 0xAC66C, 0xAC688 - 0xAC66C
    .word gMountainCottageExteriorPatch
    .incbin "baserom_us.gba", 0xAC68C, 0xAC6C8 - 0xAC68C
    .word gMothersHillFrozenLakePatch
    .word gMountainCottageExteriorWinterPatch
    .incbin "baserom_us.gba", 0xAC6D0, 0xAC714 - 0xAC6D0
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0xAC718, 0xAD314 - 0xAC718
    .word gFarmNonWinterFieldBaseTiles
    .incbin "baserom_us.gba", 0xAD318, 0xAD43C - 0xAD318
    .word gFarmSpringFieldDetailTiles
    .incbin "baserom_us.gba", 0xAD440, 0xAD528 - 0xAD440
    .word gFarmSummerFieldDetailTiles
    .incbin "baserom_us.gba", 0xAD52C, 0xAD630 - 0xAD52C
    .word gFarmFallFieldDetailTiles
    .incbin "baserom_us.gba", 0xAD634, 0xAD864 - 0xAD634
    .word gFarmShipmentBoxDepositTilePatch
    .word gFarmMailboxStyleTilePatch
    .word gFarmMailboxStylePaletteBanks
    .word gFarmDoghouseStyleTilePatch
    .word gFarmDoghouseStylePaletteBanks
    .word gFarmHouseWindowStyleTilePatch
    .incbin "baserom_us.gba", 0xAD87C, 0xAD8BC - 0xAD87C
    .word gFarmWinterFieldBaseTiles
    .incbin "baserom_us.gba", 0xAD8C0, 0xADB18 - 0xAD8C0
    .word gFarmShipmentBoxDepositWinterTilePatch
    .word gFarmWinterMailboxStyleTilePatch
    .word gFarmWinterMailboxStylePaletteBanks
    .word gFarmWinterDoghouseStyleTilePatch
    .word gFarmDoghouseStylePaletteBanks
    .word gFarmWinterHouseWindowStyleTilePatch
    .incbin "baserom_us.gba", 0xADB30, 0xAE478 - 0xADB30
    .word gIndoorShipmentBoxDepositTilePatch
    .incbin "baserom_us.gba", 0xAE47C, 0xAE6D0 - 0xAE47C
    .word gRoseSquareNewYearsEveNoodlesVisual
    .word gRoseSquareHarvestFestivalVisual
    .word gRoseSquareCookingFestivalVisual
    .word gRoseSquareContestReceptionVisual
    .word gRoseSquareHorseRaceVisual
    .word gRoseSquareChickenFestivalVisual
    .word gRoseSquareRiceCakeFestivalVisual
    .incbin "baserom_us.gba", 0xAE6EC, 0xAE838 - 0xAE6EC
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0xAE83C, 0xAE890 - 0xAE83C
    .word gSummitBadWeatherDayPaletteLz
    .incbin "baserom_us.gba", 0xAE894, 0xAE8A8 - 0xAE894
    .word gSummitBadWeatherNightPaletteLz
    .incbin "baserom_us.gba", 0xAE8AC, 0xAE8C0 - 0xAE8AC
    .word gSummitNewYearSunrisePaletteLz
    .incbin "baserom_us.gba", 0xAE8C4, 0xAE8E4 - 0xAE8C4
    .word gSummitWinterBadWeatherDayPaletteLz
    .incbin "baserom_us.gba", 0xAE8E8, 0xAE8FC - 0xAE8E8
    .word gSummitWinterBadWeatherNightPaletteLz
    .incbin "baserom_us.gba", 0xAE900, 0xAEA38 - 0xAE900
    .word gFarmDayPalette
    .incbin "baserom_us.gba", 0xAEA3C, 0xAEA64 - 0xAEA3C
    .word gFarmNightPalette
    .incbin "baserom_us.gba", 0xAEA68, 0xAEA7C - 0xAEA68
    .word gFarmSpringPalette
    .incbin "baserom_us.gba", 0xAEA80, 0xAEA94 - 0xAEA80
    .word gFarmSummerPalette
    .incbin "baserom_us.gba", 0xAEA98, 0xAEB14 - 0xAEA98
    .word gFarmFallPalette
    .incbin "baserom_us.gba", 0xAEB18, 0xAEBA4 - 0xAEB18
    .word gFarmWinterPalette
    .incbin "baserom_us.gba", 0xAEBA8, 0xAEBC8 - 0xAEBA8
    .word gForestSpringDayPalette
    .incbin "baserom_us.gba", 0xAEBCC, 0xAEBE4 - 0xAEBCC
    .word gForestFallDayPalette
    .incbin "baserom_us.gba", 0xAEBE8, 0xAEC10 - 0xAEBE8
    .word gForestSpringNightPalette
    .incbin "baserom_us.gba", 0xAEC14, 0xAEC2C - 0xAEC14
    .word gForestFallNightPalette
    .incbin "baserom_us.gba", 0xAEC30, 0xAF31C - 0xAEC30
    .word gRoseSquareNewYearsEveNoodlesVisual
    .word gRoseSquareHarvestFestivalVisual
    .word gRoseSquareCookingFestivalVisual
    .word gRoseSquareContestReceptionVisual
    .word gRoseSquareHorseRaceVisual
    .word gRoseSquareChickenFestivalVisual
    .incbin "baserom_us.gba", 0xAF334, 0xAF4AC - 0xAF334
    .word gRoseSquareRiceCakeFestivalVisual
    .word gRoseSquareCookingFestivalVisual
    .incbin "baserom_us.gba", 0xAF4B4, 0xAF788 - 0xAF4B4
    .global RefreshMineCellTiles
    .thumb_func
RefreshMineCellTiles:
    .incbin "baserom_us.gba", 0xAF788, 0xAF918 - 0xAF788
    .global RefreshFieldPlotTiles
    .thumb_func
RefreshFieldPlotTiles:
    .incbin "baserom_us.gba", 0xAF918, 0xAFA98 - 0xAF918
    .global RefreshWorldDoorPatch
    .thumb_func
RefreshWorldDoorPatch:
    .incbin "baserom_us.gba", 0xAFA98, 0xAFAE4 - 0xAFA98
    .global ClearSupermarketRucksackDisplay
    .thumb_func
ClearSupermarketRucksackDisplay:
    .incbin "baserom_us.gba", 0xAFAE4, 0xAFB00 - 0xAFAE4
    .word gSupermarketEmptyItemDisplayPatch
    .global ClearSupermarketBlueFeatherDisplay
    .thumb_func
ClearSupermarketBlueFeatherDisplay:
    .incbin "baserom_us.gba", 0xAFB04, 0xAFB20 - 0xAFB04
    .word gSupermarketEmptyItemDisplayPatch
    .global QueueFarmhouseStockingTileRefresh
    .thumb_func
QueueFarmhouseStockingTileRefresh:
    .incbin "baserom_us.gba", 0xAFB24, 0xAFC0C - 0xAFB24
    .word gMarriageCandidateCharacterIds
    .incbin "baserom_us.gba", 0xAFC10, 0xAFCE0 - 0xAFC10
    .word gMothersHillMiddleLargeStoneTilemap
    .incbin "baserom_us.gba", 0xAFCE4, 0xAFCF4 - 0xAFCE4
    .word gMothersHillMiddleWinterLargeStoneTilemap
    .incbin "baserom_us.gba", 0xAFCF8, 0xAFD20 - 0xAFCF8
    .word gMothersHillMiddleBranchesTilemap
    .incbin "baserom_us.gba", 0xAFD24, 0xAFD28 - 0xAFD24
    .word gMothersHillMiddleWinterBranchesTilemap
    .incbin "baserom_us.gba", 0xAFD2C, 0xAFD34 - 0xAFD2C
    .word gForestBranchesTilemap
    .incbin "baserom_us.gba", 0xAFD38, 0xAFD48 - 0xAFD38
    .word gForestWinterBranchesTilemap
    .incbin "baserom_us.gba", 0xAFD4C, 0xAFD70 - 0xAFD4C
    .word gMothersHillMiddleStumpTilemap
    .incbin "baserom_us.gba", 0xAFD74, 0xAFD78 - 0xAFD74
    .word gMothersHillMiddleWinterStumpTilemap
    .incbin "baserom_us.gba", 0xAFD7C, 0xAFD84 - 0xAFD7C
    .word gForestStumpTilemap
    .incbin "baserom_us.gba", 0xAFD88, 0xAFD9C - 0xAFD88
    .word gForestWinterStumpTilemap
    .incbin "baserom_us.gba", 0xAFDA0, 0xAFDB4 - 0xAFDA0
    .word gMothersHillMiddleHugeStoneTilemap
    .incbin "baserom_us.gba", 0xAFDB8, 0xAFE74 - 0xAFDB8
    .word gMothersHillMiddleWinterHugeStoneTilemap
    .incbin "baserom_us.gba", 0xAFE78, 0xB005C - 0xAFE78
    .word gFieldRenderSeasonalRecordRanges
    .incbin "baserom_us.gba", 0xB0060, 0xB0184 - 0xB0060
    .word gSavedMapFieldItemArchiveSelections
    .incbin "baserom_us.gba", 0xB0188, 0xB0214 - 0xB0188
    .global __18WorldSpriteEffectsP14GameObjectBasei
    .thumb_func
__18WorldSpriteEffectsP14GameObjectBasei:
    .incbin "baserom_us.gba", 0xB0214, 0xB0530 - 0xB0214
    .global _._18WorldSpriteEffects
    .thumb_func
_._18WorldSpriteEffects:
    .incbin "baserom_us.gba", 0xB0530, 0xB05CC - 0xB0530
    .global Update__18WorldSpriteEffects
    .thumb_func
Update__18WorldSpriteEffects:
    .incbin "baserom_us.gba", 0xB05CC, 0xB065C - 0xB05CC
    .global Draw__18WorldSpriteEffectsP21WorldSpriteDrawBufferR16HardwareDmaQueue
    .thumb_func
Draw__18WorldSpriteEffectsP21WorldSpriteDrawBufferR16HardwareDmaQueue:
    .incbin "baserom_us.gba", 0xB065C, 0xB08D8 - 0xB065C
    .global SpawnWorldSpriteEffect
    .thumb_func
SpawnWorldSpriteEffect:
    .incbin "baserom_us.gba", 0xB08D8, 0xB09D4 - 0xB08D8
    .global RandomBelow
    .thumb_func
RandomBelow:
    .incbin "baserom_us.gba", 0xB09D4, 0xB09F0 - 0xB09D4
    .global GetRelativeFacing
    .thumb_func
GetRelativeFacing:
    .incbin "baserom_us.gba", 0xB09F0, 0xB0A78 - 0xB09F0
    .global SelectActorBehaviorTimingIndex
    .thumb_func
SelectActorBehaviorTimingIndex:
    .incbin "baserom_us.gba", 0xB0A78, 0xB0AA8 - 0xB0A78
    .global RefreshDown__19ActorMovementBounds
    .thumb_func
RefreshDown__19ActorMovementBounds:
    .incbin "baserom_us.gba", 0xB0AA8, 0xB0B1C - 0xB0AA8
    .global RefreshUp__19ActorMovementBounds
    .thumb_func
RefreshUp__19ActorMovementBounds:
    .incbin "baserom_us.gba", 0xB0B1C, 0xB0B94 - 0xB0B1C
    .global RefreshLeft__19ActorMovementBounds
    .thumb_func
RefreshLeft__19ActorMovementBounds:
    .incbin "baserom_us.gba", 0xB0B94, 0xB0C10 - 0xB0B94
    .global RefreshRight__19ActorMovementBounds
    .thumb_func
RefreshRight__19ActorMovementBounds:
    .incbin "baserom_us.gba", 0xB0C10, 0xB0CDC - 0xB0C10
    .global ClipAgainstBox__19ActorMovementBoundsRC3BoxUi
    .thumb_func
ClipAgainstBox__19ActorMovementBoundsRC3BoxUi:
    .incbin "baserom_us.gba", 0xB0CDC, 0xB0E8C - 0xB0CDC
    .global SelectApproachFacing
    .thumb_func
SelectApproachFacing:
    .incbin "baserom_us.gba", 0xB0E8C, 0xB10A4 - 0xB0E8C
    .global SelectRetreatFacing
    .thumb_func
SelectRetreatFacing:
    .incbin "baserom_us.gba", 0xB10A4, 0xB12BC - 0xB10A4
    .global IsMapTerrainBoxBlocked
    .thumb_func
IsMapTerrainBoxBlocked:
    .incbin "baserom_us.gba", 0xB12BC, 0xB1370 - 0xB12BC
    .global ClipMapTerrainMovement
    .thumb_func
ClipMapTerrainMovement:
    .incbin "baserom_us.gba", 0xB1370, 0xB181C - 0xB1370
    .global IsMapTerrainFootprintOnWater
    .thumb_func
IsMapTerrainFootprintOnWater:
    .incbin "baserom_us.gba", 0xB181C, 0xB18C0 - 0xB181C
    .global __18GameSceneWorldDataG22GameSceneWorldMapOwner
    .thumb_func
__18GameSceneWorldDataG22GameSceneWorldMapOwner:
    .incbin "baserom_us.gba", 0xB18C0, 0xB1A70 - 0xB18C0
    .word gActorIndexedResourceArchive
    .word gCommonIndexedResourceArchive
    .word gWorldTelevisionProgramArchive
    .incbin "baserom_us.gba", 0xB1A7C, 0xB1A80 - 0xB1A7C
    .word gCharacterEmotionBubbleArchive
    .word gWorldSnowSpriteArchive
    .word gWorldRainSpriteArchive
    .word gWorldMapSpriteArchive
    .word gNewYearSunriseSpriteArchive
    .word gMoonViewingSpriteArchive
    .word gEventStarSparkleSpriteArchive
    .word gEventScrollingSpriteArchive
    .incbin "baserom_us.gba", 0xB1AA0, 0xB1AA8 - 0xB1AA0
    .global _._18GameSceneWorldData
    .thumb_func
_._18GameSceneWorldData:
    .incbin "baserom_us.gba", 0xB1AA8, 0xB1BB8 - 0xB1AA8
    .global AcquirePaletteBank__21GameScenePaletteCacheUi
    .thumb_func
AcquirePaletteBank__21GameScenePaletteCacheUi:
    .incbin "baserom_us.gba", 0xB1BB8, 0xB2E48 - 0xB1BB8
    .word gWeddingUnavailableDates
    .incbin "baserom_us.gba", 0xB2E4C, 0xB2EC8 - 0xB2E4C
    .word gPortraitIndexedResourceArchive
    .incbin "baserom_us.gba", 0xB2ECC, 0xB2F4C - 0xB2ECC
    .word gPortraitIndexedResourceArchive
    .incbin "baserom_us.gba", 0xB2F50, 0xB2F88 - 0xB2F50
    .word gPortraitIndexedResourceArchive
    .incbin "baserom_us.gba", 0xB2F8C, 0xB3590 - 0xB2F8C
    .word gMinigameStartBannerArchive
    .incbin "baserom_us.gba", 0xB3594, 0xB3598 - 0xB3594
    .word gMinigamePauseBannerArchive
    .word gMinigameGoldenSwirlArchive
    .incbin "baserom_us.gba", 0xB35A0, 0xB35A4 - 0xB35A0
    .word gActorIndexedResourceArchive
    .word gAnimalCareFeedSpriteArchive
    .incbin "baserom_us.gba", 0xB35AC, 0xB35B0 - 0xB35AC
    .word gCharacterEmotionBubbleArchive
    .word gMinigameClearBannerArchive
    .incbin "baserom_us.gba", 0xB35B8, 0xB35BC - 0xB35B8
    .word gMinigameMissBannerArchive
    .incbin "baserom_us.gba", 0xB35C0, 0xB3AC8 - 0xB35C0
    .word gUiResourcePageMap0
    .word gUiResourcePageMap1
    .word gUiResourcePageTiles
    .word gUiResourcePagePalette
    .incbin "baserom_us.gba", 0xB3AD8, 0xB3C04 - 0xB3AD8
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0xB3C08, 0xB4A3C - 0xB3C08
    .word gAnimalCareInitialSpriteXPositions
    .word gAnimalCareInitialFeedPositions
    .incbin "baserom_us.gba", 0xB4A44, 0xB5C38 - 0xB4A44
    .word gAnimalCareInstructionPortraitOrder
    .incbin "baserom_us.gba", 0xB5C3C, 0xB5F00 - 0xB5C3C
    .word gAnimalCareTutorialHungerDelays
    .word gAnimalCareTutorialFeedingOrder
    .incbin "baserom_us.gba", 0xB5F08, 0xB61F0 - 0xB5F08
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_ExplanationQuestion
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_Yes
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_No
    .incbin "baserom_us.gba", 0xB61FC, 0xB620C - 0xB61FC
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_Introduction
    .incbin "baserom_us.gba", 0xB6210, 0xB6220 - 0xB6210
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_FeedingInstructions
    .incbin "baserom_us.gba", 0xB6224, 0xB6234 - 0xB6224
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_ChickenBehaviorInstructions
    .incbin "baserom_us.gba", 0xB6238, 0xB6248 - 0xB6238
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_WatchInstructions
    .incbin "baserom_us.gba", 0xB624C, 0xB6268 - 0xB624C
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandQuestion
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandYes
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_UnderstandAgain
    .incbin "baserom_us.gba", 0xB6274, 0xB6284 - 0xB6274
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_Start
    .incbin "baserom_us.gba", 0xB6288, 0xB6E4C - 0xB6288
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_ScorePrefix
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_ScoreResultSuffix
    .incbin "baserom_us.gba", 0xB6E54, 0xB8218 - 0xB6E54
    .word gText_HarvestSpriteMiniGame_AnimalHusbandry_ScoreSummary
    .incbin "baserom_us.gba", 0xB821C, 0xB872C - 0xB821C
    .word gAnimalCareFeedSlotXPositions
    .incbin "baserom_us.gba", 0xB8730, 0xB8BE4 - 0xB8730
    .word gAnimalCareSpriteSelectionResourceIndices
    .incbin "baserom_us.gba", 0xB8BE8, 0xB8C04 - 0xB8BE8
    .word gAnimalCareFeedResourceIndices
    .incbin "baserom_us.gba", 0xB8C08, 0xB8C1C - 0xB8C08
    .word gAnimalCareChickenResourceIndices
    .incbin "baserom_us.gba", 0xB8C20, 0xB8C38 - 0xB8C20
    .word gAnimalCareTimerResourceIndices
    .incbin "baserom_us.gba", 0xB8C3C, 0xB8C50 - 0xB8C3C
    .word gAnimalCareInstructionPortraits
    .incbin "baserom_us.gba", 0xB8C54, 0xB8EF4 - 0xB8C54
    .word gText_ChickenFestival_EmptyEntrantName
    .incbin "baserom_us.gba", 0xB8EF8, 0xB9338 - 0xB8EF8
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0xB933C, 0xB9340 - 0xB933C
    .word gMinigamePauseBannerArchive
    .word gCharacterEmotionBubbleArchive
    .incbin "baserom_us.gba", 0xB9348, 0xB934C - 0xB9348
    .word gChickenFestivalRoundLabelArchive
    .word gChickenFestivalRightFacingPortraitArchive
    .incbin "baserom_us.gba", 0xB9354, 0xB9358 - 0xB9354
    .word gChickenFestivalLeftFacingPortraitsArchive
    .word gChickenFestivalChickenIconArchive
    .word gChickenFestivalMatchBackdropArchive
    .word gChickenFestivalVersusBadgeArchive
    .incbin "baserom_us.gba", 0xB9368, 0xB9F44 - 0xB9368
    .word gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsAnnouncement
    .incbin "baserom_us.gba", 0xB9F48, 0xB9F5C - 0xB9F48
    .word gText_HarvestSpriteMiniGame_ChickenFestival_FinalRoundAnnouncement
    .incbin "baserom_us.gba", 0xB9F60, 0xB9F88 - 0xB9F60
    .word gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationQuestion
    .word gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationNo
    .word gText_HarvestSpriteMiniGame_ChickenFestival_ExplanationYes
    .incbin "baserom_us.gba", 0xB9F94, 0xB9FD4 - 0xB9F94
    .word gText_HarvestSpriteMiniGame_ChickenFestival_RoundOneStart
    .incbin "baserom_us.gba", 0xB9FD8, 0xB9FE4 - 0xB9FD8
    .word gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsStart
    .incbin "baserom_us.gba", 0xB9FE8, 0xBA004 - 0xB9FE8
    .word gText_HarvestSpriteMiniGame_ChickenFestival_FinalsStart
    .incbin "baserom_us.gba", 0xBA008, 0xBA194 - 0xBA008
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Start
    .incbin "baserom_us.gba", 0xBA198, 0xBA978 - 0xBA198
    .word gMapRoseSquareTilemapLayer0Lz
    .incbin "baserom_us.gba", 0xBA97C, 0xBA988 - 0xBA97C
    .word gMapRoseSquareTilesLz
    .word gMapRoseSquareDayPaletteLz
    .word gUiLayeredSceneAuxMap0
    .incbin "baserom_us.gba", 0xBA994, 0xBA998 - 0xBA994
    .word gUiLayeredSceneAuxMap1
    .incbin "baserom_us.gba", 0xBA99C, 0xBA9A0 - 0xBA99C
    .word gUiLayeredSceneAuxTiles
    .incbin "baserom_us.gba", 0xBA9A4, 0xBA9A8 - 0xBA9A4
    .word gChickenFestivalArenaPaletteBank7
    .incbin "baserom_us.gba", 0xBA9AC, 0xBC524 - 0xBA9AC
    .word gUiTwoLayerBackgroundMap0
    .incbin "baserom_us.gba", 0xBC528, 0xBC52C - 0xBC528
    .word gUiTwoLayerBackgroundMap1
    .incbin "baserom_us.gba", 0xBC530, 0xBC534 - 0xBC530
    .word gUiTwoLayerBackgroundTiles
    .incbin "baserom_us.gba", 0xBC538, 0xBC53C - 0xBC538
    .word gChickenFestivalNameEntryBackgroundPalette
    .incbin "baserom_us.gba", 0xBC540, 0xBC880 - 0xBC540
    .word gText_ChickenFestival_ContestantNames
    .incbin "baserom_us.gba", 0xBC884, 0xBDDE8 - 0xBC884
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Stop
    .incbin "baserom_us.gba", 0xBDDEC, 0xBDEA0 - 0xBDDEC
    .word gText_HarvestSpriteMiniGame_ChickenFestival_WinnerSuffix
    .incbin "baserom_us.gba", 0xBDEA4, 0xBE028 - 0xBDEA4
    .word gUnk_HarvestSpriteMiniGameChickenFestivalValues
    .word gUnk_HarvestSpriteMiniGameChickenFestivalOffsets
    .incbin "baserom_us.gba", 0xBE030, 0xBF680 - 0xBE030
    .word gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandQuestion
    .word gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandYes
    .word gText_HarvestSpriteMiniGame_ChickenFestival_UnderstandAgain
    .incbin "baserom_us.gba", 0xBF68C, 0xBF6CC - 0xBF68C
    .word gText_HarvestSpriteMiniGame_ChickenFestival_RoundOneStart
    .incbin "baserom_us.gba", 0xBF6D0, 0xBF6DC - 0xBF6D0
    .word gText_HarvestSpriteMiniGame_ChickenFestival_SemiFinalsStart
    .incbin "baserom_us.gba", 0xBF6E0, 0xBF6FC - 0xBF6E0
    .word gText_HarvestSpriteMiniGame_ChickenFestival_FinalsStart
    .incbin "baserom_us.gba", 0xBF700, 0xBF7A8 - 0xBF700
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Start
    .incbin "baserom_us.gba", 0xBF7AC, 0xBF7EC - 0xBF7AC
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Introduction
    .incbin "baserom_us.gba", 0xBF7F0, 0xBF800 - 0xBF7F0
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Rules
    .incbin "baserom_us.gba", 0xBF804, 0xBF814 - 0xBF804
    .word gText_HarvestSpriteMiniGame_ChickenFestival_Encouragement
    .incbin "baserom_us.gba", 0xBF818, 0xBF828 - 0xBF818
    .word gText_HarvestSpriteMiniGame_ChickenFestival_CautionAtRingEdge
    .incbin "baserom_us.gba", 0xBF82C, 0xBF840 - 0xBF82C
    .word gText_HarvestSpriteMiniGame_ChickenFestival_CautionLeavingRing
    .incbin "baserom_us.gba", 0xBF844, 0xC0278 - 0xBF844
    .word gChickenFestivalArenaDecorationPositions
    .incbin "baserom_us.gba", 0xC027C, 0xC089C - 0xC027C
    .word gPlayerOutfitBluePalette
    .incbin "baserom_us.gba", 0xC08A0, 0xC09E0 - 0xC08A0
    .word gPlayerOutfitPinkPalette
    .incbin "baserom_us.gba", 0xC09E4, 0xC0AE8 - 0xC09E4
    .word gPlayerOutfitGreenPalette
    .incbin "baserom_us.gba", 0xC0AEC, 0xC0BF0 - 0xC0AEC
    .word gPlayerOutfitOrangePalette
    .incbin "baserom_us.gba", 0xC0BF4, 0xC0CF8 - 0xC0BF4
    .word gPlayerOutfitWhitePalette
    .incbin "baserom_us.gba", 0xC0CFC, 0xC0DDC - 0xC0CFC
    .word gPlayerOutfitRedPalette
    .incbin "baserom_us.gba", 0xC0DE0, 0xC1190 - 0xC0DE0
    .word gUnk_080BB890FirstValues
    .incbin "baserom_us.gba", 0xC1194, 0xC11B4 - 0xC1194
    .word gUnk_080BB890TableValues
    .incbin "baserom_us.gba", 0xC11B8, 0xC11C8 - 0xC11B8
    .word gUnk_080BB890LastValues
    .incbin "baserom_us.gba", 0xC11CC, 0xC1778 - 0xC11CC
    .word gPlayerOutfitBluePalette
    .incbin "baserom_us.gba", 0xC177C, 0xC187C - 0xC177C
    .word gPlayerOutfitPinkPalette
    .incbin "baserom_us.gba", 0xC1880, 0xC1980 - 0xC1880
    .word gPlayerOutfitGreenPalette
    .incbin "baserom_us.gba", 0xC1984, 0xC1A84 - 0xC1984
    .word gPlayerOutfitOrangePalette
    .incbin "baserom_us.gba", 0xC1A88, 0xC1B88 - 0xC1A88
    .word gPlayerOutfitWhitePalette
    .incbin "baserom_us.gba", 0xC1B8C, 0xC1C8C - 0xC1B8C
    .word gPlayerOutfitRedPalette
    .incbin "baserom_us.gba", 0xC1C90, 0xC2300 - 0xC1C90
    .word gChickenFestivalResultDecorationPositions
    .incbin "baserom_us.gba", 0xC2304, 0xC2BB4 - 0xC2304
    .word gMinigameStartBannerArchive
    .incbin "baserom_us.gba", 0xC2BB8, 0xC2BBC - 0xC2BB8
    .word gMinigamePauseBannerArchive
    .word gCommonIndexedResourceArchive
    .incbin "baserom_us.gba", 0xC2BC4, 0xC2BC8 - 0xC2BC4
    .word gMinigameGoldenSwirlArchive
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0xC2BD0, 0xC2BD4 - 0xC2BD0
    .word gCharacterEmotionBubbleArchive
    .word gMinigameClearBannerArchive
    .incbin "baserom_us.gba", 0xC2BDC, 0xC2BE0 - 0xC2BDC
    .word gMinigameMissBannerArchive
    .incbin "baserom_us.gba", 0xC2BE4, 0xC2F84 - 0xC2BE4
    .word gHarvestingMinigameBg2TilemapLz
    .word gHarvestingMinigameBg1TilemapLz
    .word gHarvestingMinigameBgTilesLz
    .word gHarvestingMinigameBgPalettes
    .incbin "baserom_us.gba", 0xC2F94, 0xC30B4 - 0xC2F94
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0xC30B8, 0xC48CC - 0xC30B8
    .word gHarvestingInstructionPortraitOrder
    .incbin "baserom_us.gba", 0xC48D0, 0xC4C6C - 0xC48D0
    .word gText_HarvestSpriteMiniGame_Harvest_ExplanationQuestion
    .word gText_HarvestSpriteMiniGame_Harvest_Yes
    .word gText_HarvestSpriteMiniGame_Harvest_No
    .incbin "baserom_us.gba", 0xC4C78, 0xC4C90 - 0xC4C78
    .word gText_HarvestSpriteMiniGame_Harvest_Introduction
    .incbin "baserom_us.gba", 0xC4C94, 0xC4CAC - 0xC4C94
    .word gText_HarvestSpriteMiniGame_Harvest_Instructions
    .incbin "baserom_us.gba", 0xC4CB0, 0xC4CCC - 0xC4CB0
    .word gText_HarvestSpriteMiniGame_Harvest_FatigueWarning
    .incbin "baserom_us.gba", 0xC4CD0, 0xC4CF8 - 0xC4CD0
    .word gText_HarvestSpriteMiniGame_Harvest_RestInstructions
    .incbin "baserom_us.gba", 0xC4CFC, 0xC4D40 - 0xC4CFC
    .word gText_HarvestSpriteMiniGame_Harvest_UnderstandQuestion
    .word gText_HarvestSpriteMiniGame_Harvest_UnderstandYes
    .word gText_HarvestSpriteMiniGame_Harvest_UnderstandAgain
    .incbin "baserom_us.gba", 0xC4D4C, 0xC4D74 - 0xC4D4C
    .word gText_HarvestSpriteMiniGame_Harvest_Start
    .incbin "baserom_us.gba", 0xC4D78, 0xC50EC - 0xC4D78
    .word gText_HarvestSpriteMiniGame_Harvest_ScorePrefix
    .word gText_HarvestSpriteMiniGame_Harvest_ScoreResultSuffix
    .incbin "baserom_us.gba", 0xC50F4, 0xC633C - 0xC50F4
    .word gText_HarvestSpriteMiniGame_Harvest_ScoreSummary
    .incbin "baserom_us.gba", 0xC6340, 0xC6918 - 0xC6340
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_us.gba", 0xC691C, 0xC6940 - 0xC691C
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_us.gba", 0xC6944, 0xC6968 - 0xC6944
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_us.gba", 0xC696C, 0xC698C - 0xC696C
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_us.gba", 0xC6990, 0xC69BC - 0xC6990
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_us.gba", 0xC69C0, 0xC69E0 - 0xC69C0
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_us.gba", 0xC69E4, 0xC6A0C - 0xC69E4
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_us.gba", 0xC6A10, 0xC6A34 - 0xC6A10
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_us.gba", 0xC6A38, 0xC6A68 - 0xC6A38
    .word gHarvestingSpriteAnimationOffsets
    .incbin "baserom_us.gba", 0xC6A6C, 0xC6A84 - 0xC6A6C
    .word gHarvestingInstructionPortraits
    .incbin "baserom_us.gba", 0xC6A88, 0xC70E0 - 0xC6A88
    .word gMinigameStartBannerArchive
    .word gMinigamePauseBannerArchive
    .incbin "baserom_us.gba", 0xC70E8, 0xC70EC - 0xC70E8
    .word gMinigameGoldenSwirlArchive
    .word gActorIndexedResourceArchive
    .incbin "baserom_us.gba", 0xC70F4, 0xC70F8 - 0xC70F4
    .word gWateringMinigameSoilTileArchive
    .word gWateringMinigameSeedlingArchive
    .incbin "baserom_us.gba", 0xC7100, 0xC7104 - 0xC7100
    .word gCharacterEmotionBubbleArchive
    .word gMinigameClearBannerArchive
    .incbin "baserom_us.gba", 0xC710C, 0xC7110 - 0xC710C
    .word gMinigameMissBannerArchive
    .incbin "baserom_us.gba", 0xC7114, 0xC75D0 - 0xC7114
    .word gWateringMinigameBg2TilemapLz
    .word gWateringMinigameBg1TilemapLz
    .word gWateringMinigameBgTilesLz
    .word gWateringMinigameBgPalettes
    .incbin "baserom_us.gba", 0xC75E0, 0xC7704 - 0xC75E0
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0xC7708, 0xC9A6C - 0xC7708
    .word gWateringInstructionPortraitOrder
    .incbin "baserom_us.gba", 0xC9A70, 0xC9B24 - 0xC9A70
    .word gWateringMinigameDifficulties
    .incbin "baserom_us.gba", 0xC9B28, 0xC9F2C - 0xC9B28
    .word gText_HarvestSpriteMiniGame_Watering_ExplanationQuestion
    .word gText_HarvestSpriteMiniGame_Watering_Yes
    .word gText_HarvestSpriteMiniGame_Watering_No
    .incbin "baserom_us.gba", 0xC9F38, 0xC9F4C - 0xC9F38
    .word gText_HarvestSpriteMiniGame_Watering_Introduction
    .incbin "baserom_us.gba", 0xC9F50, 0xC9F64 - 0xC9F50
    .word gText_HarvestSpriteMiniGame_Watering_Instructions
    .incbin "baserom_us.gba", 0xC9F68, 0xC9F7C - 0xC9F68
    .word gText_HarvestSpriteMiniGame_Watering_SuccessInstructions
    .incbin "baserom_us.gba", 0xC9F80, 0xC9F94 - 0xC9F80
    .word gText_HarvestSpriteMiniGame_Watering_MistakeWarning
    .incbin "baserom_us.gba", 0xC9F98, 0xC9FB8 - 0xC9F98
    .word gText_HarvestSpriteMiniGame_Watering_UnderstandQuestion
    .word gText_HarvestSpriteMiniGame_Watering_UnderstandYes
    .word gText_HarvestSpriteMiniGame_Watering_UnderstandAgain
    .incbin "baserom_us.gba", 0xC9FC4, 0xC9FD8 - 0xC9FC4
    .word gText_HarvestSpriteMiniGame_Watering_Start
    .incbin "baserom_us.gba", 0xC9FDC, 0xCB150 - 0xC9FDC
    .word gText_HarvestSpriteMiniGame_Watering_ScorePrefix
    .word gText_HarvestSpriteMiniGame_Watering_ScoreResultSuffix
    .incbin "baserom_us.gba", 0xCB158, 0xCB3E8 - 0xCB158
    .word gWateringMinigameDifficulties
    .incbin "baserom_us.gba", 0xCB3EC, 0xCD0A4 - 0xCB3EC
    .word gText_HarvestSpriteMiniGame_Watering_ScoreSummary
    .incbin "baserom_us.gba", 0xCD0A8, 0xCD9AC - 0xCD0A8
    .word gWateringMinigameDifficulties
    .incbin "baserom_us.gba", 0xCD9B0, 0xCDA54 - 0xCD9B0
    .word gWateringSpriteMotionResourceIndices
    .incbin "baserom_us.gba", 0xCDA58, 0xCDA6C - 0xCDA58
    .word gWateringInstructionPortraits
    .incbin "baserom_us.gba", 0xCDA70, 0xCDEF8 - 0xCDA70
    .word gFarmDegreeLabels
    .incbin "baserom_us.gba", 0xCDEFC, 0xD0020 - 0xCDEFC
    .word gUiNavigationArrowArchive
    .incbin "baserom_us.gba", 0xD0024, 0xD0028 - 0xD0024
    .word gUiHandCursorArchive
    .incbin "baserom_us.gba", 0xD002C, 0xD0030 - 0xD002C
    .word gShopQuantityArrowArchive
    .incbin "baserom_us.gba", 0xD0034, 0xD04B0 - 0xD0034
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0xD04B8, 0xD04BC - 0xD04B8
    .word gUiSharedPalette
    .incbin "baserom_us.gba", 0xD04C0, 0xD04CC - 0xD04C0
    .word gShopDigitGlyphs
    .incbin "baserom_us.gba", 0xD04D0, 0xD04D4 - 0xD04D0
    .word gText_ShopCommon_GoldUnit
    .incbin "baserom_us.gba", 0xD04D8, 0xD0644 - 0xD04D8
    .word gFarmStatusCreatureIcon11Tiles
    .incbin "baserom_us.gba", 0xD0648, 0xD0770 - 0xD0648
    .word gFarmStatusCreatureIcon11Palette
    .incbin "baserom_us.gba", 0xD0774, 0xD24BC - 0xD0774
    .word gUiNumberGlyphTiles
    .incbin "baserom_us.gba", 0xD24C0, 0xD2ED4 - 0xD24C0
    .word gMenuGridTilePositions
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD2EDC, 0xD3318 - 0xD2EDC
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD331C, 0xD3624 - 0xD331C
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD3628, 0xD36BC - 0xD3628
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD36C0, 0xD3740 - 0xD36C0
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0xD3744, 0xD37D0 - 0xD3744
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD37D4, 0xD3AB0 - 0xD37D4
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0xD3AB4, 0xD3D90 - 0xD3AB4
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0xD3D94, 0xD3E14 - 0xD3D94
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0xD3E18, 0xD3E2C - 0xD3E18
    .word gMenuGridPositions + 4
    .incbin "baserom_us.gba", 0xD3E30, 0xD3E38 - 0xD3E30
    .word gMenuGridPositions
    .incbin "baserom_us.gba", 0xD3E3C, 0xD4170 - 0xD3E3C
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0xD4174, 0xD417C - 0xD4174
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD4180, 0xD43EC - 0xD4180
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD43F0, 0xD43F4 - 0xD43F0
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0xD43F8, 0xD44D8 - 0xD43F8
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD44DC, 0xD47E0 - 0xD44DC
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD47E4, 0xD4AC8 - 0xD47E4
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD4ACC, 0xD4B38 - 0xD4ACC
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD4B3C, 0xD4E28 - 0xD4B3C
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0xD4E2C, 0xD5118 - 0xD4E2C
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0xD511C, 0xD51B0 - 0xD511C
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0xD51B4, 0xD5214 - 0xD51B4
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0xD5218, 0xD523C - 0xD5218
    .word gMenuGridPositions + 4
    .incbin "baserom_us.gba", 0xD5240, 0xD525C - 0xD5240
    .word gMenuGridPositions
    .incbin "baserom_us.gba", 0xD5260, 0xD5308 - 0xD5260
    .word gMenuSelectionHighlightArchive
    .incbin "baserom_us.gba", 0xD530C, 0xD5438 - 0xD530C
    .word gUiSharedPalette
    .word gUiSharedTiles
    .word gUiSharedTileByteCount
    .incbin "baserom_us.gba", 0xD5444, 0xD5450 - 0xD5444
    .word gUiNumberGlyphTiles
    .incbin "baserom_us.gba", 0xD5454, 0xD5688 - 0xD5454
    .word gMenuGridTilePositions
    .incbin "baserom_us.gba", 0xD568C, 0xD5698 - 0xD568C
    .word gMenuGridTilePositions + 4
    .incbin "baserom_us.gba", 0xD569C, 0xD572C - 0xD569C
    .word gUiHandCursorArchive
    .incbin "baserom_us.gba", 0xD5730, 0xD5764 - 0xD5730
    .word gMenuGridNavigation
    .incbin "baserom_us.gba", 0xD5768, 0xD57B0 - 0xD5768
    .word gMenuGridNavigation
    .incbin "baserom_us.gba", 0xD57B4, 0xD57F0 - 0xD57B4
    .word gMenuGridNavigation
    .incbin "baserom_us.gba", 0xD57F4, 0xD582C - 0xD57F4
    .word gMenuGridNavigation
    .incbin "baserom_us.gba", 0xD5830, 0xD5890 - 0xD5830
    .word gMenuGridNavigation + 4
    .incbin "baserom_us.gba", 0xD5894, 0xD58E8 - 0xD5894
    .word gMenuGridNavigation + 4
    .incbin "baserom_us.gba", 0xD58EC, 0xD5938 - 0xD58EC
    .word gMenuGridNavigation
    .incbin "baserom_us.gba", 0xD593C, 0xD5A04 - 0xD593C
    .word gMenuGridNavigation
    .incbin "baserom_us.gba", 0xD5A08, 0xD60C4 - 0xD5A08
    .word gUiNavigationArrowArchive
    .incbin "baserom_us.gba", 0xD60C8, 0xD696C - 0xD60C8
    .word gMenuSelectionHighlightArchive
    .incbin "baserom_us.gba", 0xD6970, 0xD6F8C - 0xD6970
    .word gText_ToolStatus_GemOfTruth
    .word gText_ToolStatus_EnergyLabel
    .word gText_ToolStatus_ValueSeparator
    .word gText_ToolStatus_EnergyFatigueLineBreak
    .word gText_ToolStatus_FatigueLabel
    .word gText_ToolStatus_FatigueMaximum
    .incbin "baserom_us.gba", 0xD6FA4, 0xD7028 - 0xD6FA4
    .word gText_ToolStatus_PedometerLabel
    .word gText_ToolStatus_PedometerStepsSuffix
    .incbin "baserom_us.gba", 0xD7030, 0xD71A0 - 0xD7030
    .word gText_ToolStatus_RemainingSquaresSuffix
    .incbin "baserom_us.gba", 0xD71A4, 0xD726C - 0xD71A4
    .word gText_ToolStatus_RemainingSquaresSuffix
    .incbin "baserom_us.gba", 0xD7270, 0xD7374 - 0xD7270
    .word gItemStatusWrappedAsPresentTextRef
    .incbin "baserom_us.gba", 0xD7378, 0xD73A4 - 0xD7378
    .word gText_AnimalStatus_Dog
    .incbin "baserom_us.gba", 0xD73A8, 0xD73F0 - 0xD73A8
    .word gText_AnimalStatus_Puppy
    .incbin "baserom_us.gba", 0xD73F4, 0xD7418 - 0xD73F4
    .word gText_AnimalStatus_Chicken
    .incbin "baserom_us.gba", 0xD741C, 0xD7494 - 0xD741C
    .word gText_AnimalStatus_Chick
    .word gText_AnimalStatus_Sick
    .incbin "baserom_us.gba", 0xD749C, 0xD74E0 - 0xD749C
    .word gText_AnimalStatus_Unhappy
    .incbin "baserom_us.gba", 0xD74E4, 0xD7518 - 0xD74E4
    .word gText_AnimalStatus_Healthy
    .incbin "baserom_us.gba", 0xD751C, 0xD7630 - 0xD751C
    .word gText_ItemStatus_BasketName
    .incbin "baserom_us.gba", 0xD7634, 0xD7638 - 0xD7634
    .word gText_ItemStatus_BasketDescription
    .word gText_ItemStatus_BasketHoldingPrefix
    .word gText_ItemStatus_BasketHoldingSuffix
    .incbin "baserom_us.gba", 0xD7644, 0xD770C - 0xD7644
    .word gItemStatusWrappedAsPresentTextRef
    .incbin "baserom_us.gba", 0xD7710, 0xD77B0 - 0xD7710
    .word gFarmDayPalette
    .word gFarmSpringPalette
    .incbin "baserom_us.gba", 0xD77B8, 0xD78D4 - 0xD77B8
    .word gFarmNonWinterFieldBaseTiles
    .incbin "baserom_us.gba", 0xD78D8, 0xD79D4 - 0xD78D8
    .word gFarmSpringFieldDetailTiles
    .incbin "baserom_us.gba", 0xD79D8, 0xD7DEC - 0xD79D8
    .global InitializeGameHeap
    .thumb_func
InitializeGameHeap:
    .incbin "baserom_us.gba", 0xD7DEC, 0xD7E04 - 0xD7DEC
    .global malloc
    .thumb_func
malloc:
    .incbin "baserom_us.gba", 0xD7E04, 0xD7E6C - 0xD7E04
    .global free
    .thumb_func
free:
    .incbin "baserom_us.gba", 0xD7E6C, 0xD89C4 - 0xD7E6C
    .word gFontSpecialGlyphBlocks
    .incbin "baserom_us.gba", 0xD89C8, 0xD8A40 - 0xD89C8
    .word gFontSpecialGlyphC3
    .incbin "baserom_us.gba", 0xD8A44, 0xD8A60 - 0xD8A44
    .word gFontSingleByteGlyphIndices
    .incbin "baserom_us.gba", 0xD8A64, 0xD8AA4 - 0xD8A64
    .word gFontShiftJisGlyphIndices
    .word gFontDoubleWidthGlyphData
    .incbin "baserom_us.gba", 0xD8AAC, 0xD8AC4 - 0xD8AAC
    .word gFontSingleWidthGlyphData
    .incbin "baserom_us.gba", 0xD8AC8, 0xD8AE4 - 0xD8AC8
    .global WriteHardwareDmaRegisters
    .thumb_func
WriteHardwareDmaRegisters:
    .incbin "baserom_us.gba", 0xD8AE4, 0xD8AF0 - 0xD8AE4
    .global __divsi3
    .thumb_func
__divsi3:
    .incbin "baserom_us.gba", 0xD8AF0, 0xD8AF8 - 0xD8AF0
    .global __modsi3
    .thumb_func
__modsi3:
    .incbin "baserom_us.gba", 0xD8AF8, 0xD8B02 - 0xD8AF8
    .global __udivsi3
    .thumb_func
__udivsi3:
    .incbin "baserom_us.gba", 0xD8B02, 0xD8B76 - 0xD8B02
    .global __umodsi3
    .thumb_func
__umodsi3:
    .incbin "baserom_us.gba", 0xD8B76, 0xD8C34 - 0xD8B76
    .global ExchangeInterruptHandler
    .thumb_func
ExchangeInterruptHandler:
    .incbin "baserom_us.gba", 0xD8C34, 0xD8C44 - 0xD8C34
    .global ExchangeInterruptNestingMask
    .thumb_func
ExchangeInterruptNestingMask:
    .incbin "baserom_us.gba", 0xD8C44, 0xD8C54 - 0xD8C44
    .global Unpack
    .thumb_func
Unpack:
    .incbin "baserom_us.gba", 0xD8C54, 0xD8E0C - 0xD8C54
    .global rand
    .thumb_func
rand:
    .incbin "baserom_us.gba", 0xD8E0C, 0xD95F4 - 0xD8E0C
    .global RealClear64byte
    .thumb_func
RealClear64byte:
    .incbin "baserom_us.gba", 0xD95F4, 0xD960C - 0xD95F4
    .global RealClearChain
    .thumb_func
RealClearChain:
    .incbin "baserom_us.gba", 0xD960C, 0xD962C - 0xD960C
    .global ply_fine
    .thumb_func
ply_fine:
    .incbin "baserom_us.gba", 0xD962C, 0xD968C - 0xD962C
    .word gMPlayJumpTableTemplate
    .incbin "baserom_us.gba", 0xD9690, 0xD969C - 0xD9690
    .global ply_goto
    .thumb_func
ply_goto:
    .incbin "baserom_us.gba", 0xD969C, 0xD96BC - 0xD969C
    .global ply_patt
    .thumb_func
ply_patt:
    .incbin "baserom_us.gba", 0xD96BC, 0xD96D8 - 0xD96BC
    .global ply_pend
    .thumb_func
ply_pend:
    .incbin "baserom_us.gba", 0xD96D8, 0xD96EC - 0xD96D8
    .global ply_rept
    .thumb_func
ply_rept:
    .incbin "baserom_us.gba", 0xD96EC, 0xD971C - 0xD96EC
    .global ply_prio
    .thumb_func
ply_prio:
    .incbin "baserom_us.gba", 0xD971C, 0xD9728 - 0xD971C
    .global ply_tempo
    .thumb_func
ply_tempo:
    .incbin "baserom_us.gba", 0xD9728, 0xD973C - 0xD9728
    .global ply_keysh
    .thumb_func
ply_keysh:
    .incbin "baserom_us.gba", 0xD973C, 0xD9750 - 0xD973C
    .global ply_voice
    .thumb_func
ply_voice:
    .incbin "baserom_us.gba", 0xD9750, 0xD9780 - 0xD9750
    .global ply_vol
    .thumb_func
ply_vol:
    .incbin "baserom_us.gba", 0xD9780, 0xD9794 - 0xD9780
    .global ply_pan
    .thumb_func
ply_pan:
    .incbin "baserom_us.gba", 0xD9794, 0xD97A8 - 0xD9794
    .global ply_bend
    .thumb_func
ply_bend:
    .incbin "baserom_us.gba", 0xD97A8, 0xD97BC - 0xD97A8
    .global ply_bendr
    .thumb_func
ply_bendr:
    .incbin "baserom_us.gba", 0xD97BC, 0xD97D0 - 0xD97BC
    .global ply_lfodl
    .thumb_func
ply_lfodl:
    .incbin "baserom_us.gba", 0xD97D0, 0xD97DC - 0xD97D0
    .global ply_modt
    .thumb_func
ply_modt:
    .incbin "baserom_us.gba", 0xD97DC, 0xD97F4 - 0xD97DC
    .global ply_tune
    .thumb_func
ply_tune:
    .incbin "baserom_us.gba", 0xD97F4, 0xD9808 - 0xD97F4
    .global ply_port
    .thumb_func
ply_port:
    .incbin "baserom_us.gba", 0xD9808, 0xD9820 - 0xD9808
    .global m4aSoundVSync
    .thumb_func
m4aSoundVSync:
    .incbin "baserom_us.gba", 0xD9820, 0xD9AC8 - 0xD9820
    .word gClockTable
    .incbin "baserom_us.gba", 0xD9ACC, 0xD9AD4 - 0xD9ACC
    .global TrackStop
    .thumb_func
TrackStop:
    .incbin "baserom_us.gba", 0xD9AD4, 0xD9D44 - 0xD9AD4
    .word gClockTable
    .global ply_endtie
    .thumb_func
ply_endtie:
    .incbin "baserom_us.gba", 0xD9D48, 0xD9DB0 - 0xD9D48
    .global ply_lfos
    .thumb_func
ply_lfos:
    .incbin "baserom_us.gba", 0xD9DB0, 0xD9DC4 - 0xD9DB0
    .global ply_mod
    .thumb_func
ply_mod:
    .incbin "baserom_us.gba", 0xD9DC4, 0xD9E34 - 0xD9DC4
    .word gScaleTable
    .word gFreqTable
    .incbin "baserom_us.gba", 0xD9E3C, 0xD9E7C - 0xD9E3C
    .global m4aSoundInit
    .thumb_func
m4aSoundInit:
    .incbin "baserom_us.gba", 0xD9E7C, 0xD9EDC - 0xD9E7C
    .word gSoundInfo
    .word gCgbChans
    .incbin "baserom_us.gba", 0xD9EE4, 0xD9EEC - 0xD9EE4
    .word gMusicPlayerTable
    .word gMPlayMemAccArea
    .global m4aSoundMain
    .thumb_func
m4aSoundMain:
    .incbin "baserom_us.gba", 0xD9EF4, 0xD9F00 - 0xD9EF4
    .global m4aSongNumStart
    .thumb_func
m4aSongNumStart:
    .incbin "baserom_us.gba", 0xD9F00, 0xD9F24 - 0xD9F00
    .word gMusicPlayerTable
    .word gSongTable
    .global m4aSongNumStartOrChange
    .thumb_func
m4aSongNumStartOrChange:
    .incbin "baserom_us.gba", 0xD9F2C, 0xD9F58 - 0xD9F2C
    .word gMusicPlayerTable
    .word gSongTable
    .incbin "baserom_us.gba", 0xD9F60, 0xD9F78 - 0xD9F60
    .global m4aSongNumStartOrContinue
    .thumb_func
m4aSongNumStartOrContinue:
    .incbin "baserom_us.gba", 0xD9F78, 0xD9FA4 - 0xD9F78
    .word gMusicPlayerTable
    .word gSongTable
    .incbin "baserom_us.gba", 0xD9FAC, 0xD9FCC - 0xD9FAC
    .global m4aSongNumStop
    .thumb_func
m4aSongNumStop:
    .incbin "baserom_us.gba", 0xD9FCC, 0xD9FF8 - 0xD9FCC
    .word gMusicPlayerTable
    .word gSongTable
    .global m4aSongNumContinue
    .thumb_func
m4aSongNumContinue:
    .incbin "baserom_us.gba", 0xDA000, 0xDA02C - 0xDA000
    .word gMusicPlayerTable
    .word gSongTable
    .global m4aMPlayAllStop
    .thumb_func
m4aMPlayAllStop:
    .incbin "baserom_us.gba", 0xDA034, 0xDA05C - 0xDA034
    .word gMusicPlayerTable
    .global m4aMPlayContinue
    .thumb_func
m4aMPlayContinue:
    .incbin "baserom_us.gba", 0xDA060, 0xDA06C - 0xDA060
    .global m4aMPlayAllContinue
    .thumb_func
m4aMPlayAllContinue:
    .incbin "baserom_us.gba", 0xDA06C, 0xDA094 - 0xDA06C
    .word gMusicPlayerTable
    .global m4aMPlayFadeOut
    .thumb_func
m4aMPlayFadeOut:
    .incbin "baserom_us.gba", 0xDA098, 0xDA0A8 - 0xDA098
    .global m4aMPlayFadeOutTemporarily
    .thumb_func
m4aMPlayFadeOutTemporarily:
    .incbin "baserom_us.gba", 0xDA0A8, 0xDA0C8 - 0xDA0A8
    .global m4aMPlayFadeIn
    .thumb_func
m4aMPlayFadeIn:
    .incbin "baserom_us.gba", 0xDA0C8, 0xDA0F0 - 0xDA0C8
    .global m4aMPlayImmInit
    .thumb_func
m4aMPlayImmInit:
    .incbin "baserom_us.gba", 0xDA0F0, 0xDA214 - 0xDA0F0
    .word gMPlayJumpTable
    .word ply_memacc
    .word ply_lfos
    .word ply_mod
    .word ply_xcmd
    .word ply_endtie
    .word SampleFreqSet
    .word TrackStop
    .word FadeOutBody
    .word TrkVolPitSet
    .word CgbSound
    .word CgbOscOff
    .word MidiKeyToCgbFreq
    .incbin "baserom_us.gba", 0xDA248, 0xDA36C - 0xDA248
    .word gMPlayJumpTable
    .incbin "baserom_us.gba", 0xDA370, 0xDA374 - 0xDA370
    .global SampleFreqSet
    .thumb_func
SampleFreqSet:
    .incbin "baserom_us.gba", 0xDA374, 0xDA3F8 - 0xDA374
    .word gPcmSamplesPerVBlankTable
    .incbin "baserom_us.gba", 0xDA3FC, 0xDA504 - 0xDA3FC
    .global m4aSoundVSyncOff
    .thumb_func
m4aSoundVSyncOff:
    .incbin "baserom_us.gba", 0xDA504, 0xDA580 - 0xDA504
    .global m4aSoundVSyncOn
    .thumb_func
m4aSoundVSyncOn:
    .incbin "baserom_us.gba", 0xDA580, 0xDA634 - 0xDA580
    .global m4aMPlayStart
    .thumb_func
m4aMPlayStart:
    .incbin "baserom_us.gba", 0xDA634, 0xDA718 - 0xDA634
    .global m4aMPlayStop
    .thumb_func
m4aMPlayStop:
    .incbin "baserom_us.gba", 0xDA718, 0xDA758 - 0xDA718
    .global FadeOutBody
    .thumb_func
FadeOutBody:
    .incbin "baserom_us.gba", 0xDA758, 0xDA820 - 0xDA758
    .global TrkVolPitSet
    .thumb_func
TrkVolPitSet:
    .incbin "baserom_us.gba", 0xDA820, 0xDA8D4 - 0xDA820
    .global MidiKeyToCgbFreq
    .thumb_func
MidiKeyToCgbFreq:
    .incbin "baserom_us.gba", 0xDA8D4, 0xDA908 - 0xDA8D4
    .word gNoiseTable
    .incbin "baserom_us.gba", 0xDA90C, 0xDA974 - 0xDA90C
    .word gCgbScaleTable
    .word gCgbFreqTable
    .global CgbOscOff
    .thumb_func
CgbOscOff:
    .incbin "baserom_us.gba", 0xDA97C, 0xDAA34 - 0xDA97C
    .global CgbSound
    .thumb_func
CgbSound:
    .incbin "baserom_us.gba", 0xDAA34, 0xDAE28 - 0xDAA34
    .word gCgb3Vol
    .incbin "baserom_us.gba", 0xDAE2C, 0xDAE80 - 0xDAE2C
    .global m4aMPlayTempoControl
    .thumb_func
m4aMPlayTempoControl:
    .incbin "baserom_us.gba", 0xDAE80, 0xDAEA8 - 0xDAE80
    .global m4aMPlayVolumeControl
    .thumb_func
m4aMPlayVolumeControl:
    .incbin "baserom_us.gba", 0xDAEA8, 0xDAF10 - 0xDAEA8
    .global m4aMPlayPitchControl
    .thumb_func
m4aMPlayPitchControl:
    .incbin "baserom_us.gba", 0xDAF10, 0xDAF84 - 0xDAF10
    .global m4aMPlayPanpotControl
    .thumb_func
m4aMPlayPanpotControl:
    .incbin "baserom_us.gba", 0xDAF84, 0xDB00C - 0xDAF84
    .global m4aMPlayModDepthSet
    .thumb_func
m4aMPlayModDepthSet:
    .incbin "baserom_us.gba", 0xDB00C, 0xDB080 - 0xDB00C
    .global m4aMPlayLFOSpeedSet
    .thumb_func
m4aMPlayLFOSpeedSet:
    .incbin "baserom_us.gba", 0xDB080, 0xDB0F4 - 0xDB080
    .global ply_memacc
    .thumb_func
ply_memacc:
    .incbin "baserom_us.gba", 0xDB0F4, 0xDB24C - 0xDB0F4
    .global ply_xcmd
    .thumb_func
ply_xcmd:
    .incbin "baserom_us.gba", 0xDB24C, 0xDB268 - 0xDB24C
    .word gXcmdTable
    .global ply_xxx
    .thumb_func
ply_xxx:
    .incbin "baserom_us.gba", 0xDB26C, 0xDB27C - 0xDB26C
    .word gMPlayJumpTable
    .global ply_xwave
    .thumb_func
ply_xwave:
    .incbin "baserom_us.gba", 0xDB280, 0xDB2C8 - 0xDB280
    .global ply_xtype
    .thumb_func
ply_xtype:
    .incbin "baserom_us.gba", 0xDB2C8, 0xDB2DC - 0xDB2C8
    .global ply_xatta
    .thumb_func
ply_xatta:
    .incbin "baserom_us.gba", 0xDB2DC, 0xDB2F0 - 0xDB2DC
    .global ply_xdeca
    .thumb_func
ply_xdeca:
    .incbin "baserom_us.gba", 0xDB2F0, 0xDB304 - 0xDB2F0
    .global ply_xsust
    .thumb_func
ply_xsust:
    .incbin "baserom_us.gba", 0xDB304, 0xDB318 - 0xDB304
    .global ply_xrele
    .thumb_func
ply_xrele:
    .incbin "baserom_us.gba", 0xDB318, 0xDB32C - 0xDB318
    .global ply_xiecv
    .thumb_func
ply_xiecv:
    .incbin "baserom_us.gba", 0xDB32C, 0xDB338 - 0xDB32C
    .global ply_xiecl
    .thumb_func
ply_xiecl:
    .incbin "baserom_us.gba", 0xDB338, 0xDB344 - 0xDB338
    .global ply_xleng
    .thumb_func
ply_xleng:
    .incbin "baserom_us.gba", 0xDB344, 0xDB358 - 0xDB344
    .global ply_xswee
    .thumb_func
ply_xswee:
    .incbin "baserom_us.gba", 0xDB358, 0xDB374 - 0xDB358
    .global CpuFastSet
    .thumb_func
CpuFastSet:
    .incbin "baserom_us.gba", 0xDB374, 0xDB378 - 0xDB374
    .global CpuSet
    .thumb_func
CpuSet:
    .incbin "baserom_us.gba", 0xDB378, 0xDB37C - 0xDB378
    .global IntrWait
    .thumb_func
IntrWait:
    .incbin "baserom_us.gba", 0xDB37C, 0xDB384 - 0xDB37C
    .global SoftReset
    .thumb_func
SoftReset:
    .incbin "baserom_us.gba", 0xDB384, 0xDB3C4 - 0xDB384
    .global ReadSramFast
    .thumb_func
ReadSramFast:
    .incbin "baserom_us.gba", 0xDB3C4, 0xDB4FC - 0xDB3C4
    .global WriteSramFastAndVerify
    .thumb_func
WriteSramFastAndVerify:
    .incbin "baserom_us.gba", 0xDB4FC, 0xDB534 - 0xDB4FC
    .global _call_via_r0
    .thumb_func
_call_via_r0:
    .incbin "baserom_us.gba", 0xDB534, 0xDB538 - 0xDB534
    .global _call_via_r1
    .thumb_func
_call_via_r1:
    .incbin "baserom_us.gba", 0xDB538, 0xDB53C - 0xDB538
    .global _call_via_r2
    .thumb_func
_call_via_r2:
    .incbin "baserom_us.gba", 0xDB53C, 0xDB540 - 0xDB53C
    .global _call_via_r3
    .thumb_func
_call_via_r3:
    .incbin "baserom_us.gba", 0xDB540, 0xDB544 - 0xDB540
    .global _call_via_r4
    .thumb_func
_call_via_r4:
    .incbin "baserom_us.gba", 0xDB544, 0xDB564 - 0xDB544
    .global _call_via_ip
    .thumb_func
_call_via_ip:
    .incbin "baserom_us.gba", 0xDB564, 0xDB570 - 0xDB564
    .global memcmp
    .thumb_func
memcmp:
    .incbin "baserom_us.gba", 0xDB570, 0xDB5BC - 0xDB570
    .global memcpy
    .thumb_func
memcpy:
    .incbin "baserom_us.gba", 0xDB5BC, 0xDB750 - 0xDB5BC
    .global strcpy
    .thumb_func
strcpy:
    .incbin "baserom_us.gba", 0xDB750, 0xDB7A0 - 0xDB750
    .global strlen
    .thumb_func
strlen:
    .incbin "baserom_us.gba", 0xDB7A0, 0xDB7E8 - 0xDB7A0
    .global RetryMemoryAllocation
    .thumb_func
RetryMemoryAllocation:
    .incbin "baserom_us.gba", 0xDB7E8, 0xDB810 - 0xDB7E8
.endif
