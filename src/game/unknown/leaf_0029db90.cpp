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

/* derived name: whether a float's bits are a NaN's: the mantissa not zero
 * (asked first, 0x29dc5d, as in FUN_0029d610 beside it, 0x29daee; the other
 * files' tests found ask the exponent first), then the exponent all ones */
static inline bool isNaN(float value)
{
    union {
        float f;
        u32 u;
    } bits;

    bits.f = value;
    if ((bits.u & 0x7fffff) != 0 && (bits.u & 0x7f800000) == 0x7f800000)
        return true;
    return false;
}

/* FUN_0029db90: a path of two points or more taken over, unless its length
 * (the sum of its segments', summed as FUN_0029deb0 sums a line's) is not a
 * number; bit 0 of the flags set */
// NONMATCHING: 99/101 at the base's 408 bytes: one pair ahead of the loop, the zero of the square
// root's test (0x29dbc1) before the index's 1 (0x29dbc6), stands the other way
void Path0029db90::setPoints(const Array05943280<Vec4> &path)
{
    const unsigned count = path.size();
    if (count < 2)
        return;
    float length = 0.0f;
    for (unsigned i = 1; i < count; ++i) {
        const float x = lane(path.at(i), 0) - lane(path.at(i - 1), 0);
        const float y = lane(path.at(i), 1) - lane(path.at(i - 1), 1);
        const float z = lane(path.at(i), 2) - lane(path.at(i - 1), 2);
        length += sqrtf(x * x + y * y + z * z);
    }
    if (isNaN(length))
        return;
    points = path;
    flags |= 1;
}
