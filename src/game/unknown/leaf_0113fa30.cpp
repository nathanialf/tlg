/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_halfaxes0111e0ed.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a copy of FUN_00fdad10 (leaf_00fdad10.cpp, where it is
 * described) over its own unit's constants: the reciprocal length of b
 * divided by a component by component.
 * NOINLINE (D106): the base calls it at all nine sites (seven in FUN_01114f30: 0x111da0d, 0x111eeb8, 0x111eefc,
 * 0x111f15e, 0x111f1a2, 0x111f357, 0x111f39b; two in FUN_0141f490: 0x142391a, 0x1423957) and jumps to it nowhere, and
 * neither caller holds a copy of the body; without the mark this build takes it in line at the seven. */
/* The magnitude written out, not fabsf: the library call's fold of
 * fabsf(x * x) to x * x (SimplifyLibCalls) would drop the base's mask of
 * each square; the select becomes the mask in code generation. */
static inline float absolute(float x) /* derived name */
{
    return x > 0.0f ? x : -x;
}

static inline float quotientSquared(float n, float d) /* derived name */
{
    const float dd = d * d;
    return absolute(dd) > 1e-10f ? n * n / dd : 0.0f;
}

NOINLINE float FUN_0113fa30(float ax, float ay, float az, float bx, float by,
                            float bz) /* derived name */
{
    if (!(absolute(ax * bx + ay * by + az * bz) > 1e-10f))
        return 0.0f;
    const float qx = quotientSquared(bx, ax);
    const float qy = quotientSquared(by, ay);
    const float qz = quotientSquared(bz, az);
    const float sum = qx + qy + qz;
    if (!(absolute(sum) > 1e-10f))
        return 0.0f;
    return 1.0f / sqrtf(sum < 0.0f ? 0.0f : sum);
}

/* in line in FUN_01114f30 at its two sites (0x111ee09 to 0x111eefc, 0x111f0af to 0x111f1a2), brought there by the link: y's side
 * is asked first, then x's, each for both bodies */
void reachesAlong(const HalfAxes0111e0ed &inner, const HalfAxes0111e0ed &outer, const Float4A &way,
                  float &near, float &far)
{
    /* both are read ahead of the tests (0x111ee09 and 0x111ee13, 0x111f0af and 0x111f0b9) */
    const float y = way.y;
    const float x = way.x;
    float farY, nearY, farX, nearX;
    if (y < 0.0f) {
        farY = outer.down;
        nearY = inner.down;
    } else {
        farY = outer.up;
        nearY = inner.up;
    }
    if (x < 0.0f) {
        farX = outer.left;
        nearX = inner.left;
    } else {
        farX = outer.right;
        nearX = inner.right;
    }
    far = FUN_0113fa30(farX, farY, outer.depth, x, y, way.z);
    near = FUN_0113fa30(nearX, nearY, inner.depth, x, y, way.z);
}
