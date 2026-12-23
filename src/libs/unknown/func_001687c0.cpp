/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived name: a config for a mass or a negated density. Handed back by value:
 * the base joins the quality and the factor into the first eight bytes of a
 * returned config (0x1689db to 0x1689e8) and takes the factor out of them
 * (0x1689fa). */
static MassConfig00168340 makeMassConfig(float massOrNegativeDensity, float inertiaFactor,
                                         int quality)
{
    MassConfig00168340 config;
    config.massOrNegativeDensity = massOrNegativeDensity;
    config.inertiaFactor = inertiaFactor;
    config.quality = quality;
    return config;
}

/* derived name: a planar polygon's mass properties for a config (0x1687c0):
 * the polygon fanned into one triangle an edge about its vertices' average,
 * each triangle's properties computed at unit mass over a thickness of at
 * least 1e-4, the radius, then its mass set as the single triangle's is
 * (0x1684a0), the config's mass shared evenly between them and a density
 * kept as it is; the triangles combined and diagonalized. A degenerate
 * triangle or a zero volume is a failure. */
// NONMATCHING: 245 instructions for 308, 1,186 bytes for 1,480. Left: the base holds the
// triangles' loop twice, one for a density (0x168a40) and one for a mass (0x168b70), behind one
// test of the count (0x1689f0): LoopUnswitch's split of this one loop on the mass test (D42). The
// library's 3.3 as built has no patch for it (D42's unswitch-01 is not in tools/patches) and leaves
// the loop whole, the test's compare already ahead of it. The objects lie in the base's slots; the
// rest differs in registers, spill slots and addressing.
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
    const MassConfig00168340 elementConfig =
        config.massOrNegativeDensity < 0.0f
            ? makeMassConfig(config.massOrNegativeDensity, config.inertiaFactor, config.quality)
            : makeMassConfig(config.massOrNegativeDensity * invNumVertices, config.inertiaFactor,
                             config.quality);
    Vec4 triangle[3];
    triangle[0] = center;
    for (int i = 0; i < numVertices; i++) {
        triangle[1] = vertices[i];
        triangle[2] = vertices[i + 1 == numVertices ? 0 : i + 1];
        if (FUN_000280e0(triangle[0], triangle[1], triangle[2], 1.0f, thickness,
                         elements[i].properties) == HK_FAILURE) {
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
