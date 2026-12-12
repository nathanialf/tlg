/* src/include/tlg_game_table0134fb80.h: a member of 0x410 bytes that
 * FUN_0134fb80 empties, and the same member followed by its chain of blocks
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TABLE0134FB80_H
#define TLG_GAME_TABLE0134FB80_H

#include "tlg_types.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"

/* derived names: the member, 0x410 bytes, not traced */
struct Member0134fb80 { /* derived name */

    Member0134fb80() : count(0) {}

    Lock059458a4 lock;  /* +0x0 */
    void *buckets[128]; /* +0x8 */
    u32 count;          /* +0x408 */
};

void FUN_0134fb80(Member0134fb80 *member); /* derived name */

/* derived names: a block of the chain after the member, the next one at
 * +0x1008 */
struct Chunk01350030 { /* derived name */
    u8 unknown0[0x1008];
    Chunk01350030 *next; /* +0x1008 */
};

/* derived names: the member and its chain of blocks at +0x410 with its lock, 0x420 bytes
 * (at +0x978 of Object016abd48, its chain at +0xd88; at +0x10 of
 * Object016cabc8; at +0x130 and +0x9a8 of Object016ae088): the destructor
 * empties the member, then releases the blocks first to last, the head
 * stored after each (`mov [r13+0xd88], rbx` at 0x608dcb; 0x7ec16b to
 * 0x7ec1e7 and 0x7ebc1d to 0x7ebc97 in Object016ae088's), as
 * Table01343090's does with its own */
struct Table0134fb80 { /* derived name */

    ~Table0134fb80()
    {
        FUN_0134fb80(&member);
        while (chunks) {
            Chunk01350030 *next = chunks->next;
            FUN_00ebf3f0(chunks);
            chunks = next;
        }
    }

    /* the member's lock and count, the chain empty and its lock free, then
     * the buckets cleared (Object016ae088's constructor: `mov dword
     * [rbx+0x130], 0` to `mov dword [rbx+0x548], 0`, then memset of 0x400
     * bytes at +0x138, 0x7eacd8 to 0x7ead01) */
    Table0134fb80() : chunks(0)
    {
        for (int i = 0; i < 128; ++i)
            member.buckets[i] = 0;
    }

    Member0134fb80 member; /* +0x0 */
    Chunk01350030 *chunks; /* +0x410 */
    Lock059458a4 lock;     /* +0x418: the chain's */
};

#endif
