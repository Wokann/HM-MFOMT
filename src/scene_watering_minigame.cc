#include "constants/portraits.h"
#include "scene_minigames.hh"
#include "scene_watering_minigame.hh"

extern HarvestSpriteInstructionPortraitOrder const gWateringInstructionPortraitOrder;

HarvestSpriteInstructionPortraitOrder const gWateringInstructionPortraitOrder = {
    { 4, 0, 1, 6, 3, 2, 5 },
};

#include FOMT_TEXT_INCLUDE(scene_watering_minigame_2.cc)

u16 const gWateringSpriteMotionResourceIndices[10] = {
        0x0406, 0x0407, 0x0405, 0x0404, 0x040A,
        0x040B, 0x0409, 0x0408, 0x0414, 0x0405,
    };

u16 const gWateringInstructionPortraits[7] = {
    TALK_PORTRAIT_STAID_NORMAL,
    TALK_PORTRAIT_TIMID_NORMAL,
    TALK_PORTRAIT_NAPPY_NORMAL,
    TALK_PORTRAIT_BOLD_NORMAL,
    TALK_PORTRAIT_CHEF_NORMAL,
    TALK_PORTRAIT_AQUA_NORMAL,
    TALK_PORTRAIT_HOGGY_NORMAL,
};
