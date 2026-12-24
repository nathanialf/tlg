/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* Every pair's range emptied and unlinked. A function of its own, copied in: the base makes the
 * count's zero (0x16fd82) ahead of the byte offset's 0x10 (0x16fd84), the order of a loop optimised
 * by itself before it is copied; the loop written in place makes them the other way round.
 * derived name. */
static inline void emptyRanges(hkArray<LinkedRange0015ea30> &ranges)
{
    for (int i = 0; i < ranges.getSize(); i++) {
        LinkedRange0015ea30 &entry = ranges[i];
        entry.range.startBlock = 0;
        entry.range.numElements = 0;
        entry.next = 0;
    }
}

void hknpWorldContextPool::FUN_0016fcb0(hknpWorld *world, const Counts &counts,
                                        BlockStreamAllocator *allocator)
{
    const int numFirst = counts.numUsed0; /* derived name */
    int numContexts = counts.numUsed4;    /* derived name */
    numUsed0 = numFirst;
    numUsed4 = counts.numUsed4;

    cellPairEntries.setSize(world->spaceSplitter->numCellPairs);
    emptyRanges(cellPairEntries);

    numContexts += numFirst;
    for (int i = 0; i < numContexts; i++) {
        contexts[i].FUN_00167d50(world, &cellPairEntries, allocator, i < counts.numUsed0,
                                 world->enabled278);
        contexts[i].index = i;
    }

    for (int i = 0; i < 7; i++) {
        next[i] = i + 1;
    }
    next[7] = 0xf;
    freeHead = 0;
    cache = HK_NULL;
}
