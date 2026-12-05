/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"
#include "tlg_libc.h"

/* derived names: its pointer at 0x16c5510 is in the table of conversions at
 * 0x16c5500 (leaf_01328770.cpp's): packs four signed ints in the widths in
 * bits the format gives, each clamped to the width's range (through fmin
 * and fmax), less the width's smallest value and masked to the width */
void FUN_01327f30(u32 *__restrict out, const float *__restrict values,
                  const Format01327490 *__restrict format) /* derived name */
{
    const s32 *in = reinterpret_cast<const s32 *>(values); /* signed values in the four */
    for (int i = 0; i < 4; ++i) {
        const double value = in[i];
        const u32 largest = (1ull << (format->bits[i] - 1)) - 1;
        const s32 clamped = (s32)fmax((s32)~largest, fmin(largest, value));
        out[i] = (clamped - (s32)~largest) & u32((1ull << format->bits[i]) - 1);
    }
}
