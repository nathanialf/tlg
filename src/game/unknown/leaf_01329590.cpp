/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"
#include "tlg_libc.h"

/* derived names: FUN_01329160 for a format of three mantissas and a shared
 * exponent (the fourth component): each component's bits taken from the
 * words at its first bit and masked to its width, each mantissa scaled by
 * two to the exponent less the exponent's bias and the mantissa's width,
 * the fourth value 0, and four floats chosen by the swizzle (three bits
 * each from bit 12: 0 to 3 the constants 0, 1, 0, 0, 4 to 7 the unpacked
 * values) */
// NONMATCHING: the frame, the unpacking, the three calls and the selection are the base's. LEFT: the order of the three sums (the shift of each component): the base makes the third's ahead of the first's and the second's (0x1329665 to 0x132966f), this text the first's first; with the third's written first every line of the sums is the base's (round 2314S, a measurement: nothing in the base shows a statement in that order).
void FUN_01329590(const Format01327490 *__restrict format, float *__restrict out, const u32 *in,
                  u32 swizzle)
{
    float lanes[8];
    u32 packed[4];
    for (int i = 0; i < 4; ++i) {
        const u8 word = format->offsets[i] / 32;
        packed[i] = (in[word] >> (format->offsets[i] % 32)) & u32((1ull << format->bits[i]) - 1);
    }
    float values[4];
    const u64 bias = (1ull << (format->bits[3] - 1)) - 1;
    const int exponent = packed[3] + 1;
    const int shifts[3] = {int(format->bits[0] + bias), int(format->bits[1] + bias),
                           int(format->bits[2] + bias)};
    for (int i = 0; i < 3; ++i)
        values[i] = float(packed[i] * ldexp(1.0, exponent - shifts[i]));
    values[3] = 0.0f;
    lanes[0] = 0.0f;
    lanes[1] = 1.0f;
    lanes[2] = 0.0f;
    lanes[3] = 0.0f;
    lanes[4] = values[0];
    lanes[5] = values[1];
    lanes[6] = values[2];
    lanes[7] = values[3];
    const u32 selectX = (swizzle >> 12) & 7;
    const u32 selectY = (swizzle >> 15) & 7;
    const u32 selectZ = (swizzle >> 18) & 7;
    const u32 selectW = (swizzle >> 21) & 7;
    out[0] = lanes[selectX];
    out[1] = lanes[selectY];
    out[2] = lanes[selectZ];
    out[3] = lanes[selectW];
}
