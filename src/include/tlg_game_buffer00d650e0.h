/* src/include/tlg_game_buffer00d650e0.h: a buffer member of two classes
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_BUFFER00D650E0_H
#define TLG_GAME_BUFFER00D650E0_H

#include "tlg_types.h"
#include "tlg_game_block.h"

/* derived names: a buffer member: its block at +0x0, a count at +0x8, flags
 * at +0xc (bit 0: the block is not its own; bit 4 survives a reset) and an
 * int at +0x10. Its destructor resets it. Members at +0x50
 * of the class whose destructor is 0xd650e0 and at +0x58 of the one whose
 * destructor is 0xe97590. */
struct Buffer00d650e0 { /* derived name */

    ~Buffer00d650e0()
    {
        reset();
    }

    /* releases an owned block and resets the rest (leaf_00c24d20.cpp); a
     * holder may reset it before its destructor runs: the stores of both runs
     * stay (0xcf64d4 to 0xcf6523, 0x13b99ae to 0x13b99e3), so the callers
     * have the function in line from the link, not from their own unit */
    void reset(); /* derived name */

    void *block;    /* +0x0 */
    int count;      /* +0x8: bytes, FUN_00c24e60 */
    unsigned flags; /* +0xc: bit 1, the block comes from the member at +0x48 of 0x5938c40 */
    int unknown10;  /* +0x10 */
};

/* derived name: the block resized to `size` bytes (leaf_00c24e60.cpp) */
void FUN_00c24e60(Buffer00d650e0 *buffer, unsigned size); /* derived name */

#endif
