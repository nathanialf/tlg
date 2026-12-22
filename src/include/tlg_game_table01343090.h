/* src/include/tlg_game_table01343090.h: the table of 0x80 buckets of
 * entries under types, with a chain of blocks (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TABLE01343090_H
#define TLG_GAME_TABLE01343090_H

#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: an entry of the table below: a singly linked list from
 * each of its 0x80 buckets (`mov rbx, [rbx+0x18]` the next one): the key, a
 * copy of the string in a block given back with the entry (0x13431cd to
 * 0x1343213), its hash (the add's, 0xc1c822), the value; the key and the
 * value are handed to FUN_002049f0 (`mov rdx, [rbx]; mov rcx, [rbx+0x10];
 * mov edi, 2; xor esi, esi`, 0x1478610) */
struct Entry01343090 {   /* derived name */
    char *key;           /* +0x0 */
    u32 hash;            /* +0x8 */
    void *unknown10;     /* +0x10: the value */
    Entry01343090 *next; /* +0x18 */
};

/* derived names: a block of the chain at +0x410 of the table below, the next
 * one at +0x1008 (as Chunk01350030): the pieces in use, the first free one
 * (a free piece's first word is the next free one's number), 0x80 pieces of
 * an entry's size kept as bytes (the number is an unsigned shift of the
 * distance in bytes, `shr rdx, 5` at 0x134330c) */
struct Chunk01343090 { /* derived name */

    /* whether the entry lies in this block (0x13432e0 to 0x13432f6) */
    bool holds(const Entry01343090 *entry) const /* derived name */
    {
        const u8 *piece = reinterpret_cast<const u8 *>(entry);
        return piece >= storage && piece < storage + sizeof(storage);
    }

    /* the entry's piece made the first free one (0x13432f8 to 0x1343318) */
    void release(Entry01343090 *entry) /* derived name */
    {
        const u32 number = u32((reinterpret_cast<u8 *>(entry) - storage) / sizeof(Entry01343090));
        *reinterpret_cast<u32 *>(&storage[number * sizeof(Entry01343090)]) = firstFree;
        firstFree = number;
        --used;
    }

    u32 used;                                 /* +0x0 */
    u32 firstFree;                            /* +0x4 */
    u8 storage[0x80 * sizeof(Entry01343090)]; /* +0x8 */
    Chunk01343090 *next;                      /* +0x1008 */
};

/* derived names: the table at +0x108 of the object below: a lock word at
 * +0x0 and 0x80 buckets from +0x8 (FUN_01343090 tests the count at +0x408
 * and takes the lock with `lock cmpxchg [rdi], r15d`), and a chain of
 * blocks at +0x410. Its destructor empties it again and releases the
 * blocks first to last through FUN_00ebf3f0, the head stored after each,
 * as Object016cabc8's does (0x20438f, inlined in the pool's destructor:
 * the release's own null test kept, the release a call at the unit stage). */
class Table01343090 /* derived name */
{
  public:
    /* made with its four words cleared first and its buckets after them
     * (Table00c1c0e0's, `mov dword [rbx], 0` to `mov dword [rbx+0x418], 0`,
     * then memset at 0xa8fe41): the locks' volatile words keep the buckets'
     * memset from taking the count in */
    Table01343090() : count(0), chunks(0)
    {
        memset(buckets, 0, sizeof(buckets));
    }

    ~Table01343090()
    {
        FUN_01343090();
        while (chunks) {
            Chunk01343090 *next = chunks->next;
            FUN_00ebf3f0(chunks);
            chunks = next;
        }
    }

    void FUN_01343090(); /* derived name: emptied (leaf_01343090.cpp) */

    /* an entry given back to its block under the blocks' lock (0x1343218 to
     * 0x13431b7) */
    void release(Entry01343090 *entry) /* derived name */
    {
        chunksLock.lock();
        for (Chunk01343090 *chunk = chunks; chunk; chunk = chunk->next) {
            if (chunk->holds(entry)) {
                chunk->release(entry);
                break;
            }
        }
        chunksLock.unlock();
    }

    /* +0x0: taken by the add around the buckets (FUN_00c1c2a0: `lock
     * cmpxchg [rbx], ecx` at 0xc1c50f and 0xc1c834, the table in rbx) */
    Lock059458a4 lock;
    u8 unknown4[0x4];
    Entry01343090 *buckets[0x80]; /* +0x8 */
    unsigned count;               /* +0x408: raised by the add (0xc1c90e) */
    u8 unknown40c[0x4];
    Chunk01343090 *chunks; /* +0x410 */
    /* +0x418: taken by the add around the blocks (0xc1c668) */
    Lock059458a4 chunksLock;
};

static_assert(sizeof(Table01343090) == 0x420, "Table01343090 size");

#endif
