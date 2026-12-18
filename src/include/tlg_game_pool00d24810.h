/* src/include/tlg_game_pool00d24810.h: the pool of 0x110-byte records
 * func_00d24640.cpp defines (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_POOL00D24810_H
#define TLG_GAME_POOL00D24810_H

#include "tlg_types.h"
#include "tlg_game_creation.h"
#include "tlg_libc.h"

/* derived names: a record of the pool, 0x108 bytes (FUN_00d1fb50 indexes
 * the last one of a new block by 0x108, `imul rax, r8, 0x108` at 0xd1fcc1;
 * the pool's records are 0x110 bytes apart); a free one is linked to the
 * next free one at +0x100 (FUN_00d1fd20: `mov [rcx+0x100], rax` at
 * 0xd1fe1d) */
struct PoolRecord00d24810 /* derived name */
{
    u8 unknown0[0x100];
    PoolRecord00d24810 *nextFree; /* +0x100 */
};

/* derived names: a block of the pool: its records follow it (FUN_00d1fb50
 * stores the block's address plus 0x10 at +0x0, 0xd1fc70) */
struct PoolBlock00d24810 /* derived name */
{
    PoolRecord00d24810 *records; /* +0x0 */
    PoolBlock00d24810 *next;     /* +0x8: the block allocated before it */
};

struct Pool00d24810 /* derived name */
{
    Pool00d24810() : blocks(0), freeList(0), count(0x10000), size(0x110) {}

    /* frees every block, leaving the list empty */
    ~Pool00d24810()
    {
        while (PoolBlock00d24810 *block = blocks) {
            blocks = block->next;
            free(block);
        }
    }

    /* a free record: the head of the free list, a new block's records
     * made the free list first when it is empty (FUN_00d1fb50, under the
     * pool's lock) */
    PoolRecord00d24810 *allocate()
    {
        if (!freeList) {
            u32 n = count;
            u32 bytes = size;
            PoolBlock00d24810 *block =
                (PoolBlock00d24810 *)malloc(n * bytes + sizeof(PoolBlock00d24810));
            block->next = blocks;
            blocks = block;
            PoolRecord00d24810 *records = (PoolRecord00d24810 *)(block + 1);
            block->records = records;
            if (n) {
                u32 i = 0;
                for (; i < n - 1; ++i)
                    recordAt(records, i, bytes)->nextFree = recordAt(records, i + 1, bytes);
                records[i].nextFree = 0;
            }
            freeList = records;
        }
        PoolRecord00d24810 *record = freeList;
        freeList = record->nextFree;
        return record;
    }

    /* the record `index` records of `bytes` bytes after the first */
    static PoolRecord00d24810 *recordAt(PoolRecord00d24810 *records, u32 index, u32 bytes)
    {
        return (PoolRecord00d24810 *)((u8 *)records + index * bytes);
    }

    PoolBlock00d24810 *blocks;    /* +0x0: the latest block, the others by next */
    PoolRecord00d24810 *freeList; /* +0x8: the first free record */
    u32 count;                    /* +0x10: records per block */
    u32 size;                     /* +0x14: bytes per record */
};

extern Pool00d24810 D_5948198;
extern Lock059458a4 D_5948194; /* the pool's lock */

/* a record's storage taken from the pool (leaf_00d1fb50.cpp; declared
 * with its users in tlg_game_object016ba190.h) */
void *FUN_00d1fb50(); /* derived name */

/* a record's storage given back to the pool (leaf_00d1fd20.cpp) */
void FUN_00d1fd20(void *storage); /* derived name */

#endif
