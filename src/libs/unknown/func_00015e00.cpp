/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The critical section with the spin count, no blocks, then five blocks
 * added, each at the head of the blocks and its entries at the head of the
 * free ones. */
Object00015700::Object00015700(int spinCount) : lock(spinCount)
{
    firstBlock = HK_NULL;
    freeEntries = HK_NULL;
    addBlock();
    addBlock();
    addBlock();
    addBlock();
    addBlock();
}
