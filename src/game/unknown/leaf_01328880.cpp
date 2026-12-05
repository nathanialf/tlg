/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"

/* derived names: its pointer at 0x16c5550 is in the table of function
 * pointers at 0x16c5500 (leaf_01328770.cpp's): each of the four values its
 * second argument points to, signed in the width in bits the format gives
 * for it (sign-extended where a bit from its top one up is set), less the
 * width's smallest value, then twice it times the format's matching
 * double at +0x28, less one, converted to a float at its first */
// NONMATCHING: 94/103, the last value's registers only (the base reads it into eax and keeps the
// shift's 1 in esi, this build the other way); every operation and its order the base's
void FUN_01328880(float *__restrict out, const u32 *__restrict in,
                  const Format01327490 *__restrict format) /* derived name */
{
    for (int i = 0; i < 4; ++i) {
        const unsigned bits = format->bits[i];
        const u32 smallest = ~u32((1ull << (bits - 1)) - 1);
        u32 value = in[i];
        if (value & smallest)
            value |= ~u32((1ull << bits) - 1);
        out[i] = (float)((s32)(value - smallest) * 2.0 * format->scale28[i] - 1.0);
    }
}
