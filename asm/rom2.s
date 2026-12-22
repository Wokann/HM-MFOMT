    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_22EntityVisualController
__vt_22EntityVisualController:
    .incbin "baserom_jp.gba", 0xEE630, 0xEE6A8 - 0xEE630
    .global __vt_11PlayerActor
__vt_11PlayerActor:
    .incbin "baserom_jp.gba", 0xEE6A8, 0xEE758 - 0xEE6A8
    .global __vt_22PlayerSpriteController
__vt_22PlayerSpriteController:
    .incbin "baserom_jp.gba", 0xEE758, 0xEE7BC - 0xEE758
    .global __vt_15PlayerActorBase
__vt_15PlayerActorBase:
    .incbin "baserom_jp.gba", 0xEE7BC, 0xEE86C - 0xEE7BC
    .global __vt_22GameSceneIndexedSprite
__vt_22GameSceneIndexedSprite:
    .incbin "baserom_jp.gba", 0xEE86C, 0xF0660 - 0xEE86C
.else
    .global __vt_22EntityVisualController
__vt_22EntityVisualController:
    .incbin "baserom_us.gba", 0xEEB20, 0xEEB98 - 0xEEB20
    .global __vt_11PlayerActor
__vt_11PlayerActor:
    .incbin "baserom_us.gba", 0xEEB98, 0xEEC48 - 0xEEB98
    .global __vt_22PlayerSpriteController
__vt_22PlayerSpriteController:
    .incbin "baserom_us.gba", 0xEEC48, 0xEECAC - 0xEEC48
    .global __vt_15PlayerActorBase
__vt_15PlayerActorBase:
    .incbin "baserom_us.gba", 0xEECAC, 0xEED5C - 0xEECAC
    .global __vt_22GameSceneIndexedSprite
__vt_22GameSceneIndexedSprite:
    .incbin "baserom_us.gba", 0xEED5C, 0xF0B60 - 0xEED5C
.endif
