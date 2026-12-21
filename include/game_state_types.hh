#ifndef GAME_STATE_TYPES_HH
#define GAME_STATE_TYPES_HH

#include "prelude.h"
#include "game_state_owner.hh"
#include "farm.hh"
#include "farmer_types.hh"
#include "dog.hh"
#include "shipping_basket_contents.hh"
#include "time_of_day_types.hh"
#include "money_account_types.hh"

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

    // The three cottage bits are script variables 17 through 19. Offering a
    // small fish in fishing area 4 sets bit 4, which gates the first squid catch.
    /* bit 00 */ bool owns_mountain_cottage : 1;
    /* bit 01 */ bool owns_town_cottage : 1;
    /* bit 02 */ bool owns_seaside_cottage : 1;
    /* bit 03 */ bool obtained_mythic_tool : 1;
    /* bit 04 */ bool offered_small_fish_at_beach : 1;
    /* bit 05 */ u32 unk_5 : 8;
    /* bit 13 */ u32 sprite_harvesting_record : 5;
    /* bit 18 */ u32 sprite_animal_care_record : 7;
    /* bit 25 */ u8 sprite_watering_record : 6;
    /* bit 31 */ bool mountain_cottage_fireplace_lit : 1;
    /* bit 32 */ bool town_cottage_fireplace_lit : 1;
    // +0x05..+0x07 are natural word-alignment padding, not saved array
    // elements. Both native initialization and field copying leave them alone.
    /* 0x0008 */ GameStateClock clock;
    /* 0x0014 */ Farm farm;
    /* 0x1AB8 */ MoneyAccount money_account;
    /* 0x1BE8 */ Farmer farmer;
    /* 0x1C80 */ Dog dog;
    /* 0x1CB0 */ ShippingBasketContents shipping_basket;
    // Dropping ITEM_ARTICLE_BALL saves an AEntity's six-byte Location here;
    // mine generation and the town map read it when the ball is not carried
    // or shelved. The following two bytes are natural alignment padding.
    /* 0x1CDC */ Location ball_location;
    u32 unk_1CE4[(0x224C - 0x1CE4) / sizeof(u32)];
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
