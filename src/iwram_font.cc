#include "font.hh"

// The bottom tile pair begins after both of the top tiles.
static inline u32 * NextGlyphTileRow(u32 * row, u32 line)
{
    if (line == FONT_TILE_ROWS)
        row += FONT_TILE_ROWS;
    return row;
}

extern "C" SECTION(".text.iwram") void DrawGlyph2Tile(FontDoubleWidthGlyph const * glyph, FontGlyphTiles * destination)
{
    uptr source_address = reinterpret_cast<uptr>(glyph);
    u32 * row = *destination;
    u32 previous_right = 0;
    u32 previous_left = 0;
    u32 line = 0;

    do {
        row[FONT_TILE_ROWS] = 0;
        ++line;
        *row = 0;
        ++row;
    } while (line < FONT_GLYPH_TOP_MARGIN);

    // Load each aligned word once, then shift out completed rows.
    u32 packet;
    do {
        u32 pixel = 1;
        u32 bit = 0x80;
        u32 left = 0;
        u32 right = 0;
        if ((source_address & 3) == 0)
            packet = *reinterpret_cast<u32 const *>(source_address);
        else
            packet >>= 16;
        source_address += 2;

        u32 const previous_left_edge = previous_left >> 28;
        u32 const previous_right_shadow = previous_right << 4;
        u32 const previous_left_shadow = previous_left << 4;

        do {
            if ((packet & bit) != 0)
                left |= pixel;
            if ((packet & (bit << 8)) != 0)
                right |= pixel;
            pixel <<= 4;
            bit >>= 1;
        } while (bit != 0);

        // Carry the overflow pixel from the left tile into the right tile.
        right = (right << 4) | (left >> 28);
        // The single pass keeps the left tile live in ip and the row pointer in lr.
        do {
            left <<= 4;
        } while (0);
        u32 const offset_right = (right << 4) | previous_left_edge;

        // The current edge also contributes to the shadow in the right tile.
        u32 const edge_shadow = (left >> 28) | previous_right_shadow;
        u32 shadow = (offset_right | edge_shadow) & ~right;
        u32 const composite_right = right | (shadow << 1);
        shadow = previous_left_shadow | (left << 4);
        shadow &= ~left;
        previous_right = right;
        ++line;
        row[FONT_TILE_ROWS] = composite_right;
        *row = left | (shadow << 1);
        ++row;
        previous_left = left;
        row = NextGlyphTileRow(row, line);
    } while (line < FONT_GLYPH_TOP_MARGIN + FONT_GLYPH_ROWS);

    u32 const right_bottom = (previous_right << 4) | (previous_left >> 28);
    // Apply the shadow color first so the bottom row uses the saved left tile.
    previous_left <<= 1;
    u32 const bottom_shadow = previous_left << 4;
    previous_right = 0;
    row[FONT_TILE_ROWS] = right_bottom << 1;
    ++line;
    *row = bottom_shadow;
    ++row;
    row = NextGlyphTileRow(row, line);
    if (line < 2 * FONT_TILE_ROWS) {
        u32 const zero = previous_right;
        do {
            row[FONT_TILE_ROWS] = zero;
            ++line;
            *row = zero;
            ++row;
            row = NextGlyphTileRow(row, line);
        } while (line < 2 * FONT_TILE_ROWS);
    }
}

extern "C" SECTION(".text.iwram") void DrawGlyph1Tile(FontSingleWidthGlyph const * glyph, FontGlyphTiles * destination)
{
    uptr source_address = reinterpret_cast<uptr>(glyph);
    u32 * row = *destination;
    u32 line = 0;
    u32 previous = 0;

    do {
        row[FONT_TILE_ROWS] = 0;
        ++line;
        *row = 0;
        ++row;
    } while (line < FONT_GLYPH_TOP_MARGIN);

    u32 packet;
    u32 foreground;
    u32 edge;
    u32 shadow_bits;

    // Load each aligned word once, then shift out completed rows.
    do {
        u32 pixel = 1;
        u32 bit = 0x80;
        foreground = 0;
        if ((source_address & 3) == 0)
            packet = *reinterpret_cast<u32 const *>(source_address);
        else
            packet >>= 8;
        ++source_address;

        u32 previous_edge = previous >> 28;
        shadow_bits = previous << 4;

        do {
            if ((packet & bit) != 0)
                foreground |= pixel;
            pixel <<= 4;
            bit >>= 1;
        } while (bit != 0);

        // Leave one clear column and carry its shadow into the right tile.
        foreground <<= 4;
        u32 left = (shadow_bits | (foreground << 4)) & ~foreground;
        // Keep the saved row separate so the ARM edge shift still reads the current ink.
        do {
            previous = foreground;
        } while (0);
        edge = foreground >> 28;
        shadow_bits = (edge | previous_edge) << 1;
        left = foreground | (left << 1);
        row[FONT_TILE_ROWS] = shadow_bits;
        ++line;
        *row = left;
        ++row;
        row = NextGlyphTileRow(row, line);
    } while (line < FONT_GLYPH_TOP_MARGIN + FONT_GLYPH_ROWS);

    // Only the final edge casts a shadow into the lower right tile.
    foreground = edge;
    u32 const right_bottom = foreground << 1;
    shadow_bits = previous << 5;
    previous = 0;
    row[FONT_TILE_ROWS] = right_bottom;
    ++line;
    *row = shadow_bits;
    ++row;
    row = NextGlyphTileRow(row, line);
    if (line < 2 * FONT_TILE_ROWS) {
        // Reuse the ink accumulator for the cleared rows below the shadow.
        foreground = previous;
        u32 const blank = foreground;
        do {
            row[FONT_TILE_ROWS] = blank;
            ++line;
            *row = blank;
            ++row;
            row = NextGlyphTileRow(row, line);
        } while (line < 2 * FONT_TILE_ROWS);
    }
}
