/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_format01327490.h"

/* derived names: its pointer at 0x16c5568 is in the table of function
 * pointers at 0x16c5500 (leaf_01328770.cpp's): each of the four unsigned
 * values its second argument points to times the format's matching double
 * at +0x28, the first three taken from sRGB to linear (the power 2.4 above
 * the threshold, the slope 1/12.92 below it), converted to floats at its
 * first */
void FUN_01328ca0(float *__restrict out, const u32 *__restrict in,
                  const Format01327490 *format) /* derived name */
{
    for (int i = 0; i < 3; ++i) {
        double value = in[i] * format->scale28[i];
        if (value > 0.0404482362771082)
            value = pow((value + 0.055) / 1.055, 2.4);
        else
            value = value / 12.92;
        out[i] = (float)value;
    }
    out[3] = (float)(in[3] * format->scale28[3]);
}
