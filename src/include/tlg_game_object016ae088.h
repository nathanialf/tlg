/* src/include/tlg_game_object016ae088.h: the class whose vtable is at 0x16ae088
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE088_H
#define TLG_GAME_OBJECT016AE088_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_list0138c3b0.h"
#include "tlg_game_table0134fb80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c81c0.h"

/* derived names: the component of the type D_57db090 points to, as far
 * as FUN_008043f0 writes it (leaf_008043f0.cpp) */
struct Component008043f0; /* derived name */

class Object016ae1c0;

/* derived names: an entry of 24 bytes of the array at +0x550 of
 * Object016ae088,
 * found by its component */
struct Entry008043f0 { /* derived name */

    bool operator==(const Component008043f0 *other) const
    {
        return component == other;
    }

    Component008043f0 *component; /* +0x0 */
    Object016ae1c0 *sequence;     /* +0x8: the sequence that put it there (FUN_00803ed0) */
    Object016b9108 *reference;    /* +0x10: the reference it was put there for */
};

/* derived names: an entry of a table of 1024 buckets whose value is a
 * node held by a reference another thread may replace: the hash, the
 * name, the node, the next entry; 0x18 bytes (the table at +0xde0 of
 * Object016ae088; FUN_007f2ba0, leaf_007f2ba0.cpp) */
struct Entry007f2ba0 {                      /* derived name */
    u32 hash;                               /* +0x0 */
    Name name;                              /* +0x4 */
    AtomicRef0045c470<Object016b85e0> node; /* +0x8 */
    Entry007f2ba0 *next;                    /* +0x10 */
};

/* derived names: an entry of the locked table at +0x570 of Object016ae088,
 * 0x18 bytes: its key, a copy of the string from the table's first heap
 * given back with the entry, lookup3's hash of the key, a name at +0xc, the
 * next entry of its bucket (0x7ebe70 to 0x7ec05a; FUN_007f3430 stores them,
 * 0x7f395d to 0x7f39b8) */
struct Entry016ae088 {   /* derived name */
    char *key;           /* +0x0 */
    u32 hash;            /* +0x8 */
    Name name;           /* +0xc */
    Entry016ae088 *next; /* +0x10 */
};

/* derived names: a block of 128 entries of the pool below: the entries in
 * use, the first free one (a free entry's first word is the next free
 * one's number), the entries, the next block (`lea rax, [rbx+8]` and `lea
 * rax, [rbx+0xc08]` bound an entry's block, 0x7ebfc7 to 0x7ebfe4) */
struct EntryBlock016ae088 {     /* derived name */
    u32 used;                   /* +0x0 */
    u32 firstFree;              /* +0x4 */
    Entry016ae088 entries[128]; /* +0x8 */
    EntryBlock016ae088 *next;   /* +0xc08 */
};

/* derived names: the blocks the locked table's entries come from, with a
 * lock of their own */
struct EntryPool016ae088 { /* derived name */

    EntryPool016ae088() : blocks(0) {}

    /* the blocks given back first to last, the head stored after each
     * (0x7ec0b7 to 0x7ec123) */
    ~EntryPool016ae088()
    {
        while (blocks) {
            EntryBlock016ae088 *next = blocks->next;
            releaseBlock(blocks);
            blocks = next;
        }
    }

    /* an entry taken under the lock: from the first block with a free one,
     * or from a new block of the table's first heap put at the head, each of
     * its entries numbering the next, the last -1 (0x7f38b6 to 0x7f3924);
     * the entry's name made empty before the lock is given back (0x7f3948) */
    Entry016ae088 *allocate() /* derived name */
    {
        lock.lock();
        EntryBlock016ae088 *block = blocks;
        while (block && block->firstFree == 0xffffffff)
            block = block->next;
        if (!block) {
            block = static_cast<EntryBlock016ae088 *>(
                D_5943280[0]->slot4(sizeof(EntryBlock016ae088), 0x20, 1));
            block->used = 0;
            block->firstFree = 0;
            for (u32 i = 0; i < 127; ++i)
                *reinterpret_cast<u32 *>(&block->entries[i]) = i + 1;
            *reinterpret_cast<u32 *>(&block->entries[127]) = 0xffffffff;
            block->next = blocks;
            blocks = block;
        }
        const u32 number = block->firstFree;
        Entry016ae088 *entry = &block->entries[number];
        block->firstFree = *reinterpret_cast<u32 *>(entry);
        ++block->used;
        new (entry) Entry016ae088;
        lock.unlock();
        return entry;
    }

    /* an entry given back under the lock: its block found by address, the
     * entry's name released, the entry made the block's first free one
     * (0x7ebfb0 to 0x7ec03f) */
    void free(Entry016ae088 *entry) /* derived name */
    {
        lock.lock();
        for (EntryBlock016ae088 *block = blocks; block; block = block->next)
            if (entry >= block->entries && entry < block->entries + 128) {
                entry->name.~Name();
                const u32 number = u32(entry - block->entries);
                *reinterpret_cast<u32 *>(&block->entries[number]) = block->firstFree;
                block->firstFree = number;
                --block->used;
                break;
            }
        lock.unlock();
    }

    EntryBlock016ae088 *blocks; /* +0x0 */
    Lock059458a4 lock;          /* +0x8 */
};

/* derived names: a table of 128 buckets under a lock, its entries from the
 * pool after it: emptied by the destructor when it holds any */
struct Table016ae088 { /* derived name */

    /* the lock, the count, the pool, then the buckets cleared (0x7ead57 to
     * 0x7ead83: the memset of 0x400 bytes at +0x578 after the stores) */
    Table016ae088() : count(0)
    {
        for (int i = 0; i < 128; ++i)
            buckets[i] = 0;
    }

    ~Table016ae088()
    {
        if (count)
            clear();
    }

    /* under the lock, each bucket's entries given back first to last (each
     * entry's block, then the entry to the pool), the bucket cleared after
     * them, then the count (0x7ebd36 to 0x7ec0ae) */
    void clear()
    {
        lock.lock();
        for (int i = 0; i < 128; ++i) {
            Entry016ae088 *entry = buckets[i];
            while (entry) {
                Entry016ae088 *next = entry->next;
                releaseBlock(entry->key);
                pool.free(entry);
                entry = next;
            }
            buckets[i] = 0;
        }
        count = 0;
        lock.unlock();
    }

    Lock059458a4 lock;           /* +0x0 */
    Entry016ae088 *buckets[128]; /* +0x8 */
    u32 count;                   /* +0x408 */
    EntryPool016ae088 pool;      /* +0x410 */
};

/* derived names: the kind of pool the reference at +0x2e98 refers to;
 * nothing of it is traced but its base */
class Pool007ec5a0 : public Object016a76f8 /* derived name */
{
};

/* derived names: the class whose vtable is at 0x16ae088
 * (config/vtables.derived.base.txt, stored by FUN_007eab50 FUN_007eb4f0), 0x2ea0 bytes
 * (`mov edi, 0x2ea0` before operator new in its creator FUN_007dfa30),
 * registered as "DemoManager" over "Task" (its fields' names below are the
 * registration's where they carry no address), derived from Object016c81c0 (its constructor 0x7eab50 first calls 0xd68470, that
 * class's constructor). The members are
 * typed from the complete destructor 0x7eb4f0 (leaf_007eb4f0.cpp, the
 * class's key function), which first has FUN_007ec5a0 give the pool up and
 * empty the list (leaf_007ec5a0.cpp), then tears the members down last
 * first and tail-calls the base's (0x7ec590); FUN_007ec6e0, slot 1, is the
 * deleting one. The untraced runs have no destructor. */
class Object016ae088 : public Object016c81c0 /* derived name */
{
  public:
    Object016ae088(const Name &name); /* 0x7eab50, its row named after it (D15) */
    virtual ~Object016ae088();

    /* the constructor's second step, as FUN_007ec5a0 is the destructor's
     * first: the skins' and the characters' names, the characters' stands,
     * the pool made */
    void initialize(); /* derived name */

    Name name98;                                             /* +0x98 */
    Name defValue;                                           /* +0x9c */
    List0138c3b0 lista0;                                     /* +0xa0 */
    Array01343a80<Ref00503fb0<Object016b9108>> DemoUseChara; /* +0xd8: 0x134f620 */
    Array01343a80<u32> valuesf0;                             /* +0xf0: its block alone */
    AtomicRef0045c470<Object016b9108> held108;               /* +0x108 */
    AtomicRef0045c470<Object016b9108> held110;               /* +0x110 */
    AtomicRef0045c470<Object016b9108> held118;               /* +0x118 */
    AtomicRef0045c470<Object016b9108> held120;               /* +0x120 */
    AtomicRef0045c470<Object016b9108> held128;               /* +0x128 */
    Table0134fb80 table130;                                  /* +0x130 */
    /* +0x550: the components whose names the sequences keep (leaf_008043f0.cpp) */
    Array01343a80<Entry008043f0> entries550;
    int playingCharaNum; /* +0x568 */
    u8 unknown56c[0x4];
    Table016ae088 table570;               /* +0x570 */
    Array01343a80<Name> equipmentList;    /* +0x990 */
    Table0134fb80 table9a8;               /* +0x9a8 */
    Array01343a80<Name> namesdc8;         /* +0xdc8 */
    NameTable<Entry007f2ba0, 1024> nodes; /* +0xde0 */
    int playable;                         /* +0x2e00 */
    int forcePlayable;                    /* +0x2e04 */
    /* +0x2e08: sixteen names, released last first (0x7eb632 to 0x7eba10) */
    Name name2e08;        /* +0x2e08 */
    Name Arico_MshName;   /* +0x2e0c */
    Name Soldier_MshName; /* +0x2e10 */
    Name name2e14;        /* +0x2e14 */
    Name name2e18;        /* +0x2e18 */
    Name name2e1c;        /* +0x2e1c */
    Name name2e20;        /* +0x2e20 */
    Name Arico_SklName;   /* +0x2e24 */
    Name Soldier_SklName; /* +0x2e28 */
    Name name2e2c;        /* +0x2e2c */
    Name name2e30;        /* +0x2e30 */
    Name name2e34;        /* +0x2e34 */
    Name name2e38;        /* +0x2e38 */
    Name name2e3c;        /* +0x2e3c */
    Name name2e40;        /* +0x2e40 */
    Name regionName;      /* +0x2e44 */
    u8 unknown2e48[0x8];
    Float4A regionOffsetPos;                    /* +0x2e50 */
    Float4A regionOffsetRot;                    /* +0x2e60 */
    AtomicRef0045c470<Object016b9108> held2e70; /* +0x2e70 */
    int unknown2e78;                            /* +0x2e78: counted up at 0x7efbfc */
    int unknown2e7c;                            /* +0x2e7c: the last +0x2e80 seen (0x7f1076) */
    int unknown2e80;                            /* +0x2e80: 1 set at 0x800223, 0 at 0x7fd749 */
    int cmdToScript;                            /* +0x2e84 */
    int setupByScript;                          /* +0x2e88 */
    int isBoyAnimePlaying;                      /* +0x2e8c: 0 again once FUN_007f1290 has run */
    /* +0x2e90: bit 0 set by the script function "MSC_Demo_Stop" (0x8d8e50),
     * tested at 0x7ef9a6 */
    int flags;
    /* +0x2e94: bit 0 and bit 1 read by FUN_008028b0, bit 2 at 0x7fd345,
     * bit 3 turns on FUN_007f3190's log, bit 4 at 0x7ef13e */
    int dbgFlags;
    PoolRef01343090<Pool007ec5a0> pool2e98; /* +0x2e98 */
};

/* derived name: the pool given up and the list emptied, the first step of
 * the destructor (leaf_007ec5a0.cpp) */
void FUN_007ec5a0(Object016ae088 *self); /* derived name */

/* derived name: every sequence and every slot let go, the tables of the
 * components emptied (leaf_007f1290.cpp); the script function
 * "MSC_Demo_Stop" calls it (leaf_008d8e50.cpp) */
void FUN_007f1290(Object016ae088 *self); /* derived name */

#endif
