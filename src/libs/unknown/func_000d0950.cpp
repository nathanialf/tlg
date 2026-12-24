/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* A leaf's box: the domain narrowed from the root down to the leaf, each
 * node's box decoded inside its parent's. Leaves are numbered in the nodes'
 * order, so the right child is taken when its index is not past the leaf's.
 * Inferred, an inline function of its own: the base has the key complete
 * (0xd099a) before the domain's first store (0xd09a2). derived name. */
static inline void decodeLeafAabb(const hkcdStaticTree::DefaultTreeStorage6 &tree, int leaf,
                                  hkAabb &aabbOut)
{
    /* A zeroed box, then the domain's corners (0xd09a2, 0xd09ae, 0xd09ba), as
     * the child's below (0xd0a1d). */
    hkAabb aabb = hkAabb();
    aabb.min = tree.domain.min;
    aabb.max = tree.domain.max;
    int i = 0;
    while (i != leaf) {
        const hkcdStaticTree::Codec3Axis6 &node = tree.nodes.data[i];
        int children[2];
        children[0] = i + 1;
        children[1] = i + 2 * (((node.hiData & 0x7f) << 16) | node.loData);
        i = children[children[1] <= leaf];
        const u8 *codes = tree.nodes.data[i].xyz;
        hkAabb child = hkAabb();
        FUN_000a9f10(aabb, codes, child);
        aabb.min = child.min;
        aabb.max = child.max;
    }
    aabbOut.min = aabb.min;
    aabbOut.max = aabb.max;
}

/* Slot 32: an instance's AABB, its leaf's box in the bounding volume tree. */
void hknpStaticCompoundShape::unknownVirtual32(hknpShapeInstanceId instanceId,
                                               hkAabb &aabbOut) const
{
    const int leaf = instances.elements[instanceId.value].getIndex();
    decodeLeafAabb(boundingVolumeData->aabbTree, leaf, aabbOut);
}
