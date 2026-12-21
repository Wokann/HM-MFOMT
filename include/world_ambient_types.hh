#ifndef WORLD_AMBIENT_TYPES_HH
#define WORLD_AMBIENT_TYPES_HH

#include "prelude.h"


// Restoring constructors receive the state following the saved kind word.
struct WorldAmbientSavedState {
    /* +00 */ u32 direction;
    /* +04 */ i16 x;
    /* +06 */ i16 y;
    /* +08 */ i8 perch_index : 4;
    i8 next_perch_index : 4;
    u8 unk_09[3];
};

// Each ambient actor saves its kind and location state. Empty entries
// initialize only the kind field.
struct GameStateActorRecord {
    GameStateActorRecord() : kind(0) {}

    /* +00 */ u32 kind : 4;
    u32 unk_00 : 28;
    /* +04 */ WorldAmbientSavedState state;
};


struct WorldAmbientSavedRecords {
    enum { COUNT = 3 };
    GameStateActorRecord entries[COUNT];
};

// The selector uses a five-byte stride: four seasonal weights, then its count
// parameter. A parameter above 1 produces 1 + RandomBelow(parameter - 1).
struct WorldAmbientSpawnWeights {
    u8 season_weight[4];
    u8 count_limit;
} PACKED;

#endif // WORLD_AMBIENT_TYPES_HH
