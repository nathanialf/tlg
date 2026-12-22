/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"

/* derived names: a pixel format's description: the bit width of each of
 * its four channels at +0x6 */
/* derived name: extends the sign of each of four channel values from the
 * channel's width in the format to 32 bits (no direct caller) */
void FUN_01328780(float *__restrict values, const u32 *__restrict in,
                  const Format01327490 *__restrict format) /* derived name */
{
    u32 *out = reinterpret_cast<u32 *>(values); /* the signed values written as they are */
    for (int i = 0; i < 4; ++i) {
        const unsigned bits = format->bits[i];
        u32 value = in[i];
        if (value & ~u32((1ull << (bits - 1)) - 1))
            value |= ~u32((1ull << bits) - 1);
        out[i] = value;
    }
}
