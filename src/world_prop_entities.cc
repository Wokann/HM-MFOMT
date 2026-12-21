#include "world_prop_entities.hh"

extern char const gWorldPropEntitiesBadAlloc[] = "bad_alloc";

#include FOMT_TEXT_INCLUDE(world_prop_entities.cc)
extern "C" EntityEventSparklePosition const gEntityEventSparklePositions[] ALIGN(2) = {
    { 232, 104 }, { 168, 168 }, { 288, 128 }, { 304, 160 }, { 152, 96 },
};

// Three byte-sized Y coordinates; alignment before the following word
// array supplies the remaining three zero bytes in the original ROM.
extern "C" u8 const gEntityEventScrollingHeights[] ALIGN(2) = {
    160, 180, 200,
};

extern "C" u32 const gEntityEventScrollingSpeeds[] = {
    0x00001999, 0x00003333, 0x00004CCC,
};

extern "C" EntityEventScrollingSpriteType const gEntityEventScrollingSpriteTypes[] = {
    { 0, 3, 168, 0, 0 },
    { 1, 4, 200, 0, 0 },
    { 2, 5, 240, 0, 0 },
};
