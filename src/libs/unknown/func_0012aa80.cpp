/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* Slot 5 of hknpHeightFieldShape's vtable (0x16a3e40): the shape's type. The
 * class's key function: the vtable and the inline destructor's three variants
 * (0x12a850, 0x12a860, 0x12a8c0) are emitted here. The linker folded slot 5 of
 * hkpWheelConstraintData's vtable (0x16a5e20) and slot 2 of the vtable at
 * 0x16a4de0 onto this body. */
hknpShape::ShapeType hknpHeightFieldShape::unknownVirtual5() const
{
    return SHAPE_TYPE_HEIGHT_FIELD;
}

/* Slot 7, the compressed shape's as well (0x16a5990). */
void hknpHeightFieldShape::unknownVirtual7(const Mat4 &transform, hkAabb &aabbOut) const
{
    const Vec4 radius = D_14b2060[2];
    FUN_00093fa0(transform, aabb, radius, aabbOut);
}
