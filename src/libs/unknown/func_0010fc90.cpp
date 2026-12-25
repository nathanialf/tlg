/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

// NONMATCHING: 965 bytes against 981, 34 differing runs, 117 of 284 instructions equal by the gate's
// compare (round 2436X); the blocks and the key's four statements stand in the base's order, and
// the next key's first join is the base's (0x10fd6e to 0x10fda2: the index in r14d, the section
// in esi, the two joined in r14d). Left, by the base's address: the shape is kept in r11 and saved
// only over the inner stretch in the base (0x10fcb7, 0x10fcf2, 0x10fe80, 0x10fea0), in a frame
// slot from the entry here; the primitives' run word is in r15d (0x10fd01, 0x10fd71), in r11d
// here; 0x701 is formed inside the loop (0x10fdd0), ahead of it here and again at the tail; the
// tail's type test reads its bytes +1, +3, +2 behind the triangle's mask in the base (0x10ff0b to
// 0x10ff1e) and +2, the next triangle, +1, +3 here, where the entry's and the invalid arm's tests
// (0x10fd12, 0x10fe24) are the base's. Behind 0x10ff79 the instructions and registers are the
// base's but for the count's slot (round 2438X).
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
            /* The cursor is stepped behind the count's test, as the base
             * has it: the store (0x10fedc), the count (0x10fece to
             * 0x10fed3), the test (0x10fede, 0x10fee1), then the step
             * (0x10fee7, 0x10feeb). */
            *keys = query.path.makeKey(treeKey, numShapeKeyBits);
            numKeys++;
            if (numKeys == maxNumKeys) {
                return maxNumKeys;
            }
            keys++;
        }
        treeKey = data->meshTree.getNextKey(treeKey);
    }
    return numKeys;
}
