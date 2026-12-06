/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_libc.h"
#include "tlg_simd.h"
#include "tlg_types.h"

/* derived names: an object with a path of points at +0x130 (16 bytes
 * each) and flags at +0x1fc, bit 0 set when the path is given (FUN_0029db90,
 * called by FUN_003073c0). Only those fields are traced. */
struct Path0029db90 /* derived name */
{
    u8 unknown0[0x130];
    Array05943280<Vec4> points; /* +0x130 */
    u8 unknown148[0xb4];
    u8 flags; /* +0x1fc */

    void setPoints(const Array05943280<Vec4> &path); /* derived name */
};

/* derived name: whether a float's bits are a NaN's (the exponent all ones and
 * the mantissa not zero) */
static inline bool isNaN(float value)
{
    union {
        float f;
        u32 u;
    } bits;

    bits.f = value;
    return (bits.u & 0x7f800000) == 0x7f800000 && (bits.u & 0x7fffff) != 0;
}

/* FUN_0029db90: a path of two points or more taken over, unless its length
 * (the sum of its segments') is not a number; bit 0 of the flags set */
// NONMATCHING: 35/102, 412 bytes vs 408: (a) the first point's lanes loaded z, x, y before the loop
// and copied in another order at its latch (FUN_0029dd30's open phi-order residual, same family);
// (b) the NaN test: the base tests the mantissa first (`test eax, 0x7fffff; je`, then the
// exponent), the build the exponent first whichever order the source gives (round 981B)
void Path0029db90::setPoints(const Array05943280<Vec4> &path)
{
    const unsigned count = path.size();
    if (count < 2)
        return;
    float length = 0.0f;
    float fromX = lane(path.at(0), 0);
    float fromY = lane(path.at(0), 1);
    float fromZ = lane(path.at(0), 2);
    for (unsigned i = 1; i < count; ++i) {
        const float toX = lane(path.at(i), 0);
        const float toY = lane(path.at(i), 1);
        const float toZ = lane(path.at(i), 2);
        const float x = toX - fromX;
        const float y = toY - fromY;
        const float z = toZ - fromZ;
        length += sqrtf(x * x + y * y + z * z);
        fromX = toX;
        fromY = toY;
        fromZ = toZ;
    }
    if (isNaN(length))
        return;
    points = path;
    flags |= 1;
}
