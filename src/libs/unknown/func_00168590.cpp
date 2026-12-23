/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

// NONMATCHING: 100 of 104, 560 bytes for 558: the volume test's result is `sete al; movzx r15d, al`
// where the base has `je` (0x16875c) over `xor r15d, r15d` (0x16875e) into the elements'
// destructor. Traced: the test's two results meet in a block that holds the lifetime end of
// massProperties, so SimplifyCFG folds their phi [1, 0] into a select (SimplifyCFG.cpp:1727) and
// InstCombine makes it a zext. The base's branch reads as each result entering the destructor's
// block on its own edge, as the two failures above do (inferred). The compare's form does not do
// that (the fold takes any condition) and r15d is only the value returned. A scope of
// massProperties that ends ahead of the success return might (not compiled): the bytes do not
// show which construct would close it, and there is no second site for a helper with this tail
// (the combining and packing calls stand together at 0x4222d, 0x4c00d and 0x4f6d1, without the
// test).
hkResult FUN_00168590(const MassConfig00168340 &config, const Vec4 *vertices, float radius,
                      hkDiagonalizedMassProperties &propertiesOut)
{
    hkInplaceArray<hkMassElement, 2> elements(2);
    if (FUN_000280e0(vertices[0], vertices[1], vertices[2], 1.0f, radius, elements[0].properties) ==
        HK_FAILURE) {
        return HK_FAILURE;
    }
    if (FUN_000280e0(vertices[2], vertices[3], vertices[0], 1.0f, radius, elements[1].properties) ==
        HK_FAILURE) {
        return HK_FAILURE;
    }
    hkMassProperties massProperties;
    FUN_000298a0(elements, massProperties);
    propertiesOut.FUN_00026300(massProperties);
    if (massProperties.volume == 0.0f) {
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
