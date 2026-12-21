#include "constants/portraits.h"

#include "scene_animal_care_minigame_2.cc"

extern unsigned char const gAnimalCareFeedSlotXPositions[5] __attribute__((aligned(1))) = {
    72, 96, 120, 144, 168,
};

extern unsigned short const gAnimalCareSpriteSelectionResourceIndices[4] = {
    0x0448, 0x0446, 0x0447, 0x044C,
};

extern unsigned short const gAnimalCareFeedResourceIndices[3] = {
    1, 0, 0,
};

extern unsigned short const gAnimalCareChickenResourceIndices[5] = {
    0x074D, 0x0755, 0x0761, 0x0751, 0x0750,
};

extern unsigned short const gAnimalCareTimerResourceIndices[3] = {
    0, 0, 5,
};

extern unsigned short const gAnimalCareInstructionPortraits[7] = {
    TALK_PORTRAIT_STAID_NORMAL,
    TALK_PORTRAIT_TIMID_NORMAL,
    TALK_PORTRAIT_NAPPY_NORMAL,
    TALK_PORTRAIT_BOLD_NORMAL,
    TALK_PORTRAIT_CHEF_NORMAL,
    TALK_PORTRAIT_AQUA_NORMAL,
    TALK_PORTRAIT_HOGGY_NORMAL,
};
