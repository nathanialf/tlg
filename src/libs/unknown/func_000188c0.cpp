/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The free count is the freed elements, the rest of the current block and
 * the free blocks' elements; the total is every block's elements; each
 * freed element is aligned and on an element boundary of a block in use. */
// NONMATCHING: 79 instructions of 80, 230 bytes of 243 (round 2130X). Three places differ:
// - 0x188c3: the base zeroes the free count once, here again after the first loop's guard;
// - 0x18926: the base zeroes the active blocks' sum before it copies the list's head, here after;
// - 0x18957: the base loads the next free element in a block of its own, entered when the offset
//   test passes (0x189ae), and enters the walk by a jump over it (0x18955) to the element's test;
//   here the load stands ahead of the offset test, which leaves the walk's test at its head but
//   is not the base's order.
// Open: which form leaves the walk unrotated with the load after the test.
bool FreeList::FUN_000188c0() const
{
    u64 numFree = 0;
    for (void *element = freeHead; element; element = *static_cast<void **>(element)) {
        numFree++;
    }
    numFree += u64(blockEnd - top) / elementSize;
    for (FreeListBlock *block = freeBlocks; block; block = block->next) {
        numFree += block->numElements;
    }
    if (numFree != u64(numFreeElements)) {
        return false;
    }

    u64 numActive = 0;
    for (FreeListBlock *block = activeBlocks; block; block = block->next) {
        numActive += block->numElements;
    }
    u64 numInFree = 0;
    for (FreeListBlock *block = freeBlocks; block; block = block->next) {
        numInFree += block->numElements;
    }
    if (numInFree + numActive != totalNumElements) {
        return false;
    }

    for (void *element = freeHead; element;) {
        if (hkUlong(element) & (unknown30 - 1)) {
            return false;
        }
        const char *e = static_cast<const char *>(element);
        FreeListBlock *block = activeBlocks;
        for (; block; block = block->next) {
            if (e >= block->elements && e < block->elements + block->numElements * elementSize) {
                break;
            }
        }
        if (!block) {
            return false;
        }
        const u64 offset = u64(e - block->elements);
        element = *static_cast<void **>(element);
        if (offset % elementSize != 0) {
            return false;
        }
    }
    return true;
}
