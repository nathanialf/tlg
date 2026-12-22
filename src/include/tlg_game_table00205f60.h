/* src/include/tlg_game_table00205f60.h: the locked table of values under
 * strings (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TABLE00205F60_H
#define TLG_GAME_TABLE00205F60_H

#include <new>

#include "tlg_libc.h"

#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_hash00c6a3b0.h"

/* derived names: an entry: the key's copy, lookup3's hash of the key, the
 * value, the next entry of its bucket (FUN_00205f60 stores the four,
 * 0x206447 to 0x20645a) */
template <class T> struct Entry00205f60 {
    char *key;
    u32 hash;
    T value;
    Entry00205f60 *next;
};

/* derived names: a block of N pieces of Size bytes, kept as bytes (0x1010
 * bytes for 128 of 0x20, 0x2063af; 0x810 for 64): the pieces in use, the
 * first free one, the pieces (a free one's first word the next free one's
 * number), the next block. The piece's number times its size is added to the
 * bytes, so what is made in it keeps an address of its own (`lea r12,
 * [rcx+rsi+8]` at 0x616802, then `mov qword [r12+0x18], 0`) */
template <size_t Size, unsigned N> struct PoolBlock00205f60 {
    /* each piece numbering the next, the last -1 (0x2063e0 to 0x2063f6) */
    void reset()
    {
        used = 0;
        firstFree = 0;
        for (u32 i = 0; i < N - 1; ++i)
            nextFree(i) = i + 1;
        nextFree(N - 1) = 0xffffffff;
    }

    bool isFull() const
    {
        return firstFree == 0xffffffff;
    }

    /* the first free piece taken, null when there is none (0x206418) */
    void *allocate()
    {
        if (isFull())
            return 0;
        const u32 number = firstFree;
        firstFree = nextFree(number);
        ++used;
        return &storage[number * Size];
    }

    /* whether a piece lies in this block (0x13432e0 to 0x13432f6) */
    template <class T> bool holds(const T *made) const
    {
        const u8 *piece = reinterpret_cast<const u8 *>(made);
        return piece >= storage && piece < storage + sizeof(storage);
    }

    /* the number of the piece something was made in: the exact difference of
     * two T pointers (`sar rcx, 3; imul` by the inverse of 3 at 0x13aa248
     * for 24 bytes) */
    template <class T> u32 numberOf(const T *made) const
    {
        return made - reinterpret_cast<const T *>(storage);
    }

    /* what was made in a piece destroyed, the piece the first free one */
    template <class T> void release(T *made)
    {
        made->~T();
        const u32 number = numberOf(made);
        u32 &next = nextFree(number);
        next = firstFree;
        firstFree = number;
        --used;
    }

    u32 &nextFree(u32 number)
    {
        return *reinterpret_cast<u32 *>(&storage[number * Size]);
    }

    u32 used;             /* +0x0 */
    u32 firstFree;        /* +0x4 */
    u8 storage[N * Size]; /* +0x8 */
    PoolBlock00205f60 *next;
};

/* derived names: the blocks a table's entries come from, with a lock of
 * their own */
template <class T, unsigned N> struct Pool00205f60 {
    typedef PoolBlock00205f60<sizeof(T), N> Block;

    Pool00205f60() : blocks(0) {}

    /* the blocks given back first to last, the head stored after each
     * (0xc6a628 to 0xc6a695) */
    ~Pool00205f60()
    {
        while (blocks) {
            Block *next = blocks->next;
            FUN_00ebf3f0(blocks);
            blocks = next;
        }
    }

    /* an entry made under the lock: in the first block with a free piece, or
     * in a new block of the table's first heap put at the head; a counted
     * reference in it starts empty (`mov qword [rcx+rsi+0x18], 0` at
     * 0x616811, before the unlock) */
    T *allocate()
    {
        lock.lock();
        Block *block = blocks;
        while (block && block->isFull())
            block = block->next;
        if (!block) {
            block = static_cast<Block *>(D_5943280[0].get()->slot4(sizeof(Block), 0x20, 1));
            block->reset();
            block->next = blocks;
            blocks = block;
        }
        T *made = new (block->allocate()) T;
        lock.unlock();
        return made;
    }

    /* what was made in a piece given back to its block under the lock. It is
     * destroyed here and again by the block (a counted reference read,
     * emptied and dropped twice: 0x134fe68 and 0x134fefc) */
    void release(T *made)
    {
        lock.lock();
        for (Block *block = blocks; block; block = block->next) {
            if (block->holds(made)) {
                made->~T();
                block->release(made);
                break;
            }
        }
        lock.unlock();
    }

    Block *blocks;     /* +0x0 */
    Lock059458a4 lock; /* +0x8 */
};

/* derived name: a string's copy in a block of the table's first heap */
inline char *copyString(const char *string)
{
    ThreadHeapScope05943280 scope(D_5943280[0].get());
    const u32 length = strlen(string);
    return strcpy(static_cast<char *>(allocateHeapBlock(length + 1, 0x20)), string);
}

/* derived names: a table of N buckets under a lock, its entries from the
 * pool after it */
template <class T, unsigned N> class Table00205f60
{
  public:
    /* the lock and the count, the pool empty and its lock free, then the
     * buckets cleared (`mov dword [rbx+0x130], 0` to `mov dword
     * [rbx+0x548], 0`, then memset of 0x400 bytes at +0x138, 0x7eacd8 to
     * 0x7ead01) */
    Table00205f60() : count(0)
    {
        for (u32 i = 0; i < N; ++i)
            buckets[i] = 0;
    }

    /* emptied, then the pool's blocks given back (0xc6a620) */
    ~Table00205f60()
    {
        clear();
    }

    void add(const char *key, T value);
    template <class U> int find(const char *key, U *found);
    void remove(const char *key);
    void clear();

    typedef Entry00205f60<T> Entry;

  private:
    /* what is done with the value of an entry given up: it is taken by value,
     * a copy dropped at once (0x134fd08 to 0x134fd7d) */
    static void releaseValue(T) {}

    Lock059458a4 lock; /* +0x0 */

  public:
    /* +0x8: walked by the tables' users too (FUN_00c52070 lists every
     * command, 0xc52180; FUN_0063a7c0 every trace, 0x63aa10) */
    Entry *buckets[N];
    u32 count; /* tested by a user before its walk (FUN_00c6a6f0) */

  private:
    Pool00205f60<Entry, N> pool;
};

/* a value put under a key: the hash of the key picks the bucket; an entry
 * of that hash and key takes the value under the lock and is moved to the
 * bucket's head; otherwise the key is copied, an entry taken from the pool
 * holds the copy, the hash and the value, and is put at the bucket's tail
 * under the lock, the count raised after it (FUN_00205f60) */
template <class T, unsigned N> void Table00205f60<T, N>::add(const char *key, T value)
{
    if (!key)
        return;
    const u32 hash = hashString(key);
    const u32 bucket = hash & (N - 1);
    Entry00205f60<T> *previous = 0;
    Entry00205f60<T> *entry;
    for (entry = buckets[bucket]; entry; entry = entry->next) {
        if (entry->hash == hash) {
            const char *a = entry->key;
            if (a == key)
                break;
            const char *b = key;
            while (*a && *a == *b) {
                ++a;
                ++b;
            }
            if (*a == *b)
                break;
        }
        previous = entry;
    }
    if (entry) {
        lock.lock();
        entry->value = value;
        if (previous) {
            previous->next = entry->next;
            entry->next = buckets[bucket];
            buckets[bucket] = entry;
        }
        lock.unlock();
        return;
    }
    char *copy = copyString(key);
    if (!copy)
        return;
    entry = pool.allocate();
    entry->key = copy;
    entry->hash = hash;
    entry->value = value;
    entry->next = 0;
    lock.lock();
    if (previous)
        previous->next = entry;
    else
        buckets[bucket] = entry;
    lock.unlock();
    ++count;
}

/* the value of a key, when it is asked for, its entry moved to its bucket's
 * head under the lock when it is not there already: 1, or 0 for no key, an
 * empty table or no entry (in line at 0x7f0943 to 0x7f0c34 and in
 * FUN_00724ca0 and FUN_00404620; out of line FUN_01343380, FUN_013a2c70 and
 * FUN_013aa3d0: the answer an int, `mov eax, 1` at 0x13435b8, the value
 * through a pointer tested first, 0x13435bd). What takes the value has a
 * type of its own: the finds over Object016cabc8's table and Object016ae088's
 * at +0x9a8 are each in line though the two are one table type (one clear,
 * FUN_0134fb80, called at 0x135004c and 0x7ebc1d) */
template <class T, unsigned N>
template <class U>
int Table00205f60<T, N>::find(const char *key, U *found)
{
    if (!key || count == 0)
        return 0;
    const u32 hash = hashString(key);
    const u32 bucket = hash & (N - 1);
    Entry *previous = 0;
    Entry *entry;
    for (entry = buckets[bucket]; entry; entry = entry->next) {
        if (entry->hash == hash) {
            const char *a = entry->key;
            if (a == key)
                break;
            const char *b = key;
            while (*a && *a == *b) {
                ++a;
                ++b;
            }
            if (*a == *b)
                break;
        }
        previous = entry;
    }
    if (!entry)
        return 0;
    if (previous) {
        lock.lock();
        previous->next = entry->next;
        entry->next = buckets[bucket];
        buckets[bucket] = entry;
        lock.unlock();
    }
    if (found)
        *found = entry->value;
    return 1;
}

/* the entry of a key taken out, when there is one: found as the add finds
 * it, taken out of its bucket and the count lowered under the lock, then
 * given up (FUN_00206580) */
template <class T, unsigned N> void Table00205f60<T, N>::remove(const char *key)
{
    if (!key || count == 0)
        return;
    const u32 hash = hashString(key);
    const u32 bucket = hash & (N - 1);
    Entry *previous = 0;
    Entry *entry;
    for (entry = buckets[bucket]; entry; entry = entry->next) {
        if (entry->hash == hash) {
            const char *a = entry->key;
            if (a == key)
                break;
            const char *b = key;
            while (*a && *a == *b) {
                ++a;
                ++b;
            }
            if (*a == *b)
                break;
        }
        previous = entry;
    }
    if (!entry)
        return;
    lock.lock();
    if (previous)
        previous->next = entry->next;
    else
        buckets[bucket] = entry->next;
    --count;
    lock.unlock();
    releaseBlock(entry->key);
    releaseValue(entry->value);
    pool.release(entry);
}

/* the table emptied under its lock, when it holds any: each bucket's entries
 * given up first to last, the bucket cleared after them, the count last
 * (FUN_01343090) */
template <class T, unsigned N> void Table00205f60<T, N>::clear()
{
    if (count == 0)
        return;
    lock.lock();
    for (u32 i = 0; i < N; ++i) {
        Entry *entry = buckets[i];
        while (entry) {
            Entry *next = entry->next;
            releaseBlock(entry->key);
            releaseValue(entry->value);
            pool.release(entry);
            entry = next;
        }
        buckets[i] = 0;
    }
    count = 0;
    lock.unlock();
}

#endif
