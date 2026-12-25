/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* derived name: mass elements combined and diagonalized into the properties; the combined
 * volume handed back. In line in the quad's build at 0x1686f7 to 0x168750. The base makes the
 * properties, combines and diagonalizes in this order at three more places (0x4222d and
 * 0x4223c, 0x4c00d and 0x4c01c, 0x4f6d1 and 0x4f6e3), but none of them reads the volume behind
 * the second call: no second site shows this function whole. Its boundary and its handed-back
 * value are inferred from the quad's frame alone: the test at 0x168754 stands behind the end
 * of the combined properties' life (one value of 1 from 0x1686b6 serves the edge from
 * 0x16875c). */
static float combineMassElements(const hkArray<hkMassElement> &elements,
                                 hkDiagonalizedMassProperties &propertiesOut)
{
    hkMassProperties massProperties;
    FUN_000298a0(elements, massProperties);
    propertiesOut.FUN_00026300(massProperties);
    return massProperties.volume;
}

/* The result is a failure until the volume is known not to be zero: the base makes it once
 * (0x1686b6), both triangles' failures and a zero volume leave with it (0x1686bf, 0x1686f5,
 * 0x16875c) and one place clears it (0x16875e). */
hkResult FUN_00168590(const MassConfig00168340 &config, const Vec4 *vertices, float radius,
                      hkDiagonalizedMassProperties &propertiesOut)
{
    hkResult result = HK_FAILURE;
    hkInplaceArray<hkMassElement, 2> elements(2);
    if (FUN_000280e0(vertices[0], vertices[1], vertices[2], 1.0f, radius, elements[0].properties) !=
            HK_FAILURE &&
        FUN_000280e0(vertices[2], vertices[3], vertices[0], 1.0f, radius, elements[1].properties) !=
            HK_FAILURE) {
        if (combineMassElements(elements, propertiesOut) != 0.0f) {
            result = HK_SUCCESS;
        }
    }
    return result;
}
