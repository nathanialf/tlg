/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include <smmintrin.h>

#include "tlg_lib_unknown.h"

/* The mass properties of a closed geometry at a mass (0x28780, this file's
 * next function; its body writes no return value). derived name. */
void FUN_00028780(const hkGeometry &geometry, float mass,
                  hkMassProperties &result); /* derived name */

/* derived name: lane by lane the sum of a vector's other two: y + z, x + z,
 * x + y (0x28234, 0x28250 and 0x2830a). */
static inline Vec4 sumOfOthers(const Vec4 &v)
{
    return _mm_add_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 0, 0, 1)),
                      _mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 2, 2)));
}

/* derived name: a point's products xy, xz and yz (0x281c3, 0x281f9 and
 * 0x28326). */
static inline Vec4 crossProducts(const Vec4 &p)
{
    return _mm_mul_ps(_mm_shuffle_ps(p, p, _MM_SHUFFLE(1, 1, 0, 0)),
                      _mm_shuffle_ps(p, p, _MM_SHUFFLE(3, 2, 2, 1)));
}

/* derived name: an inertia from its diagonal and the products xy, xz and yz
 * it is less by (0x2829c and 0x28338). */
static inline void setInertia(hkMatrix3 &inertia, const Vec4 &moments, const Vec4 &products)
{
    const Vec4 diagonal = _mm_blend_ps(moments, _mm_setzero_ps(), 8);
    const Vec4 offDiagonal = _mm_xor_ps(products, _mm_set1_ps(-0.0f));
    inertia.col0 = _mm_blend_ps(_mm_shuffle_ps(offDiagonal, offDiagonal, _MM_SHUFFLE(1, 1, 0, 0)),
                                diagonal, 9);
    inertia.col1 = _mm_blend_ps(offDiagonal, diagonal, 10);
    inertia.col2 = _mm_blend_ps(_mm_shuffle_ps(offDiagonal, offDiagonal, _MM_SHUFFLE(3, 2, 2, 1)),
                                diagonal, 12);
}

/* derived name: a triangle's three vertices, with no material (the eight of
 * the solid below, 0x28531 to 0x2864c). */
static inline void setTriangle(hkGeometry::Triangle &triangle, int a, int b, int c)
{
    triangle.a = a;
    triangle.b = b;
    triangle.c = c;
    triangle.material = -1;
}

/* derived name: a triangle's mass properties as a surface of a thickness
 * (tlg_hk_reflect.h). A thin one is a flat triangle, its inertia the
 * vertices' second moments about the origin moved to the centre; one with
 * no area is a point mass; any other is the solid between the triangle
 * moved half the thickness to each side, asked of 0x28780. The volume is
 * the area by the thickness in every case. */
hkResult FUN_000280e0(const Vec4 &v0, const Vec4 &v1, const Vec4 &v2, float mass, float thickness,
                      hkMassProperties &result)
{
    const Vec4 m = simdFromFloat(mass);
    if (!_mm_ucomigt_ss(m, _mm_setzero_ps())) {
        return HK_FAILURE;
    }
    const Vec4 t = simdFromFloat(thickness);
    if (_mm_ucomilt_ss(t, _mm_setzero_ps())) {
        return HK_FAILURE;
    }

    /* Twice the area is the length of two edges' cross product. */
    const Vec4 normal = cross3(_mm_sub_ps(v2, v1), _mm_sub_ps(v0, v1));
    const Vec4 lengthSquared = _mm_dp_ps(normal, normal, 0x7F);
    const Vec4 doubleArea =
        _mm_andnot_ps(_mm_cmple_ps(lengthSquared, _mm_setzero_ps()), _mm_sqrt_ps(lengthSquared));
    const Vec4 epsilon = _mm_set1_ps(1e-5f);

    Vec4 centerOfMass;
    hkMatrix3 inertia;
    if (_mm_ucomilt_ss(t, epsilon)) {
        centerOfMass = _mm_mul_ps(_mm_add_ps(v2, _mm_add_ps(v1, v0)), D_14b2060[19]);
        const Vec4 nine = _mm_set1_ps(9.0f);
        const Vec4 centerSquared = _mm_mul_ps(centerOfMass, centerOfMass);

        /* About the origin: a twelfth of the mass by the sums over the
         * vertices and three times the centre. */
        Vec4 squares = _mm_mul_ps(centerSquared, nine);
        squares = _mm_add_ps(_mm_mul_ps(v0, v0), squares);
        squares = _mm_add_ps(_mm_mul_ps(v1, v1), squares);
        squares = _mm_add_ps(_mm_mul_ps(v2, v2), squares);
        Vec4 products = _mm_mul_ps(crossProducts(centerOfMass), nine);
        products = _mm_add_ps(crossProducts(v0), products);
        products = _mm_add_ps(crossProducts(v1), products);
        products = _mm_add_ps(crossProducts(v2), products);
        const Vec4 twelfth = _mm_mul_ps(m, _mm_set1_ps(1.0f / 12.0f));
        setInertia(inertia, sumOfOthers(_mm_mul_ps(twelfth, squares)),
                   _mm_mul_ps(twelfth, products));

        /* Less the whole mass at the centre: the products are xy, yz and
         * zx here (0x28243). */
        const Vec4 centerMoments =
            _mm_blend_ps(_mm_xor_ps(_mm_mul_ps(m, sumOfOthers(centerSquared)), _mm_set1_ps(-0.0f)),
                         _mm_setzero_ps(), 8);
        const Vec4 centerProducts =
            _mm_mul_ps(m, _mm_mul_ps(centerOfMass, _mm_shuffle_ps(centerOfMass, centerOfMass,
                                                                  _MM_SHUFFLE(3, 0, 2, 1))));
        inertia.col0 = _mm_add_ps(
            inertia.col0,
            _mm_blend_ps(_mm_shuffle_ps(centerProducts, centerProducts, _MM_SHUFFLE(2, 2, 0, 0)),
                         centerMoments, 9));
        inertia.col1 = _mm_add_ps(
            inertia.col1,
            _mm_blend_ps(_mm_shuffle_ps(centerProducts, centerProducts, _MM_SHUFFLE(1, 1, 0, 0)),
                         centerMoments, 10));
        inertia.col2 = _mm_add_ps(
            inertia.col2,
            _mm_blend_ps(_mm_shuffle_ps(centerProducts, centerProducts, _MM_SHUFFLE(3, 2, 1, 2)),
                         centerMoments, 12));
    } else if (_mm_ucomilt_ss(doubleArea, epsilon)) {
        centerOfMass = _mm_mul_ps(_mm_add_ps(v2, _mm_add_ps(v1, v0)), D_14b2060[19]);
        setInertia(inertia, _mm_mul_ps(m, sumOfOthers(_mm_mul_ps(centerOfMass, centerOfMass))),
                   _mm_mul_ps(m, crossProducts(centerOfMass)));
    } else {
        hkMassProperties solid;
        {
            /* The geometry is gone before its properties are read back (its
             * destructor 0x28660 to 0x286da, the reads from 0x286dd). */
            hkGeometry geometry;
            geometry.vertices.setSize(6);
            const Vec4 unitNormal = normalized3(normal);
            const Vec4 offset = _mm_mul_ps(_mm_mul_ps(t, D_14b2060[18]), unitNormal);
            geometry.vertices[0] = _mm_add_ps(v0, offset);
            geometry.vertices[1] = _mm_sub_ps(v0, offset);
            geometry.vertices[2] = _mm_add_ps(v1, offset);
            geometry.vertices[3] = _mm_sub_ps(v1, offset);
            geometry.vertices[4] = _mm_add_ps(v2, offset);
            geometry.vertices[5] = _mm_sub_ps(v2, offset);
            geometry.triangles.setSize(8);
            setTriangle(geometry.triangles[0], 0, 2, 4);
            setTriangle(geometry.triangles[1], 1, 5, 3);
            setTriangle(geometry.triangles[2], 0, 3, 2);
            setTriangle(geometry.triangles[3], 0, 1, 3);
            setTriangle(geometry.triangles[4], 1, 0, 4);
            setTriangle(geometry.triangles[5], 1, 4, 5);
            setTriangle(geometry.triangles[6], 2, 5, 4);
            setTriangle(geometry.triangles[7], 2, 3, 5);
            FUN_00028780(geometry, mass, solid);
        }
        centerOfMass = solid.centerOfMass;
        inertia = solid.inertiaTensor;
    }

    result.mass = mass;
    result.inertiaTensor = inertia;
    result.centerOfMass = centerOfMass;
    result.volume = _mm_cvtss_f32(_mm_mul_ps(_mm_mul_ps(doubleArea, D_14b2060[18]), t));
    return HK_SUCCESS;
}

/* derived name: a solid box's diagonal inertia and volume from its half
 * extents and mass (called at 0x45428 and 0x1682ba): mass / 3 times the
 * sums of the other two squared extents, w one, and eight times the half
 * extents' product; a mass that is not positive fails. */
hkResult FUN_00028ac0(const Vec4 &halfExtents, float mass, Vec4 &inertiaDiagonal, float &volume)
{
    const Vec4 m = simdFromFloat(mass);
    if (!_mm_ucomigt_ss(m, _mm_setzero_ps())) {
        return HK_FAILURE;
    }
    const Vec4 k = _mm_mul_ps(m, D_14b2060[19]);
    const Vec4 squared = _mm_mul_ps(halfExtents, halfExtents);
    const Vec4 sum = _mm_add_ps(_mm_shuffle_ps(squared, squared, _MM_SHUFFLE(1, 0, 0, 1)),
                                _mm_shuffle_ps(squared, squared, _MM_SHUFFLE(1, 1, 2, 2)));
    inertiaDiagonal = _mm_blend_ps(_mm_mul_ps(k, sum), D_14b2060[3], 8);
    const Vec4 product =
        _mm_mul_ps(broadcast<2>(halfExtents),
                   _mm_mul_ps(broadcast<1>(halfExtents), broadcast<0>(halfExtents)));
    volume = _mm_cvtss_f32(_mm_mul_ps(product, D_14b2060[10]));
    return HK_SUCCESS;
}
