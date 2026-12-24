/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_motionwelding.h"

/* The types below are local to this unit while it is their only user; they
 * move to a header when a second one appears (tlg_lib_unknown.h has a
 * thousand includers). */

/* What the convex query is given besides the shapes: the second shape's
 * transform relative to the first, a flag, the distance past which it
 * stops (HK_REAL_MAX, row 33) and a scale. derived names. */
struct ConvexQueryInput000a8aa0 /* derived name */
{
    hkTransform transform; /* derived name */
    int flags;             /* derived name */
    Vec4 maxDistance;      /* derived name */
    float scale;           /* derived name */
};

/* What it returns: the distance in x, the separating normal in the first
 * shape's space and a third vector this caller does not read (the frame
 * holds 48 bytes for it). derived names. */
struct ConvexQueryOutput000a8aa0 /* derived name */
{
    Vec4 distance; /* derived name */
    Vec4 normal;   /* derived name */
    Vec4 point;    /* derived name */
};

/* The convex query between two vertex sets (0xa47e0): the shape and the
 * vertices of each, the input, the cache and the output; it returns a
 * status, above 4 a failure. derived name. */
int FUN_000a47e0(const void *shapeA, const Vec4 *verticesA, int numVerticesA, const void *shapeB,
                 const Vec4 *verticesB, int numVerticesB, const ConvexQueryInput000a8aa0 *input,
                 SimplexCache000a8aa0 *cache, ConvexQueryOutput000a8aa0 *output);

/* The rotation of a direction, its x, y and z broadcast and each scaling a
 * column. The third product is written first, inferred from the sum at
 * 0xa8c7d: Reassociate puts the operand whose column is read first on the
 * left. derived name. */
static inline Vec4 rotate000a8aa0(const hkMatrix3 &m, const Vec4 &v)
{
    return _mm_add_ps(
        _mm_mul_ps(broadcast<2>(v), m.col2),
        _mm_add_ps(_mm_mul_ps(broadcast<0>(v), m.col0), _mm_mul_ps(broadcast<1>(v), m.col1)));
}

/* derived name: the conservative advancement of the cast along its path
 * (at most six steps): each step moves by the distance over the approach
 * speed, queries the shapes at that fraction and takes the new normal,
 * until the distance stops shrinking or the fraction reaches its limit.
 * Returns 1 when no step was taken; else the direction is set to the last
 * normal with its part along the cast's normal removed (normalized, the old
 * direction kept where that is too short) and 0 is returned. */
// NONMATCHING: 145 of 146 (728 bytes, the size equal). At 0xa8bc0 the operands are approach *
// reciprocal, the base's the other way round. With the reciprocal taken ahead of the test
// 0xa8bc0 is equal, and it still comes out behind the test (0xa8bb4, the jb at 0xa8ba6), but the
// translation's read (0xa8be7) then stands behind the minimum.
int FUN_000a8aa0(const LinearCast000a8aa0 &cast, const SimplexCache000a8aa0 &cacheIn,
                 Vec4 &direction)
{
    // the query's input and output declared together (inferred: the output has no constructor
    // to place it): the base reads the table's address ahead of the 1.4f store and clears the
    // step ahead of the last limit's (0xa8ad6, 0xa8af9), as 3.3 does with both in scope here
    ConvexQueryInput000a8aa0 input;
    ConvexQueryOutput000a8aa0 output;
    input.flags = 1;
    const Vec4 tolerance = D_14b2060[2];
    input.scale = 1.4f;
    input.maxDistance = D_14b2060[33];
    input.transform = cast.transform;
    int step = 0;
    Vec4 dir = direction;
    Vec4 distance = _mm_sub_ps(cast.startDistance, cast.tolerance);
    Vec4 fraction = _mm_setzero_ps();
    for (;;) {
        if (step > 5) {
            break;
        }
        SimplexCache000a8aa0 cache = cacheIn;
        const Vec4 approach = negateScalar(_mm_dp_ps(dir, cast.normal, 0x7f));
        if (!_mm_ucomige_ss(_mm_mul_ps(approach, cast.approachScale), cast.minApproach)) {
            break;
        }
        const Vec4 r = _mm_rcp_ps(approach);
        const Vec4 invApproach =
            _mm_mul_ps(r, _mm_sub_ps(_mm_load_ps(D_14b4380), _mm_mul_ps(r, approach)));
        const Vec4 newFraction = _mm_min_ps(_mm_add_ps(_mm_add_ps(fraction, cast.fractionOffset),
                                                       _mm_mul_ps(distance, invApproach)),
                                            cast.maxFraction);
        input.transform.translation =
            _mm_sub_ps(cast.transform.translation, _mm_mul_ps(newFraction, cast.path));
        if (FUN_000a47e0(cast.shapeA, cast.verticesA, cast.numVerticesA, cast.shapeB,
                         cast.verticesB, cast.numVerticesB, &input, &cache, &output) > 4) {
            break;
        }
        dir = rotate000a8aa0(cast.transformA.rotation, output.normal);
        const Vec4 newDistance = _mm_sub_ps(output.distance, cast.tolerance);
        step++;
        if (!_mm_ucomigt_ss(newDistance, tolerance)) {
            break;
        }
        if (_mm_ucomigt_ss(newDistance, _mm_sub_ps(distance, tolerance))) {
            break;
        }
        fraction = newFraction;
        distance = newDistance;
        if (_mm_ucomige_ss(fraction, cast.maxFraction)) {
            break;
        }
    }
    if (step <= 0) {
        return 1;
    }
    const Vec4 normal = cast.normal;
    const Vec4 along = _mm_dp_ps(dir, normal, 0x7f);
    if (_mm_ucomigt_ss(along, _mm_setzero_ps())) {
        const Vec4 v = _mm_sub_ps(dir, _mm_mul_ps(normal, along));
        const Vec4 lengthSquared = _mm_dp_ps(v, v, 0x7f);
        const Vec4 e = _mm_rsqrt_ps(lengthSquared);
        const Vec4 invLength = _mm_mul_ps(
            _mm_mul_ps(e, _mm_load_ps(D_14b4360)),
            _mm_sub_ps(_mm_load_ps(D_14b4390), _mm_mul_ps(lengthSquared, _mm_mul_ps(e, e))));
        direction = _mm_blendv_ps(_mm_mul_ps(v, invLength), direction,
                                  _mm_cmplt_ps(lengthSquared, _mm_set1_ps(0.001f)));
    } else {
        direction = dir;
    }
    return 0;
}
