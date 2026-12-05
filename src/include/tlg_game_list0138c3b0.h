/* src/include/tlg_game_list0138c3b0.h: a list FUN_0138c3b0 empties (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_LIST0138C3B0_H
#define TLG_GAME_LIST0138C3B0_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_creation.h"

/* derived names: a list FUN_0138c3b0 empties, its first entry at +0x8
 * (`mov r14, [rdi+8]; test r14, r14`) and a block-only array at +0x18,
 * whose block its destructor gives back (0x844873, the list at +0x98 of
 * Object016aeed0); not traced further. Made empty by Object016aeed0's
 * constructor (0x844440 to 0x8444cc): the words cleared, the array's lock
 * word at +0x2c made free after its owner's index. */
struct List0138c3b0 { /* derived name */

    List0138c3b0() : unknown0(0), first8(0), unknown10(0), unknown30(0) {}

    void *unknown0;                /* +0x0: null when made; not traced */
    void *first8;                  /* +0x8 */
    void *unknown10;               /* +0x10: null when made; not traced */
    Array01343a80<void *> block18; /* +0x18: its elements not traced */
    int unknown30;                 /* +0x30: 0 when made; not traced */
    /* +0x34: taken around the emptying by FUN_0138c3b0 (`lock cmpxchg
     * [rdi+0x34], r14d` from 0 to 1 at 0x138c4b3, given back from 1 to 0
     * at 0x138c89a) */
    Lock059458a4 lock;
};

void FUN_0138c3b0(List0138c3b0 *list); /* derived name: not traced */

#endif
