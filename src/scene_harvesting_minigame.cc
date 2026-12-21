#include "constants/portraits.h"
#include "scene_minigames.hh"
#include "scene_harvesting_minigame.hh"

extern HarvestSpriteInstructionPortraitOrder const gHarvestingInstructionPortraitOrder;

HarvestSpriteInstructionPortraitOrder const gHarvestingInstructionPortraitOrder = {
    { 4, 0, 1, 6, 3, 2, 5 },
};

#include FOMT_TEXT_INCLUDE(scene_harvesting_minigame_2.cc)

// The first three entries select the success and alternate result animations.
// The remaining entries are two rows of four action stages.
u16 const gHarvestingSpriteAnimationOffsets[11] ALIGN(1) = {
        0x0422, 0x0426, 0x042A, 0x041A, 0x042E, 0x0432,
        0x0436, 0x041E, 0x043A, 0x043E, 0x0442,
    };

u16 const gHarvestingInstructionPortraits[7] ALIGN(2) = {
    TALK_PORTRAIT_STAID_NORMAL,
    TALK_PORTRAIT_TIMID_NORMAL,
    TALK_PORTRAIT_NAPPY_NORMAL,
    TALK_PORTRAIT_BOLD_NORMAL,
    TALK_PORTRAIT_CHEF_NORMAL,
    TALK_PORTRAIT_AQUA_NORMAL,
    TALK_PORTRAIT_HOGGY_NORMAL,
};
