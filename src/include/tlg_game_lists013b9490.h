/* src/include/tlg_game_lists013b9490.h: the lists that pair the bones of
 * a skeleton with the nodes of a ragdoll (game region; docs/TARGETS.md).
 * derived names throughout. */
#ifndef TLG_GAME_LISTS013B9490_H
#define TLG_GAME_LISTS013B9490_H

#include "tlg_game_array.h"
#include "tlg_game_object00c14000.h"
#include "tlg_types.h"

/* derived names: a pair of indices, one in each of the two sets FUN_00d4a7a0
 * pairs by name, and a transform with two words: the identity with 7 and 0
 * there (0xd4b1da: (0, 0, 0, 1) twice in one 32-byte store, (1, 1, 1, 1),
 * 0 at +0x44 stored before them and 7 at +0x40 after, 0xd4b20a and 0xd4b22a); appended by FUN_00d4cc90
 * (the two indices one 8-byte word, the transform's vectors lane by lane,
 * its words another 8-byte word) */
struct Record00d4cc90 { /* derived name */

    Record00d4cc90(int from, int to) : from(from), to(to)
    {
        entry.unknown34 = 0;
        entry.transform.position.set(0.0f, 0.0f, 0.0f, 1.0f);
        entry.transform.rotation.xyzw.set(0.0f, 0.0f, 0.0f, 1.0f);
        entry.transform.scale.set(1.0f, 1.0f, 1.0f, 1.0f);
        entry.unknown30 = 7;
    }

    int from;            /* +0x0 */
    int to;              /* +0x4 */
    Entry00c14000 entry; /* +0x10 */
};

/* derived names: a count and four arrays, two at +0x2e0 and +0x378 of the
 * ragdoll (FUN_00d0e4a0 hands both to FUN_00d4a7a0, 0xd0f94e): the parents
 * of this side's entries (+0x8) and of the other side's (+0x20), the pairs
 * (+0x38), the other side's entries left without a pair (+0x68); the count
 * set to 1 once they are made. The 24 bytes at +0x50 are not traced. */
struct Lists013b9490 {                   /* derived name */
    unsigned count;                      /* +0x0 */
    Array05943280<int> parents;          /* +0x8 */
    Array05943280<int> otherParents;     /* +0x20 */
    Array05943280<Record00d4cc90> pairs; /* +0x38 */
    u8 unknown50[0x18];
    Array05943280<int> unpaired; /* +0x68 */
};

/* the count cleared and each array emptied to no block
 * (leaf_013b9490.cpp) */
void FUN_013b9490(Lists013b9490 *self); /* derived name */

#endif
