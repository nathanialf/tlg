/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_game_format01327490.h"

/* derived names: its pointer at 0x16c5570 is in the table of function
 * pointers at 0x16c5500 (leaf_01328770.cpp's): each of the four values its
 * second argument points to, biased by half the range of the width in bits
 * the format gives for it, times the format's matching double at +0x48 and
 * kept at -1 or above, converted to a float at its first */
void FUN_01328dc0(float *__restrict out, const u32 *__restrict in,
                  const Format01327490 *__restrict format) /* derived name */
{
    for (int i = 0; i < 4; ++i) {
        const s32 value = in[i] + ~u32((1ull << (format->bits[i] - 1)) - 1);
        out[i] = (float)fmax(value * format->scale48[i], -1.0);
    }
}
