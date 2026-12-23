/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived name: a planar polygon's mass properties for a config (0x1687c0):
 * the polygon fanned into one triangle an edge about its vertices' average,
 * each triangle's properties computed at unit mass over a thickness of at
 * least 1e-4, the radius, then its mass set as the single triangle's is
 * (0x1684a0), the config's mass shared evenly between them and a density
 * kept as it is; the triangles combined and diagonalized. A degenerate
 * triangle or a zero volume is a failure. */
// NONMATCHING: 240 instructions for 308, 1,167 bytes for 1,480. The entry, the array's build, the
// combination and the destructor have the base's instructions but for registers, slots and
// addressing. Left, in the function's order: (1) the base joins config's words at +0 and +4 into
// 64 bits after the mass test (0x1689db..0x1689e8) and takes the factor from the upper half
// (0x1689fa); here +4 is loaded alone, ahead of the test. (2) The centre is stored after the mass
// test (0x1689eb) at rbp-0x60, the edge's two vertices at rbp-0x50 and rbp-0x40: three in a row
// upward, as one array of three would lie (inferred, not compiled). (3) The base holds the
// triangles' loop twice, one for a density (0x168a40) and one for a mass (0x168b70), behind one
// test of the count (0x1689f0); here one loop tests the mass inside.
hkResult FUN_001687c0(const MassConfig00168340 &config, const Vec4 *vertices, int numVertices,
                      float radius, hkDiagonalizedMassProperties &propertiesOut)
{
    Vec4 sum = vertices[0];
    for (int i = 1; i < numVertices; i++) {
        sum = _mm_add_ps(sum, vertices[i]);
    }
    const float invNumVertices = 1.0f / float(numVertices);
    LocalArray<hkMassElement> elements(numVertices);
    elements.setSize(numVertices);
    const Vec4 center = _mm_mul_ps(sum, _mm_set1_ps(invNumVertices));
    const float thickness = hkMath::max2(radius, 1e-4f);
    MassConfig00168340 elementConfig = config;
    elementConfig.massOrNegativeDensity = config.massOrNegativeDensity < 0.0f
                                              ? config.massOrNegativeDensity
                                              : config.massOrNegativeDensity * invNumVertices;
    for (int i = 0; i < numVertices; i++) {
        const Vec4 v0 = vertices[i];
        const Vec4 v1 = vertices[i + 1 == numVertices ? 0 : i + 1];
        if (FUN_000280e0(center, v0, v1, 1.0f, thickness, elements[i].properties) == HK_FAILURE) {
            return HK_FAILURE;
        }
        if (elements[i].properties.volume == 0.0f) {
            return HK_FAILURE;
        }
        hkDiagonalizedMassProperties elementProperties;
        elementProperties.FUN_00026300(elements[i].properties);
        float mass = elementConfig.massOrNegativeDensity;
        if (mass < 0.0f) {
            mass = -(mass * elementProperties.volume);
        }
        elementProperties.inertiaTensor = _mm_mul_ps(
            _mm_set1_ps(mass * elementConfig.inertiaFactor), elementProperties.inertiaTensor);
        elementProperties.mass = mass;
        elementProperties.FUN_00026490(elements[i].properties);
    }
    hkMassProperties massProperties;
    if (FUN_000298a0(elements, massProperties) == HK_FAILURE) {
        return HK_FAILURE;
    }
    if (massProperties.volume == 0.0f) {
        return HK_FAILURE;
    }
    propertiesOut.FUN_00026300(massProperties);
    return HK_SUCCESS;
}
