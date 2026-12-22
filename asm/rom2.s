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
    .incbin "baserom_jp.gba", 0xEFA38, 0xF0660 - 0xEFA38
.else
    .global __vt_19IntroStorySceneCore
__vt_19IntroStorySceneCore:
    .incbin "baserom_us.gba", 0xEFF1C, 0xEFF28 - 0xEFF1C
    .global __vt_23IntroStoryTextVariables
__vt_23IntroStoryTextVariables:
    .incbin "baserom_us.gba", 0xEFF28, 0xEFF38 - 0xEFF28
    .global __vt_15IntroStoryScene
__vt_15IntroStoryScene:
    .incbin "baserom_us.gba", 0xEFF38, 0xF0B60 - 0xEFF38
.endif
