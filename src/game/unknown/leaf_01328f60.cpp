/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"

/* derived names: the fourth entry of the function table at 0x16c5570 (the
 * second is FUN_01328ed0): converts four ints to floats, each less half its
 * range, the range's bit counts the bytes at +0x6 to +0x9 of its third
 * argument (the int plus the complement of the mask of one bit fewer). The
 * types are not traced. */
void FUN_01328f60(float *__restrict out, const u32 *__restrict packed,
                  const Format01327490 *__restrict format) /* derived name */
{
    const int *in = reinterpret_cast<const int *>(packed); /* signed values */
    for (int i = 0; i < 4; ++i)
        out[i] = static_cast<float>(in[i] + ~int((1ull << (format->bits[i] - 1)) - 1));
}
