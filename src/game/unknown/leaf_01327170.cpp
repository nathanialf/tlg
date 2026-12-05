/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"
#include "tlg_libc.h"

/* derived names: its pointer at 0x16c94c0 is in the table of conversions
 * at 0x16c94b0 (FUN_01327490's): packs four floats as unsigned values of the
 * widths in bits the format gives, each clamped to 0 and the largest value
 * of its width, rounded to nearest and masked to the width */
void FUN_01327170(u32 *__restrict out, const float *__restrict in,
                  const Format01327490 *__restrict format) /* derived name */
{
    for (int i = 0; i < 4; ++i) {
        const double value = in[i];
        const u32 largest = (1ull << format->bits[i]) - 1;
        out[i] = (u32)floor(fmax(fmin(largest, value), 0.0) + 0.5) & largest;
    }
}
