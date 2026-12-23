/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The free count is the freed elements, the rest of the current block and
 * the free blocks' elements; the total is every block's elements; each
 * freed element is aligned and on an element boundary of a block in use. */
// NONMATCHING: 80 instructions of 80, 243 bytes of 243 (round 2132X). Two places differ:
// - 0x18926: the base zeroes the active blocks' sum before it copies the list's head, here after,
//   whichever of the two is declared first;
// - 0x18953: the base jumps to the false return on a difference and then to the walk (jne, jmp),
//   here to the walk on equality and then to the false return (je, jmp).
bool FreeList::FUN_000188c0() const
{
    u64 numFree = 0;
    for (const Element *element = freeHead; element; element = element->next) {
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

    Element *const *link = &freeHead;
    while (const Element *element = *link) {
        if (hkUlong(element) & (unknown30 - 1)) {
            return false;
        }
        const char *e = reinterpret_cast<const char *>(element);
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
        if (offset % elementSize != 0) {
            return false;
        }
        link = &element->next;
    }
    return true;
}
