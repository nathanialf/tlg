/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"
#include "tlg_libc.h"

/* derived names: its pointer at 0x16c54e0 is in the table of conversions at
 * 0x16c54b0 (FUN_01327490's): packs four floats as signed values of the
 * widths in bits the format gives: each clamped to -1 and 1, moved to 0 and
 * 1, scaled to the width's full range from its smallest value, rounded to
 * nearest and masked to the width */
void FUN_01327680(u32 *__restrict out, const float *__restrict in,
                  const Format01327490 *format) /* derived name */
{
    for (int i = 0; i < 4; ++i) {
        const double unit = fmaxf(fminf(in[i], 1.0f), -1.0f) * 0.5 + 0.5;
        const u32 mask = (1ull << format->bits[i]) - 1;
        const s32 smallest = ~s32((1ull << (format->bits[i] - 1)) - 1);
        const s32 value = (s32)floor(unit * mask + smallest + 0.5);
        out[i] = value & mask;
    }
}
