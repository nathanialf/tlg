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
// NONMATCHING: 124/137 at 498 of 500: the frame, the unpacking and the three calls are the base's.
// LEFT, two things. (1) The three sums: the base makes the third component's first (0x1329665), then
// the first's (0x132966a) and the second's (0x132966f), each the bits and then the bias; here they
// stand in the text's order and the first is the bias and then the bits (Reassociate ranks the first
// bits' load below the bias; level with it when `values` is declared after the exponent). (2) The
// registers of the four floats selected: the base has the second in r8d, the third in ecx and the
// fourth in edx (0x1329746 to 0x132974f), here ecx, edx and esi. Measured (round 2314S, a diagnostic
// and no text of the developers'): `values` declared after the exponent and the third sum's
// statement first give the base's code up to the selection (130/137); (2) is left as it was. No byte
// shows why the third sum is first: each sum stays in a register until its own call (0x1329678,
// 0x1329686, 0x13296b2). FUN_013282e0, FUN_01329160, FUN_01326d20 and FUN_01328ff0 are left with the
// same selection. The whole module gives this function the same code. Excluded by bytes: one loop
// holding the sum and the call (the sums made after the calls); the bias as a 32-bit value
// (reassociated with the exponent); the bias taken before the unpacking loop (13/139); the sums in a
// loop of their own. The call is the import of NID JrwFIMzKNr0 = "ldexp" (tools/nid_names.py --name
// ldexp).
void FUN_01329590(const Format01327490 *__restrict format, float *out, const u32 *in, u32 swizzle)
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
    const float x = lanes[(swizzle >> 12) & 7];
    const float y = lanes[(swizzle >> 15) & 7];
    const float z = lanes[(swizzle >> 18) & 7];
    const float w = lanes[(swizzle >> 21) & 7];
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}
