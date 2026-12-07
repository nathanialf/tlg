/* src/include/tlg_game_object00c14000.h: an object of entries with a mark
 * byte each (game region; docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_OBJECT00C14000_H
#define TLG_GAME_OBJECT00C14000_H

#include "tlg_game_array.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: a position, a rotation and a scale, as a node's +0xf0,
 * +0x110 and +0x100 (FUN_00be8770 copies them into an entry below), copied
 * row by row: an entry's copy is three aligned 16-byte moves and the words
 * after them one 8-byte move (FUN_00c14720), where a copy of plain rows
 * would move the entry's 0x38 bytes as two overlapping 32-byte moves */
struct Transform00c14000 { /* derived name */

    Transform00c14000 &operator=(const Transform00c14000 &other)
    {
        position = other.position;
        rotation = other.rotation;
        scale = other.scale;
        return *this;
    }

    Float4A position; /* +0x0 */
    Float4A rotation; /* +0x10 */
    Float4A scale;    /* +0x20 */
};

/* an entry of the two tables at +0x38 and +0x40, 64 bytes (FUN_00c13b80
 * copies count of them: `shl rdx, 6`): a transform and two words
 * (FUN_00beee10 fills a block of them: the position (0, 0, 0, 1), the
 * rotation (0, 0, 0, 1), the scale (1, 1, 1, 1)) */
struct Entry00c14000 {           /* derived name */
    Transform00c14000 transform; /* +0x0 */
    int unknown30;               /* +0x30 */
    int unknown34;               /* +0x34 */
};

/* derived names: a block of transforms as FUN_00beee10 makes it: their
 * count, then one entry per transform from +0x10 (leaf_00d49260.cpp,
 * leaf_01002610.cpp) */
struct Transforms00beee10 { /* derived name */
    u32 count;
    Entry00c14000 entries[1]; /* +0x10 */
};

static_assert(__builtin_offsetof(Transforms00beee10, entries) == 0x10, "the entries");

/* derived name: a block of count transforms from the heap given (the
 * thread's with none), each set to the identity */
Transforms00beee10 *FUN_00beee10(Owner05943280 *heap, int count, int flags);

/* derived names: an object with a byte of marks per entry (the bytes at
 * +0x48, their count at +0x30) and two passes over the marked entries, each
 * run once (its done flag at +0x50 and +0x54). Called directly. Class and
 * method unknown. */
struct Object00c14000 { /* derived name */
    u8 unknown0[0x8];
    int state8; /* +0x8: 2 from FUN_00c13de0 */
    u8 unknownc[0x4];
    /* +0x10: the heap the tables come from, the calling thread's when
     * empty (FUN_00c13de0) */
    AtomicRef0045c470<Owner05943280> heap10;
    /* +0x18: each entry's parent, an earlier entry (FUN_00c14720 marks an
     * entry after the given one when its parent is marked) */
    Array05943280<unsigned> parents;
    unsigned count; /* +0x30 */
    u8 unknown34[0x4];
    Entry00c14000 *entries38; /* +0x38: copied in by FUN_00c13b80 in mode 1 */
    Entry00c14000 *entries40; /* +0x40: copied in by FUN_00c13b80 in mode 2 */
    u8 *marks;                /* +0x48 */
    int first;                /* +0x50: the first pass is done */
    int second;               /* +0x54: the second pass is done */
};

/* takes the heap and the entries' parents, and makes the two tables and
 * the marks for as many entries in one block (leaf_00c13de0.cpp) */
void FUN_00c13de0(Object00c14000 *object, Owner05943280 *heap,
                  const Array05943280<unsigned> *parents); /* derived name */

/* runs the passes still to run (leaf_00c14000.cpp) */
void FUN_00c14000(Object00c14000 *object); /* derived name */

#endif
