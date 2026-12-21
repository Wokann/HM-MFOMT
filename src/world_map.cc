#include "world_map.hh"
#include "gbaio.h"

extern char const gSceneSpriteBadAlloc[] = "bad_alloc";
extern char const gWorldMapBadAlloc[] = "bad_alloc";

struct PACKED FeedTroughTilePosition
{
    u8 x;
    u8 y;
};

struct FieldRenderPatchArgumentData
{
    u8 coop_feed_x[8];
    u8 tutorial_chicken_coop_feed_x[4];
    FeedTroughTilePosition barn_pregnancy_feed[16];
    // The basic and expanded barns use 16 positions starting at entries 0 and 8.
    FeedTroughTilePosition barn_feed[24];
    u8 tutorial_barn_feed_x[4];
};

extern FieldRenderPatchArgumentData const gFieldRenderPatchArgumentData;

u32 const gWorldMapViewportScreenBlocks[3] = { 28, 29, 30 };
u32 const gWorldMapViewportPriorities[3] = { 3, 2, 1 };

u32 const gWorldMapViewportControlRegisters[3] = {
    REG_BASE + REG_OFFSET_BG3CNT, REG_BASE + REG_OFFSET_BG2CNT, REG_BASE + REG_OFFSET_BG1CNT,
};

u32 const gWorldMapViewportHorizontalScrollRegisters[3] = {
    REG_BASE + REG_OFFSET_BG3HOFS, REG_BASE + REG_OFFSET_BG2HOFS, REG_BASE + REG_OFFSET_BG1HOFS,
};

u32 const gWorldMapViewportVerticalScrollRegisters[3] = {
    REG_BASE + REG_OFFSET_BG3VOFS, REG_BASE + REG_OFFSET_BG2VOFS, REG_BASE + REG_OFFSET_BG1VOFS,
};

FieldRenderPatchArgumentData const gFieldRenderPatchArgumentData = {
        { 0x10, 0x13, 0x16, 0x19, 0x1C, 0x1F, 0x22, 0x25 },
        { 0x10, 0x13, 0x16, 0x19 },
        {
            { 0x03, 0x08 },
            { 0x03, 0x14 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
            { 0x00, 0x00 },
        },
        {
            { 0x1A, 0x08 }, { 0x1F, 0x08 }, { 0x24, 0x08 }, { 0x29, 0x08 },
            { 0x1A, 0x14 }, { 0x1F, 0x14 }, { 0x24, 0x14 }, { 0x29, 0x14 },
            { 0x1A, 0x08 }, { 0x1F, 0x08 }, { 0x24, 0x08 }, { 0x29, 0x08 },
            { 0x1A, 0x14 }, { 0x1F, 0x14 }, { 0x24, 0x14 }, { 0x29, 0x14 },
            { 0x38, 0x08 }, { 0x3D, 0x08 }, { 0x42, 0x08 }, { 0x47, 0x08 },
            { 0x38, 0x14 }, { 0x3D, 0x14 }, { 0x42, 0x14 }, { 0x47, 0x14 },
        },
        { 0x14, 0x19, 0x03, 0x00 },
    };
