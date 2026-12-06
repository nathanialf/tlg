/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

// Room for at least numNodes more nodes, every new one cleared and put on the
// free list in order ahead of the old free ones (the free-list array's grow,
// tlg_hk_freelist.h, written over the tree's storage).
hkResult hkcdDynamicTree::DynamicStorage32::FUN_00022600(int numNodes)
{
    if (numNodes == 0) {
        return HK_SUCCESS;
    }
    const int oldSize = nodes.getSize();
    // Node 0 is never free: the new nodes start at 1 at the least.
    const int first = hkMath::max2(1, oldSize);
    const int needed = numNodes + oldSize + 1;
    const int capacity = nodes.getCapacity();
    if (capacity < needed) {
        const int doubled = 2 * capacity;
        if (FUN_00000a70(hkContainerHeapAllocator::get(), &nodes,
                         doubled < needed ? needed : doubled, sizeof(CodecRawUint)) != HK_SUCCESS) {
            return HK_FAILURE;
        }
    }
    // Every node the storage now has is in use or free, the new ones cleared.
    const int numOld = nodes.getSize();
    const int newSize = nodes.getCapacity();
    nodes.setSizeUnchecked(newSize);
    FUN_00018160(&nodes.data[numOld], 0, (newSize - numOld) * int(sizeof(CodecRawUint)));
    const int last = nodes.getSize() - 1;
    for (int i = first; i <= last; i++) {
        const int next = i < last ? i + 1 : firstFree;
        nodes.data[i].setNextFree(next);
    }
    firstFree = first;
    return HK_SUCCESS;
}
