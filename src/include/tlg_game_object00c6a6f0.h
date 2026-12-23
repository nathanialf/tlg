/* src/include/tlg_game_object00c6a6f0.h: the reader of a "json" resource file
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00C6A6F0_H
#define TLG_GAME_OBJECT00C6A6F0_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_node.h"
#include "tlg_game_node013aa2e0.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_table00205f60.h"
#include "tlg_game_table01343090.h"

/* derived names: a block and its size, given back and both cleared by its
 * release and its destructor (0xc6a697 to 0xc6a6dd: one 16-byte store) */
struct Block00c6a6f0 { /* derived name */

    Block00c6a6f0() : data(0), size(0) {}

    ~Block00c6a6f0()
    {
        release();
    }

    void release()
    {
        releaseBlock(data);
        data = 0;
        size = 0;
    }

    void *data; /* +0x0 */
    u64 size;   /* +0x8 */
};

/* derived names: a link of the list an entry of the table holds at +0x10,
 * the next one at +0x8 */
struct Link00c6a6f0 { /* derived name */
    u8 unknown0[0x8];
    Link00c6a6f0 *next; /* +0x8 */
};

/* derived names: the reader of a "json" file, the object FUN_00c6a6f0 empties: a tree's root at +0x0,
 * a block at +0x8, a table of numbers under strings at +0x18, an array of references at +0x8048,
 * the table at +0x8078 whose entries hold lists, and three
 * arrays; each array with a lock (cleared behind its heap's number, 0xd44f0d,
 * 0xd44f4e, 0xd44fbe, 0xd45008) */
struct Object00c6a6f0 {                                    /* derived name */
    Node013aa2e0 *root;                                    /* +0x0 */
    Block00c6a6f0 block;                                   /* +0x8 */
    Table00205f60<u32, 4096> numbers;                      /* +0x18 */
    void *unknown8038;                                     /* +0x8038 */
    int unknown8040;                                       /* +0x8040: 0 */
    int unknown8044;                                       /* +0x8044: -1 */
    Array01343a80<Ref00503fb0<Object016b9108>> references; /* +0x8048 */
    Array01343a80<u32> unknown8060;                        /* +0x8060 */
    Table01343090 table;                                   /* +0x8078 */
    Array01343a80<void *> unknown8498;                     /* +0x8498 */
    Array01343a80<void *> unknown84b0;                     /* +0x84b0 */

    void *unknown84c8; /* +0x84c8: not traced */
    int unknown84d0;   /* +0x84d0: 1 for bit 4 of FUN_00c70f50's flags (0xc70f81) */
    int unknown84d4;   /* +0x84d4: 1 for bit 1 (0xc70f91) */

    /* in line in FUN_00d44e50 (0xd44e71 to 0xd45033) */
    Object00c6a6f0() : unknown8040(0), unknown8044(-1)
    {
        root = 0;
        unknown8038 = 0;
        unknown84c8 = 0;
        unknown84d0 = 0;
        unknown84d4 = 0;
    }

    ~Object00c6a6f0();
};

static_assert(sizeof(Object00c6a6f0) == 0x84d8, "Object00c6a6f0");

/* derived name: the object of the file at a path read into `object` (bits 1
 * and 4 of the flags kept in the reader), nonzero when it was (not written) */
int FUN_00c70f50(Object00c6a6f0 *reader, const char *path, Object016b9108 **object, u32 flags);

#endif
