#include "constants/portraits.h"
#include "scene_minigames.hh"
#include "scene_animal_care_minigame.hh"

extern HarvestSpriteInstructionPortraitOrder const gAnimalCareInstructionPortraitOrder;
extern i32 const gAnimalCareTutorialHungerDelays[5];
extern i32 const gAnimalCareTutorialFeedingOrder[5];

HarvestSpriteInstructionPortraitOrder const gAnimalCareInstructionPortraitOrder = {
    { 4, 0, 1, 6, 3, 2, 5 },
};

i32 const gAnimalCareTutorialHungerDelays[5] = {
    60, 30, 60, 30, 60,
};

i32 const gAnimalCareTutorialFeedingOrder[5] = {
    4, 0, 2, 1, 3,
};

#include FOMT_TEXT_INCLUDE(scene_animal_care_minigame_2.cc)

// Horizontal positions of the five feeding slots.
u8 const gAnimalCareFeedSlotXPositions[5] = {
    72, 96, 120, 144, 168,
};

u16 const gAnimalCareSpriteSelectionResourceIndices[4] = {
    0x0448, 0x0446, 0x0447, 0x044C,
};
u16 const gAnimalCareFeedResourceIndices[3] = {
    1, 0, 0,
};
// The draw loop skips the outside and reentry-delay phases.
u16 const gAnimalCareChickenResourceIndices[5] = {
    0x074D, 0x0755, 0x0761, 0x0751, 0x0750,
};
u16 const gAnimalCareTimerResourceIndices[3] = {
    0, 0, 5,
};
u16 const gAnimalCareInstructionPortraits[7] = {
    TALK_PORTRAIT_STAID_NORMAL,
    TALK_PORTRAIT_TIMID_NORMAL,
    TALK_PORTRAIT_NAPPY_NORMAL,
    TALK_PORTRAIT_BOLD_NORMAL,
    TALK_PORTRAIT_CHEF_NORMAL,
    TALK_PORTRAIT_AQUA_NORMAL,
    TALK_PORTRAIT_HOGGY_NORMAL,
};
