/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

// NONMATCHING: not yet the base's 505 bytes. The walk is the base's in
// shape: one loop, the next-triangle step at the start and at its tail with
// each count inside its test (the old value compared). Left: which values
// are kept in registers across the filter's call (the base spills the query
// at entry, 0x12b151, and carries the keys' pointer, 0x12b215; ours the
// reverse), and the order of the key's making (0x12b274 to 0x12b2a0).
int hknpHeightFieldShape::FUN_0012b140(void *keysOut, int maxNumKeys, int key,
                                       const ShapeKeyQuery000380b0 &query) const
{
    /* The output's cursor and count stand ahead of the walk's three values
     * (inferred): the base zeroes x, then z, then the triangle wherever the
     * three are set together (0x12b176, 0x12b178, 0x12b17f; the wrap at
     * 0x12b31e; the loop's at 0x12b2ec and 0x12b2fd). */
    u32 *keys = static_cast<u32 *>(keysOut);
    int numKeys = 0;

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
