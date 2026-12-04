/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_libc.h"

/* derived names: the first address of the small space (user_malloc.cpp) */
extern void *D_57c9100;

void *FUN_001b01e0(void *block, size_t size); /* derived name: user_malloc.cpp's reallocation */

/* derived names: slot 3 of the heap whose vtable is at 0x16b8c00 (its
 * pointer at 0x16b8c28; the heap of FUN_00ca2540 and FUN_00ca25c0): a block
 * the heap gave is moved, with its 16-byte header, into the C library's
 * space its usable size belongs to (user_malloc.cpp: at most 0x480000 bytes
 * the small space, at or above D_57c9100) when it lies in the other one;
 * the block as it was when it is already there or the move fails. */
// NONMATCHING: the result's register only (87 bytes against 89): the base gives the moved block's
// select its own register (`lea rax, [rax+0x10]; cmove rax, rbx; jmp`) and copies the block for the
// path that keeps it (`mov rax, rbx`); the build selects into the block's register (`cmovne rbx,
// rax`) and copies once at the end
void *FUN_00ca26c0(Owner05943280 *, void *block) /* derived name */
{
    if (!block)
        return 0;
    BlockHeader05943280 *header = static_cast<BlockHeader05943280 *>(block) - 1;
    size_t used = sceLibcMspaceMallocUsableSize(header);
    if ((used <= 0x480000) == (header >= D_57c9100))
        return block;
    BlockHeader05943280 *moved = static_cast<BlockHeader05943280 *>(FUN_001b01e0(header, used));
    return moved ? moved + 1 : block;
}
