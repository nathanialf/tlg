/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_format01327490.h"
#include "tlg_libc.h"

/* derived name: a value held between two others, the high one tested first
 * (seven times below: 0x1329389, 0x13293bd, 0x132940b, 0x1329479, 0x13294a4,
 * 0x13294cf, 0x13294f5) */
static inline int clamp(int value, int low, int high)
{
    value = value < high ? value : high;
    return value > low ? value : low;
}

/* derived name: a float's bits with `shift` added to its exponent, kept
 * within the exponent's eight bits; a zero exponent stays */
static inline u32 scaleExponent(u32 bits, int shift) /* derived name */
{
    const u32 exponent = (bits >> 23) & 0xff;
    u32 moved = 0;
    if (exponent != 0)
        moved = (clamp(exponent + shift, 0, 255) << 23) & 0x7f800000;
    return (bits & 0x807fffff) | moved;
}

/* derived name: a float rounded to the nearest whole value from 0 to
 * `limit` */
static inline u32 roundToLimit(int limit, float value) /* derived name */
{
    return clamp((int)floor(value + 0.5), 0, limit);
}

/* derived names: FUN_01326d20 for a format of three mantissas and a shared
 * exponent (the fourth component; FUN_01329590 unpacks it): the three
 * floats chosen by the swizzle are scaled in their exponent bits by two to
 * their width less one less the largest of their exponents, rounded and
 * limited to their width; the largest exponent, limited to the fourth
 * width's range and biased, is the fourth value */
void FUN_013292d0(const Format01327490 *__restrict format, u32 *__restrict out, const float *in,
                  u32 swizzle)
{
    const float lanes[8] = {0.0f, 1.0f, 0.0f, 0.0f, in[0], in[1], in[2], in[3]};
    const u32 selectX = (swizzle >> 12) & 7;
    const u32 selectY = (swizzle >> 15) & 7;
    const u32 selectZ = (swizzle >> 18) & 7;
    const float values[3] = {lanes[selectX], lanes[selectY], lanes[selectZ]};
    const u32 *raw = reinterpret_cast<const u32 *>(values); /* the floats' bits */
    u32 packed[4];
    const u32 exponentX = (raw[0] >> 23) & 0xff;
    const u32 exponentY = (raw[1] >> 23) & 0xff;
    const u32 exponentZ = (raw[2] >> 23) & 0xff;
    u32 largest = exponentY < exponentZ ? exponentZ : exponentY;
    largest = exponentX < largest ? largest : exponentX;
    const int exponent = largest - 127;
    const int shift = 127 - largest;
    const u32 scaled[3] = {scaleExponent(raw[0], format->bits[0] + shift - 1),
                           scaleExponent(raw[1], format->bits[1] + shift - 1),
                           scaleExponent(raw[2], format->bits[2] + shift - 1)};
    const float *mantissas = reinterpret_cast<const float *>(scaled);
    packed[0] = roundToLimit((1ull << format->bits[0]) - 1, mantissas[0]);
    packed[1] = roundToLimit((1ull << format->bits[1]) - 1, mantissas[1]);
    packed[2] = roundToLimit((1ull << format->bits[2]) - 1, mantissas[2]);
    const int bias = (1ull << (format->bits[3] - 1)) - 1;
    packed[3] = clamp(exponent, -bias, bias + 1) + bias;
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
