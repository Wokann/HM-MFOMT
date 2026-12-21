#include "constants/entities.h"
#include "harvest_sprite_actor.hh"
#include "mfomt_scripts.h"

#include FOMT_TEXT_INCLUDE(harvest_sprite_actor.cc)
extern "C" ActorBehaviorTiming const gHarvestSpriteWanderTimings[5] = {
    { 20, 1, 3, 0 },
    { 50, 1, 3, 0 },
    { 20, 3, 3, 0 },
    { 10, 3, 3, 0 },
    {  0, 0, 0, 0 },
};

extern "C" u16 const gEntityUiAnimationLookupTable[] = {
    0x0404, 0x0408, 0x040C, 0x0410, 0x0414,
    0x04AC, 0x04B0, 0x04B4, 0x04B8, 0x04BC,
    0x0500, 0x0504, 0x0508, 0x050C, 0x0510,
    0x0554, 0x0558, 0x055C, 0x0560, 0x0564,
    0x05A8, 0x05AC, 0x05B0, 0x05B4, 0x05B8,
    0x05FC, 0x0600, 0x0604, 0x0608, 0x060C,
    0x0458, 0x045C, 0x0460, 0x0464, 0x0468,
};

// The worker compares a roll below 200 with the threshold for its task.
extern "C" u8 const gHarvestSpriteWorkExperienceChances[] = {
    0x0A, 0x05, 0x14, 0x00, 0x00, 0x00,
};

extern "C" u32 const gHarvestSpriteCharacterIds[] = {
    ENTITY_STAID, ENTITY_NAPPY, ENTITY_BOLD, ENTITY_CHEF,
    ENTITY_AQUA, ENTITY_HOGGY, ENTITY_TIMID,
};

extern "C" u32 const gHarvestSpritePaletteKinds[] = {
    0x00000013, 0x00000014, 0x00000015, 0x00000016,
    0x00000017, 0x00000018, 0x00000019,
};

extern "C" u16 const gHarvestSpriteDialogueScripts[] = {
    EventScript_1068_NPCEvent_Staid_DialogueAndWorkChoices,
    EventScript_1070_NPCEvent_Nappy_DialogueAndWorkChoices,
    EventScript_1071_NPCEvent_Bold_DialogueAndWorkChoices,
    EventScript_1072_NPCEvent_Chef_DialogueAndWorkChoices,
    EventScript_1073_NPCEvent_Aqua_DialogueAndWorkChoices,
    EventScript_1074_NPCEvent_Hoggy_DialogueAndWorkChoices,
    EventScript_1069_NPCEvent_Timid_DialogueAndWorkChoices,
};

extern "C" u16 const gHarvestSpriteInitialAnimations[] = {
    0x0408, 0x04B0, 0x0504, 0x0558, 0x05AC, 0x0600, 0x045C,
};

extern "C" u16 const gHarvestSpriteEffectAnimations[] = {
    0x0450, 0x04F8, 0x054C, 0x05A0,
    0x05F4, 0x0648, 0x04A4, 0x0000,
};
