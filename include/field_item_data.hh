#ifndef FIELD_ITEM_DATA_HH
#define FIELD_ITEM_DATA_HH

#include "field.hh"
#include "field_item_records.h"

struct Box;

struct FieldItemInstance : FieldItemRecord
{
    enum ObstacleKind {
        OBSTACLE_DEFAULT,
        OBSTACLE_LARGE_STONE_OR_STUMP,
        OBSTACLE_HUGE_STONE
    };

    u32 obstacle_kind;
};

// Packed whole-byte bitfields preserve the original read/modify/write behavior.
struct PACKED FieldItemAvailabilityByte
{
    u8 bits : 8;
};

// Save image +0x3504: 56 availability bits, then fifteen packed 3-bit values.
// Reset leaves the three spare bits and the tail padding untouched.
// Save-image copies preserve the entire word-aligned record.
// Tool hits reduce the durability of stones and stumps.
// Their u32 base type also preserves the native cross-byte write operations.
struct PACKED ALIGN(4) FieldItemState
{
    enum {
        AVAILABILITY_BYTES = 7,
        LARGE_STONE_OR_STUMP_DURABILITY = 6,
        HUGE_STONE_DURABILITY = 1,
    };

    FieldItemState(); // Intentionally does not initialize storage; Reset is separate.
    void Reset();
    RucksackItem PickUp(u32 map, Box const & area, int season);
    void ClearAvailability(u32 index, int season);
    FieldItemInstance GetRecord(u32 index) const;
    int Find(u32 map, Box const & area, int season) const;
    u32 GetAvailabilityIndex(u32 index, int season) const;
    bool IsAvailable(u32 index, int season) const;
    u32 GetObstacleDurability(u32 index) const;
    void ReduceObstacleDurability(u32 index, i32 amount);

    FieldItemAvailabilityByte availability[AVAILABILITY_BYTES];
    // Only shared slots 00 through 14 have durability. Branches use availability alone.
    u32 shared_durability_00 : 3;
    u32 shared_durability_01 : 3;
    u32 shared_durability_02 : 3;
    u32 shared_durability_03 : 3;
    u32 shared_durability_04 : 3;
    u32 shared_durability_05 : 3;
    u32 shared_durability_06 : 3;
    u32 shared_durability_07 : 3;
    u32 shared_durability_08 : 3;
    u32 shared_durability_09 : 3;
    u32 shared_durability_10 : 3;
    u32 shared_durability_11 : 3;
    u32 shared_durability_12 : 3;
    u32 shared_durability_13 : 3;
    u32 shared_durability_14 : 3;
};

#endif // FIELD_ITEM_DATA_HH
