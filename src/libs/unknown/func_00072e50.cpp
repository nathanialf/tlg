/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* hknpConvexPolytopeShape's finish constructor, then the capsule's flags
 * when the object is being finished (0x730d0). The capsule's vtable comes
 * with this file, and its two destructors: the complete one (0x72e50, the
 * polytope's destructor inline; the linker kept it for the polytope's and
 * the triangle's too) and the deleting one (0x72ec0, the same and the
 * capsule's 0x60 bytes freed). */
hknpCapsuleShape::hknpCapsuleShape(hkFinishLoadedObjectFlag flag) : hknpConvexPolytopeShape(flag)
{
    if (flag.finishing) {
        flags |= IS_CONVEX_SHAPE | IS_CONVEX_POLYTOPE_SHAPE |
                 SUPPORTS_COLLISIONS_WITH_INTERIOR_TRIANGLES | USE_NORMAL_TO_FIND_SUPPORT_PLANE |
                 USE_SMALL_FACE_INDICES;
    }
}

/* The capsule's slot 18 (0x73950), its first out-of-line virtual: the file
 * emits the capsule's vtable and its deleting destructor (0x72ec0). */
/* One sphere against the capsule: the closest point of the segment, its projection's parameter
 * clamped to the ends and kept in w; the distance less both radii; the point on the capsule's
 * surface and the normal. derived names. */
static inline void capsuleSphereContact(const hknpCapsuleShape &capsule,
                                        const hkVector4 &sphereCenter, float radiusOfSphere,
                                        Vec4 &positionOut, Vec4 &normalOut, float &distanceOut)
{
    const Vec4 ab = _mm_sub_ps(capsule.a.quad, capsule.b.quad);
    const Vec4 lengthSquared = _mm_dp_ps(ab, ab, 0x7f);
    const Vec4 center = sphereCenter.quad;
    const Vec4 toA = _mm_sub_ps(capsule.a.quad, center);
    const Vec4 projection = _mm_dp_ps(ab, toA, 0x7f);
    const Vec4 r = _mm_rcp_ps(lengthSquared);
    const Vec4 invLengthSquared =
        _mm_mul_ps(r, _mm_sub_ps(_mm_load_ps(D_14b4380), _mm_mul_ps(lengthSquared, r)));
    Vec4 t = _mm_mul_ps(projection, invLengthSquared);
    t = _mm_blendv_ps(D_14b2060[3], t, _mm_cmplt_ps(t, D_14b2060[3]));
    t = _mm_max_ps(_mm_setzero_ps(), t);
    Vec4 closest = _mm_add_ps(center, _mm_sub_ps(toA, _mm_mul_ps(ab, t)));
    closest = _mm_blend_ps(closest, t, 8);

    const Vec4 sphereRadius = simdFromFloat(radiusOfSphere);
    const Vec4 radius = simdFromFloat(capsule.convexRadius);
    const Vec4 radiusSum = _mm_add_ps(sphereRadius, radius);
    const Vec4 d = _mm_sub_ps(center, closest);
    const Vec4 dSquared = _mm_dp_ps(d, d, 0x7f);
    const Vec4 invLength = lengthInverse3(d);
    _mm_store_ss(&distanceOut, _mm_sub_ps(_mm_mul_ps(dSquared, invLength), radiusSum));
    const Vec4 normal = _mm_mul_ps(d, invLength);
    positionOut = _mm_add_ps(closest, _mm_mul_ps(radius, normal));
    normalOut = normal;
}

void hknpCapsuleShape::unknownVirtual18(const SignedDistanceQuery &query,
                                        SignedDistanceContact *contactsOut) const
{
    for (int i = 0; i < query.numSpheres; i++) {
        SignedDistanceContact &contact = contactsOut[i];
        capsuleSphereContact(*this, query.sphereCenters[i], query.sphereRadius, contact.position,
                             contact.normal, contact.distance);
        contact.shapeTag = 0xffff;
        contact.shapeKey = 0xffffffff;
    }
}
