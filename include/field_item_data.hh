#ifndef FIELD_ITEM_DATA_HH
#define FIELD_ITEM_DATA_HH

#include "field.hh"
#include "field_item_records.h"

struct Box;

struct FieldItemInstance : FieldItemRecord
{
    enum ObstacleKind {
        OBSTACLE_DEFAULT,
        OBSTACLE_STUMP,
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
// Hits with the appropriate tool reduce the resource values of stones and stumps.
// Their u32 base type also preserves the native cross-byte write operations.
struct PACKED ALIGN(4) FieldItemState
{
    FieldItemState(); // Intentionally does not initialize storage; Reset is separate.
    void Reset();
    RucksackItem PickUp(u32 map, Box const & area, int season);
    void ClearAvailability(u32 index, int season);
    FieldItemInstance GetRecord(u32 index) const;
    int Find(u32 map, Box const & area, int season) const;
    u32 GetAvailabilityIndex(u32 index, int season) const;
    bool IsAvailable(u32 index, int season) const;
    u32 GetResourceValue(u32 index) const;
    void DecreaseResourceValue(u32 index, i32 amount);

    FieldItemAvailabilityByte availability[7];
    u32 resource_60 : 3;
    u32 resource_61 : 3;
    u32 resource_62 : 3;
    u32 resource_63 : 3;
    u32 resource_64 : 3;
    u32 resource_65 : 3;
    u32 resource_66 : 3;
    u32 resource_67 : 3;
    u32 resource_68 : 3;
    u32 resource_69 : 3;
    u32 resource_6A : 3;
    u32 resource_6B : 3;
    u32 resource_6C : 3;
    u32 resource_6D : 3;
    u32 resource_6E : 3;
};



#endif // FIELD_ITEM_DATA_HH
