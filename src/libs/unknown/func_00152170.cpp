/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

/* The closest point of a convex hull of planes to a point (0x187750, in
 * func_00188540.cpp). derived name. */
bool FUN_00187750(const Vec4 &point, const Vec4 *planes, int numPlanes,
                  const Vec4 &toleranceSquared, int maxIterations, Vec4 &closestOut,
                  Vec4 &normalOut, Vec4 &distanceOut, int *numIterationsOut);

/* The same with the table's tolerance and one iteration, the count of them not
 * kept. Inferred, an inline function of its own: the base reads the point, the
 * planes and their number (0x1521d0 to 0x1521db) before it stores the tolerance
 * (0x1521e5), and the frame holds the count and the tolerance (rbp-0x34,
 * rbp-0x50) ahead of the caller's distance and closest point (rbp-0x60,
 * rbp-0x70). derived name. */
static inline bool closestPointOnPlanes(const Vec4 &point, const Vec4 *planes, int numPlanes,
                                        Vec4 &closestOut, Vec4 &normalOut, Vec4 &distanceOut)
{
    int numIterations;
    const Vec4 tolerance = D_14b2060[33];
    return FUN_00187750(point, planes, numPlanes, tolerance, 1, closestOut, normalOut, distanceOut,
                        &numIterations);
}

void hknpConvexPolytopeShape::unknownVirtual18(const SignedDistanceQuery &query,
                                               SignedDistanceContact *contactsOut) const
{
    for (int i = 0; i < query.numSpheres; i++) {
        SignedDistanceContact &contact = contactsOut[i];
        Vec4 distance;
        Vec4 closest;
        closestPointOnPlanes(query.sphereCenters[i].quad, planes.begin(), faces.getSize(), closest,
                             contact.normal, distance);
        const Vec4 sphereRadius = simdFromFloat(query.sphereRadius);
        distance = _mm_add_ps(_mm_sub_ps(sphereRadius, simdFromFloat(convexRadius)), distance);
        contact.sphereIndex = u16(i);
        contact.shapeKey = 0xffffffff;
        contact.shapeTag = 0xffff;
        contact.position = _mm_add_ps(_mm_mul_ps(sphereRadius, contact.normal), closest);
        _mm_store_ss(&contact.distance, distance);
    }
}
