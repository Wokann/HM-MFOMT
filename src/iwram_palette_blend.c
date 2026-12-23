#include "rgb5_blend_weights.h"
#include "gbaio.h"
#include "thumb_register_scope.h"
#include <string.h>

SECTION(".text.iwram") void BlendRgb5PaletteBank(u16 * destination, u16 const * first,
    u16 const * second, struct Rgb5BlendWeights weights)
{
    // Each load and store covers two consecutive RGB555 colors.
    typedef u16 AlignedColor ALIGN(4);
    struct BlendTerm {
        u32 weight;
        u32 channels;
    } left, right;
    struct {
        AlignedColor * end;
        u32 colors;
    } bank;
    struct {
        u32 lower;
        u32 upper;
    } red_blue;
    u32 const lower_green = RGB(0, 31, 0);
    u32 const upper_green = lower_green << 16;
    AlignedColor * output = destination;
    AlignedColor const * primary = first;
    AlignedColor const * secondary = second;

    left.channels = weights.first;
    left.weight = left.channels + 1;
    right.weight = weights.second + 1;
    bank.end = destination + PLTT_SIZE_4BPP / sizeof(*destination);

    // Raise the allocation priority of the two masks used throughout the bank.
    THUMB_REGISTER_SCOPE(4, {
        red_blue.upper = RGB(31, 0, 31) << 16;
        red_blue.lower = red_blue.upper >> 16;
    });

    do {
        u32 colors;
        u32 first_channels;
        u32 weighted_sum;
        u32 component;

        // Separate green from red and blue before multiplying the upper color.
        memcpy(&colors, secondary, sizeof(colors));
        right.channels = colors;
        secondary += 2;
        left.channels = red_blue.upper & right.channels;
        component = (right.channels & upper_green) | (left.channels >> 16);
        weighted_sum = component * right.weight;

        memcpy(&colors, primary, sizeof(colors));
        bank.colors = colors;
        primary += 2;
        left.channels = red_blue.upper & bank.colors;
        first_channels = (bank.colors & upper_green) | (left.channels >> 16);

        component = right.channels & red_blue.lower;
        right.channels &= lower_green;
        component |= right.channels << 16;
        left.channels = component * right.weight;
        weighted_sum += first_channels * left.weight;

        component = bank.colors & red_blue.lower;
        bank.colors &= lower_green;
        first_channels = component | (bank.colors << 16);

        // Divide both weighted colors by 32 and repack the two halfwords.
        right.channels = (weighted_sum << 11) & red_blue.upper;
        right.channels |= (weighted_sum >> 5) & upper_green;
        weighted_sum = first_channels * left.weight + left.channels;
        left.channels = (weighted_sum >> 5) & red_blue.lower;
        left.channels |= (weighted_sum >> 21) & lower_green;
        right.channels = left.channels | right.channels;

        // Only 11 bits remain after the shift. This folded branch keeps
        // the packed result in the same register through the store.
        if ((weighted_sum >> 21) & 0x800u)
            right.channels = 0;
        colors = right.channels;
        memcpy(output, &colors, sizeof(colors));
        output += 2;
    } while (output != bank.end);
}
