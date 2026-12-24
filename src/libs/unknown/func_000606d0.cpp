/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The cell pairs put in batches: each batch holds at most half as many
 * pairs as there are cells and no cell twice (a bit per batch and cell);
 * each pair goes to the first batch with room where both its cells are
 * free, else to the last batch with room, and the pairs are written batch
 * after batch, each batch's room apart. */
// NONMATCHING: 691 bytes of 807. The base holds two copies of the pairs' walk, chosen once by the
// number of cells (0x607ad): the first with the walk over the batches (0x607c0 to 0x6090b), the
// second without it, every pair in batch -1's slot (0x60910 to 0x6097d); D21's unswitch shape.
// This has one walk with the guard inside it (LoopUnswitch.cpp:651 refuses the split in a pass
// built for size). First difference: the pairs' pointer, kept in r13 there (0x606e5) and in the
// frame here.
void FUN_000606d0(int numCells, int numPairs, const CellPair00060a10 *pairs, u16 *pairsOut)
{
    const int numBatches = numCells + 1;
    hkBitField used;
    used.FUN_00047b30(0, numBatches * numCells, 0);
    const int maxPairsPerBatch = numCells / 2;
    hkArray<int> numPairsInBatch;
    numPairsInBatch.setSize(numBatches);
    for (int i = 0; i < numPairsInBatch.getSize(); i++) {
        numPairsInBatch[i] = 0;
    }

    for (int p = 0; p < numPairs; p++) {
        const CellPair00060a10 &pair = pairs[p];
        int batch = -1;
        int batchStart = 0;
        bool placed = false;
        for (int b = 0; b < numBatches; b++) {
            const int count = numPairsInBatch[b];
            if (count < maxPairsPerBatch) {
                const int bitA = b * numCells + pair.offset;
                if (!used.get(bitA)) {
                    const int bitB = b * numCells + pair.cell;
                    if (!used.get(bitB)) {
                        pairsOut[batchStart + count] = *reinterpret_cast<const u16 *>(&pair);
                        numPairsInBatch[b]++;
                        used.set(bitA);
                        used.set(bitB);
                        placed = true;
                        break;
                    }
                }
                batch = b;
            }
            batchStart += maxPairsPerBatch;
        }
        if (!placed) {
            pairsOut[batch * maxPairsPerBatch + numPairsInBatch[batch]] =
                *reinterpret_cast<const u16 *>(&pair);
            numPairsInBatch[batch]++;
            used.set(batch * numCells + pair.offset);
            used.set(batch * numCells + pair.cell);
        }
    }
}
