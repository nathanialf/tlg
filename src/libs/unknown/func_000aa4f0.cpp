/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* hkSkinBinding's finish constructor: nothing loaded needs fixing up, so
 * only the vtable is set. */
hkSkinBinding::hkSkinBinding(hkFinishLoadedObjectFlag flag)
    : hkMeshShape(flag), skin(flag), worldFromBoneTransforms(flag), boneNames(flag)
{
}

/* Slot 7 of hkSkinBinding's vtable (0x16a3860) hands a mesh
 * section on to the same slot of its skin. The class's key function: the
 * vtable and the inline destructor's three variants (0xaa370, 0xaa380,
 * 0xaa3d0) are emitted here. */
void hkSkinBinding::unknownVirtual7(const hkMeshSection &section)
{
    skin->unknownVirtual7(section);
}

/* Slot 8 of hkSkinBinding's vtable (0x16a3860) returns the
 * name of its skin. Slot 8 of the forwarding writer at 0x16a6410 reaches
 * the same body. */
const char *hkSkinBinding::getName() const /* derived name */
{
    return skin->getName();
}

/* Slot 9 of hkSkinBinding's vtable (0x16a3860) sets the name
 * of its skin. */
void hkSkinBinding::setName(const char *newName) /* derived name */
{
    skin->setName(newName);
}
