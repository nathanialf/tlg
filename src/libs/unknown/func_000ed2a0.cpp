/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

/* The index of the first leaf of a static tree at or after a node, or -1
 * when there is none. The start is the caller's: the base widens index + 1
 * ahead of each search behind a leaf (0xed456, 0xed530) and starts the first
 * search at node 0 (0xed3c9, 0xed3ce). derived name. */
static int firstLeaf(const hkArray<hkcdStaticTree::Codec3Axis6> &nodes,
                     int start) /* derived name */
{
    for (int index = start; index < nodes.getSize(); index++) {
        if (!(nodes[index].hiData & 0x80)) {
            return index;
        }
    }
    return -1;
}

// NONMATCHING: 716 bytes against 728, 15 differing runs, 24 of 210 instructions equal by the gate's
// compare. Left, by the base's address: the count's test stands ahead of the triangle's loop
// (0xed35c, the loop's head 0xed370) and a refused triangle does not pass it (0xed3ae); here it is
// made in the loop's head on every turn. The build context's loop stands in place (0xed320 to
// 0xed3b0), behind the tree's walk here. The triangles' number is in r14d (0xed2e3, 0xed373), in
// the frame here; the query is read from the frame (0xed2b1, 0xed32c, 0xed4fd), from a register
// here; the keys' cursor is in rbx (0xed3b5, 0xed51f, 0xed528), in the frame here.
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
        /* One loop on the count, as the base has it: the entry goes to the
         * count's test (0xed311 to 0xed35c), and a triangle the mask
         * refuses goes round without a key and without that test (0xed3ae
         * back to 0xed370). */
        while (numKeys < maxNumKeys) {
            if (triangle >= numTriangles) {
                return numKeys;
            }
            const int current = triangle++;
            if (query.mask &&
                !query.mask->FUN_000381f0(((current + 1) << (32 - numShapeKeyBits)) - 1)) {
                continue;
            }
            keys[numKeys] = query.path.makeKey(current, numShapeKeyBits);
            numKeys++;
        }
        return numKeys;
    }

    const hkArray<hkcdStaticTree::Codec3Axis6> &nodes = data->aabbTree.nodes;
    int index;
    if (key == -1) {
        index = firstLeaf(nodes, 0);
    } else {
        const int triangle = int(u32(key) >> (32 - numShapeKeyBits));
        for (index = 0; index < nodes.getSize(); index++) {
            const hkcdStaticTree::Codec3Axis6 &node = nodes[index];
            if (!(node.hiData & 0x80) && ((node.hiData << 16) | node.loData) == triangle) {
                break;
            }
        }
        index = firstLeaf(nodes, index + 1);
    }

    u32 *keys = static_cast<u32 *>(keysOut);
    int numKeys = 0;
    for (; index >= 0; index = firstLeaf(nodes, index + 1)) {
        const hkcdStaticTree::Codec3Axis6 &node = nodes[index];
        const int triangle = (node.hiData << 16) | node.loData;
        if (query.mask &&
            !query.mask->FUN_000381f0(((triangle + 1) << (32 - numShapeKeyBits)) - 1)) {
            continue;
        }
        /* The cursor is stepped behind the count's test, as the base has
         * it: the store (0xed51f), the count (0xed519), the test (0xed522,
         * 0xed526), then the step (0xed528). */
        *keys = query.path.makeKey(triangle, numShapeKeyBits);
        numKeys++;
        if (numKeys == maxNumKeys) {
            return maxNumKeys;
        }
        keys++;
    }
    return numKeys;
}
