#include <new>
#include "gamecube_link_save.hh"
#include "game_state.hh"

GameCubeLinkSaveData::GameCubeLinkSaveData(GameStateSaveImage * image)
    : save(image)
{
    void * outgoing_storage = ::operator new[](GetGameCubeLinkOutgoingSize(this));
    outgoing = new (outgoing_storage) GameCubeLinkOutgoingPacket;
    void * incoming_storage = ::operator new[](GetGameCubeLinkIncomingSize(this));
    incoming = new (incoming_storage) GameCubeLinkIncomingPacket;
    for (int i = 0; i < static_cast<int>(ARRAY_COUNT(received_milestones)); ++i) {
        GameStateLinkRecord const & record = save->link_record;
        int byte_index = i / 8;
        int bit_index = i % 8;
        int bits = record.received_milestones[byte_index];
        bool received = ((bits >> bit_index) & 1) != 0;
        received_milestones[i] = received;
    }
}

GameCubeLinkSaveData::~GameCubeLinkSaveData()
{
    if (outgoing != nullptr)
        ::operator delete[](outgoing);
    if (incoming != nullptr)
        ::operator delete[](incoming);
}

void PrepareGameCubeLinkOutgoingData(GameCubeLinkSaveData * data)
{
    GameCubeLinkOutgoingPacket * packet = data->outgoing;
    GameStateLinkRecord const & record = data->save->link_record;
    u32 local_id = record.local_save_id;
    u32 partner_id = record.last_partner_save_id;
    char const * farm = data->save->farm.GetName();
    char const * player = data->save->farmer.GetName();
    char const * child = data->save->npcs.GetChild()->GetName();
    u8 const * milestones = data->save->link_record.local_milestones;
    data->save_ids.local_save_id = local_id;
    data->save_ids.last_partner_save_id = partner_id;
    EncodeGameCubeLinkName(data, packet->farm_name, farm);
    EncodeGameCubeLinkName(data, packet->player_name, player);
    EncodeGameCubeLinkName(data, packet->child_name, child);
    CopyGameCubeLinkPayloadBytes(data, packet->milestones, milestones, sizeof(packet->milestones));
}

u32 GetGameCubeLinkLocalGameCode(GameCubeLinkSaveData const *)
{
    return gLinkCommunicationGameCodeBFG.game_code;
}

u32 GetGameCubeLinkRemoteGameCode(GameCubeLinkSaveData const *)
{
    return gLinkCommunicationGameCodeG4G.game_code;
}

extern "C" u32 * GetGameCubeLinkLocalSaveIdAddress(GameCubeLinkSaveData * data)
{
    return &data->save_ids.local_save_id;
}

GameCubeLinkSaveIds * GetGameCubeLinkSaveIds(GameCubeLinkSaveData * data)
{
    return &data->save_ids;
}

GameCubeLinkOutgoingPacket * GetGameCubeLinkOutgoingPacket(GameCubeLinkSaveData * data)
{
    return data->outgoing;
}

u32 GetGameCubeLinkOutgoingSize(GameCubeLinkSaveData const *)
{
    return sizeof(GameCubeLinkOutgoingPacket);
}

GameCubeLinkIncomingPacket * GetGameCubeLinkIncomingPacket(GameCubeLinkSaveData * data)
{
    return data->incoming;
}

u32 GetGameCubeLinkIncomingSize(GameCubeLinkSaveData const *)
{
    return sizeof(GameCubeLinkIncomingPacket);
}

u32 GetGameCubeLinkReceivedSaveId(GameCubeLinkSaveData const * data)
{
    return data->save_ids.received_partner_save_id;
}

void DecodeGameCubeLinkReceivedFarmName_2(GameCubeLinkSaveData const * data, char * output)
{
    DecodeGameCubeLinkName(data, output, data->incoming->farm_name);
}

void DecodeGameCubeLinkReceivedPlayerName_2(GameCubeLinkSaveData const * data, char * output)
{
    DecodeGameCubeLinkName(data, output, data->incoming->player_name);
}

void DecodeGameCubeLinkReceivedChildName_2(GameCubeLinkSaveData const * data, char * output)
{
    DecodeGameCubeLinkName(data, output, data->incoming->child_name);
}

void DecodeGameCubeLinkReceivedFarmName(GameCubeLinkSaveData const * data, char * output)
{
    DecodeGameCubeLinkName(data, output, data->incoming->farm_name);
}

void DecodeGameCubeLinkReceivedPlayerName(GameCubeLinkSaveData const * data, char * output)
{
    DecodeGameCubeLinkName(data, output, data->incoming->player_name);
}

void DecodeGameCubeLinkReceivedChildName(GameCubeLinkSaveData const * data, char * output)
{
    DecodeGameCubeLinkName(data, output, data->incoming->child_name);
}

u8 const * GetGameCubeLinkReceivedMilestones(GameCubeLinkSaveData const * data)
{
    return data->incoming->milestones;
}

void CopyGameCubeLinkPayloadBytes(GameCubeLinkSaveData const *, u8 * output, u8 const * input, u32 count)
{
    for (u32 i = 0; i < count; ++i)
        output[i] = input[i];
}

#if defined(ROM_REGION_JP)
u16 const gLinkCommunicationCharacterCodeTable[] ALIGN(2) = {
        "　あいうえおかきくけこさしすせそたちつてとなにぬねのはひふへほま"
        "みむめもやゆよらりるれろわをんぁぃぅぇぉっゃゅょがぎぐげござじず"
        "ぜぞだぢづでどばびぶべぼぱぴぷぺぽアイウエオカキクケコサシスセソ"
        "タチツテトナニヌネノハヒフヘホマミムメモヤユヨラリルレロワヲンァ"
        "ィゥェォッャュョガギグゲゴザジズゼゾダヂヅデドバビブベボパピプペ"
        "ポーＡＢＣＤＥＦＧＨＩＪＫＬＭＮＯＰＱＲＳＴＵＶＷＸＹＺａｂｃｄ"
        "ｅｆｇｈｉｊｋｌｍｎｏｐｑｒｓｔｕｖｗｘｙｚ０１２３４５６７８９"
        "！％＆’（）～「」＜＞．？·＋－×＊／○☆★♪♂♀♡",
    0,
};
#else
u8 const gLinkCommunicationCharacterCodeTable[] = {
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789!%&\xBF()~\xA2\xA3<>.?\xA5+-x*/o\xB6\xB7\xB3\xB2\xB1\xC0"
        "\xBB\xBC\xBD\xBE\xC1\xC2\xC3 \xB4",
    0,
};
#endif

void EncodeGameCubeLinkName(GameCubeLinkSaveData const *, u8 * output, char const * input)
{
    u32 count = 0;
    for (; count < GAMECUBE_LINK_ENCODED_NAME_SIZE - 1 && *input; ++count) {
        unsigned character = static_cast<u8>(input[1]) | (static_cast<u8>(input[0]) << 8);
        input += 2;
        u8 index = 0;
        for (; index < ARRAY_COUNT(gLinkCommunicationCharacterCodeTable) - 1; ++index)
            if (character == gLinkCommunicationCharacterCodeTable[index])
                break;
        if (index >= ARRAY_COUNT(gLinkCommunicationCharacterCodeTable) - 1) {
            output[count] = 0;
            break;
        }
        output[count] = index + 1;
    }
    for (; count < GAMECUBE_LINK_ENCODED_NAME_SIZE; ++count)
        output[count] = 0;
}

void DecodeGameCubeLinkName(GameCubeLinkSaveData const *, char * output, u8 const * input)
{
    char * cursor = output;
    for (int i = 0; i < GAMECUBE_LINK_ENCODED_NAME_SIZE - 1; ++i) {
        u8 value = input[i];
        if (!value)
            break;
        if (value > ARRAY_COUNT(gLinkCommunicationCharacterCodeTable) - 1)
            break;
        u16 code = gLinkCommunicationCharacterCodeTable[value - 1];
        *cursor++ = code >> 8;
        *cursor++ = code;
    }
    *cursor = 0;
}

extern "C" {

// The native link packet constructors load the first word of each object.
// These are ASCII protocol identifiers, not display text.  They deliberately
// use byte-wise constants instead of the regional charmap pipeline.
LinkCommunicationGameCode const gLinkCommunicationGameCodeBFG = {
#if defined(ROM_REGION_JP)
    (u32)'B' | ((u32)'F' << 8) | ((u32)'G' << 16) | ((u32)'J' << 24),
#elif defined(ROM_REGION_US)
    (u32)'B' | ((u32)'F' << 8) | ((u32)'G' << 16) | ((u32)'E' << 24),
#endif
    0x00000000,
};

LinkCommunicationGameCode const gLinkCommunicationGameCodeG4G = {
#if defined(ROM_REGION_JP)
    (u32)'G' | ((u32)'4' << 8) | ((u32)'G' << 16) | ((u32)'J' << 24),
#elif defined(ROM_REGION_US)
    (u32)'G' | ((u32)'4' << 8) | ((u32)'G' << 16) | ((u32)'E' << 24),
#endif
    0x00000000,
};

}
