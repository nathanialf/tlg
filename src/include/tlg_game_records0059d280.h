/* src/include/tlg_game_records0059d280.h: what the calls FUN_0059cc80 and
 * FUN_0059d280 (queued by FUN_0059b720 and FUN_0059c610) are given: a node
 * with its lists of objects, and the node's value, whose object keeps a
 * record for each object of the node's first list: the transform that
 * object left on the machine (tlg_game_stacks00c09610.h) and where each of
 * its clips is. Every name here is derived. */
#ifndef TLG_GAME_RECORDS0059D280_H
#define TLG_GAME_RECORDS0059D280_H

#include "tlg_game_base016b4560.h"
#include "tlg_game_block.h"
#include "tlg_game_mover0059d4e0.h"
#include "tlg_game_object00c1b7f0.h"

/* derived names: the node the calls are queued with: the count of its
 * first list at +0x38, the objects of its second at +0x48 and their count
 * at +0x50 (the arrays of the classes over Base016b4560: FUN_00f1ae60) */
struct Node59d280 { /* derived name */
    u8 unknown0[0x38];
    int count38; /* +0x38 */
    u8 unknown3c[0xc];
    Base016b4560 **entries; /* +0x48 */
    int count;              /* +0x50 */
};

/* derived names: a clip of a record, 0x30 bytes: where the clip is (its
 * frames, the time in it), the first records of its limits, and the body's
 * entry it was read from */
struct RecordClip59d280 {          /* derived name */
    ClipPosition013fa6f0 position; /* +0x0 */
    Records013cd810 records;       /* +0x18 */
    ClipEntry013fa6f0 *entry;      /* +0x28 */
};

/* derived names: a 0xa8-byte record of the object below: a block at +0x0
 * (the transform an object of the node's first list left), three clips,
 * the count of those in use at +0x98 and the index of the first in the
 * body's list at +0x9c */
struct Record59d280 { /* derived name */

    /* the block released and its pointer cleared (derived name) */
    void clear()
    {
        if (block) {
            FUN_00ebf3f0(block);
            block = 0;
        }
    }

    Transform00c09610 *block;
    RecordClip59d280 clips[3]; /* +0x8 */
    unsigned clipCount;        /* +0x98 */
    int firstClip;             /* +0x9c */
    u8 unknowna0[0x8];
};

/* derived names: the object the node's value holds at +0x8: a block at
 * +0xf0 (a copy of the transform at the machine's top) and an array of
 * records at +0xf8, its count at +0x100. */
struct Object59d280 { /* derived name */

    /* the block at +0xf0 released and its pointer cleared (derived name) */
    void clearBlock()
    {
        if (block) {
            FUN_00ebf3f0(block);
            block = 0;
        }
    }

    /* each record's block released, the count read once (derived name) */
    void clearRecords()
    {
        const int count = recordCount;
        for (int i = 0; i < count; ++i)
            records[i].clear();
    }

    u8 unknown0[0xf0];
    Transform00c09610 *block; /* +0xf0 */
    Record59d280 *records;    /* +0xf8 */
    int recordCount;          /* +0x100 */
};

/* derived names: the node's value: its object at +0x8; the two ints after
 * it are cleared by FUN_0059cc80 once the first is set (the second makes it
 * wake the worker first) */
struct Value59d280 { /* derived name */
    u8 unknown0[8];
    Object59d280 *object; /* +0x8 */
    int unknown10;        /* +0x10 */
    int unknown14;        /* +0x14 */
};

#endif
