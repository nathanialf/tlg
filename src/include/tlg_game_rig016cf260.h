/* src/include/tlg_game_rig016cf260.h: the counted object at +0x20 of
 * Object016cc6c0 as the classes built on it read it (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RIG016CF260_H
#define TLG_GAME_RIG016CF260_H

#include "tlg_game_array.h"
#include "tlg_game_object016cc6c0.h"

/* derived names: a group of the rig (0x40 bytes: `shl r8, 6`), two lists of
 * pose indices, the rig's current one picked; FUN_00b3d320 clears both
 * lists' counts and the three ints after them */
struct Group016cf260 {
    Array05943280<unsigned> lists[2]; /* +0x0, +0x18 */
    int unknown30;                    /* +0x30 */
    int unknown34;                    /* +0x34 */
    int unknown38;                    /* +0x38 */
};

/* derived names: a record of each pose (0x360 bytes: FUN_00b3d320's
 * `imul edx, eax, 0x360`), linked through its first word into a list of the
 * free ones */
struct Record016cf260 {
    int next; /* +0x0: the next free record, -1 after the last */
    u8 unknown4[0x360 - 0x4];
};

/* derived names: the object at +0x18 of the rig, its records at +0x10 */
struct Records016cf260 {
    u8 unknown0[0x10];
    Record016cf260 *records; /* +0x10 */
};

/* derived names: the object at +0x20 (Object016cc6c0's reference) as
 * FUN_01396630 and FUN_00b3d320 read it; the same offsets as slot 9's
 * Description01395e80 (tlg_game_object016cf260.h: +0xc, +0x10, the entries'
 * block at +0x20, 0x40-byte entries of two lists) */
struct Rig016cf260 : Counted00c14bc0 {
    const Array05943280<unsigned> &list(int group) const
    {
        return groups[group].lists[current];
    }

    Group016cf260 &group(int index)
    {
        return groups[index];
    }

    unsigned count;           /* +0xc: the poses of a set */
    unsigned current;         /* +0x10: the list of each group in use */
    unsigned freeRecord;      /* +0x14: the first free record */
    Records016cf260 *records; /* +0x18 */
    Group016cf260 *groups;    /* +0x20 */
    unsigned groupCount;      /* +0x28 */
};

#endif
