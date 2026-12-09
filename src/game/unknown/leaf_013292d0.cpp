/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"
#include "tlg_libc.h"

/* derived name: a float's bits with `shift` added to its exponent, kept
 * within the exponent's eight bits; a zero exponent stays */
static inline u32 scaleExponent(u32 bits, int shift) /* derived name */
{
    const u32 exponent = (bits >> 23) & 0xff;
    u32 moved = 0;
    if (exponent != 0) {
        int e = exponent + shift;
        e = e < 255 ? e : 255;
        e = e > 0 ? e : 0;
        moved = (e << 23) & 0x7f800000;
    }
    return (bits & 0x807fffff) | moved;
}

/* derived name: a float rounded to the nearest unsigned value of `bits`
 * bits */
static inline u32 roundToBits(float value, u8 bits) /* derived name */
{
    const int limit = (1ull << bits) - 1;
    int rounded = (int)floor(value + 0.5);
    rounded = rounded < limit ? rounded : limit;
    return rounded > 0 ? rounded : 0;
}

/* derived names: FUN_01326d20 for a format of three mantissas and a shared
 * exponent (the fourth component; FUN_01329590 unpacks it): the three
 * floats chosen by the swizzle are scaled in their exponent bits by two to
 * their width less one less the largest of their exponents, rounded and
 * limited to their width; the largest exponent, limited to the fourth
 * width's range and biased, is the fourth value */
// NONMATCHING: 96/196 at 701 of 697: the selection, the three exponent scalings, the three roundings, the shared exponent and the packing are the base's instructions in the base's order. LEFT: (1) `largest - 127` (0x13293e4, `add r8d, -0x7f`) stands in the block before the third scaling's test in the base, in the last block here (written after the roundings; written first it would stand in the entry block: not tried); (2) the registers that follow: 127 in r12d (r8d here), the second float in r11d (r12d), the third exponent in r13d (r11d), the largest in r8d (r13d), 0 in r15d and -1 in r14d (swapped here). Settled by compiles: the scaling is PER COMPONENT, not a loop (in a loop Reassociate folds `127 - largest` with the `- 1` into 126; the base keeps 127 and `lea ebx, [rbx + rcx - 1]`: the difference was a leaf with three uses when Reassociate ran); the rounding is per component too (in a loop the float's `vmovd` is made at the scaling, GVN's forwarding; the base makes it at the rounding); the three selections are computed before the three loads (0x1329315..0x132931f).
void FUN_013292d0(const Format01327490 *__restrict format, u32 *__restrict out, const float *in,
                  u32 swizzle)
{
    const float lanes[8] = {0.0f, 1.0f, 0.0f, 0.0f, in[0], in[1], in[2], in[3]};
    const u32 selectX = (swizzle >> 12) & 7;
    const u32 selectY = (swizzle >> 15) & 7;
    const u32 selectZ = (swizzle >> 18) & 7;
    const float x = lanes[selectX];
    const float y = lanes[selectY];
    const float z = lanes[selectZ];
    const float values[3] = {x, y, z};
    const u32 *raw = reinterpret_cast<const u32 *>(values); /* the floats' bits */
    u32 packed[4];
    const u32 exponentX = (raw[0] >> 23) & 0xff;
    const u32 exponentY = (raw[1] >> 23) & 0xff;
    const u32 exponentZ = (raw[2] >> 23) & 0xff;
    u32 largest = exponentY < exponentZ ? exponentZ : exponentY;
    largest = exponentX < largest ? largest : exponentX;
    const int shift = 127 - largest;
    const u32 scaled[3] = {scaleExponent(raw[0], format->bits[0] + shift - 1),
                           scaleExponent(raw[1], format->bits[1] + shift - 1),
                           scaleExponent(raw[2], format->bits[2] + shift - 1)};
    const float *mantissas = reinterpret_cast<const float *>(scaled);
    packed[0] = roundToBits(mantissas[0], format->bits[0]);
    packed[1] = roundToBits(mantissas[1], format->bits[1]);
    packed[2] = roundToBits(mantissas[2], format->bits[2]);
    const int bias = (1ull << (format->bits[3] - 1)) - 1;
    int exponent = largest - 127;
    exponent = exponent < bias + 1 ? exponent : bias + 1;
    exponent = exponent > -bias ? exponent : -bias;
    packed[3] = exponent + bias;
    out[0] = 0;
    out[1] = 0;
    out[2] = 0;
    out[3] = 0;
    for (int i = 0; i < 4; ++i) {
        const u32 value = packed[i] << (format->offsets[i] % 32);
        const u8 word = format->offsets[i] / 32;
        out[word] |= value;
    }
    switch (format->elementBits) {
    case 8:
        out[0] |= out[0] << 8;
    case 16:
        out[0] |= out[0] << 16;
    }
}
