/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

// NONMATCHING: not yet the base's 505 bytes. The walk is the base's in
// shape: one loop, the next-triangle step at the start and at its tail with
// each count inside its test (the old value compared). Left: the query kept
// in a register where the base spills it at entry (0x12b151), the keys'
// pointer and the triangle carried across the filter's call (0x12b215,
// 0x12b240, 0x12b263, 0x12b2a3, 0x12b2c0), the registers of the x mask and
// the shifts (0x12b183 to 0x12b1b1), and the key's mask loaded after the
// shift count (0x12b27b to 0x12b296).
int hknpHeightFieldShape::FUN_0012b140(void *keysOut, int maxNumKeys, int key,
                                       const ShapeKeyQuery000380b0 &query) const
{
    /* Where to start: the first triangle, or the one after the key's. */
    int x = 0;
    int z = 0;
    int triangle = 0;
    if (key != -1) {
        const u32 subKey = u32(key) >> (32 - numShapeKeyBits);
        /* The mask stands first: the base's constant for its minus one is
         * 0x7fffffff (0x12b19e), the bits the shifted key leaves asked for. */
        x = ((1 << numBitsX) - 1) & (subKey >> 1);
        z = subKey >> (numBitsX + 1);
        triangle = subKey & 1;
        /* The next triangle. Each count stands inside its test: the base
         * compares the old value and counts whichever way the test goes
         * (the bit kept and counted up, 0x12b1bd and 0x12b1ea, beside its
         * test, 0x12b1d3). */
        if (triangle++ >= 1) {
            triangle = 0;
            if (x++ >= intSizeX) {
                x = 0;
                if (z++ >= intSizeZ) {
                    return 0;
                }
            }
        }
    }

    u32 *keys = static_cast<u32 *>(keysOut);
    int numKeys = 0;
    for (;;) {
        const int subKey = (z << (numBitsX + 1)) + 2 * x + triangle;
        if (!query.mask || query.mask->FUN_000381f0(((subKey + 1) << (32 - numShapeKeyBits)) - 1)) {
            *keys++ = query.path.makeKey(subKey, numShapeKeyBits);
            numKeys++;
            if (numKeys == maxNumKeys) {
                return maxNumKeys;
            }
        }
        /* The next triangle, as at the start: the old triangle tested
         * (0x12b2c6) and counted on the way back (0x12b213); x + 1 made
         * ahead of its jump (0x12b2e3), z + 1 made and stored ahead of its
         * jump (0x12b2f7, 0x12b2fa). */
        if (triangle++ >= 1) {
            triangle = 0;
            if (x++ >= intSizeX) {
                x = 0;
                if (z++ >= intSizeZ) {
                    break;
                }
            }
        }
    }
    return numKeys;
}
