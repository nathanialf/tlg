/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

// NONMATCHING: every instruction the base's but the clearing loop's two induction values, the
// count in eax and the byte offset in ecx in the base (0x16fd82), the other way here. LSR's phis
// come out count first (IR after LSR); the preheader's two constants are scheduled offset first,
// so its interval is the longer and greedy gives it eax. The entry taken once by reference is the
// base's single load of the data pointer a pass (Round 822S); the stores' order follows the source.
void hknpWorldContextPool::FUN_0016fcb0(hknpWorld *world, const Counts &counts,
                                        BlockStreamAllocator *allocator)
{
    const int numFirst = counts.numUsed0; /* derived name */
    int numContexts = counts.numUsed4;    /* derived name */
    numUsed0 = numFirst;
    numUsed4 = counts.numUsed4;

    cellPairEntries.setSize(world->spaceSplitter->numCellPairs);
    for (int i = 0; i < cellPairEntries.getSize(); i++) {
        LinkedRange0015ea30 &entry = cellPairEntries[i];
        entry.range.startBlock = 0;
        entry.range.numElements = 0;
        entry.next = 0;
    }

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
