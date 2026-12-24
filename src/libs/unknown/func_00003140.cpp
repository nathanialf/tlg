/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

// NONMATCHING: 384 bytes against 398 (round 2224X). The base holds a second copy of the lists' end test
// for a call in which none failed (0x3218 beside 0x3220): the loop from that test back to itself unswitched on
// anyFailed, the shape of D42 (docs/DECISIONS-D1-D44.md). With D42's one-line change to the compiler, measured
// apart, 395 bytes and 114 of 120 instructions by shape; left there: anyFreeBlocks' next value, a register of its
// own in the base (0x3260 to 0x3269, copied at 0x3205), stays in one.
/* Slot 13 of TwoBaseAllocator's vtable (interface slot 2, through the thunk
 * 0x32d0): under the lock, every free list collected and its free blocks
 * given back, the bytes counted from each list's free count before and
 * after; the lists gone through again as long as one could not be collected
 * (0x3250, a negative answer) and one had blocks to give back (0x325a); then
 * the allocator below collected the same way. */
void TwoBaseAllocator::FUN_00003140()
{
    criticalSection.enter();
    hkBool anyFailed = false; /* derived name: a byte, tested whole (0x3214) */
    hkBool anyFreeBlocks;     /* derived name: the same (0x3228) */
    do {
        anyFreeBlocks = false;
        for (int i = 0; i < numFreeLists; i++) {
            FreeList *freeList = freeLists[i];
            const s64 numFreeBefore = freeList->numFreeElements;
            if (freeList->FUN_00018c90() < 0) {
                anyFailed = true;
            }
            if (freeList->freeBlocks) {
                anyFreeBlocks = true;
            }
            freeList->FUN_00019190();
            baseBytes += (freeList->numFreeElements - numFreeBefore) * freeList->elementSize;
        }
    } while (anyFailed && anyFreeBlocks);
    if (allocator38) {
        allocator38->FUN_00003140();
    }
    criticalSection.leave();
}
