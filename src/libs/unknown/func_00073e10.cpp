/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* As the sphere's (0x3c6d0): the directions of a 16 by 16 grid of
 * coordinates from 0 to 1 in fifteenths, here turned from z onto the
 * segment's axis and scaled by the convex radius, each moved to the end of
 * the segment on its side of the middle; then the convex hull of those
 * points written as the geometry when it is solid. */
// NONMATCHING: 82 of 218 (1028 bytes against 1012), every block and every instruction from the
// grid's loop on the base's; left, the shortest rotation's registers and schedule: the base holds
// the 1.5 constant in xmm10, the zero in xmm8, the cross product in xmm9 and the cosine's inverse
// in xmm6, here xmm9, xmm8, xmm5 and xmm10 (the high registers' 3-byte encodings are the size and
// the loop's alignment padding), and the scheduler takes the cross product's first shuffle before
// c * e * e (list-ilp). Cross product first in the source: 54 of 218.
hkResult hknpCapsuleShape::FUN_00073e10(const hknpShapeSlot29Input &input,
                                        hkGeometry *geometryOut) const
{
    const hkVector4 ends[2] = {a, b};
    const Vec4 axis = normalized3(_mm_sub_ps(a.quad, b.quad));
    hkQuaternion orientation;
    orientation.setShortestRotation(D_14b2060[31], axis);

    const Vec4 radius = _mm_set1_ps(convexRadius);
    hkArray<hkVector4> points;
    points.reserve(hkContainerHeapAllocator::get(), 16 * 16);
    for (int i = 0; i < 16; i++) {
        hkVector4 coordinates;
        coordinates.quad = _mm_setzero_ps();
        lane(coordinates.quad, 0) = float(i) * (1.0f / 15.0f);
        for (int j = 0; j < 16; j++) {
            lane(coordinates.quad, 1) = float(j) * (1.0f / 15.0f);
            hkVector4 direction;
            FUN_000c05b0(coordinates, direction);
            const Vec4 point = _mm_mul_ps(radius, rotatedDir(orientation, direction.quad));
            const int side = _mm_cvtss_f32(_mm_dp_ps(point, axis, 0x7f)) < 0.0f;
            direction.quad = _mm_add_ps(point, ends[side].quad);
            points.pushBackUnchecked(direction);
        }
    }

    hkgpConvexHull hull;
    hkStridedVertices stridedVertices(points);
    hkgpConvexHull::BuildConfig config;
    hkResult result = HK_FAILURE;
    if (hull.FUN_000b3950(stridedVertices, config) == 3) {
        result = HK_SUCCESS;
        hull.FUN_000bcee0(0, *geometryOut, -1, true);
    }
    return result;
}
