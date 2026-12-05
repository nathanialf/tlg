/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"
#include "tlg_libc.h"

/* derived names: its pointer at 0x16c54b0 is in the table of conversions at
 * 0x16c54b0 (FUN_01327490's): packs four floats as unsigned values of the
 * widths in bits the format gives: each clamped to 0 and 1, scaled to the
 * width's largest value, rounded to nearest and masked to the width */
void FUN_01326e60(u32 *__restrict out, const float *__restrict in,
                  const Format01327490 *format) /* derived name */
{
    for (int i = 0; i < 4; ++i) {
        const double clamped = fmaxf(fminf(in[i], 1.0f), 0.0f);
        const u32 largest = (1ull << format->bits[i]) - 1;
        out[i] = (u32)floor(clamped * largest + 0.5) & largest;
    }
}
