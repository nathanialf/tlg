/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The elements the blocks of a chain hold (twice inline in 0x188c0: the
 * blocks in use at 0x18930, the free ones at 0x18940). */
static u64 numElementsOf(const FreeListBlock *block) /* derived name */
{
    u64 numElements = 0;
    for (; block; block = block->next) {
        numElements += block->numElements;
    }
    return numElements;
}

/* The free count is the freed elements, the rest of the current block and
 * the free blocks' elements; the total is every block's elements; each
 * freed element is aligned and on an element boundary of a block in use. */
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

    const u64 numActive = numElementsOf(activeBlocks);
    const u64 numInFree = numElementsOf(freeBlocks);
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
                if (u64(e - block->elements) % elementSize != 0) {
                    return false;
                }
                break;
            }
        }
        if (!block) {
            return false;
        }
        link = &element->next;
    }
    return true;
}
