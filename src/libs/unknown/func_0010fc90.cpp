/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

// NONMATCHING: 987 bytes against 981, 256 of 282 instructions of one shape, the blocks in the base's
// order. Left: the shape in r11, saved only over the mask's call (0x10fcb7, 0x10fcf2, 0x10fe80),
// on the stack here; 0x701 formed inside the loop (0x10fdd0), ahead of it here; the packed key's
// shape bits read ahead of its size and table (0x10fea8, 0x10feb8, 0x10febe), behind them here.
int hknpCompressedMeshShape::FUN_0010fc90(void *keysOut, int maxNumKeys, int key,
                                          const ShapeKeyQuery000380b0 &query) const
{
    u32 *keys = static_cast<u32 *>(keysOut);
    int numKeys = 0;
    u32 treeKey;
    if (key == -1) {
        treeKey = data->meshTree.getFirstKey();
    } else {
        const u32 previousKey = u32(key) >> (32 - numShapeKeyBits); /* derived name */
        treeKey = data->meshTree.getNextKey(previousKey);
    }
    while (treeKey != 0xffffffff) {
        if (data->meshTree.getPrimitive(treeKey).getType() ==
            hkcdStaticMeshTreeBase::Primitive::INVALID) {
            treeKey = data->meshTree.getNextKey(treeKey);
            continue;
        }
        if (!query.mask ||
            query.mask->FUN_000381f0(((treeKey + 1) << (32 - numShapeKeyBits)) - 1)) {
            *keys++ = query.path.makeKey(treeKey, numShapeKeyBits);
            numKeys++;
            if (numKeys == maxNumKeys) {
                return maxNumKeys;
            }
        }
        treeKey = data->meshTree.getNextKey(treeKey);
    }
    return numKeys;
}
