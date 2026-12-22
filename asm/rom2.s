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
    .incbin "baserom_jp.gba", 0xEE954, 0xEF228 - 0xEE954
    .global __vt_10ANpcEntity
__vt_10ANpcEntity:
    .incbin "baserom_jp.gba", 0xEF228, 0xF0660 - 0xEF228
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
    .incbin "baserom_us.gba", 0xEEE44, 0xEF718 - 0xEEE44
    .global __vt_10ANpcEntity
__vt_10ANpcEntity:
    .incbin "baserom_us.gba", 0xEF718, 0xF0B60 - 0xEF718
.endif
