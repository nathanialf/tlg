/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_state00c9e680.h"

/* the heap set up over a block of `size` bytes it does not own (+0x30
 * clear: the destructor releases it to its heap) */
// NONMATCHING: 103/106, 460 bytes both: around the attribute's destroy the base keeps the mutex's result
// in r12d and makes the attribute's address again (`lea rdi, [rbp-0x38]`); here the address stays in
// r12 and the result is spilled to the slot the lock's address had (the allocator's choice only)
// Round 1657E (machine dumps, no source compile): a spill-weight question, not a source one.
// Greedy splits the attribute's address (a frame `lea`, rematerialisable) into the lea and a
// COPY-defined remainder held in r12. 3.7.1's isRematerializable (CalcSpillWeights.cpp:75-93)
// looks only at the defining instruction, so the remainder (defined by the split's COPY) is not
// halved, outweighs the mutex's result, and the result is spilled. 4.0.0's version of the same
// function traces the copies a split introduced ("Trace copies introduced by live range
// splitting", CalcSpillWeights.cpp:94-116), the remainder weighs half, the result evicts it and
// its last use is made again: the same link bitcode under 4.0.0's code generator gives the
// base's three instructions here (`lea rdi, [rbp-0x38]; mov r12d, eax; test r12d, r12d`).
// Held: a region-wide compiler question (that change carried back to the 3.7.1 line).
void FUN_00c9e680(Object016b8bb0 *heap, void *block, unsigned size)
{
    heap->block28 = block;
    heap->fromGame30 = 0;
    setUp(heap, (char *)block, size);
}
