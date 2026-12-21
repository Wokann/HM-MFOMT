#ifndef GAMECUBE_LINK_SAVE_HH
#define GAMECUBE_LINK_SAVE_HH

#include "prelude.h"

struct LinkCommunicationGameCode
{
    u32 game_code;
    u32 unk_04;
};

extern LinkCommunicationGameCode const gLinkCommunicationGameCodeBFG;
extern LinkCommunicationGameCode const gLinkCommunicationGameCodeG4G;
#if defined(REGION_JP)
extern u16 const gLinkCommunicationCharacterCodeTable[];
#elif defined(REGION_US)
extern u8 const gLinkCommunicationCharacterCodeTable[];
#endif

#endif // GAMECUBE_LINK_SAVE_HH
