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
        centerOfMass = solid.centerOfMass.quad;
        inertia = solid.inertiaTensor;
    }

    result.mass = mass;
    result.inertiaTensor = inertia;
    result.centerOfMass.quad = centerOfMass;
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

/* derived name: a capsule's vector from its four components (0x290db to
 * 0x290e5 and 0x29280 to 0x292a7). */
static inline Vec4 vectorOf(const Vec4 &x, const Vec4 &y, const Vec4 &z, const Vec4 &w)
{
    return _mm_movelh_ps(_mm_unpacklo_ps(x, y), _mm_unpacklo_ps(z, w));
}

/* derived name: an inertia that is a diagonal (0x290e9 to 0x29125 and
 * 0x2937c to 0x293bc). */
static inline void setDiagonal(hkMatrix3 &inertia, const Vec4 &diagonal)
{
    inertia.col0 = _mm_mul_ps(D_14b2060[29], diagonal);
    inertia.col1 = _mm_mul_ps(D_14b2060[30], diagonal);
    inertia.col2 = _mm_mul_ps(D_14b2060[31], diagonal);
}

/* derived name: half a sphere of a capsule as a mass element (twice: 0x29261
 * to 0x29577 and 0x29577 to 0x2982a). Its centre stands three eighths of the
 * radius off the sphere's, whose middle is at an offset along the frame's z.
 * The inertia is half the sphere's, moved to the half's own centre. */
static inline hkResult setHalfSphere(hkMassElement &element, const hkTransform &frame,
                                     const Vec4 &offset, const Vec4 &centerOfMass,
                                     const Vec4 &radius, const Vec4 &sphereMass,
                                     const Vec4 &sphereVolume, const Vec4 &half)
{
    element.transform.rotation = frame.rotation;
    element.transform.translation = transformPosition(frame, offset);
    element.properties.centerOfMass.quad = centerOfMass;

    /* The sphere's inertia, from the mass as a float (0x29295). */
    const Vec4 mass = simdFromFloat(_mm_cvtss_f32(sphereMass));
    if (!_mm_ucomigt_ss(mass, _mm_setzero_ps())) {
        return HK_FAILURE;
    }
    hkMatrix3 &inertia = element.properties.inertiaTensor;
    setDiagonal(inertia,
                _mm_mul_ps(_mm_mul_ps(_mm_mul_ps(radius, radius), mass), _mm_set1_ps(0.4f)));
    inertia.FUN_0001ac70(half);

    /* Less the half's mass at its centre, as in 0x280e0. The centre is the
     * element's, read after the scale (0x293f0, 0x296a7). */
    const Vec4 center = element.properties.centerOfMass.quad;
    const Vec4 halfMass = _mm_mul_ps(sphereMass, half);
    const Vec4 moments =
        _mm_blend_ps(_mm_xor_ps(_mm_mul_ps(halfMass, sumOfOthers(_mm_mul_ps(center, center))),
                                _mm_set1_ps(-0.0f)),
                     _mm_setzero_ps(), 8);
    const Vec4 products = _mm_mul_ps(
        halfMass, _mm_mul_ps(center, _mm_shuffle_ps(center, center, _MM_SHUFFLE(3, 0, 2, 1))));
    inertia.col0 = _mm_add_ps(
        inertia.col0,
        _mm_blend_ps(_mm_shuffle_ps(products, products, _MM_SHUFFLE(2, 2, 0, 0)), moments, 9));
    inertia.col1 = _mm_add_ps(
        inertia.col1,
        _mm_blend_ps(_mm_shuffle_ps(products, products, _MM_SHUFFLE(1, 1, 0, 0)), moments, 10));
    inertia.col2 = _mm_add_ps(
        inertia.col2,
        _mm_blend_ps(_mm_shuffle_ps(products, products, _MM_SHUFFLE(3, 2, 1, 2)), moments, 12));
    element.properties.volume = _mm_cvtss_f32(_mm_mul_ps(sphereVolume, half));
    element.properties.mass = _mm_cvtss_f32(_mm_mul_ps(sphereMass, half));
    return HK_SUCCESS;
}

// NONMATCHING: 90 instructions of 545 equal in place (543 of them here), 3343 B of 3356.
// Left: the diagonal is made after the array in the base, half read from its slot (0x290d3); the cylinder
// and the near half sphere stand in one slot there (rbp-0x310: 0x2905d, 0x295c8), here each has its own.
/* derived name: a capsule's mass properties at a mass (tlg_hk_reflect.h): a
 * cylinder and a half sphere at each end, each with its share of the mass by
 * its volume, summed by 0x298a0. */
hkResult FUN_00028b80(const Vec4 &start, const Vec4 &end, float radius, float mass,
                      hkMassProperties &result)
{
    const Vec4 m = simdFromFloat(mass);
    if (!_mm_ucomigt_ss(m, _mm_setzero_ps())) {
        return HK_FAILURE;
    }
    const Vec4 r = simdFromFloat(radius);
    if (!_mm_ucomigt_ss(r, _mm_setzero_ps())) {
        return HK_FAILURE;
    }

    const Vec4 axis = _mm_sub_ps(end, start);
    const Vec4 lengthSquared = _mm_dp_ps(axis, axis, 0x7F);
    const Vec4 length =
        _mm_andnot_ps(_mm_cmple_ps(lengthSquared, _mm_setzero_ps()), _mm_sqrt_ps(lengthSquared));

    /* The capsule's frame: z along the axis, the origin in the middle. */
    hkTransform frame;
    if (_mm_ucomigt_ss(length, _mm_setzero_ps())) {
        const Vec4 direction = normalized3(axis);
        const Vec4 cosine = broadcast<2>(direction);
        if (_mm_ucomilt_ss(hkMath::quadFabs(cosine), _mm_set1_ps(0.99999f))) {
            const Vec4 turnAxis = normalized3(cross3(D_14b2060[31], direction));
            const Vec4 angle = _mm_sub_ps(D_14b4310, hkMath::quadAsin(cosine));
            hkQuaternion rotation;
            rotation.FUN_00019cf0(turnAxis, angle);
            frame.rotation.FUN_0000bd30(rotation);
        } else {
            frame.setIdentity();
        }
    } else {
        frame.setIdentity();
    }
    const Vec4 zero = D_14b2060[2];
    const Vec4 half = D_14b2060[18];
    frame.translation = _mm_mul_ps(half, _mm_add_ps(start, end));

    const Vec4 radiusSquared = _mm_mul_ps(r, r);
    const Vec4 cylinderVolume = _mm_mul_ps(length, _mm_mul_ps(radiusSquared, D_14b2060[50]));
    const Vec4 sphereVolume = _mm_mul_ps(r, _mm_mul_ps(radiusSquared, D_14b2060[53]));
    const Vec4 volume = _mm_add_ps(sphereVolume, cylinderVolume);
    const Vec4 cylinderMass = _mm_div_ps(_mm_mul_ps(m, cylinderVolume), volume);
    const Vec4 sphereMass = _mm_div_ps(_mm_mul_ps(m, sphereVolume), volume);

    hkInplaceArray<hkMassElement, 3> elements;

    /* The cylinder: a quarter of the radius squared and a twelfth of the
     * length squared across, half the radius squared along. The fourth lane
     * is given the quarter (0x290db). */
    hkMassElement cylinder;
    cylinder.transform = frame;
    const Vec4 quarter = D_14b2060[20];
    const Vec4 across = _mm_mul_ps(
        quarter, _mm_add_ps(radiusSquared, _mm_mul_ps(_mm_mul_ps(length, length), D_14b2060[19])));
    setDiagonal(cylinder.properties.inertiaTensor,
                vectorOf(across, across, _mm_mul_ps(radiusSquared, half), quarter));
    cylinder.properties.inertiaTensor.FUN_0001ac70(cylinderMass);
    cylinder.properties.centerOfMass.quad = _mm_setzero_ps();
    cylinder.properties.volume = _mm_cvtss_f32(cylinderVolume);
    cylinder.properties.mass = _mm_cvtss_f32(cylinderMass);
    elements.pushBack(cylinder);

    const Vec4 halfLength = _mm_mul_ps(length, half);
    hkMassElement farHalf;
    if (setHalfSphere(farHalf, frame, vectorOf(zero, zero, halfLength, zero),
                      vectorOf(zero, zero, _mm_mul_ps(r, _mm_set1_ps(0.375f)), zero), r, sphereMass,
                      sphereVolume, half) != HK_SUCCESS) {
        return HK_FAILURE;
    }
    elements.pushBack(farHalf);
    hkMassElement nearHalf;
    if (setHalfSphere(nearHalf, frame,
                      vectorOf(zero, zero, _mm_sub_ps(_mm_setzero_ps(), halfLength), zero),
                      vectorOf(zero, zero, _mm_mul_ps(r, _mm_set1_ps(-0.375f)), zero), r,
                      sphereMass, sphereVolume, half) != HK_SUCCESS) {
        return HK_FAILURE;
    }
    elements.pushBack(nearHalf);
    return FUN_000298a0(elements, result);
}
