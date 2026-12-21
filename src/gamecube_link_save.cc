#include "gamecube_link_save.hh"

extern char const gGameCubeLinkSaveBadAlloc[] = "bad_alloc";

#include FOMT_BASE_TEXT_INCLUDE(gamecube_link_save.cc)

LinkCommunicationGameCode const gLinkCommunicationGameCodeBFG = {
#if defined(REGION_JP)
    (u32)'B' | ((u32)'F' << 8) | ((u32)'G' << 16) | ((u32)'J' << 24),
#elif defined(REGION_US)
    (u32)'B' | ((u32)'F' << 8) | ((u32)'G' << 16) | ((u32)'E' << 24),
#endif
    0x00000000,
};

LinkCommunicationGameCode const gLinkCommunicationGameCodeG4G = {
#if defined(REGION_JP)
    (u32)'G' | ((u32)'4' << 8) | ((u32)'G' << 16) | ((u32)'J' << 24),
#elif defined(REGION_US)
    (u32)'G' | ((u32)'4' << 8) | ((u32)'G' << 16) | ((u32)'E' << 24),
#endif
    0x00000000,
};

extern char const gGameCubeLinkSceneBadAlloc[] = "bad_alloc";
