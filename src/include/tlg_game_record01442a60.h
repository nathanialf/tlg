/* src/include/tlg_game_record01442a60.h: the spring element of
 * Part016d5fb0's array (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_RECORD01442A60_H
#define TLG_GAME_RECORD01442A60_H

#include "tlg_game_value004af700.h"
#include "tlg_libc.h"
#include "tlg_simd.h"

/* derived name: the value every new element takes at +0x40 (`mov rsi,
 * [0x5ad45a0]; mov rdi, [0x5ad45a8]`, read once before the loop): the
 * VECTOR_W of func_01165170.cpp, the element's home unit */
extern Value004af700 D_5ad45a0;

/* derived names: the 0x50-byte, 16-byte aligned element of the array
 * FUN_0114db30 sizes (Part016d5fb0's springs at +0xa8): its constructor
 * copies the value at 0x5ad45a0 to +0x40 member by member, then clears the
 * first 0x40 bytes (two 32-byte stores, after the value's); the fields are
 * not traced. FUN_01442a60 is its array's resize. */
struct Record01442a60 { /* derived name */

    Record01442a60()
    {
        unknown40.set(D_5ad45a0);
        memset(unknown0, 0, sizeof(unknown0));
    }

    Vec4 unknown0[4];        /* +0x0 */
    Value004af700 unknown40; /* +0x40 */
};

#endif
