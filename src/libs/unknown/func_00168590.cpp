/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

// NONMATCHING: 100 of 104, 560 bytes for 558: the volume test's result is `sete al; movzx r15d, al`
// where the base has `je` (0x16875c) over `xor r15d, r15d` (0x16875e) into the elements'
// destructor. Traced (round 2184X, the passes printed, an inline form of the same tail): the
// first SimplifyCFG after the variables are promoted finds the test with two empty arms that end
// in the same branch; HoistThenElseCodeToIf (LLVM 3.3 SimplifyCFG.cpp:1060) takes the branch up
// and joins 1 and 0 by a select, which InstCombine makes a zext. A branch on a floating compare
// with one arm left is kept by SpeculativelyExecuteBB (:1439), so the base's success arm still
// held something when the failure's arm was folded away (inferred); between 0x16875c and
// 0x168761 the bytes show the xor alone. Measured with the same `sete`: the test turned round, one
// result variable, an else arm, a chain of arms, the tail in an inline function that gives the
// result or the volume, the properties bound to a returned temporary. With the branch but
// another layout: one joined condition, two nested ones, either failure returned at once.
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
