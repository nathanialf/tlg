/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_buffer00d650e0.h"

/* the buffer emptied: its block released unless it is not its own, of the
 * flags only bit 4 kept. It has no address of its own in the base: the
 * link inlines it at each caller (0xcf65d4, 0x13b9963). */
void Buffer00d650e0::reset()
{
    if (!(flags & 1))
        FUN_00ebf3f0(block);
    block = 0;
    count = 0;
    flags &= 0x10;
    unknown10 = 0;
}

/* derived names: the buffer given a block of another size: nothing for the
 * size it has; else it is reset and, for a size other than 0, a block of
 * that size and alignment is taken from the table's first heap, made the
 * calling thread's for the allocation; the count is set when there is a
 * block. Called by FUN_00d662a0 on its member at +0x50 with an alignment of
 * 16, by FUN_00cfcfe0 and FUN_00d44b30. */
// NONMATCHING: module-only (the release is the link's inline); in a mini with
// leaf_00ebf3f0.cpp every instruction but one is the base's: the arm with no
// heap stores the heap's register again before malloc (`mov [rax], r12` at
// 0xc24e23), this build a constant 0 (GVN's equality of the tested heap,
// propagated into the arm). allocateBlock called out of line and inlined by
// the link gives the same 0 (measured in the mini, not kept).
void FUN_00c24d20(Buffer00d650e0 *self, unsigned size, unsigned alignment) /* derived name */
{
    if (self->count == int(size))
        return;
    self->reset();
    if (size) {
        ThreadHeapScope05943280 scope(D_5943280[0]);
        self->block = allocateBlock(size, alignment);
        if (self->block)
            self->count = size;
    }
}
