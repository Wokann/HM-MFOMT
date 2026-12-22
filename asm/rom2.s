    .section .rodata
    .balign 4
.ifdef REGION_JP
    .global __vt_17ReturnToGameScene
__vt_17ReturnToGameScene:
    .incbin "baserom_jp.gba", 0xEDEC4, 0xEDF14 - 0xEDEC4
    .global __vt_14GameSceneWorld
__vt_14GameSceneWorld:
    .incbin "baserom_jp.gba", 0xEDF14, 0xEE07C - 0xEDF14
    .global __vt_20GameSceneGroupSprite
__vt_20GameSceneGroupSprite:
    .incbin "baserom_jp.gba", 0xEE07C, 0xEE088 - 0xEE07C
    .global __vt_10GameObject
__vt_10GameObject:
    .incbin "baserom_jp.gba", 0xEE088, 0xF0660 - 0xEE088
.else
    .global __vt_17ReturnToGameScene
__vt_17ReturnToGameScene:
    .incbin "baserom_us.gba", 0xEE3B4, 0xEE404 - 0xEE3B4
    .global __vt_14GameSceneWorld
__vt_14GameSceneWorld:
    .incbin "baserom_us.gba", 0xEE404, 0xEE56C - 0xEE404
    .global __vt_20GameSceneGroupSprite
__vt_20GameSceneGroupSprite:
    .incbin "baserom_us.gba", 0xEE56C, 0xEE578 - 0xEE56C
    .global __vt_10GameObject
__vt_10GameObject:
    .incbin "baserom_us.gba", 0xEE578, 0xF0B60 - 0xEE578
.endif
