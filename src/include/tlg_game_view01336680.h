/* src/include/tlg_game_view01336680.h: the view whose holder at +0x31e30
 * FUN_00c20c00 is handed, how it is picked, and the counted object handed
 * to it (game region; docs/TARGETS.md). Every name here is derived.
 * Moved out of leaf_01336680.cpp, its object code unchanged. */
#ifndef TLG_GAME_VIEW01336680_H
#define TLG_GAME_VIEW01336680_H

#include <stddef.h>

#include "tlg_game_object00c20c00.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_record00217500.h"

/* View01336680: tlg_game_object01388080.h (Object05938c40's views) */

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

/* the counted object at +0x90 of the game's record (Object016a7650: its
 * destructor releases it with the other references) */
struct List01336680 : Counted00c14bc0 { /* derived name */

    /* the entry at a signed index (`movsxd` under the unsigned counter) */
    Entry01336680 *at(int index) const /* derived name */
    {
        return entries[index];
    }

    Entry01336680 **entries; /* +0x10 */
    u32 count;               /* +0x18 */
};

/* the counted object at +0x98 of the game's record (Object016a7650) */
struct Owner01336680 : Counted00c14bc0 { /* derived name */
    u8 unknown10[0x18];
    View01336680 *view; /* +0x28 */
    u8 unknown30[0x104];
    u32 flags; /* +0x134 */
};

static_assert(offsetof(List01336680, entries) == 0x10 && offsetof(Owner01336680, view) == 0x28 &&
                  offsetof(Owner01336680, flags) == 0x134,
              "List01336680::entries, Owner01336680::flags");

#endif
