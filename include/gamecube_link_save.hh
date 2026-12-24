#ifndef GAMECUBE_LINK_SAVE_HH
#define GAMECUBE_LINK_SAVE_HH

#include "prelude.h"

struct GameStateSaveImage;

// The wire format stores encoded character indices, not ROM text pointers.
// The three names and milestone bytes have protocol-defined capacities.
static int const GAMECUBE_LINK_ENCODED_NAME_SIZE = 8;

static int const GAMECUBE_LINK_LOCAL_MILESTONE_BYTES = 4;
static int const GAMECUBE_LINK_RECEIVED_MILESTONE_BYTES = 9;
// Only the first part of the received bitmap is expanded into flags.
static int const GAMECUBE_LINK_UNPACKED_MILESTONE_COUNT = 69;

struct PACKED GameCubeLinkOutgoingPacket {
    u8 farm_name[GAMECUBE_LINK_ENCODED_NAME_SIZE];
    u8 player_name[GAMECUBE_LINK_ENCODED_NAME_SIZE];
    u8 child_name[GAMECUBE_LINK_ENCODED_NAME_SIZE];
    u8 milestones[GAMECUBE_LINK_LOCAL_MILESTONE_BYTES];
};

struct PACKED GameCubeLinkIncomingPacket {
    // These names decode into the three 16-byte partner name fields in the save.
    u8 farm_name[GAMECUBE_LINK_ENCODED_NAME_SIZE];
    u8 player_name[GAMECUBE_LINK_ENCODED_NAME_SIZE];
    u8 child_name[GAMECUBE_LINK_ENCODED_NAME_SIZE];
    u8 milestones[GAMECUBE_LINK_RECEIVED_MILESTONE_BYTES];
};

// The block protocol sends the first two words. The third word holds the
// ID received during this connection, before it is committed to the save.
struct GameCubeLinkSaveIds {
    u32 local_save_id;
    u32 last_partner_save_id;
    u32 received_partner_save_id;
};

// Owns both packets and borrows the save image.
struct GameCubeLinkSaveData {
    GameCubeLinkSaveData(GameStateSaveImage * image);
    ~GameCubeLinkSaveData();
    GameStateSaveImage * save;
    GameCubeLinkOutgoingPacket * outgoing;
    GameCubeLinkIncomingPacket * incoming;
    GameCubeLinkSaveIds save_ids;
    bool received_milestones[GAMECUBE_LINK_UNPACKED_MILESTONE_COUNT];
};


EXTERN_C

void PrepareGameCubeLinkOutgoingData(GameCubeLinkSaveData * data);
u32 GetGameCubeLinkLocalGameCode(GameCubeLinkSaveData const * data);
u32 GetGameCubeLinkRemoteGameCode(GameCubeLinkSaveData const * data);
GameCubeLinkSaveIds * GetGameCubeLinkSaveIds(GameCubeLinkSaveData * data);
GameCubeLinkOutgoingPacket * GetGameCubeLinkOutgoingPacket(GameCubeLinkSaveData * data);
u32 GetGameCubeLinkOutgoingSize(GameCubeLinkSaveData const * data);
GameCubeLinkIncomingPacket * GetGameCubeLinkIncomingPacket(GameCubeLinkSaveData * data);
u32 GetGameCubeLinkIncomingSize(GameCubeLinkSaveData const * data);
u32 GetGameCubeLinkReceivedSaveId(GameCubeLinkSaveData const * data);
void DecodeGameCubeLinkReceivedFarmName(GameCubeLinkSaveData const * data, char * output);
void DecodeGameCubeLinkReceivedPlayerName(GameCubeLinkSaveData const * data, char * output);
void DecodeGameCubeLinkReceivedChildName(GameCubeLinkSaveData const * data, char * output);
u8 const * GetGameCubeLinkReceivedMilestones(GameCubeLinkSaveData const * data);
void CopyGameCubeLinkPayloadBytes(GameCubeLinkSaveData const * data, u8 * output, u8 const * input, u32 count);
void EncodeGameCubeLinkName(GameCubeLinkSaveData const * data, u8 * output, char const * input);
void DecodeGameCubeLinkName(GameCubeLinkSaveData const * data, char * output, u8 const * input);

EXTERN_C_END

extern "C" {
struct LinkCommunicationGameCode
{
    u32 game_code;
    u32 game_code_trailer;
};

extern LinkCommunicationGameCode const gLinkCommunicationGameCodeBFG;
extern LinkCommunicationGameCode const gLinkCommunicationGameCodeG4G;
}

#if defined(ROM_REGION_JP)
extern u16 const gLinkCommunicationCharacterCodeTable[];
#elif defined(ROM_REGION_US)
extern u8 const gLinkCommunicationCharacterCodeTable[];
#endif

// These legacy entry copies decode the same three incoming-name fields.
EXTERN_C
void DecodeGameCubeLinkReceivedFarmName_2(GameCubeLinkSaveData const * data, char * output);
void DecodeGameCubeLinkReceivedPlayerName_2(GameCubeLinkSaveData const * data, char * output);
void DecodeGameCubeLinkReceivedChildName_2(GameCubeLinkSaveData const * data, char * output);
EXTERN_C_END

#endif // GAMECUBE_LINK_SAVE_HH
