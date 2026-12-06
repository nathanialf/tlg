/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

/* The index of the next leaf of a static tree after a node, or -1 when
 * there is none. derived name. */
static int nextLeaf(const hkArray<hkcdStaticTree::Codec3Axis6> &nodes, int index) /* derived name */
{
    for (int next = index + 1; next < nodes.getSize(); next++) {
        if (!(nodes[next].hiData & 0x80)) {
            return next;
        }
    }
    return -1;
}

// NONMATCHING: 700 bytes against 728, the -1 start's leaf search and the triangle search equal
// in form. Left: (1) the build context's outer loop (the key count against the room) is
// rotated here, guarded by `room > 0` in the entry; the base enters it unrotated
// (`xor r13d, r13d; jmp` to the count's test, 0xed30e), its inner loop (the next triangle the
// mask takes) already the base's; 3.3 with D36 refuses rotation only when the latch exits,
// which no form tried gives (for/while with `&&` and continue, nested do-while). (2) The
// next-leaf searches after the triangle search and after each key: the base widens the
// search's index from sext(index + 1) (`lea ecx, [r15 + 1]; movsxd`, 0xed456, 0xed530),
// here InstCombine folds the phi of the two `+ 1`s and the wide start is sext(index) + 1,
// reusing 3 * index across the mask's call, which costs the keys pointer its register.
/* Slot 21: the keys of the triangles after a key (from the first for -1),
 * each the query's path with the triangle's sub-key appended, those the
 * query's mask refuses left out; the number written, at most the room.
 * With a build context the geometry's triangles in order, else the static
 * tree's leaves in node order. derived name. */
int hknpExternMeshShape::FUN_000ed2a0(void *keysOut, int maxNumKeys, int key,
                                      const ShapeKeyQuery000380b0 &query) const
{
    const hknpExternMeshShapeData *data = boundingVolumeData;
    if (data->buildContext) {
        const int numTriangles = geometry->unknownVirtual5();
        int numKeys = 0;
        if (numTriangles == 0) {
            return 0;
        }
        int triangle = 0;
        if (key != -1) {
            triangle = int(u32(key) >> (32 - numShapeKeyBits)) + 1;
        }
        u32 *keys = static_cast<u32 *>(keysOut);
        for (; numKeys < maxNumKeys; numKeys++) {
            /* The next triangle the mask takes. */
            int current;
            do {
                if (triangle >= numTriangles) {
                    return numKeys;
                }
                current = triangle++;
            } while (query.mask &&
                     !query.mask->FUN_000381f0(((current + 1) << (32 - numShapeKeyBits)) - 1));
            keys[numKeys] = query.path.makeKey(current, numShapeKeyBits);
        }
        return numKeys;
    }

    const hkArray<hkcdStaticTree::Codec3Axis6> &nodes = data->aabbTree.nodes;
    int index;
    if (key == -1) {
        index = nextLeaf(nodes, -1);
    } else {
        const int triangle = int(u32(key) >> (32 - numShapeKeyBits));
        for (index = 0; index < nodes.getSize(); index++) {
            const hkcdStaticTree::Codec3Axis6 &node = nodes[index];
            if (!(node.hiData & 0x80) && ((node.hiData << 16) | node.loData) == triangle) {
                break;
            }
        }
        index = nextLeaf(nodes, index);
    }

    u32 *keys = static_cast<u32 *>(keysOut);
    int numKeys = 0;
    for (; index >= 0; index = nextLeaf(nodes, index)) {
        const hkcdStaticTree::Codec3Axis6 &node = nodes[index];
        const int triangle = (node.hiData << 16) | node.loData;
        if (query.mask &&
            !query.mask->FUN_000381f0(((triangle + 1) << (32 - numShapeKeyBits)) - 1)) {
            continue;
        }
        *keys++ = query.path.makeKey(triangle, numShapeKeyBits);
        numKeys++;
        if (numKeys == maxNumKeys) {
            return maxNumKeys;
        }
    }
    return numKeys;
}
