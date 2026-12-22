/* src/include/tlg_game_table01352a50.h: a table of counted node references
 * keyed by name, with a fixed number of buckets (game region;
 * docs/TARGETS.md). Every name here is derived. Three sizes are emptied by
 * functions of their own: 64 buckets (0x1352a50), 32 (0x13aca00) and 1,024
 * (0x135fae0). */
#ifndef TLG_GAME_TABLE01352A50_H
#define TLG_GAME_TABLE01352A50_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"

/* one entry, 0x18 bytes: the key's hash at +0x0 (its low bits pick the
 * bucket: `and eax, 0x1f` at 0x72d13f), the name at +0x4, the reference at
 * +0x8, the next entry of the bucket (or of the free list) at +0x10. */
struct TableEntry01352a50 {            /* derived name */
    u32 hash;                          /* +0x0 */
    Name name;                         /* +0x4 */
    Ref00503fb0<Object016b9108> value; /* +0x8 */
    TableEntry01352a50 *next;          /* +0x10 */
};

/* the buckets at +0x0, the chain of blocks of entries after them, the free
 * entries' list 8 bytes after them and the number of entries 0x18 bytes
 * after them (+0x208 and +0x218 with 64 buckets): the layout of NameTable
 * (tlg_game_nametable.h) */
template <size_t N> class Table01352a50 /* derived name */
{
  public:
    /* the buckets, the chain and the free list cleared (one 0x2010-byte
     * memset for 1,024 buckets, GameCamera's constructor at 0x6339fa), then
     * the bucket count, the entry size and the count (+0x2010 to +0x2018) */
    Table01352a50() : buckets(), count(0) {}

    /* with entries left they are emptied by clear(), a call (the 1,024
     * buckets' FUN_0135fae0 from GameCamera's destructor at 0x6350f3),
     * then every block freed, the chain's head stored after each
     * (0x635100) */
    ~Table01352a50()
    {
        if (count)
            clear();
        while (pool.blocks) {
            NameTableBlock *block = pool.blocks;
            pool.blocks = block->next;
            free(block);
        }
    }

    /* every entry of every bucket destroyed (the reference released, then
     * the name) and put at the head of the free list, each bucket cleared
     * after its entries, then the count */
    void clear(); /* derived name: tlg_game_table01352a50_clear.h */

    /* the entry of a name and hash taken out of its bucket and released,
     * nothing done when there is none */
    void remove(unsigned name, u32 hash) /* derived name */
    {
        TableEntry01352a50 *previous = 0;
        for (TableEntry01352a50 *entry = buckets[hash % N]; entry; entry = entry->next) {
            if (entry->hash == hash && entry->name.index == name) {
                if (previous)
                    previous->next = entry->next;
                else
                    buckets[hash % N] = entry->next;
                release(entry);
                --count;
                return;
            }
            previous = entry;
        }
    }

  private:
    void release(TableEntry01352a50 *entry) /* derived name */
    {
        entry->~TableEntry01352a50();
        entry->next = pool.freeList;
        pool.freeList = entry;
    }

    /* derived name: the blocks the entries come from, NameTable's member of
     * the same layout (tlg_game_nametable.h). The bucket count and the entry
     * size are two dword stores here (0xca7530 and 0xca753a, 0x633a1a and
     * 0x633a24) and in the constructors that hold a NameTable of other
     * entries: 0x4b17f6 (16 buckets), 0x83dcfb (64), 0xaaaa21 (16 of
     * 0x38-byte entries), 0x948d6a (1,024) */
    struct Pool {
        Pool() : blocks(0), freeList(0), bucketCount(N), entrySize(sizeof(TableEntry01352a50)) {}

        NameTableBlock *blocks;       /* +0x0 */
        TableEntry01352a50 *freeList; /* +0x8 */
        u32 bucketCount;              /* +0x10: N */
        u32 entrySize;                /* +0x14 */
    };

    TableEntry01352a50 *buckets[N];
    Pool pool; /* +N*8 */
    u32 count; /* +N*8 + 0x18 */
};

#endif
