/* src/include/tlg_game_view01336680.h: the view whose holder at +0x31e30
 * FUN_00c20c00 is handed, how it is picked, and the counted object handed
 * to it (game region; docs/TARGETS.md). Every name here is derived.
 * Moved out of leaf_01336680.cpp, its object code unchanged. */
#ifndef TLG_GAME_VIEW01336680_H
#define TLG_GAME_VIEW01336680_H

#include <stddef.h>

#include "tlg_game_object00c20c00.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record00217500.h"

struct View01336680 { /* derived name */
    u8 unknown0[0x31e30];
    Object00c20c00 holder31e30; /* +0x31e30: handed by address to FUN_00c20c00 */
};

/* derived names: a counted object with a reference at +0x10 and the
 * records at +0x30 (FUN_00a00010 sets both); FUN_01336680 hands it on
 * while it holds records */
struct Record01336680 : Counted00c238c0 { /* derived name */
    u8 unknownc[0x4];
    /* +0x10: set from an object of a class over the counted base (the
     * argument compared first, `cmp rsi, rbx` at 0xa00094) */
    AtomicRef0045c470<Counted00c14bc0> ref10;
    u8 unknown18[0x18];
    Array05943280<Record00217500> records30; /* +0x30, its count at +0x38 */
};

static_assert(offsetof(Record01336680, ref10) == 0x10 &&
                  offsetof(Record01336680, records30) == 0x30,
              "Record01336680: the reference at +0x10, the records at +0x30");

struct Entry01336680 { /* derived name */
    u8 unknown0[8];
    int unknown8; /* +0x8 */
    u8 unknownc[0x114];
    Record01336680 *record; /* +0x120 */
};

struct List01336680 { /* derived name */

    /* the entry at a signed index (`movsxd` under the unsigned counter) */
    Entry01336680 *at(int index) const /* derived name */
    {
        return entries[index];
    }

    u8 unknown0[0x10];
    Entry01336680 **entries; /* +0x10 */
    u32 count;               /* +0x18 */
};

struct Owner01336680 { /* derived name */
    u8 unknown0[0x28];
    View01336680 *view; /* +0x28 */
    u8 unknown30[0x104];
    u32 flags; /* +0x134 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x90];
    List01336680 *list90;   /* +0x90 */
    Owner01336680 *owner98; /* +0x98 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x58];
    View01336680 *views[6]; /* +0x58: how many not traced */
    u32 current;            /* +0x88 */
};

extern Object057c9390 *D_57c9390;
extern Object05938c40 *D_5938c40;

/* the view in use: the owner's, or while bit 0 of its flags is set the
 * game's current one (FUN_01336680, FUN_00a00010 at 0xa0013e) */
inline View01336680 *currentView01336680() /* derived name */
{
    Owner01336680 *owner = D_57c9390->owner98;
    return (owner->flags & 1) ? D_5938c40->views[D_5938c40->current] : owner->view;
}

#endif
