/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"
#include "tlg_libc.h"

/* derived names: its pointer at 0x16c5500 is in the table of conversions at
 * 0x16c5500 (leaf_01328770.cpp's): packs four floats as signed values of the
 * widths in bits the format gives: each clamped to -1 and 1, scaled to the
 * largest value of the width less its sign bit, rounded to nearest, less the
 * width's smallest value and masked to the width (the inverse of
 * FUN_01328880) */
void FUN_01327b60(u32 *__restrict out, const float *__restrict in,
                  const Format01327490 *format) /* derived name */
{
    for (int i = 0; i < 4; ++i) {
        const double clamped = fmaxf(fminf(in[i], 1.0f), -1.0f);
        const u32 largest = (1ull << (format->bits[i] - 1)) - 1;
        const s32 value = (s32)floor(clamped * largest + 0.5);
        out[i] = (value - ~largest) & u32((1ull << format->bits[i]) - 1);
    }
}
