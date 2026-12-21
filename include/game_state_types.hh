#ifndef GAME_STATE_TYPES_HH
#define GAME_STATE_TYPES_HH

#include "prelude.h"
#include "game_state_owner.hh"
#include "farm.hh"
#include "farmer_types.hh"
#include "time_of_day_types.hh"

struct SramAccess;

struct GameDisplayOptions {
    GameDisplayOptions();

    u32 control_scheme : 1; // 0: D-pad walks / R runs; 1: D-pad runs / R walks.
    bool show_clock : 1;
    bool show_portrait : 1;
    bool show_nameplate : 1;
    u32 unk_4 : 28;
};


struct GameStateSaveImage {
    GameStateSaveImage(char const *, char const *, GameDate, char const *);
    // Initialize the members before reading the SRAM record.
    // Status is cleared first; failures combine the stage and SRAM flags.
    GameStateSaveImage(SramAccess & access, u32 offset, u32 & status);
    GameStateSaveImage(GameStateSaveImage const & other);
    ~GameStateSaveImage();

    // Unidentified ranges include the rest of the farm and farmer records.
    u8 unk_0000[8];
    /* 0x0008 */ GameStateClock clock;
    /* 0x0014 */ Farm farm;
    u8 unk_after_farm_name[0x1BE8 - 0x14 - sizeof(Farm)];
    /* 0x1BE8 */ Farmer farmer;
    u8 unk_after_farmer_name[0x224C - 0x1BE8 - sizeof(Farmer)];
    /* 0x224C */ GameDisplayOptions display_options;
    u8 unk_2250[0x3530 - 0x2250];
};

EXTERN_C
void InitializeGameDisplayOptions(struct GameDisplayOptions * options);
u32 WriteGameStateSaveImage(GameStateSaveImage const * image, struct SramAccess * access, u32 offset);

EXTERN_C_END

inline GameStateSaveImageOwner::~GameStateSaveImageOwner()
{
    if (value != nullptr)
        delete value;
}

inline GameDisplayOptions::GameDisplayOptions()
{
    InitializeGameDisplayOptions(this);
}

#endif // GAME_STATE_TYPES_HH
