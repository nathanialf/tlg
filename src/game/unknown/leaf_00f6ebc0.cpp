/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

/* derived name: the size of a value with the sign of another, by their
 * bits (leaf_00fdae80.cpp's) */
static inline float copySign00f6ebc0(float value, float sign)
{
    union {
        float f;
        u32 bits;
    } result, from;

    result.f = value;
    from.f = sign;
    result.bits = (result.bits & 0x7fffffff) | (from.bits & 0x80000000);
    return result.f;
}

/* derived names: the curve FUN_00f6e810 hands FUN_00f6e820: 0 below the
 * start; a value whose size is under the start (or about 0) as it is; else
 * its distance past the start, as a part of the way to the end, through two
 * Hermite segments (0 to 2.9 and 2.9 to 10, then 0.99999), scaled back to
 * the start and the end, with the value's sign */
// NONMATCHING: 346 bytes against 352, 22/72 (3 compiles): the branches, the segments' constants and the
// sign by bits are the base's; left: the two `return value` paths (the base gives each its own
// `vmovaps xmm3, xmm0; ret`), the first segment's registers (p1 in xmm11, the zero p0 in xmm10) and
// the order of the basis's operations after Reassociate (the base: h10's `s + -2` first, then 3 - 2s,
// the sum h11 + h01 + h00 then h10). The factored basis (s^2 (s - 2) + s ...) is further off.
// Two return statements (an early one inside `if (size >= start)` and one at the end) give the same
// bytes as this form (round 1299E). Round 1677E (1 compile, not kept): the matched sibling's basis text
// (leaf_010160e0.cpp: `points = (2 s3 - 3 s2 + 1) p0 + s2 (3 - 2 s) p1; tangents = (s3 - 2 s2 + s) m0 +
// (s3 - s2) m1`), whose base bytes hold the same operations, gives 20/72 here: so the sibling's text is not
// what orders this body. Read from the base's operand orders (Reassociate writes the higher rank first and
// multiplies the two lowest first): `p1 * (3 - 2s)` then `s2 * that`; `m1 * (s2 - s)` then `s * that`;
// but `h00 * p0` and `h10 * m0`: p1 and m1 outrank the polynomials they scale, p0 and m0 do not, and s2
// and s outrank p1 and m1. The build has every segment constant at one rank (four phis of the block). The
// five other copies (0x1015f70, 0x1215490, 0x1227330, 0x124bbe0, 0xfbd880; FUN_01015bd0's callback) are
// not written: they wait on this one.
float FUN_00f6ebc0(float value, float end, float start) /* derived name */
{
    if (value < start)
        return 0.0f;
    const float size = fabsf(value);
    if (size < start || !(size > 1e-10f))
        return value;
    float t = size - start;
    const float range = end - start;
    if ((range > 0.0f ? range : -range) > 1e-10f)
        t /= range;
    float y;
    if (t >= 10.0f) {
        y = 0.99999f;
    } else {
        float s, p0, m0, p1, m1;
        if (t >= 2.9f) {
            s = (t - 2.9f) * 0.140845f;
            p0 = 0.76543f;
            m0 = 0.8330714f;
            p1 = 0.993262f;
            m1 = 0.0245305f;
        } else {
            s = t * 0.344828f;
            p0 = 0.0f;
            m0 = 1.4143474f;
            p1 = 0.76543f;
            m1 = 0.3402686f;
        }
        const float s2 = s * s;
        const float s3 = s2 * s;
        y = (2.0f * s3 - 3.0f * s2 + 1.0f) * p0 + (s3 - 2.0f * s2 + s) * m0 +
            (3.0f * s2 - 2.0f * s3) * p1 + (s3 - s2) * m1;
    }
    return copySign00f6ebc0(y * range + start, value);
}
