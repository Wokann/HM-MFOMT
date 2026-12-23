#include "rgb5_blend_weights.h"
#include "gbaio.h"
#include <string.h>

extern "C" SECTION(".text.iwram") void BlendRgb5PaletteBank(u16 * destination, u16 const * first,
    u16 const * second, Rgb5BlendWeights weights)
{
    // Keep weight extraction and the low pair in r9 across the packed multiplies.
    register u32 scratch asm("r9") = weights.first;
    u32 const first_weight = scratch + 1;
    u32 const second_weight = weights.second + 1;

    // Bank cursors advance by two 16-bit colors, so each pair starts on a word boundary.
    typedef u16 AlignedColor ALIGN(4);
    AlignedColor * const end = destination + PLTT_SIZE_4BPP / sizeof(*destination);

    u32 upper_red_blue = RGB(31, 0, 31) << 16;
    // Replicate the red and blue fields before extracting the low halfword.
    u32 const paired_red_blue = upper_red_blue + (upper_red_blue >> 16);
    u32 const lower_red_blue = static_cast<u16>(paired_red_blue);
    u32 const lower_green = RGB(0, 31, 0);
    u32 const upper_green = lower_green << 16;


    AlignedColor * output = destination;
    AlignedColor const * primary = first;
    AlignedColor const * secondary = second;


    // Each iteration blends two RGB555 colors. Keep the packed channel
    // carries and read both input pairs before storing the output.
    do {
        u32 transfer;

        // Share r7 between the second input pair and the blended result.
        memcpy(&transfer, secondary, sizeof(transfer));
        register u32 packed_pair asm("r7") = transfer;
        secondary += 2;

        scratch = packed_pair & upper_red_blue;
        u32 component = (packed_pair & upper_green) | (scratch >> 16);
        u32 weighted_sum = component * second_weight;

        // The ARM prologue preserves r11 while it holds the first packed pair.
        memcpy(&transfer, primary, sizeof(transfer));
        register u32 first_pair asm("r11") = transfer;
        primary += 2;
        scratch = first_pair & upper_red_blue;
        u32 first_channels = (first_pair & upper_green) | (scratch >> 16);

        // The two single-pass scopes keep the low mask live across both color calculations.
        do {
            component = packed_pair & lower_red_blue;
            component |= (packed_pair & lower_green) << 16;
            scratch = component * second_weight;

            weighted_sum += first_channels * first_weight;

            component = first_pair & lower_red_blue;
            first_pair &= lower_green;
            first_channels = component | (first_pair << 16);
        } while (0);

        packed_pair = (weighted_sum << 11) & upper_red_blue;
        packed_pair |= (weighted_sum >> 5) & upper_green;

        weighted_sum = first_channels * first_weight + scratch;
        // The second scope keeps the low mask in place for the final packing step.
        do {
            scratch = (weighted_sum >> 5) & lower_red_blue;
            packed_pair |= scratch | ((weighted_sum >> 21) & lower_green);
        } while (0);

        transfer = packed_pair;
        memcpy(output, &transfer, sizeof(transfer));
        output += 2;
    } while (output != end);
}
