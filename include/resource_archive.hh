#ifndef RESOURCE_ARCHIVE_HH
#define RESOURCE_ARCHIVE_HH

#include "prelude.h"
#include "hardware_sprite_buffer.hh"
#include "new.hh"

#include "resource_archive_provider.hh"
#include "resource_archive_records.h"

struct IndexedResourceResult
{
    IndexedResourceEntry const & operator[](u32 index) const { return entries[index]; }
    u32 Count() const { return entries ? entry_count : 0; }

    // Reserve a return slot. Resolve constructs the result before the first read.
    explicit IndexedResourceResult(InPlaceStorage) {}

    IndexedResourceResult(IndexedResourceEntry const * a_entries, u16 a_entry_count)
        : entries(a_entries), entry_count(a_entry_count) {}

    IndexedResourceEntry const * entries;
    u16 entry_count;
};

struct IndexedResourceAuxiliaryRecord { u8 bytes[8]; };
// A tile offset is measured in 32-byte hardware OBJ tile units. An 8bpp
// tile spans two units; this is not a promise that every tile is 4bpp.
struct IndexedResourceTileUnit { u8 bytes[32]; };
struct IndexedResourcePaletteBank { u16 colors[16]; };

struct IndexedResourceSpriteRange
{
    HardwareSpriteOamRecord const * Data() const { return data; }
    u32 Count() const { return data ? count : 0; }

    IndexedResourceSpriteRange(HardwareSpriteOamRecord const * a_data, u16 a_count)
        : data(a_data), count(a_count) {}

    HardwareSpriteOamRecord const * data;
    u16 count;
};

struct IndexedResourceAuxiliaryRange
{
    IndexedResourceAuxiliaryRange(IndexedResourceAuxiliaryRecord const * a_data, u16 a_count)
        : data(a_data), count(a_count) {}

    IndexedResourceAuxiliaryRecord const * data;
    u16 count;
};

struct IndexedResourceTileRange
{
    IndexedResourceTileRange(IndexedResourceTileUnit const * a_data, u16 a_byte_count)
        : data(a_data), byte_count(a_byte_count) {}

    IndexedResourceTileUnit const * GetData() const { return data; }
    u32 GetByteCount() const { return data ? byte_count : 0; }

    IndexedResourceTileUnit const * data;
    u16 byte_count;
};

struct IndexedResourcePaletteRange
{
    IndexedResourcePaletteRange(IndexedResourcePaletteBank const * a_data, u16 a_byte_count)
        : data(a_data), byte_count(a_byte_count) {}

    IndexedResourcePaletteBank const * GetData() const { return data; }
    u32 GetByteCount() const { return data ? byte_count : 0; }

    IndexedResourcePaletteBank const * data;
    u16 byte_count;
};

// OAM and auxiliary ranges count eight-byte entries. Tile/palette range
// lengths are bytes, not unit/bank counts; the archive descriptor counts are
// converted when resolving a group. Original archives have no auxiliary records.
// Each range's trailing two bytes are ABI padding, not stored metadata.
struct IndexedResourceGroupResult
{
    IndexedResourceGroupResult(
        HardwareSpriteOamRecord const * sprite_data = nullptr, u16 sprite_count = 0,
        IndexedResourceTileUnit const * tile_data = nullptr, u16 tile_byte_count = 0,
        IndexedResourcePaletteBank const * palette_data = nullptr, u16 palette_byte_count = 0,
        IndexedResourceAuxiliaryRecord const * auxiliary_data = nullptr, u16 auxiliary_count = 0)
        : sprites(sprite_data, sprite_count), tiles(tile_data, tile_byte_count),
          palettes(palette_data, palette_byte_count), auxiliary(auxiliary_data, auxiliary_count) {}

    IndexedResourceSpriteRange sprites;
    IndexedResourceTileRange tiles;
    IndexedResourcePaletteRange palettes;
    IndexedResourceAuxiliaryRange auxiliary;
};

// Resolve a sequence frame to its sprite group. Static icons use the first frame.
static inline IndexedResourceGroupResult ResolveIndexedResourceGroup(
    IndexedResourceProvider const * resource, u32 index, u32 frame = 0)
{
    return resource->GetGroupData(resource->Resolve(index)[frame].group_index);
}

// An archive borrows its payload; destroying it never frees that payload.
#pragma interface "resource_archive.hh"
struct IndexedResourceArchive : IndexedResourceProvider
{
    // The archive borrows its payload; cleanup releases only the provider base.
    IndexedResourceArchive(void const * data);
    virtual inline ~IndexedResourceArchive();

    IndexedResourceArchiveEntry const * entry_descriptors;
    IndexedResourceArchiveGroupDescriptor const * group_descriptors;
    HardwareSpriteOamRecord const * sprite_descriptors;
    IndexedResourceTileUnit const * tile_units;
    IndexedResourcePaletteBank const * palette_banks;
    IndexedResourceAuxiliaryRecord const * auxiliary_records;
    IndexedResourceEntry const * entries;
    u16 entry_descriptor_count;
    u16 group_descriptor_count;
    u16 sprite_descriptor_count;
    u16 tile_unit_count;
    u16 palette_bank_count;
    u16 auxiliary_count;
    u16 entry_count;

    virtual IndexedResourceResult Resolve(u32 index) const;
    virtual IndexedResourceGroupResult GetGroupData(u32 index) const;
    u16 GetGroupDescriptorCount() const;
    inline u16 GetEntryDescriptorCount() const;
};

inline u16 IndexedResourceArchive::GetEntryDescriptorCount() const
{
    return entry_descriptor_count;
}

#include "resource_archive_lifetimes.hh"

#endif // RESOURCE_ARCHIVE_HH
