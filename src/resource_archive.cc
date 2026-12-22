#include "prelude.h"
#pragma implementation "resource_archive.hh"
#include "resource_archive.hh"

IndexedResourceArchive::IndexedResourceArchive(void const * data)
{
    if (data != nullptr) {
        // Each count occupies a word in the archive. The loader reads its low halfword.
        entry_descriptor_count = *static_cast<u16 const *>(data);
        data = static_cast<u32 const *>(data) + 1;
        entry_descriptors = static_cast<IndexedResourceArchiveEntry const *>(data);
        data = entry_descriptors + entry_descriptor_count;

        group_descriptor_count = *static_cast<u16 const *>(data);
        data = static_cast<u32 const *>(data) + 1;
        group_descriptors = static_cast<IndexedResourceArchiveGroupDescriptor const *>(data);
        data = group_descriptors + group_descriptor_count;

        sprite_descriptor_count = *static_cast<u16 const *>(data);
        data = static_cast<u32 const *>(data) + 1;
        sprite_descriptors = static_cast<HardwareSpriteOamRecord const *>(data);
        data = sprite_descriptors + sprite_descriptor_count;

        tile_unit_count = *static_cast<u16 const *>(data);
        data = static_cast<u32 const *>(data) + 1;
        tile_units = static_cast<IndexedResourceTileUnit const *>(data);
        data = tile_units + tile_unit_count;

        palette_bank_count = *static_cast<u16 const *>(data);
        data = static_cast<u32 const *>(data) + 1;
        palette_banks = static_cast<IndexedResourcePaletteBank const *>(data);
        data = palette_banks + palette_bank_count;

        auxiliary_count = *static_cast<u16 const *>(data);
        data = static_cast<u32 const *>(data) + 1;
        auxiliary_records = static_cast<IndexedResourceAuxiliaryRecord const *>(data);
        data = auxiliary_records + auxiliary_count;

        entry_count = *static_cast<u16 const *>(data);
        void const * frames = static_cast<u32 const *>(data) + 1;
        entries = static_cast<IndexedResourceEntry const *>(frames);
    } else {
        entry_descriptor_count = 0;
        entry_descriptors = nullptr;
        group_descriptor_count = 0;
        group_descriptors = nullptr;
        sprite_descriptor_count = 0;
        sprite_descriptors = nullptr;
        tile_unit_count = 0;
        tile_units = nullptr;
        palette_bank_count = 0;
        palette_banks = nullptr;
        auxiliary_count = 0;
        auxiliary_records = nullptr;
        entry_count = 0;
        entries = nullptr;
    }
}

IndexedResourceResult IndexedResourceArchive::Resolve(u32 index) const
{
    if (index < entry_descriptor_count) {
        IndexedResourceArchiveEntry const & descriptor = entry_descriptors[index];
        return IndexedResourceResult(entries + descriptor.first_entry_index, descriptor.entry_count);
    }

    return IndexedResourceResult(nullptr, 0);
}

IndexedResourceGroupResult IndexedResourceArchive::GetGroupData(u32 index) const
{
    if (index < group_descriptor_count) {
        IndexedResourceArchiveGroupDescriptor const & descriptor = group_descriptors[index];
        u16 const sprite_first_index = descriptor.sprite_first_index;
        u16 const sprite_count = descriptor.sprite_count;

        // Compute byte offsets first to preserve the Thumb register order.
        uptr const tile_address = descriptor.tile_first_index * sizeof(IndexedResourceTileUnit)
            + (uptr)tile_units;
        u16 const tile_unit_count = descriptor.tile_unit_count;

        uptr const palette_address = descriptor.palette_first_index * sizeof(IndexedResourcePaletteBank)
            + (uptr)palette_banks;
        u16 const palette_bank_count = descriptor.palette_bank_count;

        u16 const auxiliary_first_index = descriptor.auxiliary_first_index;
        u16 const auxiliary_count = descriptor.auxiliary_count;

        uptr const sprite_address = sprite_first_index * sizeof(HardwareSpriteOamRecord)
            + (uptr)sprite_descriptors;

        return IndexedResourceGroupResult(
            (HardwareSpriteOamRecord const *)sprite_address, sprite_count,
            (IndexedResourceTileUnit const *)tile_address, tile_unit_count * sizeof(IndexedResourceTileUnit),
            (IndexedResourcePaletteBank const *)palette_address, palette_bank_count * sizeof(IndexedResourcePaletteBank),
            auxiliary_records + auxiliary_first_index, auxiliary_count);
    }

    return IndexedResourceGroupResult();
}

u16 IndexedResourceArchive::GetGroupDescriptorCount() const
{
    return group_descriptor_count;
}
