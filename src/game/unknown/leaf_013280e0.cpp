/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"
#include "tlg_libc.h"

/* derived names: its pointer at 0x16c9518 is in the table of conversions
 * at 0x16c54b0 (FUN_01327490's): packs four floats as biased values of the
 * widths in bits the format gives: each clamped to the smallest and the
 * largest signed value of its width, rounded to nearest, the smallest
 * subtracted and the result masked to the width */
void FUN_013280e0(u32 *__restrict out, const float *__restrict in,
                  const Format01327490 *__restrict format) /* derived name */
{
    for (int i = 0; i < 4; ++i) {
        const double value = in[i];
        const u32 largest = (1ull << (format->bits[i] - 1)) - 1;
        const s32 rounded = (s32)floor(fmax((s32)~largest, fmin(largest, value)) + 0.5);
        out[i] = (rounded - (s32)~largest) & u32((1ull << format->bits[i]) - 1);
    }
}
