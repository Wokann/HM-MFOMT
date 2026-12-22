    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_22EntityVisualController
__vt_22EntityVisualController:
    .incbin "baserom_jp.gba", 0xEE630, 0xEE644 - 0xEE630
    .global __vt_21FarmingTutorialPlayer
__vt_21FarmingTutorialPlayer:
    .incbin "baserom_jp.gba", 0xEE644, 0xEE694 - 0xEE644
    .global __vt_37FarmingTutorialPlayerSpriteController
__vt_37FarmingTutorialPlayerSpriteController:
    .incbin "baserom_jp.gba", 0xEE694, 0xEE6A8 - 0xEE694
    .global __vt_11PlayerActor
__vt_11PlayerActor:
    .incbin "baserom_jp.gba", 0xEE6A8, 0xEE758 - 0xEE6A8
    .global __vt_22PlayerSpriteController
__vt_22PlayerSpriteController:
    .incbin "baserom_jp.gba", 0xEE758, 0xEE76C - 0xEE758
    .global __vt_25FarmingTutorialPlayerBase
__vt_25FarmingTutorialPlayerBase:
    .incbin "baserom_jp.gba", 0xEE76C, 0xEE7BC - 0xEE76C
    .global __vt_15PlayerActorBase
__vt_15PlayerActorBase:
    .incbin "baserom_jp.gba", 0xEE7BC, 0xEE86C - 0xEE7BC
    .global __vt_22GameSceneIndexedSprite
__vt_22GameSceneIndexedSprite:
    .incbin "baserom_jp.gba", 0xEE86C, 0xEE878 - 0xEE86C
    .global __vt_23ScriptVisualEffectActor
__vt_23ScriptVisualEffectActor:
    .incbin "baserom_jp.gba", 0xEE878, 0xEE8B4 - 0xEE878
    .global __vt_29DefaultEntitySpriteController
__vt_29DefaultEntitySpriteController:
    .incbin "baserom_jp.gba", 0xEE8B4, 0xEE8C8 - 0xEE8B4
    .global __vt_12AActorEntity
__vt_12AActorEntity:
    .incbin "baserom_jp.gba", 0xEE8C8, 0xEE904 - 0xEE8C8
    .global __vt_22EntitySpriteController
__vt_22EntitySpriteController:
    .incbin "baserom_jp.gba", 0xEE904, 0xEE918 - 0xEE904
    .global __vt_18HarvestSpriteActor
__vt_18HarvestSpriteActor:
    .incbin "baserom_jp.gba", 0xEE918, 0xEE954 - 0xEE918
    .global __vt_23HarvestSpriteController
__vt_23HarvestSpriteController:
    .incbin "baserom_jp.gba", 0xEE954, 0xEE968 - 0xEE954
    .global __vt_13ChildNpcActor
__vt_13ChildNpcActor:
    .incbin "baserom_jp.gba", 0xEE968, 0xEE9A8 - 0xEE968
    .global __vt_11VanNpcActor
__vt_11VanNpcActor:
    .incbin "baserom_jp.gba", 0xEE9A8, 0xEE9E8 - 0xEE9A8
    .global __vt_13KappaNpcActor
__vt_13KappaNpcActor:
    .incbin "baserom_jp.gba", 0xEE9E8, 0xEEA28 - 0xEE9E8
    .global __vt_22HarvestGoddessNpcActor
__vt_22HarvestGoddessNpcActor:
    .incbin "baserom_jp.gba", 0xEEA28, 0xEEA68 - 0xEEA28
    .global __vt_15GourmetNpcActor
__vt_15GourmetNpcActor:
    .incbin "baserom_jp.gba", 0xEEA68, 0xEEAA8 - 0xEEA68
    .global __vt_11WonNpcActor
__vt_11WonNpcActor:
    .incbin "baserom_jp.gba", 0xEEAA8, 0xEEAE8 - 0xEEAA8
    .global __vt_12ZackNpcActor
__vt_12ZackNpcActor:
    .incbin "baserom_jp.gba", 0xEEAE8, 0xEEB28 - 0xEEAE8
    .global __vt_12GotzNpcActor
__vt_12GotzNpcActor:
    .incbin "baserom_jp.gba", 0xEEB28, 0xEEB68 - 0xEEB28
    .global __vt_11KaiNpcActor
__vt_11KaiNpcActor:
    .incbin "baserom_jp.gba", 0xEEB68, 0xEEBA8 - 0xEEB68
    .global __vt_11AnnNpcActor
__vt_11AnnNpcActor:
    .incbin "baserom_jp.gba", 0xEEBA8, 0xEEBE8 - 0xEEBA8
    .global __vt_17LouOrRubyNpcActor
__vt_17LouOrRubyNpcActor:
    .incbin "baserom_jp.gba", 0xEEBE8, 0xEEC28 - 0xEEBE8
    .global __vt_12DougNpcActor
__vt_12DougNpcActor:
    .incbin "baserom_jp.gba", 0xEEC28, 0xEEC68 - 0xEEC28
    .global __vt_13CliffNpcActor
__vt_13CliffNpcActor:
    .incbin "baserom_jp.gba", 0xEEC68, 0xEECA8 - 0xEEC68
    .global __vt_14CarterNpcActor
__vt_14CarterNpcActor:
    .incbin "baserom_jp.gba", 0xEECA8, 0xEECE8 - 0xEECA8
    .global __vt_12ElliNpcActor
__vt_12ElliNpcActor:
    .incbin "baserom_jp.gba", 0xEECE8, 0xEED28 - 0xEECE8
    .global __vt_14DoctorNpcActor
__vt_14DoctorNpcActor:
    .incbin "baserom_jp.gba", 0xEED28, 0xEED68 - 0xEED28
    .global __vt_13KarenNpcActor
__vt_13KarenNpcActor:
    .incbin "baserom_jp.gba", 0xEED68, 0xEEDA8 - 0xEED68
    .global __vt_13SashaNpcActor
__vt_13SashaNpcActor:
    .incbin "baserom_jp.gba", 0xEEDA8, 0xEEDE8 - 0xEEDA8
    .global __vt_12JeffNpcActor
__vt_12JeffNpcActor:
    .incbin "baserom_jp.gba", 0xEEDE8, 0xEEE28 - 0xEEDE8
    .global __vt_11StuNpcActor
__vt_11StuNpcActor:
    .incbin "baserom_jp.gba", 0xEEE28, 0xEEE68 - 0xEEE28
    .global __vt_13EllenNpcActor
__vt_13EllenNpcActor:
    .incbin "baserom_jp.gba", 0xEEE68, 0xEEEA8 - 0xEEE68
    .global __vt_14HarrisNpcActor
__vt_14HarrisNpcActor:
    .incbin "baserom_jp.gba", 0xEEEA8, 0xEEEE8 - 0xEEEA8
    .global __vt_14ThomasNpcActor
__vt_14ThomasNpcActor:
    .incbin "baserom_jp.gba", 0xEEEE8, 0xEEF28 - 0xEEEE8
    .global __vt_12MaryNpcActor
__vt_12MaryNpcActor:
    .incbin "baserom_jp.gba", 0xEEF28, 0xEEF68 - 0xEEF28
    .global __vt_12AnnaNpcActor
__vt_12AnnaNpcActor:
    .incbin "baserom_jp.gba", 0xEEF68, 0xEEFA8 - 0xEEF68
    .global __vt_13BasilNpcActor
__vt_13BasilNpcActor:
    .incbin "baserom_jp.gba", 0xEEFA8, 0xEEFE8 - 0xEEFA8
    .global __vt_13MannaNpcActor
__vt_13MannaNpcActor:
    .incbin "baserom_jp.gba", 0xEEFE8, 0xEF028 - 0xEEFE8
    .global __vt_12DukeNpcActor
__vt_12DukeNpcActor:
    .incbin "baserom_jp.gba", 0xEF028, 0xEF068 - 0xEF028
    .global __vt_12GrayNpcActor
__vt_12GrayNpcActor:
    .incbin "baserom_jp.gba", 0xEF068, 0xEF0A8 - 0xEF068
    .global __vt_15SaibaraNpcActor
__vt_15SaibaraNpcActor:
    .incbin "baserom_jp.gba", 0xEF0A8, 0xEF0E8 - 0xEF0A8
    .global __vt_11MayNpcActor
__vt_11MayNpcActor:
    .incbin "baserom_jp.gba", 0xEF0E8, 0xEF128 - 0xEF0E8
    .global __vt_14BarleyNpcActor
__vt_14BarleyNpcActor:
    .incbin "baserom_jp.gba", 0xEF128, 0xEF168 - 0xEF128
    .global __vt_14PopuriNpcActor
__vt_14PopuriNpcActor:
    .incbin "baserom_jp.gba", 0xEF168, 0xEF1A8 - 0xEF168
    .global __vt_12RickNpcActor
__vt_12RickNpcActor:
    .incbin "baserom_jp.gba", 0xEF1A8, 0xEF1E8 - 0xEF1A8
    .global __vt_14LilliaNpcActor
__vt_14LilliaNpcActor:
    .incbin "baserom_jp.gba", 0xEF1E8, 0xEF228 - 0xEF1E8
    .global __vt_10ANpcEntity
__vt_10ANpcEntity:
    .incbin "baserom_jp.gba", 0xEF228, 0xEF268 - 0xEF228
    .global __vt_24InnSecondFloorRoamingNpc
__vt_24InnSecondFloorRoamingNpc:
    .incbin "baserom_jp.gba", 0xEF268, 0xEF2AC - 0xEF268
    .global __vt_25YodelRanchHouseRoamingNpc
__vt_25YodelRanchHouseRoamingNpc:
    .incbin "baserom_jp.gba", 0xEF2AC, 0xEF2F0 - 0xEF2AC
    .global __vt_20SouthTownRoamingNpc2
__vt_20SouthTownRoamingNpc2:
    .incbin "baserom_jp.gba", 0xEF2F0, 0xEF334 - 0xEF2F0
    .global __vt_20SouthTownRoamingNpc1
__vt_20SouthTownRoamingNpc1:
    .incbin "baserom_jp.gba", 0xEF334, 0xEF378 - 0xEF334
    .global __vt_15RoamingNpcActor
__vt_15RoamingNpcActor:
    .incbin "baserom_jp.gba", 0xEF378, 0xEF3BC - 0xEF378
    .global __vt_27EntityEventEffectController
__vt_27EntityEventEffectController:
    .incbin "baserom_jp.gba", 0xEF3BC, 0xEF3D0 - 0xEF3BC
    .global __vt_21EntityEventEffectHost
__vt_21EntityEventEffectHost:
    .incbin "baserom_jp.gba", 0xEF3D0, 0xEF404 - 0xEF3D0
    .global __vt_13DogBallEntity
__vt_13DogBallEntity:
    .incbin "baserom_jp.gba", 0xEF404, 0xEF438 - 0xEF404
    .global __vt_23DogBallVisualController
__vt_23DogBallVisualController:
    .incbin "baserom_jp.gba", 0xEF438, 0xEF44C - 0xEF438
    .global __vt_20ShippingBasketEntity
__vt_20ShippingBasketEntity:
    .incbin "baserom_jp.gba", 0xEF44C, 0xEF480 - 0xEF44C
    .global __vt_30ShippingBasketVisualController
__vt_30ShippingBasketVisualController:
    .incbin "baserom_jp.gba", 0xEF480, 0xEF494 - 0xEF480
    .global __vt_13CoopEggEntity
__vt_13CoopEggEntity:
    .incbin "baserom_jp.gba", 0xEF494, 0xEF4C8 - 0xEF494
    .global __vt_23CoopEggVisualController
__vt_23CoopEggVisualController:
    .incbin "baserom_jp.gba", 0xEF4C8, 0xEF4DC - 0xEF4C8
    .global __vt_13WildDogState4
__vt_13WildDogState4:
    .incbin "baserom_jp.gba", 0xEF4DC, 0xEF4EC - 0xEF4DC
    .global __vt_13WildDogState3
__vt_13WildDogState3:
    .incbin "baserom_jp.gba", 0xEF4EC, 0xEF4FC - 0xEF4EC
    .global __vt_13WildDogState2
__vt_13WildDogState2:
    .incbin "baserom_jp.gba", 0xEF4FC, 0xEF50C - 0xEF4FC
    .global __vt_13WildDogState1
__vt_13WildDogState1:
    .incbin "baserom_jp.gba", 0xEF50C, 0xEF51C - 0xEF50C
    .global __vt_13WildDogState0
__vt_13WildDogState0:
    .incbin "baserom_jp.gba", 0xEF51C, 0xEF52C - 0xEF51C
    .global __vt_12WildDogActor
__vt_12WildDogActor:
    .incbin "baserom_jp.gba", 0xEF52C, 0xEF5B8 - 0xEF52C
    .global __vt_18WorldAmbientEntity
__vt_18WorldAmbientEntity:
    .incbin "baserom_jp.gba", 0xEF5B8, 0xEF5EC - 0xEF5B8
    .global __vt_23WorldAmbientBrownInsect
__vt_23WorldAmbientBrownInsect:
    .incbin "baserom_jp.gba", 0xEF5EC, 0xEF604 - 0xEF5EC
    .global __vt_22WorldAmbientBlueInsect
__vt_22WorldAmbientBlueInsect:
    .incbin "baserom_jp.gba", 0xEF604, 0xEF61C - 0xEF604
    .global __vt_17WorldAmbientSnake
__vt_17WorldAmbientSnake:
    .incbin "baserom_jp.gba", 0xEF61C, 0xEF634 - 0xEF61C
    .global __vt_18WorldAmbientRabbit
__vt_18WorldAmbientRabbit:
    .incbin "baserom_jp.gba", 0xEF634, 0xEF64C - 0xEF634
    .global __vt_15WorldAmbientFox
__vt_15WorldAmbientFox:
    .incbin "baserom_jp.gba", 0xEF64C, 0xEF664 - 0xEF64C
    .global __vt_18WorldAmbientMonkey
__vt_18WorldAmbientMonkey:
    .incbin "baserom_jp.gba", 0xEF664, 0xEF67C - 0xEF664
    .global __vt_26WorldAmbientPerchingInsect
__vt_26WorldAmbientPerchingInsect:
    .incbin "baserom_jp.gba", 0xEF67C, 0xEF694 - 0xEF67C
    .global __vt_26WorldAmbientWhiteButterfly
__vt_26WorldAmbientWhiteButterfly:
    .incbin "baserom_jp.gba", 0xEF694, 0xEF6AC - 0xEF694
    .global __vt_19WorldAmbientLadybug
__vt_19WorldAmbientLadybug:
    .incbin "baserom_jp.gba", 0xEF6AC, 0xEF6C4 - 0xEF6AC
    .global __vt_21WorldAmbientDragonfly
__vt_21WorldAmbientDragonfly:
    .incbin "baserom_jp.gba", 0xEF6C4, 0xEF6DC - 0xEF6C4
    .global __vt_15WorldAmbientBee
__vt_15WorldAmbientBee:
    .incbin "baserom_jp.gba", 0xEF6DC, 0xEF6F4 - 0xEF6DC
    .global __vt_20WorldAmbientSquirrel
__vt_20WorldAmbientSquirrel:
    .incbin "baserom_jp.gba", 0xEF6F4, 0xEF70C - 0xEF6F4
    .global __vt_18WorldAmbientSprite
__vt_18WorldAmbientSprite:
    .incbin "baserom_jp.gba", 0xEF70C, 0xEF738 - 0xEF70C
    .global __vt_22GameSceneTextVariables
__vt_22GameSceneTextVariables:
    .incbin "baserom_jp.gba", 0xEF738, 0xEF758 - 0xEF738
    .global __vt_20FarmingTutorialScene.15HardwareContext
__vt_20FarmingTutorialScene.15HardwareContext:
    .incbin "baserom_jp.gba", 0xEF758, 0xEF764 - 0xEF758
    .global __vt_20FarmingTutorialScene.13AScriptEngine
__vt_20FarmingTutorialScene.13AScriptEngine:
    .incbin "baserom_jp.gba", 0xEF764, 0xEF778 - 0xEF764
    .global __vt_20FarmingTutorialScene
__vt_20FarmingTutorialScene:
    .incbin "baserom_jp.gba", 0xEF778, 0xEF788 - 0xEF778
    .global __vt_24FarmingTutorialSceneBase
__vt_24FarmingTutorialSceneBase:
    .incbin "baserom_jp.gba", 0xEF788, 0xEF798 - 0xEF788
    .global __vt_25FarmingTutorialTransition
__vt_25FarmingTutorialTransition:
    .incbin "baserom_jp.gba", 0xEF798, 0xEF7A8 - 0xEF798
    .global __vt_25UiTextWindowBorderCommand
__vt_25UiTextWindowBorderCommand:
    .incbin "baserom_jp.gba", 0xEF7A8, 0xEF7B8 - 0xEF7A8
    .global __vt_29UiTextWindowTileUploadCommand
__vt_29UiTextWindowTileUploadCommand:
    .incbin "baserom_jp.gba", 0xEF7B8, 0xEF7C8 - 0xEF7B8
    .global __vt_13ControlWidget
__vt_13ControlWidget:
    .incbin "baserom_jp.gba", 0xEF7C8, 0xEF7F4 - 0xEF7C8
    .global __vt_14MainMenuWidget
__vt_14MainMenuWidget:
    .incbin "baserom_jp.gba", 0xEF7F4, 0xEF820 - 0xEF7F4
    .global __vt_19HardwareDmaCopyLink
__vt_19HardwareDmaCopyLink:
    .incbin "baserom_jp.gba", 0xEF820, 0xEF830 - 0xEF820
    .global __vt_23MapClockStatusHudWidget
__vt_23MapClockStatusHudWidget:
    .incbin "baserom_jp.gba", 0xEF830, 0xEF860 - 0xEF830
    .global __vt_13AScriptEngine
__vt_13AScriptEngine:
    .incbin "baserom_jp.gba", 0xEF860, 0xEF874 - 0xEF860
    .global __vt_12ScriptEngine
__vt_12ScriptEngine:
    .incbin "baserom_jp.gba", 0xEF874, 0xEF8A8 - 0xEF874
.else
    .global __vt_22EntityVisualController
__vt_22EntityVisualController:
    .incbin "baserom_us.gba", 0xEEB20, 0xEEB34 - 0xEEB20
    .global __vt_21FarmingTutorialPlayer
__vt_21FarmingTutorialPlayer:
    .incbin "baserom_us.gba", 0xEEB34, 0xEEB84 - 0xEEB34
    .global __vt_37FarmingTutorialPlayerSpriteController
__vt_37FarmingTutorialPlayerSpriteController:
    .incbin "baserom_us.gba", 0xEEB84, 0xEEB98 - 0xEEB84
    .global __vt_11PlayerActor
__vt_11PlayerActor:
    .incbin "baserom_us.gba", 0xEEB98, 0xEEC48 - 0xEEB98
    .global __vt_22PlayerSpriteController
__vt_22PlayerSpriteController:
    .incbin "baserom_us.gba", 0xEEC48, 0xEEC5C - 0xEEC48
    .global __vt_25FarmingTutorialPlayerBase
__vt_25FarmingTutorialPlayerBase:
    .incbin "baserom_us.gba", 0xEEC5C, 0xEECAC - 0xEEC5C
    .global __vt_15PlayerActorBase
__vt_15PlayerActorBase:
    .incbin "baserom_us.gba", 0xEECAC, 0xEED5C - 0xEECAC
    .global __vt_22GameSceneIndexedSprite
__vt_22GameSceneIndexedSprite:
    .incbin "baserom_us.gba", 0xEED5C, 0xEED68 - 0xEED5C
    .global __vt_23ScriptVisualEffectActor
__vt_23ScriptVisualEffectActor:
    .incbin "baserom_us.gba", 0xEED68, 0xEEDA4 - 0xEED68
    .global __vt_29DefaultEntitySpriteController
__vt_29DefaultEntitySpriteController:
    .incbin "baserom_us.gba", 0xEEDA4, 0xEEDB8 - 0xEEDA4
    .global __vt_12AActorEntity
__vt_12AActorEntity:
    .incbin "baserom_us.gba", 0xEEDB8, 0xEEDF4 - 0xEEDB8
    .global __vt_22EntitySpriteController
__vt_22EntitySpriteController:
    .incbin "baserom_us.gba", 0xEEDF4, 0xEEE08 - 0xEEDF4
    .global __vt_18HarvestSpriteActor
__vt_18HarvestSpriteActor:
    .incbin "baserom_us.gba", 0xEEE08, 0xEEE44 - 0xEEE08
    .global __vt_23HarvestSpriteController
__vt_23HarvestSpriteController:
    .incbin "baserom_us.gba", 0xEEE44, 0xEEE58 - 0xEEE44
    .global __vt_13ChildNpcActor
__vt_13ChildNpcActor:
    .incbin "baserom_us.gba", 0xEEE58, 0xEEE98 - 0xEEE58
    .global __vt_11VanNpcActor
__vt_11VanNpcActor:
    .incbin "baserom_us.gba", 0xEEE98, 0xEEED8 - 0xEEE98
    .global __vt_13KappaNpcActor
__vt_13KappaNpcActor:
    .incbin "baserom_us.gba", 0xEEED8, 0xEEF18 - 0xEEED8
    .global __vt_22HarvestGoddessNpcActor
__vt_22HarvestGoddessNpcActor:
    .incbin "baserom_us.gba", 0xEEF18, 0xEEF58 - 0xEEF18
    .global __vt_15GourmetNpcActor
__vt_15GourmetNpcActor:
    .incbin "baserom_us.gba", 0xEEF58, 0xEEF98 - 0xEEF58
    .global __vt_11WonNpcActor
__vt_11WonNpcActor:
    .incbin "baserom_us.gba", 0xEEF98, 0xEEFD8 - 0xEEF98
    .global __vt_12ZackNpcActor
__vt_12ZackNpcActor:
    .incbin "baserom_us.gba", 0xEEFD8, 0xEF018 - 0xEEFD8
    .global __vt_12GotzNpcActor
__vt_12GotzNpcActor:
    .incbin "baserom_us.gba", 0xEF018, 0xEF058 - 0xEF018
    .global __vt_11KaiNpcActor
__vt_11KaiNpcActor:
    .incbin "baserom_us.gba", 0xEF058, 0xEF098 - 0xEF058
    .global __vt_11AnnNpcActor
__vt_11AnnNpcActor:
    .incbin "baserom_us.gba", 0xEF098, 0xEF0D8 - 0xEF098
    .global __vt_17LouOrRubyNpcActor
__vt_17LouOrRubyNpcActor:
    .incbin "baserom_us.gba", 0xEF0D8, 0xEF118 - 0xEF0D8
    .global __vt_12DougNpcActor
__vt_12DougNpcActor:
    .incbin "baserom_us.gba", 0xEF118, 0xEF158 - 0xEF118
    .global __vt_13CliffNpcActor
__vt_13CliffNpcActor:
    .incbin "baserom_us.gba", 0xEF158, 0xEF198 - 0xEF158
    .global __vt_14CarterNpcActor
__vt_14CarterNpcActor:
    .incbin "baserom_us.gba", 0xEF198, 0xEF1D8 - 0xEF198
    .global __vt_12ElliNpcActor
__vt_12ElliNpcActor:
    .incbin "baserom_us.gba", 0xEF1D8, 0xEF218 - 0xEF1D8
    .global __vt_14DoctorNpcActor
__vt_14DoctorNpcActor:
    .incbin "baserom_us.gba", 0xEF218, 0xEF258 - 0xEF218
    .global __vt_13KarenNpcActor
__vt_13KarenNpcActor:
    .incbin "baserom_us.gba", 0xEF258, 0xEF298 - 0xEF258
    .global __vt_13SashaNpcActor
__vt_13SashaNpcActor:
    .incbin "baserom_us.gba", 0xEF298, 0xEF2D8 - 0xEF298
    .global __vt_12JeffNpcActor
__vt_12JeffNpcActor:
    .incbin "baserom_us.gba", 0xEF2D8, 0xEF318 - 0xEF2D8
    .global __vt_11StuNpcActor
__vt_11StuNpcActor:
    .incbin "baserom_us.gba", 0xEF318, 0xEF358 - 0xEF318
    .global __vt_13EllenNpcActor
__vt_13EllenNpcActor:
    .incbin "baserom_us.gba", 0xEF358, 0xEF398 - 0xEF358
    .global __vt_14HarrisNpcActor
__vt_14HarrisNpcActor:
    .incbin "baserom_us.gba", 0xEF398, 0xEF3D8 - 0xEF398
    .global __vt_14ThomasNpcActor
__vt_14ThomasNpcActor:
    .incbin "baserom_us.gba", 0xEF3D8, 0xEF418 - 0xEF3D8
    .global __vt_12MaryNpcActor
__vt_12MaryNpcActor:
    .incbin "baserom_us.gba", 0xEF418, 0xEF458 - 0xEF418
    .global __vt_12AnnaNpcActor
__vt_12AnnaNpcActor:
    .incbin "baserom_us.gba", 0xEF458, 0xEF498 - 0xEF458
    .global __vt_13BasilNpcActor
__vt_13BasilNpcActor:
    .incbin "baserom_us.gba", 0xEF498, 0xEF4D8 - 0xEF498
    .global __vt_13MannaNpcActor
__vt_13MannaNpcActor:
    .incbin "baserom_us.gba", 0xEF4D8, 0xEF518 - 0xEF4D8
    .global __vt_12DukeNpcActor
__vt_12DukeNpcActor:
    .incbin "baserom_us.gba", 0xEF518, 0xEF558 - 0xEF518
    .global __vt_12GrayNpcActor
__vt_12GrayNpcActor:
    .incbin "baserom_us.gba", 0xEF558, 0xEF598 - 0xEF558
    .global __vt_15SaibaraNpcActor
__vt_15SaibaraNpcActor:
    .incbin "baserom_us.gba", 0xEF598, 0xEF5D8 - 0xEF598
    .global __vt_11MayNpcActor
__vt_11MayNpcActor:
    .incbin "baserom_us.gba", 0xEF5D8, 0xEF618 - 0xEF5D8
    .global __vt_14BarleyNpcActor
__vt_14BarleyNpcActor:
    .incbin "baserom_us.gba", 0xEF618, 0xEF658 - 0xEF618
    .global __vt_14PopuriNpcActor
__vt_14PopuriNpcActor:
    .incbin "baserom_us.gba", 0xEF658, 0xEF698 - 0xEF658
    .global __vt_12RickNpcActor
__vt_12RickNpcActor:
    .incbin "baserom_us.gba", 0xEF698, 0xEF6D8 - 0xEF698
    .global __vt_14LilliaNpcActor
__vt_14LilliaNpcActor:
    .incbin "baserom_us.gba", 0xEF6D8, 0xEF718 - 0xEF6D8
    .global __vt_10ANpcEntity
__vt_10ANpcEntity:
    .incbin "baserom_us.gba", 0xEF718, 0xEF758 - 0xEF718
    .global __vt_24InnSecondFloorRoamingNpc
__vt_24InnSecondFloorRoamingNpc:
    .incbin "baserom_us.gba", 0xEF758, 0xEF79C - 0xEF758
    .global __vt_25YodelRanchHouseRoamingNpc
__vt_25YodelRanchHouseRoamingNpc:
    .incbin "baserom_us.gba", 0xEF79C, 0xEF7E0 - 0xEF79C
    .global __vt_20SouthTownRoamingNpc2
__vt_20SouthTownRoamingNpc2:
    .incbin "baserom_us.gba", 0xEF7E0, 0xEF824 - 0xEF7E0
    .global __vt_20SouthTownRoamingNpc1
__vt_20SouthTownRoamingNpc1:
    .incbin "baserom_us.gba", 0xEF824, 0xEF868 - 0xEF824
    .global __vt_15RoamingNpcActor
__vt_15RoamingNpcActor:
    .incbin "baserom_us.gba", 0xEF868, 0xEF8AC - 0xEF868
    .global __vt_27EntityEventEffectController
__vt_27EntityEventEffectController:
    .incbin "baserom_us.gba", 0xEF8AC, 0xEF8C0 - 0xEF8AC
    .global __vt_21EntityEventEffectHost
__vt_21EntityEventEffectHost:
    .incbin "baserom_us.gba", 0xEF8C0, 0xEF8F4 - 0xEF8C0
    .global __vt_13DogBallEntity
__vt_13DogBallEntity:
    .incbin "baserom_us.gba", 0xEF8F4, 0xEF928 - 0xEF8F4
    .global __vt_23DogBallVisualController
__vt_23DogBallVisualController:
    .incbin "baserom_us.gba", 0xEF928, 0xEF93C - 0xEF928
    .global __vt_20ShippingBasketEntity
__vt_20ShippingBasketEntity:
    .incbin "baserom_us.gba", 0xEF93C, 0xEF970 - 0xEF93C
    .global __vt_30ShippingBasketVisualController
__vt_30ShippingBasketVisualController:
    .incbin "baserom_us.gba", 0xEF970, 0xEF984 - 0xEF970
    .global __vt_13CoopEggEntity
__vt_13CoopEggEntity:
    .incbin "baserom_us.gba", 0xEF984, 0xEF9B8 - 0xEF984
    .global __vt_23CoopEggVisualController
__vt_23CoopEggVisualController:
    .incbin "baserom_us.gba", 0xEF9B8, 0xEF9CC - 0xEF9B8
    .global __vt_13WildDogState4
__vt_13WildDogState4:
    .incbin "baserom_us.gba", 0xEF9CC, 0xEF9DC - 0xEF9CC
    .global __vt_13WildDogState3
__vt_13WildDogState3:
    .incbin "baserom_us.gba", 0xEF9DC, 0xEF9EC - 0xEF9DC
    .global __vt_13WildDogState2
__vt_13WildDogState2:
    .incbin "baserom_us.gba", 0xEF9EC, 0xEF9FC - 0xEF9EC
    .global __vt_13WildDogState1
__vt_13WildDogState1:
    .incbin "baserom_us.gba", 0xEF9FC, 0xEFA0C - 0xEF9FC
    .global __vt_13WildDogState0
__vt_13WildDogState0:
    .incbin "baserom_us.gba", 0xEFA0C, 0xEFA1C - 0xEFA0C
    .global __vt_12WildDogActor
__vt_12WildDogActor:
    .incbin "baserom_us.gba", 0xEFA1C, 0xEFAA8 - 0xEFA1C
    .global __vt_18WorldAmbientEntity
__vt_18WorldAmbientEntity:
    .incbin "baserom_us.gba", 0xEFAA8, 0xEFADC - 0xEFAA8
    .global __vt_23WorldAmbientBrownInsect
__vt_23WorldAmbientBrownInsect:
    .incbin "baserom_us.gba", 0xEFADC, 0xEFAF4 - 0xEFADC
    .global __vt_22WorldAmbientBlueInsect
__vt_22WorldAmbientBlueInsect:
    .incbin "baserom_us.gba", 0xEFAF4, 0xEFB0C - 0xEFAF4
    .global __vt_17WorldAmbientSnake
__vt_17WorldAmbientSnake:
    .incbin "baserom_us.gba", 0xEFB0C, 0xEFB24 - 0xEFB0C
    .global __vt_18WorldAmbientRabbit
__vt_18WorldAmbientRabbit:
    .incbin "baserom_us.gba", 0xEFB24, 0xEFB3C - 0xEFB24
    .global __vt_15WorldAmbientFox
__vt_15WorldAmbientFox:
    .incbin "baserom_us.gba", 0xEFB3C, 0xEFB54 - 0xEFB3C
    .global __vt_18WorldAmbientMonkey
__vt_18WorldAmbientMonkey:
    .incbin "baserom_us.gba", 0xEFB54, 0xEFB6C - 0xEFB54
    .global __vt_26WorldAmbientPerchingInsect
__vt_26WorldAmbientPerchingInsect:
    .incbin "baserom_us.gba", 0xEFB6C, 0xEFB84 - 0xEFB6C
    .global __vt_26WorldAmbientWhiteButterfly
__vt_26WorldAmbientWhiteButterfly:
    .incbin "baserom_us.gba", 0xEFB84, 0xEFB9C - 0xEFB84
    .global __vt_19WorldAmbientLadybug
__vt_19WorldAmbientLadybug:
    .incbin "baserom_us.gba", 0xEFB9C, 0xEFBB4 - 0xEFB9C
    .global __vt_21WorldAmbientDragonfly
__vt_21WorldAmbientDragonfly:
    .incbin "baserom_us.gba", 0xEFBB4, 0xEFBCC - 0xEFBB4
    .global __vt_15WorldAmbientBee
__vt_15WorldAmbientBee:
    .incbin "baserom_us.gba", 0xEFBCC, 0xEFBE4 - 0xEFBCC
    .global __vt_20WorldAmbientSquirrel
__vt_20WorldAmbientSquirrel:
    .incbin "baserom_us.gba", 0xEFBE4, 0xEFBFC - 0xEFBE4
    .global __vt_18WorldAmbientSprite
__vt_18WorldAmbientSprite:
    .incbin "baserom_us.gba", 0xEFBFC, 0xEFC28 - 0xEFBFC
    .global __vt_22GameSceneTextVariables
__vt_22GameSceneTextVariables:
    .incbin "baserom_us.gba", 0xEFC28, 0xEFC48 - 0xEFC28
    .global __vt_20FarmingTutorialScene.15HardwareContext
__vt_20FarmingTutorialScene.15HardwareContext:
    .incbin "baserom_us.gba", 0xEFC48, 0xEFC54 - 0xEFC48
    .global __vt_20FarmingTutorialScene.13AScriptEngine
__vt_20FarmingTutorialScene.13AScriptEngine:
    .incbin "baserom_us.gba", 0xEFC54, 0xEFC68 - 0xEFC54
    .global __vt_20FarmingTutorialScene
__vt_20FarmingTutorialScene:
    .incbin "baserom_us.gba", 0xEFC68, 0xEFC78 - 0xEFC68
    .global __vt_24FarmingTutorialSceneBase
__vt_24FarmingTutorialSceneBase:
    .incbin "baserom_us.gba", 0xEFC78, 0xEFC88 - 0xEFC78
    .global __vt_25FarmingTutorialTransition
__vt_25FarmingTutorialTransition:
    .incbin "baserom_us.gba", 0xEFC88, 0xEFC98 - 0xEFC88
    .global __vt_25UiTextWindowBorderCommand
__vt_25UiTextWindowBorderCommand:
    .incbin "baserom_us.gba", 0xEFC98, 0xEFCA8 - 0xEFC98
    .global __vt_29UiTextWindowTileUploadCommand
__vt_29UiTextWindowTileUploadCommand:
    .incbin "baserom_us.gba", 0xEFCA8, 0xEFCB8 - 0xEFCA8
    .global __vt_13ControlWidget
__vt_13ControlWidget:
    .incbin "baserom_us.gba", 0xEFCB8, 0xEFCE4 - 0xEFCB8
    .global __vt_14MainMenuWidget
__vt_14MainMenuWidget:
    .incbin "baserom_us.gba", 0xEFCE4, 0xEFD10 - 0xEFCE4
    .global __vt_19HardwareDmaCopyLink
__vt_19HardwareDmaCopyLink:
    .incbin "baserom_us.gba", 0xEFD10, 0xEFD20 - 0xEFD10
    .global __vt_23MapClockStatusHudWidget
__vt_23MapClockStatusHudWidget:
    .incbin "baserom_us.gba", 0xEFD20, 0xEFD50 - 0xEFD20
    .global __vt_13AScriptEngine
__vt_13AScriptEngine:
    .incbin "baserom_us.gba", 0xEFD50, 0xEFD64 - 0xEFD50
    .global __vt_12ScriptEngine
__vt_12ScriptEngine:
    .incbin "baserom_us.gba", 0xEFD64, 0xEFDA8 - 0xEFD64
.endif
