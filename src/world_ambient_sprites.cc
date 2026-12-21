#include "world_ambient_sprites.hh"

extern char const gWorldAmbientSpritesBadAlloc[] = "bad_alloc";

extern "C" i16 const gWorldAmbientSpawnPositions[] ALIGN(2) = {
    180, 428,
    164, 652,
    420, 668,
    252, 628,
};

// One signed Q8.8 sine cycle; the cosine lookup advances the index by 64.
extern "C" i16 const gWorldAmbientSineTable[] = {
    0   , 6   , 12  , 18  , 25  , 31  , 37  , 43  , 49  , 56  , 62  , 68  , 74  , 80  , 86  , 92,
    97  , 103 , 109 , 115 , 120 , 126 , 131 , 136 , 142 , 147 , 152 , 157 , 162 , 167 , 171 , 176,
    181 , 185 , 189 , 193 , 197 , 201 , 205 , 209 , 212 , 216 , 219 , 222 , 225 , 228 , 231 , 234,
    236 , 238 , 241 , 243 , 244 , 246 , 248 , 249 , 251 , 252 , 253 , 254 , 254 , 255 , 255 , 255,
    256 , 255 , 255 , 255 , 254 , 254 , 253 , 252 , 251 , 249 , 248 , 246 , 244 , 243 , 241 , 238,
    236 , 234 , 231 , 228 , 225 , 222 , 219 , 216 , 212 , 209 , 205 , 201 , 197 , 193 , 189 , 185,
    181 , 176 , 171 , 167 , 162 , 157 , 152 , 147 , 142 , 136 , 131 , 126 , 120 , 115 , 109 , 103,
    97  , 92  , 86  , 80  , 74  , 68  , 62  , 56  , 49  , 43  , 37  , 31  , 25  , 18  , 12  , 6,
    0   , -6  , -12 , -18 , -25 , -31 , -37 , -43 , -49 , -56 , -62 , -68 , -74 , -80 , -86 , -92,
    -97 , -103, -109, -115, -120, -126, -131, -136, -142, -147, -152, -157, -162, -167, -171, -176,
    -181, -185, -189, -193, -197, -201, -205, -209, -212, -216, -219, -222, -225, -228, -231, -234,
    -236, -238, -241, -243, -244, -246, -248, -249, -251, -252, -253, -254, -254, -255, -255, -255,
    -256, -255, -255, -255, -254, -254, -253, -252, -251, -249, -248, -246, -244, -243, -241, -238,
    -236, -234, -231, -228, -225, -222, -219, -216, -212, -209, -205, -201, -197, -193, -189, -185,
    -181, -176, -171, -167, -162, -157, -152, -147, -142, -136, -131, -126, -120, -115, -109, -103,
    -97 , -92 , -86 , -80 , -74 , -68 , -62 , -56 , -49 , -43 , -37 , -31 , -25 , -18 , -12 , -6,
};

// Native selection currently traverses 10 daytime records and 4 nighttime
// records. Their addresses relocate; changing these counts also requires
// updating the selector, whose implementation still retains those bounds.
extern "C" WorldAmbientSpawnWeights const gWorldAmbientDaySpawnWeights[] ALIGN(1) = {
    { { 40, 20, 30, 60 }, 0 },
    { { 10, 10, 20, 0 }, 1 },
    { { 0, 5, 0, 0 }, 1 },
    { { 0, 0, 30, 0 }, 3 },
    { { 5, 5, 0, 0 }, 3 },
    { { 30, 10, 0, 0 }, 3 },
    { { 0, 30, 0, 0 }, 3 },
    { { 5, 10, 5, 0 }, 1 },
    { { 0, 0, 10, 20 }, 1 },
    { { 10, 10, 5, 20 }, 1 },
};

extern "C" WorldAmbientSpawnWeights const gWorldAmbientNightSpawnWeights[] ALIGN(1) = {
    { { 90, 60, 30, 100 }, 0 },
    { { 10, 15, 0, 0 }, 1 },
    { { 0, 0, 70, 0 }, 3 },
    { { 0, 25, 0, 0 }, 3 },
};

extern char const gWorldAmbientEntityLifetimesBadAlloc[] = "bad_alloc";

extern char const gWorldSpriteBufferBadAlloc[] = "bad_alloc";

extern char const gGameWorldInterfaceBadAlloc[] = "bad_alloc";
