#ifndef WORLD_PALETTE_TINT_HH
#define WORLD_PALETTE_TINT_HH

#include "hardware_blend.hh"
#include "resource_archive.hh"
#include "thumb_register_scope.h"
#include <algorithm>

// RGB(0, 9, 8), with the green component built before adding blue.
#define WORLD_EVENING_TINT_COLOR \
    ({ \
        u32 channel = 8; \
        u32 green = RGB(0, channel, 0) | RGB(0, 1, 0); \
        green | RGB(0, 0, channel); \
    })

// Keep a reference to the packed fields across the fill to avoid another copy.
#define TINT_WORLD_BANK(TINT, DEST, SOURCE, FIRST, SECOND, COLOR, FILL) \
    do { \
        Rgb5BlendWeights weights; \
        weights.Set(FIRST, SECOND); \
        u16 * destination = (DEST); \
        Rgb5BlendWeights const & packed_weights = weights; \
        FILL((TINT).colors, (TINT).colors + ARRAY_COUNT((TINT).colors), (COLOR)); \
        BlendRgb5PaletteBank(destination, (TINT).colors, (SOURCE)->base_palette.colors, packed_weights); \
    } while (0)

// Keep the rain color in r6 across the fill. Its zero upper half delays
// loading the weights address without moving the pointer.
#define TINT_RAIN_BANK(TINT, SOURCE) \
    do { \
        Rgb5BlendWeights weights; \
        weights.Set(10, 20); \
        u16 * destination = (SOURCE)->transition_palettes[0].colors; \
        Rgb5BlendWeights const * packed_weights = &weights; \
        u32 rain; \
        THUMB_REGISTER_SCOPE(4, rain = RGB(18, 17, 26)); \
        u32 const color = rain; \
        std::fill((TINT).colors, (TINT).colors + ARRAY_COUNT((TINT).colors), color); \
        packed_weights += (static_cast<u16>(rain) >> 16); \
        BlendRgb5PaletteBank(destination, (TINT).colors, (SOURCE)->base_palette.colors, *packed_weights); \
    } while (0)

// Scale the index before loading the table base to preserve the address calculation order.
// Capture the weights after loading the bank, before filling the tint colors.
#define TINT_SAVED_MAP(BUFFERS, SLOT, FILL, TINT_WEIGHT, MAP_WEIGHT, COLOR) \
    { \
        u32 offset = (SLOT) * sizeof(*(BUFFERS)); \
        IndexedResourcePaletteBank ** buffers = (BUFFERS); \
        IndexedResourcePaletteBank ** slot = reinterpret_cast<IndexedResourcePaletteBank **>( \
            reinterpret_cast<u8 *>(buffers) + offset); \
        Rgb5BlendWeights weights; \
        u32 second = (MAP_WEIGHT); \
        weights.Set(TINT_WEIGHT, second); \
        IndexedResourcePaletteBank * start = *slot; \
        Rgb5BlendWeights const & active = weights; \
        u32 color = (COLOR); \
        std::fill((FILL).colors, (FILL).colors + ARRAY_COUNT((FILL).colors), color); \
        u32 index = 0; \
        IndexedResourcePaletteBank * bank = start; \
        u32 limit; \
        do { \
            BlendRgb5PaletteBank(bank->colors, (FILL).colors, bank->colors, active); \
            ++bank; \
            ++index; \
            limit = GameSceneWorldMap::TIME_PALETTE_BANK_COUNT; \
        } while (index < limit); \
    }

#endif // WORLD_PALETTE_TINT_HH
