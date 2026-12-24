/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

/* The inverse of the mass matrix a point at position sees: the inverse mass
 * on the diagonal less the offset's cross matrix times the world inverse
 * inertia times the cross matrix, inverted. */
void hknpMotion::FUN_00157690(const Vec4 &position, hkMatrix3 &matrixOut) const
{
    const Vec4 inverseInertiaAndMass = loadHalves(inverseInertia);
    const Vec4 offset = _mm_sub_ps(position, centerOfMass);
    hkMatrix3 offsetCross;
    offsetCross.FUN_0001aca0(offset);

    hkMatrix3 inverseInertiaWorld;
    getInverseInertiaWorld(inverseInertiaWorld);

    float inverseMass = _mm_cvtss_f32(broadcast<3>(inverseInertiaAndMass));
    if (inverseMass == 0.0f) {
        inverseMass = 1.0f;
    }
    hkMatrix3 massMatrix;
    massMatrix.setDiagonal(inverseMass, inverseMass, inverseMass);
    /* Two matrices, the second declared behind the first product: inferred
     * from the operands at 0x1578b2 (the offset's column ahead of the first
     * product's). One matrix multiplied into itself reads its first two
     * columns back ahead of that column, and Reassociate then ranks the two
     * operands equal and leaves them in the text's order. */
    hkMatrix3 crossInertia;
    crossInertia.setMulInOrder(offsetCross, inverseInertiaWorld);
    hkMatrix3 crossProduct;
    crossProduct.setMulInOrder(crossInertia, offsetCross);
    massMatrix.FUN_0001afa0(crossProduct);
    matrixOut.setInverseSymmetric(massMatrix);
}
