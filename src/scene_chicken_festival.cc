#include "scene_chicken_festival.hh"

#include FOMT_TEXT_INCLUDE(scene_chicken_festival_1.cc)

// The native Chicken Festival code selects a row with a twelve-byte stride,
// then adds one of these four byte offsets to the selected u16 value.  JP
// places the table at a two-byte (rather than four-byte) boundary.
u16 const gUnk_HarvestSpriteMiniGameChickenFestivalValues[4][6] ALIGN(2) = {
    { 0x074C, 0x0750, 0x0754, 0x0758, 0x075C, 0x0760 },
    { 0x071A, 0x071E, 0x0722, 0x0726, 0x072A, 0x072E },
    { 0x0733, 0x0737, 0x073B, 0x073F, 0x0743, 0x0747 },
    { 0x0701, 0x0705, 0x0709, 0x070D, 0x0711, 0x0715 },
};

u8 const gUnk_HarvestSpriteMiniGameChickenFestivalOffsets[4] = {
    1, 3, 0, 2,
};

#include FOMT_TEXT_INCLUDE(scene_chicken_festival_2.cc)

// These tables are read by the native Chicken Festival routines in this module.
// Their dimensions follow the actual indexed loads; gameplay meanings that
// remain unproven keep their gUnk names.
ChickenFestivalDecorationPosition const gChickenFestivalArenaDecorationPositions[8] = {
    {  75,  40 },
    { 200, 114 },
    { 205,  48 },
    {  90, 146 },
    {  36, 125 },
    { 120,  22 },
    { 120, 142 },
    {  58,  80 },
};

u16 const gUnk_080BB890FirstValues[5] ALIGN(2) = {
    0x09F5, 0x07E4, 0x08FE, 0x023C, 0x0A46,
};
u16 const gUnk_080BB890TableValues[4][4] ALIGN(2) = {
    { 0x0192, 0x01CA, 0x019A, 0x01C2 },
    { 0x0665, 0x0661, 0x065D, 0x0665 },
    { 0x0671, 0x066D, 0x0669, 0x0671 },
    { 0x0659, 0x0655, 0x0651, 0x0659 },
};
u16 const gUnk_080BB890LastValues[3] ALIGN(2) = {
    0x0216, 0x0222, 0,
};

ChickenFestivalDecorationPosition const gChickenFestivalResultDecorationPositions[8] = {
    {  75,  40 },
    { 200, 114 },
    { 205,  48 },
    {  90, 146 },
    {  36, 125 },
    { 120,  22 },
    { 120, 142 },
    {  58,  80 },
};
