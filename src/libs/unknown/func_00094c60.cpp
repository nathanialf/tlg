/* src/libs/unknown/: library-region functions (below 0x1a3e00; docs/TARGETS.md) matched before their library is known. */
#include "tlg_lib_unknown.h"

/* The order of the locals follows the base's set-up of them (0x94c7d to
 * 0x94c88: numElements, blockIndex, kept), inferred. */
void hkBlockStream::FUN_00094c60(BlockCache *cache)
{
    if (!partiallyFreed) {
        return;
    }
    hkBlockStreamBlock *const *block = blocks.data;
    const int numBlocks = blocks.size;
    int numElements = 0;
    int blockIndex = 0;
    hkBlockStreamBlock **kept = blocks.data;
    hkBlockStreamBlock *previous = HK_NULL;
    for (int i = 0; i < numBlocks; i++, block++) {
        hkBlockStreamBlock *const current = *block;
        if (current) {
            if (previous) {
                previous->next = current;
            }
            *kept++ = current;
            numElements += current->header.numElementsAndBytesUsed & 0xffff;
            current->header.blockIndexInStream = blockIndex;
            blockIndex++;
            previous = current;
        }
    }
    if (previous) {
        previous->next = HK_NULL;
    }
    /* Read before the elements' count is stored (0x94cd2, 0x94cd6). */
    const int numKept = int(kept - blocks.data);
    numTotalElements = numElements;
    blocks.size = numKept;
    if (blocks.size == 0) {
        hkBlockStreamBlock *newBlock = cache->FUN_0008eec0();
        if (zeroNewBlocks) {
            hkString::FUN_00018250(newBlock, sizeof(hkBlockStreamBlock));
        } else {
            hkString::memSet16(newBlock, &D_14b2060[2], 2);
        }
        appendBlock(newBlock);
    }
    partiallyFreed = false;
}
