/* src/include/tlg_game_nametable.h: a table of named entries with a fixed
 * number of buckets over blocks of entries it allocated (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_NAMETABLE_H
#define TLG_GAME_NAMETABLE_H

#include <stdlib.h>

#include "new"
#include "tlg_game_name.h"
#include "tlg_types.h"

/* derived names: the layout of the tables of counted nodes
 * (tlg_game_table01352a50.h) and of Table00abef20 (leaf_00abef20.cpp, whose destructor this is), over an
 * entry type E with its next entry in `next`: the buckets at +0x0, the
 * list of blocks of entries after them, the free entries' list 8 bytes
 * later and the number of entries 0x18 bytes after the buckets. A block
 * holds its first entry at +0x0, links the next block at +0x8 and its
 * entries follow it (addBlock()). */
struct NameTableBlock {   /* derived name */
    void *first;          /* +0x0 */
    NameTableBlock *next; /* +0x8 */
};

template <class E, size_t N> class NameTable /* derived name */
{
  public:
    /* empty: the buckets and the two lists cleared (one memset with them),
     * then the number of buckets and the entry's size (`mov dword
     * [rbx+0xb8], 0x10; mov dword [rbx+0xbc], 0x30` at 0xae64c1 for 16
     * buckets of 0x30-byte entries: the pool's own constructor) and the
     * count */
    NameTable() : buckets(), count(0) {}

    /* with entries left they are emptied, then every block freed */
    ~NameTable()
    {
        if (count)
            clear();
        while (pool.blocks) {
            NameTableBlock *block = pool.blocks;
            pool.blocks = block->next;
            free(block);
        }
    }

    /* every entry of every bucket destroyed (the next read first) and put
     * at the head of the free list, each bucket cleared after its entries,
     * then the count */
    void clear()
    {
        for (size_t i = 0; i < N; ++i) {
            E *entry = buckets[i];
            while (entry) {
                E *next = entry->next;
                entry->~E();
                entry->next = pool.freeList;
                pool.freeList = entry;
                entry = next;
            }
            buckets[i] = 0;
        }
        count = 0;
    }

    /* the entry of a name whose hash is its index (the bucket by the index's
     * low bits, the hash then the name compared: FUN_0052c500), null for
     * none */
    E *find(unsigned index) const
    {
        for (E *entry = buckets[index % N]; entry; entry = entry->next)
            if (entry->hash == index && entry->name.index == index)
                return entry;
        return 0;
    }

    /* the address of the value of a name whose hash is its index, compared
     * as find() does, formed where the search finds it (FUN_004070b0: `add
     * rax, 8` in the loop's found exit); null for none */
    template <class T = E> decltype(T::value) *findValue(unsigned index) const /* derived name */
    {
        for (E *entry = buckets[index % N]; entry; entry = entry->next)
            if (entry->hash == index && entry->name.index == index)
                return &entry->value;
        return 0;
    }

    /* whether a name whose hash is its index has an entry, compared as
     * find() does: 1 or 0, an int (the answer an int of the search (0x72bd8d: `mov edx, 1`
     * in the loop, `xor edx, edx` past its end, then `test edx, edx`)) */
    int contains(unsigned index) const /* derived name */
    {
        for (E *entry = buckets[index % N]; entry; entry = entry->next)
            if (entry->hash == index && entry->name.index == index)
                return 1;
        return 0;
    }

    /* the entry of a name taken out of its bucket (the hash then the name
     * compared, as find() does; the entry before it kept for the unlink),
     * destroyed and put at the head of the free list, then the count
     * lowered; nothing for none (FUN_007f2ba0) */
    void remove(unsigned index) /* derived name */
    {
        E *previous = 0;
        for (E *entry = buckets[index % N]; entry; previous = entry, entry = entry->next)
            if (entry->hash == index && entry->name.index == index) {
                if (previous)
                    previous->next = entry->next;
                else
                    buckets[index % N] = entry->next;
                entry->~E();
                entry->next = pool.freeList;
                pool.freeList = entry;
                --count;
                return;
            }
    }

    /* the entry of a name and a hash given apart, as set() takes them, taken
     * out as remove() above takes one (FUN_0072d130: the hash alone picks
     * the bucket, `mov eax, edx; and eax, 0x1f`; then `cmp [rbx], edx` and
     * `cmp [rbx+4], esi`) */
    void remove(unsigned index, unsigned hash); /* derived name */

    /* the entry of a hash, the names not compared (FUN_00c63e20), null for
     * none */
    E *findByHash(unsigned hash) const /* derived name */
    {
        for (E *entry = buckets[hash % N]; entry; entry = entry->next)
            if (entry->hash == hash)
                return entry;
        return 0;
    }

    /* the address of the value of a hash, the names not compared, formed
     * where the search finds it as findValue()'s is (0x83f5fe to 0x83f607:
     * `add rax, 8` in the found exit); null for none */
    template <class T = E>
    decltype(T::value) *findValueByHash(unsigned hash) const /* derived name */
    {
        for (E *entry = buckets[hash % N]; entry; entry = entry->next)
            if (entry->hash == hash)
                return &entry->value;
        return 0;
    }

    /* the entry of a hash taken out as remove() takes one, the names not
     * compared (FUN_00c63e20) */
    void removeByHash(unsigned hash) /* derived name */
    {
        E *previous = 0;
        for (E *entry = buckets[hash % N]; entry; previous = entry, entry = entry->next)
            if (entry->hash == hash) {
                if (previous)
                    previous->next = entry->next;
                else
                    buckets[hash % N] = entry->next;
                entry->~E();
                entry->next = pool.freeList;
                pool.freeList = entry;
                --count;
                return;
            }
    }

    /* the entry of a key of two addresses, the first the hash (its low bits
     * pick the bucket: `mov esi, r13d; and esi, 0x3ff` at 0x953203), the
     * hash then the name compared (`cmp [rdx], r13; jne; cmp [rdx+8], r13`
     * at 0x953229; FUN_00953730), null for none. A template, so a table
     * whose entry names its key otherwise has none. */
    template <class T = E>
    E *find(decltype(T::hash) hash, decltype(T::name) name) const /* derived name */
    {
        for (E *entry = buckets[bucketOf(hash)]; entry; entry = entry->next)
            if (entry->hash == hash && entry->name == name)
                return entry;
        return 0;
    }

    /* the value of a key of two addresses set, compared as the find() above
     * does: its entry's assigned when it is there (the exchange at
     * 0x953336), else a new entry taken, as setCopy() takes one, and tested,
     * made with the key and a copy of the value (a plain store and the raise
     * at 0x9535af) and put at the head of its bucket and counted (0x9531c0:
     * the test is gone, the free list's entry being known there, and the
     * new entry's next is stored through the address the take read it from:
     * `lea rdx, [rcx+0x18]` at 0x9533e7, `add rdx, 0x28` at 0x953584 and
     * 0x953591) */
    template <class V, class T = E>
    void put(decltype(T::hash) hash, decltype(T::name) name, const V &value) /* derived name */
    {
        for (E *entry = buckets[bucketOf(hash)]; entry; entry = entry->next)
            if (entry->hash == hash && entry->name == name) {
                entry->value = value;
                return;
            }
        E *entry = take();
        if (!entry)
            return;
        entry->hash = hash;
        entry->name = name;
        new (&entry->value) decltype(entry->value)(value);
        entry->next = buckets[bucketOf(hash)];
        buckets[bucketOf(hash)] = entry;
        ++count;
    }

    /* the value of a name set: its entry's when the hash and the name are
     * there (the name's index read once, before the bucket's walk), else a
     * new entry taken and tested as put() does (the test gone where the
     * free list's entry is known: FUN_00c7abc0's `lea r13, [r14+0x10]` at
     * 0xc7ac18 and `add r13, 0x20` at 0xc7acbd and 0xc7acdf), made with the
     * name and the value and put at the head of its bucket (FUN_0057fa50,
     * FUN_00d10ca0, FUN_00c7abc0) */
    template <class V> void set(const Name &name, unsigned hash, V value)
    {
        for (E *entry = buckets[hash % N]; entry; entry = entry->next)
            if (entry->hash == hash && entry->name.index == name.index) {
                entry->value = value;
                return;
            }
        E *entry = take();
        if (!entry)
            return;
        entry->hash = hash;
        entry->name = name;
        entry->value = value;
        entry->next = buckets[hash % N];
        buckets[hash % N] = entry;
        ++count;
    }

    /* the value of a hash set: its entry's when the hash is there (the
     * names not compared: `cmp [rax], r15d` alone, FUN_004acf60), else a
     * new entry taken and tested as set() does, made with the name and the
     * value and put at the head of its bucket */
    template <class V> void setByHash(const Name &name, unsigned hash, V value) /* derived name */
    {
        for (E *entry = buckets[hash % N]; entry; entry = entry->next)
            if (entry->hash == hash) {
                entry->value = value;
                return;
            }
        E *entry = take();
        if (!entry)
            return;
        entry->hash = hash;
        entry->name = name;
        entry->value = value;
        entry->next = buckets[hash % N];
        buckets[hash % N] = entry;
        ++count;
    }

    /* the value of a name set as set() does, a new entry tested (none to
     * take leaves the table as it is: `test r15, r15` after take()'s
     * construction) and its value made a copy of the one given, where an
     * entry found has it assigned (FUN_00642070: a plain store and the raise
     * for the new entry, the exchange for the found one). Defined outside
     * the class, as insert() is, so a table that names its instantiation
     * declares it extern and calls it. */
    template <class V> void setCopy(const Name &name, unsigned hash, V value); /* derived name */

    /* the same with the name's own index for its hash: the name and the
     * value bound first, then the index read (FUN_00aaba60: `lea rsi,
     * [r12+0x38]` at 0xaabd2e, `lea r12, [rbx+0xc]; mov rcx, r12` at
     * 0xaabd38, `mov edx, [rbx+0x38]` at 0xaabd46; FUN_00aace90 sets the
     * third table of the same links so, 0xaacfe6 to 0xaacff4) */
    template <class V> void setCopy(const Name &name, V value) /* derived name */
    {
        setCopy<V>(name, name.index, value);
    }

    /* a new entry of a name and its hash, taken and tested as set() does
     * (null when there is none to take), put at the head of its bucket and
     * counted, its value left to the caller (FUN_00a162b0: the hash and the
     * name stored, the bucket's head read after the name's raise, the count
     * raised, then the value; FUN_01349280: the head stored through the
     * address the take read the next from, `lea r13, [r15+0x10]` at
     * 0x13492a8 and `add r13, 0x20` at 0x1349335 and 0x1349342) */
    E *add(const Name &name, unsigned hash)
    {
        E *entry = take();
        if (!entry)
            return 0;
        entry->hash = hash;
        entry->name = name;
        entry->next = buckets[hash % N];
        buckets[hash % N] = entry;
        ++count;
        return entry;
    }

    /* a new entry as add() makes it, the place of its value handed back
     * for the caller to fill (FUN_01349280: `add r15, 8` before the
     * return; its callers store the value through it), the place taken
     * once the name is set, before the entry is linked (FUN_00a162b0:
     * `lea rax, [r14+8]` at 0xa16677, before the count is raised and the
     * value stored). A template, so a table whose entry names its value
     * otherwise has none. */
    template <class T = E>
    decltype(T::value) *insert(const Name &name, unsigned hash); /* derived name */

    /* the number of entries (FUN_008edad0 makes a script table with room
     * for them) */
    u32 size() const /* derived name */
    {
        return count;
    }

    /* derived names: a walk over every entry, bucket by bucket from the
     * first: next() answers the entry it stands on, null at the end, and
     * moves on first, to the entry's next or the first of the buckets after
     * it (FUN_008edad0). The two searches are two loops: the first ends in
     * one test of the entry, reached with the entry's first 0 when the
     * buckets run out, and walks them with a pointer (`xor r12d, r12d` at
     * 0xc72069, `mov r12, [rax]; inc ebx; add rax, 8`, `test r12, r12` at
     * 0xc72083), the second in a constant 0 (`xor r12d, r12d` at 0xc720d5) */
    class Iterator
    {
      public:
        explicit Iterator(const NameTable &table) : table(table), bucket(0), entry(0)
        {
            while (bucket < N) {
                entry = table.buckets[bucket++];
                if (entry)
                    break;
            }
        }

        E *next()
        {
            E *current = entry;
            if (current) {
                entry = current->next;
                while (!entry && bucket < N)
                    entry = table.buckets[bucket++];
            }
            return current;
        }

      private:
        const NameTable &table;
        unsigned bucket;
        E *entry;
    };

    /* the pool, the buckets and the count are the table's callers' as well:
     * a caller may take an entry and link it itself (FUN_00b85030: the
     * entry of a name found, else taken and tested, its hash, name and
     * value set and put at the head of its bucket, in the caller) */

    /* the bucket of a hash that is an address: its low bits */
    static size_t bucketOf(const void *hash) /* derived name */
    {
        return reinterpret_cast<size_t>(hash) % N;
    }

    /* an empty entry, tested by every caller (set, setByHash, setCopy, put,
     * add, FUN_00b85030): an
     * empty free list is first made the entries of a new block, then its
     * head is taken on the one path (`mov [r12+0x208], r14` on the block's
     * path, then `mov rax, [r14+0x10]; mov [r12+0x208], rax` and the one
     * construction, 0xa18fde; the same at 0xb85030's `mov [r13+0x180],
     * r15; mov rax, [r15+0x20]; mov [r13+0x180], rax`) */
    E *take() /* derived name */
    {
        if (!pool.freeList)
            pool.freeList = addBlock();
        E *entry = pool.freeList;
        pool.freeList = entry->next;
        return new (entry) E;
    }

    /* a new block of bucketCount entries of entrySize bytes put at the head
     * of the blocks, each entry linked to the one after it, the entry
     * addressed by its number times the size in 32 bits (`lea edx, [r13+rdx]`
     * at 0xc7ac92, the size first: the loop's strength-reduced product, where
     * a running offset gives `lea edx, [rdx+r13]`) and the last to none: the last is the
     * entry the count stops at (`mov eax, 0` for a block of one entry,
     * `mov eax, ebx` before the loop, then `lea rax, [rax+rax*2]; mov qword
     * [r14+rax*8+0x10], 0` at 0xa18fa4; the same at 0x57fb10); its first
     * entry, taken after the block is linked (FUN_00a162b0: `lea rbx, [rax+0x10]`
     * at 0xa16378 after `mov [rbx+0x128], rax` at 0xa16371, the table's copy
     * then dead) */
    E *addBlock() /* derived name */
    {
        unsigned size = pool.entrySize;
        unsigned n = pool.bucketCount;
        NameTableBlock *block = (NameTableBlock *)malloc(n * size + sizeof(NameTableBlock));
        block->next = pool.blocks;
        pool.blocks = block;
        E *first = (E *)(block + 1);
        block->first = first;
        if (n) {
            u8 *bytes = (u8 *)first;
            size_t i;
            for (i = 0; i < n - 1; ++i)
                ((E *)(bytes + u32(i) * size))->next = (E *)(bytes + u32(i + 1) * size);
            first[i].next = 0;
        }
        return first;
    }

    /* derived name: the blocks the entries come from, one member of the
     * table: the number of entries in a block and an entry's size are its
     * own fields (addBlock() reads them back: `mov ebx, [r12+0x210]` at
     * 0xa18f58 and `mov r13d, [r12+0x214]` at 0xa18f64, before the block is
     * allocated), set by its constructor. The base never writes the two as
     * one store: `mov dword [r+d], 0x40; mov dword [r+d+4], 0x18` at
     * 0x412ee5, 0x47ea99, 0x83db49, 0x83dcfb, 0xa1787a, 0xa19849, 0xaa3801,
     * 0xaa382b, 0xd0e418, 0xd0e440 and 0xd491fa, and no `movabs r,
     * 0x1800000040` anywhere in the game's text. As two fields of the
     * table itself the two constants were one 8-byte store in
     * FUN_00d0df00's first table (measured, round 1774B: DAGCombiner's
     * MergeConsecutiveStores takes the stores whose addresses have the same
     * base and index, BaseIndexOffset::equalBaseIndex). */
    struct Pool {
        Pool() : blocks(0), freeList(0), bucketCount(N), entrySize(sizeof(E)) {}

        NameTableBlock *blocks; /* +0x0 */
        E *freeList;            /* +0x8 */
        u32 bucketCount;        /* +0x10: N */
        u32 entrySize;          /* +0x14: sizeof(E) */
    };

    E *buckets[N];
    Pool pool; /* +N*8 */ /* derived name */
    u32 count;            /* +N*8 + 0x18 */
};

template <class E, size_t N> void NameTable<E, N>::remove(unsigned index, unsigned hash)
{
    E *previous = 0;
    for (E *entry = buckets[hash % N]; entry; previous = entry, entry = entry->next)
        if (entry->hash == hash && entry->name.index == index) {
            if (previous)
                previous->next = entry->next;
            else
                buckets[hash % N] = entry->next;
            entry->~E();
            entry->next = pool.freeList;
            pool.freeList = entry;
            --count;
            return;
        }
}

template <class E, size_t N>
template <class T>
decltype(T::value) *NameTable<E, N>::insert(const Name &name, unsigned hash)
{
    E *entry = take();
    if (!entry)
        return 0;
    entry->hash = hash;
    entry->name = name;
    auto *value = &entry->value;
    entry->next = buckets[hash % N];
    buckets[hash % N] = entry;
    ++count;
    return value;
}

template <class E, size_t N>
template <class V>
void NameTable<E, N>::setCopy(const Name &name, unsigned hash, V value)
{
    for (E *entry = buckets[hash % N]; entry; entry = entry->next)
        if (entry->hash == hash && entry->name.index == name.index) {
            entry->value = value;
            return;
        }
    E *entry = take();
    if (!entry)
        return;
    entry->hash = hash;
    entry->name = name;
    new (&entry->value) decltype(entry->value)(value);
    entry->next = buckets[hash % N];
    buckets[hash % N] = entry;
    ++count;
}

#endif
