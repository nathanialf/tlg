/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_hk_reflect.h"

/* The sorted boxes' overlapping pairs, two candidates a step: the sweep is
 * entered behind its own test, so a box with no candidate goes straight to
 * the next (cookbook 168, 601). */
int FUN_0019f550(const hkAabb16 *boxes, int numBoxes, hkKeyPair *pairsOut, int maxNumPairs,
                 int &numPairsSkippedOut) /* derived name */
{
    numPairsSkippedOut = 0;
    hkKeyPair *pairs = pairsOut;
    hkKeyPair *const pairsEnd = pairsOut + maxNumPairs;
    const hkAabb16 *a = boxes;
    while (--numBoxes > 0) {
        const hkAabb16 *b = a + 1;
        const u16 maxX = a->max[0];
        if (b[0].min[0] > maxX) {
            a++;
            continue;
        }
        do {
            const u32 aMin = *reinterpret_cast<const u32 *>(&a->min[1]);
            const u32 aMax = *reinterpret_cast<const u32 *>(&a->max[1]);
            const u32 mask0 = (aMax - *reinterpret_cast<const u32 *>(&b[0].min[1])) |
                              (*reinterpret_cast<const u32 *>(&b[0].max[1]) - aMin);
            const u32 mask1 = ((aMax - *reinterpret_cast<const u32 *>(&b[1].min[1])) |
                               (*reinterpret_cast<const u32 *>(&b[1].max[1]) - aMin)) &
                              0x80008000;
            if ((mask0 & mask1) == 0) {
                if ((mask0 & 0x80008000) == 0) {
                    if (pairs < pairsEnd) {
                        pairs->keyA = a->getKey();
                        pairs->keyB = b[0].getKey();
                        pairs++;
                    } else {
                        numPairsSkippedOut++;
                    }
                }
                if (mask1 == 0 && b[1].min[0] <= maxX) {
                    if (pairs < pairsEnd) {
                        pairs->keyA = a->getKey();
                        pairs->keyB = b[1].getKey();
                        pairs++;
                    } else {
                        numPairsSkippedOut++;
                    }
                }
            }
            b += 2;
        } while (b[0].min[0] <= maxX);
        a++;
    }
    return int(pairs - pairsOut);
}
