/* src/include/tlg_game_transform00c14000.h: a pose's transform, an entry of a
 * block of them and the block (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_TRANSFORM00C14000_H
#define TLG_GAME_TRANSFORM00C14000_H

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

    Float4A position;    /* +0x0 */
    Quaternion rotation; /* +0x10 */
    Float4A scale;       /* +0x20 */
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

    /* the transform of an entry, the block's address read before the index
     * is widened (FUN_01459de0 reads a model's at rest: the index in rbx
     * from 0x1459e46) */
    const Transform00c14000 &at(int index) const /* derived name */
    {
        return entries[index].transform;
    }

    u32 count;
    Entry00c14000 entries[1]; /* +0x10 */
};

static_assert(__builtin_offsetof(Transforms00beee10, entries) == 0x10, "the entries");

#endif
