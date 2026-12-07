/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

void *TwoBaseAllocator::FUN_00008d70(int &numBytes)
{
    criticalSection.enter();
    void *block;
    if (numBytes <= 640) {
        FreeList *freeList = sizeToFreeList[(numBytes + 31) >> 5];
        const s64 numFreeBefore = freeList->numFreeElements;
        block = freeList->alloc();
        baseBytes += (freeList->numFreeElements - numFreeBefore) * freeList->elementSize;
        numBytes = int(freeList->elementSize);
    } else {
        block = largeAllocator->blockAlloc(numBytes);
    }
    if (allocator38) {
        const u64 allocated = allocator38->allocatedBytes() - baseBytes;
        peakBytes = hkMath::max2(allocated, peakBytes);
        if (allocated >= limitB50) {
            FUN_00006640(1);
        }
    }
    criticalSection.leave();
    return block;
}
