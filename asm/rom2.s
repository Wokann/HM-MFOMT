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
    .incbin "baserom_jp.gba", 0xEE86C, 0xF0660 - 0xEE86C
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
    .incbin "baserom_us.gba", 0xEED5C, 0xF0B60 - 0xEED5C
.endif
