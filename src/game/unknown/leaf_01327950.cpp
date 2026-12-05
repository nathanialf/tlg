/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"
#include "tlg_libc.h"

/* derived names: its pointer at 0x16c54f8 is in the table of conversions at
 * 0x16c54b0 (FUN_01327490's): packs four floats as unsigned values of the
 * widths in bits the format gives, each clamped to 0 and 1: the first three
 * taken from linear to sRGB (the power 1/2.4 above the threshold, the slope
 * 12.92 below it, the inverse of FUN_01328ca0), then each scaled to the
 * width's largest value, rounded to nearest and masked to the width */
void FUN_01327950(u32 *__restrict out, const float *__restrict in,
                  const Format01327490 *format) /* derived name */
{
    for (int i = 0; i < 3; ++i) {
        double value = fmaxf(fminf(in[i], 1.0f), 0.0f);
        if (value > 0.00313066844250063)
            value = pow(value, 1.0 / 2.4) * 1.055 - 0.055;
        else
            value = value * 12.92;
        const u32 largest = (1ull << format->bits[i]) - 1;
        out[i] = (u32)floor(value * largest + 0.5) & largest;
    }
    const double alpha = fmaxf(fminf(in[3], 1.0f), 0.0f);
    const u32 largest = (1ull << format->bits[3]) - 1;
    out[3] = (u32)floor(alpha * largest + 0.5) & largest;
}
