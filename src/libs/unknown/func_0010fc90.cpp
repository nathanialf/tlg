/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

// NONMATCHING: 987 bytes against 981, 52 differing runs, 50 of 291 instructions equal by the gate's
// compare; the blocks and the key's four statements stand in the base's order. Left, by the base's
// address: the next key is joined in the primitive index's register in the base (0x10fd99 to
// 0x10fda2, 0x110014, 0x110034: the section shifted first, the index doubled, the two joined in
// r14d) and in the section's here: the expression is the mesh tree's getNextKey in
// tlg_hk_reflect.h. Read as following from it, not measured: the index kept in r14d in the base
// (0x10fce2, 0x10fd6e) and in the count's frame slot here; the shape in r11, saved only over the
// mask's call (0x10fcb7, 0x10fcf2, 0x10fe80), on the stack here; 0x701 formed inside the loop
// (0x10fdd0), ahead of it here. The tail's three bytes are read +1, +3, +2 in the base (0x10ff0f
// to 0x10ff19) and +2, +1, +3 here.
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
