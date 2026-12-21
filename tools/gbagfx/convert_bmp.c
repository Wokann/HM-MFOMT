#include <limits.h>
#include <stdint.h>
#include "global.h"
#include "convert_bmp.h"
#include "gfx.h"
#include "util.h"

static uint16_t ReadLe16(const unsigned char *bytes)
{
    return bytes[0] | (uint16_t)bytes[1] << 8;
}

static uint32_t ReadLe32(const unsigned char *bytes)
{
    return ReadLe16(bytes) | (uint32_t)ReadLe16(bytes + 2) << 16;
}

void ReadBmp(char *path, struct Image *image)
{
    int size;
    unsigned char *data = ReadWholeFile(path, &size);

    // Accept uncompressed, indexed Windows BMPs with a BITMAPINFOHEADER or later.
    if (size < 54 || data[0] != 'B' || data[1] != 'M')
        FATAL_ERROR("\"%s\" is not a supported BMP.\n", path);

    uint32_t pixelsOffset = ReadLe32(data + 10);
    uint32_t headerSize = ReadLe32(data + 14);
    uint32_t width = ReadLe32(data + 18);
    uint32_t storedHeight = ReadLe32(data + 22);
    uint16_t sourceDepth = ReadLe16(data + 28);
    bool bottomUp = (storedHeight & 0x80000000u) == 0;
    uint32_t height = bottomUp ? storedHeight : 0u - storedHeight;

    if (headerSize < 40 || pixelsOffset < 14 || headerSize > pixelsOffset - 14
        || pixelsOffset > (uint32_t)size || ReadLe16(data + 26) != 1 || ReadLe32(data + 30) != 0
        || (sourceDepth != 1 && sourceDepth != 4 && sourceDepth != 8))
        FATAL_ERROR("\"%s\" must be an uncompressed 1-, 4-, or 8-bit indexed BMP.\n", path);

    if (width == 0 || height == 0 || width % 8 != 0 || height % 8 != 0
        || (uint64_t)width * height > INT_MAX)
        FATAL_ERROR("\"%s\" must have positive tile-aligned BMP dimensions.\n", path);

    size_t bmpRowBytes = ((uint64_t)width * sourceDepth + 31) / 32 * 4;
    if (bmpRowBytes > ((uint32_t)size - pixelsOffset) / height)
        FATAL_ERROR("\"%s\" has truncated BMP pixel data.\n", path);

    unsigned int colors = ReadLe32(data + 46);
    if (colors == 0)
        colors = 1u << sourceDepth;
    if (colors > 1u << sourceDepth || (pixelsOffset - 14 - headerSize) / 4 < colors)
        FATAL_ERROR("\"%s\" has an invalid BMP palette.\n", path);

    size_t tileRowBytes = (uint64_t)width * image->bitDepth / 8;
    image->pixels = calloc(height, tileRowBytes);
    if (image->pixels == NULL)
        FATAL_ERROR("Failed to allocate BMP pixel buffer.\n");
    image->width = width;
    image->height = height;

    // An 8-bit authoring image can display one palette bank per 4bpp tile.
    // The tile stores the low nibble; the game selects the palette at runtime.
    bool banked = sourceDepth == 8 && image->bitDepth == 4;
    image->hasPalette = true;
    for (uint32_t y = 0; y < height; y++) {
        uint32_t bmpY = bottomUp ? height - 1 - y : y;
        const unsigned char *source = data + pixelsOffset + bmpY * bmpRowBytes;
        uint32_t tileY = y & ~7u;
        uint32_t bmpTileY = bottomUp ? height - 1 - tileY : tileY;
        const unsigned char *tileTop = data + pixelsOffset + bmpTileY * bmpRowBytes;
        unsigned char *destination = image->pixels + y * tileRowBytes;
        for (uint32_t x = 0; x < width; x++) {
            size_t sourceBit = (size_t)x * sourceDepth;
            unsigned int index = (source[sourceBit / 8] >> (8 - sourceDepth - sourceBit % 8))
                & ((1u << sourceDepth) - 1);
            if (index >= colors)
                FATAL_ERROR("\"%s\" uses an undefined BMP palette index.\n", path);
            if (banked) {
                if (index >> 4 != tileTop[x & ~7u] >> 4)
                    FATAL_ERROR("\"%s\" mixes palette banks within tile (%u, %u).\n", path, x / 8, y / 8);
                index &= 0xF;
            }
            if (index >= 1u << image->bitDepth)
                FATAL_ERROR("\"%s\" has an out-of-range palette index for %dbpp.\n", path, image->bitDepth);
            size_t bit = (size_t)x * image->bitDepth;
            destination[bit / 8] |= index << (8 - image->bitDepth - bit % 8);
        }
    }

    free(data);
}
