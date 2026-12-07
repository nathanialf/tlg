/* The counted object whose session reference is at +0x18 (FUN_009530f0)
 * and the session it holds (game region; docs/TARGETS.md). All names
 * derived. */
#ifndef TLG_GAME_HOLDER009530F0_H
#define TLG_GAME_HOLDER009530F0_H

#include "tlg_game_node.h"

/* derived names: the counted object of the reference at +0x18, as the
 * class whose vtable is at 0x16ccc98 lays it out (leaf_0137cf20.cpp): the
 * pointer at +0x10 handed to FUN_00951740, which releases it, and the 8
 * bytes after it cleared with it */
struct Object00951740; /* derived name */

void FUN_00951740(Object00951740 *object); /* derived name */

struct Session009530f0 : Counted00c14bc0 /* derived name */
{
    /* the pointer at +0x10 released and cleared with the word after it, as
     * the class's destructor does (leaf_0137cf20.cpp) */
    void close() /* derived name */
    {
        if (unknown10) {
            FUN_00951740(unknown10);
            unknown10 = 0;
            unknown18 = 0;
        }
    }

    Object00951740 *unknown10; /* +0x10 */
    u64 unknown18;             /* +0x18 */
};

/* derived names: the holder of the reference at +0x18, a counted object
 * (FUN_00952eb0's pool, tlg_game_object013752a0.h's Object00952eb0, is
 * one: it hands itself to FUN_009530f0) */
struct Holder009530f0 : Counted00c14bc0 {       /* derived name */
    int unknownc;                               /* +0xc */
    int unknown10;                              /* +0x10 */
    int unknown14;                              /* +0x14: cleared by FUN_00952eb0 */
    AtomicRef0045c470<Session009530f0> session; /* +0x18 */
};

/* a held session is closed and the reference emptied (leaf_009530f0.cpp) */
void FUN_009530f0(Holder009530f0 *self); /* derived name */

#endif
