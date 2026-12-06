/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"

/* derived names: the fourth entry of the function table at 0x16c5570 (the
 * second is FUN_01328ed0): converts four ints to floats, each less half its
 * range, the range's bit counts the bytes at +0x6 to +0x9 of its third
 * argument (the int plus the complement of the mask of one bit fewer). The
 * types are not traced. */
// NONMATCHING: 136 bytes as the base, 15/40 (round 1213S): the mask as a 64-bit shift truncated before its decrement (`1ULL << n`, the base's `shl rax; dec eax; not eax; add`) is landed; left the schedule: the base loads the next element's bit count before the previous float's store (the byte load not ordered after the float store: leaf_01328ef0.cpp's class), the build after it. The four values computed before the four stores give 124 bytes (measured).
void FUN_01328f60(float *out, const u32 *packed, const Format01327490 *format) /* derived name */
{
    const int *in = reinterpret_cast<const int *>(packed); /* signed values */
    out[0] = static_cast<float>(in[0] + ~static_cast<int>((1ULL << (format->bits[0] - 1)) - 1));
    out[1] = static_cast<float>(in[1] + ~static_cast<int>((1ULL << (format->bits[1] - 1)) - 1));
    out[2] = static_cast<float>(in[2] + ~static_cast<int>((1ULL << (format->bits[2] - 1)) - 1));
    out[3] = static_cast<float>(in[3] + ~static_cast<int>((1ULL << (format->bits[3] - 1)) - 1));
}
